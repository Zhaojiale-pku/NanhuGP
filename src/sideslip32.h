#pragma once
// 漂移挑战只奖励第一次正向通过的滑移距离。按实际弧度、车身偏角和速度判定，独立于帧率。
// 碰墙清空当前连段，直道与断桥不计分，换向、抬脚后的短暂回正保留连段。
namespace Slide32 {
struct Zone {
 float start,finish,peak,turn;
 int side;
};
vector<Zone> zones;
int index=0,breaks=0,played=0,perfect=0,bestChain=0,early=0,late=0;
float high=0,onset=-9999,lastGood=-99,bank=0,lost=0,recall=0,angle=0,carry=0;
float alert=0;
int priorTurn=-1,caught=-1,priorSide=0;
bool planted=false;
enum {None,Entry,Early,Late,Miss,Drop,Cashed,Linked};
int status=None;
void flash(int type,float duration){status=type;alert=duration;}
void reset(){
 zones.clear();index=breaks=played=perfect=bestChain=early=late=0;
 priorTurn=caught=-1;priorSide=0;
 bank=lost=recall=high=angle=carry=alert=0;onset=-9999;lastGood=-99;planted=false;status=None;
 if(style!=3)return;
 // 平滑小于车长的曲率噪声，剔除入弯后立刻飞出断桥的伪弯道。
 for(int i=0;i<N;){
  auto bend=[&](int k){return .5f*road(k).curve+.25f*(road(k-2).curve+road(k+2).curve);};
  float v=bend(i);
  if(abs(v)<.0055f||inGap(i)){i++;continue;}
  int first=i,sign=v>0?1:-1,last=i,roadMeters=0;
  float sweep=0,peak=0;
  while(i<N){
   float m=bend(i)*sign;
   if(inGap(i)||m<-.003f||(m<.0034f&&i-last>6))break;
   if(m>=.0034f){roadMeters++;sweep+=m;last=i;peak=max(peak,m);}
   i++;
  }
  if(roadMeters>10&&sweep>.31f)zones.push_back({float(first),float(last+1),peak,sweep,sign});
 }
}
const Zone* current(){return index<int(zones.size())?&zones[index]:nullptr;}
float window(const Zone& z,float v){
 // 160 km/h 时留约 12 m 给手刹响应，发卡弯只需半个车身的额外引导。
 return min(z.peak>.034f?15.f:28.f,max(7.f,.28f*v));
}
void cash(){
 if(chain<=0)return;
 bank=chain;recall=1.23f;bestChain=max(bestChain,int(chain));endChain(true);
 priorTurn=-1;flash(Cashed,.79f);
}
void broken(){
 if(chain>8){
  lost=chain;breaks++;recall=1.15f;flash(Drop,.94f);
 }
 priorTurn=-1;carry=0;onset=-9999;planted=false;
}
void accrue(){
 if(style!=3)return;
 float step=max(me.s-high,0.f);
 high=max(high,me.s);
 recall=max(0.f,recall-dt);alert=max(0.f,alert-dt);
 if(!alert)status=None;
 bool grounded=me.lift<.035f;
 bool forward=me.v>9.f&&maneuver.sign>0&&maneuver.turn<=0&&step>.001f;
 // 在手刹和方向同时按下时记入输入里程。跨过断桥后悬架重新接地不算再次起漂。
 float requested=(keys['D']||keys[VK_RIGHT])-(keys['A']||keys[VK_LEFT]);
 if(!requested)requested=pad.turn;
 bool hand=keys[VK_SPACE]||pad.held(XINPUT_GAMEPAD_A);
 bool input=forward&&wall<=0&&hand&&abs(requested)>.17f;
 int side=requested>0?1:requested<0?-1:priorSide;
 angle=abs(me.arc.beta)/D;
 if(input&&(!planted||side!=priorSide)){onset=me.s;priorSide=side;}
 if(input)lastGood=elapsed;
 planted=input||(planted&&hand&&elapsed-lastGood<.095f);
 for(auto z=current();z&&me.s>z->finish;z=current()){
  if(caught!=index&&forward&&alert<.01f){flash(Miss,.72f);late++;}
  index++;
 }
 auto z=current();
 bool inSlide=forward&&grounded&&wall<=0&&abs(me.drift)>.15f&&angle>3.4f;
 bool earning=z&&me.s>=z->start&&inSlide&&me.drift*z->side>0;
 if(earning){
  float d=min(step,max(1.f,me.v*dt*1.35f));
  if(caught!=index){
   played++;caught=index;
   bool linked=priorTurn>=0&&priorTurn!=index&&chain>10&&linkTime>0;
   if(linked)combo=min(5,combo+1);
   priorTurn=index;topCombo=max(combo,topCombo);
   float gap=z->start-onset,ok=window(*z,me.v);
   if(gap>=-max(7.f,.16f*me.v)&&gap<=ok+.3f&&priorSide==z->side&&onset>-999){
    perfect++;chain+=145.f*combo;
    flash(linked?Linked:Entry,.88f);
   }else if(gap>ok&&onset>-999){early++;flash(Early,.82f);}
   else{late++;flash(Late,.84f);}
  }
  float speed=.71f+.41f*sat((me.v-12.f)/48.f);
  float control=.28f+.72f*sat((angle-4.f)/14.f);
  float line=.8f+.2f*sat((5.0f-abs(me.x))*.52f);
  chain+=d*control*speed*line*combo*8.5f;
  linkTime=1.52f;
 }else if(chain>0){
  // 真正飞离路面时最多冻结连段两秒，倒车、反复碾压同一段里程不能续分。
  if(grounded)carry=0;else carry+=dt;
  if(grounded||carry>2.f)linkTime-=dt;
  if(linkTime<=0)cash();
 }
}
}
