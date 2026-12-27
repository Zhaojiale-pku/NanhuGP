#pragma once
// 只在竞技比赛中保留最近 2.5 秒的六车状态。环形缓冲属于当前场次，无磁盘录像。
namespace RaceFilm {
constexpr float intro=5.12f,outro=4.18f;
constexpr int capacity=300;
struct Frame {
 array<Driver,6> cars;
 float time;
};
array<Frame,capacity> tape;
int head=0,frames=0;
float cuts[3]={};
float side=1;
float progress(){return sat(1-parade23.left/(parade23.end?outro:intro));}
float smooth(float x){float t=sat(x);return t*t*(3-2*t);}
void reset(){
 head=frames=0;
 side=me.x>0?-1.f:1.f;
}
const Frame& ago(int age){return tape[(head-1-age+capacity)%capacity];}
void record(){
 auto& next=tape[head];next.time=elapsed;
 copy_n(grid,num,next.cars.begin());head=(head+1)%capacity;
 frames=min(frames+1,capacity);
}
void finish(){
 // 用距线的实际米数剪切。无上限极高速时，保留最后几帧慢动作，不让车辆飞出机位。
 int limit=frames-1;
 for(int j=0;j<3;j++){
  float wanted[]={114,37,9};
  int n=1;
  while(n<limit&&me.s-ago(n).cars[0].s<wanted[j])n++;
  auto& a=ago(n).cars[0];auto& b=ago(n-1).cars[0];
  float duration=limit*(j==0?1.f:j==1?.38f:.13f);
  cuts[j]=min(duration,float(n-1)+sat((wanted[j]+b.s-me.s)/max(.001f,b.s-a.s)));
 }
 side=me.x>0?-1.f:1.f;
}
float frameAge(float t){
 if(t<.40f){float q=t/.4f;return mix(cuts[0],cuts[1],q*(1.46f-.46f*q));}
 if(t<.68f){float q=(t-.4f)/.28f;return mix(cuts[1],cuts[2],q*(1.32f-.32f*q));}
 float q=(t-.68f)/.32f;return mix(cuts[2],0,q*(1.54f-.54f*q));
}
Driver tween(const Driver& a,const Driver& b,float t){
 Driver car=t<.5f?a:b;
 for(auto k:{&Driver::s,&Driver::x,&Driver::v,&Driver::vx,&Driver::lift,&Driver::pitch,&Driver::lean,&Driver::steer,
             &Driver::brake,&Driver::drift,&Driver::compression,&Driver::tilt,&Driver::bottleForce,&Driver::padForce,&Driver::jetZoom,&Driver::burst})
  car.*k=mix(a.*k,b.*k,t);
 for(auto k:{&Driver::bodyYaw,&Driver::yaw,&Driver::followYaw,&Driver::spin})
  car.*k=a.*k+remainderf(b.*k-a.*k,2*PI)*t;
 return car;
}
// 回放作用域严格限定在渲染。排行榜、存档、下一场重开均读实际终点状态。
struct Display {
 bool live=false;float time=0;
 array<Driver,6> actual;
 Display(){
  if(!parade23.on()||!parade23.end||frames<2)return;
  live=true;time=elapsed;copy_n(grid,num,actual.begin());
  float age=clamp(frameAge(progress()),0.f,float(frames-1));
  int n=min(int(age),frames-2);auto& a=ago(n);auto& b=ago(n+1);
  elapsed=mix(a.time,b.time,age-n);
  for(int i=0;i<num;i++)grid[i]=tween(a.cars[i],b.cars[i],age-n);
  me.peak=actual[0].peak;
 }
 ~Display(){if(live){copy_n(actual.begin(),num,grid);elapsed=time;}}
};
// 机位贴合坡度和横坡。参考赛车在路面的局部坐标，不会把赛道中心当作车身中心。
V point(float forward,float right,float high){
 const float x=clamp(me.x+right,-5.98f,5.98f);
 Section r=road(me.s+forward);
 return r.pos(x,high+me.lift+me.level());
}
void camera(){
 float t=progress(),h=fleet[me.id].h,w=fleet[me.id].w,L=fleet[me.id].L;
 bool gentle=Bind31::cfg.reduced;
 float power=gentle?.34f:1.f;
 auto shot=[&](float fov,float offset,float roll){
  look(fov*max(1.f,1.58f*float(H)/W),offset,roll*power,false,.085f);
 };
 if(!parade23.end){
  if(t<.265f){
   // 从后轮沿宽体轮拱抽到后三分之二，贴近车身看灯罩、轮毂、翼片。
   float u=mix(.38f,smooth(t/.265f),power);
   eye=point(-L*(.80f+.78f*u),side*(w+2.39f-.34f*u),.39f+.37f*u);
   aim=point(-L*(.69f-.31f*u),side*w*(.77f-.55f*u),h*(.363f+.055f*u));
   shot(34+5*u,.028f,-1.1f+.66f*u);
  }else if(t<.578f){
   // 从灯组正面切入，对角线让出后方发车位。
   float u=mix(.42f,smooth((t-.265f)/.313f),power);
   eye=point(4.77f+.91f*u,side*(3.17f-1.93f*u),.62f+.84f*u);
   aim=point(.32f,0,h*.435f);
   shot(39-u*3,-.044f,1.f-u);
  }else{
   // 最后一个长镜头交接至玩家选择的追尾机位，倒计时才开始。
   float u=smooth((t-.578f)/.422f),end=smooth((u-.39f)/.61f);
   float back=cam==1?5.8f:7.75f,up=cam==1?2.04f:3.21f;
   float fov=(cam==1?61.f:57.f)+Bind31::cfg.fov;
   if(pick==4)up+=.54f;else if(pick==gt(4))up+=.2f;
   float pull=1-(1-u)*power;
   eye=point(-mix(5.55f,back,pull),mix(-side*2.76f,-.068f*me.x,pull),mix(1.11f,up,pull));
   aim=point(mix(.17f,10.f,end),-.26f*me.x*end,mix(h*.51f,.81f,end));
   shot(mix(42.f,fov,pull),0,-.86f*(1-u));
  }
  return;
 }
 // 第一段跟住车尾和车队，第二段迎车而拍，压线瞬间改用路旁固定长焦。
 if(t<.4f){
  float u=t/.40f;
  eye=point(-5.32f-1.94f*u*power,side*(1.34f+1.46f*u)*power,.84f+1.37f*u);
  aim=point(.42f+2.08f*u,0,h*.59f);
  shot(40+4*u,.042f,1.62f*(1-u));
 }else if(t<.68f){
  float u=smooth((t-.4f)/.28f);
  eye=point(6.32f-1.88f*u,side*(2.23f+1.26f*u),1.39f-.83f*u);
  aim=me.pos()+Z*(h*.495f);
  shot(30+5*u,-.043f,-.99f*u);
 }else{
  float u=(t-.68f)/.32f;
  const auto& end=ago(0).cars[0];float x=clamp(end.x+side*5.25f,-5.89f,5.89f);
  eye=road(end.s+1.78f).pos(x,end.level()+.79f+.45f*u);
  aim=me.pos()+Z*(h*.503f);
  if(gentle)eye=point(3.54f,side*4.56f,1.28f);
  shot((gentle?34.f:mix(21.f,36.8f,smooth(u*1.27f))),.065f-.12f*u,.52f);
 }
}
}
void paradeLook23(){RaceFilm::camera();}
void raceStep23(bool cpu=false){
 if(parade23.on()&&!sortie){parade23.left=max(0.f,parade23.left-dt);return;}
 auto prev=phase;step(cpu);
 if(Bind31::cfg.skip||sortie||chapter||eraPage||archivePlay)return;
 if(prev==Start&&phase==Drive)RaceFilm::reset();
 if(prev!=Drive)return;
 RaceFilm::record();
 if(phase==Finish&&!failed&&RaceFilm::frames>2){
  RaceFilm::finish();parade23={RaceFilm::outro,true};
 }
}
