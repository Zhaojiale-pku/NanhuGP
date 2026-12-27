// 剧情路段以米计，车辆与列车各自积分。领跑差只在起点和重生时初始化。
#include "lines20.h"
struct TrafficCar{
 float start,speed,phase;int lane,id,paint;bool hit=false,seen=false;
 float x()const{return (lane-1.5f)*3.5f;}
 float pos(float t)const{return start+speed*t+6.f*sinf(.41f*t+phase);}
};
struct StationRun{
 int finish=0,passed=0,lane=2,button=0,hits=0,overtakes=0,close=0,dodges=0;
 float lead=29,vRail=350.f/3.6f,hold=0,flick=0,cool=0,tail=0,endSpeed=0,coast=0,flash=0;
 float savedTime=0,savedLead=29,savedBoost=1,savedSpeed=300.f/3.6f;int savedHits=0,savedCars=0,savedClose=0,savedLane=2;
 float sceneTime=0;
 bool intro=false,ending=false;
 vector<TrafficCar> vehicles;
 void read(){
  course=14;flying=false;
  route=readFile<Section>("rail-route.bin");N=int(route.size());
  ifstream in("data/rail-layout.txt");in>>finish;arches[0]=0;
  for(int i=0;i<4;i++){
   in>>gates[i];arches[i+1]=gates[i];
   if(!in||gates[i]<=arches[i]||gates[i]>=finish)throw runtime_error("express checkpoints");
  }
  gates[4]=finish;
  if(finish!=12800||N<finish+1000)throw runtime_error("express length");
  gaps.clear();jumps.clear();panes.clear();hallSigns.clear();tunnels.clear();zones.clear();
  hairpins.clear();roadTurns.clear();fireworks.clear();gantries.clear();
  vehicles.clear();
  unsigned seed=24711;
  auto roll=[&](int m){seed=seed*1664525+1013904223;return int((seed>>10)%m);};
  // 不会生成整排路障。最密集时，相邻两排的空车道最多相隔一条车道。
  int path=1;
  for(int i=0,m=268;m<finish;i++){
   int mask=0;int count=i<7?1:i<21?2:(i%4==2?3:2);
   if(i>0){int d=roll(2)?1:-1;path+=path==0?1:path==3?-1:d;}
   for(int j=0;j<count;j++){
    int l=i==0?2:roll(4);while(l==path||(mask&(1<<l)))l=(l+1)%4;
    mask|=1<<l;
    int types[]={0,1,2,3,6,7,10,11,12,15,19};
    int paints[]={0x294777,0xb52d26,0x868c9a,0x1b252e,0xf0b426,0xa1b4ab,0x434a63};
    vehicles.push_back({float(m+roll(13)),29.f+(roll(9)-4)*.075f,roll(62)*.1f,l,types[roll(11)],paints[roll(7)]});
   }
   m+=(i<8?270:i<22?227:188)+roll(44);
  }
 }
 void reset(){
  lead=savedLead=29;vRail=350.f/3.6f;lane=savedLane=2;button=passed=hits=overtakes=close=dodges=savedHits=savedCars=savedClose=0;
  ending=false;sceneTime=0;tail=coast=hold=flick=cool=flash=savedTime=0;savedBoost=1;savedSpeed=300.f/3.6f;
  for(auto &v:vehicles)v.hit=v.seen=false;
 }
 bool museum()const{return ending&&tail>=16.f;}
 float train(float carS)const{return carS+lead;}
 void lateral(float steer,bool drift,float x,float &vx,float v){
  int input=(steer>.29f)-(steer<-.29f);hold-=dt;flick=max(0.f,flick-dt);
  if(input&&(button!=input||hold<=0)){
   int next=clamp(lane+input,0,3);
   if(next!=lane&&drift&&v>16){flick=.42f;dodges++;}
   lane=next;hold=drift?.345f:.515f;
  }
  button=input;
  float target=3.5f*(lane-1.5f),r=flick>0?14.2f:8.9f;
  float maximum=min(abs(v)*.41f,flick>0?13.7f:8.65f);
  vx=clamp(vx+dt*((target-x)*r*r-2*r*vx),-maximum,maximum);
 }
} station;
float railTime=0;
