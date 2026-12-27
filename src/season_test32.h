#pragma once
#include "pilot32.h"
// 与正式入口相同的菜单、盘面、赛程读写和 120 Hz 物理。只用输入驱动，不改车的位置和成绩。
void cleanInput(){
 fill_n(keys,256,false);fill_n(pressed,256,false);pad.down=0;pad.turn=0;jetEdges=0;
}
void runEvent(int driveMode,string frameName=""){
 check(phase==Start,"start event "+to_string(Tour32::entered));
 cleanInput();
 if(parade23.on()){
  if(!frameName.empty())snap("intro"+frameName);
  hit(VK_SPACE);check(!parade23.on(),"skip intro");
 }
 for(int t=0;t<120*450&&phase!=Finish;t++){
  drive(driveMode,t);Game32::tick();
  if(!frameName.empty()&&(t==22||t==120*13||t==120*21))snap("play"+frameName+"-"+to_string(t));
  if(t%16==0)check(isfinite(me.s+me.v+me.x+me.lift+me.bodyYaw)&&abs(me.x)<8,"finite");
 }
 cleanInput();
 check(phase==Finish,"finish "+to_string(Tour32::entered));
 if(parade23.on()){
  if(!frameName.empty())snap("finish"+frameName);
  hit(VK_SPACE);check(!parade23.on(),"skip outro");
 }
 if(!frameName.empty())snap("scores"+frameName);
}
void season(const string& cmd){
 using namespace Tour32;
 testHistory=true;
 bool picture=cmd.find("plain")==string::npos;
 int profile=cmd.find("keyboard")!=string::npos?6:cmd.find("expert")!=string::npos?3:2;
 string outName=profile==6?"keyboard":profile==3?"expert":"tour";
 ofstream csv(work/(outName+".csv"));csv<<"cap,id,kind,length,rank,time,drift,kmh,stars,total,error\n";
 if(picture)snap("splash");
 check(lobby&&choice==0,"landing");
 hit(VK_DOWN);hit(VK_RETURN);hit(VK_LEFT);check(panel==CupPage&&!lobby,"home/tour");
 if(picture)snap("letter");
 hit(VK_NEXT);hit(VK_RETURN);check(panel==CupPage&&!active(),"chapter locked");
 if(picture)snap("locked");
 hit(VK_PRIOR);
 for(int cap:{1,0}){
  if(!cap){
   switchLimit29();controls();
   check(progress.total()==0&&progress.finished()==0,"limited/unlimited isolation");
  }
  check(speedLimit==bool(cap),"mode");
  int completed=0;
  for(int i=0;i<16;i++){
   if(!progress.ready(i)){report<<"blocked at "<<i<<" total "<<progress.total()<<endl;break;}
   for(int guard=0;selecting!=i&&guard<17;guard++)hit(VK_DOWN);
   check(selecting==i,"select event");
   hit(VK_RETURN);check(entered==i&&routeId==events[i].route&&inTour32&&pick==events[i].car,"entry");
   if(!i&&cap){
    if(parade23.on())hit(VK_SPACE);
    hit(VK_ESCAPE);check(phase==Pause,"pause");if(picture)snap("paused");
    hit('H');check(help,"manual");if(picture)snap("manual");hit(VK_ESCAPE);check(!help,"resume pause");
    hit('R');check(phase==Start&&active(),"restart");
   }
   runEvent(profile,picture&&cap&&(i%4==0||i==2||i==5||i==15||i==11)?to_string(i):"");
   csv<<cap<<","<<i<<","<<style<<","<<N<<","<<rankNow<<","<<elapsed<<","<<driftPoints<<","<<speedKmh(me.peak)<<","<<won<<","<<progress.total()<<","<<failed<<endl;
   report<<"event "<<i<<" points "<<driftPoints<<" time "<<elapsed<<" stars "<<won<<"/"<<progress.total()<<" rank "<<rankNow<<" peak "<<speedKmh(me.peak)<<" failed "<<failed<<" saved "<<!saveIssue<<endl;
   check(!saveIssue&&!mixed29,"write saves");
   if(won)completed++;
   if(!won&&i==5&&cap){
    hit(VK_RETURN);check(active()&&phase==Start&&entered==i,"retry missed threshold");
    if(parade23.on())hit(VK_RETURN);hit(VK_ESCAPE);hit('Q');
   }else if(won)hit(VK_RETURN);else hit(VK_ESCAPE);
   check(!inTour32&&phase==Menu&&panel==CupPage&&!active(),"return tour");
   int total=progress.total();progress.load(true);
   check(progress.total()==total&&progress.card[i].attempts==1&&progress.finished()==completed,"log load");
  }
  report<<"season cap "<<cap<<" finished "<<completed<<" stars "<<progress.total()<<" paints "<<progress.coloursOpen()<<endl;
  if(picture&&cap)snap("completed");
  if(cap)hit(VK_ESCAPE);
  if(cap)check(lobby&&choice==2,"return to home");
  if(cap)hit(VK_RETURN);
 }
 hit(VK_ESCAPE);check(lobby,"home");switchLimit29();controls();
 check(progress.total()>0&&progress.card[0].stars,"old board still here");
 hit(VK_UP);hit(VK_RETURN);check(panel==Home&&!lobby&&phase==Menu,"garage");
 if(picture)snap("garage");
 hit('I');check(panel==Showroom,"photo");if(picture)snap("inspect");hit(VK_ESCAPE);
 hit('T');check(panel==Courses,"course");if(picture)snap("courses");hit(VK_ESCAPE);
 hit('E');hit(VK_DOWN);hit(VK_RIGHT);if(picture)snap("climate");hit(VK_ESCAPE);
 hit(VK_RIGHT);check(pick==gt(0),"select first GT");
 hit('T');for(int n=0;n<trackCount&&cursorTrack!=originalRoutes;n++)hit(VK_DOWN);hit(VK_RETURN);
 hit('L');check(panel==History&&historyRow==gt(0)&&routeId==originalRoutes,"records");
 if(picture)snap("records");hit(VK_RETURN);check(archivePlay,"clip play");
 seekClip(14,true);if(picture)snap("clip");hit(VK_ESCAPE);
 check(panel==History&&!archivePlay,"clip exit");hit(VK_ESCAPE);hit(VK_ESCAPE);check(lobby,"restore");
 report<<"season test OK"<<endl;
}
