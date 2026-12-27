// 正方向是赛道里程增加的方向，车头与车速独立。旋转角连续积累，避免跨过 ±π 时反向补间。
struct Maneuver{
 float base=0,turn=0,arc=0,entry=0,origin=0;
 int sign=1;
 bool latch=false;
 void request(Driver &a,float input){
  if(turn>0||a.lift>.04f||inGap(a.s))return;
  for(auto &g:gaps){
   float d=a.v>=0?upcoming(a.s,g.start):upcoming(g.start+g.length,a.s);
   if(d<6+abs(a.v)*.46f)return;
  }

  // 车身横过来时给前后悬留出空间。无方向键时向场地内侧转。
  int hand=abs(input)>.15f?(input>0?1:-1):(a.x*sign>0?-1:1);
  if(hand*sign*a.x>2.2f)hand=-hand;
  arc=hand*PI;origin=clamp(a.x,-4.f,4.f);
  entry=clamp(abs(a.v)*.52f+4.5f,6.3f,29.f);turn=1;
  a.turbo=a.slide=a.recovery=0;
 }
 float rotate(Driver &a){
  turn=max(0.f,turn-dt/.96f);
  float t=1-turn,h=t*t*(3-2*t);
  float angle=base+arc*h;
  // 低速半圆和高速甩尾共用平滑角速度，按剩余路宽收窄转弯半径。
  float span=(arc>0?1.f:-1.f)*sign;
  float target=mix(origin,clamp(origin+span*4.85f,-4.1f,4.1f),.5f-.5f*cosf(PI*t));
  a.vx=(target-a.x)*15.f;
  a.v=mix(a.v,entry*cosf(angle)*(1-.49f*t),1-expf(-dt*13));
  a.steer=arc>0?1:-1;a.drift=a.steer*sinf(t*PI);a.slide=abs(a.drift);
  if(turn<=0){base+=arc;sign=-sign;a.recovery=.25f;a.vx*=.4f;}
  return angle;
 }
} maneuver;
// 氮气从紫焰过渡到白金色爆发。加速带沿用独立青蓝双焰。
constexpr int jetHue[]={0,0xb77cff,0xf05dff,0xff447b,0xff7528,0xffce45};
constexpr int jetCore[]={0,0xeecaff,0xffbdfb,0xffb5cc,0xffdaa1,0xfff6ce};
// 使用和显示统一计时。加速带与氮气的推力和中断条件各自独立。
float padDuration35(){return course==4?.63f:.83f;}
// boost 的单位是一包。只有整数部分可用，全喷模式可一次消耗多包。
struct Nitrous{
 static constexpr float duration=1.32f;
 static constexpr int capacity=5;
 // 从最早到最晚排列，只有仍在燃烧的包参与推力。旧包耗尽时逐层退回。
 array<float,capacity> clocks{};
 static constexpr float fullHold=.80f;
 static constexpr float factor[]={0,1.f,1.8f,2.7f,3.7f,5.f};
 float left=0,pulse=0,received=0,empty=0,ignition=0;
 int hits=0,links=0,requests=0;
 bool down=false;
 int count()const{return min(capacity,int(boost));}
 bool full()const{return links==capacity;}
 void earn(float amount){
  int old=count();boost=min(float(capacity),boost+amount);
  if(count()>old)received=.52f;
 }
 void cancel(){left=pulse=ignition=0;links=requests=0;clocks.fill(0);}
 float update(Driver &a,bool held,bool valid,float speed){
  int taps=requests?requests:int(held&&!down);requests=0;down=held;
  pulse=max(0.f,pulse-dt);ignition=max(0.f,ignition-dt);
  received=max(0.f,received-dt);empty=max(0.f,empty-dt);
  if(!valid){cancel();a.nitro=false;return 0;}
  int live=0;
  for(int i=0;i<links;i++){
   float t=clocks[i]-dt;
   if(t>0)clocks[live++]=t;
  }
  links=live;
  // 一键模式只清空完整氮气包，保留充能进度，五层已满时不浪费库存。
  if(allNitro&&taps>0)taps=max(1,count());
  while(taps-->0&&links<capacity){
   if(count()==0){empty=.43f;break;}
   boost-=1;hits++;clocks[links++]=duration;pulse=.26f;empty=0;
   if(full()){
    // 五包点火给较早喷出的包补足共燃时间，起爆后依次熄灭。
    for(int j=0;j<capacity;j++)clocks[j]=max(clocks[j],fullHold+j*.105f);
    ignition=fullHold;
   }
  }
  left=links?clocks[links-1]:0;
  if(speed>7&&wall<=0){
   float gain=.039f+.155f*slipstream;
   if(a.lift>.10f)gain+=.088f;
   else if(a.slide>.29f&&abs(a.steer)>.22f&&speed>10)gain+=.72f*abs(a.steer)*a.slide;
   earn(gain*dt);
  }
  a.nitro=links>0;
  float base=1.96f*factor[links]+.67f*sat(pulse*5.5f);
  float impact=full()?3.4f*sat((ignition-.49f)/.235f):0.f;
  return (base+impact)*sat(left*7.f);
 }
} gasKit;
