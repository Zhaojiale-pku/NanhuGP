// 场记与软地采样。所有长度用米，镜头计时和车辆积分相互独立。
#include "lines22.h"
struct Soil22 {
 float wet=0,rut=0,bump=0,flow=0,drag=0,hold=1;
 Soil22(int k,float s,float x,int v){
  if(!k||(k==1&&s<809)||inGap(s))return;
  float g=x-.65f*sinf(s*.044f)-.34f*cosf(s*.079f);
  float u=(abs(g)-1.31f)/.44f;
  rut=expf(-u*u);
  float flood=k==3?.39f+.28f*sinf(s*.047f)+.13f*sinf(s*.11f):0;
  if(k==3&&s>1300&&s<1632)flood+=.52f*eased((s-1300)/28)*eased((1632-s)/34);
  float soft=.49f+.28f*sinf(.097f*s+.63f*x)+.19f*cosf(.193f*s-.94f*x)+.12f*sinf(.34f*s);
  if(k==1)soft+=.83f*(1-eased((s-825)/62));
  wet=sat(.09f+.85f*soft+flood-.17f*rut);
  bump=.024f*sinf(x*2.05f+s*.72f)+.016f*cosf(s*1.41f+x*3.74f)+.018f-.088f*rut;
  flow=flood*(2.38f*sinf(s*.037f)+1.34f*cosf(s*.184f));
  drag=(.36f+wet*wet*3.68f)*(v==0?.52f:v==1?1.09f:.88f)*(1-.48f*rut);
  hold=1.018f+.081f*rut-(v==0?.085f:v==1?.171f:.215f)*wet;
 }
};
struct Mud22{
 struct Mark{V p,r;float at,s,w;};
 struct Drop{V p,v;float at,life,r;int c;bool mist;};
 Mark track[2][282];int idx=0;float last=-40;unsigned seed=811;
 Drop cloud[4000];int cur=0,n=0;
 V touchdown{};float impulse=-10;
 float rnd(){seed=1664525u*seed+1013904223u;return float(seed>>8)/16777216.f;}
 void clear(){n=cur=idx=0;last=-40;impulse=-10;}
 void emit(V p,V f,V r,int side,bool shock,float wet,float push){
  auto &a=cloud[cur];cur=(cur+1)%4000;n=min(n+1,4000);
  float u=rnd(),v=rnd();a.mist=rnd()<.36f;
  a.p=p+f*((rnd()-.5f)*(shock?6.66f:1.3f))+r*((rnd()-.5f)*.43f);
  float h=shock?2.4f+10*v:(1.3f+4.7f*v)*push;
  a.v=f*((shock?(-6+23*rnd()):(-4+14*rnd()))+me.v*.26f)+r*(side*(1+u*(shock?15:5)*push))+Z*h;
  a.at=elapsed;a.life=min(shock?1.88f:.89f,(h*.204f+.036f));
  a.r=(a.mist?.178f:.016f)*(1+2*rnd())*(shock?1.54f:1);
  a.c=a.mist?(wet>.79f?0xc6bcb0:0x917361):rnd()>.9f?0xe4c08a:rnd()>.55f?0x7b4b2d:0x3e271a;
 }
 void tick(int k,int v,float wet,bool shock){
  if(me.lift>.04f||abs(me.v)<2||inTunnel(me.s)||(k==1&&me.s<809)){last=-40;return;}
  auto a=road(me.s);V p=me.pos();float angle=me.bodyYaw;
  V f=a.forward()*cosf(angle)+a.right()*sinf(angle),r=a.right()*cosf(angle)-a.forward()*sinf(angle);
  bool stamp=abs(me.s-last)>.34f;
  if(shock){touchdown=p;impulse=elapsed;}
  float kick=sat(abs(me.v)*.035f)*(.44f+.63f*wet+.82f*abs(me.drift));
  for(int d:{-1,1}){
   V b=p+r*((v==0?1.57f:v==1?1.12f:.93f)*d)-f*(v==2?1.64f:2.66f);
   if(stamp)track[d>0][idx%282]={b+Z*.062f,r,elapsed,me.s,v==0?.43f:v==1?.275f:.192f};
   int amount=shock?618:int(kick*6.9f+rnd());
   for(int i=0;i<amount;i++)emit(shock?p+r*(d*1.46f):b,f,r,d,shock,wet,shock?1:kick);
  }
  if(stamp){idx++;last=me.s;}
 }
};
Mud22 mud22;
