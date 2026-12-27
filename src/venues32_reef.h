struct Swimmer {
 V origin,right,fwd,up;
 float length,phase,move;
 V at(float x,float y,float z)const{return origin+(right*x+fwd*(.50f-y)+up*z)*length;}
 Tex offset(float y)const{return {length*.069f*sat(y*1.36f-.37f),phase,.19f*move,move};}
 void fin(V a,V b,V c,int tint,float tail){
  mesh.tri(a,b,c,tint,Fish,offset(tail),offset(tail),offset(min(1.f,tail+.19f)));
 }
 // 纵向轮廓沿背脊放样，背腹异色；胸鳍、腹鳍和新月形尾鳍独立伸展。
 void shark(int colour,bool small=false){
  constexpr float axis[]={0,.036f,.127f,.218f,.319f,.447f,.596f,.715f,.826f,.885f};
  constexpr float w[]={.012f,.054f,.086f,.096f,.097f,.079f,.051f,.029f,.017f,.011f};
  constexpr float h[]={.007f,.031f,.062f,.075f,.083f,.081f,.062f,.039f,.018f,.014f};
  constexpr float camber[]={-.018f,-.012f,-.008f,-.003f,.001f,.006f,.009f,.012f,.019f,.026f};
  const int around=small?5:12,step=small?2:1;
  for(int i=0;i<9;i+=step){
   int j=min(9,i+step);
   auto point=[&](int k,float t){
    return at(w[k]*cosf(t)*(small?.70f:1),axis[k],h[k]*sinf(t)*(small?1.68f:1)+camber[k]);
   };
   auto normal=[&](float t){return right*cosf(t)+up*sinf(t);};
   for(int b=0;b<around;b++){
    float u=2*PI*b/around,v=2*PI*(b+1)/around;
    int pigment=sinf((u+v)*.5f)<-.30f?(small?shade(colour,1.18f):0xa1bfc4):shade(colour,.93f-.13f*sinf(u));
    mesh.quadN(point(i,u),point(i,v),point(j,v),point(j,u),normal(u),normal(v),normal(v),normal(u),
      pigment,Fish,offset(axis[i]),offset(axis[i]),offset(axis[j]),offset(axis[j]));
   }
  }
  for(int sign:{-1,1}){
   float k=float(sign);
   V p=at(.073f*k,.222f,-.014f),q=at(.071f*k,.417f,-.017f),tip=at(.292f*k,.523f,-.078f),edge=at(.133f*k,.391f,-.061f);
   fin(p,tip,edge,colour,.33f);fin(p,edge,q,colour,.32f);
   fin(at(.031f*k,.614f,0),at(.125f*k,.703f,-.043f),at(.041f*k,.686f,-.017f),colour,.65f);
   if(!small){
    V eye=at(.084f*k,.132f,.008f);
    mesh.quad(eye-fwd*.009f*length,eye+Z*.0064f*length,eye+fwd*.012f*length,eye-Z*.0073f*length,0x06111c,Fish,offset(.13f),offset(.13f),offset(.13f),offset(.13f));
    for(int g=0;g<5;g++){
     float t=.21f+g*.009f;
     fin(at(.095f*k,t,.003f),at(.095f*k,t+.0032f,.002f),at(.089f*k,t+.004f,-.042f),0x193f53,.219f);
    }
    fin(at(.048f*k,.04f,-.024f),at(.081f*k,.132f,-.046f),at(.072f*k,.108f,-.033f),0x233846,.045f);
   }
  }
  fin(at(0,.31f,.06f),at(0,.478f,.217f),at(0,.485f,.063f),shade(colour,.76f),.36f);
  fin(at(0,.675f,.043f),at(0,.739f,.091f),at(0,.744f,.019f),colour,.7f);
  fin(at(.0f,.817f,.004f),at(0,.872f,.08f),at(0,1.033f,.202f),colour,.82f);
  fin(at(0,.823f,-.002f),at(0,.915f,.068f),at(0,.872f,.08f),colour,.82f);
  fin(at(0,.784f,.031f),at(0,.951f,-.096f),at(0,.859f,.019f),colour,.82f);
 }
 // 蓝鲸的宽扁吻部、腹沟、水平尾鳍与鲨鱼的竖尾区别开来。
 void whale(){
  constexpr float stations[]={0,.033f,.084f,.137f,.21f,.304f,.41f,.54f,.665f,.75f,.823f,.886f,.926f};
  constexpr float radius[]={.019f,.046f,.063f,.074f,.081f,.087f,.084f,.068f,.048f,.034f,.023f,.016f,.018f};
  constexpr float height[]={.007f,.021f,.035f,.047f,.068f,.078f,.084f,.077f,.061f,.043f,.028f,.016f,.011f};
  constexpr float spine[]={-.014f,-.013f,-.011f,-.006f,.001f,.006f,.013f,.021f,.019f,.009f,-.004f,-.013f,-.022f};
  auto skin=[&](int k,float t){
   return at(radius[k]*cosf(t),stations[k],height[k]*sinf(t)+spine[k]);
  };
  auto n=[&](float t){return right*cosf(t)+up*sinf(t);};
  auto swim=[&](float t){return Tex{.15f*t,phase,.19f+1.14f*sat((t-.55f)*2.36f),move};};
  for(int i=0;i<12;i++){
   for(int k=0;k<22;k++){
    float a=2*PI*k/22,b=2*PI*(k+1)/22;
    int c=sinf((a+b)*.5f)<-.22f?0x648b9c:0x21475e;
    if(k>12&&k<21&&i<6&&k%2==0)c=0x809da6;
    auto x=swim(stations[i]),y=swim(stations[i+1]);
    mesh.quadN(skin(i,a),skin(i,b),skin(i+1,b),skin(i+1,a),n(a),n(b),n(b),n(a),c,Fish,x,x,y,y);
   }
  }
  for(int sign:{-1,1}){
   float x=float(sign);
   V p=at(.072f*x,.231f,-.033f),q=at(.074f*x,.344f,-.043f),v=at(.18f*x,.487f,-.093f),e=at(.13f*x,.372f,-.071f);
   mesh.quad(p,e,v,q,0x38687c,Fish,swim(.23f),swim(.37f),swim(.49f),swim(.34f));
   V l=at(.018f*x,.88f,-.017f),tip=at(.152f*x,.999f,-.032f),m=at(.068f*x,.974f,-.023f);
   mesh.quad(l,at(.084f*x,.915f,-.032f),tip,m,0x21455e,Fish,swim(.88f),swim(.915f),swim(.999f),swim(.974f));
   mesh.tri(l,m,at(0,.981f,-.014f),0x275b75,Fish,swim(.88f),swim(.974f),swim(.981f));
   V eye=at(.081f*x,.207f,-.005f);
   mesh.quad(eye-fwd*.005f*length,eye+up*.004f*length,eye+fwd*.005f*length,eye-up*.004f*length,0x03131d,Fish,swim(.207f),swim(.207f),swim(.207f),swim(.207f));
   for(int k=0;k<4;k++){
    float t=sign<0?PI+.13f:-.13f;
    V a=skin(k,t),b=skin(k+1,t);
    mesh.quad(a,b,b-up*.047f,a-up*.047f,0x0c2743,Fish,swim(stations[k]),swim(stations[k+1]),swim(stations[k+1]),swim(stations[k]));
   }
  }
 }
 void manta(){
  for(int sign:{-1,1}){
   float d=float(sign);
   V nose=at(.06f*d,.21f,0),root=at(.0f,.46f,.067f),tail=at(.0f,.724f,0);
   V outer=at(.294f*d,.343f,.012f),tip=at(.62f*d,.522f,.103f),inner=at(.235f*d,.547f,-.023f);
   fin(nose,root,outer,0x4d8c98,.19f);fin(outer,root,inner,0x639198,.44f);
   fin(outer,inner,tip,0x32627a,.76f);fin(inner,root,tail,0x29495c,.58f);
   fin(nose,at(0,.215f,.002f),root,0x81b9b8,.36f);
   fin(nose,at(.113f*d,.083f,.063f),at(.131f*d,.237f,.0f),0x94bcbe,.1f);
   fin(tail,at(.008f*d,.672f,0),at(.014f*d,1.286f,-.082f),0x2c4e64,.77f);
  }
 }
};
Swimmer animal(V pos,V axis,float span,float phase,float drift){
 V right=axis.cross(Z).unit(),up=right.cross(axis).unit();
 return {pos,right,axis,up,span,phase,drift};
}
void garden(Gen& random,int s,float sign){
 auto& roadSection=route[wrap(s)];V side=roadSection.right()*sign;
 V base=roadSection.p+side*random.range(11.32f,14.42f)-Z*2.04f;
 float width=random.range(1.51f,2.57f);
 boulder(random,base-Z*1.2f,width,0x495752,Reef);
 int corals[]={0xf48064,0xf5c150,0xea6477,0x9789d3,0xd69778,0x4aa999};
 for(int k=0;k<6;k++){
  int tint=corals[random.index(6)];
  V stem=base+roadSection.forward()*random.range(-3.26f,3.26f)+side*random.range(-1.61f,1.4f);
  float length=random.range(1.6f,4.32f);
  if(k%2){
   // 鹿角形珊瑚。粗枝接受水色，末端独立着色。
   V middle=stem+Z*length*.84f;
   mesh.tube(stem,middle,.23f,.12f,tint,Reef,5);
   V dir=roadSection.forward()*cosf(s)+side*sinf(s);
   for(int j=-2;j<=2;j++){
    V start=stem+Z*(length*random.range(.35f,.87f));
    V q=middle+dir*(j*.16f*length)+Z*(length*random.range(.01f,.29f));
    mesh.tube(start,q,.132f,.087f,tint,Reef,4);
    for(int w:{-1,1}){
     V tip=q+dir*(length*.07f*w)+Z*random.range(.21f,.52f);
     mesh.tube(q,tip,.087f,.038f,shade(tint,1.16f),Reef,4);
    }
   }
  }else{
   // 海草使用交错叶片，顶端随水流轻摆。
   for(int j=0;j<7;j++){
    float phi=j*2.4f,length2=length*random.range(.78f,1.55f);
    V ray={cosf(phi),sinf(phi),0};
    float r=random.range(.087f,.24f);
    V cross=Z.cross(ray)*r*.38f;
    V a=stem+ray*.41f;
    for(int q=0;q<5;q++){
     float f=(q+1)*.2f;
     V b=stem+Z*(length2*f)+ray*(.41f+.69f*f+.26f*sinf(f*5+phi))+Z.cross(ray)*(.19f*sinf(8.26f*f+phi));
     V tip=(Z.cross(ray)*cosf(f*2.02f)+ray*sinf(f*2.02f))*r*(.006f+.86f*sinf(f*PI)+.32f*(1.f-f));
     auto c=shade(0x228865,random.range(.70f,1.07f));
     mesh.quad(a-cross,a+cross,b+tip,b-tip,c,Kelp,{.0f,f-.2f},{1,f-.2f},{1,f},{0,f});
     a=b;cross=tip;
    }
   }
  }
 }
}
// 双层拱顶。外舱容纳水景、内侧为透明玻璃，有坡度和抛物线时一起抬高。
struct Shell {
 Section a;
 float t,h;
 explicit Shell(int s):a(route[wrap(s)]),t(float(s)),h(ceiling[wrap(s)]){}
 V at(float angle,bool inside,float delta=0)const{
  // 高抛跳台的两侧也需要净空。内拱随飞跃高度轻微加宽，不能只抬高中轴。
  float r=(inside?9.63f+.15f*max(0.f,h-5.7f):21.2f)+delta;
  float up=cosf(angle),w=up>0?(inside?8.96f+.105f*max(0.f,h-7.f):21.55f)+h:inside?3.32f:9.71f;
  return a.p+a.right()*(r*sinf(angle))+Z*(1.25f+up*w);
 }
 Tex water(float theta)const{return {t,theta*14.f,sat(.20f+.79f*cosf(theta)),1};}
 V normal(float theta)const{return a.right()*sinf(theta)+Z*cosf(theta);}
};
void rib(const Shell& a,int step,bool end){
 float width=end?.61f:step%3==0?.29f:.147f;
 V y=a.a.forward();
 V front=y*width;
 int sections=22;
 for(int k=0;k<sections;k++){
  float t0=-.605f*PI+k*1.21f*PI/sections,t1=t0+1.21f*PI/sections;
  V x=a.at(t0,true),z=a.at(t1,true);
  V lift=a.normal(t0)*(end?.56f:.28f),top=a.normal(t1)*(end?.56f:.28f);
  mesh.quad(x-front,x+front,z+front,z-front,palette.metal,Steel);
  mesh.quad(x-front,z-front,z-front+top,x-front+lift,palette.rail);
  mesh.quad(x+front,z+front,z+front+top,x+front+lift,palette.metal);
  if(end||k<6||k>15||(step%4==1&&k%6!=0)){
   V r=front*.25f;
   int tint=end||step%3==2?palette.secondary:palette.accent;
   mesh.quad(x-lift*.013f-r,z-top*.013f-r,z-top*.013f+r,x-lift*.013f+r,tint,Light);
  }
 }
 for(int side:{-1,1}){
  V base=a.a.p+a.a.right()*(side*9.54f);
  glow(base+Z*1.39f-a.a.right()*(side*.43f),palette.accent,2.94f,.81f);
  mesh.block(base,a.a.right()*.35f,y*(width+.12f),Z*1.72f,palette.metal);
  if(end||step%3==0){
   mesh.block(base+Z*.99f-a.a.right()*(side*.351f),a.a.right()*.033f,y*(width+.019f),Z*.94f,palette.accent,Beacon);
  }
 }
 if(end){
  // 水体在洞口被张拉隔壁封住，留出完整的中央穿行口。
  for(int k=0;k<36;k++){
   float u=k*2*PI/36.f,v=(k+1)*2*PI/36.f;
   mesh.quad(a.at(u,true),a.at(v,true),a.at(v,false),a.at(u,false),palette.metal,Portal,{u,0},{v,0},{v,1},{u,1});
   mesh.beam(a.at(u,false),a.at(v,false),.154f,palette.accent,Light);
   if(k%2==0)mesh.beam(a.at(u,true),a.at(u,false),.132f,palette.rail);
  }
 }
}
void tank(const Pod& pod,Gen& g){
 for(int s=pod.first;s<pod.last;s+=3){
  Shell a(s),b(min(pod.last,s+3));int sections=24;
  for(int j=0;j<sections;j++){
   float t0=2*PI*j/sections,t1=t0+2*PI/sections;
   mesh.quadN(a.at(t0,false),b.at(t0,false),b.at(t1,false),a.at(t1,false),
      a.normal(t0),b.normal(t0),b.normal(t1),a.normal(t1),0x126486,Ocean,
      a.water(t0),b.water(t0),b.water(t1),a.water(t1));
  }
  // 连续的起伏海床托住珊瑚与海草，越过断桥也能看见海底。
  for(int p=-5;p<5;p++){
   auto root=[&](Shell shell,int index){
    float x0=index*3.64f;
    float z=-3.52f+1.29f*smooth((abs(x0)-7)/6)+.81f*noise(shell.t/10.f,x0*.12f,4);
    return shell.a.p+shell.a.right()*x0+Z*z;
   };
   mesh.quad(root(a,p),root(a,p+1),root(b,p+1),root(b,p),0x345158,Reef);
  }
  for(int sign:{-1,1})for(float angle:{.237f,.328f,.905f,1.625f}){
   float t=angle*sign,dt=angle>.3f?.012f:.008f;
   bool lit=angle<.255f||angle>1.5f;
   mesh.quad(a.at(t-dt,true),b.at(t-dt,true),b.at(t+dt,true),a.at(t+dt,true),
    lit?palette.accent:palette.metal,lit?Line:Steel);
  }
  if((s-pod.first)%15==0)rib(a,(s-pod.first)/15,s==pod.first);
  if((s-pod.first)%30==0){
   // 支承架和拉结环位于外水舱内，远景可见三角支腿与水泥承台。
   auto r=a.a;
   if(survey.clear(r.p,17.f,s,46)){
    V lower={r.p.x,r.p.y,palette.water-3};
    V top=r.p-Z*6.7f;
    if(top.z>lower.z+3){
     mesh.tube(lower,top,1.92f,1.5f,0x727e85,Concrete,8);
     mesh.tube(lower+Z*1.9f,lower+Z*4,3.44f,2.78f,0x75828a,Concrete,9);
     for(float sign:{-1.f,1.f})mesh.beam(lerp(top,lower,.41f),top+r.right()*12.f*sign+Z*1.7f,.66f,palette.metal);
    }
   }
  }
  if((s-pod.first)%45==42)mesh.end(500);
 }
 rib(Shell(pod.last),1,true);mesh.end(620);
 // 外侧交错的珊瑚、海草和鱼群，按游动相位在顶点着色器更新。
 for(int s=pod.first+9;s<pod.last-8;s+=16){
  garden(g,s,((s-pod.first)/16)%2?1.f:-1.f);
  if((s-pod.first)%64==57)mesh.end(205.f);
 }
 mesh.end(205.f);
 for(int s=pod.first+19;s<pod.last-17;s+=51){
  auto a=route[wrap(s)];float level=ceiling[wrap(s)];
  V f=a.forward(),r=a.right();
  float sign=g.f()<.5f?-1.f:1.f,ang=g.range(.31f,.94f);
  V axis=(r*sign*cosf(ang)+f*sinf(ang)).unit();
  float phase=g.f()*6.28f;
  V pos=a.p+r*g.range(-4.4f,4.4f)+Z*(level+g.range(12.7f,14.1f));
  if((id==6||id==8)&&(s-pod.first)/51%4==0)
   animal(a.p+Z*(15.33f+1.045f*level),axis,id==6?18.7f:15.8f,phase,.86f).whale();
  else if(g.f()<.46f)animal(pos,axis,g.range(5.81f,8.3f),phase,1.31f).manta();
  else animal(pos,axis,g.range(9.46f,13.1f),phase,1.31f).shark(0x2e627b);
  V center=a.p+r*12.85f*sign+Z*(g.range(4.7f,8.5f)+level*.71f);
  for(int k=0;k<12;k++){
   V fish=center+V{g.range(-2.2f,2.2f),g.range(-2.1f,2.1f),g.range(-1.89f,1.94f)}+f*g.range(-5.6f,5.6f);
   V dir=(f*.84f+r*.27f*sign+Z*.151f).unit();
   animal(fish,dir,g.range(.61f,1.57f),phase+.014f*k,.41f).shark(k%4==0?0xf8b35d:0x719eb7,true);
  }
  V ray=a.p-r*13.1f*sign+Z*(g.range(3.57f,6.56f)+level*.69f);
  animal(ray,(f*-1.f+r*.068f).unit(),g.range(4.7f,8.5f),-phase,.75f).shark(0x2b5667);
  mesh.end(235);
 }
}
void seaGlass(){
 for(auto pod:pods){
  for(int s=pod.first;s<pod.last;s+=3){
   Shell a(s),b(min(s+3,pod.last));
   for(int k=0;k<22;k++){
    float u=-PI*.59f+k*PI*1.18f/22.f,v=u+PI*1.18f/22.f;
    mesh.quadN(a.at(u,true,.058f),b.at(u,true,.058f),b.at(v,true,.058f),a.at(v,true,.058f),
     a.normal(u),b.normal(u),b.normal(v),a.normal(v),0x50bfde,Glaze,
     a.water(u),b.water(u),b.water(v),a.water(v));
   }
   if((s-pod.first)%45==42)mesh.end(240);
  }
  mesh.end(240);
 }
}
void aquarium(){
 Gen g{unsigned(id+3916)};
 for(auto pod:pods)tank(pod,g);
}
