// 新入口及故事任务。进入故事不改车库所选的车辆、赛道与个人最快圈。

int rideCam=0,fieldSlot22=0;
float altitude=0;
void garageEnter();void startStory();
void mayStart22();void mayControls22();
namespace Game32 {void returnStory(int part);}
void home21(){
 const int back=may22?4:eraPage?-1:mission.part;
 may22=false;
 if(sortie||eraPage){
  sortie=eraPage=trial=false;style=oldStyle;applyClimate(oldHour,oldSky,oldSeason);switchWorld(oldRoute);
 }
 fromTitle=false;garageEnter();Game32::returnStory(back);
}
void dispatch(int k){
 if(!sortie){
  oldRoute=routeId;oldStyle=style;oldHour=clockSlot;oldSky=skyType;oldSeason=season;
  if(!test){save();savePreferences();}
 }
 lobby=false;sortie=true;style=1;mission.reset(k);
 if(k+22!=course)switchWorld(k+22);
 applyClimate(k==1?3:2,k==1?0:5,1);resetGrid();phase=Menu;
}
void eraStart(); extern float climb;
void controls21(){
 if(lobby){
  choice=(choice+yInput()+7)%7;
  if(tap(VK_F6))choice=6;
  if(choice==6&&(tap(VK_RETURN)||tap(VK_F6))){Rally::enter();return;}
  if(choice==2&&xInput())fieldSlot22=1-fieldSlot22;
  if(choice==4&&xInput())ride=(ride+xInput()+8)%8;
  if(tap(VK_ESCAPE)){quit=true;return;}
  if(tap('B'))choice=1;if(tap(VK_F3)){choice=2;fieldSlot22=0;}if(tap(VK_F4))choice=3;if(tap(VK_F5))choice=5;
  if(tap(VK_RETURN)||tap('B')||tap(VK_F3)||tap(VK_F4)||tap(VK_F5)){
   lobby=false;
   if(!choice)garageEnter();
   else if(choice==1){fromTitle=true;startStory();}
   else if(choice==4)eraStart();
   else if(choice==5)mayStart22();
   else dispatch(choice==2?1+fieldSlot22:3);
  }
  return;
 }
 if(may22){mayControls22();return;}
 if(eraPage){
  if(tap('M'))music=!music;if(tap('V'))mute=!mute;
  if(tap(VK_ESCAPE)||tap('Q')){if(trial)tale.begin(false);else home21();return;}
  if(!trial&&xInput()){ride=(ride+xInput()+8)%8;tale.begin(false);}
  if(tap('C'))rideCam=(rideCam+1)%3;
  if(trial&&phase!=Finish&&(tap('P')||(!test&&!focus&&phase==Drive)))phase=phase==Pause?Drive:Pause;
  if((tap(VK_RETURN)&&(!trial||phase==Finish))||(trial&&tap('R')))tale.begin(true);
  return;
 }
 if(tap('M'))music=!music;if(tap('V'))mute=!mute;
 if(tap('Q')||((mission.brief||phase==Finish)&&tap(VK_ESCAPE))){home21();return;}
 if(mission.brief&&tap('H')){heavy24=!heavy24;mission.limit=mission.budget24(mission.part);mission.endReel();return;}
 if(mission.theatre()&&tap(VK_SPACE)){mission.endReel();return;}
 if(mission.brief){
  if(tap(VK_RETURN)||tap(VK_SPACE)){mission.endReel();mission.brief=false;phase=Start;countdown=1.55f;}
  return;
 }
 if(phase==Finish||phase==Pause){
  if(tap('R')||(phase==Finish&&tap(VK_RETURN))){
   int k=mission.part;bool next=phase==Finish&&!failed&&k==1&&tap(VK_RETURN);
   dispatch(next?2:k);if(!next){mission.endReel();mission.brief=false;phase=Start;countdown=1.55f;}
  }else if(tap(VK_ESCAPE)||tap(VK_RETURN))phase=previous;
  return;
 }
 if(tap(VK_ESCAPE)||(!test&&!focus)){previous=phase;phase=Pause;return;}
 if(phase==Drive){
  if(mission.theatre()){if(tap(VK_RETURN))mission.endReel();return;}
  if(tap('C'))mission.cam=(mission.cam+1)%3;
  if(tap('R')){mission.limit-=2;mission.rejoin();return;}
  gasKit.requests+=(jetEdges?jetEdges:int(tap(VK_SHIFT))+int(tap(VK_CONTROL)))+int(pad.held(XINPUT_GAMEPAD_RIGHT_SHOULDER)&&tap('O'));
 }
}
#include "titles22.h"
void title21(){
 menuBackdrop22();
 fade(-100,-200,1140,1450,0x061016,1,0);fade(-30,613,1680,300,0x041016,0,.94,true);
 int heat=0xff6839,pale=0xffefcf;
 rect(86,76,5,33,heat);label("word21",108,83,21,pale);
 label("brand21",63,132,153,white);
 for(int j=0;j<3;j++)rect(432+j*29,241,18,34,j?heat:pale,1,12);
 label("promise",91,307,29,pale);
 for(int i=0;i<7;i++){
  float y=361+i*63;bool active=choice==i;
  if(active){rect(73,y-3,516,57,heat,.98,13);rect(55,y-3,8,57,pale,1,13);}
  else rect(91,y+56,485,1,pale,.23);
  digits("0"+to_string(i+1),100,y+19,18,active?ink:0xff9269);
  label(id("launch",i),155,y+14,27,white);
  label(i==2&&fieldSlot22?"rainMenu22":id("subtitle",i),553,y+22,15,active?ink:pale,1);
 }
 menuJournal22();
 label("lobbyHelp",91,819,19,white);rect(1290,63,236,45,0x061016,.49,8);label("ryVersion",1507,76,18,pale,1);
 label(id("motto",int(clockT/7)%12),1512,791,25,pale,1);
 rect(1301,838,211,2,white,.23);rect(1301,838,211*fmodf(clockT,7)/7,2,heat);
}
void caption22(){
 int ix=mission.cue();
 if(ix<0)return;
 auto &a=lines22[ix];float t=mission.film-a.start;
 float alpha=sat(t*14)*sat((a.n/44100.f-t)*13);
 float y=mission.theatre()?811:606;
 fade(272,y-15,1056,89,0x07101a,0,.73*alpha,true);
 label(id("actor22",a.role),800,y,18,0xf5c677,.5,alpha);
 label(id("cue22",ix),802,y+34,29,0x0a0c0f,.5,alpha);
 label(id("cue22",ix),800,y+32,29,white,.5,alpha);
}
#include "thread_ui24.h"
void story21(){
 if(mission.theatre()){
  int s=mission.reel;
  rect(-880,-900,3370,998,0);rect(-880,799,3370,1000,0);
  label(id("scene22",s),75,38,27,0xffd394);label(id("slug22",s),283,44,17,0xc7d7db);
  label("skip22",1519,43,17,0xaeb8c6,1);
  caption22();
  float t=mission.film;
  rect(-900,-900,3400,3000,0,sat(1-min(t,lengths22[s]-t)*3.8f));
  return;
 }
 if(phase==Drive&&mission.part==1&&me.s>781&&me.s<830){
  float matte=45.f*eased((me.s-781)/10)*eased((830-me.s)/10);rect(-900,-900,3400,900+matte,0);rect(-900,900-matte,3400,990,0);return;
 }
 int k=mission.part;int tint=k==3?0x69e7fc:0xffbc50;
 if(mission.brief||phase==Finish){
  fade(-20,-120,1170,1180,0x050f16,.98,.035);
  fade(-20,618,1670,315,0x061016,0,.96,true);
  int x=83;bool begin=mission.brief;
  label(id("part",k),x,132,22,tint);label(id("lamp",k),x+392,127,29,white);
  label(id(begin?"launch":failed?"lost":"done",begin?k==3?3:2:k),x-5,204,66,white);
  rect(x,312,70,5,tint);
  if(begin){
   label(id("introA",k),x,366,24,white);label(id("introB",k),x,416,24,white);
   label(id("goal",k),x,532,22,tint);label("tool24",x,578,18,muted);label(id("hint",k),x,620,19,white);
   label(heavy24?"heavy24":"normal24",x,659,18,tint);
  }else{
   label(failed?(mission.health<=0?"hurt21":mission.limit<=0?"time21":"late21"):id("endA",k),x,369,24,white);
   if(!failed)label(id(thread24.good()?"yes":"no",k),x,416,24,tint);
   if(k==3&&!failed)label("mark24",x,453,19,white);
   label("storyTime",x,499,21,muted);digits(timer(elapsed),x,547,32,white);
   if(heavy24)label("heavy24tag",x+474,549,21,tint);
   if(heavy24&&k==1)label("vLand24",x+227,502,17,muted);
   digits(to_string(speedKmh(heavy24&&k==1?mission.roadPeak24:mission.best)),x+227,547,32,tint);label("speed",x+316,561,15,tint);
  }
  rect(77,704,335,67,tint,1,14);label(begin?"goField":failed?"runAgain":k==1?"nextField":"again21",249,725,24,ink,.5);
  label("source22",83,862,14,muted);if(begin&&k<3)label(k==1?"mayA":"mayB",83,86,18,muted);
  label("leave21",469,727,21,white);return;
 }
 if(phase==Pause){rect(0,0,1600,900,ink,.58);label("holdField",800,428,34,white,.5);return;}
 fade(-50,-40,1700,231,0x040a11,.96,0,true);fade(-50,669,1750,270,0x04111b,0,.9,true);
 label("source22",66,866,13,muted);
 label(id("part",k),56,57,19,tint);
 label(id("walk",k==1?(me.s<187?1:me.s<810?2:3):k==2?4:mission.rescued?6:5),56,101,31);
 label("range",398,59,16,muted);digits(to_string(max(0,int(mission.goal()-me.s))),399,95,30);label("meters",483,106,17);
 if(heavy24)label("heavy24tag",1253,56,19,tint);
 label("timer",1530,49,17,muted,1);digits(timer(max(0.f,mission.limit)),1530,87,36,mission.limit<10?orange:white,1);
 rect(395,150,810,3,white,.29);rect(395,150,810*sat(me.s/mission.goal()),3,tint);
 if(k==1&&me.s>=645&&me.s<810){
  float m=me.s;
  rect(490,680,620,93,ink,.66f,6);
  rect(527,744,546,5,muted,.35);rect(527+546*70.f/135,738,546*35.f/135,17,tint,.89,2);
  rect(524+546*sat((m-674)/135),730,6,31,white,1,2);
  label(mission.release23==1?"early23":mission.release23==3?"late23":mission.release23==2?"land23":m>=744&&m<=779?"release23":"brace23",800,698,23,white,.5);
 }else if(k==1&&mission.release23==2&&elapsed-mission.land<1.85f)label("good23",800,218,25,tint,.5);
 if(k==3&&me.s>1263&&me.s<1560)label("flow23",800,192,21,tint,.5);
 label("injury",67,792,20,white);rect(67,833,243,9,ink);rect(67,833,243*sat(mission.health/100),9,mission.health<35?orange:tint);
 digits(to_string(speedKmh(me.v)),1459,722,77,white,1,11);label("speed",1534,775,16,tint,1);
 label("nitro",1226,827,16,tint);for(int n=0;n<5;n++){rect(1303+47*n,827,43,16,0x34495e,.98,4);if(boost>n)rect(1303+47*n,827,43*sat(boost-n),16,tint,1,4);}
 if(phase==Drive){
  // 重击掀起的泥浆短暂打在镜头外缘，中心和仪表始终留空。
  float mudAge=elapsed-mud22.impulse;
  if(mudAge>.04f&&mudAge<1.69f){
   glBegin(GL_TRIANGLES);
   for(int i=0;i<132;i++){
    float t=mudAge-.04f-i%16*.008f;
    float q=.5f+.5f*cosf(46.61f*i);
    float a=sat(t*12)*sat((1.43f-t)*1.7f)*.62f;if(a<=0)continue;
    float x=800+(i%2?1:-1)*(375+420*q),y=427+229*sinf(i*17.875f)+57*t*t;
    float w=1.55f+13*powf(.5f+.5f*sinf(i*67.93f),5);
    for(int k=0;k<11;k++){
     color(0x3a2418,a);glVertex2f(x,y);
     for(int n:{k,k+1}){
      float b=n*2*PI/11;float r=w*(1+.26f*cosf(4*b+i));
      color(n<5?0x4a2f1b:0xe1b484,a*.32f);glVertex2f(x+r*cosf(b),y+r*sinf(b)*(1.36f+t*.73f));
     }
    }
   }
   glEnd();
  }
  caption22();
  if(k!=1||me.s>865){
   label(mission.trackHold>.56f?"groove22":mission.soil>.81f?"pond22":mission.soil>.46?"dirt22":"rock22",67,742,20,0xe7bd8d);
   rect(144,751,130,4,muted,.42f);rect(144,751,130*mission.soil,4,tint);
  }else if(me.s>815)label("steady22",800,681,21,tint,.5);
  if(mission.reward>0)label("gas22",800,292,23,tint,.5,mission.reward);
 }
 if(phase==Drive)for(auto &hazard:mission.risks){
  float d=mission.meter(hazard)-me.s;
  if(!hazard.spent&&d>0&&d<max(82.f,1.8f*me.v)){
   bool right=hazard.lane>0;
   float center=right?1057:543;
   int col=hazard.kind?0xffbb47:0xff7852;
   rect(center-85,197,170,44,ink,.86,6);
   label(right?"safeLeft":"safeRight",center,209,19,col,.5);
   rect(center-85,239,170*sat(1-d/max(82.f,1.8f*me.v)),4,col);
   break;
  }
 }
 threadHUD24();
 if(phase==Start)digits(to_string(int(countdown)+1),800,304,82,tint,.5);
 if(k==3&&!mission.rescued&&me.s>1875){label("waitField",800,722,27,tint,.5);rect(639,767,322*sat(mission.wait/.36f),6,tint);}
 else if(k==3&&mission.rescued&&me.s<2280)label("safeField",800,716,26,tint,.5);
 else if(mission.nearMiss>0)label("avoid",800,216,26,tint,.5);
 else if(mission.vehicle()==0&&abs(me.drift)>.16f){label("tankSlide",800,719,26,tint,.5);digits(to_string(int(mission.drift)),800,761,26,white,.5);}
 if(mission.impact>0)fade(-10,0,1610,151,0xff4313,.38*mission.impact,0,true);
}
