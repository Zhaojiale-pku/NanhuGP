// 位置与时间来自物理采样，而非摄像机。回放、暂停与实时比赛走同一条尾迹。
bool lookingBack26(){
 bool manual=keys['B']||pad.held(XINPUT_GAMEPAD_BACK)||(retail31&&pad.held(XINPUT_GAMEPAD_LEFT_SHOULDER));
#ifdef CHIJING_RETAIL
 return scene==Live&&(manual!=challenge32.reversing);
#else
 return scene==Live&&manual;
#endif
}
// 与轮胎模型使用相同的后轴横向速度。反打时方向盘已经回正，后轮仍可能在甩。
// 载荷只放大真实滑移，单独的手刹、起步扬尘、路面横坡均不产生侧向尘墙。
struct Slide27 {float outward,energy;};
Slide27 slide27(const Vehicle &c,float bank,float wet,float deck){
 float rear=c.side-1.51f*c.rate;
 float slip=abs(rear)/max(6.f,abs(c.v));
 float load=sat(abs(c.lean-bank)*16.5f);
 float shear=ease((slip-.021f)*6.3f);
 float throwOut=ease((abs(rear)-.25f)*.72f);
 float power=(.67f*shear+.33f*throwOut+.2f*c.slip+.35f*c.hand)
             *(.83f+.29f*load+.19f*c.gas+.12f*sat(c.acc*.15f));
 float contact=(1-ease((c.height-.015f)/.084f))*(1-ease(wet*3.5f))*(1-ease(deck*2.6f));
 return {clamp(rear*1.6f,-1.f,1.f),sat(power)*ease((c.v-3.f)/8.f)*ease(abs(rear)*1.55f)*contact};
}
void tail(){
 if(scene==Count||scene==Card||scene==Results||run.size()<3)return;
 int idx=scene==Replay?frame25:int(run.size())-1;
 float now=scene==Replay?filmTime:elapsed+penalty+(scene==Cross?cin:0);
 bool chase=scene!=Cross&&scene!=Replay&&!lookingBack26();
 V u=view.cross(Z).unit(),up=u.cross(view);
 // 用相机平面上的椭圆装载噪声。旋转椭圆而不是旋转整条尾迹。
 auto cloud=[&](V p,float width,float height,float angle,float seed){
  float c=cosf(angle),s=sinf(angle);
  V vx=(u*c+up*s)*width,vy=(up*c-u*s)*height;
  glNormal3f(-1,-1,seed);vertex(p-vx-vy);
  glNormal3f( 1,-1,seed);vertex(p+vx-vy);
  glNormal3f( 1, 1,seed);vertex(p+vx+vy);
  glNormal3f(-1, 1,seed);vertex(p-vx+vy);
 };
 glUseProgram(program25);glDepthMask(false);glEnable(GL_BLEND);
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glUniform1i(un("group25"),3);
 glBegin(GL_QUADS);
 // 长烟带、贴地卷尘和两轮独立喷流
 for(int i=min(171,idx);i>=1;i--){
  int j=idx-i;
  auto &t=run[j];auto &car=takes[j];
  float age=now-t.time;
  if(age<0||age>8.24f||t.h>.105f||car.v<1.9f)continue;
  Pos b=sample(t.s);V r=b.r(),f=b.f();
  float wet=ford(t.s),gravel=rocks(t.s),edge=sat((abs(t.x)-half(t.s)+1.38f)*.83f);
#ifdef CHIJING_RETAIL
  float mud=mud32(t.s,t.x);
  gravel=loose32(t.s);
#else
  constexpr float mud=0;
#endif
  float speed=sat((car.v-1.9f)/28);
  float drift=sat(abs(car.side)/3+car.hand*.55f+car.slip*.32f);
  float land=sat(-car.dip*9);
  float deck=bridge(t.s);
  auto slide=slide27(car,b.bank,wet,deck);
  float power=(.25f+.74f*speed+.16f*car.gas+.56f*drift+edge*.49f+land*.75f)*(.98f-.82f*deck);
  power*=sat(car.v*.13f);
#ifdef CHIJING_RETAIL
  // 雨泥只在轮后产生短尾喷雾。下方泥块层有单独的弹道。
  power*=(1-.95f*ease(mud/.54f))*(1+.39f*drift+.28f*gravel);
  slide.energy*=1-ease(mud/.49f);
#endif
  float ca=cosf(t.yaw),sa=sinf(t.yaw);
  V right=r*ca-f*sa,back=r*(-sa)-f*ca;
  float rear=t.x-sa*1.51f;
  V source=b.at(t.x)+back*1.51f;
  source.z=zAt(t.s-1.51f*ca,rear)+.14f;
  // 粗砂向外翻，遇阻力沉降。轻尘从卷边脱落后缓慢抬升，留在甩尾发生的位置。
  // 每个采样使用固定种子，回看时仍是原来那朵尘云。
  if(slide.energy>.025f&&age<5.8f&&(!chase||age<.86f)){
   float e=slide.energy,outside=slide.outward;
   float n=hash25(j,331),w=hash25(j,332),phase=fb(t.s*.133f,6);
   float roll=1-expf(-age*(2.1f+.8f*w)),spread=1-expf(-age*2.85f);
   // 轮口的砂扇只存在于尾部数米内。沿后轴抛出的两排碎屑先飞起，随后落回去。
   if(age<.47f&&e>.1f&&camera!=2){
    for(int k=0;k<4;k++){
     float v=hash25(j,443+k),grain=hash25(j,538+k);
     float t=age+v*.038f;
     float d=(.82f+(.76f+grain*.84f)*t*(4.6f+3.f*e));
     V tip=source+right*(outside*d)+back*(t*(1.1f+2.1f*grain));
     tip.z+=t*(1.6f+grain*2.11f-4.905f*t);
     float depth=(tip-eye).dot(view);
     float opacity=e*ease(t*24.f)*(1-ease(t/.48f))*(.66f+.31f*v)*ease((depth-.32f)/1.3f);
     if(opacity<.014f)continue;
     float radius=(.19f+.34f*grain+t*2.62f)*(.73f+.4f*e);
     float c=.698f+.174f*v;
     glColor4f(c,c-.107f,c-.221f,opacity);
     cloud(tip,radius,radius*(.47f+.26f*v),outside*(.19f+.59f*grain),grain+t*.15f);
    }
   }
   float drive=(1.94f+2.86f*e+speed+phase*1.71f)*spread;
   V root=source+right*(outside*.804f)+back*((.08f+.094f*w)*car.v*spread);
   root.z+=outside*.804f*(b.bank*ca-b.grade*sa);
   for(int k=0;k<2;k++){
    bool fine=k==1;
    float life=fine?3.6f+2.2f*n:.86f+.68f*w;
    if(age>=life)continue;
    float t0=age/life;
    float radius=(.42f+(fine?2.32f:1.26f)*spread+(fine?.82f:.25f)*age)*(.78f+.42f*n);
    float theta=roll*(3.45f+.9f*phase);
    float curl=fine?(.82f+.42f*n)*sinf(theta):.17f*roll;
    V p=root+right*(outside*(drive+curl))+V{-.19f,1,0}*(age*(.65f+.35f*phase));
    p.z+=fine?(.94f+.91f*phase)*(1-cosf(theta))*.76f+age*(.43f+.4f*w)
             :(.42f+.55f*w)*sinf(PI*t0);
    float depth=(p-eye).dot(view);
    float alpha=e*(fine?.44f:.76f)*(.72f+.43f*phase)*ease(age*19.f)*(1-ease(t0))*sat((depth-.54f)/1.68f);
    if(chase){
     float dx=abs((p-eye).dot(u));
     alpha*=ease((dx-.37f)/max(.63f,radius*.69f))*(1-ease(age/.86f))*1.28f;
     if(camera==2)alpha=0;
    }
    if(alpha<.005f)continue;
    float tint=(fine?.845f:.64f)+.082f*n-.043f*gravel;
    glColor4f(tint,tint-.091f,tint-.204f,alpha);
    cloud(p,radius,radius*(fine?.83f:.395f),outside*(fine?theta*.39f:.23f),w+age*.051f);
   }
  }
  for(int k=0;k<5;k++){
   float side=(k%2?1:-1),a0=hash25(j,64+k),a1=hash25(j,23+k),a2=hash25(j,172+k);
   bool fine=k>=2;
   if(k==4&&j%3!=0)continue;
   float life=wet>.4f?.72f+(a2*.34f):fine?5.9f+a0*2.33f:1.27f+a2*.86f;
   if(age>=life)continue;
   float t0=age/life;
   float hx=age*(.84f+.5f*speed),roll=1-expf(-hx*1.7f);
   float gust=(.64f+.45f*sinf(t.s*.022f)+.16f*sinf(now*.83f));
   float width=(.54f+speed*.37f+(fine?1.77f:.86f)*roll+hx*(fine?1.54f:.65f))*(.68f+.61f*a2);
   float height=width*(fine?.865f:.49f);
   if(wet>.48f){width*=.59f;height*=.74f;}
   float spread=side*(.794f+.28f*drift+roll*(.48f+1.27f*a1)+hx*(a0-.25f)*2.12f);
   V p=source+right*(spread+clamp(car.side,-7.f,7.f)*.30f*roll+slide.outward*slide.energy*roll*1.6f)+V{-.19f,1,0}*(age*gust);
   p=p+back*((fine?.09f:.18f)*car.v*roll+age*a1);
   float rise=fine?(.28f+speed*.72f+1.08f*a1)*hx+.94f*roll:roll*(.34f+.49f*a2);
   if(wet>.32f)rise=max(0.f,age*(4.6f+a1*4.3f-6.2f*age));
   p.z+=rise+.54f*land*roll;
   float z=(p-eye).dot(view);
   if(z<.39f)continue;
   float alpha=power*(fine?.246f:.63f)*sat(1-t0)*sat(1.65f-1.65f*t0)*sat((z-.45f)/2.45f);
   if(chase){
    // 追尾镜头本身在尾流中，在视线中心做渐隐，仍保留两侧扑出的尘浪。
    float dx=abs((p-eye).dot(u));
    alpha*=sat((dx-.38f)/1.23f)*.67f*sat(1-age*.95f);
    if(camera==2)alpha*=.11f;
   }
   if(alpha<.004f)continue;
   float tint=a0*.104f+.71f+.09f*roll;
   if(wet>.32f)glColor4f(.83f,.911f,.953f,alpha);
   else glColor4f(tint+.013f,tint-.048f-gravel*.041f,tint-.129f-gravel*.08f,min(.88f,alpha));
   float theta=(a0-.5f)*1.33f+side*age*(a2-.42f)*.59f;
   cloud(p,width,height,theta,a1+age*.023f);
  }
 }
 glEnd();
 // 毫秒级的近轮流线。用连续的局部流速采样两道尘浪，避免高速时两次物理记录相隔数米。
 if(a.height<.75f&&a.v>2&&scene!=Cross){
  auto b=sample(a.s);V f=b.f()*cosf(a.angle)+b.r()*sinf(a.angle),r=f.cross(Z);
  float wet=ford(a.s),w=sat(a.v/23.f),bank26=sat((abs(a.x)-half(a.s)+1.1f)*1.5f);
  float deck=bridge(a.s);auto slide=slide27(a,b.bank,wet,deck);
  float push=w*(.655f+sat(a.slip+.54f*a.hand)*.59f+a.gas*.245f+bank26*.42f+sat(-a.dip*8)*.56f)*(1-.9f*deck);
  push*=1-ease((a.height-.02f)/.1f);
  if(camera==2&&chase)push=0;
#ifdef CHIJING_RETAIL
  float wetRoad=mud32(a.s,a.x);
  push*=1-.87f*ease(wetRoad/.42f);slide.energy*=1-ease(wetRoad/.47f);
#endif
  glUniform1i(un("group25"),5);
  glBegin(GL_QUADS);
  for(int i=13;i>=0;i--)for(int side:{-1,1}){
   float t=(i+.36f)/13.6f;
   // 从后轮接地点沿车身向后连续采样。纹理按里程对流，变速时不跳相。
   float sweep=.013f*a.s+.108f*now-t*.73f;
   float noise=fb(sweep*7,side+9);
   float out=.81f+(.41f+1.47f*noise+bank26*.26f)*t;
   float e=slide.energy,outer=e*sat(side*slide.outward);
   float y=side*out+t*(clamp(a.side,-7.f,7.f)*.09f+slide.outward*e*(.51f+.94f*outer));
   float x=1.51f+4.6f*t;
   V source=b.at(a.x)-f*x+r*y;
   float ca=cosf(a.angle),sa=sinf(a.angle);
   source.z=zAt(a.s-x*ca-y*sa,a.x+y*ca-x*sa)+.11f+t*(.41f+.365f*noise+.38f*wet+outer*(1.03f+.64f*noise));
   float dep=(source-eye).dot(view);
   if(dep<=.47f)continue;
   float rad=.36f+t*(1.57f+noise*.42f+outer*.73f);
   float strength=(push*(chase?.271f:.334f)+e*.112f+outer*.38f)*(.49f+.94f*noise)*sat((dep-.43f)*.78f);
   if(chase)strength*=(camera==2?0.f:mix(1.f,ease((abs((source-eye).dot(u))-.22f)/max(rad*.82f,.7f)),e*.92f));
   if(strength<.003f)continue;
   if(wet>.44f)glColor4f(.73f,.834f,.884f,strength);
   else glColor4f(.742f+.071f*outer,.651f+.05f*outer,.548f+.021f*outer,strength);
   cloud(source,rad*(1.02f+.16f*wet),rad*(.624f+.218f*wet+.27f*outer),side*outer*t*.67f,sweep+side*.215f);
   // 后轮铲起的深色砂幕贴地，和上面的细粉有明显色差。
   if(e>.03f&&t<.71f){
    V foot=source-Z*(t*outer*(.89f+.48f*noise)+.21f*t);
    glColor4f(.548f,.428f,.307f,strength*e*(1.21f-t));
    cloud(foot,rad*.72f,rad*.262f,side*t*.24f,sweep*.78f+side*.39f);
   }
  }
  glEnd();
 }
 // 砂粒抛射，水洼时转为短寿命的水滴。
 glUniform1i(un("group25"),4);
 glBegin(GL_QUADS);
 for(int j=max(0,idx-24);j<idx;j++){
  auto t=run[j];auto &car=takes[j];float age=now-t.time;
  if(age<0||age>1.2f||car.v<8||t.h>.065f||bridge(t.s)>.44f)continue;
  auto b=sample(t.s);auto r=b.r(),f=b.f();bool wet=ford(t.s)>.14f;
#ifdef CHIJING_RETAIL
  if(mud32(t.s,t.x)>.28f)continue;
#endif
  auto slide=slide27(car,b.bank,ford(t.s),bridge(t.s));
  float e=slide.energy,ca=cosf(t.yaw),sa=sinf(t.yaw);
  V right=r*ca-f*sa,back=r*(-sa)-f*ca;
  V p=b.at(t.x)+back*1.51f;
  p.z=zAt(t.s-1.51f*ca,t.x-1.51f*sa)+.112f;
  for(int i=0;i<(wet?58:19+int(e*43));i++){
   float side=i%2?-1:1,k=hash25(j,1400+i),h=hash25(j,200+i);
   // 每颗石子在相邻轨迹采样之间独立喷出，发射时刻、竖直速度和后抛速度分开取样。
   float jitter=hash25(j,1800+i);
   float life=age-.048f*jitter;
   if(life<=0)continue;
   float outer=sat(side*slide.outward)*e;
   float vy=side*(.3f+k*6.4f)+slide.outward*(2.f*e+outer*(3.2f+3.5f*k));
   float vx=(.035f+.59f*hash25(j,750+i))*car.v,vz=(wet?7.45f:4.6f+outer*2.72f)*h;
   float dz=life*(vz-4.905f*life);
   if(dz<-.11f)continue;
   V center=p+right*(side*(.721f+.153f*hash25(j,972+i))+life*vy)+back*(life*vx-.048f*jitter*car.v);
   center.z+=dz+side*.805f*(b.bank*ca-b.grade*sa);
   float depth=(center-eye).dot(view);
   if(depth<.75f)continue;
   float w=(.003f+.012f*hash25(j,552+i))*(1+e*.26f)*ease(life*22.f);
   color(wet?0xe7f5ff:k<.43f?0x68523c:0x392f2a,sat(1-life)*.91f*sat((depth-.75f)*.6f));
   V x=u*w,y=up*(w*(wet?2.4f:1.26f));
   if(e>.07f){
    V velocity=right*vy+back*vx+Z*(vz-9.81f*life);
    // 按速度投影给飞石留短拖影，接近镜头时限制长度。
    V path=velocity-view*velocity.dot(view);
    float l=path.len();
    if(l>.1f){y=path*((w+e*min(.051f,l*.0032f))/l);x=path.cross(view)*(w/l);}
   }
   vertex(center-x+y*.29f);vertex(center+y);vertex(center+x);vertex(center-y*.62f);
  }
 }
 glEnd();glDepthMask(true);glDisable(GL_BLEND);
}
