// 玻璃用同一组随机种子分割，暂停和回看时碎片不会换形。
void windows(){
 if(panes.empty())return;
 glUseProgram(0);glEnable(GL_BLEND);glDepthMask(false);
 for(int j=0;j<int(panes.size());j++){
  for(int deck=0;deck<(course==20?3:1);deck++){
  auto r=road(panes[j]);auto hit=smashed[j];r.p.z+=deck*6.6f;
  if(course==20&&deck!=me.deck)hit=Break{};
  float age=elapsed-hit.time;
  if((r.p-eye).len()>145|| (hit.time>=0&&age>1.28f))continue;
  auto point=[&](float x,float z,float y=0){return r.pos(x,z)+r.forward()*y;};
  if(hit.time<0){
   float fade=.14f+.86f*sat((48.f-(r.p-eye).len())/37.f);
   glBegin(GL_QUADS);
   for(int i=-4;i<4;i++){
    float x=i*1.82f;
    color(0x357596,fade*(.17f+.018f*(i&1)));vertex(point(x,0));vertex(point(x+1.82,0));
    color(0xbbe7fe,.31f*fade);vertex(point(x+1.82,5.6));vertex(point(x,5.6));
    color(0xaff1ff,.68*fade);vertex(point(x,0));vertex(point(x+.04,0));vertex(point(x+.04,5.6));vertex(point(x,5.6));
    for(float k:{.05f,.3f}){
     color(0xe8faff,fade*(k<.1?.29:.12));
     vertex(point(x+k,3));vertex(point(x+k+.13,3));vertex(point(x+1.41+k,5.5));vertex(point(x+1.30+k,5.5));
    }
    for(float h:{1.04f,1.16f,3.98f}){
     color(0xf7ffff,.73*fade);vertex(point(x,h));vertex(point(x+1.82,h));vertex(point(x+1.82,h+.043));vertex(point(x,h+.043));
    }
   }
   glEnd();continue;
  }
  unsigned seed=98811+j;
  auto rnd=[&](){seed=1664525*seed+1013904223;return float(seed>>8)/16777216;};
  glBegin(GL_TRIANGLES);
  for(int i=0;i<456;i++){
   float x=14.2f*rnd()-7.1f,z=5.34f*rnd()+.1f;
   float t=age-.009f*abs(x-hit.x),d=x-hit.x;
   if(t<0)t=0;
   float power=expf(-.22f*abs(d));
   float h=z+t*(rnd()*8-3+power*2)-10*t*t;
   float off=x+t*(d*power*3.7f+7*rnd()-3.5f);
   float f=t*hit.v*(.34f+power*(.42f+.64f*rnd()));
   float a=rnd()*6.28f+t*(35*rnd()-15),b=rnd()*6.28f+t*(48*rnd()-24);
   float w=.036f+.37f*powf(rnd(),2.f),l=w*(.32f+rnd()*.78f);
   V center=point(off,h,f),u=(r.right()*cosf(a)+Z*sinf(a))*w,v=((r.right()*(-sinf(a))+Z*cosf(a))*cosf(b)+r.forward()*sinf(b))*l;
   if(h<0||(center-eye).len()<.86f)continue;
   float alpha=(raceWeather()==3?.74f:1.f)*min(1.f,(1.28f-age)*2.14f)*(.87f-.4f*sat(age*2));
   color(cosf(b)>.49?0xfff2cf:0xb1dffc,alpha*.83f);vertex(center+u);
   color(0xe9fcff,alpha*.93f);vertex(center+v);
   color(0x4487ab,alpha*.45f);vertex(center-u*.7f-v*.49f);
   color(0xffffff,alpha);vertex(center+u);vertex(center+v);vertex(center+v*.88f);
  }
  glEnd();
  }
 }
 glDepthMask(true);glDisable(GL_BLEND);
}
