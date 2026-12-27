// 阵雨只出现在牧场。相机前方的有限雨丝与场景共用深度，保留弯心和路书的清晰视野。
#ifdef RALLY32_TEST
bool rainTestOff32=false;
#endif
void rain32(bool menu,float lens){
#ifdef RALLY32_TEST
 if(rainTestOff32)return;
#endif
 if(ss||menu||scene==Card||scene==Results||scene==Hold||wreck28.active)return;
 float rain=shower32(a.s)*Bind31::motion();
 if(rain<.025f)return;
 V x=view.cross(Z).unit(),y=x.cross(view);
 float now=scene==Replay?filmTime:elapsed+(scene==Cross?cin:0);
 float viewH=tanf(lens*D*.5f),viewW=viewH*float(W)/H;
 float speed=sat(abs(a.v)/48);
 float wind=.111f+.045f*sinf(.68f*now);
 auto wrap=[](float v){return v-floorf(v);};
 glPushAttrib(GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT|GL_ENABLE_BIT);
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(false);
 glUniform1i(un("group25"),4);
 glBegin(GL_QUADS);
 for(int i=0;i<2630;i++){
  float layer=hash25(i,71);
  float u=wrap(hash25(i,37)-wind*now*(.7f+.34f*layer))*2-1;
  float v=wrap(hash25(i,23)-now*(.39f+.82f*layer))*2-1;
  float aperture=ease((abs(u)-.34f)/.35f+max(0.f,abs(v)-.32f)*1.66f);
  if(aperture<.022f)continue;
  float fade=ease((1-abs(u))*8)*ease((1-abs(v))*8);
  float alpha=(.087f+.246f*layer)*aperture*fade*rain;
  if(alpha<.009f)continue;
  float dist=3.17f+25*(1-layer);
  V p=eye+(view+x*(u*viewW)+y*(v*viewH))*dist;
  V along=x*(-wind+.71f*speed*u)+y*(-1.f+.81f*v*speed);
  V delta=along*(dist*viewH*(.008f+.019f*layer+.021f*speed));
  V width=x*(dist*viewH*.0012f);
  glColor4f(.74f,.84f,.95f,alpha*.48f);vertex(p-width);vertex(p+width);
  glColor4f(.78f,.87f,.97f,alpha);vertex(p+delta+width);vertex(p+delta-width);
 }
 glEnd();glPopAttrib();
}
