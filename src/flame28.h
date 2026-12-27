// 疾岚 R5 只有一根右后排气管。安装点和管线斜率取自 polo25.py，
// 绕与 shell() 相同的悬架支点做俯仰、侧倾，再把尾流带进世界坐标。
void flame28(){
 if(a.burst<=.001f||scene==Card||scene==Results||scene==Count)return;
 const float level=sat(a.burst*.2f),flash=sat(a.blast),full=ease((a.burst-3.9f)/1.1f);
 const float power=ease(a.burst*1.8f);
 const float t=scene==Replay?filmTime:elapsed+penalty+(scene==Cross?cin:0);
 auto q=sample(a.s);
 float y=q.yaw+a.angle;
 V f{cosf(y),-sinf(y),0},l{-f.y,f.x,0};
 V nose=f*cosf(a.pitch)+Z*sinf(a.pitch),roof=Z*cosf(a.pitch)-f*sinf(a.pitch);
 V left=l*cosf(a.lean)+roof*sinf(a.lean),up=roof*cosf(a.lean)-l*sinf(a.lean);
 V pivot=q.at(a.x);
 pivot.z=zAt(a.s,a.x)+a.height+a.dip+.009f*a.shake*sinf(117*elapsed)+.464f;
 V source=pivot-nose*2.116f-left*.47f-up*.145f;
 if(machine102>=2){
  const auto& m=*Works102::info[spec102().garage];
  source=pivot-nose*(m.shape.L+m.reach+.005f)-left*m.x+up*(m.z-.451f);
 }
 V axis=(up*.036f-nose).unit(),toEye=(eye-source).unit();
 V radial=axis.cross(toEye);
 radial=radial.len()>.016f?radial.unit():left;
 V screen=view.cross(Z).unit(),vertical=screen.cross(view);
 const float beat=1+.043f*sinf(42*t)+.029f*sinf(63*t+.73f);
 const float reach=power*(.69f+1.13f*level+.47f*full+.33f*flash)*beat;
 const float width=.093f+.063f*level+.037f*full+.049f*flash;
 const float light=power*(.73f+.21f*level+.14f*flash);
 // 横滑时气流相对车身弯曲。两频波动随燃气沿轴向传播，避免逐帧随机闪烁。
 auto jet=[&](float u){
  float offset=.021f*sinf(14*u-34*t)+.012f*sinf(24*u-58*t);
  float wake=clamp(a.side*.017f,-.104f,.104f);
  return source+axis*(u*reach)+left*((wake+offset)*u*u*reach)+up*((.044f+offset)*u*u);
 };
 // 保留深度测试，让车尾、车轮和山路自然遮挡喷流。仅使用本次绘制的加色混合。
 glPushAttrib(GL_COLOR_BUFFER_BIT|GL_CURRENT_BIT|GL_DEPTH_BUFFER_BIT);
 glDepthMask(false);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE);
 glUniform1i(un("group25"),5);
 glBegin(GL_QUADS);
 auto glow=[&](V p,V x,V z,int rgb,float opacity,float phase){
  color(rgb,sat(opacity));
  glNormal3f(-1,-1,phase);vertex(p-x-z);glNormal3f(1,-1,phase);vertex(p+x-z);
  glNormal3f(1,1,phase);vertex(p+x+z);glNormal3f(-1,1,phase);vertex(p-x+z);
 };
 float rim=width*(1.87f+.58f*flash);
 glow(source+axis*.065f,screen*rim,vertical*rim,0x2aafff,.65f*light,.41f);
 glow(source+axis*.049f,screen*.089f,vertical*.089f,0xecffff,.97f*light,.53f);
 for(int i=0;i<8;i++){
  float u=(i+.5f)/8,r=width*(1.28f+.92f*u);
  glow(jet(u),screen*r,vertical*r,full>.5f?0x463bff:0x147dff,
       light*(.22f+.09f*full)*(1-u*u),.07f*i+.13f*sinf(17*t-8*u));
 }
 // 低位排气在砂石路面留下局部冷光，离地后自然减弱。
 if(a.height<.66f){
  V p=jet(.38f);
  float s=a.s+(p-q.p).dot(q.f()),x=(p-sample(s).p).dot(sample(s).r());
  p.z=zAt(s,x)+.045f;
  glow(p,left*(.43f+width),nose*(.52f+.44f*reach),0x138dff,
       .26f*light*(1-ease(a.height/.66f)),.27f);
 }
 glEnd();
 // 截面的中心、半径中段、最外缘分别衰减，叠出弥散蓝焰、青色流束与蓝白的高温焰心。
 glUniform1i(un("group25"),4);
 auto ribbon=[&](int rgb,float len,float radius,float intensity,float phase){
  glBegin(GL_QUAD_STRIP);
  for(int j=0;j<=26;j++){
   float u=j/26.f,flow=u*len;
   float cell=.5f+.5f*cosf(flow*32-2.6f*sinf(t*9));
   float twist=sinf(16*u-37*t+phase)*u*.14f;
   float r=radius*(.45f+.67f*ease(u*6))*(1-.86f*ease((u-.18f)/.83f))*(.85f+.18f*cell+twist);
   V p=jet(flow)+radial*(radius*twist);
   float glowAt=light*intensity*(1-ease((u-.16f)/.84f))*(.82f+.18f*cell);
   color(rgb,0);vertex(p-radial*r);
   color(rgb,sat(glowAt));vertex(p);
  }
  glEnd();
 };
 for(int sign=0;sign<2;sign++){
  ribbon(0x244aff,1,width*1.22f,.88f,0);
  ribbon(0x12e7ff,.84f,width*.8f,.9f,.61f);
  ribbon(0xd6ffff,.47f+.11f*full,width*.55f,1.18f,1.2f);
  radial=radial*-1;
 }
 glPopAttrib();
}
