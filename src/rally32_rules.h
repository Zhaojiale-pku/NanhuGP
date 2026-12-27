// 发行版拉力规则。包含在 Rally 命名空间内。程序化路书与物理以路桩为唯一里程。
constexpr float gold32[4]={150,177,164,931};
constexpr float silver32[4]={166,196,183,1018};
constexpr float second32[4]={178,210,196,1093};
constexpr float rivals32[4][4]={{37,76.5f,117,150},{46,93,140,177},{39.5f,84,129,164},{237,476,714,931}};
constexpr int awardGoal32[4]={3,3,2,8};
bool iron32(){return slot==5;}
float official32(float v){return roundf(v*100.f)*.01f;}
float target32(int mark){
 float t=rivals32[ss][mark];
 if(series)for(int j=0;j<ss;j++)t+=gold32[j];
 return t;
}
int place32(){
 float t=0;
 for(int k=series?0:ss;k<=ss;k++)t+=second32[k];
 float value=series?tour:official32(elapsed+penalty);
 // 并列总用时依次比首段、次段。单段并列共享排名。
 auto worse=[&](float opp,const float* parts){
  int a=lroundf(value*100),b=lroundf(opp*100);if(a!=b)return a>b;
  if(series)for(int j=0;j<=ss;j++){
   int u=lroundf(times[j]*100),v=lroundf(parts[j]*100);if(u!=v)return u>v;
  }
  return false;
 };
 return 1+worse(target32(3),gold32)+worse(t,second32);
}
// 湿泥带是路面不同区域的积水，不修改标示飞坡与桥面。物理、贴图、车辙、抛射共享函数。
struct Patch32 {float middle,halfWidth,weight;};
constexpr Patch32 mudPatches32[3]={{486,97,.82f},{1812,114,.98f},{3218,124,.91f}};
float shower32(float s){
 if(ss!=0)return 0;
 return .16f+.64f*ease((420-abs(s-505))/194)+.84f*ease((560-abs(s-1850))/244)
       +.73f*ease((493-abs(s-3120))/271);
}
bool tutorial32=false;
float mud32(float s,float x=0){
 float strength=0;
 if(ss==0){
  for(const auto& m:mudPatches32)strength=max(strength,ease((m.halfWidth-abs(s-m.middle))/54)*m.weight);
 }else if(ss==1)strength=.40f*ease((169-abs(s-1924))/90);
 else if(ss==3)strength=.72f*ease((247-abs(s-18100))/108);
 if(strength<.001f)return 0;
 float rut=abs(abs(x+.29f*sinf(s*.059f))-.87f);
 return strength*(.77f+.23f*ease(1-rut/.79f))*(1-bridge(s));
}
float loose32(float s){
 float stone=rocks(s);
 if(ss==1)stone=max(stone,.67f*ease((318-abs(s-2805))/134)+.37f*ease((227-abs(s-684))/111));
 return stone;
}
struct StageMarks32{
 int starts=0,medal=0;bool task=false;
 float maximum=0,sector[4]={};
};
constexpr int finishAt32[]={0,4,10,17};
constexpr const char* finishName32[]={"雪脊","青岚","霞影","日冕"};
struct Passport32{
 int finishPaint=0;
 StageMarks32 stage[4];
 int ironCount=0;float ironBest=0;
 int points()const{int n=0;for(auto& k:stage)n+=k.medal+int(k.task);return n+int(ironCount>0);}
 int opened()const{int n=1;while(n<4&&points()>=finishAt32[n])n++;return n;}
 // 原两车的共用印记和解锁进度仍读原档，新车的极速和分段记录随各自车号保存。
 string path()const{return machine102<2?recordPath29("rally32.txt"):timing33("rally32.txt");}
 void load(){
  *this={};Passport32 p;ifstream f(Storage31::readPath(path()));string id;
  if(!(f>>id>>p.ironCount>>p.ironBest)||id!="RIDGE32B"||p.ironCount<0||p.ironCount>1000000||
     !isfinite(p.ironBest)||p.ironBest<0||p.ironBest>1.e7f)return;
  for(auto& s:p.stage){
   if(!(f>>s.starts>>s.medal>>s.task>>s.maximum)||s.starts<0||s.starts>1000000||
     s.medal<0||s.medal>3||!isfinite(s.maximum)||s.maximum<0||s.maximum>100000.f)return;
   for(float& v:s.sector)if(!(f>>v)||!isfinite(v)||v<0||v>1.e7f)return;
  }
  // 原 RIDGE32B 无车漆尾行。尾行损坏也不能清除已经合法读入的成绩。
  int chosen=0;
  if((f>>id)&&id=="PAINT32"&&(f>>chosen)&&chosen>=0&&chosen<p.opened())p.finishPaint=chosen;
  *this=p;
 }
 void save(){
  ostringstream f;f.precision(9);f<<"RIDGE32B "<<ironCount<<" "<<ironBest<<"\n";
  for(auto& s:stage){
   f<<s.starts<<" "<<s.medal<<" "<<s.task<<" "<<s.maximum;
   for(float t:s.sector)f<<" "<<t;
   f<<"\n";
  }
  f<<"PAINT32 "<<finishPaint<<"\n";
  writeAtomic(path(),f.str());
 }
} passport32;
// 最佳轨迹按真实时间保留倒车。比较同一里程时只取第一次通过的样本。
vector<Trace> firstPass32;
struct Challenge32{
 // 计时只按固定物理步累计。门线跨越采用该步的线性插值，到成绩表才舍入。
 int ticks=0,count=0,medal=0,marker=0,judged=0;
 float startS=0,startPenalty=0,awardAge=0,peakJump=0,offBudget=0;
 float minSpeed=1.e6f,sectionTime[4]={},oldSector[4]={},oldPB=0;
 float reverseHold=0,highWater=0,priorX=0;
 int missed=0,unlocked=0;
 // 计时门外通过仍可继续。只触发一次三秒罚时，回退再过线不会重罚。
 float checkpoint(float gate,int index){
  if(practice()||(missed&(1<<index)))return 0;
  float f=sat((gate-startS)/max(.00001f,a.s-startS));
  if(abs(mix(priorX,a.x,f))<=half(gate)+.25f)return 0;
  missed|=1<<index;return 3.f;
 }
 bool reversing=false;
 void shift(float gas,float brake,float hand){
  if(!reversing){
   if(a.v<.8f&&abs(a.side)<.8f&&a.height<.02f&&brake>.59f&&gas<.08f&&hand<.15f){
    reverseHold+=dt;
    if(reverseHold>=.46f){reversing=true;a.v=0;reverseHold=0;}
   }else reverseHold=0;
  }
  if(reversing){
   bottles28.queue=0;
   if(a.v>-.035f&&(gas>.15f||brake<.06f)){reversing=false;a.v=0;}
  }
 }

