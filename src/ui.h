#pragma once
#include <math.h>
#include <stdarg.h>
#include "controls.h"
static SDL_Renderer *r;
static SDL_Window *w;
#define BG 0x0a101b
#define INK 0x101721
#define PANEL 0x17212f
#define FOCUS 0xd1fb4b
#define TEXT 0xf4f7ff
#define SUB 0xb5c6d8
#define SOFT 0x899db3
#define LINE 0x304357
#define AQUA 0x62e7d1
#define HOT 0xff9366
#define RGB(c) ((c)>>16)&255,((c)>>8)&255,(c)&255
static void pen(unsigned c){SDL_SetRenderDrawColor(r,RGB(c),255);}
static void box(int x,int y,int b,int h,unsigned c){SDL_Rect rect={x,y,b,h};pen(c);SDL_RenderFillRect(r,&rect);}
static void line(int x,int y,int x2,int y2,unsigned c){pen(c);SDL_RenderDrawLine(r,x,y,x2,y2);}
static void slash(int x,int y,int width,int h,int slant,unsigned color){
 pen(color);for(int i=0;i<h;i++){int dx=(h-1-i)*slant/h;SDL_RenderDrawLine(r,x+dx,y+i,x+dx+width-1,y+i);}
}
typedef struct {SDL_Rect src;int dx,dy,step;} Glyph;
static Glyph glyph[5][8800];
static SDL_Texture *atlas;
static int readfont(const char *file){
 FILE*f=fopen(file,"rb");if(!f)return 0;
 SDL_Surface*s=SDL_CreateRGBSurfaceWithFormat(0,1024,1024,32,SDL_PIXELFORMAT_ARGB8888);if(!s){fclose(f);return 0;}
 int x=0,y=0,h=0;
 for(int i=0;i<5;i++){
  unsigned n;if(fread(&n,4,1,f)!=1||n>300)goto fail;
  while(n--){
   unsigned ch;int16_t d[5];if(fread(&ch,4,1,f)!=1||ch>=8800||fread(d,2,5,f)!=5)goto fail;
   if(d[2]<0||d[2]>90||d[3]<0||d[3]>90)goto fail;
   if(x+d[2]+2>1024){x=0;y+=h+2;h=0;}if(y+d[3]>1024)goto fail;
   glyph[i][ch]=(Glyph){{x,y,d[2],d[3]},d[0],d[1],d[4]};
   for(int j=0;j<d[3];j++)for(int k=0;k<d[2];k++){
    int a=fgetc(f);if(a<0)goto fail;
    ((Uint32*)s->pixels)[(y+j)*s->pitch/4+x+k]=0xffffff|((unsigned)a<<24);
   }
   x+=d[2]+2;if(h<d[3])h=d[3];
  }
 }
 atlas=SDL_CreateTextureFromSurface(r,s);
 if(atlas)SDL_SetTextureBlendMode(atlas,SDL_BLENDMODE_BLEND);
fail:
 SDL_FreeSurface(s);fclose(f);return atlas!=NULL;
}
static unsigned rune(const char **ps){
 const unsigned char *p=(const unsigned char*)*ps;unsigned c=*p++;
 if(c>=192){int k=c>=224?2:1;c&=k==2?15:31;while(k--&&*p)c=c*64+(*p++&63);}
 *ps=(const char*)p;return c<8800?c:63;
}
static int width(int f,const char*s){int b=0;while(*s)b+=glyph[f][rune(&s)].step;return b;}
static void text(int f,int x,int y,unsigned col,const char*s){
 SDL_SetTextureColorMod(atlas,RGB(col));while(*s){
  Glyph g=glyph[f][rune(&s)];SDL_Rect to={x+g.dx,y+g.dy,g.src.w,g.src.h};
  if(to.w&&to.h)SDL_RenderCopy(r,atlas,&g.src,&to);x+=g.step;
 }
}
static void right(int f,int x,int y,unsigned col,const char*s){text(f,x-width(f,s),y,col,s);}
static void center(int f,int x,int y,unsigned col,const char*s){text(f,x-width(f,s)/2,y,col,s);}
static void fmt(int f,int x,int y,unsigned c,const char*pattern,...){
 char s[192];va_list v;va_start(v,pattern);vsnprintf(s,sizeof(s),pattern,v);va_end(v);text(f,x,y,c,s);
}
static void bg(void){pen(BG);SDL_RenderClear(r);}
static void header(const char*title,const char*sub){
 bg();for(int i=0;i<3;i++)slash(24+i*10,25,6,22,9,FOCUS);
 text(2,70,19,TEXT,title);right(0,615,27,AQUA,sub);box(24,65,592,1,LINE);
}
static void foot(const char*s){box(24,432,592,1,LINE);center(0,320,448,SUB,s);}
static void city(void){
 for(int i=0;i<138;i++){
  int v=18+i*43/138;
  box(0,i,640,1,((v-8)<<16)|((v+4)<<8)|(v+27));
 }
 for(int y=-55;y<=55;y++){
  int wx=(int)sqrt(55*55-y*y);
  if(y>1&&(y+2)%7<2)continue;
  line(499-wx,75+y,499+wx,75+y,0xff0000|((158-y)<<8)|91);
 }
 for(int j=0;j<2;j++){
  for(int i=0;i<32;i++){
   int x=332+i*12-j*5,y=120-((i*i*43+i*19+31*j)%53)+16*j;
   int b=9+(i*7%10);box(x,y,b,150-y,j?0x101928:0x28364a);
   if(i%5==1)box(x+3,y-12,2,12,0x293749);
   for(int k=3;k<20;k+=6)if((i+k)%4==1)box(x+2,y+k,b-4,1,0xf39260);
  }
 }
 for(int y=0;y<142;y++){if(y<98)line(0,y,330-y/2,y,0x101927);}
 for(int i=0;i<6;i++)slash(256+i*11,0,5,114,56,0x1b2939);
 box(0,114,640,42,0x101927);
 for(int i=0;i<40;i++){
  int x=491-i*3,b=5+i*7;
  line(x-b,114+i,x+b,114+i,i%3==1?0x1b293e:0x20334a);
  line(x-b,114+i,x-b+4,114+i,0x6bceca);
  line(x+b-4,114+i,x+b,114+i,0xff965d);
  if(i%10<6)line(x-i,114+i,x-i+1+i/4,114+i,TEXT);
 }
 for(int i=0;i<3;i++)slash(25+10*i,19,6,17,7,FOCUS);
 text(0,66,18,FOCUS,"NEED FOR SPEED");text(3,21,44,TEXT,"MOST WANTED");
 text(0,26,109,SUB,L("ЛАУНЧЕР   /   1.0","LAUNCHER   /   1.0"));box(0,154,640,2,LINE);
}
