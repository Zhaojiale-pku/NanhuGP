// 剧情只追加里程事件，所有驱动、碰撞、姿态插值与普通赛车共用。
#include "bog22.h"
struct StageBook22{
 bool loaded=false;
 float best[4]={};const char* book="dispatch22.txt";
 void read(){
  if(loaded)return;
  fill_n(best,4,0.f);
  loaded=true;
  string key;ifstream f(Storage31::readPath(recordPath29("chapter1.txt")));if(f>>key&&key=="PARALLEL")f>>best[0];
  ifstream g(Storage31::readPath(recordPath29(book)));
  for(int i=1;i<=3;i++)if(!(g>>best[i])||!isfinite(best[i])||best[i]<0)best[i]=0;
 }
 void clearTime(int k){
  read();if(mixed29||k<1||k>3||elapsed<=0||(best[k]>0&&best[k]<=elapsed))return;
  best[k]=elapsed;if(!test){ostringstream f;for(int j=1;j<=3;j++)f<<best[j]<<"\n";writeAtomic(recordPath29(book),f.str());}
 }
} stage22,freight24{false,{},"heavy24.txt"};
#include "choice24.h"
struct Dispatch {
 int reel=0,cam=0,sent=0;bool boarded=false;
 int release23=0;bool held23=false;
 void releaseStep23(){
  bool pressed=keys[VK_SPACE]||pad.held(XINPUT_GAMEPAD_A);
  if(part==1&&me.s>674&&me.s<809&&release23==0&&pressed&&!held23)
   release23=me.s<744?1:me.s<=779?2:3;
  held23=pressed;
 }
 float film=0,soil=0,trackHold=0,heave=0,roll=0,skid=0,reward=0,damper=0;
 void play(int k){reel=k;film=0;}
 int cue()const{
  if(!reel)return -1;
  for(int i=0;i<int(size(lines22));i++){
   auto &a=lines22[i];if(a.scene==reel&&film>=a.start&&film<a.start+a.n/44100.f)return i;
  }return -1;
 }
 bool theatre()const{return reel&&reel<=8&&phase!=Pause;}
 float rate()const{
  if(!sortie||theatre()||phase!=Drive||part!=1)return 1;
  return 1-(.448f+.323f*eased((me.s-784)/22)*eased((834-me.s)/19))*eased((me.s-599)/60.f)*eased((855-me.s)/39.f);
 }
 void endReel(){
  if(reel==7)boarded=true;
  if(reel==8){rescued=true;checkpoint=2056;limit+=23;me.v=0;gasKit.earn(2.f);}
  play(0);
 }
 bool advance(){
  if(phase==Pause||!reel)return false;
  bool hold=theatre();film+=dt;
  if(film>=lengths22[reel])endReel();
  return hold;
 }
 void radio(int n){if(!reel&&!(sent&(1<<n))){play(n);sent|=1<<n;}}
 float roadPeak24=0;
 float budget24(int i)const{return heavy24?(i==1?214.f:i==2?225.f:147.f):(i==1?106.f:i==2?107.f:93.f);}
 int part=0;bool brief=false,rescued=false;
 float limit=0,health=100,flash=0,impact=0,land=-10,leave=0,drift=0,wait=0,stall=0,nearMiss=0;
 float trip=0,best=0;int count=0,checkpoint=0;
 struct Obstacle {int s,kind;float lane;bool spent=false;};
 vector<Obstacle> risks;
 int goal()const{return part==1?3170:part==2?3560:rescued?2770:2050;}
 int vehicle()const{return part-1;}
 float lane(const Obstacle& h,float dist)const{
  if(h.kind==1)return h.lane+(.4f+.7f*cosf(h.s))*sin(elapsed*1.9f+h.s);
  if(h.kind==2)return h.lane*(1+3*sat((dist-36)/90));
  return h.lane;
 }
 float meter(const Obstacle& h)const{return h.s+(h.kind==1?9.f*cosf(elapsed*.87f+h.s):0);}
 void reset(int k){
  release23=0;held23=false;play(k);mud22.clear();cam=sent=0;boarded=false;soil=trackHold=heave=roll=skid=reward=damper=0;
  part=k;thread24.start(k);health=100;limit=budget24(k);roadPeak24=0;brief=true;failed=false;
  best=impact=leave=wait=nearMiss=stall=flash=drift=0;land=-10;rescued=false;checkpoint=count=0;
  risks.clear();
  if(k==1)for(int s:{1044,1380,1785,2110,2470,2820})risks.push_back({s,0,(risks.size()%2?1.55f:-1.55f)});
  if(k==2)for(int s:{316,572,857,1080,1290,1590,1800,2095,2360,2704,2960,3170,3390})risks.push_back({s,0,(risks.size()%3==0?1.89f:-1.89f)});
  if(k==3)for(int s:{149,349,480,740,1076,1340,1568,1798,1980,2160,2255,2484,2574,2736}){
   int i=risks.size();risks.push_back({s,i%3?2:1,(i%4==1||i%4==2?-2.07f:2.07f)});
  }
 }
 void rejoin(){
  thread24.spawn();mud22.clear();play(0);wait=0;if(checkpoint<809){release23=0;held23=false;land=-10;}skid=heave=roll=damper=0;
  me=Driver{};me.id=pick;me.color=cars[pick].paint;me.s=checkpoint;me.pitch=atanf(road(me.s).slope);
  me.peak=best;me.v=checkpoint==372?62:12;stall=0;maneuver={};gasKit={};wall=air=0;off=.1f;
  for(auto &b:risks)if(b.s>checkpoint)b.spent=false;
 }
 void tick(){
  limit-=dt;impact-=dt;flash-=dt;nearMiss-=dt;best=max(best,me.peak);
  if((part!=1||me.s>839)&&me.lift<.035f)roadPeak24=max(roadPeak24,abs(me.v));
  if(wall>.39f&&impact<=0){health-=5;impact=.75f;}
  if(abs(me.drift)>.18f&&me.lift<.1f)drift+=abs(me.v)*dt;
  releaseStep23();thread24.tick(health,limit);
  bool hit=part==1&&me.s>=809&&land<0;
  if(hit){
   mud22.touchdown=me.pos();mud22.impulse=elapsed;
   land=elapsed;bool clean=release23==2;
   me.kick=clean?-2.8f:-4.6f;me.v*=clean?(heavy24?.93f:1.19f):release23==0?.88f:.796f;me.tilt=clean?-.024f:-.062f;
   if(clean){gasKit.earn(2);me.carry=1.15f;}
   if(release23==1||release23==3)me.vx+=release23==1?2.64f:-2.64f;
  }
  if(hit)checkpoint=821;
  if(part==1&&!boarded&&me.s>=352){checkpoint=372;play(7);}
  if(part==2&&me.s>205&&me.s<660)radio(9);
  if(part==2&&me.s>1440&&me.s<1950)radio(10);
  if(part==2&&me.s>1740&&me.s<2220)radio(11);
  if(part==3&&me.s>218&&me.s<548)radio(12);
  if(part==3&&rescued&&me.s>2080)radio(13);
  mud22.tick(part,vehicle(),soil,hit);
  reward-=dt;
  if(abs(me.drift)>.16f&&me.lift<.04f&&wall<=0&&abs(me.v)>12)skid+=dt;
  if(wall>0)skid=0;
  if(abs(me.drift)<.09f&&me.lift<.04f){
   if(skid>.39f&&me.power>.42f&&abs(me.x)<4.28f){gasKit.earn(min(.83f,skid*.64f));me.carry=max(me.carry,.63f);reward=.93f;}
   skid=0;
  }
  for(auto &b:risks){
   float d=meter(b)-me.s;
   if(b.spent||d>2.5f)continue;
   b.spent=true;
   if(d< -3)continue;
   float side=me.x-lane(b,d);
   if(abs(side)<(b.kind==1?2.71f:2.29f)&&me.lift<1.55f){
    health-=b.kind==0?11:12;me.v*=.58f;me.vx+=(side<0?-4:4);me.kick=-3.4f;wall=.34f;impact=.88f;
   }else{count++;nearMiss=.67f;gasKit.earn(.5f);}
   if(!b.kind)flash=.55f;
  }
  if(part==3&&!rescued&&me.s>=2026){
   // 给救援点留出减速带。未停车时只能到达屋前，乘客上车前不能冲过任务线。
   if(me.s>2026)me.v=min(me.v,2.0f+1.55f*max(0.f,2050.f-me.s));me.s=min(2050.f,me.s);if(me.s>=2050)me.v=min(me.v,0.f);
   if(me.s>=2026&&abs(me.v)<2.2f){wait+=dt;me.v=0;me.s=clamp(me.s,2026.f,2050.f);}
   else wait=0;
   if(wait>=.36f)play(8);
  }
  if(part==1&&me.s>940&&checkpoint<900)checkpoint=941;
  if(me.s>checkpoint+610&&me.s>950&&me.lift<.001&&!inGap(me.s+18)&&!inGap(me.s-7)&&!inTunnel(me.s)&&abs(road(me.s).curve)<.008)checkpoint=int(me.s);
  if(me.s<0){me.s=0;me.v=max(0.f,me.v);}
  if(health<=0||limit<=0||(part==1&&elapsed>9.8f&&me.s<188&&checkpoint==0)){play(0);failed=true;phase=Finish;}
  else if(me.s>=goal()&&(part<3||rescued)){phase=Finish;failed=false;me.v=0;(heavy24?freight24:stage22).clearTime(part);keepsake24.finish(part,thread24.good());play(part+3);}
 }
} mission;
