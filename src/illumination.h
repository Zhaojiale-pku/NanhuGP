// 灯光锚定赛道里程。当前车附近的点光源同时参与沥青、白墙与护栏着色。
void lampPositions(){
 if(raceWeather()!=3)return;
 V points[24];
 int divisions=(N+6)/12;
 float spacing=N/float(divisions);
 int first=int(floorf(me.s/spacing))-(cosf(me.yaw)<0?8:3);
 for(int i=0;i<12;i++){
  float s=(first+i)*spacing;
  for(int j=0;j<2;j++)points[2*i+j]=inGap(s)?V{0,0,-400}:road(s).pos(j?6.75f:-6.75f,1.15f);
 }
 glUniform3fv(uni("lamps"),24,&points[0].x);
}
void stripLights(){
 if(raceWeather()!=3)return;
 glUseProgram(0);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE);glDepthMask(false);
 glBegin(GL_QUADS);
 auto ribbon=[](V a,V b,V axis,float size,int tint,float alpha){
  V w=axis*size;
  color(tint,alpha);vertex(a-w);vertex(a+w);vertex(b+w);vertex(b-w);
 };
 auto tube=[&](V a,V b,V axis,int tint,float light){
  ribbon(a,b,axis,.062f,tint,.98f*light);
  ribbon(a,b,axis,.123f,tint,.34f*light);
  ribbon(a,b,axis,.255f,tint,.14f*light);
  ribbon(a,b,axis,.44f,tint,.065f*light);
 };
 for(int i=0;i<N;i++){
  auto& r=route[i];float distance=(r.p-eye).len();
  if(distance>182||inGap(i)||(course>=19&&inTunnel(i)))continue;
  auto& b=route[(i+1)%N];float pulse=showLights&&!ledPulse.empty()&&phase!=Menu?ledPulse[i/12].glow(elapsed):0;
  float intensity=sat((182-distance)/62)*(.39f+.32f*pulse);
  for(int side:{-1,1}){
   int tint=side<0?0x00caff:0xff1563;
   V a=r.pos(side*7.049f,.938f),d=b.pos(side*7.049f,.938f);
   float f=.48f+.32f*pulse;
   tube(a,d,Z,tint,f*intensity);
   if(i%4!=0){
    float factor=(i%16<3?.98f:.6f)*intensity;
    ribbon(r.pos(side*5.86f,.058f),b.pos(side*5.86f,.058f),r.right(),.072f,tint,factor);
   }
   if(i%12==0&&distance<125){
    float h=roofed(i)?4.59f:1.72f;
    tube(r.pos(side*7.05f,.88f),r.pos(side*7.05f,h),r.right(),tint,.83f*intensity);
   }
  }
 }
 // 入口双侧灯柱和顶部导光带。留空题字和窗面，飞出走廊后可以看到下一座楼。
 for(int k=0;course!=20&&k<int(panes.size());k++){
  auto r=road(panes[k]+(k%2?.42f:-.42f));
  if((r.p-eye).len()>154)continue;
  for(int side:{-1,1}){
   int tone=side<0?0x25e8ff:0xff2374;
   tube(r.pos(side*7.34f,.14f),r.pos(side*7.34f,6.04f),r.right(),tone,1);
   tube(r.pos(side*7.34f,6.04f),r.pos(0,6.04f),Z,tone,.92f);
   if(k%2==0){
    for(float i=2.86f;i<panes[k+1]-panes[k]-.5f;i+=2.86f){
     auto p=road(panes[k]+i);
     tube(p.pos(side*7.57f,6.04f),p.pos(side*3.34f,6.04f),Z,tone,.76f);
    }
   }
  }
 }
 glEnd();glDepthMask(true);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDisable(GL_BLEND);glUseProgram(program);
}
