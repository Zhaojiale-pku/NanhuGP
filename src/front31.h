#pragma once
// 南湖飞车首页。画面取自实时展车、拉力赛镜头及原作过场。标题不会写回车库的选择。
namespace Front31 {
using namespace Ink31;
bool question=false,agree=false;
int prior=-1;float pageTime=0;
bool home(){return lobby&&!Rally::active&&!sortie&&!eraPage&&panel==Home;}
void hero(Italia30& car,int tint){
 int previous=car.shot,original=me.color;me.color=tint;car.shot=0;
 float t=Bind31::cfg.reduced?0:clockT;
 float angle=2.235f+.14f*sinf(t*.19f);
 car.photo(angle,1.12f+.10f*sinf(t*.26f),7.68f+.16f*cosf(.16f*t),.313f);
 car.shot=previous;me.color=original;
}
bool answer(){
 if(!question){
  if(tap(VK_ESCAPE)||tap('Q')){question=true;agree=false;return true;}
  if(tap(VK_F11)&&!test){toggleFull();return true;}
  return false;
 }
 if(tap(VK_ESCAPE)||tap('Q'))question=false;
 else if(xInput()||yInput()||tap(VK_TAB))agree=!agree;
 else if(tap(VK_RETURN)){if(agree)quit=true;question=false;}
 return true;
}
void leave(){
 wash(dark,.79f);box(469,311,662,279,night);box(469,311,662,4,hot);
 say("退出南湖飞车？",517,362,35);say(Storage31::readOnly()?"当前窗口为只读模式。":"退出前将保存当前的驾驶设置。",517,424,22,quiet,regular);
 for(int i=0;i<2;i++){
  bool active=agree==i;float x=509+i*302;
  box(x,497,273,57,active?cloud:edge,active?1:.4f,9);
  say(i?"退出游戏":"继续游玩",x+141,514,22,active?dark:cloud,text,.5f);
 }
}
void pointExit(bool click){
 if(!click)return;
 for(int i=0;i<2;i++)if(over(509+302*i,493,285,66)){agree=i;pressed[VK_RETURN]=true;}
}
void optionKey(float x,float y,float width,string k,string label,int hue=cloud){
 if(over(x-9,y-12,width,53))box(x-9,y-12,width,53,cloud,.14,7);
 float w=max(34.f,measure(k,15)+18);
 key(k,x,y,w,29,hue);say(label,x+w+12,y+5,18,hue);
}
void status(){
 if(auto msg=Storage31::statusText();!msg.empty()){
  box(608,122,910,44,dark,.9,8);say(msg,1496,133,20,sun,text,1);
 }
}
#ifndef CHIJING_RETAIL
constexpr const char* menu[]={"竞速出发","吊销的驾驶证","穿过风暴","回家的路","中国行迹","云开一线","天山拉力"};
constexpr const char* deck[]={"RACING","STORY   01","STORY   02","STORY   03","JOURNEYS","STORY   04","RALLY"};
constexpr const char* taleName[]={"一封平安","窑火","第一台泵","一声长笛","有票","江上的信","山腰的光","高原来信"};
constexpr const char* talePlace[]={"河西驿道","徽州夜渡","汉阳机厂","陇山煤线","秦岭慢车","江汉客专","峡江救援","雪域航路"};
constexpr const char* objectives[]={"快上车，今晚去看南湖的灯。","南湖东站   /   夜间高速","荒原边境   /   重装空投","云岭上游   /   逆流救援","八段行程","汶川地震救援   /   二〇〇八年五月","巴音布鲁克   /   四个计时赛段"};
constexpr const char* storyKey[]={"高铁不会等人","运输机舱门","夜雨送电","逆流上山"};
constexpr const char* lead[]={"夜雨中追上列车，避开前方车流。","驶入尾舱，空降后为七号车开路。","村外只剩一盏灯。把发电车送到救护站。","水已漫过门槛。接上爸妈，一个也不能少。"};
float rowY(int i){return 239+74.f*i;}
void pointHome(bool click,float wheel){
 if(question){pointExit(click);return;}
 if(click){
  for(int i=0;i<7;i++)if(over(60,rowY(i),476,69)){
   if(i!=choice&&(i==2||i==4)){choice=i;return;}
   choice=i;pressed[VK_RETURN]=true;return;
  }
  if(over(59,798,148,61))pressed['O']=true;
  if(over(211,798,162,61))pressed['H']=true;
  if(over(378,798,145,61))pressed[VK_ESCAPE]=true;
  if(over(1237,789,302,77))pressed[VK_RETURN]=true;
  if((choice==2||choice==4)&&over(620,777,611,103))pressed[pointerX<936?VK_LEFT:VK_RIGHT]=true;
  if(!choice&&over(1190,64,344,64))pressed[VK_F1]=true;
 }
 if(wheel){
  if((choice==2||choice==4)&&pointerX>550)pressed[wheel>0?VK_LEFT:VK_RIGHT]=true;
  else pressed[wheel>0?VK_UP:VK_DOWN]=true;
 }
}
bool handle(){
 if(!home())return false;
 if(answer())return true;
 if(tap(VK_F1)){
  lobby=false;pick=ferrari458;paint=0;garageEnter();panel=Showroom;orbitDrag=false;italia30.clean=false;
  italia30.camera(0,orbitYaw,orbitHeight,orbitRadius);return true;
 }
 if(tap('H')||tap(VK_TAB)){lobby=false;garageEnter();help=true;fromTitle=true;return true;}
 return false;
}
void title(){
 begin();menuBackdrop22();
 float x=800-rangeX,y=450-rangeY;
 grad(x,y,965-x,rangeY*2,0x03080c,1.12f,0);
 grad(x,y,735-x,rangeY*2,0x08121c,.95f,0);
 grad(x,493,rangeX*2,450+rangeY-493,0x040a11,0,1,true);
 grad(x,y,rangeX*2,243-y,0x060c14,.8f,.0,true);
 if(prior!=choice){prior=choice;pageTime=clockT;}
 float fly=Bind31::cfg.reduced?0.f:1-eased((clockT-pageTime)/.21f);
 brand(74,65,39);
 say("为热爱出发，为彼此抵达。",77,159,25,paper,regular);
 box(76,207,443,1.3f,quiet,.47);
 for(int i=0;i<7;i++){
  float y=rowY(i);bool on=i==choice,hover=over(60,y,476,69);
  if(on){box(56,y+1,8,64,hot,1,12);box(72,y+1,444,64,cloud,1,12);}
  else if(hover)box(72,y+1,444,64,cloud,.15f,12);
  else box(78,y+69,435,1,quiet,.24f);
  int k=on?dark:cloud;
  say(two(i+1),96,y+25,17,on?0xb03614:quiet,number);
  say(menu[i],147+(on?5:0),y+16,30,k,text,0,1,.45);
  say(deck[i],489,y+25,15,on?dark:quiet,number,1,1,1.4);
 }
 status();
 if(choice==0){
  box(1200,64,321,58,dark,over(1190,64,344,64)?.96f:.64f,10);
  key("F1",1223,79,51,28);say("458 SPIDER",1298,83,19,cloud,bold);
  say("展厅",1496,82,19,sun,text,1);
 }else{
  say( "NANHU GP     /     "+string(deck[choice]),1520,77,18,cloud,number,1,1,2.5);
 }
 string header=objectives[choice],large,detail;
 float t=0;
 if(!choice){
  header="CIRCUIT     /     "+string(speedLimit?"有上限":"无上限");large="南湖，起跑。";
  detail=to_string(trackCount)+" 条赛道     /     "+to_string(playable31)+" 辆赛车     /     5 种赛制";
 }else if(choice==6){
  large="天山纵贯";detail="沿湖出发，穿过八段悬崖，翻越分水岭。";
 }else if(choice==5){
  large="五千米之上";detail="穿过云层，把失联的山谷接回世界。";
 }else if(choice==4){
  header=string(talePlace[ride])+"     /     中国行迹";large=taleName[ride];t=tale.best[ride];
  static const char* means[]={"驿马","瓷器马车","蒸汽机","蒸汽火车","绿皮火车","高速列车","直升机","运输机"};
  detail=string("驾驶载具     /     ")+means[ride];
 }else{
  int c=menuCard22();large=storyKey[c];detail=lead[c];t=stage22.best[c];
  if(c==2)header="荒原边境   /   风暴护送";
 }
 if(t>0){say("最佳用时   "+timer(t),1516,156,21,mint,text,1);}
 float start=629+27*fly;
 box(start,618,36,4,hot);
 say(header,start+51,609,20,paper,text,0,1,.7);
 say(large,start,650,68,cloud,bold,0,1,1.3,852,.10f);
 say(detail,start+3,750,24,cloud,regular);
 box(75,785,1445,1,quiet,.42f);
 optionKey(71,818,144,Bind31::padLast?"RB":"O","设置");
 optionKey(220,818,151,Bind31::padLast?"BACK":"H","指南");
 optionKey(390,818,125,Bind31::padLast?"B":"ESC","退出");
 if(choice==2||choice==4){
  int n=choice==2?2:8,pos=choice==2?fieldSlot22:ride;
  stepArrow(650,832,-1,18,cloud);stepArrow(1210,832,1,18,cloud);
  say(choice==2?"切换任务":"切换行程",676,822,19,cloud);
  for(int i=0;i<n;i++){
   float w=263.f/n;bool done=choice==2?stage22.best[i+1]>0:tale.best[i]>0;
   box(819+i*w,831,w-6,4,done?mint:edge);if(i==pos)box(819+i*w,828,w-6,9,sun);
  }
  say(two(pos+1)+" / "+two(n),1170,821,20,cloud,number,1);
 }else say(Bind31::padLast?"左摇杆    选择":"上下    选择",634,823,18,quiet);
 box(1250,802,268,61,over(1237,789,302,77)?sun:hot,1,12);
 say(Bind31::padLast?"A":"ENTER",1276,824,17,dark,number);
 say(!choice?"进入车库":choice==6?"选择赛段":"开始行程",1435,820,23,dark,text,.5);
 if(question)leave();
 end();
}
#endif
}