 bool bad=false,activeGate=false,task=false,welldone=false,newTask=false,score=false;
 void tick(){
  startS=a.s;startPenalty=penalty;priorX=a.x;
  elapsed=float(++ticks/120.0);
  awardAge=max(0.f,awardAge-dt);
 }
 float at(float gate)const{
  float t=sat((gate-startS)/max(.00001f,a.s-startS));
  return float((ticks-1+double(t))/120.0)+mix(startPenalty,penalty,t);
 }
 void check(){
  if(practice())return;
  auto gate=[&](float first,float last,int id,float requirement){
   if(judged&(1<<id))return;
   if(startS>=last||a.s<first){
    if(marker==id&&activeGate&&a.s<first)activeGate=false;
    return;
   }
   if(!activeGate){
    activeGate=true;marker=id;bad=false;minSpeed=1.e6f;peakJump=0;
   }
   if(abs(a.x)>half(a.s)-.19f||impact>.44f)bad=true;
   minSpeed=min(minSpeed,kmh());peakJump=max(peakJump,a.height);
   if(a.s>=last){
    activeGate=false;judged|=1<<id;
    bool ok=ss<2?minSpeed>=requirement:ss==2?peakJump>=requirement:true;
    welldone=ok&&!bad;
    if(welldone)count++;
    awardAge=2.4f;
   }
  };
  if(ss==0){
   int id=0;for(auto& m:mudPatches32)gate(m.middle-23,m.middle+23,++id,45);
  }else if(ss==1||ss==2){
   int id=0;
   for(auto& b:book){
    if(b.at>a.s+70)break;
    if(ss==1&&b.sign&&b.level<=1&&b.len>=60)gate(b.at,b.at+b.len,++id,19);
    if(ss==2&&!b.sign&&b.level==14)gate(b.at-26,b.at+62,++id,.28f);
   }
  }else{
   int id=0;for(const auto& c:cuts27)gate(c.start,c.end,++id,0);
  }
 }
 void award(float t){
  score=true;
  auto& entry=passport32.stage[ss];
  task=count>=awardGoal32[ss];
  newTask=task&&!entry.task;
  medal=t<=gold32[ss]&&penalty<.001f?3:t<=silver32[ss]?2:1;
  entry.medal=max(entry.medal,medal);entry.task|=task;
  entry.starts=min(1000000,entry.starts+1);
  entry.maximum=max(entry.maximum,peak);
  for(int k=0;k<4;k++){
   float v=(k==3?t:passed[k])-(k==0?0:passed[k-1]);
   oldSector[k]=entry.sector[k];
   sectionTime[k]=max(.01f,official32(v));
   if(!entry.sector[k]||sectionTime[k]<entry.sector[k])entry.sector[k]=sectionTime[k];
  }
 }
} challenge32;
float carryDamage32=0,carryStock32=5;
bool carryLimit32=false,stampValid32=true;
void clean32(){
 carryDamage32=0;carryStock32=5;carryLimit32=speedLimit;stampValid32=true;
 tour=0;fill_n(times,3,0);
}
bool storeRun104(float t);
void score32(){
 auto& r=challenge32;
 if(measure||practice()||!validMode29||runLimit29!=speedLimit||boardMode29!=int(speedLimit)||
    (series&&(!stampValid32||carryLimit32!=speedLimit))){
  newRecord=0;if(series)stampValid32=false;return;
 }
 const float t=official32(elapsed+penalty);
 int paints=passport32.opened();
 previous=best[ss];newRecord=0;r.oldPB=previous;
 if(series&&ss<3){
  times[ss]=t;tour=0;
  for(int k=0;k<=ss;k++){
   if(times[k]<=0){stampValid32=false;return;}
   tour=official32(tour+times[k]);
  }
 }
 if(iron32()){
  // 一车到底不参与其他排行榜，起步氮气和车损随赛段延续。
  carryDamage32=damage;carryStock32=bottles28.stock;
  r.score=true;
  if(ss==2){
   auto& b=passport32.ironBest;r.oldPB=b;newRecord=!b||tour<b;
   if(newRecord)b=tour;
   passport32.ironCount=min(1000000,passport32.ironCount+1);
   if(passport32.opened()>paints)r.unlocked=passport32.opened()-1;
   passport32.save();
  }
  return;
 }
 if(series&&ss==2&&(!bestTour||tour<bestTour))bestTour=tour;
 r.award(t);
 if(passport32.opened()>paints)r.unlocked=passport32.opened()-1;
 newRecord=!previous||t<previous;
 if(newRecord){
  if(!storeRun104(t)){newRecord=0;saveIssue=true;return;}
  best[ss]=t;copy_n(passed,3,pbs[ss]);
 }
 saveRecords();
 passport32.save();
}
