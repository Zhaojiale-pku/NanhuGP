#include "core.h"
#include "render.h"
#include "ink31.h"
#include "race.h"
#include "cars.h"
#include "profile.h"
#include "terminal.h"
#include "ui.h"
#include "ghost32.h"
#include "rally25.h"
#include "logbook22.h"
#include "audio.h"
#include "glass.h"
#include "rain.h"
#include "illumination.h"

#include "gantry.h"
#include "festival.h"
bool backwards(){return keys['B']||pad.held(XINPUT_GAMEPAD_LEFT_SHOULDER);}
#include "cut19.h"
#include "cinema20.h"
#include "stunt20.h"
int yInput();int xInput();
#include "journey21.h"
#include "field21.h"
#include "rally_draw25.h"
#include "rally_ui25.h"
#include "rides21.h"
#include "signal22.h"
#include "reel22.h"
#include "artnight23.h"
#include "trackside32.h"
#include "pit31.h"
#include "front31.h"
#include "guide31.h"
#ifdef CHIJING_RETAIL
#include "mirror32.h"
namespace Game32 {bool controls();bool surface();void stamps();void validatePaint();}
#endif
void startStory(){
 oldRoute=routeId;oldStyle=style;oldHour=clockSlot;oldSky=skyType;oldSeason=season;
 if(!test){save();savePreferences();}
 chapter=true;station.intro=true;applyClimate(5,0,2);style=1;
 switchWorld(oldRoute);resetGrid();phase=Menu;me.s=0;me.v=0;
}
void garageEnter(){
 bool returnToChapter=chapter&&fromTitle;
 parade23={};
 if(chapter){
  if(fromTitle)fromTitle=false;
  chapter=station.intro=false;applyClimate(oldHour,oldSky,oldSeason);style=oldStyle;
  switchWorld(oldRoute);
  auto keep=configuration();load();keep.apply();
 }
 if(archivePlay){pick=previousPick;paint=previousPaint;archivePlay=false;Legacy34::restore();}
 if(championship){style=lastEvent;championship=false;if(cupMode29!=speedLimit)cup.restore();}
#ifdef CHIJING_RETAIL
 Game32::validatePaint();
#endif
 panel=Home;cupReset=false;noteTime=0;
 phase=Menu;resetGrid();me.s=flying?48:23;me.x=0;me.pitch=atanf(road(me.s).slope);me.lean=road(me.s).bank;num=1;help=false;
 if(returnToChapter)Game32::returnStory(0);
}
void go(){
#ifdef CHIJING_RETAIL
 Game32::validatePaint();
#endif
 station.intro=false;resetGrid();RaceFilm::reset();phase=Start;parade23={!chapter&&!sortie&&!eraPage&&!Bind31::cfg.skip?RaceFilm::intro:0.f,false};help=false;noteTime=0;
 if(!chapter&&!sortie&&!eraPage)report<<"race ghost / route "<<routeId<<" / cap "<<speedLimit<<" / enabled "<<ghostOn<<" / model "<<(Ghost32::recorded()?ghostCar:-1)<<" / time "<<ghostTime<<" / frames "<<ghost.size()<<endl;
 if(!test)save();}
