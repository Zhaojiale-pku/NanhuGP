#include "input.h"
extern int angle;
struct Spec{int paint;float accel,grip,top,rpm;};
constexpr Spec roadV8Spec{0xf2100a,15.2f,20.1f,320.f/3.6f,9000};
Spec cars[]={
 {0xe42319,11.9f,17.4f,64,8800},{0x1250bf,13.1f,16.8f,66,8100},{0xeee9df,10.8f,19.1f,58,7900},{0xfbb41d,12.4f,16.2f,70,7400},
 {0x3c3937,10.2f,16.1f,52,4200},{0x87c8d6,10.9f,17.6f,55,5200},
 {0x145d40,12.1f,20.1f,56,6900},{0xe99343,13.4f,18.3f,72,6900},
 {0xd71517,14.1f,17.1f,78,7800},{0xb9c7d6,14.7f,18.4f,82,8200},
 {0xb4bbc2,11.8f,17.8f,61,6600},{0x135a47,11.7f,18.1f,63,5900},{0x234674,12.8f,16.6f,65,6500},
 {0xf77c16,13.1f,18.6f,70,7800},{0xf4d544,13.9f,17.7f,75,7500},{0xe9e8da,14.4f,20.3f,64,8000},
 {0xea5914,15.1f,20.6f,85,9000},{0xc0152a,13.7f,19.9f,73,8000},{0x1040b5,14.2f,20.8f,67,7900},{0x1970b9,15.8f,17.4f,91,6600},
 roadV8Spec,
 // 新车追加，旧车记录沿用原编号。
 {0xe23a23,13.7f,19.2f,70,8500},{0x254b87,15.6f,17.8f,77,7600},{0x187960,13.4f,21.f,64,8400},
 {0xffaa13,14.2f,18.5f,86,9000},{0xdce1d9,14.5f,19.7f,67,7300},{0x16b4bd,14.7f,20.4f,81,9300},
 // 两台高原拉力车共用竞技的轮胎、氮气和漂移机制，保留短轴车的响应。
 {0xe9ecdf,14.9f,20.9f,65,7600},{0xe8e9e1,15.2f,20.2f,69,7900},
 // 三菱、斯巴鲁、奥迪和蓝旗亚按相同的街机动力尺度追加，原有车型和极速设置不变。
 {0xe42625,15.7f,21.1f,70,7800},{0x1244bc,15.4f,21.5f,69,7900},{0xf9f8ee,16.6f,19.9f,74,8300},
 {0xf3f4f1,15.6f,21.3f,68,8000},
#ifndef NANHU_COMMUNITY
 roadV8Spec,
#endif
};
static_assert(sizeof(cars)/sizeof(Spec)==models);
int paints[]={0xf0e8d9,0x161c2b,0x56c3ad,0xd72333,0x734bbb,0xe6ac38,0xa4d7ef,0xc36728,0x09665a,0xe76186};
enum Phase{Menu,Start,Drive,Pause,Finish};
Phase phase=Menu,previous;
struct Parade23{
 float left=0;bool end=false;
 bool on()const{return left>0&&phase==(end?Finish:Start)&&!chapter&&!sortie&&!eraPage;}
} parade23;
// 在尾板末端匹配位移和离板垂速。仅脱离飞机的最后一段作抛体运动。
float fall24(float s){
 const float exit=6.2665f,tEnd=22/21.5f;
 float initial=(exit-.5f*9.81f*tEnd*tEnd)/tEnd;
 if(s>=787){
  float t=(s-787)/21.5f;
  return max(0.f,exit-initial*t-.5f*9.81f*t*t);
 }
 float q=sat((s-640)/140);
 if(s<=756)return 44-35.9f*q*q*(2-q);
 const float k=116.f/140,z=44-35.9f*k*k*(2-k),d=-35.9f*k*(4-3*k)/140;
 float u=sat((s-756)/31);
 return mix(z,exit,u*u*(3-2*u))+u*(1-u)*31*((1-u)*d+u*initial/21.5f);
}
float bayDrop23(float s){
 float q=sat((s-640)/140);
 return 44-35.9f*q*q*(2-q);
}
int pick=0,style=0,cam=0,paint=0,rankNow=1,lap=1,gear=1;
int num=6,laps=3;
float lapLog[3]={};
float best[models]={},elapsed=0,lastLine=0,countdown=0,lastLap=0,flash=0,jumpDist=0,boost=1,air=0,wall=0,rev=0,off=0;
struct Mark{float s,x,t,yaw,slip;};
vector<Mark> tracks;
bool newBest=false,music=true,mute=false,assist=true;
int difficulty=1,stage=0,combo=1,topCombo=1;
float remaining=18,driftPoints=0,chain=0,linkTime=0,sectorTime=0,split=0,slipstream=0,sectionFlash=0;
float driftBest[models]={},rushBest[models]={};
bool failed=false,banked=false;
struct Break{float time=-2,x=0,v=0;};
Break smashed[24];int impacts=0;
void endChain(bool valid){
 if(valid&&chain>0){
  driftPoints+=chain;banked=true;sectionFlash=.94f;
 }
 combo=1;chain=0;linkTime=0;
}
int rings=0,padHits=0;
float bonusTime=0;
bool ringBonus=false;
void clearTrial(){
 rings=padHits=0;bonusTime=0;
 remaining=course>=23?30:course==22?28:course>=19?26:course==18?23:course>=15?17:course==14?23:course==13?22:course>=9?14:course==6?18:course>=7?15:course==5?14:flying?11:course==4?17:course==3?15:course==2?19:21;driftPoints=chain=linkTime=sectorTime=split=slipstream=sectionFlash=0;
 stage=0;combo=topCombo=1;failed=banked=false;
}
#include "drift_arc.h"
float eased(float v){v=sat(v);return v*v*(3-2*v);}
int floorAt(float velocity){return abs(velocity)*3.6f>=245?2:abs(velocity)*3.6f>=160?1:0;}
float floorHeight(float s,int floor){
 if(course!=20||!floor)return 0;
 float t=localS(s);
 return 6.6f*floor*eased((t-218)/113)*eased((540-t)/120);
}
struct Driver{
 int deck=0;
 float level()const{return floorHeight(s,deck);}
 DriftArc arc;
 float peak=0;
 float s=0,x=0,v=0,vx=0,yaw=0,lift=0,dz=0,pitch=0,lean=0,spin=0,steer=0,brake=0,gas=0,drift=0,finished=0;
 int id=0,color=0;
 float power=0,stop=0,burst=0,slide=0,compression=0,kick=0,tilt=0;
 float bodyYaw=0,bodyRate=0,followYaw=0;
 float jetZoom=0;
 int jetLevel=0;
 float thrust=0,tyreSlip=0,padForce=0,bottleForce=0,carryForce=0;

