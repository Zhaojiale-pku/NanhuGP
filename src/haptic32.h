#pragma once
// XInput 左马达表现载荷和碰撞，右马达表现路感、轮滑和换挡。断开、切出和暂停时立即清零。
namespace Haptic32 {
int slot=-1;
WORD left=0,right=0;
float thud=0,ping=0,lastAir=0,light=0,mass=0,lastHit=0,fire=0;
int priorGear=1,packs=0,booms=0;
bool playing=false;
void off(){
 if(slot>=0&&pad.rumble&&(left||right)){
  XINPUT_VIBRATION none{};pad.rumble(slot,&none);
 }
 slot=-1;left=right=0;thud=ping=light=mass=lastAir=lastHit=fire=0;playing=false;
}
void update(float t){
 if(!pad.rumble||!focus||!pad.live||pad.slot31<0||Bind31::cfg.force==0){off();return;}
 if(slot>=0&&slot!=pad.slot31)off();
 const bool rally=Rally::active;
 bool active=panel==Home&&!lobby&&!help&&!archivePlay&&
  (rally?Rally::scene==Rally::Live:phase==Drive);
 bool preview=Pit31::show()&&clockT<Bind31::previewEnd;
 if(!active&&!preview){off();return;}
 slot=pad.slot31;
 float touchdown=rally?sound.flight:me.lift;
 float slip=rally?sound.slide:abs(me.drift);
 float impact=rally?sound.hit:max(0.f,wall);
 int push=rally?sound.fire28:sound.pushes;
 float dt=min(.08f,max(.001f,t));
 if(playing){
  if(impact>lastHit+.23f)thud=1;
  if(lastAir>.02f&&touchdown<.015f)thud=max(thud,.45f+.43f*sat(fire*.31f));
  if(!rally&&gear>priorGear)ping=.23f;
  if(packs!=push)ping=max(ping,.35f+.54f*sat((push-packs)*.2f));
  if(!rally&&booms!=impacts)ping=max(ping,.42f);
 }
 playing=active;
 if(touchdown>.01f)fire=max(fire,touchdown);else fire=0;
 lastAir=touchdown;lastHit=impact;priorGear=gear;packs=push;booms=impacts;
 float terrain=rally?sound.road25*.22f:0.f;
 float response=sat((sound.v-3.f)*.074f);
 float slide=sat((slip-.065f)*1.61f)*response;
 float rev=rally?sat(sound.rpm/8100.f): ::rev;
 float traction=(.08f*rev+.085f*(rally?0.f:me.padForce)+.19f*slide)*response;
 if(touchdown>.08f)traction=terrain=0;
 float nitro=rally?sound.boost28:sat(me.bottleForce*.5f);
 float slow=preview?.41f:sat(thud+.23f*nitro+terrain+.68f*traction);
 float fast=preview?.30f:sat(ping+traction+.075f*nitro+.12f*slide);
 mass=mix(mass,slow,1-expf(-dt*(mass<slow?54.f:20.f)));
 light=mix(light,fast,1-expf(-dt*(light<fast?68.f:29.f)));
 thud*=expf(-dt*14);ping*=expf(-dt*17);
 auto motor=[](float v){return WORD(v<.018f?0:roundf(sat(v*Bind31::cfg.force*.01f)*127.f)*516);};
 WORD l=motor(mass),r=motor(light);
 if(l!=left||r!=right){
  left=l;right=r;
  XINPUT_VIBRATION data{left,right};
  if(pad.rumble(slot,&data)!=ERROR_SUCCESS)off();
 }
}
}