void leagueRace(){
 if(!cup.running)cup.start();
 if(!championship)lastEvent=style;
 panel=Home;championship=true;
 changeTrack(cup.campus?9+cup.completed:cup.highSpeed?6+cup.completed:cup.nocturne?nightOrder[cup.completed]:cup.extreme?cup.completed+2:int(cup.completed==1));style=0;pick=cup.model;paint=cup.paintId;difficulty=cup.level;
 go();if(!test)savePreferences();
}
int xInput(){return (tap(VK_RIGHT)||tap('D'))-(tap(VK_LEFT)||tap('A'));}
int yInput(){return (tap(VK_DOWN)||tap('S'))-(tap(VK_UP)||tap('W'));}
void selectTrack(int index,bool history){
 changeTrack(index);garageEnter();if(history)browse();
 if(!test)savePreferences();
}
bool mapInput(){
 constexpr int trackKeys[]={'1','2','3','4','5','6','7','8','9','0',VK_OEM_MINUS,VK_OEM_PLUS,VK_OEM_4,VK_OEM_6,VK_OEM_5,VK_F5,VK_F6,VK_F7,VK_F8};
 static_assert(size(trackKeys)==circuits);
 for(int k=0;k<circuits;k++)if(tap(trackKeys[k])){selectTrack(k,panel==History|| (panel==Courses&&fromBook));return true;}
 if(tap('T')){fromBook=panel==History;cursorTrack=routeId;panel=Courses;return true;}
 return false;
}
void panelControls(){
 if(panel==Showroom){
  if(tap(VK_ESCAPE)||tap('Q')||tap('I')||tap(VK_RETURN)){panel=Home;orbitDrag=false;return;}
  if(tap(VK_F1)){pick=ferrari458;paint=0;garageEnter();panel=Showroom;italia30.camera(0,orbitYaw,orbitHeight,orbitRadius);return;}
  if(pick==ferrari458){
   for(int j=0;j<5;j++)if(tap('1'+j)){italia30.camera(j,orbitYaw,orbitHeight,orbitRadius);return;}
   if(tap(VK_SPACE)){italia30.clean=!italia30.clean;return;}
   if(tap('R')){italia30.camera(0,orbitYaw,orbitHeight,orbitRadius);return;}
  }
  int k=tap(VK_F2)?(pick<10?10:0)-pick:xInput();
  if(k||tap('X')){
   if(k){pick=(pick+k+models)%models;paint=0;italia30.clean=false;if(pick==ferrari458)italia30.camera(0,orbitYaw,orbitHeight,orbitRadius);}
   else paint=(paint+1)%(championPaint29()?7:6);
   garageEnter();panel=Showroom;
  }
  if(tap('N'))applyClimate(clockSlot==5?2:5,skyType,season);
  if(tap('R')){orbitYaw=.75f;orbitHeight=1.65f;orbitRadius=6.1f;}
  orbitRadius=clamp(orbitRadius+.37f*yInput(),3.18f,8.f);
  return;
 }
 if(panel==Conditions){
  if(tap(VK_ESCAPE)||tap('Q')){
   redCampus=savedWorld>=2000;applyClimate(savedWorld/10%10,savedWorld%10,savedWorld/100%10);panel=Home;return;
  }
  if(tap(VK_RETURN)||tap('E')){panel=Home;if(!test)savePreferences();return;}
  climateRow=(climateRow+yInput()+4)%4;
  if(xInput())cycleClimate(xInput());
  return;
 }
 if(panel==Courses){
  if(tap(VK_ESCAPE)||tap('Q')||tap('T')){panel=fromBook?History:Home;return;}
  if(mapInput())return;
  if(xInput())cursorTrack=mapTab(cursorTrack,cursorTrack<circuits);
  int first=cursorTrack<circuits?0:circuits,count=first?trackCount-circuits:circuits;
  cursorTrack=first+(cursorTrack-first+yInput()+count)%count;
  if(tap(VK_RETURN))selectTrack(cursorTrack,fromBook);
  return;
 }
 int k=xInput(),j=yInput();
 if(tap(VK_ESCAPE)||tap('Q')||(panel==Options&&tap('O'))||(panel==History&&tap('L'))||(panel==CupPage&&tap('C'))){
  if(panel==Options&&!test)savePreferences();
 #ifdef CHIJING_RETAIL
 Game32::validatePaint();
#endif
 panel=Home;cupReset=false;noteTime=0;return;
 }
 if(panel==CupPage){
  if(tap('R')&&cup.running){
   if(cupReset){cup.running=false;cup.completed=0;cup.store();cupReset=false;}
   else cupReset=true;
   return;
  }
  if(cupReset){cupReset=false;return;}
  if(!cup.running){
   if(k){pick=(pick+k+models)%models;paint=0;garageEnter();panel=CupPage;}
   if(tap('Z')||j)difficulty=(difficulty+(j?j:1)+4)%4;
  }
  if(tap(VK_RETURN))leagueRace();
 }else if(panel==History){
  if(mapInput())return;
  historyRow=(historyRow+j+models)%models;historyColumn=(historyColumn+k+4)%4;
  if(tap(VK_RETURN)&&!startClip())note("missing");
 }else if(panel==Options){
  option=(option+j+13)%13;
  if(option==5&&tap('F')){assist=!assist;return;}
  if(tap(VK_RETURN)&&!k)k=1;
  if(!k)return;
  switch(option){
   case 0:if(!championship){int w=(weather+k+4)%4;applyClimate(defaultSlot(w),defaultSky(w),season);}break;
   case 1:musicGain=clamp(roundf(musicGain*10+k)/10,0.f,1.f);music=musicGain>.01;break;
   case 2:effectGain=clamp(roundf(effectGain*10+k)/10,0.f,1.f);break;
   case 3:reflections=!reflections;break;
   case 4:ghostOn=!ghostOn;break;
   case 5:assist=!assist;break;
   case 6:cam=(cam+k+3)%3;break;
   case 7:if(!test)toggleFull();break;
   case 8:mute=!mute;break;
   case 9:guideLine=!guideLine;break;
   case 10:filmFX=!filmFX;break;
   case 11:switchLimit29();break;
   case 12:allNitro=!allNitro;break;
  }
 }
}
void controls(){
 if(Pit31::show()){Pit31::controls();return;}
 Guide31::nav();
#ifdef CHIJING_RETAIL
 if(!chapter&&!sortie&&!eraPage&&!overview&&Game32::controls())return;
#endif
#ifndef CHIJING_RETAIL
 if(Front31::handle())return;
#endif
 if((lobby||(Rally::active&&Rally::scene==Rally::Hold))&&tap('O')){Pit31::open();return;}
 if(Rally::active){Rally::control();return;}
 if(lobby||sortie||eraPage){controls21();return;}
 if(parade23.on()&&(tap(VK_SPACE)||tap(VK_RETURN))){parade23.left=0;return;}
 if(panel==Home&&phase==Menu&&!chapter&&!help&&!overview&&(tap(VK_F3)||tap(VK_F4))){dispatch(tap(VK_F3)?1:3);return;}
 if(archivePlay){
  if(tap(VK_ESCAPE)||tap('Q')){garageEnter();browse();return;}
  if(tap(VK_SPACE)||tap(VK_RETURN)){if(elapsed>=ghostTime){seekClip(0,true);pauseClip=false;}else pauseClip=!pauseClip;}
  if(xInput())seekClip(elapsed+5*xInput(),true);
  if(yInput())paceIndex=(paceIndex-yInput()+3)%3;
  if(tap('C'))angle=(angle+1)%4;
  if(tap('R')){seekClip(0,true);pauseClip=false;}
  if(!focus&&!test)pauseClip=true;
  return;
 }
 if(panel!=Home){panelControls();return;}
 if(chapter&&station.intro){
  if(tap(VK_ESCAPE)||tap('Q'))garageEnter();
  else if(tap(VK_RETURN)||tap(VK_SPACE))go();
  else if(tap('M'))music=!music;
  else if(tap('V'))mute=!mute;
  else if(tap('R'))station.sceneTime=0;
  return;
 }
 if(!chapter&&phase==Menu&&!help&&!overview&&tap('B')){startStory();return;}
 if(!help&&!overview&&(phase==Menu||phase==Pause)){
  if(!chapter&&!inTour32&&tap('U')){redCampus=!redCampus;if(phase==Pause)note(redCampus?"era1":"era0");if(!test)savePreferences();return;}
  if(!chapter&&!inTour32&&phase==Menu&&(tap('E')||(phase==Menu&&tap('R')&&pad.live))&&!championship){openClimate();return;}
  if(tap('O')){Pit31::open();return;}
  if(phase==Menu){
   if(tap('I')){panel=Showroom;orbitDrag=false;italia30.clean=false;if(pick==ferrari458)italia30.camera(0,orbitYaw,orbitHeight,orbitRadius);return;}
   if(tap('L')){historyRow=pick;historyColumn=style==2?0:style>=3?style-1:style;browse();return;}
   if(tap('C')){panel=CupPage;return;}
   if(tap('Y')){applyClimate(clockSlot,(skyType+1)%6,season);return;}
  }
 }
 if(!chapter&&tap('N')&&!championship&&!help&&!overview&&phase!=Finish){
  applyClimate(weather==3?2:5,skyType,season);if(phase!=Menu)note(id("weather",weather));return;
 }
 if(tap('J')){guideLine=!guideLine;note(guideLine?"guideOn":"guideOff");}
 if(tap('K')){filmFX=!filmFX;note(filmFX?"filmOn":"filmOff");}
 if(tap('P')){reflections=!reflections;note(reflections?"wetOn":"wetOff");}
 if(tap('G')){ghostOn=!ghostOn;note(ghostOn?"ghostOn":"ghostOff");if(!test)savePreferences();}
 if(tap(VK_F11)&&!test)toggleFull();
 if(tap('M')){music=!music;if(music&&musicGain<.01f)musicGain=.7f;note(music?"t42":"t43");}
 if(tap('V')){mute=!mute;note(mute?"t44":"t79");}
 if(tap(VK_F9)){showLights=!showLights;resetShow();note(showLights?"showOn":"showOff");if(!test)savePreferences();}
 if(tap('F')){assist=!assist;note(assist?"t40":"t41");}
 if(!chapter&&!help&&!onStage33()&&(tap(VK_TAB)||(overview&&tap(VK_ESCAPE)))){overview=!overview;return;}
 if(overview)return;
 if(help){
  if(tap(VK_ESCAPE)||tap('Q')||tap('H')||tap(VK_RETURN)||tap(VK_TAB)){
   help=false;
   if(fromTitle&&!chapter){lobby=true;fromTitle=false;}
  }
  return;
 }
 if(tap('H')){if(phase==Drive||phase==Start){previous=phase;phase=Pause;}help=true;return;}
 if(phase==Menu){
  if(mapInput())return;
  if(tap(VK_F1)){pick=ferrari458;paint=0;garageEnter();return;}
  if(tap(VK_F2)){pick=pick<10?10:0;paint=0;garageEnter();return;}
  int k=(tap(VK_RIGHT)||tap('D'))-(tap(VK_LEFT)||tap('A'));
  int j=(tap(VK_DOWN)||tap('S'))-(tap(VK_UP)||tap('W'));
  if(style==0&&tap('Z'))difficulty=(difficulty+1)%4;
  if(k||j||tap('X')){
   pick=(pick+k+models)%models;style=(style+j+5)%5;
   if(k)paint=0;if(tap('X'))paint=(paint+1)%(championPaint29()?7:6);
   garageEnter();
  }
  if(tap(VK_RETURN))go();if(tap(VK_ESCAPE)||tap('Q'))lobby=true;return;
 }
 if(chapter&&station.ending&&phase==Finish&&station.tail<closingTime){
  if(tap(VK_ESCAPE)||tap('Q'))garageEnter();
  else if(tap(VK_RETURN)||tap(VK_SPACE)){station.tail=closingTime;me.v=0;station.endSpeed=0;me.x=4.61f;}
  return;
 }
 if(phase==Finish&&championship&&mixed29){
  if(tap(VK_RETURN)||tap(VK_ESCAPE)||tap('Q')||tap('R')){garageEnter();panel=CupPage;}return;
 }
 if(phase==Finish&&championship){
  if(tap('Q')||tap(VK_ESCAPE))garageEnter();
  else if(tap(VK_RETURN)){if(cup.running)leagueRace();else garageEnter();}
  return;
 }
 if(phase==Finish||phase==Pause){
  if(championship&&tap('R')&&cupMode29!=speedLimit){garageEnter();panel=CupPage;return;}
  if(tap('Q')||(phase==Finish&&tap(VK_ESCAPE)))garageEnter();
  else if(tap('R')||(phase==Finish&&tap(VK_RETURN)))go();
  else if(tap(VK_ESCAPE)||tap(VK_RETURN))phase=previous;
  return;
 }
 if(tap(VK_ESCAPE)||(!focus&&!test)){previous=phase;phase=Pause;return;}
 if(phase==Drive){
  int keyCount=jetEdges?jetEdges:int(tap(VK_SHIFT))+int(tap(VK_CONTROL));
  gasKit.requests+=keyCount+int(pad.held(XINPUT_GAMEPAD_RIGHT_SHOULDER)&&tap('O'));
 }
 if(tap('C'))cam=isGT(pick)&&!chapter?(cam+1)%4:(min(cam,2)+1)%3;
 if(phase==Drive&&course==14&&style==2&&(tap('Z')||tap('X'))){
  trainTurn(practiceTurn<0?0:practiceTurn+int(tap('X')));return;
 }
 if(!chapter&&tap('Q')&&phase==Drive) {
  maneuver.request(me,(keys['D']||keys[VK_RIGHT])-(keys['A']||keys[VK_LEFT])+pad.turn);
  if(maneuver.turn<=0)note("turnWait");
 }
 if(tap('R')&&phase==Drive){
  maneuver={};gasKit.cancel();coach={};me.arc={};me.thrust=me.padForce=me.bottleForce=me.carryForce=me.burst=0;me.nitro=false;me.jetLevel=0;me.jetZoom=0;
  if(chapter){resumeChase();return;}
  if(course==23&&localS(me.s)>136&&localS(me.s)<809)me.s-=localS(me.s)-105;
  if(course==21&&localS(me.s)>157&&localS(me.s)<579)me.s-=localS(me.s)-134;
  if(auto g=currentGap(me.s))me.s-=localS(me.s)-g->start+7;
  endChain(false);me.carry=me.bankTime=0;bonusTime=me.turbo=me.recovery=0;me.compression=me.kick=me.power=me.stop=me.slide=me.drift=me.steer=0;me.bodyYaw=me.followYaw=me.bodyRate=me.x=me.yaw=me.vx=me.lift=me.dz=me.drift=air=0;me.v=clamp(me.v,0.f,6.f);note("t65");
 }
}
void drawFrame(){
#ifndef CHIJING_RETAIL
 if(Front31::home()){
  if(choice==6)Rally::view25(true);
  else if(choice==0)Front31::hero(italia30,cars[ferrari458].paint);
  else {glViewport(0,0,W,H);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);}
  Front31::title();return;
 }
