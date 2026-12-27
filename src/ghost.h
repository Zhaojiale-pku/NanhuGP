// 轨迹与圈速同步。支持读取 02 版单圈轨迹，计时赛保留旧文件名。
int raceWeather();int worldCode();
struct Trace {float s,x,z,yaw,lean,pitch,turn;};
vector<Trace> ghost,attempt;
struct FrameAngle{float body,follow;};
vector<FrameAngle> motion;
// 旧记录也能从每秒 30 个轨迹点重建。一次预计算，拖动时间轴时仍具有相同的跟随角。
void rebuildMotion(){
 motion.clear();if(ghost.empty())return;
 motion.reserve(4*ghost.size());
 Driver d;d.bodyYaw=d.followYaw=ghost.front().yaw;motion.push_back({d.bodyYaw,d.followYaw});
 for(size_t j=1;j<ghost.size();j++)for(int k=1;k<=4;k++){
  d.yaw=mix(ghost[j-1].yaw,ghost[j].yaw,.25f*k);advanceBody(d);
  motion.push_back({d.bodyYaw,d.followYaw});
 }
}
bool ghostOn=true,ownTrace=false,demoTrace=false,recordDemo=false;
string demoFile(int model){return string("data/")+recordKey(routeId)+"pace-"+to_string(model)+".bin";}

