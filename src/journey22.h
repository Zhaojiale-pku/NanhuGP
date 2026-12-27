Field::Kit eras,landmarks22;
float climb=0,stride=0;
float speedOf(int i){constexpr float top[]={13.4f,8.9f,5.86f,23.4f,34.6f,97.22f,57,126};return top[i];}
bool train21(){return ride>=3&&ride<=5;}
struct Way22{
 V p;float h;
 V f()const{return {cosf(h),sinf(h),0};}
 V r()const{return {sinf(h),-cosf(h),0};}
 V at(float x=0,float z=0)const{return p+r()*x+Z*z;}
};
vector<Way22> line22;
Way22 point22(float s){
 float u=clamp(s+1550,0.f,float(line22.size()-2));
 int i=int(u);auto a=line22[i],b=line22[i+1];return {a.p+(b.p-a.p)*(u-i),mix(a.h,b.h,u-i)};
}
void Journey22::begin(bool drive){
 loadBest();trial=drive;phase=trial?Drive:Menu;failed=false;elapsed=0;me=Driver{};me.id=pick;
 altitude=climb=0;rideCam=0;segment=0;dwell=service=horn=steam=alarm=notice=rotor=rot=bank=brakes=airtime=landing=cert=0;
 done=stop=held=mid=launched=false;meter=1;fuel=.83f;fault="";voice=-1;voiceT=0;
 if(drive)say(0);
 int hours[]={3,5,1,3,0,2,4,2},weather22[]={0,0,2,0,1,0,1,0},seasons[]={2,2,1,3,2,1,1,3};
 applyClimate(hours[ride],weather22[ride],seasons[ride]);
 float k[]={.014f,.021f,.018f,.0037f,.0021f,.00061f,.0014f,0};
 float amplitude[]={.49f,.47f,.31f,.225f,.243f,.121f,.084f,0};
 line22.clear();V p{-1550,0,0};
 for(int j=-1550;j<len()+1860;j++){
  float u=j*k[ride];
  float a=amplitude[ride]*(sinf(u)+.32f*sinf(2.34f*u+.73f));
  line22.push_back({p,a});
  float z=grade(j);p=p+V{cosf(a)*sqrtf(1-z*z),sinf(a)*sqrtf(1-z*z),z};
 }
}
void eraStart(){
 oldRoute=routeId;oldStyle=style;oldHour=clockSlot;oldSky=skyType;oldSeason=season;
 if(!test){save();savePreferences();}
 lobby=false;eraPage=true;trial=false;style=1;
 switchWorld(23);resetGrid();num=1;
 eras.init("epochs22.bin");landmarks22.init("landmarks22.bin");railGeometry();tale.begin(false);
}
void rideStep(){
 auto &g=tale;
 if(phase==Pause||!trial)return;
 if(g.voice>=0&&(g.voiceT+=dt)*44100>=roadVoice22[g.voice][1])g.voice=-1;
 if(phase!=Drive)return;
 elapsed+=dt;g.horn-=dt;g.alarm-=dt;g.notice-=dt;
 if(elapsed>g.limit[ride]){g.finish("timeup22");return;}
 float gas=max(pad.gas,float(keys['W']||keys[VK_UP])),brk=max(pad.brake,float(keys['S']||keys[VK_DOWN]));
 float steer=clamp((keys['D']||keys[VK_RIGHT])-(keys['A']||keys[VK_LEFT])+pad.turn,-1.f,1.f);
 float up=(keys['E']||pad.held(XINPUT_GAMEPAD_RIGHT_SHOULDER))-(keys['Q']||pad.held(XINPUT_GAMEPAD_LEFT_SHOULDER));
 bool press=keys[VK_SPACE]||pad.held(XINPUT_GAMEPAD_X),edge=press&&!g.held;g.held=press;
 float top=speedOf(ride),v=me.v,old=me.s,acc=0;
 float slope=g.grade(old),bend=point22(old+1).h-point22(old).h;
 if(brk>0)gas=0;
 me.gas=gas;me.brake=brk;rev=.11f+.84f*sat(v/top);
 float signal=ride==3?1.33f:ride==4?.96f:ride==5?.7f:.24f;
 g.brakes=mix(g.brakes,brk,dt/signal);
 if(ride<=1){
  bool urge=press&&g.fuel>.16f;
  g.fuel=sat(g.fuel+dt*(urge&&gas?.0f-.086f:gas?.024f:.081f));
  float run=top*(urge?1.27f:1)*(.63f+.37f*sat(g.fuel*3));
  if(!ride)g.meter=g.fuel;
  acc=gas*(ride?2.84f:4.25f)*clamp(1-v*v/(run*run),-.8f,1.f)-(.08f+.66f*(1-gas))-9.81f*slope-g.brakes*g.brake();
  if(ride){
   float shock=abs(v*v*bend+me.vx*2.9f);
   g.meter-=dt*max(0.f,shock-4.1f)*.012f;
   g.bank=mix(g.bank,clamp(shock*.02f,0.f,.18f)*me.steer,dt*6);
  }
 }else if(ride==2){
  g.fuel+=dt*((press?.041f:.006f)-.015f*gas-.0022f);
  if(g.fuel>=1){g.alarm=2;g.fuel=.81f;}
  g.meter=sat(g.fuel);
  acc=gas*.83f*sat(g.meter*2.49f)*(1-v*v/(top*top))-.057f-.005f*v-9.81f*slope-g.brakes*g.brake();
 }else if(train21()){
  if(edge&&g.horn<=0){g.horn=.93f;if(ride==3&&g.segment<2&&old>g.target()-190&&old<g.target()){g.segment++;g.notice=2.1f;}}
  float throttle=ride==3?.56f:ride==4?.73f:.68f;
  float power=throttle*min(1.f,(ride==5?48.f:16.f)/max(1.f,v));
  acc=gas*power-g.brakes*g.brake()-.013f-.00042f*v-.000019f*v*v-9.81f*slope;
  if(ride==3){g.fuel=clamp(g.fuel+dt*(.009f-.011f*gas),.54f,.97f);g.meter=g.fuel;acc*=.87f+.16f*g.fuel;}
  if(ride==4)g.meter=sat(g.meter-dt*(abs(brk-g.brakes)*.014f+.03f*max(0.f,abs(bend*v*v)-.55f)));
  if(ride==5&&old>=6300&&old<=11750){g.cert=max(g.cert,v);g.meter=sat(g.cert*3.6f/250);}
  if(ride==5&&old<6300)g.meter=0;
 }else if(ride==6){
  g.rotor=mix(g.rotor,1.f,dt*1.3f);
  if(!g.done&&abs(old-1660)<28&&abs(me.x+6)<25&&altitude<8.08f){g.finish("crash22");return;}
  float thrust=up*(up<0?5.3f:7.4f)*g.rotor;
  if(up<0&&altitude<6)thrust=-1.44f;
  climb+=dt*clamp((thrust-climb)*2.16f,-4.7f,4.2f);
  acc=gas*4.34f-g.brakes*g.brake()-.00131f*v*v-(gas?0:.49f);
  if(altitude<.08f&&climb<=0)acc=-8;
 }else{
  bool flying=altitude>.015f;
  float lift=sat((v-49)/22),turn=up<0?-12.f:up>0?16.f:0;
  float sink=min(0.f,(v-61)*.55f);
  float vy=lift*turn+sink;
  if(up<0&&altitude<19&&v<90)vy=max(-3.7f,vy);
  if(up<0&&altitude<7&&v<86)vy=-1.36f;
  climb+=dt*clamp((vy-climb)*1.84f,-6.7f,5.2f);
  acc=gas*2.82f-(flying?1.25f:2.64f)*g.brakes-.18f-.000161f*v*v-.069f*climb;
  if(altitude>20)g.launched=true;
 }
 if(ride>=6){
  float next=altitude+climb*dt;
  if(next<=0&&altitude>0&&climb<0){
   g.landing=-climb;
   if((ride==7&&(g.launched&&(me.s<g.len()-2540||abs(me.x)>24||v>91||-climb>3.91f)))||(ride==6&&(-climb>3.85f||v>9))){g.finish("crash22");return;}
  }
  altitude=clamp(next,0.f,420.f);if(altitude<=0||altitude>=420)climb=0;
  if(ride==7){
   if(altitude<.12f&&abs(me.x)>26&&v>8){g.finish("crash22");return;}
   if((old>2460&&!g.launched)||(abs(old-5640)<163&&altitude<145)){g.finish("stall22");return;}
   if(old>g.len()-700&&altitude>0){g.finish("overrun22");return;}
   g.meter=sat(altitude/260);
  }
 }
 if(v>top)acc=min(acc,(top-v)*.87f);
 me.v=max(0.f,v+dt*acc);me.peak=max(me.peak,me.v);
 me.s+=dt*me.v;float s=me.s;
 if(!train21()){
  me.steer=mix(me.steer,steer,dt*(ride<=2?6.3f:2.9f));
  float side=ride==7?min(19.f,v*.165f):ride==6?10.4f:min(ride?2.9f:5.9f,v*.437f);
  float force=ride>=6?5.25f:ride==1?3.46f:6.79f;
  float lat=(me.steer*side-me.vx)*(ride>=6?1.39f:3.8f);
  me.vx+=dt*clamp(lat,-force,force);
  me.x+=dt*me.vx;
  float bound=ride>=6?184.f:ride==2?4.5f:4.83f;
  if(abs(me.x)>bound){me.x=copysignf(bound,me.x);me.vx*=-.31f;me.v*=.86f;if(ride==1)g.meter-=.1f;}
  me.yaw=me.bodyYaw=atan2f(me.vx,max(6.f,v));
  if(ride>=6)g.bank=mix(g.bank,atan2f(clamp(lat,-force,force),9.81f),dt*2.8f);
 }
 if(!g.mid&&s>g.len()*(ride==2?.326f:ride==6?.298f:.428f)){g.mid=true;g.say(1);}
 if(ride==0&&g.segment<3&&s>=g.target()){
  if(abs(me.x-g.side(g.segment))>2.15f){g.finish("stamp22");return;}
  g.segment++;g.notice=1.2f;
 }
 if(ride==1){
  for(int i=0;i<10;i++){float m=100+i*113;if(old<m&&s>=m&&abs(me.x-g.side(i)*.76f)<2.26f){g.meter-=max(0.f,v-4.8f)*.061f;g.notice=1;}}
  if(g.meter<=0){g.finish("glass22");return;}
 }
 if(ride==3&&g.segment<2&&s>=g.target()){g.finish("whistle22");return;}
 if(ride==5&&s>11750&&g.cert<250/3.6f){g.finish("test22");return;}
 if((ride==2||ride==4||ride==6)&&!g.done){
  float d=abs(s-g.approach()),radius=ride==2?12:ride==4?42:32;
  bool ok=d<radius&&me.v<(ride==6?2.5f:.44f);
  if(ride==6)ok=ok&&abs(me.x+6)<19&&altitude>=10&&altitude<=24;
  g.dwell=ok?g.dwell+dt:0;
  if(ride==6)g.meter=g.dwell/3.f;
  if(g.dwell>=(ride==2?2:3)){g.done=true;g.notice=2;g.dwell=0;if(ride==2)g.fuel=.98f;}
  if(s>g.approach()+radius){g.finish(ride==2?"rpm22":ride==4?"overrun22":"hover22");return;}
 }
 if(ride<=2&&s>=g.len()){g.finish();return;}
 if(ride>=3){
  float d=g.len()-s;
  bool parked=train21()?abs(d)<(ride==5?68:46):ride==7?g.launched&&d<2450&&altitude<.1f:abs(d)<48&&altitude<.1f&&abs(me.x)<19;
  if(parked&&me.v<.46f){g.finish();return;}
  if(d<(ride==7?0:ride==5?-68:-46)){g.finish("overrun22");return;}
 }
}
