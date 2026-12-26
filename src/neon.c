// ARM64 video kernels for the 0.9 Linux runtime only. No file I/O or dynamic dependencies.
#include <stdint.h>
#include <arm_neon.h>
typedef uint32_t U;
typedef uint8_t B;
typedef int16x8_t V;
#define cpu ((U*)((B*)__builtin_thread_pointer()+40))
#define mem ((B*)0x1000000000ULL)
#define P(x) (mem+(U)(x))
#define I(x) ((int16_t*)P(x))
#define START(id) __attribute__((used,section(".movie"#id))) void fast##id(void){ U *arg=(U*)P(cpu[4]);cpu[4]+=4;
#define END }
static inline __attribute__((always_inline)) V hi(V a,V b){
 int32x4_t lo=vmull_s16(vget_low_s16(a),vget_low_s16(b)),up=vmull_high_s16(a,b);
 return vshrn_high_n_s32(vshrn_n_s32(lo,16),up,16);
}
#include "transform.h"

START(8191c8)
 U a=arg[1],c=arg[2],d=arg[3];
 V dc=vdupq_n_s16((int16_t)(*I(a) * *I(c)+15)>>5);
 for(int i=0;i<8;i++)vst1q_s16(I(d)+i*8,dc);
 cpu[0]=a;cpu[1]=c;cpu[2]=d;
END

START(8187ec)
 U d=arg[2],a=arg[3],stride=arg[4];
 uint8x8_t bias=vld1_u8(P(0x90ba70));
 for(int i=0;i<8;i++){
   int8x8_t r=vqmovn_s16(vld1q_s16(I(a)));
   vst1_u8(P(d),veor_u8(vreinterpret_u8_s8(r),bias));d+=stride;a+=16;
 }
 cpu[0]=a;cpu[1]=a;cpu[2]=d;
END

START(81882a)
 U a=arg[2],b=arg[3],c=arg[4],stride=arg[5];
 for(int i=0;i<8;i++){
   V p=vreinterpretq_s16_u16(vmovl_u8(vld1_u8(P(b))));
   vst1_u8(P(a),vqmovun_s16(vqaddq_s16(p,vld1q_s16(I(c)))));
   a+=stride;b+=stride;c+=16;
 }
 cpu[0]=a;cpu[1]=c;cpu[2]=stride;
END

START(81886f)
 U a=arg[2],b=arg[3],d=arg[4],c=arg[5],stride=arg[6];
 for(int i=0;i<8;i++){
   V p=vreinterpretq_s16_u16(vmovl_u8(vhadd_u8(vld1_u8(P(b)),vld1_u8(P(d)))));
   vst1_u8(P(a),vqmovun_s16(vaddq_s16(p,vld1q_s16(I(c)))));
   a+=stride;b+=stride;d+=stride;c+=16;
 }
 cpu[0]=c;cpu[1]=c;cpu[2]=stride;
END

#define LOAD4(t,k) vld1_s16(I((t)+8u*(k)))
START(7f91bd)
 U y=arg[1],u=arg[2],v=arg[3],d=arg[4],end=arg[5];
 while(d<end){
   int16x4_t chroma=vadd_s16(LOAD4(0x908e48,*P(u)),LOAD4(0x909648,*P(v)));
   V yy=vcombine_s16(LOAD4(0x908648,*P(y)),LOAD4(0x908648,*P(y+1)));
   vst1_u8(P(d),vqmovun_s16(vaddq_s16(yy,vcombine_s16(chroma,chroma))));
   y+=2;u++;v++;d+=8;
 }
 cpu[0]=0;cpu[1]=y;cpu[2]=u;
END

static inline __attribute__((always_inline)) V widen(U address){
 return vreinterpretq_s16_u16(vmovl_u8(vld1_u8(P(address))));
}
#define FILTER(id,delta) START(id) \
 U src=arg[1],dst=arg[2],step=arg[3],count=arg[5],pitch=arg[6],coef=arg[7]; \
 V left=vld1q_s16(I(coef)),right=vld1q_s16(I(coef+16)),bias=vld1q_s16(I(0x90b760)); \
 for(U i=0;i<count;i++){ \
   V r=vmlaq_s16(vmulq_s16(widen(src),left),widen(src+delta),right); \
   vst1q_s16(I(dst),vshrq_n_s16(vaddq_s16(r,bias),7));src+=step;dst+=pitch; \
 } cpu[0]=pitch;cpu[1]=0;if(delta!=1)cpu[2]=step; END
FILTER(818486,1)
FILTER(8184e5,step)

static inline __attribute__((always_inline)) V mix(V a,V b,V c,V d,V bias){
 return vshrq_n_s16(vaddq_s16(vmlaq_s16(vmulq_s16(a,c),b,d),bias),7);
}
START(8183ca)
 U src=arg[1],dst=arg[2],step=arg[3],h=arg[4],v=arg[5];
 V left=vld1q_s16(I(h)),right=vld1q_s16(I(h+16)),bias=vld1q_s16(I(0x90b760));
 V prev=mix(widen(src),widen(src+1),left,right,bias);
 for(int j=0;j<8;j++){
   src+=step;
   V next=mix(widen(src),widen(src+1),left,right,bias);
   vst1q_s16(I(dst),mix(prev,next,vld1q_s16(I(v)),vld1q_s16(I(v+16)),bias));
   prev=next;dst+=16;
 }
 cpu[0]=v;cpu[1]=dst;cpu[2]=step;
END

START(81697c)
 U x=arg[1],y=arg[2],dst=arg[3],step=arg[4];
 for(int j=0;j<8;j++){
   V row=vaddq_s16(vld1q_s16(I(x)),vld1q_s16(I(y)));
   vst1_u8(P(dst),vqmovun_s16(row));
   x+=16;y+=16;dst+=step;
 }
 cpu[0]=y;cpu[1]=0;cpu[2]=step;
END