int ghostCar=0,raceTicks=0;
// 影车追逐本图本极速档的最快完整圈。个人记录页按车、按赛制分别保管，
// 切到另一辆车时，即使速度较慢，也能记录自己的第一次完成。
float ghostTime=0,personalTime101=0;
// 最后一个区间经常不足 1/30 秒，按真实冲线时刻插值。
bool crossedLine35(float s,int length){return s>=length-3.f&&s<length+10.f;}
// 地图和排行榜只读轨迹头尾，不让损坏的文件抢占最快圈或在列表里显示成可播放。
float previewClip35(const filesystem::path& path,int length){
 if(path.empty())return 0;
 ifstream f(path,ios::binary|ios::ate);
 if(!f||f.tellg()<int(sizeof(Trace)*2+4)||f.tellg()>int(21602*sizeof(Trace)+20))return 0;
 size_t bytes=size_t(f.tellg())-4,n=bytes/sizeof(Trace);
 if(bytes%sizeof(Trace)!=0&&bytes%sizeof(Trace)!=16)return 0;
 float time=0;f.seekg(0);f.read((char*)&time,4);
 if(!sampleCount35(time,n))return 0;
 float end=0;f.seekg(4+(n-1)*sizeof(Trace));f.read((char*)&end,4);
 return f&&crossedLine35(end,length)?time:0;
}
void alignFinish35(vector<Trace>& v){
 if(v.size()<2||v.back().s<N)return;
 Trace &q=v.back();const Trace &p=v[v.size()-2];
 float gap=q.s-p.s;
 if(gap>0&&p.s<N){
  float step=sat((N-p.s)/gap);
  for(auto key:{&Trace::x,&Trace::z,&Trace::yaw,&Trace::lean,&Trace::pitch,&Trace::turn})
   q.*key=mix(p.*key,q.*key,step);
 }
 q.s=float(N);
}
float clipFrame35(float time){
 int last=int(ghost.size())-1;
 if(last<1||ghostTime<=0)return 0;
 if(time>=ghostTime)return float(last);
 float cut=(last-1)/30.f;
 if(ghostTime<=cut)return last*sat(time/ghostTime);
 if(time<=cut)return max(0.f,time*30.f);
 return last-1+sat((time-cut)/(ghostTime-cut));
}
float clipTime35(float frame){
 int last=int(ghost.size())-1;
 if(last<1)return 0;
 float cut=(last-1)/30.f;
 if(ghostTime<=cut)return ghostTime*sat(frame/last);
 if(frame<=last-1)return max(0.f,frame/30.f);
 return mix(cut,ghostTime,sat(frame-last+1));
}
bool hasPB(){return ownTrace&&ghostCar==pick&&personalTime101==ghostTime&&((style==0||style==2)?(!best[pick]||ghostTime<=best[pick]+.002f):true);}
string slot(){return recordPath29(recordKey(routeId));}
string ghostName(int kind,int model,bool alt=false){
 string id=kind==1?"lap-":kind==3?"drift-":kind==4?"rush-":"best-";
 return (alt?recordPath29("air-"+recordKey(routeId)):slot())+id+to_string(model)+".bin";
}
float refClock(){return archivePlay?elapsed:(style==0&&lastLine==0)?0:elapsed-lastLine;}
bool readOne(int kind,int model,bool alt,const filesystem::path& source={}){
 if(model<0||model>=playable31)return false;
 auto path=!source.empty()?source:kind<0?filesystem::path(demoFile(model)):Storage31::readPath(ghostName(kind,model,alt));
 if(path.empty())return false;
 ifstream f(path,ios::binary|ios::ate);
 if(!f||f.tellg()<int(sizeof(Trace)*2+4)||f.tellg()>int(21602*sizeof(Trace)+20))return false;
 size_t bytes=size_t(f.tellg())-4,n=bytes/sizeof(Trace);
 if(n<2||(bytes%sizeof(Trace)!=0&&bytes%sizeof(Trace)!=16))return false;
 f.seekg(0);float time=0;f.read((char*)&time,4);
 if(!sampleCount35(time,n)||(ghostTime>0&&time>=ghostTime))return false;
 vector<Trace> v(n);f.read((char*)v.data(),n*sizeof(Trace));
 if(!f||!crossedLine35(v.back().s,N))return false;
 for(auto&a:v)if(!(a.s> -200000&&a.s<N+10&&abs(a.x)<8&&abs(a.z)<60&&abs(a.yaw)<3000&&abs(a.lean)<2&&abs(a.pitch)<2&&abs(a.turn)<2))return false;
 tracePaint=replayWeather=-1;clipWorld=0;
 if(bytes%sizeof(Trace)==16){
  int extra[4]={};f.read((char*)extra,16);
  if(extra[0]==0x34304748&&extra[1]>=0&&extra[1]<=(retail31?10:6)&&extra[2]>=0&&extra[2]<=3){
   tracePaint=extra[1];replayWeather=extra[2];clipWorld=extra[3];
  }
 }
 // 旧地面版影车在非断桥路段贴地，保留原有计时与横向轨迹，不改用户存档。
 if(alt)for(auto &a:v)if(a.z>.001f&&!inGap(a.s)){a.z=0;a.pitch=atanf(road(a.s).slope);}
 alignFinish35(v);ghostTime=time;ghost.swap(v);rebuildMotion();ghostCar=model;return true;
}
bool readTrace(int kind,int model){
 bool found=readOne(kind,model,false);
 if(kind>=0&&merged(routeId))found=readOne(kind,model,true)||found;
 return found;
}
Trace pose(){return {me.s-(lap-1)*N,me.x,me.lift+me.level(),me.yaw,me.lean,me.pitch,me.steer};}
void startTrace(){
 raceTicks=0;attempt.clear();ghostTime=personalTime101=0;ghost.clear();motion.clear();ghostCar=pick;
 tracePaint=replayWeather=-1;clipWorld=0;demoTrace=false;
 // 先读自己，再挑同图用时最短、能完整播放的个人轨迹。文件路径由当前档位给定。
 // 不以示范车、另一档的成绩或只有时间的损坏轨迹代替。
 ownTrace=!recordDemo&&readTrace(style,pick);
 personalTime101=ghostTime;
 if(!recordDemo)for(int model=0;model<playable31;model++)for(int kind:{0,1,3,4}){
  if(model==pick&&kind==(style==2?0:style))continue;
  readTrace(kind,model);
 }
 attempt.push_back(pose());
}
void recordTrace(){
 if(mixed29)return;
 if(refClock()>720)return;
 if(style==0&&lastLine==0)return;
 if(style==0&&elapsed==lastLine){attempt.assign(1,pose());return;}
 if(++raceTicks%4==0||me.s>=lap*N)attempt.push_back(pose());
}
void finishTrace(){
 if(mixed29){attempt.clear();return;}
 if(sampleCount35(refClock(),attempt.size())&&(!ownTrace||refClock()<personalTime101)&&attempt.size()>2&&crossedLine35(attempt.back().s,N)){
  alignFinish35(attempt);
  string filename=recordDemo?demoFile(pick):ghostName(style,pick);
  ostringstream f;float time=refClock();
  f.write((char*)&time,4);f.write((char*)attempt.data(),attempt.size()*sizeof(Trace));
  // 旧轨迹只有 28 字节位姿，新轨迹末尾附 16 字节车漆和天气。
  int extra[]={0x34304748,paint,raceWeather(),worldCode()};f.write((char*)extra,16);
  if(f&&writeAtomic(filename,f.str())){
   personalTime101=time;ownTrace=true;demoTrace=false;
   if(!ghostTime||time<ghostTime){
    ghostTime=time;ghost=attempt;rebuildMotion();ghostCar=pick;
    tracePaint=paint;replayWeather=raceWeather();clipWorld=worldCode();
   }
  }else{saveIssue=true;report<<"trace save failed "<<filename<<endl;}
 }
 raceTicks=0;auto p=pose();p.s-=N;attempt.assign(1,p);
}
Driver replay(){
 Driver a;if(ghost.size()<2)return a;
 float t=clipFrame35(refClock());int i=min(int(t),int(ghost.size())-2);
 auto p=ghost[i],q=ghost[i+1];
 auto lerp=[&](float Trace::*k){return mix(p.*k,q.*k,t-i);};
 a.s=lerp(&Trace::s);a.x=lerp(&Trace::x);a.lift=lerp(&Trace::z);a.yaw=lerp(&Trace::yaw);a.lean=lerp(&Trace::lean);
 if(course==20&&a.s>=218&&a.s<540){
  float h=0;if(auto g=currentGap(a.s)){float u=(a.s-g->start)/g->length;h=4*g->height*u*(1-u);}
  float scale=floorHeight(a.s,1);
  if(scale>.025f)a.deck=clamp(int(round((a.lift-h)/scale)),0,2);
  a.lift=max(0.f,a.lift-a.level());
 }
 a.pitch=lerp(&Trace::pitch);a.steer=lerp(&Trace::turn);a.bodyYaw=a.followYaw=a.yaw;
 if(motion.size()==4*ghost.size()-3){
  int k=min(int(4*t),int(motion.size())-2);
  a.bodyYaw=mix(motion[k].body,motion[k+1].body,4*t-k);
  a.followYaw=mix(motion[k].follow,motion[k+1].follow,4*t-k);
 }
 if(!archivePlay)a.yaw=a.bodyYaw;
 a.id=ghostCar;a.color=0x43cdfc;a.spin=a.s/radius[a.id]*cosf(a.bodyYaw);
 return a;
}
