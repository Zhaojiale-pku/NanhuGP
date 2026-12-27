// 只用游戏的驾驶输入跑三圈，校验快速圈结束后的记录、重读和回放。不启动真实用户档案。
#define CHIJING_DIAGNOSTICS
#include "core.h"
// 无窗口测试只调用 profile.h 的读档和回放函数，禁止切换显示环境。
bool filmFX=true,reflections=true;
void switchWorld(int){throw runtime_error("unexpected scene load");}
#include "race.h"
#include "profile.h"
namespace Sprint35 {
#include "pilot32.h"
const string session="fast-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64())+"-";
bool run(int id,int car,int input,bool cap,int rounds){
 fill_n(keys,256,false);fill_n(pressed,256,false);pad={};
 readRoute(id);speedLimit=cap;difficulty=1;style=0;pick=car;paint=0;
 applyClimate(2,0,1);assist=input!=3;ghostOn=true;
 chapter=sortie=championship=false;
 sandbox29=session+to_string(id)+"-"+to_string(car)+"-"+to_string(input)+"-"+to_string(cap)+"-";
 fill_n(routeRecords,trackCount,RouteRecord{});
 load();resetGrid();phase=Start;laps=rounds;
 float fastest=1.e9f,over=0;
 for(int n=0;n<120*300&&phase!=Finish;n++){
  int oldLap=lap;drive(input,n);step(false);
  if(oldLap!=lap||phase==Finish){
   if(lastLap<fastest){fastest=lastLap;over=me.s-oldLap*N;}
  }
 }
 bool finished=phase==Finish;
 bool ok=finished&&!saveIssue&&fastest<300;
 float mem=ghostTime,maxReplay=0;
 ghostTime=0;ghost.clear();ownTrace=false;
 bool clip=readTrace(0,car);
 auto keep=configuration();load();keep.apply();loadRouteRecords();browse();
 float pb=book[car].pb[0],mapTime=routeRecords[id].fastest;
 bool valid=ok&&clip&&abs(ghostTime-fastest)<.002f&&abs(pb-fastest)<.002f&&abs(mapTime-fastest)<.002f&&abs(mem-fastest)<.002f&&abs(book[car].trace[0]-fastest)<.002f;
 if(clip){
  historyRow=car;historyColumn=0;
  bool opened=startClip();valid&=opened;
  if(opened){
   for(int k=0;k<=10;k++){
    float time=ghostTime*(k/10.f);
    seekClip(time,true);maxReplay=max(maxReplay,abs(me.v)*3.6f);
    valid&=isfinite(me.v)&&abs(clipTime35(clipFrame35(time))-time)<.0001f;
   }
   valid&=pauseClip&&abs(me.s-N)<.001f;
  }
  archivePlay=false;
 }
 printf("%d,%d,%d,%d,%d,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.1f,%d\n",id,car,input,cap,finished,fastest,pb,mem,ghostTime,mapTime,over,ghost.empty()?-1:ghost.back().s-N,maxReplay,valid);
 fflush(stdout);return valid;
}
}
int main(int argc,char**argv){
 test=testHistory=true;Storage31::testing=true;
 if(!filesystem::is_directory(".stage33")||!filesystem::exists("data/route.bin")||Storage31::active)return 3;
 puts("track,car,input,cap,finished,lap,pb,mem,clip,map,over,end,playbackKmh,valid");
 int failedRuns=0;
 // 新车从零开始在两档极速、全部线路上分别跑三圈，原有回归样本不动。
 if(argc==2&&string(argv[1])=="--s8"){
  for(int id=0;id<trackCount;id++)for(bool cap:{false,true})
   if(!Sprint35::run(id,nanhuS8,2,cap,3))failedRuns++;
  return failedRuns?2:0;
 }
 if(argc==2&&(string(argv[1])=="--works"||string(argv[1])=="--delta")){
  const int first=string(argv[1])=="--delta"?rallyEnd102-1:worksBase102;
  for(int id=0;id<trackCount;id++)for(int car=first;car<rallyEnd102;car++)for(bool cap:{false,true})
   if(!Sprint35::run(id,car,2,cap,3))failedRuns++;
  return failedRuns?2:0;
 }
 // 常规测试已覆盖两辆拉力车的 6/8/14/27 号图。可选扩展仅跑剩余赛道，避免重复长测。
 if(argc>1){
  if(argc!=2||string(argv[1])!="--rally-rest")return 3;
  for(int id=0;id<trackCount;id++){
   if(id==6||id==8||id==14||id==27)continue;
   for(int car:{rallyBase101,rallyBase101+1})for(bool cap:{false,true})
    if(!Sprint35::run(id,car,2,cap,3))failedRuns++;
  }
  return failedRuns?2:0;
 }
 for(int id:{1,5,6,7,8,9,12,14,16,18,19,23,26,27,32,39})for(int car:{0,16,20,25})for(int input:{2,3})
  if(!Sprint35::run(id,car,input,false,3))failedRuns++;
 for(int id:{6,8,14,27})for(int car:{rallyBase101,rallyBase101+1})for(bool cap:{false,true})
  if(!Sprint35::run(id,car,2,cap,3))failedRuns++;
 for(int id:{6,8,14,27})for(int car:{0,16,20,25})if(!Sprint35::run(id,car,2,true,3))failedRuns++;
 if(validLap35(0)||validLap35(NAN)||validLap35(INFINITY)||validClip35(721)||
    sampleCount35(8,3)||sampleCount35(8,420)||crossedLine35(float(N)-4,N))return 4;
 return failedRuns?2:0;
}
