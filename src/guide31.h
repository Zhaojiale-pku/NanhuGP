#pragma once
// 竞速模式的操作页、暂停和起步提示，始终使用玩家实际绑定的键位。
namespace Guide31 {
using namespace Ink31;
int pauseRow=0;
const char* actions[10]={"加速","刹车与倒车","向左转向","向右转向","手刹漂移","喷射氮气","回望","切换视角","掉头","返回赛道"};
const char* controller[10]={"RT","LT","左摇杆","左摇杆","A","RB","LB","Y","B","按右摇杆"};
string binding(int i,bool padMode){return padMode?controller[i]:Bind31::caption(Bind31::cfg.map[i]);}
bool paused(){return phase==Pause&&panel==Home&&!help&&!lobby&&!chapter&&!Rally::active&&!sortie&&!eraPage&&!archivePlay&&!overview;}
bool guide(){return help&&panel==Home&&!lobby&&!chapter&&!Rally::active&&!sortie&&!eraPage&&!archivePlay&&!overview;}
void manual(){
 begin();wash(dark,1);
 grad(800-rangeX,450-rangeY,2*rangeX,2*rangeY,0x294361,.27f,0,true);
 brand(70,69,31);say("驾驶指南",482,60,47);
 say("地图数据   © OpenStreetMap contributors    /    ODbL 1.0",1520,55,19,cloud,regular,1,1,0,735);
 say("OpenFreeMap   /   © OpenMapTiles   /   https://www.openstreetmap.org/copyright",1520,92,17,quiet,regular,1,1,0,735);
 box(70,147,1456,1.4f,edge,.75);
 say("竞速操作",77,189,29,paper);
 say("键盘",393,194,21,quiet,text,.5);say("手柄",590,194,21,quiet,text,.5);
 for(int i=0;i<10;i++){
  float y=258+i*52;
  say(actions[i],78,y,22);key(binding(i,false),330,y-6,129,34,cloud);
  say(controller[i],590,y+1,20,mint,text,.5);
  box(78,y+36,602,1,edge,.67);
 }
 box(727,184,1,586,edge,.8);
 auto item=[](int n,string title,string main,string sub){
  float y=190+n*145;
  say(two(n+1),791,y+1,27,hot,fast);
  say(title,851,y,28,paper);
  say(main,851,y+45,21,cloud,regular,0,1,0,649);
  say(sub,851,y+82,19,quiet,regular,0,1,0,649);
 };
 item(0,"完美起步","倒计时的最后 0.42 秒按下油门，保持到发车。","提前给油可以正常出发，但不会拿到起步加成。");
 item(1,"转向与漂移","弯前收油或刹车，转向同时压住手刹，出弯松开手刹。",retail31?"漂移赛沿青色线入弯。擦碰会丢失尚未结算的连击。":"漂移赛连续过弯能积攒连击。碰到护栏会损失分数。");
 item(2,"氮气与加速带","漂移、飞跃和穿环都能补充氮气，最多存五包。",allNitro?"当前一次全喷。碰护栏只会中断加速带的推力。":"当前分次叠加。连续喷射提升推力，碰护栏不会切断氮气。");
 item(3,"个人纪录与影车","G 开关影车。左上角显示本图同一极速档的最快单圈。","车顶青色箭头和小地图青环标出影车。个人纪录可按车回放。");
 box(71,799,1453,1.2f,edge);say("竞速支持方向键。拉力手刹为手柄 X，翻车后只能重跑。",76,813,18,quiet);
 say("开发者  " NANHU_DEVELOPER "     /     " NANHU_CONTACT "    商业使用须获书面许可。",76,848,17,quiet,regular,0,1,0,1160);
 box(1269,813,246,49,over(1255,797,285,74)?sun:cloud,1,8);
 say(Bind31::padLast?"B  返回":"ESC  返回",1395,827,20,dark,text,.5);
 end();
}
constexpr int pauseKeys[]={VK_ESCAPE,'R','O','H','Q'};
float py(int n){return 305.f+74*n;}
void point(bool click,float wheel){
 if(guide()){if(click)pressed[VK_ESCAPE]=true;return;}
 if(wheel)pressed[wheel>0?VK_UP:VK_DOWN]=true;
 if(click)for(int i=0;i<5;i++)if(over(89,py(i),587,68)){pressed[pauseKeys[i]]=true;pauseRow=0;}
}
void nav(){
 if(!paused()){pauseRow=0;return;}
 pauseRow=(pauseRow+5+yInput())%5;
 if(tap(VK_RETURN)&&pauseRow){pressed[VK_RETURN]=false;pressed[pauseKeys[pauseRow]]=true;pauseRow=0;}
}
void hold(){
 begin();
 wash(dark,.31f);grad(800-rangeX,450-rangeY,rangeX+260,2*rangeY,0x03090f,1.5f,0);
 box(800-rangeX,450-rangeY,rangeX-54,rangeY*2,0x050b11,.76f);
 brand(95,75);say("比赛暂停",89,162,58,cloud,bold,0,1,1.8,0,.12);
 say(speedLimit?"有上限":"无上限",95,248,21,mint);
 say("最高时速   "+to_string(speedKmh(me.peak))+" KM/H",658,249,20,quiet,text,1);
 const char* title[]={"继续比赛","重新开始","设置","驾驶指南",inTour32?"返回巡回赛":championship?"返回联赛":"返回车库"};
 const char* keyHint[]={"ESC","R","O","H","Q"};
 for(int i=0;i<5;i++){
  float y=py(i);bool sel=i==pauseRow;
  if(sel||over(89,y,587,68))box(89,y,569,63,sel?cloud:edge,sel?1:.45f,11);
  int tone=sel?dark:cloud;
  say(title[i],123,y+18,25,tone);
  if(!Bind31::padLast)say(keyHint[i],613,y+22,18,tone,bold,1);
  if(sel)stepArrow(633,y+32,1,16,tone);
 }
 if(mixed29||(elapsed>0&&runMode29!=speedLimit))say("极速档位已更换。本场可能无法更新个人纪录。",94,722,21,sun);
 if(saveIssue||Storage31::readOnly())Front31::status();
 say(Bind31::padLast?"十字键    选择        A    确认":"上下    选择        ENTER    确认",95,814,21,quiet);
 end();
}
void tips(){
 if(!Bind31::cfg.tips||chapter||sortie||lobby||eraPage||archivePlay||overview||Rally::active||phase!=Start||help||panel!=Home||parade23.on())return;
 bool padMode=Bind31::padLast;
 begin();
 float y=800.f;
 box(365,y,829,60,dark,.90f,9);
 int x=392;
 for(int i:{0,1,4,5}){
  string k=binding(i,padMode);float w=max(43.f,measure(k,17)+22);
  key(k,x,y+14,w,32,i==0&&countdown<.42f?mint:cloud);
  say(i==0?"油门":i==1?"刹车":i==4?"漂移":allNitro?"全喷":"氮气",x+w+14,y+19,20,cloud);
  x+=198;
 }
 end();
}
}
