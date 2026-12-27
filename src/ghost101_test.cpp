// 两次进程使用同一个隔离档。第一轮实跑，第二轮重新装载后检验切档、圈速与回放。
#define CHIJING_DIAGNOSTICS
#include "core.h"
#include <iostream>
bool filmFX=true,reflections=true;
void switchWorld(int){throw runtime_error("unexpected scene load");}
#include "race.h"
#include "profile.h"
namespace Check101 {
#include "pilot32.h"
void need(bool ok,string label){if(!ok)throw runtime_error(label);}
constexpr int track=8,leader=16;
vector<int> fleet(){vector<int> ids{leader};for(int i=rallyBase101;i<rallyEnd102;i++)ids.push_back(i);ids.push_back(nanhuS8);if(nanhuS8!=ferrari458)ids.push_back(ferrari458);return ids;}
void choose(int id,bool cap){
 chapter=sortie=championship=archivePlay=false;
 phase=Menu;panel=Home;style=0;pick=id;paint=0;
 difficulty=1;assist=true;ghostOn=true;applyClimate(2,0,1);
 fill_n(keys,256,false);fill_n(pressed,256,false);pad={};
 if(speedLimit!=cap)switchLimit29();else reloadBoards29(true);
 resetGrid();
}
string data(int car){
 ifstream in(Storage31::readPath(ghostName(0,car)),ios::binary);
 return string(istreambuf_iterator<char>(in),{});
}
void race(int car,bool cap){
 choose(car,cap);
 if(car==leader)need(ghost.empty()&&motion.empty()&&!ghostTime&&!ownTrace,"new board");
 else need(ghostCar==leader&&ghostTime>0&&!ownTrace,"shadow for new car");
 phase=Start;
 for(int tick=0;tick<120*340&&phase!=Finish;tick++){
  drive(2,tick);
  // 收油使最后一圈较慢，用真实输入排除末圈覆盖最快圈。第二辆车再慢一些。
  float t=refClock();
  if(phase==Drive&&t>1&&t<(car==leader?0:6)+(lap==3?12:0)){
   keys['W']=keys[VK_SHIFT]=false;
   keys['S']=me.v>9;
  }
  step(false);
 }
 float pb=min({lapLog[0],lapLog[1],lapLog[2]});
 cout<<"race cap="<<cap<<" car="<<car<<" laps "<<lapLog[0]<<" "<<lapLog[1]<<" "<<lapLog[2]<<" best="<<best[car]<<" recorded="<<personalTime101<<" target="<<ghostTime<<" id="<<ghostCar<<endl;
 need(phase==Finish&&!saveIssue&&!mixed29&&pb>0&&pb<lapLog[2],"finish slower lap");
 need(pb==best[car]&&personalTime101==pb&&ownTrace,"car fastest");
 need(ghostCar==leader&&ghostTime==best[leader],"map fastest");
}
void readBack(bool cap){
 choose(rallyBase101,cap);
 need(ghostCar==leader&&ownTrace&&ghostTime>0&&personalTime101>ghostTime,"different personal and target");
 need(routeRecords[track].fastest==ghostTime&&ghostTime==best[leader]&&best[pick]==personalTime101,"board match");
 need(ghost.back().s==N&&motion.size()+3==4*ghost.size(),"playable data");
 float t=ghostTime,p=personalTime101;
 browse();need(book[leader].trace[0]==t&&book[pick].trace[0]==p,"both histories");
 for(int who:fleet()){
  choose(who,cap);historyColumn=0;historyRow=who;
  need(startClip()&&ghostCar==who&&ghostTime==best[who],"archive selected model");
  for(float u:{0.f,.35f,.7f,1.f}){seekClip(ghostTime*u,true);need(isfinite(me.v)&&me.id==who,"playback");}
  need(pauseClip&&abs(me.s-N)<.001f,"end point");archivePlay=false;
 }
 cout<<"read cap="<<cap<<" time="<<t<<" polo="<<p<<" "<<fleet().size()<<" clips OK"<<endl;
}
void mixed(){
 choose(leader,true);auto first=data(leader);phase=Start;
 bool flip=false;
 for(int n=0;n<120*250&&phase!=Finish;n++){
  if(!flip&&elapsed>3){phase=Pause;switchLimit29();phase=Drive;flip=true;}
  drive(2,n);step(false);
 }
 need(phase==Finish&&mixed29&&flip&&!newBest,"mixed lap blocked");
 choose(leader,true);need(data(leader)==first,"original slot unchanged");
}
void run(bool write){
 readRoute(track);
 if(write)for(bool cap:{true,false})for(int id:fleet())race(id,cap);
 readBack(false);auto open=data(leader);
 vector<string> unbounded;for(int id:fleet())unbounded.push_back(data(id));
 readBack(true);auto limited=data(leader);
 int n=0;for(int id:fleet()){
  string bounded=data(id);const auto& orig=unbounded[n++];
  need(!orig.empty()&&!bounded.empty()&&orig!=bounded,"same clip in both settings for "+to_string(id));
 }
 need(!open.empty()&&!limited.empty()&&open!=limited,"distinct files");
 if(write)mixed();
 for(int i=0;i<4;i++){
  choose(leader,i%2);need(data(leader)==(i%2?limited:open),"switch mismatch");
  need(ghostCar==leader&&ownTrace&&personalTime101==ghostTime,"selected ghost");
 }
 cout<<"caps OK  sizes "<<limited.size()<<" "<<open.size()<<endl;
}
}
#ifndef CHECK_REAL_STORAGE104
int main(int count,char **args){
 test=testHistory=Storage31::testing=true;
 if(count!=3||!filesystem::is_directory(".stage33")||Storage31::active)return 2;
 string token=args[2];
 if(token.empty()||token.size()>20||token.find_first_not_of("0123456789")!=string::npos)return 3;
 sandbox29="caps101-"+token+"-";
 try{Check101::run(string(args[1])=="write");}
 catch(const exception& e){cerr<<e.what()<<endl;return 1;}
}
#endif
