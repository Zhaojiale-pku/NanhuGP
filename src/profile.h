// 游戏设置与回放独立于单圈成绩。车库换图时不替换本次选车配置。
enum Panel{Home,CupPage,History,Options,Courses,Conditions,Showroom,Stories33,Passages33,Series33,Garage33};
float orbitYaw=.75f,orbitHeight=1.65f,orbitRadius=6.1f;
bool orbitDrag=false;
float dragX=0,dragY=0;
int cursorTrack=0;
bool fromBook=false;
Panel panel=Home;
int climateRow=0,savedWorld=0;
void openClimate(){
 savedWorld=worldCode();climateRow=0;panel=Conditions;
}
void cycleClimate(int delta){
 if(climateRow==0)applyClimate((clockSlot+delta+6)%6,skyType,season);
 if(climateRow==1)applyClimate(clockSlot,(skyType+delta+6)%6,season);
 if(climateRow==3)redCampus=!redCampus;
 if(climateRow==2)applyClimate(clockSlot,skyType,(season+delta+4)%4);
}
bool cupReset=false,pauseClip=false;
int option=0,historyColumn=1,historyRow=0,angle=0,paceIndex=1;
float pace[]={.5f,1.f,2.f};
int category[]={0,1,3,4};
struct Preferences{
 int model,paintId,level,event;
 bool song,silent,support;
 int camera;
 void apply(){
  pick=model;paint=paintId;difficulty=level;style=event;
  music=song;mute=silent;assist=support;cam=camera;
 }
};
Preferences configuration(){
 return {pick,paint,difficulty,style,music,mute,assist,cam};
}
int lastEvent=0;
int oldRoute,oldStyle,oldHour,oldSky,oldSeason;
void savePreferences(){
 if(inTour32)return;
 ostringstream f;f<<"GP04 "<<(chapter?asLegacy(oldHour,oldSky):weather)<<" "<<musicGain<<" "<<effectGain<<" "<<reflections<<" "<<ghostOn<<" "<<full<<" "<<persisted(routeId)<<" ";
 f<<pick<<" "<<paint<<" "<<difficulty<<" "<<(chapter?oldStyle:championship?lastEvent:style)<<" "<<music<<" "<<mute<<" "<<assist<<" "<<cam<<" "<<filmFX<<" "<<guideLine<<" "<<(chapter?oldHour:clockSlot)<<" "<<(chapter?oldSky:skyType)<<" "<<(chapter?oldSeason:season)<<" "<<redCampus<<" "<<speedLimit<<" "<<showLights<<" "<<allNitro<<endl;
 writeAtomic(userFile("settings.txt"),f.str());
}
void reloadBoards29(bool trace);
void loadPreferences(bool initial=false){
 ifstream f(Storage31::readPath(userFile("settings.txt")));string name;
 Preferences q=configuration();bool fullscreen,glow,shadow;int temp,track;float m,e;
 if(!(f>>name>>temp>>m>>e>>glow>>shadow>>fullscreen>>track>>q.model>>q.paintId>>q.level>>q.event>>q.song>>q.silent>>q.support>>q.camera))return;
 if(name!="GP04"||q.model<0||q.model>=playable31||q.paintId<0||q.paintId>(retail31?10:6)||q.event<0||q.event>4||q.camera<0||q.camera>(retail31?3:2)||q.level<0||q.level>3||temp<0||temp>3)return;
 if(track<0||track>=slotCount)return;
 track=decodeTrack(track);
 bool changedTrack=track!=routeId,wasLimited=speedLimit;
 if(changedTrack)switchWorld(track);
 f>>filmFX>>guideLine;
 q.apply();int h,s,k;
 if(f>>h>>s>>k&&asLegacy(h,s)==temp)applyClimate(h,s,k);else applyClimate(defaultSlot(temp),defaultSky(temp),1);musicGain=sat(m);effectGain=sat(e);reflections=glow;ghostOn=shadow;
 int era=0;redCampus=(f>>era)&&era==1;
 int limited=0;speedLimit=(f>>limited)&&limited==1;
 int lights=1;if(f>>lights)showLights=lights!=0;
 int mode=1;allNitro=!(f>>mode)||mode!=0;
 if(!initial&&(changedTrack||wasLimited!=speedLimit))reloadBoards29(true);
 if(!test&&full!=fullscreen)toggleFull();
}
void changeTrack(int next){
 if(next==routeId)return;
 auto prefs=configuration();if(!test)save();
 switchWorld(next);
 load();prefs.apply();
}
struct HistoryRow{float pb[4],trace[4];};
HistoryRow book[models]={};
void browse(){
 panel=History;
 for(int model=0;model<playable31;model++){
  HistoryRow &row=book[model];
  for(int j=0;j<4;j++){
   row.trace[j]=0;
   for(bool alt:{false,true}){
    if(alt&&!merged(routeId))continue;
    auto path=Storage31::readPath(ghostName(category[j],model,alt));if(path.empty())continue;
    float t=previewClip35(path,N);
    if(t>0&&(!row.trace[j]||t<row.trace[j]))row.trace[j]=t;
   }
   row.pb[j]=j==0?best[model]:j==1?row.trace[j]:j==2?driftBest[model]:rushBest[model];
  }
 }
}
// 换榜不能带入另一档保存过的选车、天气、驾驶辅助等设置。
void reloadBoards29(bool trace){
 auto keep=configuration();
 if(!chapter&&!sortie){load();keep.apply();}
 loadRouteRecords();
 if(!championship)cup.restore();
 stage22.loaded=freight24.loaded=false;
 stage22.read();freight24.read();
 fill_n(book,models,HistoryRow{});
 if(panel==History)browse();
 if(trace&&!chapter&&!sortie&&!archivePlay){
  // 切回原档且中途未实际行驶时，本圈仍可完整记录。
  auto frames=std::move(attempt);int tick=raceTicks;
  startTrace();
  if(phase==Pause){attempt=std::move(frames);raceTicks=tick;checkpointTTL=0;}
  newBest=false;
 }
}
void switchLimit29(){
 speedLimit=!speedLimit;
 reloadBoards29(true);
}
bool mixedNotice29(){
 return mixed29||(phase==Pause&&((elapsed>0&&runMode29!=speedLimit)||(championship&&cupMode29!=speedLimit)));
}
int previousPick=0,previousPaint=0;
Break clipBreaks[24];
void indexGlass(){
 for(int i=0;i<int(panes.size());i++){
  clipBreaks[i]=Break{};
  for(int k=1;k<int(ghost.size());k++){
   float x=ghost[k-1].s,y=ghost[k].s,edge=(y>=x?1.89f:-1.89f)-panes[i];
   float begin=floorf((x+edge)/N),end=floorf((y+edge)/N);
   if(begin==end)continue;
   float t=sat((max(begin,end)*N-edge-x)/(y-x));
   clipBreaks[i]={clipTime35(k-1+t),mix(ghost[k-1].x,ghost[k].x,t),clamp((y-x)*30,-200.f,200.f)};
   break;
  }
 }
}
void seekClip(float time,bool seeking=false){
 float old=elapsed;
 elapsed=clamp(time,0.f,ghostTime);
 auto a=replay();
 float frameTime=clipFrame35(elapsed);
 int frame=clamp(int(frameTime),0,int(ghost.size())-2);
 auto speedAt=[](int j){
  // 旧影车只有位姿。用道路弧长和横向偏移反推纵向车速，避免在 1080 km/h 截断读数。
  int last=int(ghost.size())-1;
  int l=max(0,j-1),r=min(j+1,last);
  if(l==last-1&&l>0&&ghostTime-clipTime35(float(l))<.012f)--l;
  float span=clipTime35(float(r))-clipTime35(float(l));
  float ds=ghost[r].s-ghost[l].s;
  float scale=clamp(1-road(ghost[j].s).curve*ghost[j].x,.77f,1.25f);
  return span>.0001f?ds*scale/span:0.f;
 };
 // 回放按原始 30 Hz 轨迹恢复最近的灯带和烟花，拖动进度时不会产生跨图触发。
 if(seeking||elapsed<old||elapsed-old>.18f){
  resetShow();
  for(int k=max(1,frame-119);k<=frame;k++){
   float u=ghost[k-1].s,d=ghost[k].s-u;
   for(int q=1;q<=4;q++)passShow(u+d*((q-1)*.25f),u+d*(q*.25f),clipTime35(k-1+q*.25f),true);
  }
 }else passShow(me.s,a.s,elapsed,true,elapsed-old);
 a.v=mix(speedAt(frame),speedAt(frame+1),sat(frameTime-frame));
 int colorId=tracePaint>=0?tracePaint:pick==previousPick?previousPaint:0;
 a.color=colorId?paints[colorId-1]:cars[pick].paint;
 a.gas=.65f;rev=sat(.24f+.67f*abs(a.v)/65);me=a;
 if(!panes.empty()){
  for(int i=0;i<int(panes.size());i++){
   float mark=clipBreaks[i].time;
   if(!seeking&&mark>old&&mark<=elapsed)impacts++;
   smashed[i]=mark>elapsed?Break{}:clipBreaks[i];
  }
 }
 if(elapsed>=ghostTime)pauseClip=true;
}
bool beginClip(int model){
 previousPick=pick;previousPaint=paint;pick=model;
 archivePlay=true;pauseClip=false;angle=0;paceIndex=1;
 phase=Drive;num=1;panel=Home;indexGlass();seekClip(0,true);
 return true;
}
bool startClip(){
 ghostTime=0;ghost.clear();
 if(!readTrace(category[historyColumn],historyRow)){startTrace();return false;}
 return beginClip(historyRow);
}
#include "legacy34.h"
bool roofed(float s){
 if(course==23)return localS(s)>192&&localS(s)<640;
 if(course==21)return localS(s)>=157&&localS(s)<=563;
 if(course!=20&&inTunnel(s))return true;
 if(panes.empty())return false;
 float d=localS(s);
 for(int j=0;j<int(panes.size());j+=2)if(d>=panes[j]&&d<=panes[j+1])return true;
 return false;
}
