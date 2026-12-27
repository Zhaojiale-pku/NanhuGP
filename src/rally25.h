// 天山拉力。全程以 1 m 路桩做弧长索引，正的转向、横移及曲率均指向驾驶员右侧。
namespace Rally {
constexpr int total=3;
enum Scene { Card, Count, Live, Hold, Cross, Results, Replay };
bool active=false,showGhost=true,series=true;
int ss=-1,slot=0,tyre=0,camera=0;
Scene scene=Card,priorScene=Card;
float elapsed=0,penalty=0,cin=0,splitAge=0,impact=0,damage=0,peak=0,topAir=0,offSec=0,lastSpeed=0;
float tour=0,previous=0,gap=0,newRecord=0;
int split=0,gear=1;
struct Trace{float time,s,x,yaw,h,pitch,roll;};
vector<Trace> ghost,run;
float best[4]={},bestTour=0,passed[3]={},times[3]={},pbs[4][3]={};
struct Pos {V p;float yaw=0,k=0,grade=0,bank=0;
 V f()const{return {cosf(yaw),-sinf(yaw),0};}
 V r()const{return {-sinf(yaw),-cosf(yaw),0};}
 V at(float x=0,float z=0)const{return p+r()*x+Z*(x*bank+z);}
};
struct Pace{int at,len,sign,level;float radius;int sound()const{
 return !sign?level:level==0?18+(sign>0):1+level+(sign>0?6:0);
}};
vector<Pos> road;
vector<Pace> book;
int length=0;
struct Vehicle {
 float s=0,x=0,v=0,side=0,angle=0,rate=0,steer=0,gas=0,brake=0,hand=0,spin=0;
 float height=0,vertical=0,heave=0,pitch=0,lean=0,slip=0,acc=0,rpm=1000,shift=0;
 float shake=0,dip=0,camTurn=0,dirt=0,driftView=0,burst=0,blast=0;
} a;
// 两位预先完赛的车手。分段基准由试车圈标定，比赛中不按玩家车速改写。
constexpr float rivals[3][4]={{40.6f,83.9f,128.3f,164.48f},{50.4f,102.3f,154.1f,196.72f},{43.1f,91.7f,141.7f,179.24f}};
constexpr float other[3]={175.86f,205.19f,190.47f};
float leader(int n){
 if(ss==3){constexpr float ref[]={258,517,774,1008};return ref[n];}
 float t=0;for(int k=series?0:ss;k<=ss;k++)t+=rivals[k][k==ss?n:3];return t;
}
int rank25(){
 float t=0;for(int k=series?0:ss;k<=ss&&k<3;k++)t+=other[k];float value=series?tour:elapsed+penalty;
 return 1+(value>leader(3))+(value>(ss==3?1115.f:t));
}
// 完赛后的三个机位从本局轨迹采样，不替换个人影车。
vector<Vehicle> takes;
Vehicle finalCar;
float filmTime=0,filmMark=0;
int shot=0,frame25=0;
bool measure=false;
Trace trace();
void record25(){
#ifdef CHIJING_RETAIL
 if(!run.empty()&&run.back().time>=elapsed+penalty-.00001f){
  run.back()=trace();takes.back()=a;return;
 }
 if(run.size()>=170000){
  // 超长自由驾驶按时间顺序保留半数样本，避免一次卡车耗尽内存。
  size_t n=0;
  for(size_t i=0;i<run.size();i+=2){run[n]=run[i];takes[n++]=takes[i];}
  run.resize(n);takes.resize(n);
 }
#endif
 run.push_back(trace());takes.push_back(a);
}
float ease(float t){t=sat(t);return t*t*(3-2*t);}
float smooth25(float v,float b,float hz){return v+(b-v)*(1-expf(-dt*hz));}
#include "boost28.h"
float kmh(){return sqrtf(a.v*a.v+a.side*a.side)*3.6f;}
Pos sample(float s){
 s=clamp(s+70,0.f,float(road.size()-2));int i=int(s);float t=s-i;
 auto&b=road[i];auto&c=road[i+1];
 return {b.p+(c.p-b.p)*t,mix(b.yaw,c.yaw,t),mix(b.k,c.k,t),mix(b.grade,c.grade,t),mix(b.bank,c.bank,t)};
}
float half(float s){return (ss==1?3.91f:4.32f)+.325f*sinf(.011f*s+ss)+.23f*cosf(.033f*s);}
#include "shelf27.h"
float river(float x){return ss==0?-103+43*sinf(x*.00565f+.5f)+17*sinf(.015f*x):ss==1?-193+77*sinf(x*.00565f+.5f):-153-200*ease((x-2600)/940)+45*sinf(.0063f*x+.5f);}
float pass26(float x){
 return 19+345*ease((x-2650)/5750)-328*ease((x-10300)/5950)+48*ease((x-17130)/3200)-45*ease((x-20600)/3500);
}
float ground(float x,float y){
 if(ss==3){
  return pass26(x)+4.38f*sinf(x*.00638f+y*.0028f)+2.48f*sinf(x*.0107f-y*.007f)+1.19f*cosf(x*.0187f+y*.0047f);
 }
 float edge=y-river(x);
 float rolling=2.7f*sinf(x*.016f+.011f*y)+1.7f*sinf(.033f*x-.016f*y)+6.6f*cosf(.005f*x+.0121f*y);
 float base=16+rolling*.61f+2.1f*sinf(.011f*x);
 if(ss==1)base+=.127f*(y+80)+.036f*x+rolling*.48f;
 if(ss==2)base+=max(0.f,99-.032f*x)+.066f*y+rolling*.62f;
 return max(4.f,base)*ease((abs(edge)-21)/85)-1.7f;
}
float zone(float s,int code,float reach){
 float t=0;
 auto it=lower_bound(book.begin(),book.end(),s-reach,[](const Pace&b,float x){return b.at<x;});
 for(;it!=book.end()&&it->at<s+reach;++it)if(!it->sign&&it->level==code)t=max(t,ease((reach-abs(s-it->at))/(reach*.58f)));
 return t;
}
float ford(float s){return zone(s,16,17);}
float rocks(float s){return zone(s,20,72);}
float bridge(float s){return zone(s,15,26);}
float zAt(float s,float x){
 auto q=sample(s);return q.p.z+x*q.bank-.041f*powf(min(abs(x)/4.f,2.f),2)+.014f*sinf(1.44f*s)*sinf(.45f*x)+.029f*rocks(s)*sinf(1.64f*s+.95f*x);
}
#include "contact28.h"
#include "wreck28.h"
void layout(int k){
 ss=k;road.clear();book.clear();int at=-70;float heading=0;V p{-70,0,0};
 auto place=[&](float c){
  Pos q{p,heading,c};road.push_back(q);
  heading+=c*.5f;p=p+V{cosf(heading),-sinf(heading),0};heading+=.5f*c;at++;
 };
 auto line=[&](int n){for(int i=0;i<n;i++)place(0);};
 auto event=[&](int type,int where){book.push_back({at+where,0,0,type,0});};
 // 弯前、弯后各留一段递变曲率。路书中的数字越小，弯越急。
 auto turn=[&](int before,int level,int degrees){
  line(before);
  const float radii[]={19,26,38,58,88,136,224};
  float R=radii[level];int side=degrees<0?-1:1;
  int l=max(24,int(abs(degrees)*D*R+.5f)),e=min(l/3,level<2?10:17);
  book.push_back({at,l+e,side,level,R});
  for(int i=0;i<l+e;i++)place(degrees*D/l*min(ease((i+.5f)/e),ease((l+e-i-.5f)/e)));
 };
 line(70);
 if(ss==3){
#include "route26.h"
 }else if(ss==0){
  turn(218,5,-43);turn(63,4,75);turn(97,3,-68);event(14,108);turn(232,4,65);
  turn(82,2,-92);turn(57,3,79);event(15,119);turn(235,5,-43);turn(79,3,78);
  event(20,85);turn(202,2,-110);turn(47,3,87);turn(98,4,-57);event(16,130);
  turn(261,3,76);turn(60,2,-89);event(14,117);turn(237,4,72);turn(61,4,-50);turn(66,6,27);
 }else if(ss==1){
  turn(147,3,-58);event(20,69);turn(171,2,86);turn(70,3,-93);turn(104,4,55);
  turn(94,0,-163);turn(154,2,55);turn(72,2,-49);turn(81,1,154);
  event(14,102);turn(257,3,-75);turn(28,2,84);turn(49,3,-64);turn(88,1,91);
  event(15,135);turn(251,2,-115);turn(52,3,96);turn(99,0,-165);
  turn(245,1,158);event(20,140);turn(248,3,-63);turn(66,5,54);
 }else{
  turn(194,6,-29);event(14,148);turn(294,4,66);turn(41,3,-69);turn(44,2,81);
  turn(89,2,-104);turn(45,4,67);event(15,158);turn(278,5,-42);
  turn(49,2,107);turn(79,1,-124);event(14,94);turn(224,4,89);turn(33,3,-72);
  turn(69,5,48);event(20,82);turn(182,1,72);turn(79,1,-135);turn(52,4,74);
  event(14,131);turn(274,5,-55);turn(68,3,82);turn(63,5,-54);
 }
 line(246);length=at;event(17,0);line(160);
 for(int i=0;i<int(road.size());i++){
  auto &q=road[i];float m=i-70;
  q.p.z=ground(q.p.x,q.p.y)+.84f+.086f*sinf(m*.168f)+.048f*cosf(m*.296f);
  for(auto &b:book)if(!b.sign){
   float d=m-b.at;
   if(b.level==14)q.p.z+=3.6f*expf(-d*d/(d<0?680.f:205.f));
   if(b.level==15)q.p.z+=.49f*ease((39-abs(d))/23.f);
   if(b.level==16)q.p.z-=.34f*ease((23-abs(d))/16.f);
  }
  q.bank=-.027f*clamp(q.k*67,-1.f,1.f)+.016f*sinf(m*.041f);
 }
 for(int i=1;i+1<int(road.size());i++)road[i].grade=(road[i+1].p.z-road[i-1].p.z)*.5f;
}
// 两个极速档各自保存三段联赛、独立长赛段、分段成绩和四辆影车。
// 轮胎、镜头等偏好仍共用一份配置。
// TS28 最后一项沿用旧存档的 0 逐沙、1 Polo。换车只影响拉力，上次竞技选车独立保留。
struct Car102{
 int garage;const char* name;const char* engine;const char* prefix;
 float power,grip,response,front,rear,r;
};
constexpr Car102 garage102[]={
 {28,"逐沙 17","1.6 T","ridge-",1,1,1,1.05f,1.51f,.326f},
 {27,"Polo R5","1.6 T","",1,1,1,1.05f,1.51f,.326f},
 {29,"Lancer EVO VI","2.0 T","evo6-",1.073f,1.036f,1.027f,1.042f,1.468f,.325f},
 {30,"Impreza WRC97","2.0 T","wrc97-",1.051f,1.058f,1.061f,1.079f,1.441f,.323f},
 {31,"quattro S1 E2","2.1 T","s1e2-",1.164f,.992f,1.036f,.927f,1.297f,.325f},
 {32,"Delta HF Integrale","2.0 T","delta-",1.065f,1.048f,1.082f,1.047f,1.433f,.314f}
};
static_assert(size(garage102)==rallyEnd102-rallyBase101);
int machine102=0,preview102=-1,view102=0;
const Car102& spec102(){return garage102[machine102];}
int showCar102(){return preview102<0?machine102:preview102;}
int boardMode29=-1;
string timing33(string key){return recordPath29(spec102().prefix+key);}
bool runLimit29=false,validMode29=true;
#ifdef CHIJING_RETAIL
string runFile();
void saveRecords();
#include "rally32_rules.h"
#endif
string recordFile(){return timing33("tianshan25.txt");}
string longRecord29(){return timing33("tianshan26.txt");}
string stageGhost104(int i){return timing33(i==3?"tianshan26.ghost":"tianshan25-"+to_string(i)+".ghost");}
string runFile(){return stageGhost104(ss);}
#ifdef CHIJING_RETAIL
// 新轨迹尾部附带实测的三次过门时间。旧版读取完帧数组即停止，不需要改写旧赛段。
struct Timing104 {
 uint32_t magic=0x34305353;int index,model,cap;float total,gates[3];
};
static_assert(sizeof(Timing104)==32&&sizeof(Trace)==28);
bool storeRun104(float t){
 int m=int(run.size());
 if(m<2||m>180000||abs(run.back().s-length)>2||abs(run.back().time-t)>.15f)return false;
 Timing104 meta{0x34305353,ss,machine102,int(speedLimit),t,{passed[0],passed[1],passed[2]}};
 ostringstream out;out.write((char*)&m,4);out.write((char*)run.data(),m*sizeof(Trace));
 out.write((char*)&meta,sizeof meta);
 return out&&writeAtomic(runFile(),out.str());
}
void restoreTiming104(int i){
 if(!Storage31::active)return;
 auto path=Storage31::readPath(stageGhost104(i));if(path.empty())return;
 ifstream in(path,ios::binary|ios::ate);if(!in)return;
 auto bytes=in.tellg();int n=0;in.seekg(0);in.read((char*)&n,4);
 if(n<2||n>180000||bytes!=streamoff(4+n*sizeof(Trace)+sizeof(Timing104)))return;
 Trace last{};Timing104 t{};
 in.seekg(4+(n-1)*sizeof(Trace));in.read((char*)&last,sizeof last);in.read((char*)&t,sizeof t);
 if(!in||t.magic!=0x34305353||t.index!=i||t.model!=machine102||t.cap!=int(speedLimit)||
    !isfinite(last.time)||!isfinite(t.total)||t.total<=1||abs(t.total-last.time)>.15f||
    !(0<t.gates[0]&&t.gates[0]<t.gates[1]&&t.gates[1]<t.gates[2]&&t.gates[2]<t.total))return;
 if(!best[i]||t.total<best[i]){
  best[i]=t.total;copy_n(t.gates,3,pbs[i]);report<<"profile: stage time restored from "<<stageGhost104(i)<<endl;
 }
}
#endif
void records(){
 if(boardMode29!=int(speedLimit)){
  boardMode29=int(speedLimit);
  tour=previous=gap=newRecord=splitAge=0;split=0;
  fill_n(times,3,0);fill_n(passed,3,0);
 }
#ifdef CHIJING_RETAIL
 passport32.load();
#endif
 ifstream f(Storage31::readPath(recordFile()));string tag;
 fill_n(best,4,0);bestTour=0;ghost.clear();
 for(auto& row:pbs)fill_n(row,3,0);
 ifstream longStage(Storage31::readPath(longRecord29()));
 if(longStage>>best[3])for(float&x:pbs[3])longStage>>x;
 if(f>>tag&&tag=="SS25A"){
  for(int i=0;i<3;i++){f>>best[i];for(float &x:pbs[i])f>>x;}
  f>>bestTour;
 }
#ifdef CHIJING_RETAIL
 for(int j=0;j<4;j++){
  float last=0;bool ok=isfinite(best[j])&&best[j]>1;
  for(float v:pbs[j]){ok=ok&&isfinite(v)&&v>last&&v<best[j];last=v;}
  if(!ok){best[j]=0;fill_n(pbs[j],3,0);}
  restoreTiming104(j);
 }
 if(!isfinite(bestTour)||bestTour<0)bestTour=0;
#endif
}
void readGhost(){
#ifdef CHIJING_RETAIL
 firstPass32.clear();
#endif
 if(boardMode29!=int(speedLimit))records();
 ghost.clear();if(ss<0||ss>=4||practice()||best[ss]<=0)return;
#ifdef CHIJING_RETAIL
 if(iron32())return;
#endif
 ifstream f(Storage31::readPath(runFile()),ios::binary);if(!f)return;
 int n=0;f.read((char*)&n,sizeof(n));if(n<2||n>180000)return;
 ghost.resize(n);f.read((char*)ghost.data(),n*sizeof(Trace));
 if(!f||abs(ghost.back().s-length)>2||abs(ghost.back().time-best[ss])>.15f)ghost.clear();
#ifdef CHIJING_RETAIL
 float t=-1;
 for(const auto& v:ghost){
  if(!isfinite(v.time)||!isfinite(v.s)||!isfinite(v.x)||!isfinite(v.yaw)||!isfinite(v.h)||
     !isfinite(v.pitch)||!isfinite(v.roll)||v.time<=t||v.s<0||v.s>length+2||
     abs(v.x)>25||v.h<0||v.h>200||abs(v.roll)>10||abs(v.pitch)>10||abs(v.yaw)>10){
   ghost.clear();firstPass32.clear();break;
  }
  t=v.time;
  if(firstPass32.empty()||v.s>firstPass32.back().s)firstPass32.push_back(v);
 }
#endif
}
void saveRecords(){
 if(boardMode29!=int(speedLimit))return;
 if(ss==3){ostringstream ext;ext.precision(9);ext<<best[3];for(float t:pbs[3])ext<<" "<<t;ext<<"\n";writeAtomic(longRecord29(),ext.str());return;}
 ostringstream out;out.precision(9);out<<"SS25A\n";
 for(int i=0;i<3;i++){out<<best[i];for(auto t:pbs[i])out<<" "<<t;out<<"\n";}out<<bestTour<<"\n";
 writeAtomic(recordFile(),out.str());
}
void storeTime(){
#ifdef CHIJING_RETAIL
 score32();
#else
 if(measure||practice()||!validMode29||runLimit29!=speedLimit||boardMode29!=int(speedLimit)){newRecord=0;return;}
 float t=elapsed+penalty;previous=best[ss];newRecord=!previous||t<previous;
 if(series&&ss<3){
  tour+=t;times[ss]=t;
  if(ss==2&&times[0]>0&&times[1]>0&&(bestTour<=0||tour<bestTour))bestTour=tour;
 }
 if(newRecord){
  best[ss]=t;copy_n(passed,3,pbs[ss]);
  ostringstream out;int m=int(run.size());out.write((char*)&m,4);out.write((char*)run.data(),m*sizeof(Trace));writeAtomic(runFile(),out.str());
 }
 saveRecords();
#endif
}
Trace trace(){return {elapsed+penalty,a.s,a.x,a.angle,a.height,a.pitch,a.lean};}
void loadStage(int k);
void reset(){
 if(boardMode29!=int(speedLimit))records();
 runLimit29=speedLimit;validMode29=true;
 a={};elapsed=penalty=splitAge=impact=damage=peak=offSec=gap=topAir=0;
 split=0;gear=1;bottles28={};wreck28={};run.clear();takes.clear();cin=0;fill_n(passed,3,0);a.pitch=sample(0).grade;
#ifdef CHIJING_RETAIL
 challenge32={};newRecord=previous=lastSpeed=0;
 if(iron32()){damage=carryDamage32;bottles28.stock=carryStock32;}
#endif
 if(practice()){
  a.s=start27();a.pitch=sample(a.s).grade;ghost.clear();newRecord=0;
 }else readGhost();
}
void start(){reset();scene=Count;
#ifdef CHIJING_RETAIL
 if(Bind31::cfg.skip)cin=3.15f;
#endif
}
void leave(){preview102=-1;active=false;lobby=true;choice=6;scene=Card;wreck28={};bottles28={};a={};}
// 与旧车库的设置、成绩及影车完全分开。
void saveOptions(){
 ostringstream out;out<<"TS28 "<<tyre<<" "<<camera<<" "<<showGhost<<" "<<machine102<<"\n";
 writeAtomic(userFile("tianshan25.cfg"),out.str());
}
void loadOptions(){
 ifstream f(Storage31::readPath(userFile("tianshan25.cfg")));string tag;int t,c;bool n,g;
 if(!(f>>tag>>t>>c)||t<0||t>1||c<0||c>2)return;
 if(tag=="TS25"){if(!(f>>n))return;}else if(tag!="TS28")return;
 if(f>>g){tyre=t;camera=c;showGhost=g;int m=0;if(f>>m&&m>=0&&m<int(size(garage102)))machine102=m;}
}
#ifdef CHIJING_RETAIL
void enter(){
 tutorial32=false;practice27=-1;preview102=-1;loadOptions();lobby=false;active=true;series=false;slot=1;
 clean32();records();loadStage(0);scene=Card;reset();
}
#else
void enter(){practice27=-1;loadOptions();lobby=false;active=true;series=false;slot=4;tour=0;fill_n(times,3,0);records();loadStage(3);scene=Card;reset();}
#endif
void endReplay(){scene=Results;a=finalCar;cin=0;}
void seek25(){
 // 低机位、弯顶俯拍、追拍。按时间检索，复位前后的空档不做穿越插值。
 constexpr int marks[4][3]={{829,1190,2685},{981,1622,2850},{480,1996,3391},{1236,12966,25374}};
 shot=min(2,int(cin/5));filmMark=practice()?focus27[practice27][shot]:marks[ss][shot];
#ifdef CHIJING_RETAIL
 auto k=find_if(run.begin(),run.end(),[](const Trace& t){return t.s>=filmMark;});
#else
 auto k=lower_bound(run.begin(),run.end(),filmMark,[](Trace t,float m){return t.s<m;});
#endif
 if(k==run.end())k--;
 float rate=shot==1?.93f:.64f;filmTime=k->time+(cin-5*shot-2.51f)*rate;
 auto hi=lower_bound(run.begin(),run.end(),filmTime,[](Trace t,float m){return t.time<m;});
 frame25=clamp(int(hi-run.begin()),1,int(run.size()-1));
 auto &l=takes[frame25-1],&r=takes[frame25];
 float delta=run[frame25].time-run[frame25-1].time;
 float t=delta>.15f?0:sat((filmTime-run[frame25-1].time)/max(.00001f,delta));a=l;
 for(auto m:{&Vehicle::s,&Vehicle::x,&Vehicle::angle,&Vehicle::height,&Vehicle::pitch,&Vehicle::lean,&Vehicle::steer,&Vehicle::v,&Vehicle::rpm,&Vehicle::dip,&Vehicle::brake,&Vehicle::burst,&Vehicle::blast})
  a.*m=mix(l.*m,r.*m,t);
 a.spin=l.spin+t*delta*l.v/spec102().r;
}
#ifdef CHIJING_RETAIL
#include "rally32_input.h"
#else
void control(){
 bool ok=tap(VK_RETURN),esc=tap(VK_ESCAPE);
 if(tap('M'))music=!music;if(tap('V'))mute=!mute;
 if(tap('G')||tap('L')){showGhost=!showGhost;saveOptions();}
 if(tap('Q')){leave();return;}
 if(scene==Card){
  if(esc){leave();return;}
  if(boardMode29!=int(speedLimit))reset();
  int d=(tap(VK_RIGHT)||tap('D'))-(tap(VK_LEFT)||tap('A'));
  if(ss==3)for(int n=0;n<=8;n++){
   if(tap('0'+n)||tap(VK_NUMPAD0+n)){practice27=n-1;reset();break;}
  }
  if(d){practice27=-1;slot=(slot+d+5)%5;series=slot==0;tour=0;loadStage(max(0,slot-1));reset();}
  if(tap('N')||tap('O')){allNitro=!allNitro;savePreferences();}
  if(tap('T')||tap('X')){tyre^=1;saveOptions();}
  if(ok)start();return;
 }
 if(scene==Hold){
  if(esc||ok||tap('P'))scene=priorScene;
  else if(tap('R'))start();return;
 }
 if(scene==Replay){if(ok||esc||tap('F'))endReplay();return;}
 if(scene==Results){
  if((tap('F')||tap('X'))&&run.size()>2){scene=Replay;finalCar=a;cin=0;seek25();return;}
  if(ok&&series&&ss<2){loadStage(ss+1);start();}
  else if(esc||ok){scene=Card;slot=series?0:ss+1;tour=0;fill_n(times,3,0);loadStage(max(0,slot-1));reset();}
  else if(tap('R')){if(series)tour-=times[ss];start();}return;
 }
 if(scene==Cross){if(ok||esc)scene=Results;return;}
 if(esc||tap('P')||(!focus&&!test)){priorScene=scene;scene=Hold;return;}
 if(tap('C')){camera=(camera+1)%3;saveOptions();}
 if(scene==Count&&ok&&cin<3.15f){cin=3.15f;}
 if(scene==Live&&!wreck28.active){
  int count=jetEdges?jetEdges:int(tap(VK_SHIFT))+int(tap(VK_CONTROL));
  if(pad.held(XINPUT_GAMEPAD_RIGHT_SHOULDER)&&tap('O'))count++;
  bottles28.queue=min(5,bottles28.queue+count);
 }
}
#endif
struct Input{float wheel,gas,brake,hand;};
Input readControls(){
 float w=float(keys['D']||keys[VK_RIGHT])-float(keys['A']||keys[VK_LEFT]);
 return {abs(w)>.1f?w:pad.turn,max(float(keys['W']||keys[VK_UP]),pad.gas),max(float(keys['S']||keys[VK_DOWN]),pad.brake),float(keys[VK_SPACE]||pad.held(XINPUT_GAMEPAD_X))};
}
void step(Input in){
 if(scene==Card||scene==Results){cin+=dt;return;}
 // 赛中意外改变限速的圈不参加任一档位的成绩比较。
 if((scene==Count||scene==Live||scene==Hold)&&speedLimit!=runLimit29){validMode29=false;ghost.clear();}
 if(scene==Hold)return;
 cin+=dt;
 if(scene==Replay){if(cin>=15)endReplay();else seek25();return;}
 if(scene==Cross){
  // 成绩已经封存。让车在终点后的短缓冲段慢放滑行，防止高速冲出可采样路基。
  float step=dt*min(.52f,19.f/max(1.f,a.v));
  float old=a.s;
  a.s=min(float(road.size())-72.f,a.s+step*a.v);a.v*=expf(-dt*.48f);
  a.burst*=expf(-dt*6);a.blast=0;a.spin+=(a.s-old)/spec102().r;
  a.angle*=expf(-dt*2);a.x*=expf(-dt*.47f);a.height*=expf(-dt*4);
  if(cin>3.1f||Bind31::cfg.skip)scene=Results;
  return;
 }
 if(scene==Count){a.rpm=1140+in.gas*(3450+450*sin(37*cin));if(cin>=5.75f){scene=Live;cin=0;record25();}return;}
 impact=max(0.f,impact-dt);splitAge=max(0.f,splitAge-dt);
 if(wreck28.active){wreck28.step();return;}
#ifdef CHIJING_RETAIL
 challenge32.tick();challenge32.shift(in.gas,in.brake,in.hand);
#else
 elapsed+=dt;
#endif
 bottles28.burn();
 Pos q=sample(a.s);float edge=abs(a.x)-half(a.s),shoulder=ease((edge+.94f)/1.49f);
 float stones=rocks(a.s),water=ford(a.s),deck=bridge(a.s);
 float traction=(.986f-.15f*stones-.282f*water+.066f*deck)*(1-.45f*shoulder);
 traction*=tyre?.945f+.144f*stones+.17f*water+.15f*shoulder:1.f;
#ifdef CHIJING_RETAIL
 float mud=mud32(a.s,a.x);
 float extraStone=max(0.f,loose32(a.s)-stones);
 traction*=1-(tyre?.112f:.240f)*mud-(tyre?.033f:.126f)*extraStone;
 stones+=extraStone;
#endif
 const auto& vehicle=spec102();
 traction*=vehicle.grip;
 float v=a.v,h=dt;
 a.steer=smooth25(a.steer,in.wheel,abs(in.wheel)<.03f?10.f:a.steer*in.wheel<0?13.f*vehicle.response:7.7f*vehicle.response);
 a.gas=smooth25(a.gas,in.gas,15);a.brake=smooth25(a.brake,in.brake,19);a.hand=smooth25(a.hand,in.hand,18);
 float steer=a.steer*(.072f+.489f/(1+v*v*.00297f));
 float drive=min(8.05f,136.f/max(12.f,abs(v)))*vehicle.power*a.gas*(1-.34f*damage)*(a.shift>0?.36f:1.f);
 float brake=min(1.f,a.brake+a.hand*.48f)*min(10.6f,abs(v)*9.f);
 float mass=1230,lf=vehicle.front,lr=vehicle.rear,L=lf+lr;
 float forward=drive-brake;
 float lateral=0,groundZ=zAt(a.s,a.x);
 bool flying=a.height>.008f;
#ifdef CHIJING_RETAIL
 if(!flying&&challenge32.reversing){
  // 倒车挡只在接近静止后接合。低速采用自行车模型，转向与后轴速度方向一致。
  float driveBack=a.brake*5.73f*traction*(1-.35f*damage);
  float dragBack=.82f+.047f*v*v+mud+shoulder*.9f;
  a.v=clamp(v+h*(a.gas*8.45f+a.hand*11.f+dragBack-driveBack-9.81f*q.grade),-8.45f,0.f);
  a.rate=smooth25(a.rate,a.v*tanf(steer)*traction/L,13);
  a.side=smooth25(a.side,lr*a.rate,12);
  a.acc=smooth25(a.acc,(a.v-v)/h,8);
  a.slip=smooth25(a.slip,0,9);gear=1;
 }else
#endif
 if(!flying){
  // 纵向载荷转移与前后胎的附着椭圆，手刹只卸掉后轴的侧向抓地。
  float front=clamp(lr/L-.286f*a.acc/(9.81f*L),.39f,.76f);
  float speed=max(3.9f,abs(v)),sf=steer-atanf((a.side+lf*a.rate)/speed),sr=-atanf((a.side-lr*a.rate)/speed);
  float use=clamp(abs(forward)*.085f,0.f,.94f),reserve=sqrtf(max(.24f,1-.72f*use*use));
  float fyf=mass*9.81f*front*traction*reserve*tanhf(9.6f*sf);
  float fyr=mass*9.81f*(1-front)*traction*reserve*tanhf(11.7f*sr)*(1-.815f*a.hand);
  float beta=atanf(a.side/speed);float turn=(lf*fyf-lr*fyr)/1675.f+beta*(10.4f+7*sat(abs(beta)*4))*(1-.88f*a.hand);
  a.rate+=h*(turn-a.rate*(1.88f+1.61f*sat(abs(a.side)*.128f)));
  a.rate=clamp(a.rate,-1.73f,1.73f);
  lateral=(fyf+fyr)/mass;
  a.side+=h*(lateral-v*a.rate-.88f*a.side-9.81f*q.bank);
  float low=1-ease(abs(v)/6.4f);
  a.rate=mix(a.rate,v*tanf(steer)/L,low*.45f);a.side*=1-low*.39f;
  float drag=.285f+v*v*.00132f+shoulder*(1.93f+v*v*.0039f)+stones*.74f+water*4.7f+abs(a.side)*.32f;
#ifdef CHIJING_RETAIL
  drag+=mud*(.82f+.00115f*v*v)*(tyre?.68f:1.f);
#endif
  float power=clamp(forward,-10.31f*traction,8.53f*traction);
  power+=bottles28.thrust(traction);
  if(speedLimit&&v>51.3f)power-=4*(v-51.3f);
  float acc=power-drag-9.81f*q.grade+a.side*a.rate;
  a.acc=smooth25(a.acc,acc,8);
  a.v=max(0.f,v+h*acc);if(a.gas<.01f&&a.v<.49f)a.v=0;
  a.slip=smooth25(a.slip,sat(abs(sr)*3.1f+abs(sf)*1.47f+a.hand*.35f)*sat(v/9),9);
 }else{a.rate*=expf(-dt*1.7f);a.side-=h*v*a.rate;a.v+=bottles28.thrust(traction)*dt*.23f;}
 float speedAlong=(a.v*cosf(a.angle)-a.side*sinf(a.angle))/max(.63f,1-q.k*a.x);
#ifdef CHIJING_RETAIL
 if(speedAlong<0&&a.s+speedAlong*h<start27()){
  speedAlong=(start27()-a.s)/h;a.v=0;a.side=a.rate=0;
 }
#else
 speedAlong=max(0.f,speedAlong);
#endif
 float ds=speedAlong*h,dx=(a.v*sinf(a.angle)+a.side*cosf(a.angle))*h;
 a.x+=dx;a.s+=ds;a.angle=remainderf(a.angle+a.rate*h-q.k*ds,PI*2);
 float kick27=(retail31||ss==3)?ease((abs(a.side-1.51f*a.rate)-.61f)/1.64f)*sat(v/9):0;
 a.driftView=smooth25(a.driftView,kick27,kick27>a.driftView?5.2f:1.62f);
 // 甩尾时镜头沿车速方向追随，车身偏角留给玩家观察。阻尼按物理时间计算。
 float chaseAngle=a.angle+atan2f(a.side,max(6.f,a.v))*a.driftView*.94f;
 a.camTurn=smooth25(a.camTurn,clamp(chaseAngle,-.61f,.61f),6.7f);
 auto ahead=sample(a.s);float surface=zAt(a.s,a.x);
 float grad=(sample(a.s+1.3f).p.z-sample(a.s-1.3f).p.z)/2.6f;
 float nextV=grad*speedAlong+dx/dt*ahead.bank;
 if(!flying&&a.height==0)a.vertical=max(a.vertical,nextV);
 float fall=a.height+groundZ-surface+dt*a.vertical-.5f*9.81f*dt*dt;
 a.vertical-=9.81f*dt;
 if(fall<=0||(!flying&&fall<.009f&&a.vertical<nextV+.04f)){
  if(flying&&a.vertical<nextV-1.7f){
   float hit=nextV-a.vertical;impact=min(.55f,.036f*hit);a.dip=-min(.132f,hit*.012f);
   damage=sat(damage+max(0.f,hit-10.f)*.012f);
  }
  a.height=0;a.vertical=nextV;
 }else a.height=fall;
 a.height=max(0.f,a.height);
 topAir=max(topAir,a.height);peak=max(peak,kmh());
 a.dip=smooth25(a.dip,0,11);a.shake=smooth25(a.shake,(shoulder+water+stones*.46f)*sat(v*.058f),6);
 a.pitch=smooth25(a.pitch,a.height>.11f?atanf(a.vertical/max(8.f,v))*.55f:grad+a.acc*.0047f,10);
 a.lean=smooth25(a.lean,ahead.bank+.0062f*lateral,10);
 a.spin=remainderf(a.spin+h*v/vehicle.r,2*PI);a.dirt=sat(a.dirt+h*(retail31?abs(v):v)*(.00044f+.0012f*shoulder+.003f*water));
#ifdef CHIJING_RETAIL
 a.dirt=sat(a.dirt+h*abs(v)*(mud*.0039f+stones*.0008f));
#endif
 float ratios[]={0,563,359,239,181,142};a.shift-=h;
 if(a.shift<0&&((gear<5&&v*ratios[gear]>7050)||(gear>1&&v*ratios[gear]<3960))){
  gear+=v*ratios[gear]>7050?1:-1;a.shift=.113f;
 }
 a.rpm=smooth25(a.rpm,clamp(v*ratios[gear]+a.gas*(1-sat(v*.1f))*3140,1030.f,7620.f),17);
#ifdef CHIJING_RETAIL
 if(challenge32.reversing)a.rpm=smooth25(a.rpm,1150+abs(v)*573.f,20);
#endif
 float limit=deck>.14f?3.37f:half(a.s)+(ss==1?2.37f:4.11f);
 int side28=a.x>0?1:-1;bool openCliff=false;
 auto cut=shelf27(a.s);
 if(cut.w>0){
  int side=a.x>0?1:-1;
  float lip=lip27(a.s,side,cut);
  bool drop=side==cut.side;
  // 轻擦山壁卸掉法向速度，重撞或越过崖口后由世界坐标下的刚体接管。
  if(drop&&!barrier27(a.s,cut)){limit=min(limit,lip-.12f);openCliff=cut.w>.36f;}
  else{
   float reach=abs(sinf(a.angle))*1.36f+.86f;
   float stop=lip-reach-(drop?.30f:0.f);
   if(abs(a.x)>stop&&abs(a.angle)<1.49f){
    float hit=max(0.f,dx*side/h);
    if(hit>14.2f){wreck28.begin(-side,false,-dx/dt,speedAlong);return;}
    float kick=clamp(.035f+.013f*hit,.04f,.27f);
    a.x=stop*side;
    a.v*=max(.36f,1-.041f*hit);
    a.angle=-side*kick;a.side=-side*min(1.6f,.14f*hit);a.rate=-side*kick;
    a.camTurn*=.72f;damage=sat(damage+.009f*hit);
    impact=max(impact,min(.48f,.046f*hit));
   }
  }
 }
 if(abs(a.x)>limit){
  if(openCliff||abs(dx/dt)>7.5f||abs(speedAlong)>18||a.height>.29f){
   wreck28.begin(side28,openCliff,dx/dt,speedAlong);return;
  }
  // 低速蹭上土埂只受阻，可转回路面。调头或打转本身不会触发终止。
  a.x=limit*side28;
  if(dx*side28>0){a.v*=expf(-5.6f*dt);a.side*=expf(-10*dt);}
 }
#ifdef CHIJING_RETAIL
 auto& j=challenge32;
 if(edge>.34f){
  offSec+=h;j.offBudget+=h;
  if(j.offBudget>.58f){penalty+=h*1.6f;damage=sat(damage+.004f*h);}
 }else{
  offSec=0;j.offBudget=max(0.f,j.offBudget-h*.42f);
 }
 j.check();
#else
 if(edge>.34f){offSec+=h;if(offSec>.70f){penalty+=h*1.6f;damage=sat(damage+.004f*h);}}
 else offSec=0;
#endif
#ifdef CHIJING_RETAIL
 // 倒回已经通过的区间不会重刷回充、泥沟、飞坡或计时点。
 if(!j.reversing&&a.s>j.highWater)bottles28.reward(min(ds,a.s-j.highWater),shoulder,water);
 j.highWater=max(j.highWater,a.s);
#else
 bottles28.reward(ds,shoulder,water);
#endif
 if(!practice()&&split<3&&a.s>=length*(split+1)/4.f){
#ifdef CHIJING_RETAIL
  float gate=length*(split+1)/4.f;
  float missed=j.checkpoint(gate,split);
  passed[split]=j.at(gate)+missed;penalty+=missed;
  gap=series?tour+passed[split]-target32(split):passed[split]-(best[ss]>0?pbs[ss][split]:target32(split));
#else
  passed[split]=elapsed+penalty;gap=series?tour+passed[split]-leader(split):passed[split]-(best[ss]>0?pbs[ss][split]:leader(split));
#endif
  split++;splitAge=3.2f;
 }
#ifdef CHIJING_RETAIL
 if(a.s>=goal27()){
  const float t=sat((goal27()-j.startS)/max(.00001f,a.s-j.startS));
  elapsed=float((j.ticks-1+double(t))/120.0);
  penalty=mix(j.startPenalty,penalty,t)+j.checkpoint(goal27(),3);a.s=goal27();
  record25();storeTime();scene=Bind31::cfg.skip?Results:Cross;cin=0;lastSpeed=kmh();
 }else if(run.empty()||elapsed+penalty-run.back().time>.048f)record25();
#else
 if(run.empty()||elapsed+penalty-run.back().time>.048f)record25();
 if(a.s>=goal27()){record25();storeTime();scene=Cross;cin=0;lastSpeed=kmh();}
#endif
}
}
