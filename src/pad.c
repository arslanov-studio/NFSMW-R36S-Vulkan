#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdbool.h>
#include "controls.h"
static int (*nextPoll)(SDL_Event*);
static void (*guest)(unsigned,bool);
static int active[NS],blocked[NS],mode=-1,analog,quitCombo;
static Uint32 since[NS],until[256];
static unsigned char sent[256],waiting[NS];
static int drive(void){
#ifdef __aarch64__
 return __atomic_load_n((uint8_t*)0xac243c0,__ATOMIC_ACQUIRE)!=1;
#else
 extern int testMenu;return testMenu;
#endif
}
static void set(unsigned k,int down){
 if(!k||sent[k]==down)return;
 sent[k]=down;
 guest(k,down!=0);
}
static void clearpad(void){
 for(int i=1;i<256;i++){set(i,0);until[i]=0;}
 memset(active,0,sizeof active);memset(blocked,0,sizeof blocked);memset(waiting,0,sizeof waiting);
 quitCombo=0;
}
static void press(int s,int on,Uint32 t){
 if(s<0||s>=NS||active[s]==on)return;
 if(on){since[s]=t;waiting[s]=(s==SEL||s==START);}
 else{
  if(waiting[s]&&!blocked[s]&&!quitCombo){
   int a=cfg.map[mode][s];if(a!=RESET&&a!=OFF){int key=dik[a];set(key,1);until[key]=t+95;}
  }
  blocked[s]=waiting[s]=0;
 }
 active[s]=on;
}
static void syncKeys(Uint32 t){
 unsigned char want[256]={0};
 for(int i=0;i<NS;i++){
  if(!active[i]||blocked[i])continue;
  int a=cfg.map[mode][i];
  if(waiting[i]&&t-since[i]<130)continue;
  waiting[i]=0;
  if(!a||(a==RESET&&t-since[i]<600))continue;
  want[dik[a]]=1;
 }
 for(int k=1;k<256;k++){
  if(until[k]&&(Sint32)(t-until[k])>=0)until[k]=0;
  if((mode|| (k!=0xc8&&k!=0xd0&&k!=0xcb&&k!=0xcd&&k!=0x39&&k!=0x38))&&want[k]&&!sent[k])until[k]=t+85;
  set(k,want[k]||until[k]!=0);
 }
}
static int resetAxis(SDL_Event *e){
 if(!analog)return 0;
 analog=0;memset(e,0,sizeof *e);e->type=SDL_CONTROLLERAXISMOTION;e->caxis.axis=0;return 1;
}
static int change(int m,SDL_Event*e){
 if(mode==m)return 0;
 for(int i=1;i<256;i++){set(i,0);until[i]=0;}
 for(int i=0;i<NS;i++){blocked[i]=active[i];waiting[i]=0;}
 mode=m;
 return resetAxis(e);
}
static int handle(SDL_Event *e,Uint32 t){
 int type=e->type;
 if(type==SDL_QUIT||type==SDL_CONTROLLERDEVICEREMOVED||(type==SDL_WINDOWEVENT&&e->window.event==SDL_WINDOWEVENT_FOCUS_LOST)){
  clearpad();if(type!=SDL_QUIT&&analog){SDL_Event z;resetAxis(&z);SDL_PushEvent(&z);}return 1;
 }
 if(type==SDL_CONTROLLERBUTTONDOWN||type==SDL_CONTROLLERBUTTONUP){
  int b=button(e->cbutton.button);press(b,type==SDL_CONTROLLERBUTTONDOWN,t);
  if(active[SEL]&&active[START]&&!quitCombo){clearpad();quitCombo=1;memset(e,0,sizeof *e);e->type=SDL_QUIT;return 1;}
 }else if(type==SDL_CONTROLLERAXISMOTION){
  int a=e->caxis.axis,v=e->caxis.value;
  if(!mode&&a==0&&cfg.map[0][LL]==LEFT&&cfg.map[0][LR]==RIGHT){
    analog=v;return 1;
  }
  for(int dir=0;dir<2;dir++){
   int k=axiskey(a,dir);if(k<0)continue;
   int threshold=(a==2||a==3)?23000:((a>=4)?12000:15500);
   press(k,(dir?v:-v)>(active[k]?threshold*2/3:threshold),t);
  }
 }else return 1;
 syncKeys(t);return 0;
}
int SDL_PollEvent(SDL_Event*e){
 if(!nextPoll){
  nextPoll=dlsym(RTLD_NEXT,"SDL_PollEvent");
  if(!nextPoll)return 0;
#ifdef __aarch64__
  const char*verified=getenv("MW09_VERIFIED");
  if(verified&&!strcmp(verified,"1"))guest=(void(*)(unsigned,bool))(uintptr_t)0x4ec310;
#endif
  const char*path=getenv("MW09_CONFIG");
  int ok=readcfg(path?path:"mw09/profile.cfg");
  fprintf(stderr,"[MW09 pad] config=%d ready=%d layout=%d,%d,%d,%d\n",ok,!!guest,cfg.face[0],cfg.face[1],cfg.face[2],cfg.face[3]);
 }
 if(!guest||!e)return nextPoll(e);
 if(change(drive(),e))return 1;
 syncKeys(SDL_GetTicks());
 while(nextPoll(e)){if(handle(e,SDL_GetTicks()))return 1;}
 return 0;
}
