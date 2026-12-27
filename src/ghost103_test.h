#pragma once
// 用自己的隔离记录实跑一个有数据的单圈，再在同一场地检验实际赛道画面。
void ghostScreen103(){
 using namespace Game32;
 testHistory=true;cleanInput();Bind31::cfg.skip=true;
 string key="g103-";
 auto photo=[&](string name){
  report<<"sample "<<name<<" / t "<<refClock()<<" / car "<<me.id<<" @"<<me.s<<" / target "<<ghostCar<<" @"<<replay().s<<" / best "<<ghostTime<<" show "<<ghostOn<<endl;
  snap(key+name);check(!Ink31::missing,"glyph "+name);
 };
 auto prep=[&](int car,int kind){
  pick=car;style=kind;difficulty=1;paint=0;cam=1;applyClimate(2,0,1);garageEnter();cleanInput();
 };
 check(lobby&&choice==0&&routeId==8,"initial");hit(VK_RETURN);
 ghostOn=true;prep(16,0);check(ghostTime==0&&ghost.empty(),"clean profile");hit(VK_SPACE);
 photo("empty");
 int nextLaps=0,seen=0;
 for(int t=0;t<120*160&&phase!=Finish;t++){
  drive(2,t);Game32::tick();clockT+=dt;
  if(phase==Drive&&lap>1&&lap!=seen){
   check(Ghost32::shown()&&ghostCar==16&&refClock()<dt&&ghostTime>0,"next lap");
   seen=lap;nextLaps++;photo("lap"+to_string(lap));
  }
 }
 cleanInput();
 check(nextLaps==2&&phase==Finish,"three laps");
 float bestTime=min({lapLog[0],lapLog[1],lapLog[2]});
 check(bestTime>0&&bestTime==ghostTime&&!saveIssue,"first race");
 auto path=Storage31::readPath(ghostName(0,16));
 filesystem::copy_file(path,work/"g103-sample.bin",filesystem::copy_options::overwrite_existing);
 report<<"sample file "<<ghostName(0,16)<<" / cap "<<speedLimit<<endl;
 hit(VK_ESCAPE);prep(worksBase102,1);
 photo("garage");hit('G');check(!ghostOn,"garage off");photo("garage-off");
 hit('G');check(ghostOn,"garage on");hit(VK_SPACE);
 check(ghostOn&&phase==Start&&ghostTime==bestTime&&ghostCar==16,"other car in time trial");
 photo("count");
 for(int t=0;t<700&&phase==Start;t++){clockT+=dt;Game32::tick();}
 check(phase==Drive,"start");
 auto pair=[&](string name){photo(name);hit('G');check(!ghostOn,"hide");photo(name+"-off");hit('G');check(ghostOn,"show");};
 for(int t=0;t<330;t++){
  if(t>45)drive(2,t);
  clockT+=dt;Game32::tick();
  if(t==35)photo("sync");
  if(t==131)pair("live");
  if(t==283)pair("far");
 }
 cleanInput();
 // 固定取样时刻与机位，比较主体像素。所有目标都来自上方实跑录像。
 auto position=[&](float stamp,float gap,float lat){
  elapsed=lastLine+stamp;
  Driver g=replay();me.s=g.s-gap;me.x=g.x+lat;me.pitch=atanf(road(me.s).slope);me.lean=road(me.s).bank;
  me.yaw=me.bodyYaw=me.followYaw=0;me.lift=me.drift=me.burst=me.jetZoom=me.bottleForce=me.padForce=0;me.v=24;
 };
 position(.7f,9.f,1.48f);pair("near");
 position(.7f,.42f,0);pair("overlap");
 position(.7f,0,0);pair("exact");
 position(.7f,-14,0);photo("behind");
 position(ghostTime+.01f,34,0);photo("end");
 prep(worksBase102,0);hit(VK_SPACE);photo("racegrid");
 for(int t=0;t<700&&phase==Start;t++)Game32::tick();
 for(int t=0;t<360;t++){
  drive(2,t);clockT+=dt;Game32::tick();
  if(t==117)photo("before-line");
  if(t==320)photo("after-line");
 }
 cleanInput();
 prep(21,1);cam=3;applyClimate(5,2,2);hit(VK_SPACE);photo("cockpit");
 phase=Drive;position(.7f,12,.9f);pair("night");
 cam=0;pair("outside");
 cam=2;pair("nose");
 cam=3;position(.7f,-13.f,1.1f);pair("mirror");
 keys['B']=true;pair("lookback");keys['B']=false;
 for(int i=21;i<27;i++){
  prep(i,1);cam=3;hit(VK_SPACE);phase=Drive;
  position(.7f,11.f,1.1f);pair("seat"+to_string(i));
 }
 prep(21,1);
 bool initialCap=speedLimit;
 switchLimit29();check(speedLimit!=initialCap&&!Ghost32::recorded(),"blank other cap");
 hit(VK_SPACE);photo("othercap");hit('G');photo("disabled");hit('G');
 prep(21,1);
 switchLimit29();check(speedLimit==initialCap&&Ghost32::recorded()&&ghostTime==bestTime&&ghostCar==16,"restore main cap");
 check(!saveIssue,"archive");
 report<<"ghost screen OK / "<<bestTime<<endl;
}
// 重跑一个正式赛段，计时和车身都从磁盘重读。覆盖出发重合和延迟起步的追车。
void ghostRally103(){
 using namespace Game32;
 testHistory=true;cleanInput();Bind31::cfg.skip=true;
 for(int j=0;j<2;j++)hit(VK_DOWN);
 hit(VK_RETURN);check(Rally::active&&Rally::ss==0&&Rally::scene==Rally::Card,"SS01");
 hit(VK_F2);hit('3');hit(VK_RETURN);
 check(Rally::machine102==2&&Rally::showGhost&&Rally::ghost.empty(),"Lancer");
 auto shot=[&](string name){
  report<<"SS01 "<<name<<" / elapsed "<<Rally::elapsed<<" / me "<<Rally::a.s<<" / PB "<<Rally::ghostPose32().s<<endl;
  snap("g103-ss-"+name);check(!Ink31::missing,"glyph SS "+name);
 };
 auto pair=[&](string name){shot(name);hit('G');check(!Rally::showGhost,"rally hide");shot(name+"-off");hit('G');check(Rally::showGhost,"rally show");};
 auto lights=[&](){
  for(int k=0;k<720&&Rally::scene==Rally::Count;k++)Rally::step({});
  check(Rally::scene==Rally::Live,"rally lights");
 };
 hit(VK_RETURN);lights();shot("empty");
 for(int t=0;t<120*500&&Rally::scene==Rally::Live&&!Rally::wreck28.active;t++)Rally::step(Rally::pilot(.97f));
 check(Rally::scene==Rally::Results&&Rally::best[0]>0,"first rally");
 hit(VK_RETURN);hit(VK_RETURN);
 check(Rally::scene==Rally::Count&&Rally::ghost.size()>500&&Rally::firstPass32.size()>2,"read SS");
 pair("count");lights();
 for(int t=0;t<120*14;t++){
  if(t<39)Rally::step({});else Rally::step(Rally::pilot(.97f));
  clockT+=dt;
  if(t==7)pair("overlap");
  if(t==416)pair("near");
  if(t==1510)shot("drive");
 }
 check(Rally::scene==Rally::Live&&!Rally::wreck28.active&&!saveIssue,"ss retry");
 report<<"ghost SS OK / "<<Rally::best[0]<<endl;
}
// 同一组输入按物理时钟推进，在 120 Hz 中每四帧输出一帧。影片里没有定位测试用的摆车。
void ghostMotion103(){
 using namespace Game32;
 FrameStream103 film(true);
 testHistory=true;cleanInput();Bind31::cfg.skip=true;
 check(lobby&&choice==0&&routeId==8,"initial ghost film");hit(VK_RETURN);
 // 计时赛从静止起步，先跑出自己的完整圈，再用正常输入延迟起跑追它。
 ghostOn=true;pick=worksBase102;paint=0;difficulty=1;style=1;cam=0;applyClimate(2,0,1);
 garageEnter();hit(VK_SPACE);runEvent(2);hit(VK_ESCAPE);garageEnter();hit(VK_SPACE);
 check(ghostCar==worksBase102&&Ghost32::shown(),"standing PB");
 for(int t=0;phase==Start&&t<540;t++){
  if(countdown<.64f)film.roll();
  drive(2,t);clockT+=dt;Game32::tick();
 }
 for(int t=0;t<6*120&&phase==Drive;t++){
  if(t<24)cleanInput();else drive(2,t);
  film.roll();Game32::tick();clockT+=dt;
  if(t%120==0)report<<"standing start / "<<me.s<<" / PB "<<replay().s<<endl;
 }
 cleanInput();hit(VK_ESCAPE);hit('Q');
 pick=16;paint=0;difficulty=1;style=0;garageEnter();hit(VK_SPACE);runEvent(2);
 check(ghostCar==16&&ghostTime>0&&!saveIssue,"record for film");
 hit(VK_ESCAPE);
 auto take=[&](int car,int viewID,bool rain,int lightTicks,int seconds){
  pick=car;cam=viewID;style=0;applyClimate(rain?5:2,rain?2:0,rain?2:1);garageEnter();cleanInput();
  hit(VK_SPACE);check(phase==Start&&Ghost32::shown()&&ghostCar==16,"loaded on film");
  int t=0;
  while(phase==Start&&t<540){
   if(countdown<lightTicks*dt)film.roll();
   drive(2,t++);clockT+=dt;Game32::tick();
  }
  for(int i=0;i<seconds*120&&phase==Drive;i++){
   film.roll();drive(2,t++);Game32::tick();clockT+=dt;
   if(i%120==0)report<<"film / "<<car<<" / s "<<me.s<<" / ghost "<<replay().s<<endl;
  }
  check(phase==Drive&&lastLine>0,"film start line");cleanInput();
  hit(VK_ESCAPE);hit('Q');check(phase==Menu&&!lobby,"garage after film");
 };
 take(worksBase102,1,false,125,4);
 take(25,3,true,6,4);
 hit(VK_ESCAPE);check(lobby,"back to menu");
 for(int j=0;j<2;j++)hit(VK_DOWN);
 hit(VK_RETURN);hit(VK_F2);hit('3');hit(VK_RETURN);hit(VK_RETURN);
 for(int t=0;t<120*500&&(Rally::scene==Rally::Count||Rally::scene==Rally::Live);t++)
  if(Rally::scene==Rally::Count)Rally::step({});else Rally::step(Rally::pilot(.97f));
 check(Rally::scene==Rally::Results&&Rally::best[0]>0,"rally for film");
 hit(VK_RETURN);hit(VK_RETURN);
 check(!Rally::ghost.empty()&&Rally::scene==Rally::Count,"rally PB film");
 while(Rally::scene==Rally::Count){Rally::step({});clockT+=dt;}
 for(int t=0;t<120*7;t++){
  film.roll();if(t<51)Rally::step({});else Rally::step(Rally::pilot(.97f));clockT+=dt;
 }
 check(film.samples>=540&&!Ink31::missing&&Rally::scene==Rally::Live,"ghost film length");
 report<<"ghost video OK / "<<film.samples<<" frames"<<endl;
}