 float carry=0,bankTime=0,lastLaunch=-999;
 float turbo=0,lastPad=-999,lastRing=-999,recovery=0;
 bool nitro=false,locked=false;
 V pos()const{return road(s).pos(x,lift+level());}
};
constexpr float radius[]={
 .319f,.327f,.3f,.328f,.393f,.319f,
 .255f,.316f,.335f,.333f,.337f,.337f,.336f,.327f,.334f,.315f,.332f,.312f,.317f,.351f,.34f,.323f,.352f,.311f,.348f,.374f,.357f,.327f,.326f,.325f,.323f,.325f,.314f,
#ifndef NANHU_COMMUNITY
 .34f,
#endif
};
static_assert(size(radius)==models);
// 只更新显示姿态。车辆和影车在同一 120 Hz 时间轴上计算连续角速度。
void advanceBody(Driver& a){
 // 轮胎响应和车身横摆解耦，回正与换向连续。保留 Q 掉头的半圈动作。
 float delta=a.yaw-a.bodyYaw;
 bool rotate=abs(remainderf(a.yaw,PI))>.83f||abs(remainderf(a.bodyYaw,PI))>.83f;
 float omega=rotate?24.f:13.4f;
 float torque=omega*omega*delta-1.94f*omega*a.bodyRate;
 float accel=rotate?69.f:17.5f,limit=rotate?5.8f:1.92f;
 a.bodyRate+=clamp(torque,-accel,accel)*dt;
 float bound=max(limit,abs(a.bodyRate)-accel*dt);
 a.bodyRate=clamp(a.bodyRate,-bound,bound);
 a.bodyYaw+=a.bodyRate*dt;
 a.followYaw=mix(a.followYaw,a.bodyYaw,1-expf(-dt*11.5f));
}
Driver grid[6];Driver &me=grid[0];
#include "show_state.h"
#include "ghost.h"
#include "league.h"
#include "race_speed.h"
#include "course_records.h"
#include "drive10.h"
#include "corners.h"
int practiceTurn=-1;
float practiceSplit=0;
string saveName(){return slot()+"record.txt";}
void save(){
 if(chapter||sortie||inspectLegacy29)return;
 ifstream chk("data/route.bin");if(!chk)return;
 ostringstream f;f.precision(9);f<<"GP11 "<<models<<" ";for(float b:best)f<<b<<" ";f<<pick<<" "<<paint<<" "<<music<<" "<<mute<<" "<<assist<<" "<<cam<<" "<<style<<" "<<difficulty<<endl;
 for(float b:driftBest)f<<b<<" ";for(float b:rushBest)f<<b<<" ";f<<endl;
 writeAtomic(saveName(),f.str());
}
void mergePriorCourse(){
 if(!merged(routeId))return;
 ifstream f(Storage31::readPath(recordPath29("air-"+recordKey(routeId)+"record.txt")));string tag;int n;
 if(!(f>>tag>>n)||tag!="GP11"||n<1||n>models)return;
 float v;
 for(int i=0;i<n;i++)if(f>>v&&v>0&&(!best[i]||best[i]>v))best[i]=v;
 for(int j=0;j<8;j++)if(!(f>>v))return;
 for(int i=0;i<n;i++)if(f>>v)driftBest[i]=max(driftBest[i],v);
 for(int i=0;i<n;i++)if(f>>v&&v>0&&(!rushBest[i]||rushBest[i]>v))rushBest[i]=v;
}
void mergePersonal(){
 mergePriorCourse();
 // 断电可能发生在轨迹提交后、文字表提交前。只用本图本档完整竞速轨迹补齐对应车的圈速。
 if(!Storage31::active||inspectLegacy29)return;
 for(int model=0;model<playable31;model++)for(bool alt:{false,true}){
  if(alt&&!merged(routeId))continue;
  auto p=Storage31::readPath(ghostName(0,model,alt));if(p.empty())continue;
  auto t=previewClip35(p,N);
  if(t>0&&(!best[model]||best[model]>t))best[model]=t;
 }
}
void load(){
 fill_n(best,models,0);fill_n(driftBest,models,0);fill_n(rushBest,models,0);
 ifstream f(Storage31::readPath(saveName()));string version;if(!(f>>version)){mergePersonal();return;}
 // 第十版每组固定十项。新格式单独保存车数，扩充车库不移动原车型成绩。
 int count=10;
 if(version=="GP11"){if(!(f>>count)||count<1||count>models)return;}
 else if(version!="GP07"){count=4;f.seekg(0);}
 for(int j=0;j<count;j++)f>>best[j];f>>pick>>paint>>music>>mute>>assist>>cam>>style;
 pick=clamp(pick,0,playable31-1);paint=clamp(paint,0,retail31?10:6);cam=clamp(cam,0,retail31?3:2);style=clamp(style,0,4);f>>difficulty;difficulty=clamp(difficulty,0,3);for(int j=0;j<count;j++)f>>driftBest[j];for(int j=0;j<count;j++)f>>rushBest[j];
 mergePersonal();
}
#include "dispatch21.h"
#include "balance31.h"
#include "rivals29.h"
#ifdef CHIJING_RETAIL
#include "sideslip32.h"
#endif
void resetGrid(){
 runMode29=speedLimit;mixed29=false;
#ifdef CHIJING_RETAIL
 Slide32::reset();
#endif
 resetShow();
 for(auto&b:smashed)b=Break{};
 if(chapter){station.reset();railTime=0;}
 maneuver={};gasKit={};coach={};practiceTurn=-1;practiceSplit=0;
 perfectStart=primed=gasHeld=false;launch=0;fill_n(lapLog,3,0);segment=0;checkpointTTL=0;clearTrial();rev=0;tracks.clear();elapsed=lastLine=lastLap=air=jumpDist=flash=wall=off=0;boost=1;lap=gear=1;countdown=3.35;newBest=false;
 num=style==0?6:1;laps=championship?roundLaps[min(cup.completed,2)]:style==0?3:1;rankNow=num;
 auto entries=field29();
 for(int i=0;i<6;i++){
  auto&a=grid[i];a=Driver{};a.id=entries[i];rivals29[i].reset(i);
  a.color=i==0?(paint?paints[paint-1]:cars[pick].paint):(i>=4?paints[i-3]:cars[a.id].paint);
  a.s=num==1?0:-(5-i)*7.f;a.x=num==1?0:((i%2)?2.36:-2.36);
  a.pitch=atanf(road(a.s).slope);a.lean=road(a.s).bank;
 }
 if(chapter){ghostTime=0;ghost.clear();attempt.clear();failed=false;me.id=16;me.color=0xf1f1ef;me.v=300.f/3.6f;me.x=1.75f;me.power=1;gear=6;}else if(sortie){ghostTime=0;ghost.clear();attempt.clear();failed=false;boost=2;}else startTrace();
}
// 单弯练习与正式成绩分离。退出或整场重开后恢复普通自由练习。
void trainTurn(int index){
 if(style!=2||course!=14||hairpins.empty())return;
 resetGrid();practiceTurn=index%hairpins.size();phase=Drive;
 auto &b=hairpins[practiceTurn];
 me.s=b.start-57;me.x=-2.35f*b.side;me.v=39;me.power=1;
 me.pitch=atanf(road(me.s).slope);me.lean=road(me.s).bank;
 ghostTime=0;ghost.clear();attempt.clear();
}
float safeSpeed(float s,float grip,int direction=1){
 float v=10000;for(int k=0;k<124;k+=4){
  float curve=fabsf(road(s+direction*k).curve);
  float target=grip/max(.00001f,curve)+2*13.2f*max(0,k-9);
  v=min(v,sqrtf(target));
 }return v;
}
void physics(int idx,bool bot){
 auto &a=grid[idx];auto spec=courseSpec31(a.id);
 int rig=sortie?mission.vehicle():-1;
 Soil22 soil(sortie?mission.part:0,a.s,a.x,rig);
 if(sortie){
  spec.accel=rig==0?9.8f:rig==1?12.4f:14.3f;
  spec.grip=(rig==0?29.4f:rig==1?26.7f:27.4f)*soil.hold;
  spec.top=rig==0?31.f:rig==1?44.f:54.f;
  if(mission.part==1&&a.s<810)spec.top=47;
  mission.soil=soil.wet;mission.trackHold=soil.rut;
 }
 if(chapter){spec.accel=21.5f;spec.top=106;spec.grip=24;}
 auto r=road(a.s);float old=a.s;
 float steer=0,throttle=0,brk=0;
 bool drift=false;
 int dir=bot?1:maneuver.sign;
 float forward=a.v*dir;
 Corner bendInfo(a.s,dir);
 bool approaching=!bot&&course==14&&bendInfo.turn;
 bool technical=!bot&&bendInfo.turn&&bendInfo.toStart<=68;
 if(!approaching)a.tyreSlip=0;
 float gripPace=bendInfo.target(spec.grip);
 float pedal=0,scrub=0,brakeHelp=0;
 float rivalSpray=0;
 if(idx){
  rivalSpray=rivals29[idx].drive(idx,a,spec,r,steer,throttle,brk,drift);
 }else if(bot){
  // 影车录制和试车仍按原先的驾驶输入运行。
  float limit=safeSpeed(a.s,spec.grip*.93f);
  float target=sin(a.s*.014f+idx*2.27f)*2.35f;
  if(course>=2)for(auto&z:zones){float d=upcoming(a.s,z.s);if(d<55)target=mix(target,z.x,sat((55-d)/23));}
  if(sortie){
   if(mission.part==1&&a.s<829)target=0;
   for(auto& h:mission.risks){
    float d=mission.meter(h)-a.s;
    if(h.spent||d<0||d>118)continue;
    target=mix(target,h.lane>0?-2.93f:2.93f,sat((118-d)/44));break;
   }
  }
  for(int j=0;j<num;j++)if(j!=idx&&!grid[j].finished){
   auto&b=grid[j];float gap=localS(b.s-a.s);
   if(gap<24&&abs(a.x-b.x)<2.65f)target=b.x>0?-3.2f:3.2f;
  }
  throttle=sat((limit-a.v)*.64f+.61f);brk=sat((a.v-limit)*.94f);
  steer=clamp((target-a.x)*.27f-a.vx*.15f,-1.f,1.f);
 }else{
  throttle=keys['W']||keys[VK_UP]?1.f:pad.gas;brk=keys['S']||keys[VK_DOWN]?1.f:pad.brake;
  bool hand=keys[VK_SPACE]||pad.held(XINPUT_GAMEPAD_A);
  drift=hand&&forward>9;
  steer=(keys['D']||keys[VK_RIGHT])-(keys['A']||keys[VK_LEFT]);
  if(!steer)steer=pad.turn;
  bool comboTurn=hand&&brk>.65f&&abs(steer)>.45f&&forward< -2;
  if(comboTurn&&!maneuver.latch)maneuver.request(a,steer);
  maneuver.latch=comboTurn;
  pedal=brk;
  a.arc.advance(steer,throttle,pedal,hand,forward>9&&a.lift<.045f&&maneuver.turn<=0,forward>9&&a.lift>=.045f);
  drift|=a.arc.active;
  if(approaching&&forward>9&&a.lift<=.045f){
   // 直路先按剩余制动距离规划。起跳时不刹车，落地后重新估算。
   float d=bendInfo.toStart;
   float ease=sat((bendInfo.untilExit-2)*.12f);
   // 车尾滑动后，辅助只在明显超出可控范围时制动。
   float reserve=gripPace*(1.f+1.12f*a.arc.weight);
   float plan=sqrtf(reserve*reserve+78.f*max(0.f,d-7.f));
   if(assist){
    brakeHelp=sat((forward-plan+.7f)*.31f)*ease;
    throttle*=1-brakeHelp;
    brk=max(brk,brakeHelp);
   }
   // 同踩油门和制动时优先重刹，松开制动后再恢复驱动。
   if(pedal>0){
    throttle*=1-pedal;
    if(keys['W']||keys[VK_UP]||pad.gas>.6f)
     brk=max(brakeHelp,pedal*sat((forward-gripPace*1.21f+1.f)*.35f));
   }
   if(d<30&&steer*bendInfo.side>.2f){
    // 手刹锁止后侧滑消耗动能，弯中允许持续给油，松手回正重新接上加速。
    scrub=sat((30.f-d)*.1f)*ease*sat(steer*bendInfo.side*2)*(drift?1.f:.87f);
   }
  }
  if(!technical&&drift&&assist&&a.lift<=.045f){
   float intent=sat(steer*dir*road(a.s+dir*clamp(forward*.25f,6.f,19.f)).curve*114.f);
   float target=safeSpeed(a.s,spec.grip*(1.78f+.65f*intent*a.arc.weight),dir);
   float slow=sat((forward-target)*.12f);
   throttle*=1-(.89f-.26f*intent)*slow;brk=max(brk,slow*(.83f-.26f*intent));
  }
  if(!technical&&assist&&forward>9&&!drift&&!a.nitro&&a.turbo<.52f&&a.lift<.045f){
   float slow=sat((forward-safeSpeed(a.s,spec.grip*.965f,dir)+.25f)*.33f);
   throttle*=1-slow;brk=max(brk,slow*.82f);
  }
 }

 bool held=!bot&&(keys[VK_SHIFT]||keys[VK_CONTROL]||pad.held(XINPUT_GAMEPAD_RIGHT_SHOULDER));
 bool turning=!bot&&maneuver.turn>0;
 float spray=0;
 if(!bot)spray=gasKit.update(a,held,!turning&&forward>=-.05f&&!(keys['S']||keys[VK_DOWN]||pad.brake>.55f),forward);
 if(idx)spray=rivalSpray;
 // 滤掉数字输入的速度阶跃，刹车与回正的响应更快。
 auto spring=[&](float old,float goal,float rate){return mix(old,goal,1-expf(-dt*rate));};
 a.turbo=max(0.f,a.turbo-dt);
 if(!idx){if(bot)spray=a.nitro?1:0;a.jetLevel=bot?int(a.nitro):gasKit.links;}
 float zoom=sat((a.jetLevel-1)*.25f);
 a.jetZoom=spring(a.jetZoom,zoom,zoom>a.jetZoom?12:6);
 // 落地或出弯的推力平滑接上油门。刹车、撞墙和掉头都能打断。
 a.carry=max(0.f,a.carry-dt);
 if(!bot){
  bool clean=forward>11&&abs(a.x)<5.34f&&wall<=0&&!turning&&pedal<.2f;
  if(clean&&a.arc.active&&a.lift<.045f&&abs(r.curve)>.004f&&steer*r.curve*dir>0)
   a.bankTime=min(.65f,a.bankTime+dt);
  else if(!a.arc.active){
   if(clean&&a.bankTime>=.24f&&throttle>.5f)a.carry=max(a.carry,.28f+a.bankTime*.51f);
   a.bankTime=0;
  }
  if(!clean){a.carry=0;a.bankTime=0;}
 }
 float turnIn=abs(road(a.s+dir*clamp(forward*.38f,8.f,50.f)).curve);
 float extra=sat(a.carry*3.4f)*throttle*.65f*(1-.78f*sat(turnIn*100.f));
 // 三条推力独立积分。加速带不再充氮，也不会改变氮气包的时长和推力曲线。
 float padDrive=1.14f*sat(a.turbo*5);
 a.padForce=a.turbo>0?spring(a.padForce,padDrive,padDrive>a.padForce?15:21):0;
 a.bottleForce=a.nitro?spring(a.bottleForce,spray,spray>a.bottleForce?(a.jetLevel==5?24:16):15):0;
 a.carryForce=spring(a.carryForce,extra,extra>a.carryForce?14:10);
 a.thrust=a.padForce+a.bottleForce+a.carryForce;
 a.burst=spring(a.burst,min(1.52f,a.thrust),9);
 a.power=spring(a.power,throttle,bot?27:13);
 a.stop=spring(a.stop,brk,bot?31:19);
 float speed=fabsf(a.v);
 bool slide=a.arc.active||(drift&&a.lift<.045f&&(abs(steer)>.14f||abs(a.drift)>.22f));
 if(!bot)coach.observe(bendInfo,slide,steer,speed);
 a.slide=spring(a.slide,slide?1:0,slide?30.f:12.f);
 a.recovery=slide?.48f:max(0.f,a.recovery-dt);
 float turnAngle=0;
 if(!turning){
 if(a.lift<.035){
  float pull=spec.accel*(.99f-.24f*sat(speed/55));
  // 牵引力与二次风阻自然平衡。车型参数是风阻标定速度，尾流、下坡、喷射可继续叠加。
  float contact=technical&&wall>0?sat(wall*3.4f):0.f;
  float drive=a.power*(forward<-.4f?24.f:pull)*(1-.88f*contact)-a.stop*(forward>.4f?26.f:8.8f);
  float force=dir*(drive+a.thrust*16.2f)-9.81f*r.slope-copysignf(a.slide*(3.85f-1.6f*a.arc.weight*a.power),a.v);
  if(sortie){
   force-=soil.drag*clamp(a.v*.4f,-1.f,1.f);
   if(rig==0)force-=dir*min(7.f,abs(a.steer)*a.slide*2.1f);
   if(mission.part==1&&a.s<188)force-=dir*2.1f*a.power;
  }
  if(approaching&&forward>9){
   float excess=max(0.f,forward-gripPace);
   // 直路提前横滑会消耗速度，过弯时错误的刹车点仍能通过回正和补油挽救。
   float flat=sat((bendInfo.toStart-9.f)*.16f);
   float wear=flat*abs(a.steer)*a.slide*min(17.f,forward*.64f);
   // 车辆在直道长时间横滑，轮胎在弯心重新抓地前需要释放侧偏。
   float waste=flat*abs(a.steer)*a.slide;
   a.tyreSlip=sat(a.tyreSlip+dt*(2.85f*waste-(1-waste)*(slide?.61f:2.4f)));
   float loss=wear+min(14.f,.55f*forward)*a.tyreSlip*scrub;
   // 站前连续短弯需要在直道及时回正，直道上的长距离横滑会积累更多轮胎滑移。
   if(chapter)loss+=min(12.f,.39f*forward)*a.tyreSlip*sat(a.arc.weight*2);
   force-=dir*loss;
   float manual=pedal*min(255.f,max(0.f,excess-.17f*gripPace)*(1.95f+.017f*excess));
   float aid=brakeHelp*(21.f+min(excess*.78f,35.f));
   float skid=scrub*min(224.f,excess*(4.4f+.029f*excess));
   if(a.arc.weight>.001f){
    // 漂移不额外拖住驱动轮。速度超过当前弯道的负荷余量后才明显推头、掉速。
    float excessV=max(0.f,forward-gripPace*1.83f);
    float resist=excessV*(2.78f+.032f*excessV)*sat((bendInfo.untilExit-1)/11.f);
    skid=mix(skid,min(224.f,resist),a.arc.weight);
   }
   force-=dir*(max({manual,aid,skid})+a.thrust*16.2f*max({pedal,brakeHelp,scrub*(1-.64f*a.arc.weight)}));
  }
  float cd=drag31(spec,a.id,speedLimit);
  cd*=1-.22f*(idx?rivals29[idx].stream:slipstream);
  float drag=(forward<0?.012f:cd)*a.v*speed;
  force-=drag+(!throttle&&!brk?clamp(a.v*1.6f,-2.3f,2.3f):0.f);
  if(!idx)force+=dir*(slipstream*3.f+sat(launch*3)*9.7f*a.power);
  else{
   const auto& rival=rivals29[idx];
   force+=a.power*pull*(rival.tune.power-1)-a.stop*rival.tune.brake;
   force+=rival.stream*3.f+sat((bands31[rival.level].launch-elapsed)*3)*9.7f*a.power;
  }
  if(!sortie)force-=dir*speedResistance34(forward,spec.top);
  else if(speedLimit&&forward>spec.top)force-=dir*(forward-spec.top)*1.75f;
  if(chapter){
   float drag=forward*abs(forward)*(speedLimit?.00129f:.00089f);
   force=a.power*18.6f+a.bottleForce*11.4f-drag-a.stop*40.5f-(throttle<.1f?5.f:0.f)-a.slide*1.2f-speedResistance34(forward,spec.top);
  }
  // 剧情重载档只改变接地车辆的牵引、制动与阻力。追机与飞行按已有运镜对时。
  if(sortie&&heavy24&&(rig!=0||a.s>809)){
   float driveN=rig==0?3.87f:rig==1?3.68f:5.23f;
   float pace=rig==0?19.38f:rig==1?25.8f:36.2f;
   float brakeN=rig==0?6.8f:rig==1?6.f:8.4f;
   float slip=sat(abs(a.vx)*.12f+.39f*a.slide);
   float grip=soil.hold*sqrtf(max(.23f,1-.74f*slip*slip));
   float drive24=a.power*driveN+min(1.9f,a.thrust*.86f)-a.stop*brakeN;
   float drag24=speed*speed*(driveN-.24f)/(pace*pace)+.29f*soil.drag+.54f*(1-a.power)+a.slide*.77f;
   force=dir*drive24*grip-9.81f*r.slope-drag24*clamp(a.v*1.2f,-1.f,1.f);
   if(speedLimit&&forward>pace)force-=dir*(forward-pace)*2.1f;
  }
  a.v+=dt*force;if(chapter||idx)a.v=max(0.f,a.v);
  if(!throttle&&!brk&&abs(a.v)<.29)a.v=0;
 }
 if(a.lift>=.035f){
  // 以惯性为主，保留喷射和部分油门，让加速带、腾空、触地之间不会断推。
  float airDrive=bot&&!idx?0.f:a.power*spec.accel*.22f-a.stop*4.6f;
  float boostAir=bot&&!idx?a.thrust*8.6f:a.bottleForce*13.4f+a.padForce*10.7f+a.carryForce*8.2f;
  if(!sortie)airDrive-=speedResistance34(forward,spec.top);
  else if(speedLimit&&forward>spec.top)airDrive-=(forward-spec.top)*1.75f;
  a.v+=dt*dir*(airDrive+boostAir);
  if(idx)a.v=max(0.f,a.v);
 }
 constexpr float tune[]={
  12.3f,10.5f,14.7f,10.8f,10.f,12.f,
  16.f,12.6f,11.4f,11.7f,11.5f,12.6f,10.6f,12.1f,12.2f,15.9f,15.2f,14.2f,16.5f,11.6f,14.9f,14.8f,12.f,16.5f,13.4f,12.9f,15.6f,16.9f,15.8f,16.8f,17.3f,17.9f,17.6f,
#ifndef NANHU_COMMUNITY
  14.9f,
#endif
 };
 static_assert(tune[nanhuS8]==tune[ferrari458]&&radius[nanhuS8]==radius[ferrari458]);
 static_assert(size(tune)==models);
 float response=steer*a.steer<=0?17.f:tune[a.id]*(1.07f-.32f*sat(speed/56.f));
 if(drift||a.slide>.13f)response=steer*a.steer<0?43.f:31.f;
 if(sortie&&!bot)response=(rig==0?8.4f:rig==1?6.85f:10.4f)*(steer*a.steer<0?2.54f:1.f)*(1+.55f*a.slide);
 a.steer=spring(a.steer,steer,response);
 float bend=r.curve*a.v*a.v;
 float support=bot?1.f:(assist?.65f:.24f);
 float lateral=bot?steer*16.f:a.steer*min(speed*1.72f,26.2f-6*sat(speed/54))*(a.v<0?-1:1);
 if(!bot&&!technical&&course>=2&&assist){
  // 靠近外护栏时逐渐介入，松开方向后回正，漂移仍由驾驶者控制。
  float fraction=sat((abs(a.x)-2.4f)/3.1f)*(1-a.slide);
  if(bend*a.x<0)support=mix(.76f,.995f,fraction);
  if(steer*dir*a.x<=0)lateral-=a.x*fraction*.69f;
 }
 float grip=spec.grip*(1+a.slide*.134f);
 if(idx&&difficulty==3)grip*=1.11f;
 grip*=surfaceGrip29(activeSky());
 float ax=clamp(bend*support+lateral,-grip,grip)-bend;
 if(a.lift>.08)ax=course>=2?clamp(lateral*.4f,-7.f,7.f)-bend*.036f:clamp(lateral*.13f,-3.f,3.f)-bend*.61f;
 float damp=bot?3.34f:mix(3.4f,1.58f,a.slide)+(steer*a.vx<0?.93f:0);
 if(a.lift>.08)damp=course>=2?1.82f:.76f;
 if(idx&&a.lift<.045f){
  // 出弯反打时车轮可以回正，车身仍保留一段横摆。滑移和超载沿用玩家的轮胎响应。
  float aim=rivals29[idx].laneInput;
  float aligned=sat(steer*r.curve*126.f);
  float desired=driftAcceleration(a.x,a.vx,speed,bend,aim,aligned,true,r.curve);
  float wash=a.arc.tyreLoad(bend,grip,r.curve);
  float steering=clamp(aim*28.f-a.vx*4.8f,-38.f,38.f);
  float lateralSlide=mix(steering,desired,.54f*a.slide);
  ax=mix(lateralSlide,-copysignf(43.f,bend),wash);damp=0;
 }else if(technical&&course==14&&a.lift<.045f&&forward>3&&!slide&&a.slide<=.015f){
  // 用方向键给出收线意图。进入弯心后，连续打满不会一直以直道的横移速度冲向内墙。
  float inside=bendInfo.side*dir;
  float intent=a.steer*bendInfo.side;
  float aligned=sat(intent*1.85f);
  float k=sat(abs(r.curve)/bendInfo.turn->curvature);
  float cornering=sat((12.f-bendInfo.toStart)*.092f)*sat((bendInfo.untilExit+4.f)*.095f);
  float pressure=cornering*aligned;
  float load=grip*(1.f+1.37f*pressure+.62f*cornering*max(sat(a.recovery*7),sat((13.f-bendInfo.untilExit)*.2f)));
  float raw=dir*a.steer*min(8.35f,speed*.342f);
  float predicted=(a.x+.24f*a.vx)*inside;
  float racingLine=clamp((1.65f-predicted)*1.68f,-3.4f,6.8f)*min(1.f,abs(intent)*1.6f);
  float lateralV=mix(raw,inside*racingLine,pressure);
  float edge=sat((abs(a.x+a.vx*.21f)-3.1f)/1.6f);
  if(assist&&lateralV*a.x>0)lateralV*=1-edge*cornering;
  float follow=(assist?.90f:.75f)+.25f*aligned;
  float needed=bend*min(follow,1.f)+(lateralV-a.vx)*5.6f;
  float wheel=clamp(needed,-load,load)-bend;
  // 极高速入弯仍会推头，限制每步侧向冲击以保留松油补救的机会。
  float traction=clamp(wheel,-46.f,46.f);
  float blend=sat(k*2.1f);
  ax=mix(ax-a.vx*damp,traction,blend);damp=0;
 }else if(!bot&&a.lift<.045f&&(slide||a.slide>.015f)){
  float aligned=sat(dir*a.steer*r.curve*126.f);
  float desired=driftAcceleration(a.x,a.vx,speed,bend,dir*a.steer,aligned,assist,r.curve);
  float wash=a.arc.tyreLoad(bend,grip,r.curve);
  desired=mix(desired,-copysignf(43.f,bend),wash);
  float weight=slide?max(.54f+.23f*sat(abs(bend)*.014f),a.slide):a.slide;
  ax=mix(ax-a.vx*damp,desired,weight);damp=0;
 }
 if(!bot&&assist&&a.recovery>0&&!slide&&a.lift<.08f){
  // 出弯松开手刹后短暂接回抓地，避免甩尾惯性直接带到外侧。
  float limit=sat((abs(a.x+.26f*a.vx)-2.6f)/2.52f)*sat(a.recovery*6);
  if(ax*a.x>0||a.vx*a.x>0){
   ax=mix(ax,-a.x*2.17f,limit);damp+=3.9f*limit;
  }
 }
 if(!bot&&assist&&a.lift>.08f&&abs(a.x)>3.55f&&a.x*a.vx>0){
  float edge=sat((abs(a.x)-3.55f)/1.7f);
  ax=mix(ax,-a.x*.82f,edge);damp+=edge*6;
 }
 // 高速落地时，轮胎恢复抓地需要时间。限制辅助模式下的横向冲击，保留入弯误差和反打。
 if(!bot&&assist&&!technical&&course>=2&&speed>52){
  float fast=sat((speed-52)/44);
  float lateralAccel=ax-a.vx*damp;
  float relaxed=clamp(lateralAccel,-38.f,38.f);
  float correction=sat(-a.x*steer*dir*.52f)*sat((abs(a.x+.23f*a.vx)-2.9f)*.55f);
  if(a.x*a.vx>0)relaxed=mix(relaxed,clamp(-a.vx*8-a.x*3.f,-46.f,46.f),correction);
  ax=mix(lateralAccel,relaxed,fast);damp=0;
 }
 if(sortie&&a.lift<.04f){
  if(!bot){
   float inertial=rig==1?.83f:rig==0?.94f:1.04f;
   float force=(ax-a.vx*damp)*inertial*soil.hold+soil.flow;
   float bite=rig==0?12.f:rig==1?7.8f:13.2f;
   if(steer*a.vx<0)bite*=1.7f;
   mission.damper=mix(mission.damper,force,sat(dt*bite));
   ax=mission.damper;damp=0;
   if(heavy24&&(rig!=0||a.s>809)){
    float lat=(rig==0?6.9f:rig==1?5.4f:8.4f)*soil.hold;
    ax=clamp(ax,-lat,lat);
   }
  }
  if(mission.part==1&&a.s>156&&a.s<639){ax-=a.x*3.3f+a.vx*1.45f;}
 }
 if(chapter)station.lateral(steer,drift,a.x,a.vx,a.v);else a.vx+=dt*(ax-a.vx*damp);
 }else{
  turnAngle=maneuver.rotate(a);a.thrust=a.power=a.stop=a.carryForce=a.padForce=a.bottleForce=0;
 }
 a.x+=dt*a.vx;
 // 靠近尾板时用连续导向约束横移。5.49 米舱宽扣除履带、车体和摆角。
 float bay22=sortie&&mission.part==1?eased((a.s-102)/47)*(1-eased((a.s-640)/36)):0;
 if(bay22>0){
  a.vx*=expf(-dt*bay22*21);
  a.x*=expf(-dt*bay22*5);
  a.x=clamp(a.x,-5.03f+4.5f*bay22,5.03f-4.5f*bay22);
 }
 // 折返段按车身投影留出前后悬，不允许横着贴进护栏。
 float margin=technical?min(5.91f,7.04f-.96f*abs(cosf(a.bodyYaw))-2.21f*abs(sinf(a.bodyYaw))):5.91f;
 if(sortie)margin=min(margin,mission.vehicle()==0?5.03f:mission.vehicle()==1?5.34f:5.76f);
 if(abs(a.x)>margin){
  float side=a.x>0?1:-1;
  if(a.vx*side>0){
   float impact=abs(a.vx);
   a.v*=1.f-min(.26f,impact*.045f);
   a.vx=-side*min(4.6f,1.4f+impact*.43f);
   // 保留车辆碰撞冲量。护栏只切断路面加速和出弯奖励，不干预氮气定时器。
   a.turbo=a.padForce=a.carryForce=a.carry=0;a.thrust=a.bottleForce;
   if(!idx&&speed>8){
    if(wall<=0){
     a.v*=.85f;
     // 横摆时轮胎和车侧同时撞墙，法向动量损失并短暂卸掉驱动力。
     if(technical)a.v*=1-.39f*abs(sinf(a.bodyYaw));
    }
    if(wall<=0)coach.walls++;a.arc={};a.carry=a.bankTime=0;coach.bumped=true;wall=.4f;
#ifdef CHIJING_RETAIL
    if(style==3)Slide32::broken();
#endif
    endChain(false);sectionFlash=0;
   }
  }
  a.x=(margin-.02f)*side;
 }
 float prevZ=r.pos(a.x).z+a.lift;
 // 运输机滑行离地后由飞机承担纵向航速。保留横向操控，离舱前平滑卸载。
 if(!chapter&&course==21&&a.v>=0&&localS(a.s)>152&&localS(a.s)<579){
  float t=localS(a.s);
  a.v=max(a.v,min(spec.top,66.f)*eased((t-152)/43)*(.58f+.42f*eased((579-t)/48)));
 }
 if(!chapter&&course==23&&a.v>=0&&localS(a.s)>154&&localS(a.s)<810)
  a.v=max(a.v,(sortie?62.f-41.f*eased((a.s-641)/168):63.f)*eased((localS(a.s)-154)/49));
 if(sortie&&mission.part==1&&a.s>203&&a.s<=369)a.v=mix(a.v,62.f,dt*8);
 if(sortie&&mission.part==1&&a.s>369&&a.s<810){
  float u=eased((a.s-618)/164);
  a.v=mix(a.v,64-43*u,dt*(3+u*4));
 }
 a.s+=dt*a.v/clamp(1-r.curve*a.x,.77f,1.25f);
 if(!chapter&&course==20&&localS(old)<218&&localS(a.s)>=218)a.deck=floorAt(a.v);
 if(!sortie)passShow(old,a.s,elapsed,!idx);
 if(course>=2&&a.s>old&&a.s>=0&&!(sortie&&mission.part==1&&a.s<810)){
  // 在加速带和光环中心线只触发一次，复位和倒车不能重复领取。
  auto crosses=[&](int meter){return floorf((old-meter)/N)<floorf((a.s-meter)/N);};
  for(auto&z:zones)if(crosses(z.s)&&abs(a.x-z.x)<2.34f&&a.s>a.lastPad+5){
   a.lastPad=a.s;a.turbo=padDuration35();
   if(!idx){padHits++;bonusTime=.82f;ringBonus=false;}
  }
  for(auto&g:gaps)if(crosses(g.start+g.length/2)&&abs(a.x)<2.7f&&a.s>a.lastRing+5){
   a.lastRing=a.s;
   if(idx)rivals29[idx].earn(.44f);
   if(!idx){rings++;gasKit.earn(.44f);bonusTime=1.24f;ringBonus=true;}
  }
 }
 if(!gaps.empty()){
  // 断桥起跳垫。低速也能跃过楼间隙，保留空中横移和飞跃速度差异。
  float springSpeed=course>=9?(currentGap(a.s)&&currentGap(a.s)->length<35?33:45):course>=6?51:flying?27:course==3?51:course==4?30:43;
  // 空投任务由减速伞承担减速，不能再被竞速断桥的最低出射速度重置。
  if(sortie)springSpeed=(mission.part==1&&a.s<810)?0.f:11.f;
  if(inGap(a.s)&&abs(a.v)<springSpeed){
   // v31 断桥在进入缺口当帧保证起跳速度，不削减更快的进桥速度。
   a.v=copysignf(springSpeed,a.v);
  }
  if(!idx&&!panes.empty()){
   for(int i=0;i<int(panes.size());i++){
    float nose=a.s>=old?1.89f:-1.89f;
    if(floorf((old+nose-panes[i])/N)!=floorf((a.s+nose-panes[i])/N)&&smashed[i].time<0){smashed[i]={elapsed,a.x,a.v};impacts++;}
   }
  }
 }

 Section b=road(a.s);
 float floorZ=b.pos(a.x).z;
 float dh=(floorZ-r.pos(a.x).z)/dt;
 // 跳坡边缘继承竖直速度，落地时重接路面斜率
 bool lip=false;
 for(int j:jumps)if(upcoming(old,j)<a.s-old)lip=true;
 if(lip&&a.v>10&&a.lift<.02f)a.dz=max(a.dz,a.v*.185f);
 if(!gaps.empty()){
  bool mid=false;
  if(auto g=currentGap(a.s)){
   float u=(localS(a.s)-g->start)/g->length;
   float h=flying?1.45f+sat((a.v-27)/40)*.94f:g->height;
   a.lift=4*h*u*(1-u);a.dz=(4*h*(1-2*u)/g->length+(flying?0:b.slope))*a.v;mid=true;
  }
  if(mid&&!idx){if(air<=0)jumpDist=0;jumpDist+=abs(a.s-old);}
  if(!mid){
   if(a.lift>0){
    a.kick=-2.52f;
    if(idx&&a.s>a.lastLaunch+6){
     a.lastLaunch=a.s;rivals29[idx].earn(.22f);
     if(abs(a.x)<4.95f&&throttle>.45f&&a.v>12)a.carry=max(a.carry,.58f);
    }
    if(!idx){
     flash=.39f;off=.135f;
     if(a.s>old&&dir>0&&a.s>a.lastLaunch+6){
      a.lastLaunch=a.s;gasKit.earn(.22f);
      if(wall<=0&&abs(a.x)<4.95f&&pedal<.2f&&throttle>.45f&&a.v>12)
       a.carry=max(a.carry,.58f);
     }
    }
   }
   a.lift=0;a.dz=dh;
  }
 }else if(a.lift>.0001f||(lip&&a.v>10)){
  a.dz-=21.8f*dt;a.lift=prevZ+a.dz*dt-floorZ;
  if(a.lift<=0){
   a.kick=clamp((a.dz-dh)*.22f,-3.6f,0.f);
   if(idx&&a.s>old)rivals29[idx].earn(.28f);
   if(!idx){flash=1.22f;off=.21f;if(a.s>old){gasKit.earn(.28f);}}
   a.lift=0;a.dz=dh;
  }else if(!idx){if(air<=0)jumpDist=0;jumpDist+=abs(a.s-old);}
 }else{a.lift=0;a.dz=dh;}
 if(!chapter&&course==20){

  if(localS(a.s)<218||localS(a.s)>540)a.deck=0;
  if(a.deck>0){
   float vz=(a.level()-floorHeight(old,a.deck))/dt;
   a.dz+=vz;b.slope+=vz/(abs(a.v)>.1f?a.v:1.f);
  }
 }
 if(sortie&&mission.part==1&&a.s>640&&a.s<809){
  a.lift=max(0.f,fall24(a.s)-road(a.s).p.z);
  a.dz=(fall24(a.s+.005f)-fall24(a.s-.005f))*100*a.v;
 }
 if(!idx)air=a.lift;
 a.kick+=dt*(-145*a.compression-15*a.kick);a.compression+=a.kick*dt;
 a.tilt=spring(a.tilt,(a.power*.012f-a.stop*.037f)*(a.lift<=0),9.f);
 a.pitch=mix(a.pitch,atanf(a.lift>.015f?a.dz*copysignf(1.f,a.v)/max(9.f,abs(a.v)):b.slope)*cosf(a.yaw),dt*11.f);
 if(sortie){
  float ground=1-sat(a.lift*8);
  float wide=rig==0?1.54f:rig==1?1.12f:.92f;
  float b=Soil22(mission.part,a.s,a.x+wide,rig).bump,c=Soil22(mission.part,a.s,a.x-wide,rig).bump;
  mission.heave=mix(mission.heave,.49f*(b+c)*ground,sat(dt*19));
  mission.roll=mix(mission.roll,((c-b)*.36f+clamp(mission.damper*.0022f,-.073f,.073f))*ground,sat(dt*11));
  if(mission.part==1&&a.s>=640&&a.s<809){
   a.pitch=a.s<787?atanf(a.dz/max(1.f,a.v)):mix(.158f,mission.release23==2?-.033f:-.093f,eased((a.s-787)/22));
  }
 }
 a.drift=spring(a.drift,a.slide*a.steer,slide?28.f:12.f);
 // 车轮沿实际速度方向行进，外摆角随油门、车速、反打变化，不在按键瞬间切换姿态。
 float slip=a.drift*(.30f+.17f*a.power+.038f*sat(speed/45.f))*sat(speed/15.f);
 float face=dir*atan2f(a.vx,max(12.f,speed))+slip;
 float yawRange=.71f;
 if(turning)a.yaw=turnAngle;else
 a.yaw=spring(a.yaw,(bot?0.f:maneuver.base)+clamp(face,-yawRange,yawRange),slide?24.f:abs(a.drift)>.06f?16.f:9.36f);
 if(bay22>0)a.yaw=clamp(a.yaw,-3.16f+3.095f*bay22,3.16f-3.095f*bay22);
 advanceBody(a);
 if(chapter){
  float side=atan2f(a.vx,max(16.f,a.v));
  float swing=clamp(a.vx*.021f,-.25f,.25f)*sat(station.flick*6);
  a.followYaw=0;a.bodyYaw=mix(a.lean*2.f,side+swing,.91f);
  a.drift=swing*3.55f;
 }
 if(!bot)a.arc.beta=remainderf(a.bodyYaw-maneuver.base-dir*atan2f(a.vx,max(9.f,speed)),2*PI);
 a.lean=mix(a.lean,b.bank*cosf(a.yaw)+clamp(r.curve*a.v*a.v*.002f,-.056f,.056f)*dir+a.steer*.023f,dt*9);
 a.spin=fmodf(a.spin+a.v*dir*dt/radius[a.id],2*PI);a.brake=a.stop;a.gas=a.power;
 if(!idx&&roadV8(a.id)&&!chapter&&!sortie){
  // 458 Spider 车主手册第 27 页，倒挡、七个前进挡与主减速比。
  constexpr float ratio[]={2.791f,3.077f,2.185f,1.626f,1.286f,1.028f,.839f,.693f};
  const float peak=cars[a.id].rpm*2*PI*radius[a.id]/(60.f*5.143f);
  int g=clamp(gear,1,7);
  if(g<7&&speed>=peak/ratio[g])g++;else if(g>1&&speed<peak/ratio[g-1]-3.3f)g--;
  gear=a.v*dir<-.2f?0:g;
  rev=mix(rev,clamp(speed*ratio[gear]/peak+.018f*throttle,.114f,1.f),dt*17.f);
 }else if(!idx){
  int g=clamp(gear,1,6);float shift[]={0,15,25,36,48,59,88};
  if(g<6&&speed>shift[g])g++;else if(g>1&&speed<shift[g-1]-2.5f)g--;
  gear=a.v*dir<-.2?0:g;float end[]={0,16,26,37,49,60,73};
  rev=mix(rev,clamp(.146f+speed/end[g]*.82f+.054f*throttle,.13f,1.f),dt*10.f);
 }
 if(!idx&&style==0&&old<0&&a.s>=0&&lastLine==0&&lap==1)lastLine=elapsed;
 if(style!=2&&a.s>=laps*N&&!a.finished){
  // 同一帧过线按本帧真正穿过终点的先后顺序计，不让并排冲线固定偏向 0 号车。
  float extraTime=style==0&&!chapter&&!sortie?dt*sat((a.s-laps*N)/max(.00001f,a.s-old)):0;
  a.finished=elapsed-extraTime;
 }
}
#include "pursuit.h"
void step(bool robot=false){
 if(sortie&&mission.advance())return;
 if(chapter&&station.intro){station.sceneTime=min(openingTime,station.sceneTime+dt);return;}
 if(chapter&&phase==Finish){rollCredits();return;}
 if(phase==Start){
  bool gas=keys['W']||keys[VK_UP]||pad.gas>.68f;
  if(!gas)primed=false;
  if(gas&&!gasHeld)primed=countdown<=.42f&&countdown>.018f;
  gasHeld=gas;countdown-=dt;
  if(countdown<=0){phase=Drive;perfectStart=gas&&primed&&!keys['S']&&!keys[VK_DOWN]&&pad.brake<.25f;launch=perfectStart?.86f:0;}
  return;
 }
 if(phase!=Drive)return;
 // 暂停中来回切换但没有实际行驶时不影响成绩。一旦真正混跑，本场不更新任何一档。
 if(elapsed==0)runMode29=speedLimit;
 if(runMode29!=speedLimit||(championship&&cupMode29!=speedLimit)){
  mixed29=true;newBest=false;attempt.clear();
 }
 elapsed+=dt;bonusTime-=dt;launch-=dt;checkpointTTL-=dt;flash-=dt;wall-=dt;off-=dt;sectionFlash-=dt;
 float tow=0;
 for(int j=1;j<num;j++){
  if(grid[j].finished)continue;
  float d=upcoming(me.s,grid[j].s),side=abs(grid[j].x-me.x);
  if(d>4.35f&&d<23&&side<2.7f&&me.v>18&&me.lift<.1f)tow=max(tow,sat((23-d)/12)*sat((2.7f-side)*.68f));
 }
 slipstream=mix(slipstream,tow,dt*(tow>0?2.4f:4.5f));
 bool runningPlayer=!me.finished;
 for(int i=0;i<num;i++)if(!grid[i].finished)physics(i,robot||i>0);
 Contact31::solve();
 if(runningPlayer&&style==0&&me.finished)elapsed=me.finished;
 trackPeak();
 if((abs(me.drift)>.2f||(me.brake&&abs(me.v)>9))&&me.lift<.08f){
  if(tracks.empty()||abs(tracks.back().s-me.s)>.48f)tracks.push_back({me.s,me.x,elapsed,me.bodyYaw,abs(me.drift)});
 }
 while(!tracks.empty()&&elapsed-tracks.front().t>6.f)tracks.erase(tracks.begin());
 rankNow=1;for(int i=1;i<num;i++)if(grid[i].finished?(!me.finished||grid[i].finished<me.finished):grid[i].s>me.s)rankNow++;
 if(practiceTurn>=0){
  if(!practiceSplit&&me.s>=hairpins[practiceTurn].end+12)practiceSplit=elapsed;
  return;
 }
 if(chapter){chaseStep();return;}
 if(sortie){mission.tick();return;}
 sectorPass();

 // 倒计时只在首次越过下一道龙门时补给，倒车无法重复得分
 if(style==4){
  remaining-=dt;sectorTime+=dt;
  if(remaining<=0){remaining=0;failed=true;recordCourse(0,speedKmh(me.peak));logResult();phase=Finish;return;}
  if(stage<4&&me.s>=gates[stage]){
   constexpr float add[]={16,17,17,11};
   constexpr float bonus[][4]={{13,16,15,13},{11,15,12,12},{19,17,21,13},{12,10,12,11},{20,17,19,17},{13,12,14,12},{13,14,11,14},{10,11,9,12},{11,10,10,12},{13,12,11,14},{12,12,12,12},{18,16,17,19},{19,23,18,21},{14,12,16,15},{14,20,13,16},{15,12,15,15},{22,27,22,25},{11,12,15,17},{12,13,13,14},{20,18,16,14},{22,22,20,24},{27,27,28,28},{29,29,27,28},{28,30,28,29},{26,26,26,26}};
   static_assert(size(bonus)==originalRoutes-2);
   remaining+=course>=2?bonus[course-2][stage]:flying?(stage==2?11:8):add[stage];stage++;split=sectorTime;sectorTime=0;sectionFlash=1.5f;
  }
 }
 #ifdef CHIJING_RETAIL
 if(style==3)Slide32::accrue();
 #else
 if(style==3){
  if(me.lift<.035&&me.v>10&&abs(me.drift)>.22&&wall<0&&abs(road(me.s).curve)>.006){
   chain+=me.v*abs(me.drift)*dt*combo*7.5f;
   if(linkTime<=.76f&&chain>10)combo=min(combo+1,5);
   topCombo=max(combo,topCombo);linkTime=1.52f;
  }else if(chain>0){if(me.lift<.035f)linkTime-=dt;if(linkTime<=0)endChain(true);}
 }
 #endif
 recordTrace();
 if(me.s>=lap*N){
  lastLap=elapsed-lastLine;
  if(lap<=3)lapLog[lap-1]=lastLap;
  if(style==3){
#ifdef CHIJING_RETAIL
   Slide32::cash();
#else
   endChain(true);
#endif
  }
  bool pb=!ownTrace||lastLap<personalTime101;
  finishTrace();lastLine=elapsed;
  recordCourse(lastLap,lap>=laps&&style!=2?speedKmh(me.peak):0);
  if(style==4)stage=5;
  if(!mixed29){
   if(style==1&&pb)newBest=true;
   if(style==3){
    if(driftPoints>driftBest[pick]){driftBest[pick]=driftPoints;newBest=true;}
   }else if(style==4){
    if(!rushBest[pick]||elapsed<rushBest[pick]){rushBest[pick]=elapsed;newBest=true;}
   }else if(style!=1&&(lastLap<best[pick]||!best[pick])){
    best[pick]=lastLap;newBest=true;
    if((lap<laps||style==2)&&(!test||testHistory))save();
   }
  }
  if(lap>=laps&&style!=2){
   if(!mixed29&&(!test||testHistory))save();
   logResult();
   if(championship&&!mixed29)cup.settle();
   phase=Finish;return;
  }
  fill(triggered.begin(),triggered.end(),-100.f);
  segment=0;lap++;for(auto&b:smashed)b=Break{};
  if(style==2&&lap>100){me.lastLaunch-=N*100;me.lastPad-=N*100;me.lastRing-=N*100;me.s-=N*100;lap-=100;}
 }
}
