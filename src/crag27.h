// 在道路每个米桩上生成断面。边界直接复用路面最外侧顶点，消除路肩透光。
V verge27(int s,float local){
 Pos p=sample(s);auto cut=shelf27(s);
 float x=local*half(s)/4.32f;
 if(cut.w>0&&abs(local)>4.55f){
  float k=(abs(local)-4.55f)/6.45f;
  float lip=lip27(s,local>0?1:-1,cut);
  x=copysignf(mix(4.55f*half(s)/4.32f,lip,k),local);
 }
 V v=p.at(x);v.z=mix(zAt(s,x),ground(v.x,v.y)-.46f,ease((abs(x)-4.9f)/4.5f)*(1-cut.w));
 return v;
}
void bank27(int s,int side,Shelf27 cut){
 auto q=sample(s);
 const auto &geo=cuts27[cut.index];
 bool drop=side==cut.side;
 auto section=[&](int m,V* v){
  auto b=sample(m);float w=shelf27(m).w;
  auto base=verge27(m,side*11);
  v[0]=base;
  // 矿层沿走向倾斜。不同尺度的褶皱、破碎带和凹陷保持相邻断面连续。
  float broad=fb(m*.018f,78.2f),cap=fb(m*.049f,7.41f),scar=fb(m*.125f,11.82f);
  float h=geo.high*(.16f+.93f*broad+.42f*cap+.12f*scar);
  auto put=[&](int k,float x,float z){
   v[k]=base+b.r()*(side*x*w)+Z*(z*w-(1-w)*k*.38f);
  };
  if(drop){
   put(1,.14f+.25f*scar,-.08f-.23f*cap);
   put(2,.33f+.64f*broad,-1.6f-.71f*scar);
   put(3,.78f+2.31f*cap,-3.4f-1.4f*broad);
   put(4,1.3f+cap*4.3f,-7.4f-2.16f*scar);
   put(5,2.7f+scar*2.9f,-12.3f-2.1f*cap);
   put(6,6.4f+3.4f*broad,-25.7f);
   return;
  }
  put(1,.36f+.15f*scar,.16f+.18f*cap);
  put(2,.49f+.68f*cap+.38f*scar,.59f+.44f*broad+.36f*scar);
  for(int j=0;j<12;j++){
   float t=j/11.f;
   float rib=fb(m*.078f+.91f*j,46.72f+j*.45f);
   float grit=fb(m*.27f-j*.21f,j*1.24f);
   float step=.55f+1.8f*t;
   float fault=fb(m*.083f+.051f*j,37.4f);
   float offset=.32f+1.54f*cap+.48f*broad+(2.5f+3.87f*scar)*t+(.89f+3.46f*t)*fault;
   float breaker=(rib-.48f)*step*1.55f+(grit-.48f)*1.17f;
   float z=mix(1.51f,h,t)+(.22f+.7f*t)*(rib+scar-.87f);
   put(3+j,max(.19f,offset+breaker+(j%3==2?.51f:0.f)),z);
  }
  put(15,11+2.25f*cap,h*(.85f+.18f*scar));
  put(16,13.4f+h*.038f,-24);
 };
 V l[17],r[17];section(s,l);section(s+1,r);
 for(int k=0;k<(drop?6:16);k++){
  V n=(r[k]-l[k]).cross(l[k+1]-l[k]).unit();
  if(n.dot(q.r())*side*(drop?-1:1)>0)n=n*-1;
  for(V p:{l[k],r[k],r[k+1],l[k+1]})pt(p,n,geo.tint,9);
 }
 // 不连续的石砌路墩。留出长段无护栏的视野。
 if(drop&&barrier27(s,cut)){
  V a=l[0]-q.r()*(side*.25f),b=r[0]-sample(s+1).r()*(side*.25f);
  V f=(b-a)*.496f,u=q.r()*.191f,p=(a+b)*.5f;
  box(p+Z*.173f,u,f,Z*.254f,0x776959);
  if(s%7==1)box(p+Z*.46f,u*1.07f,f*.39f,Z*.04f,0xf4c769);
 }
 if(!drop&&hash25(s,4)<.62f*cut.w){
  V p=l[0]-q.r()*(side*(.55f*hash25(s,2)));
  rock(p,.084f+.375f*hash25(s,7));
  if(hash25(s,163)>.81f){
   // 剥离的大块岩板和落石边缘。
   V root=l[0]-q.r()*(side*.15f);
   float extent=.48f+.57f*hash25(s,543);
   rock(root,extent);
   for(int j=0;j<4;j++){
    V pebble=root+q.f()*(hash25(s,j+7)-.46f)*2.84f+q.r()*(side*(hash25(s,191+j)-.82f));
    rock(pebble,.045f+.15f*hash25(s,221+j));
   }
  }
 }
}

// 湖对岸的交通线。连续梁进入山坡，跨越深水的主跨由双塔斜拉索承托。
void viaduct27(){
 V f=V{1,-.176f,0}.unit(),r=f.cross(Z);
 auto point=[&](float d,float h){return V{16104,509,h}+f*d;};
 auto cable=[&](V a,V b,float size,int shade){
  V d=b-a;
  box((a+b)*.5f,d*.5f,r*size,d.unit().cross(r)*size,shade);
 };
 for(int j=-23;j<23;j++){
  float s=j*34;
  V p=point(s+17,16.4f);
  box(p,f*17.02f,r*6,Z*.6f,0xaea699);
  box(p-Z*1.36f,f*17.02f,r*4.35f,Z*.87f,0x675f57);
  for(int k:{-1,1}){
   box(p+r*(5.74f*k)+Z*1.01f,f*17.02f,r*.19f,Z*.51f,0xb5afa5);
   if(abs(j)>=6||j==0){
    box(point(s,-12)+r*(k*2.78f),f*1.31f,r*.97f,Z*26.43f,0x9f9687);
    box(point(s,13.8f),f*1.66f,r*4.77f,Z*.51f,0x9c9282);
   }
  }
  batch(p,79);
 }
 for(int k:{-1,1}){
  float s=102*k;
  for(int j:{-1,1}){
   V base=point(s,16.97f)+r*(5.37f*j);
   V top=point(s,72.8f)+r*(2.97f*j);
   cable(base,top,1.15f,0xd7d3c8);
   box(base-Z*20,f*1.68f,r*1.63f,Z*20,0x82786b);
   for(int t=1;t<12;t++)for(int dir:{-1,1}){
    V anchor=base+f*(dir*8.46f*t)+Z*.37f;
    cable(anchor,base+(top-base)*(.54f+.039f*t),.071f,0xd1c7b4);
   }
   box(top+Z*.43f,f*1.16f,r*1.18f,Z*.4f,0xb94a32);
  }
  box(point(s,61.6f),f*.98f,r*3.77f,Z*1.28f,0x9b9587);
  box(point(s,22.4f),f*1.32f,r*5.26f,Z*1.19f,0xbeb6a8);
  batch(point(s,39),162);
 }
}
