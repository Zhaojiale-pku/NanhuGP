#pragma once
// 此文件仅编译进单独的内部诊断程序，玩家目录内不放测试程序或采集图。
#include "rail_pilot.h"
#include "pilots22.h"
#include "maypilot22.h"
#include "rally_pilot25.h"
namespace Bench32 {
filesystem::path work;
void check(bool ok,const string& msg){if(!ok)throw runtime_error("track test - "+msg);}
void hit(int k){
 jetEdges=0;fill_n(pressed,256,false);
 winproc(hwnd,WM_KEYDOWN,k,0);controls();winproc(hwnd,WM_KEYUP,k,0);jetEdges=0;fill_n(pressed,256,false);
}
void snap(string name){
 draw();glFinish();auto err=glGetError();report<<name<<" / GL "<<err<<endl;check(!err,name);
 vector<unsigned char> pixels(W*H*3);glPixelStorei(GL_PACK_ALIGNMENT,1);glReadPixels(0,0,W,H,GL_RGB,GL_UNSIGNED_BYTE,pixels.data());
 ofstream out(work/(name+".ppm"),ios::binary);out<<"P6\n"<<W<<" "<<H<<"\n255\n";
 for(int i=H-1;i>=0;i--)out.write((char*)pixels.data()+W*3*i,W*3);
 check(out.good(),"capture output");
}
#include "season_test32.h"
#include "input32_test.h"
#include "blend33_test.h"
#include "finish36_test.h"
#include "film32_test.h"
#include "ghost103_test.h"
// 仅在诊断版启用。读取已有的旧轨迹，不写安装目录、不接触 Windows 的用户档案。
void legacy104(){
 namespace L=Legacy34;
 check(test&&!Storage31::active,"legacy isolation");
 cleanInput();Bind31::cfg.skip=true;
 L::scan(filesystem::current_path());
 check(L::playable>0,"no unclassified replays here");
 const int home=routeId,car=pick;const bool cap=speedLimit;
 int done=0;float slow=0;
 for(auto& row:L::rows)if(!row.clip.empty()){
  readRoute(row.track);ghost.clear();ghostTime=0;
  check(readOne(row.kind,row.model,row.ground,row.clip)&&ghostTime==row.seconds&&
        ghostCar==row.model&&abs(ghost.back().s-N)<.001f,"legacy decode "+row.clip.filename().string());
  ++done;slow=max(slow,ghostTime);
 }
 switchWorld(home);garageEnter();Game32::records(true);
 check(phase==Menu&&panel==History&&!L::opened,"history menu");
 // 在隔离可写的 D 盘分档里检查实际盘符提示。诊断日志仍追加至原路径。
 auto diag=work.parent_path()/("save104-ui-"+to_string(GetCurrentProcessId()));
 check(diag.parent_path().filename()==L".stage33"&&filesystem::create_directory(diag),"isolated UI directory");
 Storage31::startAt(diag,{});
 check(!Storage31::readOnly()&&!saveIssue,"writable menu");
 report.close();report.open(work.parent_path()/L"run.log",ios::app);
 snap("s104-records");Storage31::finish();Storage31::testing=true;
 report.open(work.parent_path()/L"run.log",ios::app);hit('V');
 check(L::opened&&!L::rows[0].clip.empty(),"legacy tab");
 snap("s104-library");
 if(L::rows.size()>7){hit(VK_NEXT);check(L::first()==7,"page down");hit(VK_PRIOR);}
 hit(VK_RETURN);
 check(archivePlay&&routeId==L::rows[0].track&&ghostTime==L::rows[0].seconds,"play legacy");
 seekClip(.51f*ghostTime,true);snap("s104-replay");
 seekClip(ghostTime,true);check(pauseClip&&abs(me.s-N)<.001f,"finish playback");
 hit(VK_ESCAPE);
 check(!archivePlay&&L::opened&&panel==History&&pick==car&&routeId==home&&speedLimit==cap&&
       ghost.empty()&&best[car]==0,"restore after legacy");
 hit('V');check(!L::opened,"back to classified");
 check(!Ink31::missing&&!saveIssue,"save or glyph issue");
 report<<"old library OK / decoded "<<done<<" of "<<L::playable<<" / slowest "<<slow<<" / rows "<<L::rows.size()<<endl;
}
void modes110(){
 using namespace Game32;
 using P=FakePad32;
 cleanInput();focus=true;
 auto view=[](string name){
  clockT+=.35f;snap("gp-"+name);
  check(!Ink31::missing,"missing letter "+name);
 };
 const int car=pick,track=routeId;
 check(lobby&&choice==0&&mainRows==3,"three mode landing");
 view("circuit");
 hit(VK_DOWN);check(choice==2,"story focus");view("story");
 hit(VK_DOWN);check(choice==6,"rally focus");view("rally");
 hit(VK_DOWN);check(choice==0,"third wraps to circuit");
 hit(VK_UP);check(choice==6,"previous wraps to rally");hit(VK_RETURN);
 check(Rally::active&&!lobby,"rally activation");hit(VK_ESCAPE);
 check(lobby&&choice==6&&!Rally::active,"rally exit");
 P::pointer(178,homeLine(1)+30);check(panel==Stories33&&!lobby,"mouse story");
 view("chapters");
 hit(VK_DOWN);hit(VK_RIGHT);check(panel==Passages33,"journeys");
 hit(VK_DOWN);view("journeys");
 hit(VK_RIGHT);check(panel==CupPage,"tour");
 hit(VK_NEXT);check(selecting==4,"page down");hit(VK_PRIOR);check(selecting==0,"page up");
 view("tour");hit(VK_RIGHT);check(panel==Stories33&&story33==1,"story retained");
 P::pointer(storyTabX(1)+10,84);check(panel==Passages33&&ride==1,"mouse journeys");
 P::pointer(storyTabX(2)+10,84);check(panel==CupPage,"mouse tour");
 hit(VK_ESCAPE);check(lobby&&choice==2,"one step home");
 hit(VK_RETURN);check(panel==CupPage,"last tab remembered");hit(VK_ESCAPE);
 P::pointer(146,homeLine(0)+15);check(panel==Home&&!lobby,"mouse competition");
 view("garage");
 P::pointer(155,setupLine(garageLast)+29);check(panel==Series33,"league row");
 hit(VK_ESCAPE);check(!lobby&&panel==Home&&row==garageLast,"league return");
 hit(VK_UP);hit(VK_RETURN);check(panel==History,"personal records");
 hit(VK_ESCAPE);hit(VK_ESCAPE);check(lobby&&choice==0,"records return");
 hit('H');check(help,"guide");view("guide");hit(VK_ESCAPE);
 check(lobby&&!help&&track==routeId&&car==pick,"unchanged driver");
 hit('O');check(Pit31::show(),"open options");hit(VK_ESCAPE);
 hit(VK_ESCAPE);check(Front31::question,"exit confirm");hit(VK_ESCAPE);
 check(!quit&&!saveIssue,"no unwanted exit");
 report<<"three modes OK / story tabs 5 8 16 / mouse and keyboard"<<endl;
}
void run(const filesystem::path& dir,string cmd){
 work=dir/L"evidence";filesystem::create_directories(work);
 if(cmd=="--modes"){modes110();return;}
 if(cmd=="--legacy"){legacy104();return;}
 if(cmd=="--ghost-screen"){ghostScreen103();return;}
 if(cmd=="--ghost-rally"){ghostRally103();return;}
 if(cmd=="--ghost-motion"){ghostMotion103();return;}
 if(cmd=="--film"||cmd=="--film-video"){filmTest101(cmd=="--film-video");return;}
 if(cmd.find("--finish-")==0){finishTest36(cmd);return;}
 if(cmd.find("--merge")==0){merge33(cmd);return;}
 if(cmd=="--input"){inputSuite();return;}
 if(cmd.find("--season")!=string::npos){season(cmd);return;}
 lobby=false;choice=0;phase=Drive;elapsed=16;parade23.left=0;
 for(int i=0;i<4;i++){
  applyClimate(i==0?2:i==1?3:i==2?5:4,i==3?2:0,i);
  pick=i;style=0;garageEnter();go();parade23.left=0;phase=Drive;elapsed=11;
  for(int j=0;j<6;j++)grid[j].s+=62.f;
  me.v=44;me.power=1;
  snap("run"+to_string(i));
 }
 for(int i=0;i<6;i++){
  applyClimate(2,0,1);pick=i;style=1;garageEnter();go();parade23.left=0;phase=Drive;elapsed=5;cam=3;
  num=2;grid[1].id=(i+1)%6;grid[1].color=cars[grid[1].id].paint;grid[1].x=-1.96f;grid[1].s=31.f;grid[1].finished=0;
  me.s=39.f;me.v=55.f;me.power=.9f;me.steer=i%2?.45f:-.39f;rev=.73f;
  snap("seated"+to_string(i));cam=0;me.steer=0;
  me.color=cars[i].paint;
  auto& car=touring32[i];float yaw,height,radius;
  car.camera(0,yaw,height,radius);
  for(int a=0;a<3;a++)car.photo(yaw,height,radius);
  vector<unsigned char> pixels(W*H*3);glReadPixels(0,0,W,H,GL_RGB,GL_UNSIGNED_BYTE,pixels.data());
  ofstream f(work/("car"+to_string(i)+".ppm"),ios::binary);f<<"P6\n"<<W<<" "<<H<<"\n255\n";for(int j=H-1;j>=0;j--)f.write((char*)pixels.data()+W*3*j,W*3);
  check(glGetError()==0,"fleet");
 }
 report<<"visual test OK"<<endl;
}
}
