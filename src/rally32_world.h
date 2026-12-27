// 三条短道分别经过潮湿牧场、风电山口和逆光高压线廊。设施只铺在安全区外。
int accent32(){constexpr int colors[]={0x1fb295,0x5499d7,0xf25b2e,0xe8a432};return colors[ss];}
void rod32(V a,V b,float r,int tint,int sides=8,float tip=0){
 V axis=(b-a).unit();
 if(axis.len()<.5f)return;
 V l=axis.cross(abs(axis.z)>.88f?V{1,0,0}:Z).unit(),u=l.cross(axis);
 auto edge=[&](int j){return l*cosf(2*PI*j/sides)+u*sinf(2*PI*j/sides);};
 if(!tip)tip=r;
 for(int j=0;j<sides;j++){
  V d=edge(j),e=edge(j+1);
  quad(a+d*r,a+e*r,b+e*tip,b+d*tip,tint);
 }
}
bool foundation32(V& c,float s,float clearance=11){
 int nearestIndex=0;float water=-1.e5f;
 if(!grid28.height(c.x,c.y,c.z,nearestIndex,&water,false))return false;
 if(water>=c.z-.4f)return false;
 if(nearestIndex>=0&&(sample(float(nearestIndex)-70).p-c).len()<clearance)return false;
 c.z=contact28(c.x,c.y,s,false);
 return true;
}
void meadow32(float s,int side){
 Pos q=sample(s);
 for(int j=0;j<3;j++){
  V p=q.at(side*(27+19*hash25(int(s),j)))+q.f()*((j-1)*14.f);
  if(!foundation32(p,s,16))continue;
  float r=3.55f+.52f*hash25(j,int(s)+1);
  rod32(p-Z*2,p+Z*2,r,0xe0d4b8,28);
  rod32(p+Z*2,p+Z*3.33f,r+.16f,0xede1c5,28,.73f);
  for(float h:{.19f,1.75f,1.99f})rod32(p+Z*h,p+Z*(h+.097f),r+.041f,h<1?0x65362c:0x275d68,28);
  rod32(p+Z*3.32f,p+Z*3.47f,.746f,0x5b4944,24,.02f);
  V out=q.r()*-side;
  box(p+out*r+Z*.88f,q.f()*.51f,out*.08f,Z*.901f,0x824337);
  box(p+out*(r+.1f)+Z*.85f,q.f()*.413f,out*.026f,Z*.80f,0x553025);
  for(int n=0;n<12;n++){
   V d={cosf(n*PI/6),sinf(n*PI/6),0};
   rod32(p+d*(r+.02f)+Z*2,p+d*.70f+Z*3.346f,.025f,0x877762,5);
  }
 }
}
void turbine32(V p,float h){
 // 叶片根部与机舱同轴。渲染按该枢轴缓慢旋转，帧率变化不会改变角速度。
 constexpr int tint=0xe0e3e1;
 float r=1.43f*h/44;
 rod32(p-Z*5,p+Z*h,r,tint,16,.58f*r);
 V hub=p+Z*h;
 rod32(hub-V{1.56f,0,0},hub+V{2.64f,0,0},1.19f,tint,14);
 hub.x-=1.78f;
 rod32(hub+V{.3f,0,0},hub-V{1.5f,0,0},1.11f,tint,16,.12f);
 for(int j=0;j<3;j++){
  float phi=2.f*PI/3*j+hash25(int(p.x),int(p.y));
  V u{0,cosf(phi),sinf(phi)},v{0,-sinf(phi),cosf(phi)};
  constexpr float steps[]={.007f,.082f,.187f,.406f,.424f,.442f};
  constexpr float widths[]={.361f,.89f,.74f,.323f,.221f,.073f};
  for(int k=0;k<5;k++){
   V a=hub+u*(h*steps[k]),b=hub+u*(h*steps[k+1]);
   for(V t:{a-v*widths[k],a+v*widths[k],b+v*widths[k+1],b-v*widths[k+1]})
    pt(t,hub,k==3?0xf2602a:tint,10);
  }
 }
}
void gantry32(float s){
 auto q=sample(s);V f=q.f(),r=q.r();
 int tone=accent32();
 for(int d:{-1,1}){
  V foot=q.at(d*(half(s)+.71f));foot.z=zAt(s,d*(half(s)+.71f));
  rod32(foot-Z*.3f,foot+Z*3.8f,.049f,0x313b40,8);
  for(int j=0;j<3;j++)box(foot+Z*(1.41f+.80f*j),r*.333f,f*.025f,Z*.396f,j==1?tone:0x142431);
  for(int j=0;j<6;j++){
   V pos=foot+Z*(1.34f+.27f*j)-f*.043f;
   box(pos,r*.28f,f*.012f,Z*.027f,0xdad4c6);
  }
 }
}
void wires32(int side){
 V last[3];bool on=false;
 for(int s=110;s<length;s+=157){
  auto q=sample(s);V p=q.at(side*(38+17*hash25(s,6)));
  if(!foundation32(p,float(s),18)){on=false;continue;}
  V u=q.f(),r=q.r();
  float h=17.3f;
  for(int d:{1,-1}){
   rod32(p+r*(1.76f*d)-Z*1.8f,p+r*(.51f*d)+Z*h,.093f,0x454345,5);
   for(int k=0;k<6;k++){
    float t=k/6.f;
    rod32(p+r*((1.65f-1.14f*t)*d)+Z*(t*h),p-r*((1.65f-1.14f*(t+.1667f))*d)+Z*((t+.1667f)*h),
          .046f,0x62605e,4);
   }
  }
  for(int k=0;k<3;k++){
   V tip=p+r*((k-1)*3.f)+Z*(k==1?h+1.28f:h-.65f);
   rod32(p+r*((k-1)*.37f)+Z*(h-2.9f),tip,.08f,0x403d39,6);
   if(on&&(tip-last[k]).len()<240){
    V prev=last[k];int count=18;
    for(int i=1;i<=count;i++){
     float t=i/float(count);
     V corner=last[k]+(tip-last[k])*t-Z*(4.f*3.24f*t*(1-t));
     rod32(prev,corner,.034f,0x352e27,3);prev=corner;
    }
   }
   last[k]=tip;
  }
  on=true;batch(p,264);
 }
}
void scape32(){
 for(int j=1;j<=3;j++){float s=length*j*.25f;gantry32(s);batch(sample(s).p,19);}
 if(ss==0){
  for(int s=94;s<length;s+=327){
   meadow32(s,hash25(s,71)>.5f?1:-1);batch(sample(s).p,87);
  }
  for(int i=50;i<length;i+=227){
   int side=(i%2)?1:-1;V old;bool prior=false;
   for(int j=0;j<27;j++){
    float s=i+3*j;V p=sample(s).at(side*9.76f);
    if(!foundation32(p,s,8)||ford(s)>.04f||bridge(s)>.04f){prior=false;continue;}
    rod32(p-Z*.5f,p+Z*1.13f,.066f,0x725437,6);
    if(prior)for(float z:{.42f,.88f})rod32(old+Z*z,p+Z*z,.047f,0x826243,5);
    prior=true;old=p;
   }
   batch(sample(i+37).p,68);
  }
 }else if(ss==1){
  for(int s=60;s<length;s+=179)for(int d:{-1,1}){
   if(d==1&&s%3)continue;
   V p=sample(s).at(d*(86+153*hash25(s,49)));
   if(!foundation32(p,s,46))continue;
   turbine32(p,42+13*hash25(s,29));batch(p,106);
  }
 }else if(ss==2)wires32(-1);
 else for(auto& cut:cuts27){
  gantry32(cut.start-10);batch(sample(cut.start).p,26);
  gantry32(cut.end+10);batch(sample(cut.end).p,26);
 }
}
