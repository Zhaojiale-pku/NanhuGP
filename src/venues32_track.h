// 柏油、沿线排水槽、护栏与桥梁。与车辆物理共用逐米的路心、横坡、断桥边界。
// 海底舱和有盖桥段优先保证驾驶净空，不在飞跃弧里放实体横梁。
// 水族舱按原始交叠净空逐段放置，起点跨圈的一段保持为同一舱。
struct Pod {int first,last;};
vector<Pod> pods;
vector<float> ceiling;
vector<unsigned char> blue;
void scanAquarium(){
 pods.clear();ceiling.assign(N,0);blue.assign(N,0);
 if(id==2)pods={{-62,233},{973,1670},{1915,2280}};
 if(id==6)pods={{113,728},{1490,1599},{1731,2104},{2680,2902},{3422,3874}};
 if(id==8)pods={{-118,224},{495,1215},{1546,2105},{2234,2391}};
 if(id==18)pods={{38,1944},{2217,2483},{2524,3250},{3520,4155},{4414,4829}};
 for(auto pod:pods)for(int i=pod.first;i<=pod.last;i++)blue[wrap(i)]=1;
 auto structures=pods;
 for(auto [a,b]:tunnels)structures.push_back({a,b});
 for(auto pod:structures)for(int i=pod.first;i<=pod.last;i++){
  // 凸起顶舱向低处平滑接续，空间覆盖起飞和落地两侧的追尾机位。
  float h=0;
  for(int j=-38;j<=38;j++)h=max(h,route[wrap(i+j)].p.z+survey.launch(i+j)-route[wrap(i)].p.z-.235f*abs(j));
  ceiling[wrap(i)]=h;
 }
}
bool covered(int s){
 return survey.pane[wrap(s)]||inTunnel(s);
}
void parapet(int s,const Section& a,const Section& b,float side){
 auto strip=[&](float x,float z,float y,float h,int colour,Material m=Steel,float ao=1){
  Tex t{float(s),z,side,ao},u{float(s+1),z,side,ao},v{float(s+1),h,side,1},w{float(s),h,side,1};
  mesh.quad(a.pos(x*side,z),b.pos(x*side,z),b.pos(y*side,h),a.pos(y*side,h),colour,m,t,u,v,w);
 };
 const int iron=palette.metal;
 strip(7.06f,-.14f,7.06f,.16f,0x777c7f,Concrete,.60f);
 strip(7.06f,.16f,7.50f,.16f,0xa8a9a5,Concrete);
 strip(7.50f,.16f,7.50f,-.82f,0x686f75,Concrete);
 strip(7.12f,.28f,7.12f,.79f,palette.rail,Barrier,.59f);
 strip(7.12f,.79f,7.28f,.83f,palette.rail);
 strip(7.28f,.83f,7.28f,.28f,iron);
 strip(7.14f,.99f,7.14f,1.088f,iron,Steel,.79f);
 strip(7.14f,1.088f,7.32f,1.088f,palette.rail);
 strip(7.32f,1.088f,7.32f,.99f,iron);
 if((s+int(side)*4)%16<9)
  strip(7.128f,.996f,7.128f,1.047f,palette.accent,Line);
 if(s%4==0){
  V x=a.right(),y=a.forward();
  mesh.block(a.pos(7.39f*side,.595f),x*.064f,y*.078f,Z*.48f,iron);
  mesh.block(a.pos(7.35f*side,1.046f),x*.105f,y*.078f,Z*.047f,iron);
  if(s%12==0){
   mesh.block(a.pos(7.19f*side,.84f),x*.099f,y*.039f,Z*.137f,0x414852);
   mesh.block(a.pos(7.185f*side,.847f),x*.075f,y*.042f,Z*.095f,side>0?0xff8051:0xffeeca,Light);
  }
 }
}
void pylon(int s,const Section& a){
 if(a.p.z-palette.water<5||!survey.clear(a.p,12.3f,s,30))return;
 V x=a.right(),y=a.forward(),head=a.p-Z*1.4f,foot={head.x,head.y,palette.water-2.f};
 V d=x*5.9f+Z*(5.9f*a.bank);
 mesh.block(head,d,y*1.27f,Z*.53f,0x888984,Concrete);
 mesh.block((head+foot)*.5f,x*1.9f,y*1.08f,(head-foot)*.5f,0x898e8b,Concrete,false);
 mesh.block(foot+Z*2.78f,x*2.68f,y*1.8f,Z*.93f,0x575c60,Concrete);
 for(int side:{-1,1}){
  V v=head+d*(.85f*side);
  mesh.beam(v,head-Z*min(4.f,(head-foot).z*.5f),.58f,0x848989,Concrete,1.6f);
  mesh.block(v+Z*.57f,x*.38f,y*.89f,Z*.19f,0x29333b);
 }
}
void lipMarker(int s,bool takeoff){
 auto& a=route[wrap(s)];
 V x=a.right()+Z*a.bank,y=a.forward()+Z*a.slope;
 for(int side:{-1,1}){
  V base=a.pos(side*7.54f);
  float height=!takeoff&&id==7?1.28f:1.94f;
  mesh.block(base+Z*height,x*.12f,y*.13f,Z*height,0x253543);
  int tone=takeoff?palette.secondary:palette.accent;
  glow(base+Z*(height*1.38f),tone,2.35f,.59f);
  mesh.block(base+Z*(height+.25f),x*.138f,y*.142f,Z*(height-.46f),tone,Beacon);
  for(float k:{.08f,.6f,1.16f}){
   V p=base+y*((takeoff?-1:1)*k);
   mesh.block(p+Z*.63f,x*.44f,y*.26f,Z*.62f,(k>.5f&&k<1)?0xf4eedf:palette.accent,Barrier);
  }
 }
 mesh.block(a.p-Z*.56f,x*7.52f,y*.05f,Z*.53f,0x363943,Steel);
}
void lampPole(int s,const Section& a,float sign){
 V base=a.pos(7.54f*sign),out=a.right()*sign,y=a.forward();
 if(!survey.clear(base,9.f,s,25))return;
 // 无固定跨距的飞跃在下坡可滑翔数百米，整条路线的灯头均收在护栏外。
 bool freeFlight=gaps.empty();
 V shoulder=base+out*.25f+Z*5.02f,cap=shoulder-out*(freeFlight?.172f:2.32f)+Z*.86f;
 mesh.tube(base,shoulder,.112f,.071f,palette.metal,Steel,6);
 mesh.tube(shoulder,cap,.084f,.051f,palette.metal,Steel,6);
 mesh.block(cap,out*.53f,y*.18f,Z*.079f,palette.metal);
 glow(cap-Z*.137f,0xffdfa8,2.67f,.85f);
 mesh.block(cap-Z*.079f,out*.45f,y*.142f,Z*.025f,0xffe9c4,Light);
 mesh.block(base+Z*.31f,out*.21f,y*.21f,Z*.34f,0x73767c,Concrete);
}
void glassHalls(){
 for(int k=0;k+1<int(panes.size());k+=2){
  int start=panes[k],end=panes[k+1];
  for(int i=start;i<=end;i++){
   auto a=road(i),b=road(i+1);
   const int wall=palette.world==Lantern?0xbb5632:palette.metal;
   for(int side:{-1,1}){
    V x=a.right(),y=a.forward();
    if(i==start||i==end||(i-start)%5==0){
     mesh.block(a.pos(side*7.56f,2.95f),x*.208f,y*.19f,Z*2.98f,wall);
     mesh.block(a.pos(side*7.55f,.55f),x*.366f,y*.37f,Z*.49f,0x9e978d,Concrete);
     mesh.block(a.pos(side*7.55f,5.52f),x*.43f,y*.26f,Z*.16f,palette.secondary,Line);
    }
    if(i<end){
     float x0=side*7.79f;
     mesh.quad(a.pos(x0,-.32f),b.pos(x0,-.32f),b.pos(x0,5.99f),a.pos(x0,5.99f),0x553733,Gable,{float(i),0},{float(i+1),0},{float(i+1),6.31f},{float(i),6.31f});
     mesh.quad(a.pos(x0,5.25f),b.pos(x0,5.25f),b.pos(side*6.36f,5.99f),a.pos(side*6.36f,5.99f),wall,Steel);
     mesh.quad(a.pos(6.13f*side,5.756f),b.pos(6.13f*side,5.756f),b.pos(6.23f*side,5.756f),a.pos(6.23f*side,5.756f),palette.secondary,Light);
    }
   }
   if(i==start||i==end||(i-start)%5==0){
    V span=a.right()+Z*a.bank;
    mesh.block(a.pos(0,5.88f),span*8.65f,a.forward()*.29f,Z*.28f,wall);
    if(i==start||i==end)for(int sign:{-1,1})glow(a.pos(sign*6.29f,5.64f),palette.accent,1.79f,.6f);
    mesh.block(a.pos(0,5.72f),span*7.23f,a.forward()*.306f,Z*.051f,palette.accent,Light);
   }
   if(i<end){
    mesh.quad(a.pos(-8.65f,6.21f),a.pos(8.65f,6.21f),b.pos(8.65f,6.21f),b.pos(-8.65f,6.21f),palette.metal,Tiles);
    for(int side:{-1,1}){
     mesh.quad(a.pos(side*8.65f,6.19f),b.pos(side*8.65f,6.19f),b.pos(side*9.22f,6.7f),a.pos(side*9.22f,6.7f),palette.secondary,Bronze);
    }
   }
  }
  mesh.end(600);
 }
}
// 只在连续大折返的外弯放置低位导向牌；青色评分线在路面，视野中央保持净空。
void bendMarker(int at){
 auto& a=route[wrap(at)];
 if(inGap(at)||covered(at)||abs(a.curve)<.018f)return;
 float side=a.curve>0?1.f:-1.f;
 V base=a.pos(-8.45f*side);
 if(!survey.clear(base,9.52f,wrap(at),18))return;
 V face=(a.right()+a.forward()*(side*.72f)).unit(),front=Z.cross(face)*-1.f;
 V p=base+Z*2.18f;
 mesh.beam(base-Z*.18f,p,.071f,0x595c60);
 mesh.beam(base+Z*.15f,base+a.right()*(1.13f*side)+Z*.15f,.121f,0x737779);
 mesh.block(p,face*.715f,front*.071f,Z*.643f,0xe9e6d5,Line);
 mesh.block(p+front*.073f,face*.66f,front*.016f,Z*.59f,0x252931);
 V center=p+front*.092f;
 for(int i:{-1,1})mesh.quad(center-face*(side*.48f)+Z*(i*.517f),center-face*(side*.043f)+Z*(i*.517f),
  center+face*(side*.46f),center+face*(side*.057f),0xffc34c,Line);
}
void ridgeSigns(){
 if(id!=14&&id!=4&&id!=0)return;
 auto corner=[](int peak){
  for(int offset:{-8,0,8})bendMarker(peak+offset);
  mesh.end(224);
 };
 if(id==14)for(int s:{516,641,770,892,1640,1755,1863,2001})corner(s);
 if(id==4)for(int s:{106,459,592,936,1620})corner(s);
 if(id==0)for(int s:{802,1896})corner(s);
}
void circuit(){
 for(int i=0;i<N;i++){
  auto& a=route[i];auto& b=route[wrap(i+1)];
  bool gap=inGap(i+.5f);float t=float(i);
  V n=(a.right()+Z*a.bank).cross(a.forward()+Z*a.slope).unit();
  V q=(b.right()+Z*b.bank).cross(b.forward()+Z*b.slope).unit();
  if(!gap){
   // 始终按实际弧长寻址，弯道不会出现贴图拉伸或错位。
   float cover=blue[i]?2.f:covered(i)?1.f:0.f,next=blue[wrap(i+1)]?2.f:covered(i+1)?1.f:0.f;
   constexpr float x=7.07f;
   mesh.quadN(a.pos(-x),a.pos(x),b.pos(x),b.pos(-x),n,n,q,q,0x40444a,Asphalt,
    {-x,t,cover},{x,t,cover},{x,t+1,next},{-x,t+1,next});
   mesh.quad(a.pos(-7.5f,-.81f),b.pos(-7.5f,-.81f),b.pos(7.5f,-.81f),a.pos(7.5f,-.81f),0x70767c,Concrete);
   for(int side:{-1,1})parapet(i,a,b,float(side));
   if(i%36==0)pylon(i,a);
   if(!covered(i)&&i%36==18&&palette.world!=Aquarium&&!inTunnel(i,9))lampPole(i,a,(i/36)%2?-1.f:1.f);
  }else{
   // 断桥留空，仅在外侧布设引导灯，车在空中的高度仍来自实际飞跃曲线。
   for(int side:{-1,1}){
    float h=survey.launch(i),z=survey.launch(i+1),x=7.76f*side;
    mesh.quad(a.pos(x,h-.16f),b.pos(x,z-.16f),b.pos(x,z-.025f),a.pos(x,h-.025f),palette.accent,Line);
    if(i%6==0){
     V y=a.forward()+Z*(z-h+a.slope);
     mesh.block(a.pos(x,h-.08f),a.right()*.09f,y*.42f,Z*.115f,palette.secondary,Light);
    }
   }
  }
  if(i%44==43)mesh.end(950);
 }
 mesh.end(950);
 for(auto g:gaps){lipMarker(g.start,true);lipMarker(g.start+g.length,false);mesh.end(420);}
 glassHalls();ridgeSigns();
}
