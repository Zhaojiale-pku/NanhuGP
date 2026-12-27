#include "roadlines22.h"
// 山河有信。八条路线按真实弧长采样，火车沿轨道约束，不使用车辆横向物理。
struct Journey22 {
 float length[8]={1680,1260,880,4840,7090,17400,3910,12400};
 float limit[8]={185,207,245,399,470,482,252,338};
 float best[8]={},meter=1,dwell=0,fuel=.83f,service=0,horn=0,steam=0,alarm=0,notice=0;
 float voiceT=0,bank=0,run=0,rotor=0,rot=0,brakes=0,cert=0,airtime=0,landing=0;
 bool launched=false,done=false,loaded=false,stop=false,held=false,mid=false;
 int segment=0,voice=-1;string fault;
 float len()const{return length[ride];}
 float approach()const{return ride==2?407:ride==4?2780:ride==6?1660:len();}
 float target()const{
  if(ride==0&&segment<3)return 312+536*segment;
  if(ride==3&&segment<2)return segment?3050:1370;
  return done?len():approach();
 }
 float side(int n)const{return n%2?2.47f:-2.47f;}
 float brake()const{return ride==3?.62f:ride==4?.78f:ride==5?.84f:ride==6?5.1f:ride==7?2.64f:ride==2?1.6f:3.68f;}
 float braking()const{return me.v*me.v/(2*brake())+me.v*(ride==3?1.33f:ride==4?.96f:ride==5?.7f:.28f)*(1-brakes);}
 float descent()const{return clamp((len()-2020-me.s)*.051f,0.f,260.f);}
 float roof()const{return ride==6&&!done?8:0;}
 float grade(float s)const{
  if(ride==0)return .036f*sinf(s*.014f);
  if(ride==1)return .025f*sinf(s*.023f);
  if(ride==2)return .013f*sinf(s*.029f);
  if(ride==3)return .0096f*sinf(s*.0047f);
  if(ride==4)return .0068f*sinf(s*.0032f);
  if(ride==5)return .0024f*sinf(s*.0016f);
  return 0;
 }
 void loadBest(){
  if(test||loaded)return;
  loaded=true;ifstream f(Storage31::readPath(userFile("itineraries22.txt")));for(float &x:best)if(!(f>>x)||!isfinite(x)||x<0)x=0;
 }
 void say(int j){voice=3*ride+j;voiceT=0;}
 void begin(bool drive);
 void finish(string msg=""){
  phase=Finish;fault=msg;failed=msg.size()!=0;run=elapsed;me.v=me.vx=0;voice=-1;
  if(!failed){
   say(2);if(best[ride]<=0||elapsed<best[ride]){
    best[ride]=elapsed;if(!test){ostringstream f;for(float x:best)f<<x<<"\n";writeAtomic(userFile("itineraries22.txt"),f.str());}
   }
  }
 }
} tale;
