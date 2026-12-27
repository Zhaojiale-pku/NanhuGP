// 生物以里程布群，尾摆和伞体脉动由比赛时间驱动。暂停时冻结。
void whale(float phase){
 // 鲸鲨体长约 16 米，横向摆动从尾柄向尾鳍传递。
 auto body=[&](float t,float a,float outset=0.f){
  float l=sinf(powf(t,.69f)*PI);
  float w=(.42f+2.01f*powf(l,.78f))*(1-.65f*t);
  float z=.12f+1.57f*powf(l,.62f)*(1-.41f*t);
  return V{7.1f-14.3f*t,cosf(a)*(w+outset)+1.55f*t*t*sinf(phase-t*4.8f),sinf(a)*(z+outset)+.36f*t*t};
 };
 for(int i=0;i<36;i++)for(int j=0;j<24;j++){
  float a=j*PI/12,b=a+PI/12;
  float u=i/36.f,v=(i+1)/36.f;
  int hue=sinf(a)<-.38f?0xcde4dc:(sinf(a)<-.12f?0x5a93ab:0x204762);
  quad(body(u,a),body(u,b),body(v,b),body(v,a),hue);
 }
 for(float d:{-1.f,1.f}){
  for(int i=0;i<19;i++)for(int j=0;j<4;j++){
   float a=(d>0?0:PI)+d*(j*.254f-.245f);
   auto dot=body(.113f+i*.038f+.015*(j%2),a,.034f);
   oval(dot,{.074f,.058f,.061f},0x8fe4e3,1);
  }
  oval(body(.105f,d>0?0:PI,.018f),{.121f,.065f,.113f},0x04152a);
  for(int j=0;j<5;j++)rod(body(.21f+.018f*j,d>0?.29f:PI-.29f,.02f),body(.23f+.018f*j,d>0?-.36f:PI+.36f,.01f),.046f,0x103045);
  quad({2.3f,d*1.29f,0},{-1.6f,d*4.8f,-.86f},{-1.25f,d*3.22f,-.71f},{-.5f,d*.96f,-.38f},0x396080);
 }
 quad({1.43f,.64f,1.14f},{-.24f,.74f,3.18f},{-.69f,.83f,2.21f},{-1.34f,.69f,.94f},0x1c485f);
 V v=body(.977f,0);float bend=1.28f*sinf(phase-5.4f);
 for(float d:{-1.f,1.f})quad(v+V{.92f,0,.28f*d},v+V{-1.95f,bend,d*(d>0?3.6f:2.56f)},v+V{-1.41f,bend*.86f,.84f*d},v-V{.6f,0,0},0x326784);
 oval({7.12f,0,0},{.11f,.48f,.16f},0x162d3e);
}
void reef(float s){
 const int lo=course==22?355:420,hi=course==22?2758:850;
 if(s<lo-170||s>hi+150)return;
 float past=(s-lo)/(hi-lo);
 begin(2);
 for(int i=0,k=lo+54;k<hi-18;k+=123,i++){
  if(abs(s-k)>108)continue;
  auto r=road(k);
  float ph=elapsed*1.51f+i*3.28f;
  float angle=atan2f(r.ty,r.tx)/D;
  if(i%3!=1){
   float side=i%2?-1:1;
   push(r.pos(4.3f*sinf(ph*.245f),12.83f+sin(ph*.44f)*.61f),angle+side*72.f+13*cosf(ph*.245f),2,3*cosf(ph*.63f));
   whale(ph);pop();
  }else{
   push(r.pos(2.6f*sinf(ph*.47f),11.92f),angle+168,0,7);
   oval({0,0,0},{2.79f,1.49f,.69f},0x185070);oval({.21f,0,-.29f},{2.31f,1.25f,.48f},0xb9dadd);
   for(float d:{-1.f,1.f}){
    auto fin=[&](float u,float t){return V{(2.35f-4.58f*t)*(1-u)-u*1.35f,d*(.55f+5.63f*u),u*u*1.54f*cosf(ph-u*2)-.43f*sinf(t*PI)};};
    for(int n=0;n<14;n++)for(int j=0;j<8;j++)quad(fin(n/14.f,j/8.f),fin(n/14.f,(j+1)/8.f),fin((n+1)/14.f,(j+1)/8.f),fin((n+1)/14.f,j/8.f),0x8fc4d1);
    rod({1.63f,d*.89f,.12f},{2.77f,d*.68f,-.26f},.245f,0x275475);
   }
   rod({-1.7f,0,0},{-7.63f,.83f*sinf(ph),.54f},.095f,0x1e4265);
   pop();
  }
 }
 for(int k=lo+14;k<hi-9;k+=17){
  if(abs(k-s)>103)continue;
  int side=k%2?-1:1;
  float a=sin(k*7.51)*3.1,phase=elapsed*.36f+a;
  bool crest=(k/17)%3==1;
  int count=crest?25:14;
  for(int j=0;j<count;j++){
   float t=j*51.71f+k*7.98f,beat=elapsed*6+t;
   auto fish=road(k+4.72f*cosf(t)+4.91f*sinf(phase));
   float y=side*(11.65f+1.9f*sinf(t*1.4f));
   float z=5.11f+1.91f*cosf(t*.52f)+1.23f*cosf(phase+.47f*j);
   if(crest){y=5.88f*sinf(phase+.32f*j);z=11.7f+1.2f*cosf(t);}
   float yaw=atan2f(fish.ty,fish.tx)/D+(crest?90*side:90-90*tanhf(4*cosf(phase)));
   push(fish.pos(y,z),yaw+12*cosf(beat*.76f),0,7*cosf(beat));
   float size=.55f+.25f*sinf(t)+.32f*(j==0);
   glScalef(size,size,size);
   int c=(k/17)%4==0?0xff9627:(k/17)%4==1?0xffda5a:(k/17)%4==2?0x57b4ff:0xff6471;
   oval({0,0,0},{1,.24f,.46f},c,1);
   oval({-.14f,0,0},{.164f,.25f,.471f},0xffedce);
   float tail=.43f*sinf(beat);
   quad({-.65f,0,0},{-1.37f,tail,.53f},{-1.22f,tail,0},{-1.37f,tail,-.53f},0xffb942,1);
   quad({.16f,0,.37f},{-.27f,0,.71f},{-.54f,0,.48f},{-.65f,0,.21f},c,1);
   for(float d:{-1.f,1.f})oval({.62f,d*.191f,.073f},{.069f,.033f,.07f},0x092746,1);
   pop();
  }
 }
 glUseProgram(0);glEnable(GL_BLEND);glDepthMask(false);glBlendFunc(GL_SRC_ALPHA,GL_ONE);
 V right=view.cross(Z).unit(),up=right.cross(view);
 glBegin(GL_QUADS);
 auto disc=[&](V p,float r,int c,float opacity){
   for(int j=0;j<10;j++){
    color(c,opacity);vertex(p);vertex(p);
    color(c,0);
    vertex(p+right*(r*cosf(j*PI/5))+up*(r*sinf(j*PI/5)));
    vertex(p+right*(r*cosf((j+1)*PI/5))+up*(r*sinf((j+1)*PI/5)));
   }
 };
 for(int k=lo+6;k<hi-5;k+=6){
  if(abs(s-k)>98)continue;
  float u=float(k-lo)/(hi-lo);
  auto r=road(k);
  for(int j=0;j<17;j++){
   float f=j*17.54f+k,z=fmodf(1.32f*elapsed+.79f*j+.32f*k,15.83f);
   V p=r.pos((j%2?-1:1)*(10.3f+1.26f*cosf(f+z*.4f)),z);
   disc(p,.073f+.053f*sinf(f),0xb3efff,.83f);
  }
  // 脉动的伞盖和弯曲触须
  if(u>.266f&&u<.76f){
   for(int j=0;j<3;j++){
    float ph=k*2.13f+j*15.3f+elapsed*1.93f;
    float x=(j==2?1:-1)*(11.24f+1.12f*cosf(.63f*ph)),z=6.67f+2.73f*sinf(.31f*ph)+1.31f*j;
    if(j==1){x=5.83f*cosf(ph*.205f);z=13.5f+.69f*sinf(ph);}
    V mid=r.pos(x,z);
    float R=1.16f+.26f*cosf(ph)+.43f*sinf(k);
    int hue=(k/6+j)%2?0xff56c8:0x578dff;
    disc(mid,R*2.87f,hue,.17f);
    auto pt=[&](float t,float a){
     float w=R*sinf(t*1.73f)*(1+.07f*sinf(9*a+ph));
     return mid+V{w*cosf(a),w*sinf(a),R*(cosf(t*1.7f)*.84f+.08f*cosf(a*8)*t)};
    };
    for(int a=0;a<22;a++){
     float b=a*PI/11,c=b+PI/11;
     for(int n=0;n<6;n++){
      float u=n/6.f,v=(n+1)/6.f;
      color(hue,n==5?.42f:.109f);vertex(pt(u,b));vertex(pt(u,c));color(n==5?0xffcfef:hue,n==5?.54f:.15f);vertex(pt(v,c));vertex(pt(v,b));
     }
     if(a%2)continue;
     V h=pt(1,b);
     for(int n=1;n<14;n++){
      float q=n/13.f;
      V p=pt(1,b)+V{.35f*sinf(5*q+ph)*q,.59f*sinf(5*q+ph*.61f)*q,-R*q*(2.42f+.52f*cosf(2*b))};
      V w=right*(.025f-.014f*q);
      color(hue,.68f*(1-q));vertex(h-w);vertex(h+w);vertex(p+w);vertex(p-w);h=p;
     }
    }
   }
  }
 }
 glEnd();glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glBegin(GL_QUADS);
 for(int k=max(lo,int(s)-105);k<min(hi,int(s)+105);k++)for(int j=-2;j<34;j++){
  auto pt=[&](int a,int b){
   float w=b*PI/32;V p=road(a).pos(9.15f*cosf(w),1.1f+8.61f*sinf(w));
   color(0x76dfff,.026f+.092f*powf(abs(sinf(w*6)),22));vertex(p);
  };
  pt(k,j);pt(k+1,j);pt(k+1,j+1);pt(k,j+1);
 }
 glEnd();glDepthMask(true);glDisable(GL_BLEND);
}
