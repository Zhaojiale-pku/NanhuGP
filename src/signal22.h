// 《云开一线》。地震救援群像改编。游戏内飞行走廊与伞降参数仅用于交互叙事。
namespace May {
using Cinema::push;using Cinema::pop;
Field::Kit cast;
vector<float> bed;
struct State{
 V p{-5730,-205,3130},v{86,0,0},door;
 V base,axis{1,0,0},walk;
 float stride=0,walkSpeed=0,head=0;bool settled=false;
 int knocks=0,lastBeat=-1;
 float beat=0,stumble=0,sway=0,hand=0;bool fDown=false,fEdge=false;
 float pulse()const{return abs(remainderf(beat-.48f,.84f));}
 int pulseIndex()const{return int(floorf((beat-.06f)/.84f));}
 bool onBeat()const{return beat>.18f&&pulse()<.247f&&pulseIndex()!=lastBeat;}
 float bank=0,yaw=0,pitch=0,local=0,air=0,open=0,link=0,signal=0,since=0;
 bool ready=false,found=false,call=false,answer=false;
 int cue=-1,cam=0;
 float ground()const{
  if(bed.empty())return 0;
  float x=clamp(p.x/15+180,0.f,359.99f),y=clamp(p.y/15+180,0.f,359.99f);
  int i=int(y)*361+int(x);
  return mix(mix(bed[i],bed[i+1],x-int(x)),mix(bed[i+361],bed[i+362],x-int(x)),y-int(y));
 }
 float agl()const{return max(0.f,p.z-ground());}
 float radius()const{return hypotf(p.x,p.y);}
 bool aligned()const{return abs(p.y)<126&&abs(p.z-3422)<64&&v.x<=102;}
 bool gate()const{return p.x>=-720&&p.x<=-240&&aligned();}
 void say(int n){cue=n;tale.voice=24+n;tale.voiceT=since=0;}
 void once(int n,float t){if(cue<n&&local>=t)say(n);}
 bool finishedLine() const{return cue<0||since>=roadVoice22[24+cue][1]/44100.f+.13f;}
} g,saved[4];
void enterStage(int i){
 jumpStage22=i;g.local=0;g.cam=0;chuteSound22=0;knock24=-1;
 if(i<4)saved[i]=g;
 if(i==1)g.say(4);
 if(i==2){g.air=0;g.door=g.p;g.say(7);}
 if(i==3){g.open=0;g.say(10);}
 if(i==4){
  if(!g.settled||(g.p-g.base).len()>9.7f){g.base={g.p.x,g.p.y,0};g.axis=g.radius()>5?(g.base*-1).unit():V{1,0,0};}
  g.v={};g.p.z=g.ground()+.94f;g.say(11);
 }
 if(i>=5){g.fDown=g.fEdge=false;g.beat=g.sway=g.stumble=g.hand=0;g.link=0;g.say(i==5?26:i==6?18:i==7?20:i==8?21:24);if(i==5){g.walkSpeed=0;g.v={};}}

}
#include "rescue23.h"
void reset(bool active){
 trial=active;phase=active?Drive:Menu;failed=false;elapsed=0;
 me=Driver{};me.id=pick;g=State{};enterStage(0);tale.voice=-1;tale.voiceT=0;
 if(active)g.say(0);
}
void fail(){phase=Finish;failed=true;tale.voice=-1;me.v=0;}
void retry(){
 int i=jumpStage22;
 if(i==0||!failed){reset(true);return;}
 // 太晚开伞或离目标过远的存点无解，回到刚出舱的状态，保留整段飞行进度。
 if(i==3&&(saved[3].agl()<166||saved[3].radius()>100+(saved[3].agl()-127)*1.38f))i=2;
 g=saved[i];phase=Drive;failed=false;tale.voice=-1;enterStage(i);
}
float visibility(){
 if(jumpStage22<2)return 1;
 return 1-eased((g.p.z-970)/610)*(1-eased((g.p.z-2700)/614));
}
}
void mayStart22(){
 using namespace May;
 oldRoute=routeId;oldStyle=style;oldHour=clockSlot;oldSky=skyType;oldSeason=season;
 if(!test){save();savePreferences();}
 lobby=false;eraPage=true;may22=true;style=1;switchWorld(23);resetGrid();num=1;
 applyClimate(1,1,1);cast.init("cloudship24.bin");
 if(bed.empty())bed=readFile<float>("valley22.bin");
 if(bed.size()!=361*361)throw runtime_error("valley");
 reset(false);
}
void mayControls22(){
 using namespace May;
 if(tap(VK_ESCAPE)||tap('Q')){home21();return;}
 if(tap('M'))music=!music;if(tap('V'))mute=!mute;
 if(tap('R')){reset(true);return;}
 if(tap('C'))g.cam=1-g.cam;
 if(trial&&phase!=Finish&&(tap('P')||(!test&&!focus&&phase==Drive))){phase=phase==Drive?Pause:Drive;return;}
 if(tap(VK_RETURN)&&(!trial||phase==Finish)){if(failed)retry();else reset(true);return;}
 if(phase!=Drive)return;
 if(jumpStage22==6&&tap('F'))g.fEdge=true;
 if(tap(VK_SPACE)||tap(VK_RETURN)){
  switch(jumpStage22){
  case 0:if(g.gate())enterStage(1);break;
  case 1:if(g.local>=3.82f){
   g.p.x-=15.13f;g.v.z=-1.6f;enterStage(2);
  }break;
  case 2:if(g.agl()<=905&&g.agl()>66)enterStage(3);break;
  case 5:if(g.local>=4){phase=Finish;tale.voice=-1;}break;
  }
 }
}
void mayStep22(){
 using namespace May;
 if(!trial||phase==Pause)return;
 if(tale.voice>=0&&(tale.voiceT+=dt)*44100>=roadVoice22[tale.voice][1])tale.voice=-1;
 if(phase!=Drive)return;
 int k=jumpStage22;
 elapsed+=dt;g.local+=dt;g.since+=dt;
 float s=g.local;
 float turn=clamp(float(keys['A']||keys[VK_LEFT])-float(keys['D']||keys[VK_RIGHT])-pad.turn,-1.f,1.f);
 float throttle=max(pad.gas,float(keys['W']||keys[VK_UP]))-max(pad.brake,float(keys['S']||keys[VK_DOWN]));
 float lift=float(keys['E']||pad.held(XINPUT_GAMEPAD_RIGHT_SHOULDER))-float(keys['Q']||pad.held(XINPUT_GAMEPAD_LEFT_SHOULDER));
 V &p=g.p,&v=g.v;
 if(k==0){
  g.once(1,3.59f);g.once(2,6.22f);
  if(p.x>-1650&&g.cue<3)g.say(3);
  v.x=clamp(v.x+dt*(throttle*4.9f-.036f*(v.x-86)),65.f,116.f);
  g.bank=mix(g.bank,-turn*.486f,dt*1.833f);
  g.pitch=mix(g.pitch,lift*.181f,dt*1.166f);
  g.yaw=clamp(g.yaw-dt*(9.81f*tanf(g.bank)/v.x+.26f*g.yaw),-.235f,.235f);
  v.y=v.x*sinf(g.yaw)+1.72f*sinf(.29f*s);
  v.z=v.x*sinf(g.pitch)+.31f*cosf(.45f*s);
  p=p+v*dt;
  if(p.x> -240||p.z<2510||p.z>3960||abs(p.y)>1450){fail();return;}
 }else if(k==1){
  // 叙事慢镜头。机体和舱内人物共享同一时基。
  p.x+=dt*v.x*.108f;
  g.once(5,3.94f);g.once(6,7.15f);
  if(s>20){fail();return;}
 }else if(k==2||k==3){
  g.air+=dt;
  if(k==2){
   g.once(8,5.17f);
   if(p.z<1250&&g.cue<9)g.say(9);
  }
  float opening=k==3?eased(s/1.92f):0;
  g.open=opening;chuteSound22=k==3?sat(1-abs(s-.61f)*1.91f):0;
  float breeze=eased(p.z/240);
  float wx=breeze*(1.68f*sinf(.0031f*p.z)+.69f);
  float wy=breeze*(2.77f*cosf(.0061f*p.z)+.77f);
  float a=1/max(1.f,hypotf(turn,throttle));
  float control=mix(11.6f,14.3f,opening);
  float response=mix(.348f,1.047f,opening);
  v.x+=((throttle*control*a+wx)-v.x)*dt*response;
  v.y+=((turn*control*a+wy)-v.y)*dt*response;
  float terminal=mix(54.3f,5.1f+2.42f*min(1.f,hypotf(throttle,turn)),opening);
  v.z+=dt*clamp(-9.81f*(1.f-v.z*v.z/(terminal*terminal)),-9.81f,27.5f);
  p=p+v*dt;
  g.bank=mix(g.bank,-turn*.341f,dt*3.68f);
  g.pitch=mix(g.pitch,throttle*.18f,dt*3.11f);
  if(k==2&&g.agl()<=66){fail();return;}
  if(k==3&&g.agl()<426&&!g.settled){
   g.base={p.x,p.y,0};g.axis=g.radius()>5?(g.base*-1).unit():V{1,0,0};g.settled=true;
  }
  if(k==3&&g.settled&&g.agl()>36){
   g.base=g.base+(V{p.x,p.y,0}-g.base)*min(1.f,dt*2.5f);
  }
  if(k==3&&g.agl()<=.945f){
   if(g.radius()>140||abs(v.z)>8.7f||hypotf(v.x,v.y)>7.6f){fail();return;}
   if((p-g.base).len()>2.4f)g.base={p.x,p.y,0};
   else g.walk={(p-g.base).dot(g.axis),(p-g.base).dot(Z.cross(g.axis)),0};
   enterStage(4);
  }
 }else if(k==4){
  g.once(12,3.32f);g.once(13,7.16f);g.once(14,11.59f);
  if(s>16.2f&&!g.call){
   g.link=sat(g.link+dt*((keys['F']||pad.held(XINPUT_GAMEPAD_A))?.482f:-.294f));
   if(g.link>=1){g.call=true;g.say(15);}
  }
  if(g.call&&g.since>=4.88f&&g.cue==15)g.say(16);
  if(g.cue==16&&g.finishedLine())enterStage(6);
 }else if(k>=6){groundStep(k,turn,throttle);
 }else{
  if(g.cue==26&&s>=3.27f&&g.finishedLine())g.say(27);
  if(g.cue==27&&s>=9.37f&&g.finishedLine())g.say(17);
  if(g.cue==17&&s>=14.26f&&g.finishedLine()){phase=Finish;failed=false;}
 }
 me.v=k<2?v.x:k>=6?g.walkSpeed:abs(v.z);me.s=max(0.f,5730+p.x);
}
void mayLook22(){
 using namespace May;
 int k=jumpStage22;V p=g.p;
 float fov=49;
 if(!trial){
  float t=clockT*.119f;
  eye=p+V{34+6*cosf(t),-48,16+7*sinf(t)};aim=p+V{0,0,3.1f};look(44,.31);return;
 }
 if(k==0){
  float h=g.yaw;
  V axis{cosf(h),sinf(h),.46f*g.pitch};
  eye=p-axis*61+V{0,-7,19};aim=p+axis*8+Z*2;
  if(g.cam){eye=p+V{26,-39,9};aim=p+Z*1.4f;}
  look(45,0,g.bank*7);return;
 }
 if(k==1){
  float t=g.local;
  if(t<3.84f){eye=p+V{-5.757f-.037f*t,-.419f,1.524f};aim=p+V{-6.69f,.033f,1.594f};}
  else if(t<7.1f){eye=p+V{-11.99f,1.53f,1.53f};aim=p+V{-9.48f,.16f,1.45f};}
  else{eye=p+V{-9.7f-2*eased((t-7)/5),-1.05f,2.05f};aim=p+V{-15.98f,0,-.35f};}
  look(t<3.84f?31:55,0,.69f*sinf(t*2));return;
 }
 if(k==2){
  float a=eased((g.air-.61f)/4.13f);
  V pos1=p+V{-6,-5.2f,-1.85f},pos2=p+V{-3.6f,-.62f,5.16f};
  eye=pos1+(pos2-pos1)*a;aim=p+V{3.9f,0,2.58f}*(1-a)+V{.31f,0,-.91f}*a;
  if(g.cam){eye=p+V{3.23f,-3.11f,.15f};aim=p;}
  float shake=.022f*sinf(g.air*29)+.013f*sinf(g.air*51);
  if(!g.cam){
   float spread=eased((g.air-5)/5)*(1-eased((g.air-14)/4));
   eye=eye+(V{7,14,-19}*spread);
   aim=aim+Z*(spread*1.1f+shake);eye.y+=.67f*sinf(g.air*.51f);
  }else{eye=p+V{.549f,0,-.321f};aim=eye+V{.48f,g.bank*.7f,-1.02f+shake};}
  fov=62+14*a+3*sinf(g.air*.42f);
 }else if(k==3){
  float t=eased(g.local/2.44f);
  eye=p+V{-3.6f-12.52f*t,-.62f-4.21f*t,5.16f+4.19f*t};
  aim=p+Z*(t*2.1f-.44f);
  if(g.cam){eye=p+V{-3.7f,-.19f,1.5f};aim=p+V{1.31f,0,-2.11f};}
  fov=58;
 }else{
  if(k>=6){reliefLook(k);return;}
  float u=k==5?1:eased(g.local/18);
  eye=p+g.axis*(4.07f-3.2f*u)+Z.cross(g.axis)*(-4.18f+1.18f*u)+Z*(1.04f-.54f*u);
  aim=p+g.axis*1.16f+Z*.361f;fov=37;
  if(k==5||phase==Finish){float a=eased(g.local/10);eye=site({1.94f-7*a,14.03f-4*a,1.58f+5.7f*a});aim=site({6.14f,17.62f,1.12f});fov=42;}
 }
 look(fov,0,k<4?g.bank*8:0);
}
namespace May {
void rescuer(V p,float heading,float fly,float opened,float roll,float pitch,float walk=0,bool simple=false){
 if(fly<.001f&&opened<.001f&&jumpStage22!=2){Field::actor24(cast,p,heading,1,Field::Idle,g.stride,abs(walk)*2,0,1,p.x*.41f+p.y*.37f);return;}
 float wing=fly*(1-opened);
 push(p,heading,roll*36,81*wing+pitch*24);
 cast.at(jumpStage22>=4?18:2,{});
 for(int d:{-1,1}){
  auto limb=[&](V a,int i,float angleX,float angleY,float bend,float hinge,float len){
   push(a,0,angleX,angleY);cast.at(i,{});cast.at(i+1,{0,0,-len},0,{1,1,1},bend,hinge);pop();
  };
  limb({0,d*.209f,.485f},3,d*(14+79*wing+125*opened),-19+walk*d*24,18*d*wing,-31-36*wing-.6f*opened,.303f);
  limb({0,d*.108f,-.009f},5,d*(6+17*wing),-4-24*opened+walk*d*34,-6*d,7+29*wing+19*opened,.408f);
 }
 pop();
 if(opened<.014f)return;
 float z=5.66f*opened;
 push(p,heading,roll*21,pitch*14);
 cast.at(7,{-.47f,0,z},0,{opened,opened,opened});
 pop();
}
void strings(V p,float t,float roll,bool other=false){
 if(t<.064f)return;
 push(p,0,roll*21);
 for(int i=0;i<=14;i+=other?7:2)for(int d:{-1,1}){
  float a=(i-7)/7.f;
  V u{.05f,copysignf(.194f,a),.48f},v{d*.48f,a*3.89f*t,t*(6.43f-1.42f*a*a)};
  V w{.014f,.009f,0};
  Stunt::quad(u-w,u+w,v+w,v-w,0xd3d3c9,70);
 }
 pop();
}
#include "village23.h"
void skyBank(){
 glUseProgram(program);mode(0);
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(false);
 // 云层先远后近绘制，跨面时淡化。
 for(int i=0;i<18;i++){
  float z=976+i*142.f;
  if(z>eye.z)continue;
  V p{eye.x,eye.y,z},r{10120,0,0},b{0,10120,0};
  Stunt::quad(p-r-b,p+r-b,p+r+b,p-r+b,0xffffff,83);
 }
 for(int i=17;i>=0;i--){
  float z=976+i*142.f;
  if(z<=eye.z)continue;
  V p{eye.x,eye.y,z},r{10120,0,0},b{0,10120,0};
  Stunt::quad(p-r-b,p+r-b,p+r+b,p-r+b,0xffffff,83);
 }
 glDisable(GL_BLEND);glDepthMask(true);
}
}
void mayDraw22(){
 using namespace May;
 int k=jumpStage22;float t=g.local;V p=g.p;
 cast.begin();
 if(k<=1||(k==2&&g.air<8)){
  V ship=k==2?g.door+V{15.13f+g.air*86,0,g.air*2.3f}:p;
  push(ship,k==0?g.yaw/D:0,k==0?g.bank/D:0,k==0?-g.pitch/D:0);
  cast.at(0,{});
  cast.at(1,{-10.31f,0,0},0,{1,1,1},0,k==0?31.f*(1-eased((p.x+1460)/620)):0.f);
  if(k==1){
   glUniform1f(uni("words23"),t<3.82f?.56f+.29f*sinf(t*19)+.14f*cosf(t*34):0);
   Field::actor24(cast,{-6.736f,.04f,.938f},-23,0,Field::Briefing);glUniform1f(uni("words23"),0);
   for(int i=0;i<13;i++)rescuer({-8.63f+(i/2)*1.359f,i%2?1.17f:-1.17f,.924f},i%2?212:154,0,0,0,.1f);
   float q=eased((t-1.18f)/10);
   Field::actor24(cast,{-9.734f-5.196f*q,.02f,.934f},180,1,Field::Idle,q*39.6f,1.73f*sin(PI*q));
  }
  pop();
 }
 vector<pair<V,float>> others;
 if(k==2||k==3){
  float f=eased(g.air/.84f);
  float axle=eased(g.air/1.27f),spread=eased((g.air-.26f)/1.14f);
  float pulse=.07f*sinf(g.air*4.9f)*expf(-g.air*.16f);
  rescuer(p,180*(1-axle)+g.pitch*17,spread,g.open,g.bank+sinf(g.air*1.29f)*.063f*(1-g.open),g.pitch+pulse);
  for(int i=0;i<14;i++){
   float lag=(i+1)*.329f;if(g.air<lag)continue;
   float q=g.air-lag,hand=i%2?1.f:-1.f,a=i*2.39996f;
   float sep=13.1f+1.97f*i;
   float drift=eased(q/9);
   float h=mix(49.f,6.9f,g.open);
   V other=p+V{lag*46*(1-drift)+cosf(a)*sep*drift,hand*(5+sep*drift+1.61f*sinf(q*.18f+a)),lag*h*eased(g.air/6)+1.9f*sinf(a)};
   float deploy=k==3?eased((g.local-lag*.433f)/1.94f):0;
   if(k==3&&t>38)other.z=max(.96f,other.z-(t-38)*.47f);
   if(other.z<1.2f)deploy=0;
   rescuer(other,0,eased(q/.78f),deploy,0,0,0,true);others.push_back({other,deploy});
  }
 }else if(k==4){
  rescuer(p,atan2f(g.axis.y,g.axis.x)/D,0,0,0,.012f);
  for(int i=0;i<14;i++){
   float a=i*2.399963f,b=6.2f+1.121f*i;
   V o=p+V{b*cosf(a),b*sinf(a),0};
   rescuer(o,180+a/D,0,0,0,0,.13f*sinf(t*5+i));
   cast.at(7,o+V{0,1.52,.092f},i*19,{.85f,.68f,.091f});
  }
  cast.at(7,p+V{-2.62,2.42,.07},53,{.85f,.61f,.078f});
 }
 if(k>=4||(k==3&&g.settled))village(k,t);
 if(p.z<1500){
  for(int j=0;j<56;j++){
   float a=.2694f+j*2.399963f;
   V q{(157+j%6*3)*cosf(a),(162+j%5*2)*sinf(a),-.19f};
   if(j%4)cast.at(13,q,29*j,{.77f,.69f,.69f});
   else cast.at(14,q,91+a/D,{.842f,.911f,.664f});
  }
  for(int j=0;j<22;j++){
   float a=.53f+j*2*PI/22;
   if(j%4)cast.at(8,{159*cosf(a),159*sinf(a),0},j*13%65-27);
   if(j<6)cast.at(9,{-68+j*15.f,147,0},7);
  }
 }
 cast.end();
 if(k==3){strings(p,g.open,g.bank);for(auto a:others)strings(a.first,a.second,0,true);}
 if(p.z<1260){
  auto &t=Field::kit;t.init("convoy24.bin");t.begin();
  // 余震先从断墙的高处抖落砖屑，沿山脚带出一串弹跳，落稳后留到转运阶段。
  if(k==8||k==9||k==5)for(int i=0;i<96;i++){
   float a=sinf(128.33f*i),b=cosf(273.57f*i);
   float age=k==8?g.local-(2.45f+.81f*(1+a)+.06f*(i%8)):6.f;
   if(age<0)continue;
   float h=2.34f+.65f*b,s=.052f+.084f*(.5f+.5f*cosf(i*18.5f));
   float fall=sqrtf(2*h/9.81f),u=max(0.f,age-fall),bounce=1.67f+.46f*a;
   float step=min(.92f,age);
   float z=max(0.f,h-4.905f*age*age)+max(0.f,u*(bounce-4.905f*u));
   float xx=i%2?18.51f+.95f*a:23+3.28f*b,yy=i%2?-3.85f-1.9f*step-.75f*b:-10.67f+.41f*a+1.74f*step;
   V stone=site({xx-step*.84f,yy,.063f+s*.43f+z});
   if((stone-eye).dot(view)>0)t.at(5+i%4,stone,i*21+step*173,{s,s*.7f,s*.56f},17+i*41+step*289);
  }
  if(k>=3)for(int j=0;j<106;j++){
   float a=j*2.4f,x=(13+j%9*4)*cosf(a),y=(10+j%7*5)*sinf(a);
   V g=site({x,y,-.043f});if(abs(y)>4&&(g-eye).dot(view)>-2)t.at(21,g,j*55,{.68f,.53f,.42f+.037f*(j%7)});
  }
  if(k>=3)for(int j=0;j<21;j++){float a=j*2.39996f;V base=site({(54+j%5*11)*cosf(a),(51+j%6*9)*sinf(a),-.22f});if((base-eye).dot(view)>-8)t.at(20,base,j%3*90+13*j,{.93f,.94f,.86f+.37f*(j%3)});}
  for(int i=0;i<93;i++){
   float a=i*2.399963f,d=145.f+(i%13)*1.96f,h=.49f+.61f*(.5f+.5f*sinf(i*73.13f));
   if(i%4&&((V{d*cosf(a),d*sinf(a),0}-eye).dot(view)>-13))t.at(i%5?17:9,{d*cosf(a),d*sinf(a),-.34f},i*41,{h,h,h*1.16f});
  }
  t.end();
 }
 if(k>=4)dust23(k,t);
 if(p.z<1740){
  for(int i=-10;i<=10;i++)for(int j=-10;j<=10;j++){
   V q{i*15.f,j*15.f,.029f};if(q.len()>155)continue;
   V x{7.5,0,0},y{0,7.5,0};int a=((j*417+i*27+34560)%5);
   Stunt::quad(q-x-y,q+x-y,q+x+y,q-x+y,a<2?0x757844:a==3?0x647244:0x817d51,74);
   if(a==3)Stunt::quad(q-x-y,q+x-y,q+x-y+V{0,.46f,.027f},q-x-y+V{0,.46f,.027f},0x775940,74);
  }
  for(int i=0;i<72;i++){
   float a=i*PI/36,b=(i+1)*PI/36;
   auto river=[&](float y,float u){return V{-420+.115f*y+27*sinf(y*.003f)+u,y,-17.5f+.012f*y};};
   float y=(i-36)*23.f;
   Stunt::quad(river(y,0),river(y,88),river(y+23,88),river(y+23,0),0x376974,77);
   if(k==3&&p.z>18&&i%3){
    auto rim=[](float a,float r){return V{r*cosf(a),r*sinf(a),.63f};};
    Stunt::quad(rim(a,137),rim(a,140),rim(b,140),rim(b,137),0xe5cf88,72);
   }
  }
  if(k>=3){
   glUseProgram(0);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(false);glBegin(GL_TRIANGLES);
   auto shade=[&](V o,float r,float length,float gain){
    o.z=.089f;
    for(int i=0;i<20;i++){
     color(0x14181a,gain);vertex(o);color(0x181711,0);
     for(int j:{i,i+1}){float c=j*PI*.1f;vertex(o+V{r*cosf(c)-.5f*length*sinf(c),length*sinf(c),0});}
    }
   };
   shade(p,1.03f,.98f,.78f*sat(1-p.z/42));
   if(k>=4){
    shade(p+V{-.628f,.55f,0},.59f,1.39f,.61f);
    if(k==4)shade(site({2.23f+8.11f*(1-eased(t/5)),.44f,0}),.96,.76,.8);
    for(V b:{V{21,0},V{26,-15},V{34,12},V{1,9},V{11.7f,18}})shade(site(b),7.9f,5.21f,.72f);
    shade(site({40,-12}),3.64f,5.2f,.62f);
    shade(site({7.34f,16.68f}),.66f,1.41f,.62f);
    if(k==9||k==5)shade(g.p,2.77f,1.2f,.71f);
    if(k==4)for(int i=0;i<14;i++){
     float a=i*2.399963f,b=6.2f+1.121f*i;
     shade(p+V{b*cosf(a)-.16f,b*sinf(a)+.19f,0},.68,1.32,.78);
    }
   }
   glEnd();glDepthMask(true);glDisable(GL_BLEND);
  }
 }
 skyBank();
}
void mayUI22(){
 using namespace May;
 int k=jumpStage22;
 const int ink22=0x07161e,sand22=0xf2ca80,dim22=0xbcd1da,fresh22=0x8ee5d2;
 auto attr=[&](){label("source22",68,868,13,dim22);};
 if(!trial||phase==Finish){
  fade(-80,-90,1270,1230,ink22,.97,.014);
  fade(-60,550,1810,419,ink22,.0,.96,true);
  rect(81,113,48,4,sand22);label("mayPlace",152,103,22,sand22);
  label(!trial?"launch5":failed?id("mayPhase",k):"mayPhase5",76,186,!trial?96:68,white);
  if(!trial){
   label("mayHistory",82,367,26);label("mayAdapt",82,422,20,dim22);
   label("mayMission",82,568,24,sand22);label("mayHelp",82,633,20);
   rect(81,715,369,71,sand22,.98,11);label("mayStart",268,739,24,ink22,.5f);
  }else{
   label(failed?id("mayLost",min(k,3)):"mayEnd",82,342,33,sand22);
   if(!failed){label("mayDedicate",82,446,24,white);label("mayAdapt",82,499,19,dim22);}
   label(failed?"mayRestart":"mayRepeat",82,751,25,white);
  }
  attr();return;
 }
 if(phase==Pause){rect(-80,-100,1910,1200,ink22,.71);label("pause22",800,427,36,white,.5);return;}
 if(k==2){
  float fog=1-visibility();
  if(fog>.001f)rect(-95,-95,1870,1110,0xc5d1d6,fog*(.39f+.055f*sinf(g.air*3)));
 }
 fade(-95,-39,1810,239,ink22,.91,.0,true);fade(-95,644,1800,311,ink22,.0,.9,true);
 label("mayPlace",68,49,18,sand22);label(id("mayPhase",k),67,96,34,white);
 int pass=k==5?9:k>5?k-1:k;
 for(int i=0;i<10;i++)rect(68+i*39,160,34,4,i<=pass?sand22:dim22,i<=pass?1:.36);
 if(k<4){
  auto meter=[&](string tag,float x,float n,int c){label(tag,x,50,17,dim22,1);digits(to_string(int(roundf(n))),x,89,39,c,1);};
  if(k!=1)meter(k==0?"mayProgress":"mayAim",1050,k==0?max(0.f,-g.p.x-720):g.radius(),sand22);
  meter(k==0?"mayShift":"mayAlt",1270,k==0?abs(g.p.y):g.agl(),white);
  meter("mayAsl",1518,g.p.z+1577,white);
 }
 string help,prompt;
 if(k==0){
  help="mayHelp";prompt=g.gate()?"mayAlign":g.p.z<3358?"mayLow":g.p.z>3486?"mayHigh":g.p.y>125?"mayTurnRight":g.p.y< -125?"mayTurnLeft":g.v.x>102?"maySlow":"mayAimOk";
  rect(507,176,586,54,ink22,.58);label("mayTarget",800,192,20,white,.5);
  float y=clamp(-g.p.y*.54f,-225.f,225.f),z=clamp((g.p.z-3422)*.374f,-105.f,105.f);
  rect(693,345,214,2,white,.44);rect(800,323,2,47,white,.56);rect(769+y,343+z,63,5,sand22);
  digits(to_string(int(g.v.x*3.6)),1403,747,36,white,1);label("speed",1418,764,17,dim22);
 }else if(k==1){
  prompt=g.local<3.82f?"mayWait":"mayReady";help="mayWind";
  rect(609,784,382,3,dim22,.34);rect(609,784,382*sat(1-g.local/20),3,sand22);
 }else if(k==2||k==3){
  float r=g.radius(),scale=69/max(148.f,r);
  rect(1329,568,188,186,ink22,.62);rect(1422,574,1,174,dim22,.3);rect(1336,661,174,1,dim22,.3);
  rect(1414,652,18,18,sand22,.95);rect(1417-g.p.y*scale,655-g.p.x*scale,12,12,white);
  label("mayMap",1422,771,18,white,.5);
  label("maySink",68,714,17,dim22);digits(to_string(int(-g.v.z)),68,753,35);
  help=k==2?"mayPrep":"maySteer";
  prompt=k==2?(g.agl()<=905?"mayDeploy":"mayDeploySoon"):r<132?"mayLock":abs(g.p.y)>abs(g.p.x)?(g.p.y>0?"mayRight":"mayLeft"):(g.p.x>0?"mayDescent":"mayUp");
 }else if(k==4){
  if(g.local>16.2f&&!g.call){prompt="mayRadio";rect(558,793,484,5,dim22,.31);rect(558,793,484*g.link,5,sand22);}
  else if(g.call)prompt="mayWait";
 }else if(k>=6){
  float m=distanceTo(k);
  help=k==9?"mCarry":"mWalk";prompt=k==8&&g.local>2.4f&&g.local<4.6f?"mQuake":id(m<2.2f?"mWork":"mGo",k);
  if(k==6&&m<2.2f){
   prompt=g.cue!=19?"knockListen":g.stumble>0?"knockAgain":"knockNow";
   for(int j=0;j<3;j++){
    int col=j<g.knocks?fresh22:j==g.knocks&&g.onBeat()?sand22:dim22;
    float w=j==g.knocks?42*(1-g.pulse()/.42f):j<g.knocks?35:14;
    rect(710+65*j,673,50,11,ink22,.77f,2);
    rect(735+65*j-w*.5f,675,w,7,col);
   }
  }
  if(k==7&&m<2.2f){
   prompt="beat24";rect(618,675,364,9,ink22,.74f);rect(730,675,140,9,fresh22);
   rect(796+176*sinf(g.local*3.69f),670,8,19,sand22);
  }
  if(k==9){
   label("weight24",69,704,18,dim22);rect(69,738,201,7,ink22,.84);
   rect(69,738,201*sat(g.sway),7,g.sway>.7f?0xf38d48:fresh22);
   if(g.stumble>0)prompt="turn24";
  }
  label("mDist",1521,57,18,dim22,1);digits(to_string(int(ceil(m))),1518,94,37,sand22,1);
  V f=facing(k),r=Z.cross(f);auto plot=[&](V q,float width,int c){
   V d=q-g.walk;rect(1418-d.dot(r)*3-width/2,413-d.dot(f)*3-width/2,width,width,c,.98,2);
  };
  rect(1298,271,241,287,ink22,.72,9);plot(g.walk,12,white);
  for(int j=0;j<20;j++)plot(g.walk+(beacon(k)-g.walk)*(j*.05f),3,dim22);
  plot(goal(k),10,sand22);plot(beacon(k),15,fresh22);plot(g.walk,10,white);
  rect(558,793,484,5,dim22,.31);rect(558,793,484*g.link,5,sand22);
 }else{prompt="mayStop";help="maySkip";}
 if(!prompt.empty()){
  bool active=(k==0&&g.gate())||(k==2&&g.agl()<=905)||k==1||k>=4;
  rect(546,704,508,65,ink22,.7,7);
  label(prompt,800,723,26,active?sand22:fresh22,.5);
 }
 if(!help.empty())label(help,800,810,19,white,.5);
 if(tale.voice>=24){
  float a=sat(g.since*5)*sat((roadVoice22[tale.voice][1]/44100.f-g.since)*7);
  rect(280,605,1040,60,ink22,.54*a);label(id("mvoice",tale.voice-24),800,622,26,white,.5,a);
 }
 label("mayFoot",1523,867,14,dim22,1);attr();
}
