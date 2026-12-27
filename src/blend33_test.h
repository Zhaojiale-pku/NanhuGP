#pragma once
// 只由隐藏诊断程序调用。按键和画面进入正式菜单代码，读写使用进程独立的测试名。
void merge33(const string& cmd){
 using namespace Game32;
 auto log=[&](const string&t){report<<"merge "<<t<<" / track "<<routeId<<" / car "<<pick<<" / phase "<<phase<<" / page "<<panel<<endl;};
 auto shot=[&](string t){
  log(t);snap(t);
  check(Ink31::missing==0,t+" missing glyph "+to_string(Ink31::missing));
 };
 auto move=[&](int key,int n){for(int k=0;k<n;k++)hit(key);};
 auto open=[&](int i){
  check(lobby&&panel==Home,"need home "+to_string(i));
  // 用真实导航路径访问旧测试里的八个目的地。
  if(i==7){hit('O');return;}
  bool story=i==1||i==2||i==4;
  int target=i==3?2:story?1:0;
  for(int q=0;q<3&&menuIndex!=target;q++)hit(VK_DOWN);
  check(menuIndex==target&&choice==homeChoice[target],"select home");
  hit(VK_RETURN);
  if(story){
   int shelf=i==1?2:i==2?0:1;
   for(int q=0;q<3&&storyShelf!=shelf;q++)hit(VK_RIGHT);
   check(panel==shelves[shelf],"story tab");
  }else if(i==5)hit('C');else if(i==6)hit('L');
 };
 auto frame=[&](){draw();glFinish();check(!glGetError()&&!Ink31::missing,"frame");};
 auto race=[&](){
  hit(VK_SPACE);check(phase==Start,"countdown");if(parade23.on())hit(VK_RETURN);
  for(int n=0;n<460;n++)Game32::tick();
  check(phase==Drive,"drive");
 };
 auto park=[&](){hit(VK_ESCAPE);check(phase==Pause,"pause");hit('Q');check(phase==Menu&&!lobby&&panel==Home,"park");};
 check(lobby&&panel==Home&&choice==0,"boot");
 if(cmd=="--merge"){
  shot("01-home");open(0);shot("02-garage");
  hit(VK_F2);shot("03-list");hit(VK_DOWN);hit(VK_RETURN);
  check(pick==gt(0),"choose GT");hit('I');shot("04-gt-studio");hit(VK_ESCAPE);
  hit('T');shot("05-map");hit(VK_ESCAPE);
  hit('E');shot("06-climate");move(VK_DOWN,3);hit(VK_RIGHT);check(redCampus,"red");
  hit(VK_ESCAPE);check(!redCampus,"undo red");hit('U');check(redCampus,"switch red");hit('U');
  race();shot("07-gt-campus");move('C',3);check(cam==3,"interior");shot("08-interior");
  hit('C');park();hit(VK_ESCAPE);
  open(1);shot("09-tour");hit(VK_RETURN);check(inTour32&&routeId==27&&pick==gt(0),"enter tour");
  hit(VK_RETURN);for(int i=0;i<504;i++)Game32::tick();shot("10-tour-live");hit(VK_ESCAPE);hit('Q');
  check(routeId==8&&!inTour32&&panel==CupPage,"leave tour");hit(VK_ESCAPE);
  open(2);shot("11-plot");hit(VK_ESCAPE);
  open(4);shot("12-ride");hit(VK_ESCAPE);
  open(5);shot("13-cup");hit(VK_ESCAPE);hit(VK_ESCAPE);
  open(6);shot("14-records");hit(VK_ESCAPE);hit(VK_ESCAPE);
  open(7);shot("15-options");hit(VK_ESCAPE);check(lobby,"settings exit");
  open(0);hit(VK_F2);move(VK_DOWN,models-gt(0));hit(VK_RETURN);check(pick==0,"RX-7");
  hit('I');shot("16-rx7");hit(VK_ESCAPE);hit('T');move(VK_RIGHT,4);
  check(group33(cursorTrack)==4,"coast tab");
  shot("17-coast");hit(VK_RETURN);check(onStage33(),"select coast");race();shot("18-rx7-coast");park();
  hit('T');move(VK_LEFT,4);hit(VK_RETURN);check(!onStage33(),"return campus");
  race();shot("19-rx7-campus");park();hit(VK_ESCAPE);
  open(3);shot("20-rally");hit('I');check(Rally::machine102,"rally toggle");shot("21-polo");hit(VK_ESCAPE);
  check(lobby&&!Rally::active,"exit rally");
  open(0);race();shot("22-after-rally");park();
 }else if(cmd=="--merge-stories"){
  for(int i=0;i<5;i++){
   log("story "+to_string(i));open(2);
   while(story33!=i)hit(VK_DOWN);
   shot("a-select"+to_string(i));hit(VK_RETURN);check(chapter||sortie||may22,"start story");
   if(!i)for(int j=0;j<380;j++)Game32::tick();
   shot("a-intro"+to_string(i));
   if(i==0){
    hit(VK_RETURN);for(int t=0;t<540;t++)Game32::tick();shot("a-road0");
    hit(VK_ESCAPE);hit('Q');
   }else if(i==4){hit(VK_RETURN);for(int t=0;t<80;t++)mayStep22();shot("a-jump");hit(VK_ESCAPE);}
   else{
    hit(VK_RETURN);hit(VK_RETURN);
    for(int t=0;t<300;t++)Game32::tick();
    shot("a-road"+to_string(i));hit('Q');
   }
   check(panel==Stories33&&story33==i,"return chapter");hit(VK_ESCAPE);
   check(lobby&&!chapter&&!sortie&&!eraPage&&routeId==8,"return story "+to_string(i));
  }
  for(int i=0;i<8;i++){
   open(4);while(ride!=i)hit(VK_DOWN);
   hit(VK_RETURN);check(eraPage&&!may22,"start ride");
   hit(VK_RETURN);for(int n=0;n<20;n++)rideStep();
   shot("b-ride"+to_string(i));hit(VK_ESCAPE);hit(VK_ESCAPE);
   check(panel==Passages33&&ride==i,"back to journeys");hit(VK_ESCAPE);
   check(lobby&&!eraPage&&routeId==8,"ride return");
  }
 }else if(cmd=="--merge-roads"){
  open(0);hit(VK_F2);hit(VK_DOWN);hit(VK_RETURN);
  for(int z=0;z<6;z++)for(int j=0;j<amount33[z];j++){
   int id=groups33[z][j];
   log("target "+to_string(id));hit('T');
   for(int n=0;n<trackCount&&cursorTrack!=id;n++)hit(VK_DOWN);
   check(cursorTrack==id,"map access");frame();hit(VK_RETURN);
   check(routeId==id&&course==baseCircuit(id)&&N==lengths[course]&&decodeTrack(persisted(id))==id,"route id");
   hit('E');frame();hit(VK_ESCAPE);race();frame();
   if(!newVenue(id)&&!fieldMap()){hit('U');frame();hit('U');}
   auto& details=Trackside101::stage;
   check(details.track==id&&details.signals==1,"starting lights "+to_string(id));
   for(auto s:details.boardAt)check(!inGap(s)&&!roofed(s),"bad sign placement");
   shot("c-road"+to_string(id));
   for(int i=1;i<=4;i++){
    hit('C');frame();check(cam==i%4,"view selection");
    if(i!=4&&(id==8||id==27))shot("sight"+to_string(id)+"-"+to_string(i));
   }
   if(!details.boardAt.empty()&&(id==6||id==8||id==12||id==14||id==26||id==27||id==39)){
    auto keep=me;me.s=details.boardAt[0]-14.f;me.x=0;me.bodyYaw=me.followYaw=me.yaw=0;
    me.pitch=atanf(road(me.s).slope);me.lean=road(me.s).bank;
    shot("corner"+to_string(id));me=keep;
   }
   if(id==1||id==5||id==8||id==19){hit(VK_TAB);check(overview,"map on");frame();hit(VK_TAB);check(!overview,"map off");}
   park();
   report<<"pass: "<<id<<" "<<map33(id).place<<endl;
  }
 }else if(cmd=="--merge-cups"){
  testHistory=true;
  open(5);
  hit('O');check(panel==Options,"league options");hit(VK_ESCAPE);check(panel==Series33,"league settings back");
  for(int i=0;i<5;i++){
   if(i){hit(VK_DOWN);hit(VK_RIGHT);}
   check(league33==i&&!cup.running&&panel==Series33,"league menu");
   int who=pick;hit(VK_RETURN);
   for(int j=0;j<3;j++){
    check(phase==Start&&championship&&cup.running&&cup.completed==j&&course==leagueMaps33[i][j]&&pick==who,"league start");
    if(j==1){
     if(parade23.on())hit(VK_RETURN);
     hit(VK_ESCAPE);hit('Q');check(!championship&&panel==Series33,"league return");
     int score=cup.score(0);cup.restore();check(cup.completed==1&&cup.score(0)==score&&cup.model==who&&currentCup33()==i,"league reload");
     hit(VK_RETURN);
    }
    runEvent(2);
    check(championship&&cup.completed==j+1&&cup.peaks[j]>0&&cup.running==(j<2),"league score");
    if(i==1&&j==2)shot("cup-scores");
    report<<"cup "<<i<<" round "<<j<<" / rank "<<rankNow<<" / s "<<elapsed<<" / points "<<cup.score(0)<<endl;
    hit(VK_RETURN);
   }
   check(!championship&&panel==Series33&&phase==Menu,"league end");
  }
  hit(VK_ESCAPE);check(panel==Home&&!lobby,"garage post league");hit(VK_ESCAPE);check(lobby,"home post league");
 }else if(cmd=="--merge-journeys"){
  open(0);hit(VK_RIGHT);hit('T');move(VK_RIGHT,4);hit(VK_RETURN);hit(VK_ESCAPE);
  check(lobby&&isGT(pick)&&onStage33(),"journey origin");
  int original=routeId,model=pick;
  auto checkBack=[&](){
   check(!lobby&&inStories(),"restore story tab");hit(VK_ESCAPE);
   check(lobby&&!chapter&&!sortie&&!eraPage&&!may22&&routeId==original&&pick==model&&onStage33(),"journey restored");
  };
  for(int i=0;i<5;i++){
   cleanInput();open(2);
   while(story33!=i)hit(VK_DOWN);
   hit(VK_RETURN);log("chapter "+to_string(i));
   if(!i){
    for(int j=0;j<120*40&&station.sceneTime<openingTime;j++){Game32::tick();clockT+=dt;if(j==775)shot("story-station");}
    check(station.intro&&stockCount>0&&station.sceneTime>=openingTime-.01f,"prologue");
    hit(VK_RETURN);for(int j=0;j<4500&&phase!=Finish;j++)Game32::tick();
    check(phase==Finish&&failed,"train lost");hit(VK_RETURN);check(phase==Start,"train retry");
    for(int j=0;j<23000&&phase!=Finish;j++){
     if(j%2==0&&phase==Drive)pilot19();Game32::tick();clockT+=dt;
     if(j==4350)shot("story-rail");
    }
    check(phase==Finish&&!failed&&station.passed==5,"train finish");
    cleanInput();
    bool consequence=false;
    for(int j=0;j<120*64&&station.tail<closingTime;j++){
     Game32::tick();clockT+=dt;
     if(j==1550)shot("story-ending");
     if(!consequence&&station.tail>=after20[6].at+1.f){
      check(station.ending&&station.tail<after20[6].at+after20[6].length,"epilogue cue");
      shot("story-consequence");consequence=true;
     }
    }
    check(consequence,"missing license scene");
    check(station.ending&&station.tail>=closingTime-.01f,"train end");
    report<<"rail end / overtakes "<<station.overtakes<<" / gates "<<station.passed<<" / "<<station.tail<<endl;
    hit(VK_ESCAPE);
   }else if(i<4){
    check(mission.part==i&&mission.brief,"briefing");hit(VK_RETURN);
    if(i==1){
     for(int j=0;j<1800&&phase!=Finish;j++)Game32::tick();
     check(phase==Finish&&failed,"missed plane");hit(VK_RETURN);
     check(phase==Start&&!failed,"airlift retry");
    }
    for(int j=0;j<420&&phase==Start;j++)Game32::tick();
    check(phase==Drive,"field start");
    bool drop=false;
    if(i==1){
     keys['W']=true;
     for(int j=0;j<4400&&phase==Drive&&me.s<966;j++){
      if(j==90)hit(VK_SHIFT);
      Game32::tick();clockT+=dt;
      check(mission.vehicle()==0,"same tank");
      if(!drop&&me.s>686&&me.s<724&&me.pos().z>24&&me.lift>3){shot("story-drop");drop=true;}
     }
     check(drop&&mission.land>0,"tank landing");cleanInput();hit('R');
     check(me.s==mission.checkpoint&&me.s>900,"tank checkpoint");
    }
    for(int j=0;j<39000&&phase==Drive;j++){
     raceStep23(true);clockT+=dt;
     if(j==1800)shot("story-drive"+to_string(i));
    }
    check(phase==Finish&&!failed&&mission.best>0&&(i!=3||mission.rescued),"mission complete "+to_string(i));
    report<<"story "<<i<<" passed kmh "<<speedKmh(mission.best)<<" finish "<<elapsed<<endl;
    shot("story-end"+to_string(i));hit(VK_ESCAPE);
   }else{
    check(eraPage&&may22,"may");hit(VK_RETURN);
    bool phases[10]={};
    for(int j=0;j<49000&&phase==Drive;j++){
     flyMay22(hit);mayStep22();clockT+=dt;
     int k=jumpStage22;
     if(k>=0&&k<10&&!phases[k]){
      phases[k]=true;if(k==2||k==6||k==9)shot("rescue"+to_string(k));
     }
    }
    check(phase==Finish&&!failed&&May::g.call&&jumpStage22==5,"rescue complete");
    for(bool seen:phases)check(seen,"rescue stage");
    report<<"rescue complete "<<elapsed<<" s"<<endl;cleanInput();shot("rescue-end");
    hit(VK_RETURN);check(phase==Drive&&jumpStage22==0,"rescue restart");hit(VK_ESCAPE);
   }
   checkBack();
  }
  for(int i=0;i<8;i++){
   cleanInput();open(4);while(ride!=i)hit(VK_DOWN);
   hit(VK_RETURN);hit(VK_RETURN);check(eraPage&&!may22&&phase==Drive,"journey launch");
   hit('P');rideStep();check(phase==Pause&&!elapsed,"journey pause");hit('P');
   for(int j=0;j<70000&&phase==Drive;j++){pilot22();rideStep();clockT+=dt;}
   report<<"ride "<<i<<" finish "<<elapsed<<" / peak "<<me.peak<<" / "<<failed<<endl;
   check(phase==Finish&&!failed,"ride end "+to_string(i));
   cleanInput();shot("ride-end"+to_string(i));hit(VK_ESCAPE);hit(VK_ESCAPE);checkBack();
  }
 }else if(cmd=="--merge-rally-road"){
  // 通过正式 F2 选车、换色并轮换五种赛制。练习没有终局，所以跑过一整圈后手动退出。
  testHistory=true;open(0);check(routeId==8,"road start track");
  for(int car=rallyBase101;car<rallyEnd102;car++){
   hit(VK_F2);
   for(int k=0;k<models&&carCursor33!=car;k++)hit(VK_DOWN);
   hit(VK_RETURN);check(pick==car&&me.id==car,"road pick");
   hit('X');check(paint>0&&me.id==car,"rally paint");frame();
   for(int mode=0;mode<5;mode++){
    for(int n=0;n<8&&row!=3;n++)hit(VK_DOWN);
    for(int n=0;n<5&&style!=mode;n++)hit(VK_RIGHT);
    check(style==mode&&pick==car&&phase==Menu,"select rules");
    cleanInput();hit(VK_SPACE);check(phase==Start&&me.id==car,"start rules");
    if(mode==2){
     if(parade23.on())hit(VK_RETURN);
     for(int n=0;n<120*240&&lap==1;n++){drive(2,n);Game32::tick();}
     cleanInput();
     check(phase==Drive&&lap==2&&ownTrace&&personalTime101>0,"practice through next lap");
     frame();park();
    }else{
     runEvent(2);
     check(!failed&&ownTrace&&personalTime101>0&&ghostTime>0&&ghostTime<=personalTime101,"event clip");
     if(mode==3)check(driftPoints>0,"score drift");
     if(mode==4)check(stage==5,"rush gates");
     frame();hit(VK_ESCAPE);
    }
    check(phase==Menu&&panel==Home&&!lobby&&pick==car,"garage after race");
    report<<"rally circuit "<<car<<" event "<<mode<<" complete"<<endl;
   }
   hit('L');check(panel==History&&historyRow==car,"history cursor");
   for(int k=0;k<4;k++)check(book[car].trace[k]>0,"history column "+to_string(k));
   frame();hit(VK_ESCAPE);
  }
  hit(VK_ESCAPE);open(5);
  for(int car=rallyBase101;car<rallyEnd102;car++){
   for(int i=0;i<models&&pick!=car;i++)hit(VK_RIGHT);
   check(pick==car&&panel==Series33&&!cup.running,"league car");
   if(car>rallyBase101)hit(VK_DOWN);
   hit(VK_RETURN);
   for(int j=0;j<3;j++){
    check(phase==Start&&me.id==car&&championship&&cup.model==car,"league grid");
    if(j==1){
     if(parade23.on())hit(VK_RETURN);
     hit(VK_ESCAPE);hit('Q');cup.restore();
     check(cup.running&&cup.completed==1&&cup.model==car,"reload rally in league");hit(VK_RETURN);
    }
    runEvent(2);check(cup.completed==j+1&&cup.peaks[j]>0&&cup.running==(j<2),"rally league");
    report<<"rally cup "<<car<<" stage "<<j+1<<" rank "<<rankNow<<" elapsed "<<elapsed<<endl;
    frame();hit(VK_RETURN);
   }
   check(panel==Series33&&!championship&&phase==Menu,"rally league garage");
  }
  hit(VK_ESCAPE);hit(VK_ESCAPE);check(lobby,"rally home");
 }else if(cmd=="--merge-rally"){
  open(3);testHistory=true;
  check(Rally::active&&Rally::ss==0&&!Rally::machine102,"rally at stage one");
  hit(VK_F2);check(Rally::preview102==0,"rally catalogue");
  for(int i=0;i<int(size(Rally::garage102));i++){
   hit('1'+i);check(Rally::preview102==i&&Rally::machine102==0,"rally preview isolation");
   shot("rally-choose"+to_string(i));hit(VK_DOWN);shot("rally-side"+to_string(i));hit(VK_DOWN);
   shot("rally-back"+to_string(i));hit(VK_DOWN);
  }
  hit(VK_ESCAPE);check(Rally::preview102<0&&!Rally::machine102,"preview cancel");
  hit(VK_F2);hit('3');hit(VK_RETURN);check(Rally::machine102==2&&Rally::scene==Rally::Card&&Rally::preview102<0,"rally apply");
  hit(VK_F2);hit('1');hit(VK_RETURN);check(!Rally::machine102,"first car");
  float bestTime[size(Rally::garage102)][4]={};
  for(int c=0;c<int(size(Rally::garage102));c++){
   if(c)hit('I');
   check(Rally::machine102==c,"rally switch");
   if(c>=2)check(!Rally::passport32.points()&&!Rally::passport32.stage[0].maximum,"independent rally record");
   shot("rally-card"+to_string(c));
   for(int i=0;i<4;i++){
    if(i)hit(VK_RIGHT);
    check(Rally::ss==i&&Rally::best[i]==0&&Rally::scene==Rally::Card,"stage entry");
    Bind31::cfg.skip=i==2;hit(VK_RETURN);
    check(Rally::scene==Rally::Count&&((Rally::cin>=3.15f)==Bind31::cfg.skip),"rally intro");
    if(!i){
     for(int t=0;t<311;t++){
      Rally::step({});
      if(t==110||t==248)shot("rally-start"+to_string(c)+"-"+to_string(t));
     }
    }
    if(!Bind31::cfg.skip)hit(i?VK_RETURN:VK_SPACE);
    for(int t=0;t<1200&&Rally::scene==Rally::Count;t++)Rally::step({});
    check(Rally::scene==Rally::Live,"light");
    if(!i){hit(VK_ESCAPE);check(Rally::scene==Rally::Hold,"rally pause");hit(VK_ESCAPE);}
    for(int t=0;t<120*1600&&Rally::scene==Rally::Live&&!Rally::wreck28.active;t++){
     Rally::step(Rally::pilot(.97f));clockT+=dt;
     if(t==1580&&(!i||i==3))shot("rally"+to_string(c)+"-"+to_string(i));
    }
    report<<"rally "<<c<<" / SS"<<i+1<<" m "<<Rally::a.s<<" s "<<Rally::elapsed<<" penalty "<<Rally::penalty<<" pb "<<Rally::best[i]<<" / "<<Rally::scene<<endl;
    check(Rally::scene==(Bind31::cfg.skip?Rally::Results:Rally::Cross)&&Rally::split==3&&Rally::challenge32.score&&Rally::best[i]>0,"rally end");
    bestTime[c][i]=Rally::best[i];
    if(!i){
     float saved=Rally::elapsed;
     for(int t=0;t<384&&Rally::scene==Rally::Cross;t++){
      Rally::step({});if(t==52||t==271)shot("rally-end"+to_string(c)+"-"+to_string(t));
     }
     check(Rally::elapsed==saved&&Rally::best[i]==bestTime[c][i],"rally replay time");
    }else if(!Bind31::cfg.skip)hit(i==1?VK_SPACE:VK_RETURN);
    check(Rally::scene==Rally::Results,"rally scores");
    if(i==0){
     hit('F');check(Rally::scene==Rally::Replay,"rally play");for(int j=0;j<180;j++)Rally::step({});
     shot("rally-clip"+to_string(c));hit(VK_ESCAPE);
    }
    hit(VK_RETURN);check(Rally::scene==Rally::Card&&!Rally::ghost.empty(),"rally ghost on return");
   }
   move(VK_LEFT,3);
  }
  for(int c=0;c<int(size(Rally::garage102));c++){
   hit('I');check(Rally::machine102==c,"rally switch on return");
   for(int i=0;i<4;i++)check(Rally::best[i]==bestTime[c][i],"rally record reload");
   check(!Rally::ghost.empty()&&Rally::passport32.stage[3].maximum>0,"rally ghost and peak reload");
  }
  // 在相同的赛段和车型上切档，分别核对空白档、实际完赛、重载与原档保护。
  bool initialLimit=speedLimit;speedLimit=!initialLimit;Rally::clean32();Rally::reset();
  float otherTime[size(Rally::garage102)][4]={};
  Bind31::cfg.skip=true;
  for(int c=0;c<int(size(Rally::garage102));c++){
   hit('I');check(Rally::machine102==c,"cap change car");
   for(int i=0;i<4;i++){
    if(i)hit(VK_RIGHT);
    check(Rally::ss==i&&Rally::best[i]==0&&Rally::ghost.empty(),"other cap isolation");
    if(c>=2)check(!Rally::passport32.stage[i].maximum,"other cap peak isolation");
    hit(VK_RETURN);
    for(int n=0;n<1000&&Rally::scene==Rally::Count;n++)Rally::step({});
    for(int n=0;n<120*1600&&Rally::scene==Rally::Live&&!Rally::wreck28.active;n++){
     Rally::step(Rally::pilot(.97f));clockT+=dt;
    }
    report<<"rally alternate "<<c<<" / SS"<<i+1<<" cap "<<speedLimit<<" time "<<Rally::best[i]<<endl;
    check(Rally::scene==Rally::Results&&Rally::split==3&&Rally::best[i]>0,"other cap finish");
    otherTime[c][i]=Rally::best[i];hit(VK_RETURN);
    check(!Rally::ghost.empty()&&Rally::passport32.stage[i].maximum>0,"other cap playback");
   }
   move(VK_LEFT,3);
  }
  for(bool cap:{initialLimit,!initialLimit,initialLimit}){
   speedLimit=cap;Rally::clean32();Rally::reset();
   for(int c=0;c<int(size(Rally::garage102));c++){
    hit('I');check(Rally::machine102==c&&!Rally::ghost.empty(),"mapped rally ghost");
    for(int i=0;i<4;i++)check(Rally::best[i]==(cap==initialLimit?bestTime:otherTime)[c][i],"mapped stage record");
   }
  }
  Bind31::cfg.skip=false;
  hit(VK_ESCAPE);open(3);check(Rally::machine102==int(size(Rally::garage102))-1&&Rally::best[3]==bestTime[size(Rally::garage102)-1][3],"rally choice saved");
  hit(VK_ESCAPE);check(lobby&&!Rally::active,"rally home");
 }else if(cmd=="--merge-boost"){
  open(0);race();cleanInput();boost=5;allNitro=false;Bind31::cfg.tips=true;
  auto advance=[](int steps){while(steps-->0)Game32::tick();};
  keys['W']=true;
  for(int i=0;i<3;i++){hit(VK_SHIFT);advance(19);}
  check(gasKit.links==3&&gasKit.clocks[0]<gasKit.clocks[1]&&gasKit.clocks[1]<gasKit.clocks[2],"staggered jets");
  // 在同一次喷射中构造经过助推带、护栏的接触，观察两套计时是否各自更新。
  me.turbo=padDuration35();advance(8);check(me.padForce>0&&me.nitro,"two forces");shot("v35-combo");
  hit(VK_SHIFT);hit(VK_SHIFT);advance(2);check(gasKit.full(),"five jets");shot("v35-five");
  me.x=6.2f;me.vx=13;advance(1);
  check(me.turbo==0&&me.padForce==0&&me.nitro&&gasKit.full()&&wall>0,"rail only interrupts pad");
  shot("v35-wall");advance(170);check(!gasKit.links&&!me.nitro,"all jets cool");
  cleanInput();park();hit(VK_RIGHT);check(pick==gt(0),"GT again");race();move('C',3);
  check(cam==3,"driver seat");keys['W']=true;boost=5;allNitro=true;
  hit(VK_SHIFT);advance(32);me.turbo=padDuration35();advance(4);
  check(gasKit.full()&&gasKit.count()==0,"one tap full");shot("v35-cabin");
  Bind31::cfg.tips=false;frame();cleanInput();park();hit(VK_ESCAPE);
  open(7);move(VK_DOWN,11);shot("v35-speed");hit(VK_ESCAPE);
 }else if(cmd=="--merge-era"){
  open(0);hit('T');
  for(int n=0;n<trackCount&&cursorTrack!=9;n++)hit(VK_DOWN);
  hit(VK_RETURN);check(routeId==9,"core map");
  hit('E');check(panel==Conditions,"climate");
  for(int n=0;n<6&&clockSlot!=2;n++)hit(VK_RIGHT);
  move(VK_DOWN,3);hit(VK_RIGHT);check(redCampus&&clockSlot==2,"campus era");
  shot("red-set");hit(VK_RETURN);race();shot("red");
  hit(VK_ESCAPE);hit('U');check(!redCampus&&phase==Pause,"pause era");
  hit(VK_ESCAPE);check(phase==Drive,"drive old");shot("white");park();
 }else if(cmd=="--merge-garage"){
  open(0);hit(VK_F2);move(VK_DOWN,models-ferrari458);hit(VK_RETURN);check(pick==0,"car zero");
  for(int i=0;i<models;i++){
   check(i==pick,"car index");frame();
   if(i==nanhuS8){
    check(studio33(i).s8&&!isRallyRoad(i)&&!Works102::has(i),"independent S8 mesh");
    hit(VK_F2);hit(VK_HOME);check(!carCursor33,"first slot");
    hit(VK_END);check(carCursor33==models-1,"last slot");
    if(nanhuS8!=models-1)move(VK_UP,models-1-nanhuS8);
    check(carCursor33==nanhuS8,"S8 list");shot("s8-list");hit(VK_RETURN);
    check(me.id==i&&pick==i,"S8 selected");shot("s8-bay");
   }
   hit('I');
   for(int c=0;c<5;c++){hit('1'+c);frame();}
   hit('1');shot("d-studio"+to_string(i));hit(VK_ESCAPE);
   race();frame();
   if(i==nanhuS8){shot("s8-road");me.bottleForce=1;me.padForce=.42f;shot("s8-thrust");}
   for(int c=0;c<(isGT(pick)?4:3);c++){hit('C');frame();}
   check(cam==0,"view cycle");park();hit(VK_RIGHT);
  }
 }else check(false,"unknown test");
 check(!saveIssue,"isolated write");
 log("TEST END "+cmd);
}
