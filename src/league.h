// 三站联赛。存储每站名次，重载后从原始名次重算总分，避免重复加分。
struct Series {
 int completed=0,model=0,paintId=0,level=1,trophies[3]={};
 int place[3][6]={};
 float times[3]={},peaks[3]={};
 bool running=false,extreme=false,nocturne=false,highSpeed=false,campus=false;
 int score(int driver,int count=3)const{
  constexpr int pts[]={0,10,7,5,3,2,1};
  int sum=0;for(int i=0;i<min(count,completed);i++)sum+=pts[place[i][driver]];
  return sum;
 }
 array<int,6> order()const{
  array<int,6> list={0,1,2,3,4,5};
  stable_sort(list.begin(),list.end(),[&](int a,int b){
   if(score(a)!=score(b))return score(a)>score(b);
   // 同分时按最近一站成绩排序
   return completed>0&&place[completed-1][a]<place[completed-1][b];
  });return list;
 }
 void store(){
  ostringstream out;out<<"GP04 "<<running<<" "<<completed<<" "<<model<<" "<<paintId<<" "<<level<<"\n";
  for(auto c:trophies)out<<c<<" ";out<<"\n";
  for(int i=0;i<completed;i++){
   out<<times[i]<<" ";for(auto pos:place[i])out<<pos<<" ";out<<"\n";
  }
  out<<extreme<<" "<<nocturne<<" "<<highSpeed<<" "<<campus<<"\n";
  for(float top:peaks)out<<int(roundf(top*3.6f))<<" ";
  out<<"\n";writeAtomic(recordPath29("series.txt"),out.str());
 }
 void restore(){
  *this=Series{};cupMode29=speedLimit;
  ifstream in(Storage31::readPath(recordPath29("series.txt")));Series tmp;string version;
  in>>version>>tmp.running>>tmp.completed>>tmp.model>>tmp.paintId>>tmp.level;
  if(!in||version!="GP04"||tmp.model<0||tmp.model>=playable31||tmp.paintId<0||tmp.paintId>10||tmp.level<0||tmp.level>3||tmp.completed<0||tmp.completed>3||(tmp.completed==3&&tmp.running))return;
  for(auto& c:tmp.trophies)if(!(in>>c)||c<0)return;
  for(int i=0;i<tmp.completed;i++){
   if(!(in>>tmp.times[i])||tmp.times[i]<=0)return;
   int used=0;
   for(int& p:tmp.place[i]){
    if(!(in>>p)||p<1||p>6||used&(1<<p))return;
    used|=1<<p;
   }
  }
  in>>tmp.extreme>>tmp.nocturne>>tmp.highSpeed>>tmp.campus;
  // 旧 GP04 存档没有末尾的三站极速行，保留原有名次和用时。
  for(auto &peak:tmp.peaks){int kmh=0;if(in>>kmh&&kmh>0)peak=kmh/3.6f;}
  *this=tmp;
 }
 void start(){
  cupMode29=speedLimit;
  fill_n(peaks,3,0.f);completed=0;running=true;extreme=course>=2;nocturne=course==5;highSpeed=course>=6&&course<9;campus=course>=9;model=pick;paintId=paint;level=difficulty;
  store();
 }
 void settle(){
  if(!running||completed>=3)return;
  int r=completed++;
  times[r]=elapsed;peaks[r]=me.peak;
  // 冲线时锁定排名。已冲线的车按时间排序，其余按当前总里程排序。
  array<int,6> drivers={0,1,2,3,4,5};
  stable_sort(drivers.begin(),drivers.end(),[](int a,int b){
   auto&x=grid[a];auto&y=grid[b];
   if(x.finished&&y.finished)return x.finished<y.finished;
   if(x.finished||y.finished)return x.finished>0;
   return x.s>y.s;
  });
  for(int i=0;i<6;i++)place[r][drivers[i]]=i+1;
  rankNow=place[r][0];
  if(completed==3){
   running=false;
   auto finish=order();for(int i=0;i<3;i++)if(!finish[i])trophies[i]++;
  }
  store();
 }
} cup;
// 冠军车漆是已取得的解锁奖励。仅读取解锁资格，不把旧赛季的成绩并入榜单。
bool championPaint29(){
 if(cup.trophies[0]>0)return true;
 for(auto file:{userFile("series.txt"),boardDirectory29(!speedLimit)+"series.txt"}){
  ifstream f(Storage31::readPath(file));string tag;int running,completed,model,paintId,level,goldCount;
  if(f>>tag>>running>>completed>>model>>paintId>>level>>goldCount&&tag=="GP04"&&goldCount>0)return true;
 }
 return false;
}
constexpr int roundLaps[]={1,2,2};
bool championship=false;
constexpr int nightOrder[]={1,3,5};
int raceWeather(){if(!onStage33()&&course==26&&!championship&&!archivePlay&&!chapter)return 3;if(championship&&(cup.highSpeed||cup.campus))return weather;if(championship&&cup.nocturne)return 3;if(archivePlay&&replayWeather>=0)return replayWeather;return championship?min(cup.completed-(phase==Finish&&!mixed29?1:0),2):weather;}
// 兼容旧轨迹中的四种光照预设。比赛、回放和普通驾驶共用同一套环境解码。
int defaultSlot(int w){return w==3?5:w==2?4:2;}
int defaultSky(int w){return w==1?2:0;}
int asLegacy(int h,int s){return h==5?3:h==4||h==0?2:(s==2||s==5)?1:0;}
void applyClimate(int h,int s,int seasonId){
 clockSlot=clamp(h,0,5);skyType=clamp(s,0,5);season=clamp(seasonId,0,3);weather=asLegacy(clockSlot,skyType);
}
int worldCode(){
 if(!onStage33()&&course==26&&!championship&&!archivePlay&&!chapter)return (currentCampus()?2000:1000)+season*100+50+skyType;
 if(archivePlay&&(clipWorld/1000==1||clipWorld/1000==2)&&clipWorld%1000<=355&&clipWorld/10%10<6&&clipWorld%10<6)return clipWorld;
 int w=raceWeather();
 if(archivePlay||(championship&&!cup.highSpeed&&!cup.campus)||w!=asLegacy(clockSlot,skyType))return (currentCampus()?2000:1000)+100*season+10*defaultSlot(w)+defaultSky(w);
 return (currentCampus()?2000:1000)+season*100+clockSlot*10+skyType;
}
int activeHour(){return worldCode()/10%10;}
int activeSky(){return worldCode()%10;}
int activeSeason(){return worldCode()/100%10;}
bool rainy(){return activeSky()==2||activeSky()==5;}
bool gasHeld=false,primed=false,perfectStart=false;
float launch=0;
int segment=0;
float advantage=0,checkpointTTL=0;
float ghostAt(float s){
 if(ghost.empty())return 0;
 for(int i=1;i<(int)ghost.size();i++)if(ghost[i].s>=s){
  float d=ghost[i].s-ghost[i-1].s;
  return clipTime35(i-1+sat((s-ghost[i-1].s)/max(.0001f,d)));
 }
 return ghostTime;
}
void sectorPass(){
 if(segment<4&&me.s-(lap-1)*N>=gates[segment]){
  advantage=refClock()-ghostAt(gates[segment]);segment++;checkpointTTL=2.54f;
 }
}