#endif
#ifdef CHIJING_RETAIL
 if(!chapter&&!sortie&&!eraPage&&!overview&&Game32::surface())return;
#endif
 if(panel==Showroom&&pick==ferrari458&&phase==Menu&&!lobby&&!chapter&&!sortie&&!eraPage&&!Rally::active){italia30.photo(orbitYaw,orbitHeight,orbitRadius);if(!italia30.clean)ui();return;}
 if(Rally::active||(lobby&&choice==6)){Rally::view25(lobby);ui();return;}
 if(lobby&&choice>0&&!overview){glViewport(0,0,W,H);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);ui();return;}
 if(sortie&&mission.theatre()&&mission.reel<=6){Cinema::screen22();return;}
 if(chapter&&(station.intro||(station.ending&&station.tail>=8.25f))){Cinema::screen20();return;}
 int camera=sortie||eraPage?0:archivePlay?angle:cam==3&&(chapter||!isGT(me.id))?2:cam;
 planeZ=road(me.s).p.z+me.level();
 glUseProgram(program);
 glUniform1f(uni("cargo23"),sortie&&mission.part==1?eased((me.s-149)/36)*(1-eased((me.s-747)/46)):0);
 glUniform1i(uni("climate"),raceWeather());glUniform1i(uni("hourId"),activeHour());glUniform1i(uni("cloudId"),activeSky());glUniform1i(uni("seasonId"),activeSeason());lampPositions();paintGlow();
 int glowTint=jetHue[me.jetLevel];
 float glow=phase==Menu?0.f:sat(me.bottleForce*.36f)*(.19f+.49f*me.jetZoom)/255.f;
 glUniform3f(uni("flameLight"),(glowTint>>16)*glow,((glowTint>>8)&255)*glow,(glowTint&255)*glow);
 V dims[6]={},axles[12]={};
 V shadows[12];for(int i=0;i<num;i++){
  for(int end=0;end<2;end++)axles[i*2+end]=wheelContact101(grid[i].id,end);
  auto &shape=fleet[grid[i].id];dims[i]={shape.L,shape.w,.5f*shape.wb};
  auto r=road(grid[i].s);shadows[i*2]=(i&&grid[i].finished)?V{0,0,-800}:grid[i].pos();
  shadows[2*i+1]=r.forward()*cosf(grid[i].yaw)+r.right()*sinf(grid[i].yaw);
 }
 if(sortie)dims[0]=mission.vehicle()==0?V{3.47,1.76,2.7}:mission.vehicle()==1?V{4.08,1.31,2.5}:V{2.76,1.05,1.65};
 glUniform3fv(uni("axles101"),num*2,&axles[0].x);
 glUniform1i(uni("count"),overview?0:num);glUniform3fv(uni("blobs"),num*2,&shadows[0].x);glUniform3fv(uni("footprint"),num,&dims[0].x);
