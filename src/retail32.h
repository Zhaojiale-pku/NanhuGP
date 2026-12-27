#pragma once
#include "series32.h"
// 首页、车库、故事与赛程使用同一组选择和确认语义。
namespace Game32 {
using namespace Ink31;
using namespace Tour32;
// 暂停时换档，保留本场外观。回到车库或开新一场时按当前档案重新检查。
int palette33(){
 int n=progress.coloursOpen();
 if(n<7&&championPaint29())n=7;
 return n;
}
void validatePaint(){
 if(Tour32::active()||inTour32||archivePlay||Rally::active)return;
 progress.load();
 if(paint<0||(paint>=progress.coloursOpen()&&paint>=palette33()))paint=0;
}
// 首页只有三个模式。保留原有赛道、车型和存档编号，章节与联赛均由下一级进入。
constexpr int homeChoice[]={0,2,6};
constexpr const char* homeName[]={"竞技","剧情","拉力赛"};
constexpr const char* homeCode[]={"CIRCUIT","STORY","RALLY"};
constexpr int mainRows=int(size(homeChoice));
static_assert(mainRows==3&&size(homeName)==mainRows&&size(homeCode)==mainRows);
constexpr Panel shelves[]={Stories33,Passages33,CupPage};
constexpr const char* shelfNames[]={"故事章节","中国行迹","山海来信"};
int storyShelf=0;
bool inStories(){return panel==Stories33||panel==Passages33||panel==CupPage;}
constexpr int garageLast=8;
constexpr float homeHeight=118,garageHeight=59;
float homeLine(int i){return 242.f+i*138;}
float storyTabX(int i){return 467.f+i*286;}
constexpr float storyTabY=52,storyTabW=260,storyTabH=78;
constexpr int garageRows101=(models+2)/3;
int story33=0,league33=0,carCursor33=0;
constexpr int storyCards33[]={0,1,2,3,12};
constexpr const char* storyTitle33[]={"吊销的驾驶证","穿过风暴","夜雨送电","回家的路","云开一线"};
constexpr const char* episode33[]={"南湖东站    /    夜雨高速","北岭机场    /    重装空投    ·    架空故事","北岭山口    /    风暴护送    ·    架空故事","云岭上游    /    逆流救援","汶川地震救援    /    二〇〇八年五月"};
constexpr const char* dispatch33[]={"追逐列车","重装投送","物资护送","山洪救援","空降救援"};
constexpr const char* synopsis33[]={
 "她说，追上这班车，她就回头。雨夜里的他当了真，却忘了有人盼他平安回家。",
 "把坦克开进运输机。尾舱门再度打开时，七号车正等着你为它开路。",
 "风暴里，村外只剩一盏灯。把最后一台发电机送到救护站。",
 "洪水漫过了门槛。沿着山路往上开，接爸妈一起回家。",
 "从五千米高空穿过云层。落地后，向废墟深处的敲击声靠近。"};
constexpr const char* rideTitle33[]={"一封平安","窑火","第一台泵","一声长笛","有票","江上的信","山腰的光","高原来信"};
constexpr const char* ridePlace33[]={"河西驿道","徽州夜渡","汉阳机厂","陇山煤线","秦岭慢车","江汉客专","峡江救援","雪域航路"};
constexpr const char* transit33[]={"驿马","瓷器马车","蒸汽机","蒸汽火车","绿皮火车","高速列车","直升机","运输机"};
constexpr const char* rideLine33[]={"沿河西驿道疾行，把平安的消息送往下一站。","护住车上的瓷器。天色渐暗，前面就是渡口。","炉膛烧红了，盯紧压力表，让机厂的泵转起来。","听汽笛响彻山谷，把煤车带过长坡。","沿秦岭慢行，停稳在每一个等人的站台。","窗外江风正起，稳稳地把旅客带到下一站。","贴着山腰飞，在峡江上空循光寻找救援地点。","越过雪线。越接近目的地，越要稳住机翼。"};
constexpr int leagueMaps33[][3]={{0,1,0},{2,3,4},{1,3,5},{6,7,8},{9,10,11}};
int currentCup33(){
 if(!cup.running)return league33;
 return cup.campus?4:cup.highSpeed?3:cup.nocturne?2:cup.extreme?1:0;
}
int selectZone33(int zone){return groups33[zone][min(position33(cursorTrack),amount33[zone]-1)];}
int historyFirst33(){return historyRow/6*6;}
constexpr const char* hours[]={"破晓","日出","正午","金色午后","日落","深夜"};
constexpr const char* skies[]={"晴空","多云","阵雨","浓雾","飘雪","暴雨"};
constexpr const char* seasons[]={"春季","夏季","秋季","冬季"};
constexpr const char* skyNote[]={"晴空下路面抓地稳定。","云层柔化光线，弯道明暗差异减弱。","湿路需要更长的刹车距离。","视距缩短，留意路侧方向牌。","路面抓地变弱，建议入弯提前收油。","雨幕更密，入弯前提前刹车。"};
int row=0,menuIndex=0,exitRow=0,previousChoice=-1;
float changed=0,tipUntil=0;
string info;
constexpr int keyPhone=VK_F12;
int clampStep(int i,int d,int count){return (i+d%count+count)%count;}
void tip(string t){info=t;tipUntil=clockT+2.4f;}
int paintCode(int model,int livery){return livery>0?paints[livery-1]:cars[model].paint;}
void home(int id){
 auto it=find(begin(homeChoice),end(homeChoice),id);
 menuIndex=it==end(homeChoice)?0:int(it-begin(homeChoice));
 lobby=true;choice=homeChoice[menuIndex];phase=Menu;panel=Home;fromTitle=false;help=false;
 tipUntil=0;Front31::question=false;row=0;
}
void enter(){
 progress.load();validatePaint();
 home(0);storyShelf=0;selecting=clamp(progress.last,0,15);
}
void restore(){
 if(Tour32::active())Tour32::reset();
}
void openTour(int at){
 lobby=false;panel=CupPage;storyShelf=2;choice=2;menuIndex=1;phase=Menu;selecting=clamp(at,0,15);tipUntil=0;
}
void garage(bool reset=false){
 lobby=false;fromTitle=false;garageEnter();if(reset)row=0;
}
void records(bool initial){
 if(initial){Legacy34::opened=false;historyRow=pick;historyColumn=style==2?1:style>=3?style-1:style;}
 lobby=false;browse();tipUntil=0;
}
void lists(bool book){
 fromBook=book;cursorTrack=routeId;panel=Courses;tipUntil=0;
}
void routeSelect(){
 changeTrack(cursorTrack);garageEnter();if(!test)savePreferences();
 if(fromBook)records(false);
}
void selectCamera(int n){
 auto& car=studio33(pick);
 car.camera(n,orbitYaw,orbitHeight,orbitRadius);
 if(n==2){orbitYaw=1.963f;orbitHeight=.52f;orbitRadius=7.33f;}
 if(n==3){orbitYaw=-.40f;orbitHeight=1.34f;orbitRadius=7.34f;}
 if(n==4){orbitYaw=0;orbitHeight=1.1f;}
}
void studio(){
 garage();panel=Showroom;orbitDrag=false;studio33(pick).clean=false;selectCamera(0);
}
void nextCar(int step){
 pick=clampStep(pick,step,playable31);paint=0;garageEnter();
}
void changeColour(int d){
 paint=clampStep(paint,d,palette33());garageEnter();
}
void launch(){
 lobby=false;panel=Home;exitRow=0;tipUntil=0;go();
 if(!test)savePreferences();
}
void index33(Panel p){
 lobby=false;panel=p;phase=Menu;tipUntil=0;cupReset=false;
 if(p==Garage33)carCursor33=pick;
}
void selectStory33(int id){
 story33=id;storyShelf=0;choice=2;panel=Home;lobby=false;fromTitle=false;tipUntil=0;
 if(id==0){fromTitle=true;startStory();}
 else if(id==4)mayStart22();
 else{fieldSlot22=id==2;dispatch(id);}
}
void continueCup33(){
 if(!cup.running){
  changeTrack(leagueMaps33[league33][0]);cup.start();
  // 第一站和夜赛共用飞越六楼，赛历由所选联赛固定，不能只按第一站反推。
  cup.extreme=league33==1;cup.nocturne=league33==2;
  cup.highSpeed=league33==3;cup.campus=league33==4;cup.store();
 }
 league33=currentCup33();lobby=false;exitRow=0;leagueRace();
}
void leaveCup33(){
 garageEnter();panel=Series33;exitRow=0;cupReset=false;
}
void shelf(int page){
 storyShelf=clampStep(page,0,int(size(shelves)));
 choice=2;menuIndex=1;phase=Menu;fromTitle=false;
 index33(shelves[storyShelf]);
 if(panel==CupPage&&selecting<0)selecting=clamp(progress.last,0,15);
}
void returnStory(int part){
 if(part>=0)story33=clamp(part,0,4);
 shelf(part<0?1:0);
}
void openLeague(){
 choice=0;menuIndex=0;row=garageLast;
 league33=currentCup33();index33(Series33);
}
void activate(){
 switch(choice){
 case 0:garage(true);break;
 case 2:shelf(storyShelf);break;
 case 6:Rally::enter();break;
 }
}
void applyGarage(int d,bool accept=false){
 if(!d)d=1;
 switch(row){
  case 0:if(accept)launch();else nextCar(d);break;
  case 1:if(accept)index33(Garage33);else nextCar(d);break;
  case 2:if(accept)lists(false);else {cursorTrack=clampStep(routeId,d,trackCount);fromBook=false;routeSelect();}break;
  case 3:style=clampStep(style,d,5);garageEnter();break;
  case 4:
   if(style==0)difficulty=clampStep(difficulty,d,4);
   else{ghostOn=!ghostOn;if(!test)savePreferences();}
   break;
  case 5:openClimate();break;
  case 6:changeColour(d);break;
  case 7:records(true);break;
  case 8:openLeague();break;
 }
}
void afterChoice(int i){
 bool again=(i==1&&won)||(!i&&Tour32::active()&&!won);
 if(championship){
  if(i==0&&cup.running&&!mixed29)continueCup33();else leaveCup33();
  return;
 }
 if(Tour32::active()){
  if(i==1&&!won){Tour32::reset();openTour(selecting);return;}
  if(i==0&&won){
   int follow=Tour32::next();Tour32::reset();openTour(follow);
  }else if(again)Tour32::start(entered);
  else{Tour32::reset();openTour(selecting);}
 }else if(i<2)launch();else garage();
 exitRow=0;
}
bool controls(){
 if(Rally::active)return false;
 progress.load();
 if(phase==Menu){
  int beforePaint=paint;validatePaint();
  if(beforePaint!=paint)me.color=cars[pick].paint;
 }
 int x=xInput(),y=yInput();bool ok=tap(VK_RETURN),esc=tap(VK_ESCAPE)||tap('Q');
 if(tap(VK_F11)&&!test&&phase==Menu){toggleFull();return true;}
 if(lobby){
  for(int i=0;i<mainRows;i++)if(choice==homeChoice[i])menuIndex=i;
  if(Front31::answer())return true;
  if(tap(VK_F6)){home(6);activate();return true;}
  if(tap('B')){shelf(0);return true;}
  if(tap(VK_F3)||tap(VK_F4)||tap(VK_F5)){
   story33=tap(VK_F3)?1:tap(VK_F4)?3:4;shelf(0);return true;
  }
  if(tap('H')||tap(VK_TAB)){garage();help=true;fromTitle=true;return true;}
  if(tap(VK_F1)||tap('X')){home(0);studio();return true;}
  if(tap('O')){Pit31::open();return true;}
  if(y||x){menuIndex=clampStep(menuIndex,y?y:x,mainRows);choice=homeChoice[menuIndex];}
  if(ok||tap(VK_SPACE))activate();
  return true;
 }
 if(help)return false;
 if(archivePlay)return false;
 if(phase==Pause){
  if(tap('Q')&&pad.held(XINPUT_GAMEPAD_B)){phase=previous;return true;}
  if(championship&&(tap('Q')||(tap('R')&&cupMode29!=speedLimit))){leaveCup33();return true;}
  if(tap('Q')&&Tour32::active()){Tour32::reset();openTour(selecting);return true;}
  if(tap('R')&&Tour32::active()){Tour32::start(entered);return true;}
  return false;
 }
 if(phase==Finish){
  if(parade23.on()){
   if(ok||tap(VK_SPACE)||esc)parade23.left=0;
   return true;
  }
  if(esc){afterChoice(2);return true;}
  if(tap('R')){afterChoice(Tour32::active()&&!won?0:1);return true;}
  if(x||y){
   exitRow=Tour32::active()?clampStep(exitRow,x?x:y,3):exitRow?0:2;
  }
  if(ok)afterChoice(exitRow);
  return true;
 }
 if(phase!=Menu)return false;
 if(inStories()){
  if(esc){home(2);return true;}
  // 所有书签沿横向切换，上下始终只改变当前列表里的项目。
  int shift=x?x:tap('L')?-1:tap('O')?1:0;
  if(shift){shelf(storyShelf+shift);return true;}
  if(panel==CupPage){
   int volume=tap(VK_PRIOR)?-1:tap(VK_NEXT)?1:0;
   if(volume)selecting=clampStep(selecting/4,volume,4)*4+selecting%4;
   if(y)selecting=clampStep(selecting,y,16);
   if(ok||tap(VK_SPACE)){
    if(progress.ready(selecting)){exitRow=0;Tour32::start(selecting);}
    else tip("还需要 "+to_string(need[selecting/4]-progress.total())+" 颗星才能开启下一章。");
   }
  }else{
   bool journeys=panel==Passages33;
   int &cur=journeys?ride:story33;
   cur=clampStep(cur,y,journeys?8:5);
   if(ok||tap(VK_SPACE)){
    if(journeys){panel=Home;eraStart();}else selectStory33(story33);
   }
  }
  return true;
 }
 if(panel==Garage33){
  if(esc||tap(VK_F2)){panel=Home;return true;}
  if(x){
   int col=clampStep(carCursor33/garageRows101,x,3);
   carCursor33=min(models-1,col*garageRows101+carCursor33%garageRows101);
  }
  if(y)carCursor33=clampStep(carCursor33,y,models);
  if(tap(VK_HOME))carCursor33=0;
  if(tap(VK_END))carCursor33=models-1;
  if(ok||tap('I')||tap('X')){
   if(carCursor33!=pick){pick=carCursor33;paint=0;}
   garageEnter();row=1;
   if(tap('I')||tap('X'))studio();
   if(!test)savePreferences();
  }
  return true;
 }
 if(panel==Series33){
  if(esc||tap('C')){if(cupReset)cupReset=false;else{garage();row=garageLast;}return true;}
  if(cup.running&&tap('R')){
   if(cupReset){cup.running=false;cup.completed=0;cup.store();cupReset=false;}
   else cupReset=true;
   return true;
  }
  if(cupReset){cupReset=false;return true;}
  if(!cup.running){
   if(y)league33=clampStep(league33,y,5);
   if(x){nextCar(x);panel=Series33;}
   if(tap('Z')||tap('X'))difficulty=(difficulty+1)%4;
   if(tap('O'))Pit31::open();
  }
  if(ok||tap(VK_SPACE))continueCup33();
  return true;
 }
 if(panel==Showroom){
  auto& car=studio33(pick);
  if(esc||tap('I')){panel=Home;orbitDrag=false;car.clean=false;return true;}
  for(int i=0;i<5;i++)if(tap('1'+i)){selectCamera(i);return true;}
  if(ok||tap('C'))selectCamera((car.shot+1)%5);
  if(tap('R'))selectCamera(0);
  if(tap('N'))applyClimate(clockSlot==5?2:5,skyType,season);
  if(tap(VK_SPACE)||tap(VK_TAB))car.clean=!car.clean;
  if(tap('X')||x){
   int shot=car.shot;bool clean=car.clean;
   if(x)nextCar(x);else changeColour(1);
   panel=Showroom;selectCamera(shot);studio33(pick).clean=clean;
  }
  orbitRadius=clamp(orbitRadius+.35f*y,3.5f,8.f);
  return true;
 }
 if(panel==Courses){
  if(esc||tap('T')){if(fromBook)records(false);else panel=Home;return true;}
  if(x)cursorTrack=selectZone33(clampStep(group33(cursorTrack),x,6));
  if(y){
   int z=group33(cursorTrack),n=position33(cursorTrack)+y;
   if(n<0){z=clampStep(z,-1,6);n=amount33[z]-1;}
   if(n>=amount33[z]){z=clampStep(z,1,6);n=0;}
   cursorTrack=groups33[z][n];
  }
  if(ok)routeSelect();return true;
 }
 if(panel==Conditions){
  if(esc){redCampus=savedWorld>=2000;applyClimate(savedWorld/10%10,savedWorld%10,savedWorld/100%10);panel=Home;return true;}
  if(ok||tap('E')){panel=Home;if(!test)savePreferences();return true;}
  climateRow=clampStep(climateRow,y,4);if(x)cycleClimate(x);return true;
 }
 if(panel==History){
  namespace L=Legacy34;
  if(tap('V')&&!L::rows.empty()){L::opened=!L::opened;tipUntil=0;return true;}
  if(L::opened){
   if(esc||tap('L')){L::opened=false;tipUntil=0;return true;}
   int n=int(L::rows.size());
   if(tap(VK_NEXT)||tap(VK_PRIOR)||x)L::selected=clampStep(L::first()/7,tap(VK_NEXT)?1:tap(VK_PRIOR)?-1:x,(n+6)/7)*7;
   if(y)L::selected=clampStep(L::selected,y,n);
   if(ok&&!L::play())tip("本条仅保留成绩，没有可播放的轨迹。");
   return true;
  }
  if(esc||tap('L')){panel=Home;row=7;return true;}
  if(tap('T')||tap('X')){lists(true);return true;}
  if(tap(VK_NEXT)||tap(VK_PRIOR))historyRow=clampStep(historyFirst33()/6,tap(VK_NEXT)?1:-1,(models+5)/6)*6;
  historyRow=clampStep(historyRow,y,models);historyColumn=clampStep(historyColumn,x,4);
  if(ok&&!startClip())tip("暂无影车。用这辆车完成对应赛制，留下第一条轨迹。");
  return true;
 }
 if(esc){home(0);return true;}
 if(tap('H')){help=true;return true;}
 if(tap('M')){music=!music;return true;}
 if(tap('O')){Pit31::open();return true;}
 if(tap(VK_F2)){index33(Garage33);return true;}
 if(tap(VK_F1)){pick=ferrari458;paint=0;garageEnter();studio();return true;}
 if(tap('I')){studio();return true;}
 if(tap('B')){shelf(0);return true;}
 if(tap('U')){redCampus=!redCampus;tip(redCampus?"校园已切换至红墙新貌":"校园已切换至白墙旧貌");if(!test)savePreferences();return true;}
 if(tap('N')){applyClimate(clockSlot==5?2:5,skyType,season);return true;}
 if(tap('Y')){applyClimate(clockSlot,(skyType+1)%6,season);return true;}
 if(tap(VK_F9)){showLights=!showLights;resetShow();tip(showLights?"灯光秀已开启":"灯光秀已关闭");return true;}
 if(tap('C')){openLeague();return true;}
 if(tap('L')){records(true);return true;}
 if(tap('T')||tap(VK_TAB)){lists(false);return true;}
 if(tap('E')){openClimate();return true;}
 if(tap('G')){ghostOn=!ghostOn;if(!test)savePreferences();return true;}
 if(tap('F')){assist=!assist;return true;}
 if(tap('Z')){difficulty=(difficulty+1)%4;return true;}
 if(tap('X')){changeColour(1);return true;}
 if(tap(VK_SPACE)){launch();return true;}
 if(y)row=clampStep(row,y,garageLast+1);
 if(x||ok)applyGarage(x,ok);
 return true;
}
float setupLine(int i){return i?222+(i-1)*64.f:760.f;}
float listLine(int i){return 249.f+i*55.f;}
float chapterLine33(bool times,int i){return (times?215.f:244.f)+i*(times?65.f:94.f);}
float carLine33(int i){return garageRows101>11?191.f+i*49.f:196.f+i*51.f;}
float eventLine(int i){return 261.f+i*122.f;}
int tabPage(){return panel==Courses?group33(cursorTrack):selecting/4;}
bool point(bool click,float wheel){
 if(help||archivePlay)return false;
 auto put=[](int k){pressed[k]=true;};
 auto press=[&](float a,float b,float c,float d,int k){
  if(!click||!over(a,b,c,d))return false;
  put(k);return true;
 };
 if(lobby&&Front31::question){Front31::pointExit(click);return true;}
 if(phase==Drive||phase==Start||parade23.on()){
  if(click)put(parade23.on()?VK_RETURN:VK_ESCAPE);
  return true;
 }
 if(phase==Finish){
  if(Tour32::active()){
   for(int i=0;i<3;i++)if(press(701+275*i,781,270,86,VK_RETURN))exitRow=i;
  }else{
   if(press(970,781,265,86,VK_RETURN))exitRow=0;
   if(press(1255,781,270,86,VK_RETURN))exitRow=2;
  }
  return true;
 }
 if(lobby){
  if(wheel)put(wheel>0?VK_UP:VK_DOWN);
  if(!click)return true;
  for(int i=0;i<mainRows;i++)if(over(70,homeLine(i),468,homeHeight)){
   menuIndex=i;choice=homeChoice[i];put(VK_RETURN);return true;
  }
  if(press(66,793,164,69,'H')||press(236,793,152,69,'O')||press(408,793,196,69,VK_ESCAPE))return true;
  press(1174,775,353,93,VK_RETURN);return true;
 }
 if(panel==Showroom){
  if(!studio33(pick).clean){
   if(press(1327,44,215,64,VK_ESCAPE))return true;
   for(int i=0;i<5;i++)if(press(470+i*146,788,145,78,'1'+i))return true;
   if(press(1228,784,140,88,'X')||press(1372,784,155,88,VK_SPACE))return true;
  }
  return false;
 }
 if(wheel)put(wheel>0?VK_UP:VK_DOWN);
 if(panel!=Home&&press(62,790,246,80,VK_ESCAPE))return true;
 if(inStories()&&click)for(int i=0;i<3;i++)if(over(storyTabX(i),storyTabY,storyTabW,storyTabH)){shelf(i);return true;}
 if(panel==Stories33||panel==Passages33){
  bool times=panel==Passages33;
  for(int i=0;i<(times?8:5);i++)if(click&&over(65,chapterLine33(times,i),550,times?61:89)){
   int& selected=times?ride:story33;
   if(i==selected)put(VK_RETURN);else selected=i;return true;
  }
  press(1190,789,346,78,VK_RETURN);return true;
 }
 if(panel==Garage33){
  for(int i=0;i<models;i++)if(click&&over(74+(i/garageRows101)*493,carLine33(i%garageRows101),460,49)){
   if(i==carCursor33)put(VK_RETURN);else carCursor33=i;
   return true;
  }
  press(1190,789,346,78,VK_RETURN);press(962,789,214,78,'I');return true;
 }
 if(panel==Series33){
  if(!cup.running){
   for(int i=0;i<5;i++)if(click&&over(73,202+79*i,536,72)){league33=i;return true;}
   if(press(72,614,257,61,VK_LEFT)||press(335,614,274,61,VK_RIGHT)||press(70,683,539,62,'Z'))return true;
  }else if(press(74,661,544,76,'R'))return true;
  press(1190,789,346,78,VK_RETURN);return true;
 }
 if(panel==CupPage){
  if(!click)return true;
  for(int c=0;c<4;c++)if(over(73+367*c,160,361,76)){selecting=c*4+selecting%4;return true;}
  for(int i=0;i<4;i++)if(over(70,eventLine(i),654,113)){
   int n=selecting/4*4+i;
   if(n==selecting)put(VK_RETURN);else selecting=n;return true;
  }
  press(1190,789,346,78,VK_RETURN);return true;
 }
 if(panel==Courses){
  if(!click)return true;
  for(int c=0;c<6;c++)if(over(72+244*c,153,238,74)){cursorTrack=selectZone33(c);return true;}
  int zone=group33(cursorTrack);
  for(int i=0;i<amount33[zone];i++)if(over(70,listLine(i),589,54)){
   int n=groups33[zone][i];
   if(n==cursorTrack)put(VK_RETURN);else cursorTrack=n;return true;
  }
  press(1190,789,346,78,VK_RETURN);return true;
 }
 if(panel==History){
  namespace L=Legacy34;
  if(!L::rows.empty()&&press(806,53,294,66,'V'))return true;
  if(L::opened){
   if(wheel){put(wheel>0?VK_UP:VK_DOWN);return true;}
   if(press(1194,790,340,77,VK_RETURN)||press(76,708,62,56,VK_PRIOR)||press(239,708,62,56,VK_NEXT))return true;
   int first=L::first();
   for(int i=first;i<min(first+7,int(L::rows.size()));i++)if(click&&over(76,249+66*(i-first),1440,62)){
    if(i==L::selected)put(VK_RETURN);
    L::selected=i;return true;
   }
   return true;
  }
  if(press(1118,48,415,84,'T')||press(1194,790,340,77,VK_RETURN))return true;
  if(press(206,189,64,56,VK_PRIOR)||press(348,189,64,56,VK_NEXT))return true;
  int first=historyFirst33();
  for(int k=0;k<4;k++)for(int i=first;i<min(models,first+6);i++)if(click&&over(440+273*k,277+73*(i-first),265,69)){
   if(i==historyRow&&k==historyColumn)put(VK_RETURN);
   historyRow=i;historyColumn=k;return true;
  }
  return true;
 }
 if(panel==Conditions){
  for(int i=0;i<4;i++)if(click&&over(77,238+86*i,526,78)){
   climateRow=i;put(pointerX<280?VK_LEFT:VK_RIGHT);return true;
  }
  press(1190,788,345,80,VK_RETURN);return true;
 }
 if(panel==Home){
  if(press(550,57,519,66,'G')||press(66,54,280,84,VK_ESCAPE)||press(1352,63,201,74,'O')||press(1133,62,198,78,'H'))return true;
  if(press(1212,769,320,92,VK_SPACE)||press(634,609,334,152,VK_F2)||press(380,143,212,53,VK_F2))return true;
  if(press(593,776,215,89,'T')||press(819,776,164,89,'E')||press(995,776,177,89,'X'))return true;
  for(int i=1;i<=garageLast;i++)if(click&&over(71,setupLine(i),443,garageHeight)){
   row=i;if(i<7&&i!=5&&(pointerX<147||pointerX>457))put(pointerX<147?VK_LEFT:VK_RIGHT);
   else put(VK_RETURN);
   return true;
  }
  if(click&&over(555,182,983,420))put('I');
 }
 return true;
}
void tick(){
 auto old=phase;raceStep23();
 if(old==Drive&&phase==Finish){
  Tour32::settle();exitRow=0;
 }
}
#include "menus32.h"
#include "crossroads33.h"
#include "dashboard32.h"
#include "stamps32.h"
void overlay(){
 if(Rally::active){Rally::hud25();return;}
 if(Guide31::paused())return;
 begin();
 if(panel==Conditions)conditionsMenu();
 else if(archivePlay)playback();
 else if(parade23.on())parade();
 else if(phase==Finish)results();
 else gauges();
 end();
}
bool surface(){
 if(Rally::active||archivePlay||phase!=Menu||panel==Conditions)return false;
 if(lobby){
  if(choice==6)Rally::view25(true);
  else if(choice==2&&storyShelf!=2){
   glViewport(0,0,W,H);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
  }else{
   int featured=choice==2?events[selecting].car:pick;
   Front31::hero(studio33(featured),paintCode(featured,choice==2?0:paint));
  }
  begin();if(choice==2&&storyShelf!=2)menuBackdrop22(storyShelf==1?4+ride:storyCards33[story33]);
  titleMenu();end();return true;
 }
 if(panel==Stories33||panel==Passages33){
  glViewport(0,0,W,H);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
  begin();menuBackdrop22(panel==Stories33?storyCards33[story33]:4+ride);storyMenu33(panel==Passages33);end();return true;
 }
 if(panel==Garage33||panel==Series33){
  begin();wallpaper();if(panel==Garage33)catalogue33();else leagueMenu33();end();return true;
 }
 if(panel==Showroom){
  auto& m=studio33(pick);m.photo(orbitYaw,orbitHeight,orbitRadius);
  if(!m.clean){begin();studioMenu();end();}return true;
 }
 if(panel==Home){
  Front31::hero(studio33(pick),paintCode(pick,paint));
  begin();garageMenu();end();return true;
 }
 if(panel==CupPage||panel==Courses||panel==History){
  begin();wallpaper();if(panel==CupPage)tourMenu();else if(panel==Courses)routeMenu();else recordMenu();end();return true;
 }
 return false;
}
}
