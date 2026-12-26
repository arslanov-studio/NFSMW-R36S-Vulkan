#pragma once
#include <SDL2/SDL.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
static int english;
#define L(ru,en) (english?(en):(ru))
enum Source { A,B,X,Y,SEL,START,L1,R1,L2,R2,L3,R3,DU,DD,DL,DR,LU,LD,LL,LR,RU,RD,RL,RR,NS };
enum Action { OFF,GAS,BRAKE,LEFT,RIGHT,HAND,NITRO,GEARUP,GEARDN,VIEW,CAM,SLOW,RESET,ENTER,ESC,MAP,LIST,SMS,FAR,TRACK,DEL,ONE,TWO,THREE,FOUR,FIVE,SIX,SEVEN,EIGHT,NINE,ZERO,LETTER,NA=LETTER+26 };
static const char* const srcRU[]={"A","B","X","Y","Select","Start","L1","R1","L2","R2","L3","R3","Крест ↑","Крест ↓","Крест ←","Крест →","Л. стик ↑","Л. стик ↓","Л. стик ←","Л. стик →","П. стик ↑","П. стик ↓","П. стик ←","П. стик →"};
static const char* const actRU[]={"Не назначено","Газ","Тормоз / назад","Руль влево","Руль вправо","Ручник","Закись азота","Передача вверх","Передача вниз","Вид назад","Смена камеры","Замедление","Сброс • удержать","Enter","Esc","Карта","Чёрный список","SMS","Отдалить камеру","След. трек","Backspace","1","2","3","4","5","6","7","8","9","0"};
static const char* const srcEN[]={"A","B","X","Y","Select","Start","L1","R1","L2","R2","L3","R3","D-pad ↑","D-pad ↓","D-pad ←","D-pad →","L stick ↑","L stick ↓","L stick ←","L stick →","R stick ↑","R stick ↓","R stick ←","R stick →"};
static const char* const actEN[]={"Unassigned","Accelerate","Brake / reverse","Steer left","Steer right","Handbrake","Nitrous","Shift up","Shift down","Look back","Change camera","Speedbreaker","Reset car • hold","Enter","Esc","Map","Blacklist","SMS","Pull camera back","Next track","Backspace","1","2","3","4","5","6","7","8","9","0"};
#define srcname L(srcRU,srcEN)
#define actname L(actRU,actEN)
_Static_assert(sizeof srcRU==sizeof srcEN && sizeof srcEN/sizeof(*srcEN)==NS,"source count");
_Static_assert(sizeof actRU==sizeof actEN && sizeof actEN/sizeof(*actEN)==LETTER,"action count");
static const int dik[NA]={0,0xc8,0xd0,0xcb,0xcd,0x39,0x38,0x2a,0x1d,0x26,0x2e,0x9d,0x13,0x1c,1,0x32,0x30,15,0x19,0x14,14,2,3,4,5,6,7,8,9,10,11,
 30,48,46,32,18,33,34,35,23,36,37,38,50,49,24,25,16,19,31,20,22,47,17,45,21,44};
static const int defaults[2][NS]={
 {GAS,BRAKE,VIEW,CAM,ESC,ENTER,GEARUP,GEARDN,NITRO,HAND,RESET,SLOW,GAS,BRAKE,LEFT,RIGHT,GAS,BRAKE,LEFT,RIGHT,MAP,FAR,LIST,SMS},
 {ENTER,ESC,HAND,DEL,ESC,ENTER,ONE,TWO,SMS,GEARUP,OFF,OFF,GAS,BRAKE,LEFT,RIGHT,GAS,BRAKE,LEFT,RIGHT,GAS,BRAKE,LEFT,RIGHT}};
static const int widths[]={320,384,416,448,480,512,576,640,768,800,960,1024};
#define NRES (int)(sizeof(widths)/sizeof(*widths))
typedef struct {int vk,dist,res,cal,face[4],map[2][NS];} Config;
static Config cfg;
static void initcfg(void){
 cfg=(Config){.vk=1,.dist=220,.res=4,.face={1,0,3,2}};
 memcpy(cfg.map,defaults,sizeof(defaults));
}
static int readcfg(const char* path){
 initcfg();FILE*fp=fopen(path,"r");if(!fp)return 0;
 Config c=cfg; int n=fscanf(fp,"MW09 %d%d%d%d",&c.vk,&c.dist,&c.res,&c.cal);
 int used=0;
 for(int i=0;i<4;i++){
  if(fscanf(fp,"%d",&c.face[i])!=1||(unsigned)c.face[i]>3)break;
  used|=1<<c.face[i];
 }
 int ok=n==4&&used==15&&(unsigned)c.vk<2&&c.dist>=100&&c.dist<=400&&c.dist%10==0&&(unsigned)c.res<NRES&&(unsigned)c.cal<2;
 for(int j=0;j<2;j++)for(int i=0;i<NS;i++)if(fscanf(fp,"%d",&c.map[j][i])!=1||(unsigned)c.map[j][i]>=NA)ok=0;
 fclose(fp);if(ok)cfg=c;return ok;
}
static int writecfg(const char* path){
 char t[1024];if(snprintf(t,sizeof(t),"%s.new",path)>=(int)sizeof(t))return 0;
 FILE*f=fopen(t,"w");if(!f)return 0;
 fprintf(f,"MW09 %d %d %d %d\n",cfg.vk,cfg.dist,cfg.res,cfg.cal);
 for(int i=0;i<4;i++)fprintf(f,"%d%c",cfg.face[i],i==3?'\n':' ');
 for(int j=0;j<2;j++)for(int i=0;i<NS;i++)fprintf(f,"%d%c",cfg.map[j][i],i==NS-1?'\n':' ');
 int ok=!ferror(f)&&fflush(f)==0; if(ok)fsync(fileno(f));
 if(fclose(f))ok=0;
 if(ok&&!rename(t,path))return 1;
 unlink(t);return 0;
}
static int button(int b){
 if((unsigned)b<4){for(int i=0;i<4;i++)if(cfg.face[i]==b)return i;}
 static const int m[]={-1,-1,-1,-1,SEL,-1,START,L3,R3,L1,R1,DU,DD,DL,DR};
 return (unsigned)b<sizeof(m)/sizeof(*m)?m[b]:-1;
}
static int axiskey(int a,int side){
 static const int m[][2]={{LL,LR},{LU,LD},{RL,RR},{RU,RD},{-1,L2},{-1,R2}};
 return (unsigned)a<6?m[a][side]:-1;
}
static const char* namefor(int i,int menu){
 if(i>=LETTER){static char s[26][24];snprintf(s[i-LETTER],24,L("Клавиша %c","Key %c"),65+i-LETTER);return s[i-LETTER];}
 if(menu&&english&&i>=GAS&&i<=RIGHT)return ((const char*[]){"Up","Down","Left","Right"})[i-GAS];
 if(menu){if(i>=GAS&&i<=RIGHT)return ((const char*[]){"Вверх","Вниз","Влево","Вправо"})[i-GAS];
 if(i==HAND)return L("Пробел","Space");if(i==GEARUP)return "Shift";if(i==GEARDN)return "Ctrl";if(i==SMS)return "Tab";}
 return actname[i];
}