#ifdef CHIJING_RETAIL
 if(onStage33()){
  copy_n(axles,2*num,Venues32::lightFrame.axles);
  Venues32::frame(overview?0:num,shadows,dims,raceWeather(),activeHour(),activeSky(),activeSeason());
  Venues32::progress(me.s);Probe32::update();
 }
 Mirror32::update();
#endif
 if(overview){
  eye={60,-395,567};aim={60,-40,0};if(fieldMap()){eye={466,-477,1056};aim={466,265,44};}
  look(45.f*max(1.f,1.59f*H/W));
  glGetFloatv(GL_PROJECTION_MATRIX,overviewM);ui();return;
 }
 if(eraPage){planeZ=0;glUniform1i(uni("count"),0);if(may22)mayLook22();else rideLook();}
 else if(sortie){Field::camera();}
 else if(parade23.on()){paradeLook23();camera=0;}
 else if(lobby){
  auto r=road(me.s);V p=me.pos();float a=.72f+.28f*sinf(clockT*.22f);
  eye=p+r.right()*(6.56f*sinf(a))-r.forward()*(6.56f*cosf(a))+Z*(1.35f+.29f*sinf(clockT*.3f));
  aim=p+Z*.84f;look(37,.29f);
 }
 else if(panel==Showroom){
  auto r=road(me.s);V p=me.pos();
  V offset=r.right()*(orbitRadius*sinf(orbitYaw))-r.forward()*(orbitRadius*cosf(orbitYaw));
  eye=p+offset+Z*(orbitHeight+(pick==4?.22f:0.f));
  aim=p+Z*(fleet[pick].h*.52f);
  look(35*max(1.f,1.66f*H/W));
 }else if(chapter){
  parallelLook(camera);
 }else if(phase==Menu){
  V p=me.pos();float an=clockT*.176f+.69f;
  eye=p+V{7.12f*sinf(an),-7.12f*cosf(an),1.59f+.26f*sinf(an*.7f)};
  aim=p+Z*(pick==4?.77f:.49f);
  look(38*max(1.f,1.65f*H/W),.302);
 }else{
  V p=me.pos();auto a=road(me.s);
  // 车头旋转过程中用连续三角函数转动镜头，横置时收短相机臂避免穿墙。
  float f=me.followYaw;
  float cameraYaw=f-.405f*sinf(2*f);
  float arcView=0;
  if(camera<2){
   // 追尾机位主要沿行进方向，留出车尾运动的屏幕空间。掉头时恢复原机位。
   float slip=remainderf(f,PI);
   arcView=sat((abs(slip)-.04f)*1.43f)*sat((1.49f-abs(slip))*2.94f);
   arcView*=arcView*(3-2*arcView);
   cameraYaw=mix(cameraYaw,f-slip*.84f,arcView);
  }
  float cs=cosf(cameraYaw),sn=sinf(cameraYaw);
#ifdef CHIJING_RETAIL
  if(!archivePlay&&camera==3&&!backwards()){
   // 与绘车矩阵共用同一套朝向、横坡、压缩和俯仰。仅改变观察位置，不改车辆动力学。
   float sn=sinf(me.yaw),cs=cosf(me.yaw);
   V front=a.forward()*cs+a.right()*sn;
   V side=a.right()*cs-a.forward()*sn;
   float pitch=me.pitch,bank=-me.lean;
   auto world=[&](V t){
    float z=t.z*cosf(me.tilt)+t.y*sinf(me.tilt)+me.compression*.52f;
    float y=t.y*cosf(me.tilt)-t.z*sinf(me.tilt);
    float x=t.x*cosf(bank)+z*sinf(bank);z=z*cosf(bank)-t.x*sinf(bank);
    return p+side*x+front*(y*cosf(pitch)-z*sinf(pitch))+Z*(z*cosf(pitch)+y*sinf(pitch));
   };
   // 座椅与方向盘都按 GT 组内编号定位，不能把全车库编号传给六个座位的表。
   auto seat=seatPoint32(me.id-classicCount);
   eye=world(seat);aim=world(seat+V{.012f,1,-.18f});
   look(72.f+Bind31::cfg.fov+Bind31::motion()*me.jetZoom*4,0,-me.lean*31.f*Bind31::motion(),false,.034);
  }else
#endif
  if(archivePlay&&angle==3){
   float side=me.x>0?-1:1;
   eye=a.pos(me.x+side*4.94f,1.24f+me.level()+me.lift)+a.forward()*3.8f;
   aim=p+Z*.68f;look(42);
  }else if(backwards()){
   eye=road(me.s+3.55f*cs).pos(clamp(me.x+sn*3.55f,-5.9f,5.9f),1.88f+me.level()+me.lift);aim=road(me.s-10*cs).pos(me.x*.67f-10*sn,1.16f+me.level()+me.lift*.86f);
   look(66,0,me.lean*8);
  }else{
  float back=(camera==0?7.75f:camera==1?5.8f:-.87f)+arcView*.34f;
  if(camera<2)back+=me.jetZoom*Bind31::motion()*(.78f+.37f*me.jetZoom);
  float up=(camera==0?3.21f:camera==1?2.04f:1.45f)+arcView*.34f;
  auto behind=road(me.s-back*cs);
  float sideView=sat((abs(sn)-.12f)*1.4f);
  V b=behind.pos(clamp(me.x*.932f-back*sn,-6.12f,6.12f),up+(pick==4?.54f:pick==gt(4)?.2f:0.f)+(camera!=2?.88f*sideView:0));
  float dh=b.z-(a.pos(me.x).z+up);
  float hang=me.lift+me.compression*.64f;

  if(!panes.empty()&&camera==0&&inGap(me.s)){
   // 让追尾机位晚一点跟上腾空，在窗楣下留出余量。
   float z=sat(me.lift/2.3f);
   hang-=.71f*z;
   b=b+a.right()*(z*(me.x<=0?1.14f:-1.14f)*sat(abs(me.x)*.5f));
  }
  eye=b+Z*(hang+me.level()-.26f*dh);
  float ahead=camera==2?17:10+2*sat(abs(me.v)/50);
  if(course>=2&&me.lift>0&&camera<2){
   float soaring=sat(me.lift/6);
   eye=eye+Z*(soaring*.75f);
   ahead+=soaring*6;
  }
  aim=road(me.s+ahead*cs).pos(me.x*.74f,(camera==2?1.1f:.81f)+hang*.85f+me.level());
  if(!chapter&&course==20)aim.z+=floorHeight(me.s+ahead*cs,me.deck)-me.level();
  aim=aim+a.right()*(sn*ahead*(1-.73f*arcView));
  if(camera!=2)aim=aim+(p+Z*.68f-aim)*max(.94f*sideView,.39f*arcView);
  if(!chapter&&course==23&&camera!=2)Field::cut(localS(me.s));
  if(!chapter&&course==21&&camera!=2)Stunt::craneView(localS(me.s),p);
  look((camera==0?57:camera==1?61:67)+Bind31::cfg.fov+(min(abs(me.v),136.f)*.127f+me.burst*5+me.jetZoom*(camera==2?3.5f:6.4f))*Bind31::motion(),0,-me.lean*10.f*Bind31::motion());
  }
 }
 if(onStage33())Game32::stamps();
 else{Stunt::drawStage();if(fieldMap())Field::draw();else if(course==26)lanternFair23();}
 if(eraPage){if(may22)mayDraw22();else rideDraw();develop(may22?.08f:sat(me.v/90));ui();return;}
 Trackside101::stage.draw();
 glUseProgram(0);if(!chapter&&!sortie)banners();glUseProgram(program);if(chapter)cinematicProps();else if(!sortie){ledPanels();drawGantries();fireworksDraw();}
 // 座舱玻璃会写深度。路上车辆和影车都要先于自己的挡风玻璃，车外视角则先保证本车清晰。
 bool glassFirstPerson=camera==3&&isGT(me.id)&&!backwards()&&!parade23.on();
 for(int i=num-1;i>=0;i--){
  if(i==0&&glassFirstPerson)Ghost32::circuit();
  if(i==0&&phase!=Menu&&camera==2&&(!chapter||(!station.ending&&phase!=Start)))continue;
  if(i>0&&grid[i].finished)continue;
  if(!chapter&&course==21&&i&&localS(grid[i].s)>157&&localS(grid[i].s)<579&&abs(localS(grid[i].s)-localS(me.s)-Stunt::offset(localS(me.s)))>42)continue;
  if(i>0&&phase!=Menu&&(grid[i].pos()-eye).len()<3.2f)continue;
  if(sortie)Field::vehicle();else if((grid[i].pos()-eye).len()<220)car(grid[i]);
 }
 if(!glassFirstPerson&&!parade23.on())Ghost32::circuit();
 if(fieldMap())Field::effects();if(chapter)endEffects();else if(!sortie&&!onStage33())plates();if(!sortie&&(!chapter||!station.ending))smoke();if(!chapter)windows();precipitation();develop((parade23.on()?.10f:1.f)*Bind31::motion()*sat((abs(me.v)-38)*.016f+me.burst*.47f));ui();
}
void draw(){
 if(Guide31::guide()){Guide31::manual();return;}
 if(Pit31::show()){
  glViewport(0,0,W,H);glClearColor(.026f,.037f,.05f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
  Pit31::draw();return;
 }
 // 使用独立的显示姿态，绘制结束即还原，绝不回写物理和影车记录。
 RaceFilm::Display clip;
 float heading[6];
 for(int i=0;i<num;i++){heading[i]=grid[i].yaw;grid[i].yaw=grid[i].bodyYaw;}
 drawFrame();
 if(Guide31::paused())Guide31::hold();else Guide31::tips();
 for(int i=0;i<num;i++)grid[i].yaw=heading[i];
 if(Bind31::cfg.overlay&&Bind31::averageMs>0){
  Ink31::begin();Ink31::box(1330,6,248,32,Ink31::dark,.9);
  Ink31::say(to_string(int(1000/Bind31::averageMs+.5))+" FPS     "+Ink31::fmt(Bind31::averageMs,1)+" MS",1559,13,17,Ink31::mint,Ink31::number,1);
  Ink31::end();
 }
}
#include "loop32.h"
#ifdef CHIJING_RETAIL
#include "retail32.h"
const char* Trackside101::Layout::title(bool english){
 const auto& race=Tour32::map33(routeId);
 return english?race.map:race.place;
}
#include "runtime32.h"
#else
#include "rally_test25.h"
#include "boards_test29.h"
#include "garage_test30.h"
#include "pit31_test.h"
#include "pilots22.h"
#include "maypilot22.h"
#include "journey_test.h"
#include "stunt_test.h"
#include "session_test.h"
#include "v7_test.h"
#include "v8_test.h"
#include "v9_test.h"
#include "v10_test.h"
#include "timing_test.h"
#include "coach_test.h"
void nightCheck(){
 auto hit=[](int k){pressed[k]=true;controls();pressed[k]=false;};
 auto shot=[](string tag){draw();grab(tag);int err=glGetError();report<<tag<<" "<<me.s<<" GL "<<err<<endl;if(err)throw runtime_error("night GL");};
 fill_n(keys,256,false);cam=0;paint=0;pick=0;style=0;difficulty=1;weather=0;clockT=0;garageEnter();
 hit('6');hit('N');shot("moon-menu");hit('T');shot("pulse-menu");hit(VK_ESCAPE);
 if(weather!=3||course!=5||panes.size()!=24)throw runtime_error("night settings");
 savePreferences();weather=0;changeTrack(0);loadPreferences();
 if(weather!=3||course!=5)throw runtime_error("night restore");
 hit('C');shot("moon-cup");hit(VK_ESCAPE);
 hit(VK_TAB);shot("pulse-map");hit(VK_TAB);
 ghostOn=false;go();phase=Drive;int count=impacts;
 for(int m:{13,53,72,83,89,95,107,121,133,154,197,230,358,480,537,630,739,956,1028,1294,1395,1510,1622}){
  while(me.s<m&&phase==Drive){step(true);clockT+=dt;}
  shot("pulse"+to_string(m));
  if(m==72||m==107){hit('N');shot("sun"+to_string(m));hit('N');noteTime=0;}
 }
 if(impacts-count!=24)throw runtime_error("24 windows");
 report<<"pulse glass "<<impacts-count<<" pads "<<padHits<<" rings "<<rings<<endl;
 style=1;if(test)filesystem::remove(ghostName(1,pick));go();phase=Drive;
 while(phase==Drive&&elapsed<170)step(true);
 if(!ownTrace||phase!=Finish)throw runtime_error("pulse race");
 garageEnter();hit('N');hit('L');hit(VK_RETURN);
 if(!archivePlay||raceWeather()!=3)throw runtime_error("night replay");
 seekClip(3.25f,true);shot("pulse-replay");hit(VK_ESCAPE);hit(VK_ESCAPE);
 hit('1');hit('N');style=0;go();phase=Drive;
 while(me.s<195&&phase==Drive)step(true);shot("classic-night");
 garageEnter();hit('5');pick=2;style=3;go();phase=Drive;
 keys['W']=true;
 int img=0;
 for(int i=0;i<18000&&phase==Drive;i++){
  float turn=road(me.s+7).curve;
  keys[VK_SPACE]=abs(turn)>.014;keys['D']=turn>.012f&&me.x<2;keys['A']=turn<-.012f&&me.x>-2;
  step();clockT+=dt;
  if(abs(me.drift)>.78f&&me.s>img*289+72&&img<7)shot("drift"+to_string(img++));
 }
 fill_n(keys,256,false);
 if(phase!=Finish||driftPoints<200||img<4)throw runtime_error("night drift");
 report<<"night drift "<<driftPoints<<" combo "<<topCombo<<endl;
 garageEnter();hit('6');hit('C');hit(VK_RETURN);
 for(int n=0;n<3;n++){
  if(course!=nightOrder[n]||raceWeather()!=3||!cup.nocturne||!championship)throw runtime_error("night series");
  for(int t=0;t<35000&&phase!=Finish;t++)step(true);
  if(phase!=Finish)throw runtime_error("night cup");
  cup=Series{};cup.restore();if(!cup.nocturne||cup.completed!=n+1)throw runtime_error("night resume");
  shot("night-end"+to_string(n));hit(VK_RETURN);
 }
 if(championship||saveIssue)throw runtime_error("end night");
 report<<"night checks passed"<<endl;
}
void verify(){
 auto hit=[](int k){pressed[k]=true;controls();pressed[k]=false;};
 auto shot=[](string name){draw();grab(name);report<<name<<" "<<me.s<<" "<<me.v<<" "<<me.lift<<" GL "<<glGetError()<<endl;};
 shot("garage");hit(VK_TAB);shot("map");hit(VK_TAB);hit(VK_RIGHT);hit('X');clockT=9;shot("garage2");hit(VK_LEFT);hit('H');shot("guide");hit('H');hit(VK_RETURN);shot("start");
 hit(VK_ESCAPE);shot("pause");hit(VK_RETURN);
 auto begin=chrono::steady_clock::now();int frames=0;
 float next=0;bool flew=false;
 for(int i=0;i<400*120;i++){
  step(true);clockT+=dt;
  if(phase==Finish)break;
  if(phase!=Drive)continue;
  if(me.s>=next&&next<2685){
   if(next==60||next==0||next==240||next==540||next==900||next==1200||next==2400||next==2520)shot("at"+to_string(int(next)));
   next+=60;
  }
  if(me.lift>3&&!flew){shot("air");flew=true;}
  if(i%47==0&&frames<180){draw();SwapBuffers(dc);frames++;if(frames==180){glFinish();report<<"180 renders and captures in "<<chrono::duration<double>(chrono::steady_clock::now()-begin).count()<<"s"<<endl;}}
 }
 if(!flew||phase!=Finish||lap!=3)throw runtime_error("race simulation");
 shot("finish");float pb=best[0];save();best[0]=0;pick=2;load();if(abs(best[0]-pb)>.002||pick!=0)throw runtime_error("record");
 report<<"record restored "<<best[0]<<endl;hit('Q');hit(VK_DOWN);hit(VK_RETURN);keys['W']=true;for(int j=0;j<120*8;j++)step();hit('C');shot("near");hit('C');shot("hood");hit('C');keys[VK_SHIFT]=true;keys['A']=true;for(int j=0;j<32;j++)step();shot("nitro");keys[VK_SHIFT]=false;keys[VK_SPACE]=true;for(int j=0;j<30;j++)step();if(tracks.empty())throw runtime_error("drift");shot("slide");hit('R');hit(VK_ESCAPE);hit('R');
 if(phase!=Start||style!=1||elapsed!=0)throw runtime_error("restart failed");
 hit(VK_ESCAPE);hit('Q');hit(VK_DOWN);hit(VK_RETURN);
 if(style!=2||num!=1)throw runtime_error("practice");
 for(int i=0;i<120*175;i++)step(true);
 if(lap<3||phase!=Drive)throw runtime_error("practice lap");
 report<<"practice lap "<<lap<<" verified"<<endl;
 fill_n(keys,256,false);
 style=3;garageEnter();shot("drift-menu");go();phase=Drive;keys['W']=true;
 bool seen=false;
 for(int i=0;i<18000&&phase==Drive;i++){
  float c=road(me.s+4).curve;keys['D']=c>.01f&&me.x<1;keys['A']=c<-.01f&&me.x>-1;
  keys[VK_SPACE]=abs(c)>.014;step();if(chain>44&&!seen){shot("points");seen=true;}
 }
 if(!seen||phase!=Finish||driftPoints<50)throw runtime_error("drift race");
 shot("drift-finish");fill_n(keys,256,false);
 report<<"drift "<<driftPoints<<" combo "<<topCombo<<endl;
 style=4;go();phase=Drive;
 for(int i=0;i<4000&&phase==Drive;i++)step();
 if(!failed||stage)throw runtime_error("timeout");shot("timeout");go();phase=Drive;
 me.s=gates[0]+1;step();float left=remaining;me.s-=10;step();me.s+=10;step();
 if(remaining>left||stage!=1)throw runtime_error("duplicate gate");
 go();phase=Drive;bool gate=false;
 for(int i=0;i<15000&&phase==Drive;i++){
  step(true);if(stage==1&&!gate){shot("gate");gate=true;}
 }
 if(failed||stage!=5||phase!=Finish)throw runtime_error("rush race");shot("rush-finish");
 report<<"timed pass "<<elapsed<<" s"<<endl;
 style=1;go();phase=Drive;for(int i=0;i<15000&&phase==Drive;i++)step(true);
 if(phase!=Finish)throw runtime_error("hot lap");
 go();if(ghostTime<=0||ghost.size()<100)throw runtime_error("replay load");
 phase=Drive;for(int i=0;i<900;i++)step(true);me.s-=11;shot("ghost");keys['B']=true;shot("lookback");keys['B']=false;
 report<<"ghost "<<ghost.size()<<" poses"<<endl;
 style=0;for(int i=0;i<4;i++){
  pick=i;paint=0;garageEnter();clockT=0;shot("body"+to_string(i));
  clockT=10.7;shot("face"+to_string(i));
 }
 style=2;garageEnter();go();phase=Drive;me.s=7;me.v=20;cam=0;shot("asphalt");
 me.s=1780;me.v=33;shot("school");
 style=1;pick=0;garageEnter();hit('2');shot("fly-garage");hit(VK_TAB);shot("fly-map");hit(VK_TAB);
 if(!flying||N!=1036)throw runtime_error("switch");
 for(int k=0;k<4;k++){
  pick=k;go();phase=Drive;
  int before=impacts,hops=0,at=0;
  int marks[]={50,74,82,86,90,96,102,112,121,137,150,179,420,521,537,615,770};
  for(int i=0;i<12000&&phase==Drive;i++){
   bool up=me.lift>0;step(true);if(!up&&me.lift>0)hops++;
   if(!k&&at<17&&me.s>=marks[at]){shot("fly"+to_string(marks[at]));at++;}
  }
  if(phase!=Finish||hops!=4||impacts-before!=12)throw runtime_error("gap/windows");
  float t=elapsed;go();if(!ownTrace||ghostTime>t+.001)throw runtime_error("fly PB");
  report<<"car "<<k<<" 12 panes 4 hops lap "<<t<<" replay "<<ghostTime<<endl;
 }
 pick=0;style=0;go();phase=Drive;
 for(int i=0;i<24000&&phase!=Finish;i++)step(true);
 if(phase!=Finish||lap!=3)throw runtime_error("sky race");
 go();if(!ownTrace||!ghostTime)throw runtime_error("race ghost");
 style=4;go();phase=Drive;for(int i=0;i<11000&&phase==Drive;i++)step(true);
 if(failed||stage!=5)throw runtime_error("timed fly");report<<"sky rush "<<elapsed<<endl;
 garageEnter();hit('1');if(flying||N!=2685)throw runtime_error("restore");
 hit('P');shot("dry");hit('P');
 if(glGetError())throw runtime_error("draw failure");
 verifyLeague();
 style=1;paint=0;pick=0;guideLine=false;weather=0;clockT=0;
 hit('T');hit(VK_DOWN);hit(VK_DOWN);shot("tracks");
 if(panel!=Courses||cursorTrack!=2)throw runtime_error("selector");
 hit(VK_RETURN);shot("rush-garage");hit('C');shot("flight-cup");hit(VK_RETURN);
 for(int r=2;r<5;r++){
  if(course!=r||!championship||!cup.extreme||phase!=Start)throw runtime_error("flight cup");
  shot(pathKey()+"start");
  hit(VK_TAB);shot(pathKey()+"overview");hit(VK_TAB);
  int n=0;int span=course==2?273:course==3?1598:160;
  for(int i=0;i<40000&&phase!=Finish;i++){
   step(true);clockT+=dt;
   if(phase!=Drive)continue;
   if(n==0&&me.s>=zones[0].s-30){shot(pathKey()+"pad");n++;}
   if(n==1&&me.s>=span+1){shot(pathKey()+"jump");n++;}
   if(n==2&&me.s>=span+(r==2?27:r==3?49:7)){shot(pathKey()+"hoop");n++;}
   if(n==3&&me.s>=span+(r==2?46:r==3?97:23)){shot(pathKey()+"air");n++;}
   if(n==4&&me.s>=span+254){shot(pathKey()+"bend");n++;}
  }
  report<<pathKey()<<" lap "<<lastLap<<" pads "<<padHits<<" rings "<<rings<<endl;
  if(!rings||!padHits||phase!=Finish||cup.completed!=r-1||n!=5)throw runtime_error("flight race");
  cup=Series{};cup.restore();if(!cup.extreme)throw runtime_error("flight resume");
  shot(pathKey()+"end");hit(VK_RETURN);
 }
 if(championship||phase!=Menu)throw runtime_error("cup done");
 hit('L');hit('T');hit(VK_UP);hit(VK_RETURN);
 if(panel!=History||course!=3)throw runtime_error("map to history");
 hit(VK_ESCAPE);hit('T');shot("express");hit(VK_ESCAPE);
 weather=0;style=1;go();phase=Drive;me.s=1650;me.v=60;step(true);hit('R');
 if(inGap(me.s)||me.lift>0||me.s<1589||me.s>1593)throw runtime_error("return to road");
 hit(VK_ESCAPE);hit('Q');hit('5');hit('T');shot("hairpins");hit(VK_ESCAPE);
 savePreferences();changeTrack(0);loadPreferences();
 if(course!=4||saveIssue||glGetError())throw runtime_error("course save");
 hit('3');style=0;pick=0;difficulty=1;weather=0;paint=0;ghostOn=true;
 garageEnter();shot("first");go();phase=Drive;
 for(int m:{65,91,120,146,300,371,732}){while(me.s<m&&phase==Drive)step(true);shot("pack"+to_string(m));}
 garageEnter();hit('4');style=1;go();phase=Drive;ghostOn=false;
 for(int m:{1580,1602,1644,1680,1714,1739,1745}){while(me.s<m&&phase==Drive)step(true);shot("bridge"+to_string(m));}
 garageEnter();hit('5');style=3;weather=2;paint=3;pick=2;go();phase=Drive;keys['W']=true;
 int mark=0;for(int k=0;k<16000&&phase==Drive;k++){
  float c=road(me.s+4).curve;
  keys['D']=c>.01f&&me.x<1;keys['A']=c<-.01f&&me.x>-1;keys[VK_SPACE]=abs(c)>.014;
  step();clockT+=dt;
  if(abs(me.drift)>.54f&&me.s>100+240*mark&&mark<7){shot("slalom"+to_string(mark++));}
 }
 if(phase!=Finish||driftPoints<100||glGetError())throw runtime_error("slalom");
 shot("slalom-total");nightCheck();report<<"all checks passed"<<endl;
}
#include "story_test.h"
int WINAPI WinMain(HINSTANCE,HINSTANCE,LPSTR cmd,int){
 wchar_t module[32768];GetModuleFileNameW(nullptr,module,32768);
 filesystem::current_path(filesystem::path(module).parent_path());

 baking=string(cmd).find("--probes")!=string::npos;
 if(baking)redCampus=string(cmd).find("--red")!=string::npos;
 recordDemo=string(cmd).find("--pace")!=string::npos;
 bool garage30=string(cmd).find("--garage-test")!=string::npos;
 if(garage30)sandbox29="458-"+to_string(GetCurrentProcessId())+"-";
 bool boards29=string(cmd).find("--boards-test")!=string::npos;
 if(boards29)sandbox29="board29-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64())+"-";
 bool pit31=string(cmd).find("--pit-test")!=string::npos;
 if(pit31)sandbox29="pit31-"+to_string(GetCurrentProcessId())+"-";
 test=pit31||garage30||boards29||string(cmd).find("--rally-test")!=string::npos||baking||recordDemo||string(cmd).find("--journey-test")!=string::npos||string(cmd).find("--stunt-test")!=string::npos||string(cmd).find("--story-test")!=string::npos||string(cmd).find("--coach-test")!=string::npos||string(cmd).find("--timing")!=string::npos||string(cmd).find("--v10")!=string::npos||string(cmd).find("--v9")!=string::npos||string(cmd).find("--v8")!=string::npos||string(cmd).find("--v7")!=string::npos||string(cmd).find("--night")!=string::npos||string(cmd).find("--legacy-check")!=string::npos||string(cmd).find("--verify")!=string::npos;
 thread audio;
 int result=0;
 try{

  if(string(cmd).find("--check-data")!=string::npos){test=true;Guard31::init();Guard31::verifyAll();return 0;}
  Storage31::start(test,string(cmd).find("--import-legacy")!=string::npos);
  Guard31::init();
  bool firstRun=!test&&!Storage31::hasSettings();
  if(!test)Bind31::load();
  window();Ink31::init();
  if(!test)Ink31::startup(.12f,"正在载入   /   渲染系统");
  prepare();
  if(!test)Ink31::startup(.43f,"正在载入   /   赛道");
  int initialTrack=firstRun?15:0;
  if(!test&&!firstRun){
   ifstream f(Storage31::readPath("settings.txt"));string v;double t;int index;
   if(f>>v&&v=="GP04"){for(int i=0;i<6;i++)f>>t;if(f>>index&&index>=0&&index<slotCount)initialTrack=decodeTrack(index);}
  }
  switchWorld(initialTrack);
  if(firstRun){redCampus=true;applyClimate(5,0,2);pick=16;}
  if(recordDemo){
   style=1;
   for(int t=string(cmd).find("--bolt")!=string::npos?18:string(cmd).find("--underpass")!=string::npos?15:string(cmd).find("--hairpins")!=string::npos?14:string(cmd).find("--tenth")!=string::npos?12:string(cmd).find("--new")!=string::npos?9:0;t<circuits;t++){
    if(t)switchWorld(t);
    for(pick=0;pick<models;pick++){
     go();phase=Drive;for(int j=0;j<24000&&phase==Drive;j++)step(true);
     if(phase!=Finish||!ownTrace)throw runtime_error("pace capture");
     report<<t<<" car "<<pick<<" pace "<<elapsed<<endl;
    }
   }
   return 0;
  }
  if(baking){for(int t=string(cmd).find("--bolt")!=string::npos?18:string(cmd).find("--underpass")!=string::npos?15:string(cmd).find("--hairpins")!=string::npos?14:string(cmd).find("--tenth")!=string::npos?12:string(cmd).find("--new")!=string::npos?9:0;t<circuits;t++){if(t)switchWorld(t);captureProbes();}return 0;}
  if(!test)Ink31::startup(.76f,"正在载入   /   车库");
  loadArt();loadFleet();Stunt::freighter.init();signs=tex(0,4096,2944,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,readFile<char>("signs.bin").data(),true);
 Guard31::anisotropy(8.f);
  if(test&&string(cmd).find("--legacy-check")!=string::npos){
   // 只读取现场存档，测试写入仍然在 src 下。
   inspectLegacy29=true;test=false;load();pick=0;style=1;garageEnter();test=true;
   if(!ownTrace||ghostTime<10)throw runtime_error("legacy import");
   test=false;
   for(int m=0;m<6;m++){
    if(course!=m){switchWorld(m);load();}
    browse();draw();grab(m?"personal"+to_string(m):"personal");
    for(int v=0;v<models;v++)for(int e=0;e<4;e++)if(book[v].trace[e]>0){
     ghostTime=0;if(!readTrace(category[e],v))throw runtime_error("legacy replay");
     report<<"imported "<<m<<" "<<v<<" "<<e<<" "<<ghostTime<<endl;
    }
   }
   switchWorld(false);load();pick=0;style=1;garageEnter();test=true;
   report<<"legacy record "<<best[0]<<" time trial "<<ghostTime<<" poses "<<ghost.size()<<endl;
   draw();grab("import");
   phase=Drive;me=Driver{};me.color=cars[0].paint;
   keys['W']=true;
   for(int i=0;i<900;i++)step();
   draw();grab("legacy");report<<"live "<<me.s<<" ghost "<<replay().s<<" GL "<<glGetError()<<endl;
   return 0;
  }
  if(!test){loadPreferences(true);reloadBoards29(false);keepsake24.load();tale.loadBest(); }garageEnter();lobby=!test;report<<"data loaded, ready"<<endl;
  if(test){filesystem::create_directories("src");if(pit31)pit31Test();else if(garage30)garageTest30();else if(boards29)boardsTest29();else if(string(cmd).find("--rally-test")!=string::npos)rallyTest25();else if(string(cmd).find("--journey-test")!=string::npos)journeyTest();else if(string(cmd).find("--stunt-test")!=string::npos)stuntTest();else if(string(cmd).find("--story-test")!=string::npos)storyTest();else if(string(cmd).find("--coach-test")!=string::npos)coachTest();else if(string(cmd).find("--timing")!=string::npos)timingTest();else if(string(cmd).find("--v10")!=string::npos)velocityTest();else if(string(cmd).find("--v9")!=string::npos)renewalTest();else if(string(cmd).find("--v8")!=string::npos)campusTest();else if(string(cmd).find("--v7")!=string::npos)overdriveTest();else if(string(cmd).find("--night")!=string::npos)nightCheck();else verify();return 0;}
  Ink31::startup(.94f,"正在载入   /   车手档案");
  loadSalutes();pad.setup();audio=thread(engine);nativeLoop32();
  if(sortie||eraPage)home21();if(archivePlay||chapter)garageEnter();save();savePreferences();Bind31::save();
 }catch(exception&e){report<<e.what()<<endl;result=1;if(!test)Guard31::showError(hwnd,e);}
 playing=false;if(audio.joinable())audio.join();return result;
}

#endif
