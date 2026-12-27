// 双侧点阵屏与烟花直接绘入三维场景，保留遮挡和深度测试。
void ledPanels(){
 if(!showLights||phase==Menu||ledPulse.empty())return;
 glUseProgram(program);glActiveTexture(GL_TEXTURE0);static GLuint sets[2]={};auto&stageInk=sets[onStage33()];
 if(!stageInk)stageInk=tex(0,2048,2048,GL_RGB,GL_UNSIGNED_BYTE,GL_RGB8,readFile<char>(onStage33()?"sea-led21.bin":"led21.bin").data(),true);
 glBindTexture(GL_TEXTURE_2D,stageInk);Guard31::anisotropy(8.f);
 glUniform1f(uni("filmTime"),elapsed);
 auto ink=terminal();
 for(int pass:{31,32}){
  mode(pass);
  if(pass==32){glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE);glDepthMask(false);}
  glBegin(GL_QUADS);
  for(int k=0;k<int(ledPulse.size());k++){
   int first=12*k;
   if(first+12>=N||(route[first+6].p-eye).len()>169)continue;
   bool tunnel=inTunnel(first+6);
   if(course>=19&&inTunnel(first+6,8))continue;
   if(!tunnel&&(k%9==6||k%9==7||k%9==8))continue;
   if(inGap(first)||inGap(first+6)||inGap(first+12)||(!tunnel&&roofed(first+6)))continue;
   auto pulse=ledPulse[k];float age=elapsed-pulse.time;
   if(pass==32&&age>1.3f)continue;
   for(int side:{-1,1}){
    if(!tunnel&&side*route[first+6].curve<-.011f)continue;
    int col=side<0?ink.main:ink.speed;
    int motif[]={0,5,2,3,6,1,4,7,0};
    int type=motif[(k/2+(side==1?3:0))%9];if(fieldMap()&&(type==2||type==3))type+=4;
    color(col);
    for(int j=0;j<12;j++){
     auto pt=[&](int m,int top){
      auto r=route[first+m];
      float u=m/12.f;
      // w 的符号控制文字方向。车手从左右两面看到的字都从左向右排。
      glTexCoord4f(side>0?1-u:u,top,pulse.phase(elapsed,u),side*(type+.1f));
      if(pass==31)vertex(r.pos(side*7.265f,top?(tunnel?2.81f:2.47f):.93f));
      else vertex(r.pos(side*(top?6.85f:3.52f),.043f));
     };
     pt(j,0);pt(j+1,0);pt(j+1,1);pt(j,1);
    }
   }
  }
  glEnd();
 }
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDisable(GL_BLEND);glDepthMask(true);glBindTexture(GL_TEXTURE_2D,signs);mode(0);
}
float flashEnergy(){
 float f=0;
 for(auto &b:skyShows)for(int n=0;n<4;n++){
  float life=elapsed-b.at-burstAt[n];
  if(life>=0&&life<=.5f)f=max(f,expf(-life*7.2f));
 }
 return f;
}
void paintGlow(){
 float shine=0;
 if(showLights&&phase!=Menu&&!ledPulse.empty()){
  auto p=ledPulse[int(localS(me.s)/12)];
  shine=p.glow(elapsed);
 }
 float burst=showLights&&phase!=Menu&&!inTunnel(me.s)?flashEnergy():0;
 glUniform3f(uni("showGlow"),.19f*shine+burst*.68f,.11f*shine+burst*.43f,.25f*shine+burst*.25f);
}
void fireworksDraw(){
 if(!showLights||phase==Menu||skyShows.empty()||inTunnel(me.s))return;
 glUseProgram(0);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE);glDepthMask(false);
 V side=view.cross(Z).unit(),up=side.cross(view);
 glBegin(GL_QUADS);
 // 以朝向镜头的窄四边形描出连续轨迹，远近使用相同的世界空间抛物线。
 auto stroke=[&](V a,V b,float size,int tint,float power){
  V d=(b-a).cross(view).unit()*size;
  color(tint,sat(power));vertex(a-d);vertex(a+d);
  color(tint,sat(power*.57f));vertex(b+d);vertex(b-d);
 };
 auto spark=[&](V p,float radius,int tint,float brightness){
  if(raceWeather()==3)brightness*=.84f;
  for(int j=0;j<3;j++){
   float h=radius*(j==0?1.f:j==1?2.74f:6.3f);
   V a=side*h,b=up*h;
   color(j==0&&brightness>.95f?0xfff4e2:tint,sat(brightness*(j==0?1.f:j==1?.34f:.072f)));
   if(j==0){vertex(p+a);vertex(p+b);vertex(p-a);vertex(p-b);}
   else for(int k=0;k<6;k++){
    color(tint,sat(brightness*(j==1?.53f:.129f)));vertex(p);vertex(p);
    color(tint,0);for(int m:{k,k+1})vertex(p+a*cosf(PI*m/3)+b*sinf(PI*m/3));
   }
  }
 };
 for(auto &ev:skyShows){
  float seconds=elapsed-ev.at;if(seconds<0||seconds>3.7f)continue;
  // 车头过线后，第一对在护栏边立刻起爆，其余沿行驶方向向前接力。
  for(int stage=0;stage<6;stage++){
   float s=ev.gate+ev.dir*(3.f+stage*16);
   float age=seconds-stage*clamp(11.f/(ev.velocity+24),.036f,.096f);
   if(age<0||age>.89f||inGap(s)||roofed(s))continue;
   auto ramp=road(s);
   if((ramp.p-eye).dot(view)<-4)continue;
   for(int hand:{-1,1}){
    V base=ramp.pos(hand*7.08f,1.17f);
    float power=sat(1.f-age*3.7f);
    if(power>0)spark(base,.24f,0xff942e,power);
    for(int i=0;i<48;i++){
     float q=.5f+.5f*sinf((i+stage*14)*64.37f+hand*33);
     float t=age-.19f*(i/48.f);if(t<0||t>.47f+.22f*q)continue;
     V kick=ramp.right()*(hand*(.18f+q*3.3f))+ramp.forward()*(4.7f*sinf(i*58.3f))+Z*(9.f+10.f*q);
     auto pos=[&](float h){return base+kick*h-Z*(14.7f*h*h);};
     V tip=pos(t);
     float a=sat((.47f+.22f*q-t)*5.6f);
     int tint=i%5==0?0xfff8ce:0xffae40;
     stroke(tip,pos(max(0.f,t-.062f)),.023f,tint,a*.85f);
     spark(tip,.028f+.019f*q,tint,a*.92f);
    }
   }
  }
  for(int j=0;j<4;j++){
   constexpr float fuse[]={0,.144f,.28f,.47f};
   float delay=fuse[j],flight=burstAt[j]-delay,t=seconds-delay;
   if(t<0||t>flight+2.32f)continue;
   float sideSign=(j%2?1.f:-1.f)*ev.dir;
   // 让火箭从前方左右两侧升空。在过线时确定世界位置，不随镜头漂移。
   float travel=ev.velocity*(burstAt[j]+.11f);
   auto r=road(ev.gate+ev.dir*travel);
   V f=r.forward()*ev.dir;
   V start=r.pos(sideSign*(10.f+2*j),1.14f)+f*(31.f+6*j);
   start.z=max(.9f,start.z);
   V center=r.pos(sideSign*(j==3?5.f:j==2?14.f:30.f),23.f+j*3.8f)+f*(83.f+6*j);
   center.z=max(center.z,start.z+15.f);
   if((center-eye).dot(view)<-45)continue;
   const int palette[]={0xff8934,0x10e6ff,0xff1c53,0xffce58,0x36ffb3,0xb050ff};
   int seed=ev.number*41+j*67+course*11;
   int hue=palette[(ev.number*5+course*2+j*5)%6];
   auto rocket=[&](float q){return start+(center-start)*q+Z*(5*q*(1-q));};
   if(t<flight+.19f){
    V last=rocket(min(1.f,t/flight));
    if(t<flight)spark(last,.38f,hue,1);
    for(int k=1;k<=22;k++){
     float h=t-.013f*k;if(h<0)break;
     V a=rocket(min(1.f,h/flight));float intensity=(1-k/23.f);
     stroke(last,a,.11f,0xffeba9,intensity);stroke(last,a,.37f,hue,.28f*intensity);
     if(k%2==0)spark(a+side*(.27f*sinf(k*8.f)),.066f,hue,intensity);
     last=a;
    }
   }
   float age=t-flight;
   if(age<=0)continue;
   float hot=expf(-age*7.4f);
   if(hot>.014f){spark(center,2.35f+age*4,hue,hot);spark(center,8+age*8,hue,hot*.14f);}
   V cross=r.right();
   // 内层双色星团在主花冠后展开，六处侧芽再延迟点燃。
   if(age>.12f&&age<1.72f){
    float u=age-.12f;
    for(int k=0;k<64;k++){
     float a=k*2.399963f+seed*.17f,phase=a+.06f*u;
     float radius=(1-expf(-2.9f*u))*(8.6f+3.2f*sinf(5*phase));
     V axis=cross*cosf(phase)+Z*sinf(phase)+f*(.31f*sinf(k*15.12f));
     V point=center+axis*radius-Z*(4.1f*u*u);
     int tint=k%3?palette[(j+ev.number+2)%6]:0xffd591;
     float intensity=sat(u*12)*sat((1.6f-u)*1.4f);
     spark(point,.166f,tint,intensity);
     stroke(point,point-axis*min(radius,.36f+1.24f*expf(-u*4)) +Z*(.25f*u),.067f,tint,.68f*intensity);
    }
   }
   if(j==1||j==3)for(int m=0;m<6;m++){
    float v=age-.42f-.045f*(m%3);if(v<0||v>1.58f)continue;
    float angle=seed*.05f+m*PI/3;
    V bud=center+(cross*cosf(angle)+Z*sinf(angle))*16.f;
    for(int k=0;k<22;k++){
     float w=k*2.4f+m,L=5.6f+1.9f*cosf(k*35);
     V d=cross*cosf(w)+Z*sinf(w)+f*(.4f*sinf(3*w));
     auto tail=[&](float t){return bud+d*(L*(1-expf(-2.93f*t)))-Z*(6.4f*t*t);};
     float strength=sat((1.58f-v)*1.1f)*(.76f+.24f*cosf(45*v+k));
     V p=tail(v);int color=k%3==0?0xff9442:0xffdd87;
     spark(p,.165f,color,strength);
     stroke(p,tail(max(0.f,v-.17f)),.061f,color,.79f*strength);
    }
   }
   // 球形牡丹、金色垂柳和环形次级花冠。固定种子使暂停、慢放与逐帧回看一致。
   for(int k=0;k<179;k++){
    if(k<29){
     // 双相金柳，亮点沿着重力曲线分裂。
     float u=k*2.39996f+seed*.14f;
     V ray=(cross*cosf(u)+Z*sinf(u)+f*(.22f*cosf(u*11)))*(j==3?39.f:32.f);
     auto plume=[&](float x){return center+ray*(.785f*(1-expf(-1.88f*x)))+Z*(3*x-7.3f*x*x);};
     for(int h=0;h<11;h++){
      float a=age-h*.047f;if(a<=0)break;
      float power=sat((1.53f-age)*1.92f)*(1.f-.081f*h);
      stroke(plume(a),plume(max(0.f,a-.049f)),.15f,h<2?0xfffff0:0xffad4d,power);
      if(h%2==0)spark(plume(a),.176f,0xffcf71,power*.94f);
     }
    }
    float a=k*2.399963f+seed*.21f;
    float q=.5f+.5f*sinf(k*71.2f+seed),v=1-2*(k+.5f)/179;
    bool ring=j==2&&k%2==0;
    float span=sqrtf(max(0.f,1-v*v));
    V axis=ring?cross*cosf(a)+Z*sinf(a):cross*(span*cosf(a))+f*(span*sinf(a))+Z*v;
    float life=(j==3?1.55f:1.08f)+q*.59f;
    if(age>=life)continue;
    float speed=(j==3?38:32)+q*14;
    if(ring)speed=43;
    V velocity=axis*speed+Z*(j==3?3.5f:1.9f);
    auto path=[&](float h){return center+velocity*((1-expf(-1.26f*h))*.794f)-Z*(4.95f*h*h);};
    float power=(raceWeather()==3?.74f:.96f)*sat((life-age)*2.9f)*(.8f+.2f*sinf(age*31+k));
    int c=j==3?0xffae43:ring?0x7cfff6:k%7?hue:0xfff6c0;
    V tip=path(age);spark(tip,.173f+.101f*q,c,power);
    for(int n=1;n<=5;n++){
     float h=age-(j==3?.088f:.051f)*n;
     V prev=path(max(h,0.f));
     float strength=power*(1.f-.163f*n);
     stroke(tip,prev,.142f,c,strength);stroke(tip,prev,.342f,c,.26f*strength);
     if(k%2==0&&h>.01f){
      float twinkle=.5f+.5f*cosf(age*29+k*51+n*12);
      spark(prev+cross*(.31f*sinf(k*11+n*45)),.055f+.083f*twinkle,n<3?0xfff2d4:0xffa544,strength*twinkle);
     }
     if(h<=0)break;
     tip=prev;
    }
   }
  }
 }
 glEnd();glDepthMask(true);glDisable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glUseProgram(program);
}
