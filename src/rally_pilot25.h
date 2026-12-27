namespace Rally {
Input pilot(float pace=1.f){
 auto b=sample(a.s);float v=a.v;
 float maxV=51.f;
 for(float t=0;t<=212;t+=2){
  Pos k=sample(a.s+t);float safe=sqrtf(6.33f/(.0004f+abs(k.k)))*pace;
  if(bridge(a.s+t)>.05f)safe=min(safe,32.f);
  if(ford(a.s+t)>.1f)safe=min(safe,31.f);
  maxV=min(maxV,sqrtf(safe*safe+max(t-6.f,0.f)*13.15f));
 }
 float d=max(4.f,v*.49f),goal=sample(a.s+d).yaw-b.yaw;
 float curvature=goal/d;
 float delta=curvature*(2.56f+.0065f*v*v)-.79f*a.angle-.036f*a.x-.016f*a.side-.088f*(a.rate-v*curvature);
 float wheel=clamp(delta/(.072f+.489f/(1+v*v*.00297f)),-1.f,1.f);
 return {wheel,sat((maxV-v)*.47f+.31f),sat((v-maxV)*.77f),0.f};
}
}
