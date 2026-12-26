#include "ui.h"

enum {HOME,MAPS,PICK,CAL,TEST,RESETMAP,ERR,LANGUAGE};
static int page,pos,sel,group,pick,calstep,faces[4],done,play,last=-1,axes[6],raw=-1,backPage,failed;
static const char *profile="mw09/profile.cfg",*errmsg;
static SDL_GameController*pad;
static int minmax(int v,int lo,int hi){return v<lo?lo:v>hi?hi:v;}
enum MovieMode { SKIP, PAL, NMOVIES };
static int movies=SKIP;
static const char *movieLabel[]={"Пропускать","PAL / NTSC"};
static const char *movieEN[]={"Skip","PAL / NTSC"};
static const char *movieValue[]={"skip","auto"};
static void readMovie(void){
 FILE *f=fopen("mw09/movies.cfg","r");
 if(!f)return;
 char word[24];
 if(fscanf(f,"%23s",word)==1){
   movies=(!strcmp(word,"auto")||!strcmp(word,"original"))?PAL:SKIP;
 }
 fclose(f);
}
static int writeMovie(void){
 const char* tmp="mw09/movies.cfg.new";
 FILE *f=fopen(tmp,"w");if(!f)return 0;
 int ok=fprintf(f,"%s\n",movieValue[movies])>0 && fflush(f)==0;
 if(ok)fsync(fileno(f));
 if(fclose(f))ok=0;
 if(ok && !rename(tmp,"mw09/movies.cfg"))return 1;
 unlink(tmp);return 0;
}
static void save(void){failed=!writecfg(profile)||!writeMovie();}
static int chosen,firstLanguage;
static int readLanguage(void){
 english=0;
 FILE *f=fopen("mw09/language.cfg","r");
 if(!f)return 0;
 char code[16],extra;
 int ok=fscanf(f,"%15s %c",code,&extra)==1 && (!strcmp(code,"ru")||!strcmp(code,"en"));
 fclose(f);
 if(ok)english=!strcmp(code,"en");
 return ok;
}
static int writeLanguage(int en){
 const char *tmp="mw09/language.cfg.new";
 FILE *fp=fopen(tmp,"w");
 if(!fp)return 0;
 int ok=fputs(en?"en\n":"ru\n",fp)>=0 && !fflush(fp);
 if(ok)fsync(fileno(fp));
 if(fclose(fp))ok=0;
 if(ok&&!rename(tmp,"mw09/language.cfg"))return 1;
 unlink(tmp);return 0;
}
static void openLanguage(int first){
 firstLanguage=first;chosen=english;page=LANGUAGE;
}
static void startPage(int haveLanguage,int controller){
 if(!haveLanguage)openLanguage(1);
 else page=!cfg.cal&&controller?CAL:HOME;
}
static void languageInput(int k,int controller){
 if(k==DU||k==DD||k==DL||k==DR||k==LU||k==LD||k==LL||k==LR){chosen^=1;return;}
 if(k==99||k==SEL||(k==B&&!firstLanguage)){
   failed=0;if(firstLanguage)done=1;else page=HOME;return;
 }
 // Before calibration the physical A may be either SDL face button.
 if(k!=START&&k!=A&&!(k==B&&firstLanguage))return;
 failed=!writeLanguage(chosen);
 if(failed)return;
 english=chosen;
 if(firstLanguage){pos=0;calstep=0;backPage=HOME;startPage(1,controller);}
 else page=HOME;
 firstLanguage=0;
}
static void languageScreen(void){
 int previous=english; english=chosen; bg();city(); english=previous;
 center(1,320,180,TEXT,"Язык лаунчера   /   Launcher language");
 for(int i=0;i<2;i++){
  int y=228+i*76,focused=chosen==i;
  box(35,y,570,64,focused?FOCUS:PANEL);
  text(1,56,y+19,focused?INK:AQUA,i?"EN":"RU");
  box(105,y+14,1,36,focused?BG:LINE);
  text(2,130,y+13,focused?INK:TEXT,i?"English":"Русский");
  if(focused)right(2,580,y+13,INK,"→");
 }
 center(4,320,391,SUB,chosen?"You can change this later in the main menu.":"Потом язык можно изменить в главном меню.");
 foot(firstLanguage?"↑ ↓   Выбор / Select       Start   Далее / Continue":
       L("↑ ↓  Выбор      A  Применить      B  Назад","↑ ↓  Select      A  Apply      B  Back"));
}
static void draw(void){
 char info[128];
 if(page==LANGUAGE)languageScreen();
 else if(page==HOME){
  bg();city();
  const char*names[]={L("СТАРТ","PLAY"),L("Графика","Renderer"),L("Дальность","Draw distance"),L("Разрешение","Resolution"),L("Видеоролики","Videos"),L("Управление","Controls"),L("Язык лаунчера","Launcher language")};
  for(int i=0;i<7;i++){
   int y=163+38*i,focus=pos==i;unsigned col=focus?INK:TEXT;
   box(24,y,592,34,focus?FOCUS:PANEL);if(!focus)box(24,y,4,34,i?LINE:FOCUS);
   text(1,43,y+4,col,names[i]);info[0]=0;
   if(i==0)strcpy(info,L("Запустить игру  →","Start game  →"));
   if(i==1)snprintf(info,sizeof info,"←   %s   →",cfg.vk?"Vulkan":"OpenGL ES");
   if(i==2)snprintf(info,sizeof info,"←   %d   →",cfg.dist);
   if(i==3)snprintf(info,sizeof info,"←   %d × %d   →",widths[cfg.res],widths[cfg.res]*3/4);
   if(i==4)snprintf(info,sizeof info,"←   %s   →",L(movieLabel,movieEN)[movies]);
   if(i==5)strcpy(info,L("Гонка и меню  →","Driving and menus  →"));
   if(i==6)strcpy(info,L("Русский  →","English  →"));
   right(1,596,y+4,focus?INK:(i==0?FOCUS:AQUA),info);
  }
  foot(L("↑ ↓  Выбор     ← →  Изменить     A  Открыть     B  Выход","↑ ↓  Select     ← →  Change     A  Open     B  Exit"));
 }else if(page==MAPS||page==PICK){
  int item=page==MAPS?sel:pick,total=page==MAPS?NS:NA;
  snprintf(info,sizeof(info),"%02d / %02d",item+1,total);
  header(page==MAPS?L("Управление","Controls"):L("Выбери действие","Choose an action"),info);
  if(page==MAPS){
   box(24,78,283,36,group?PANEL:FOCUS);box(311,78,305,36,group?FOCUS:PANEL);
   center(1,165,83,group?SUB:INK,L("L1    Гонка","L1    Driving"));center(1,463,83,group?INK:SUB,L("R1    Меню игры","R1    Game menus"));
  }else{
   text(1,28,83,AQUA,srcname[sel]);right(1,609,83,SUB,group?L("Меню игры","Game menus"):L("Гонка","Driving"));
  }
  int base=minmax(item-3,0,total-7);
  for(int j=0;j<7;j++){
   int i=j+base,y=126+j*38,focus=i==item;
   box(24,y,578,35,focus?FOCUS:PANEL);
   if(page==MAPS){
    text(1,40,y+5,focus?INK:TEXT,srcname[i]);right(1,585,y+5,focus?INK:AQUA,namefor(cfg.map[group][i],group));
   }else{
    text(1,40,y+5,focus?INK:TEXT,namefor(i,group));
    if(cfg.map[group][sel]==i)right(0,585,y+8,focus?INK:AQUA,L("НАЗНАЧЕНО","ASSIGNED"));
   }
  }
  box(610,126,5,263,LINE);box(610,126+base*263/total,5,7*263/total,FOCUS);
  center(0,320,401,SUB,page==MAPS?L("X  Проверить       Y  Калибровка       Select  Сброс","X  Test       Y  Calibrate       Select  Reset"):L("L1 / R1  По странице       ← / →  По разделам","L1 / R1  Page       ← / →  Category"));
  foot(page==MAPS?L("↑ ↓  Кнопка     A  Назначить     ← →  Сменить     B  Назад","↑ ↓  Button     A  Assign     ← →  Change     B  Back"):L("↑ ↓  Действие     A  Назначить     B  Отмена","↑ ↓  Action     A  Assign     B  Cancel"));
 }else if(page==CAL){
  header(L("Калибровка","Calibration"),L("КНОПКИ","BUTTONS"));
  center(1,320,101,SUB,L("Нажми на консоли кнопку с буквой","Press the highlighted button on your device"));
  for(int i=0;i<4;i++){
   int x=91+i*118;
   box(x,175,104,103,calstep==i?FOCUS:PANEL);
   center(3,x+52,198,calstep==i?INK:(calstep>i?AQUA:SOFT),srcname[i]);
   if(calstep>i)box(x,274,104,4,AQUA);
  }
  center(4,320,327,TEXT,L("Смотри на буквы на корпусе своей консоли.","Follow the letters printed on the buttons."));
  foot(L("Start  Пропустить      •      Повторная настройка в управлении","Start  Skip      •      Recalibrate later in Controls"));
 }else if(page==TEST){
  header(L("Проверка кнопок","Button test"),L("БЕЗ ЗАПУСКА","TEST MODE"));
  center(4,320,96,SUB,L("Нажми кнопку или отклони стик","Press a button or move a stick"));
  box(24,151,592,105,PANEL);
  center(2,320,184,FOCUS,last<0?L("Ожидание","Waiting for input"):srcname[last]);
  if(last>=0){
   text(1,35,292,SUB,L("Гонка","Driving"));right(1,605,292,TEXT,namefor(cfg.map[0][last],0));
   text(1,35,343,SUB,L("Меню","Game menus"));right(1,605,343,TEXT,namefor(cfg.map[1][last],1));
  }
  foot(L("Select + Start  Вернуться     •     Esc  Назад","Select + Start  Return     •     Esc  Back"));
 }else if(page==RESETMAP){
  header(L("Сброс кнопок","Reset controls"),group?L("МЕНЮ ИГРЫ","GAME MENUS"):L("ГОНКА","DRIVING"));
  center(1,320,190,TEXT,L("Восстановить стандартные назначения?","Restore default bindings?"));
  center(4,320,241,SUB,L("Изменится только выбранная вкладка.","Only the selected tab will change."));
  foot(L("A  Сбросить          B  Отмена","A  Reset          B  Cancel"));
 }else{
  header(L("Не удалось запустить","Launch failed"),"1.0");
  center(1,320,179,HOT,errmsg?errmsg:L("Ошибка запуска","Launch error"));
  center(4,320,242,TEXT,L("Подробности в nfsmw-vk/mw09-report.txt","See nfsmw-vk/mw09-report.txt for details"));
  foot(L("B  Закрыть       Start  Закрыть","B  Close       Start  Close"));
 }
 if(failed){box(0,433,640,47,INK);center(0,320,448,HOT,page==LANGUAGE?(chosen?"Cannot save language. Check the SD card.":"Не удалось сохранить язык. Проверь карту."):L("Ошибка сохранения. Проверь свободное место на карте.","Could not save. Check the free space on your card."));}
 SDL_RenderPresent(r);
}
static void input(int k){
 if(k<0)return;
 if(page==LANGUAGE){languageInput(k,pad!=NULL);return;}
 if(page==ERR){if(k==B||k==START||k==A||k==SEL)done=1;return;}
 if(page==TEST){
  last=k;
  if(k==99||(pad&&SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_BACK)&&SDL_GameControllerGetButton(pad,SDL_CONTROLLER_BUTTON_START)))page=MAPS;
  return;
 }
 if(page==CAL){
  if(k==START||k==99){cfg.cal=1;page=backPage;save();return;}
  if(raw<0||raw>=4)return;
  for(int i=0;i<calstep;i++)if(faces[i]==raw)return;
  faces[calstep++]=raw;
  if(calstep==4){memcpy(cfg.face,faces,sizeof(faces));cfg.cal=1;page=backPage;save();}
  return;
 }
 if(k==99)k=B;
 if(k==LU)k=DU;if(k==LD)k=DD;if(k==LL)k=DL;if(k==LR)k=DR;
 int dy=(k==DD)-(k==DU),dx=(k==DR)-(k==DL);
 if(page==HOME){
  if(k==START||(k==A&&pos==0)){save();if(!failed){play=done=1;}return;}
  if(k==B){save();done=1;return;}
  if(dy)pos=(pos+dy+7)%7;
  if(pos==6&&(k==A||dx)){openLanguage(0);return;}
  if(k==A&&pos==5){page=MAPS;return;}
  if(k==A)dx=1;
  if(dx){
   if(pos==1)cfg.vk^=1;
   if(pos==4)movies=(movies+dx+NMOVIES)%NMOVIES;
   if(pos==2)cfg.dist=minmax(cfg.dist+dx*10,100,400);
   if(pos==3)cfg.res=minmax(cfg.res+dx,0,NRES-1);
  }
 }else if(page==MAPS){
  if(dy)sel=(sel+dy+NS)%NS;
  if(k==B){page=HOME;save();}
  if(k==L1||k==R1)group=k==R1;
  if(k==A){pick=cfg.map[group][sel];page=PICK;}
  if(k==X){page=TEST;last=-1;}
  if(k==Y){calstep=0;backPage=MAPS;page=CAL;}
  if(k==SEL)page=RESETMAP;
  if(dx)cfg.map[group][sel]=(cfg.map[group][sel]+dx+NA)%NA;
 }else if(page==PICK){
  if(dy)pick=(pick+dy+NA)%NA;
  if(k==L1||k==R1)pick=minmax(pick+(k==R1?7:-7),0,NA-1);
  if(dx>0)pick=pick<ENTER?ENTER:pick<ONE?ONE:pick<LETTER?LETTER:0;
  if(dx<0)pick=pick>LETTER?LETTER:pick>ONE?ONE:pick>ENTER?ENTER:pick>0?0:LETTER;
  if(k==A){cfg.map[group][sel]=pick;page=MAPS;save();}
  if(k==B)page=MAPS;
 }else if(page==RESETMAP){
  if(k==A){memcpy(cfg.map[group],defaults[group],sizeof(cfg.map[group]));save();}
  if(k==A||k==B)page=MAPS;
 }
}
static int key(int s){
 switch(s){case SDLK_UP:return DU;case SDLK_DOWN:return DD;case SDLK_LEFT:return DL;case SDLK_RIGHT:return DR;
 case SDLK_RETURN:return A;case SDLK_ESCAPE:return 99;case SDLK_x:return X;case SDLK_y:return Y;
 case SDLK_q:return L1;case SDLK_e:return R1;case SDLK_BACKSPACE:return SEL;case SDLK_SPACE:return START;}
 return -1;
}
static void connect(void){
 if(pad)return;
 for(int i=0;i<SDL_NumJoysticks();i++)if(SDL_IsGameController(i)&&(pad=SDL_GameControllerOpen(i)))break;
}
static void event(SDL_Event*e){
 raw=-1;
 if(e->type==SDL_QUIT){done=1;return;}
 if(e->type==SDL_CONTROLLERDEVICEADDED)connect();
 if(e->type==SDL_CONTROLLERDEVICEREMOVED&&pad&&!SDL_GameControllerGetAttached(pad)){
  SDL_GameControllerClose(pad);pad=NULL;connect();memset(axes,0,sizeof axes);
 }
 if(e->type==SDL_CONTROLLERBUTTONDOWN){raw=e->cbutton.button;input(button(raw));}
 if(e->type==SDL_KEYDOWN){int k=key(e->key.keysym.sym);if(!e->key.repeat||k>=DU)input(k);}
 if(e->type==SDL_CONTROLLERAXISMOTION){
  int i=e->caxis.axis,v=e->caxis.value;if(i>=6)return;
  int dir=v>20000?1:v< -20000?-1:abs(v)<11000?0:axes[i];
  if(dir!=axes[i]){axes[i]=dir;if(dir)input(axiskey(i,dir>0));}
 }
}
extern void testUI(void);
int main(int argc,char**argv){

 readcfg(profile);readMovie();int haveLanguage=readLanguage();
 if(argc==2&&!strcmp(argv[1],"--options")){
  if(!readcfg(profile))return 3;
  int b=widths[cfg.res];printf("%s %d %dx%d\n",cfg.vk?"vulkan":"gles",cfg.dist,b,b*3/4);return 0;
 }
 if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER|SDL_INIT_EVENTS)){fprintf(stderr,"SDL init %s\n",SDL_GetError());return 3;}
 SDL_ShowCursor(SDL_DISABLE);SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"linear");
 if(access("gamecontrollerdb.txt",R_OK)==0)SDL_GameControllerAddMappingsFromFile("gamecontrollerdb.txt");
 connect();
 if(pad){char*map=SDL_GameControllerMapping(pad);fprintf(stderr,"[09] mapping %s\n",map?map:"?");SDL_free(map);}
 else fprintf(stderr,"[09] No SDL controller, keyboard enabled\n");
 Uint32 flags=SDL_WINDOW_FULLSCREEN_DESKTOP;
