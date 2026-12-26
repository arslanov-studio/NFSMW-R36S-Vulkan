#define UI_TEST
#include "main.c"
#include <assert.h>
static void snap(char*file){
 draw();SDL_Surface *s=SDL_CreateRGBSurfaceWithFormat(0,640,480,32,SDL_PIXELFORMAT_ARGB8888);
 assert(!SDL_RenderReadPixels(r,NULL,SDL_PIXELFORMAT_ARGB8888,s->pixels,s->pitch));
 assert(!SDL_SaveBMP(s,file));SDL_FreeSurface(s);
}
void testUI(void){
 profile="test.cfg";initcfg();calstep=0;
 unlink("mw09/language.cfg");
 startPage(readLanguage(),1);
 assert(page==LANGUAGE&&firstLanguage&&!chosen);
 snap("language.bmp");input(DD);assert(chosen==1);snap("language-en.bmp");
 languageInput(START,1);assert(page==CAL&&english);
 snap("cal.bmp");
 int ids[]={1,0,3,2};
 for(int i=0;i<4;i++){SDL_Event e={.type=SDL_CONTROLLERBUTTONDOWN};e.cbutton.button=ids[i];event(&e);}
 assert(page==HOME&&cfg.cal);snap("home.bmp");
 Config old=cfg;int oldMovie=movies;
 english=0;startPage(readLanguage(),1);assert(english==1&&page==HOME);
 input(DU);assert(pos==6);input(A);assert(page==LANGUAGE&&!firstLanguage);
 input(DL);input(B);assert(english&&page==HOME);
 input(A);input(DU);input(A);assert(!english&&page==HOME&&cfg.cal);snap("ru.bmp");
 assert(readLanguage()&&!english);assert(memcmp(&old,&cfg,sizeof cfg)==0&&movies==oldMovie);
 input(A);input(DD);input(A);assert(english&&page==HOME&&cfg.cal);input(DD);assert(pos==0);
 assert(!strcmp(namefor(GAS,1),"Up")&&!strcmp(namefor(GAS,0),"Accelerate"));
 assert(!strcmp(srcname[RR],"R stick →"));
 assert(!strcmp(namefor(LETTER+25,0),"Key Z"));
 for(int m=0;m<2;m++)for(int j=0;j<NA;j++)assert(width(1,namefor(j,m))<345);
 input(DD);input(DR);input(DD);input(DR);input(DD);input(DR);input(DD);assert(pos==4);
 int orig=movies;input(DR);assert(movies==(orig+1)%NMOVIES);save();
 movies=orig;readMovie();assert(movies==(orig+1)%NMOVIES);
 input(DL);assert(movies==orig);save();snap("movies.bmp");
 for(int i=0;i<NMOVIES;i++){
   movies=i;save();movies=-1;readMovie();assert(movies==i);
   input(DR);assert(movies==(i+1)%NMOVIES);input(DL);assert(movies==i);
 }
 assert(NMOVIES==2);
 FILE*legacy=fopen("mw09/movies.cfg","w");assert(legacy);fputs("original\n",legacy);fclose(legacy);
 movies=SKIP;readMovie();assert(movies==PAL);save();english=0;snap("fast-ru.bmp");english=1;snap("fast-en.bmp");
 movies=orig;save();
 input(DD);input(A);
 assert(cfg.vk==0&&cfg.dist==230&&cfg.res==5&&page==MAPS);snap("maps.bmp");
 input(A);input(DD);input(A);assert(cfg.map[0][A]==BRAKE);
 input(R1);input(A);input(DR);input(DR);snap("pick.bmp");input(A);
 assert(cfg.map[1][A]==LETTER);input(B);initcfg();assert(readcfg(profile)&&cfg.map[1][A]==LETTER&&cfg.map[0][A]==BRAKE);
 input(A);input(SEL);input(A);assert(cfg.map[1][A]==ENTER);input(X);input(L1);snap("test.bmp");
 input(99);assert(page==MAPS);input(B);
 initcfg();cfg.cal=1;save();
 errmsg="Check Vulkan files and free space";page=ERR;snap("err.bmp");
 initcfg();FILE*f=fopen("mw09/language.cfg","w");assert(f);fputs("xx",f);fclose(f);
 startPage(readLanguage(),0);assert(page==LANGUAGE);
 chosen=0;languageInput(A,0);assert(page==HOME&&!english&&readLanguage());
 assert(writeLanguage(1));puts("Language, persistence, calibration, movie mode and remapping PASS");done=1;
}
