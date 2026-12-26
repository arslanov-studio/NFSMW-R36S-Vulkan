// Movie-only mixer acceleration for the two hash-verified video094 runtimes.
#include <stdint.h>
#include <stdatomic.h>
#include <sys/syscall.h>
#include <time.h>
#include <dlfcn.h>
#include <pthread.h>
#include <math.h>
#include <stddef.h>
#include <arm_neon.h>
#include <SDL2/SDL_audio.h>
static atomic_uint active,calls,fast,gaps,slow,stale,peak_us,reported;
static atomic_uchar clips[2048];
static int (*next_close)(int);
__attribute__((constructor)) static void setup(void){next_close=dlsym(RTLD_NEXT,"close");}
static void summary(void){
 unsigned n=atomic_load(&calls);
 if(n!=atomic_exchange(&reported,n))
  fprintf(stderr,"[MW095] audio_blocks=%u fast=%u gaps=%u slow=%u stale=%u max_us=%u\n",n,
    atomic_load(&fast),atomic_load(&gaps),atomic_load(&slow),atomic_load(&stale),atomic_load(&peak_us));
}
__attribute__((destructor)) static void finish(void){summary();}
int close(int fd){
 if((unsigned)fd<2048&&atomic_exchange(&clips[fd],0)&&atomic_fetch_sub(&active,1)==1)summary();
 return next_close?next_close(fd):(int)syscall(SYS_close,fd);
}
static void prefetch(int fd,const char *path,int flags){
 if(fd<0 || (flags&O_ACCMODE)!=O_RDONLY || (flags&(O_CREAT|O_TRUNC|O_EXCL|O_DIRECTORY|O_PATH|O_APPEND)))return;
 const char *slash=strrchr(path,'/');
 if(!slash||strlen(slash)<6||strcasecmp(slash+strlen(slash)-4,".vp6"))return;
 const char *root=getenv("MW092_MOVIES");
 if(!root||*root!='/'||strlen(root)!=(size_t)(slash-path)||strncmp(root,path,slash-path)||getenv("MW092_SKIP"))return;
 int err=errno;
 struct stat st;
 if(!fstat(fd,&st)&&S_ISREG(st.st_mode)&&st.st_size>32){
   off_t n=st.st_size<2097152?st.st_size:2097152;
   int seq=posix_fadvise(fd,0,0,POSIX_FADV_SEQUENTIAL);
   int warm=posix_fadvise(fd,0,n,POSIX_FADV_WILLNEED);
   if((unsigned)fd<2048&&!atomic_exchange(&clips[fd],1))atomic_fetch_add(&active,1);
   fprintf(stderr,"[MW095] vp6=%s prefetch=%ld seq_rc=%d warm_rc=%d\n",slash+1,(long)n,seq,warm);
 }
 errno=err;
}
typedef struct {
 const int16_t *buf,*end,*capacity;
 uint32_t channels,bits,rate,hz;
 double pos;
 float left,right;
 uint8_t play,loop;
 uint32_t writes;
 double age;
} Voice;
typedef struct {
 pthread_mutex_t lock;
 struct {Voice *v;void*owner;} slots[128];
 uint32_t rate;
 uint64_t clipped;float peak;
} Mixer;
_Static_assert(offsetof(Mixer,rate)==0x830&&offsetof(Mixer,peak)==0x840,"wrong mixer ABI");
_Static_assert(offsetof(Voice,age)==64&&offsetof(Voice,pos)==40,"wrong voice ABI");
#define MIX ((Mixer*)0xac239f0ULL)
#define KERNEL ((const float*)0xac24f48ULL)
#define CALLBACK ((SDL_AudioCallback)0x4dfbb0ULL)
static inline uint64_t now_us(void){
 struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);
 return (uint64_t)t.tv_sec*1000000+t.tv_nsec/1000;
}
// Apply both 16-tap phases in parallel to 4 stereo inputs. Preserve accumulation order.
static inline void four_pairs(const int16_t *p,float *out,float left,float right,const float *k){
 float32x4_t l0=vdupq_n_f32(0),l1=l0,r0=l0,r1=l0;
 for(int t=0;t<16;t++){
   int16x4x2_t s=vld2_s16(p+2*t);
   float32x4_t l=vcvtq_n_f32_s32(vmovl_s16(s.val[0]),15),r=vcvtq_n_f32_s32(vmovl_s16(s.val[1]),15);
   l0=vaddq_f32(l0,vmulq_n_f32(l,k[t]));
   l1=vaddq_f32(l1,vmulq_n_f32(l,k[2048+t]));
   r0=vaddq_f32(r0,vmulq_n_f32(r,k[t]));
   r1=vaddq_f32(r1,vmulq_n_f32(r,k[2048+t]));
 }
 float32x4x4_t z={{vmulq_n_f32(l0,left),vmulq_n_f32(r0,right),vmulq_n_f32(l1,left),vmulq_n_f32(r1,right)}};
 vst4q_f32(out,z);
}
static void mix_one(Mixer*m,Voice*v,float*out,unsigned frames,size_t size,const float *k){
 double step=(double)v->hz/m->rate,p=v->pos;
 if(v->writes>=4&&v->age>=size){
   v->pos=fmod(p+step*frames,(double)size);memset(out,0,frames*8);
   atomic_fetch_add(&stale,1);return;
 }
 v->age+=step*frames;
 unsigned i=0;
 while(i<frames){
   if(p>=size)p=fmod(p,(double)size);
   size_t at=(size_t)p;
   if(step==0.5&&p==at&&at>=7&&at+11<size&&i+8<=frames){
     four_pairs(v->buf+2*(at-7),out+2*i,v->left,v->right,k);
     i+=8;p+=4;continue;
   }
   float phase=(float)(p-at)*256.f;
   unsigned index=phase>=256?255:(unsigned)phase;
   float blend=phase-index,l=0,r=0;
   const float *w=k+16*index;
   size_t j=at>=7?at-7:at+size-7;
   for(unsigned t=0;t<16;t++){
     float c=w[t]+(w[t+16]-w[t])*blend;
     l+=(v->buf[2*j]*(1.f/32768.f))*c;
     r+=(v->buf[2*j+1]*(1.f/32768.f))*c;
     if(++j==size)j=0;
   }
   out[2*i]=l*v->left;out[2*i+1]=r*v->right;p+=step;i++;
 }
 v->pos=p;
 float peak=m->peak;
 for(unsigned j=0;j<2*frames;j++){
   float a=fabsf(out[j]);if(a>peak)peak=a;
   if(a>1.f)m->clipped++;
   if(a>.85f)out[j]=copysignf(.85f+.15f*tanhf((a-.85f)/.15f),out[j]);
 }
 m->peak=peak;
}
static int try_fast(float*out,unsigned frames){
 if(!(__atomic_load_n((unsigned char*)0xac239e8ULL,__ATOMIC_ACQUIRE)&1))return 0;
 Mixer*m=MIX;
 if(pthread_mutex_lock(&m->lock))return 0;
 Voice *one=NULL;
 int ok=0;
 for(unsigned i=0;i<128;i++){
    Voice*v=m->slots[i].v;
    if(!v||!v->play)continue;
    if(one)goto done;
    one=v;
 }
 if(!one||!one->loop||one->hz!=22050||one->channels!=2||one->bits!=16||
    !one->buf||(uintptr_t)one->end<=(uintptr_t)one->buf||(m->rate!=44100&&m->rate!=48000))goto done;
 size_t bytes=(uintptr_t)one->end-(uintptr_t)one->buf;
 if(bytes<256||bytes%4||bytes>4194304||!(one->pos>=0&&one->pos<=(double)(bytes/4+1)))goto done;
 mix_one(m,one,out,frames,bytes/4,KERNEL);ok=1;
done:
 pthread_mutex_unlock(&m->lock);return ok;
}
static _Thread_local uint64_t prev;
static void SDLCALL movie_callback(void*user,Uint8*data,int len){
 if(!atomic_load(&active)||len<=0||len%8){prev=0;CALLBACK(user,data,len);return;}
 uint64_t t=now_us();
 unsigned n=(unsigned)len/8,period=1000000ULL*n/(MIX->rate==48000?48000:44100);
 if(prev&&t>prev+period+period/2)atomic_fetch_add(&gaps,1);
 prev=t;
 if(try_fast((float*)data,n))atomic_fetch_add(&fast,1);
 else CALLBACK(user,data,len);
 unsigned cost=now_us()-t;
 if(cost>=period)atomic_fetch_add(&slow,1);
 unsigned peak=atomic_load(&peak_us);
 while(peak<cost&&!atomic_compare_exchange_weak(&peak_us,&peak,cost)){}
 atomic_fetch_add(&calls,1);
}
SDL_AudioDeviceID SDLCALL SDL_OpenAudioDevice(const char*name,int capture,const SDL_AudioSpec *want,SDL_AudioSpec *got,int changes){
 __typeof__(&SDL_OpenAudioDevice) next=dlsym(RTLD_NEXT,"SDL_OpenAudioDevice");
 if(!next)return 0;
 const char*enabled=getenv("MW095_AUDIO");
 if(enabled&&!strcmp(enabled,"1")&&!capture&&want&&want->callback==CALLBACK&&want->channels==2&&want->format==AUDIO_F32SYS){
   SDL_AudioSpec spec=*want;spec.callback=movie_callback;
   SDL_AudioDeviceID id=next(name,capture,&spec,got,changes);
   if(id)fprintf(stderr,"[MW095] audio enabled, device=%d samples=%u\n",got?got->freq:want->freq,got?got->samples:want->samples);
   return id;
 }
 return next(name,capture,want,got,changes);
}