#ifdef UI_TEST
 flags=SDL_WINDOW_HIDDEN;
#endif
 w=SDL_CreateWindow("Most Wanted   /   1.0",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,640,480,flags);
 if(w)r=SDL_CreateRenderer(w,-1,0);
 if(w&&!r)r=SDL_CreateRenderer(w,-1,SDL_RENDERER_SOFTWARE);
 if(!r||!readfont("mw09/font.bin")){fprintf(stderr,"[09] render %s\n",SDL_GetError());SDL_Quit();return 3;}
 SDL_RenderSetLogicalSize(r,640,480);
 startPage(haveLanguage,pad!=NULL);
 if((argc==3||argc==4)&&!strcmp(argv[1],"--error")){page=ERR;errmsg=argv[english&&argc==4?3:2];}
#ifdef UI_TEST
 testUI();
#else
 draw();SDL_Event e;
 while(!done){if(SDL_WaitEventTimeout(&e,80)){
   int changed=0;do{event(&e);if(e.type==SDL_CONTROLLERBUTTONDOWN||e.type==SDL_KEYDOWN||e.type==SDL_CONTROLLERAXISMOTION||e.type==SDL_WINDOWEVENT)changed=1;}while(!done&&SDL_PollEvent(&e));
   if(changed&&!done)draw();
 }}
 if(play){bg();center(2,320,190,FOCUS,L("Запуск игры","Starting game"));center(4,320,250,SUB,L("Первая подготовка займёт немного времени.","The first launch may take a moment."));SDL_RenderPresent(r);SDL_Delay(150);}
#endif
 if(pad)SDL_GameControllerClose(pad);SDL_DestroyTexture(atlas);SDL_DestroyRenderer(r);SDL_DestroyWindow(w);SDL_Quit();return play?0:10;
}
