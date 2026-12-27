// 全图统一的手刹与续漂输入。按住手刹直接控制，短点后靠方向和油门续漂。
// 松开方向或反打即可退出续漂，长按后松手则立即恢复抓地。
struct DriftArc{
 float queued=0;
 float duration=0,weight=0,beta=0,overload=0;
 int side=0;
 bool active=false,latched=false;
 // 只有高速持续压入小半径弯时才积累推头。依据实际曲率与抓地计算，反向弯不继承。
 float tyreLoad(float bend,float grip,float curve){
  float pressure=sat((abs(bend)/grip-7.1f)*.19f)*sat((abs(curve)-.041f)*78.f);
  if(overload*bend<0)overload=0;
  float goal=copysignf(pressure,bend);
  overload=mix(overload,goal,1-expf(-dt*(pressure>abs(overload)?17.f:4.6f)));
  return abs(overload)*sat(abs(curve)*43.f);
 }
 void advance(float steer,float gas,float pedal,bool hand,bool contact,bool airborne){
  // 入弯前最后 220 毫秒就能点手刹。落地才建立侧向抓地，不在空中把车头硬掰过去。
  if(airborne){
   queued=max(0.f,queued-dt);
   if(hand&&abs(steer)>.18f&&pedal<.42f){side=steer>0?1:-1;queued=.22f;}
   else if(side*steer<.12f||pedal>.42f)queued=0;
   active=latched=false;duration=0;weight*=expf(-dt*5);overload=0;return;
  }
  if(!contact){*this={};return;}
  if(!hand&&queued>0&&side*steer>.17f&&gas>.22f&&pedal<.42f)latched=true;
  queued=0;
  if(hand){
   latched=false;duration+=dt;
   if(abs(steer)>.18f)side=steer>0?1:-1;
  }else{
   if(duration>0)latched=duration<=.245f&&side*steer>.21f&&gas>.22f;
   duration=0;
  }
  if(side*steer<.16f||gas<.17f||pedal>.42f)latched=false;
  active=latched||(hand&&side&&abs(steer)>.14f);
  weight=mix(weight,active?1.f:0.f,1-expf(-dt*(active?24.f:10.8f)));
  if(!active&&!hand&&weight<.002f){side=0;weight=0;overload=0;}
 }
};
// 以凌云交叉的横向速度响应为基准。所有路线沿用同一套输入和加速度曲线。
float driftAcceleration(float x,float vx,float speed,float bend,float steering,
                        float aligned,bool assisted,float curve){
 float follow=assisted?.88f:.61f;
 float lateral=steering*min(8.4f,speed*.32f)-clamp(bend*(1-follow-.10f*aligned)*.19f,-6.f,6.f);
 float predict=x+vx*.16f;
 float edge=sat((abs(predict)-2.f)/3.4f);
 if(assisted&&x*lateral>0)lateral*=1-edge;
 if(assisted&&x*bend<0)lateral-=clamp(x,-4.f,4.f)*edge*1.18f;
 if(assisted&&abs(x)>4.78f)lateral-=copysignf(sat((abs(x)-4.78f)*2)*1.4f,x);
 // 大转角时前轮随横摆回正，车身仍可向外漂移。反打不受收线限制。
 float arc=sat(abs(curve)*46.f)*aligned;
 float lock=sat((abs(predict)-2.1f)/1.84f)*arc;
 if(predict*lateral>0)lateral*=1-lock;
 if(predict*bend>0)lateral-=copysignf(2.9f*lock,x);
 float rate=steering*vx<0?9.6f:6.5f;
 return clamp((lateral-vx)*rate,-43.f,43.f);
}
