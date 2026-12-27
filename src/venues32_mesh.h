// 场地全部以米为单位。按空间分块，材质编号、静态遮蔽和曲线路面坐标随顶点送入。
// 同一份几何负责赛道、太阳深度贴图和车漆探针。
enum Place { Highlands, Aquarium, Harbour, Lantern };
struct Palette {
 Place world;
 int accent,secondary,metal,rail;
 float water;
};
Palette colours(int id){
 switch(id){
 case 0:  return {Highlands,0xff9146,0xffdd8a,0x353e45,0xa5acac,-8};
 case 4:  return {Highlands,0xff4d29,0xffca60,0x604338,0xa69181,-6};
 case 13: return {Highlands,0xffc532,0x76d5ed,0x354554,0xa8bec6,-10};
 case 14: return {Highlands,0xea3936,0xffffff,0x34424b,0xa3b0bb,-9};
 case 2:  return {Aquarium,0x65efda,0xffb663,0x2d4a5f,0xaacbd0,-12};
 case 6:  return {Aquarium,0x5dd4fc,0xe089ec,0x243456,0x9bb4c6,6};
 case 8:  return {Aquarium,0x39ead9,0xff8c65,0x1e4057,0x90bcca,8};
 case 18: return {Aquarium,0x49c4ef,0xfee085,0x244058,0xafc2cb,-18};
 case 3:  return {Harbour,0xf47436,0xc4e9fd,0x363e48,0xb3b5c3,1};
 case 7:  return {Harbour,0x35c6db,0xf5ae53,0x303b48,0xb9c9c9,3};
 case 15: return {Harbour,0xffb749,0x4fa9fc,0x36404c,0xb3c3c4,-19};
 case 16: return {Harbour,0xe65534,0x51cfde,0x2d3d44,0xb9bcb4,-32};
 case 5:  return {Lantern,0xff963c,0xe63f39,0x583636,0x9d9390,-4};
 case 12: return {Lantern,0x57c3b6,0xffba51,0x2b4645,0xb3ac94,-4};
 case 17: return {Lantern,0xee5336,0xffaa49,0x5e3634,0x9f9489,-24};
 case 26: return {Lantern,0xff7930,0xffda76,0x563038,0xac9584,-7};
 default: throw runtime_error("unknown track for venue "+to_string(id));
 }
}
int id=0;
Palette palette{};
const V east{1,0,0},north{0,1,0};
V lerp(V a,V b,float f){return a+(b-a)*f;}
unsigned scramble(unsigned n){n^=n>>16;n*=0x7feb352du;n^=n>>15;n*=0x846ca68bu;return n^(n>>16);}
float value(int x,int y,int salt=0){return float(scramble(unsigned(x)*73856093u+unsigned(y)*19349663u+unsigned(salt+id)*83492791u)>>8)/16777216.f;}
struct Gen {
 unsigned seed;
 float f(){seed+=0x9e3779b9u;return float(scramble(seed)>>8)/16777216.f;}
 float range(float a,float b){return mix(a,b,f());}
 int index(int n){return int(f()*n);}
};
float smooth(float x){x=sat(x);return x*x*(3-2*x);}
float noise(float x,float y,int salt=0){
 int ix=int(floorf(x)),iy=int(floorf(y));float t=smooth(x-ix),u=smooth(y-iy);
 return mix(mix(value(ix,iy,salt),value(ix+1,iy,salt),t),mix(value(ix,iy+1,salt),value(ix+1,iy+1,salt),t),u);
}
int shade(int c,float f){
 auto ch=[&](int n){return int(min(255.f,(n&255)*f+.5f));};
 return ch(c>>16)*65536+ch(c>>8)*256+ch(c);
}
enum Material {
 Steel=0, Asphalt, Barrier, Granite, Needles, Facade, Glass, Water,
 Light, Ocean, Reef, Fish, Concrete, Tiles, Silk, Beacon, Bark, Kelp,
 District, Bronze, Wave, Rock, Gable, Sign, Line, Glaze, Plant, Portal, Star, Leaf, BeaconGlass, BeaconHalo, Sweep, Rotor
};
struct Tex {float u=0,v=0,w=0,ao=1;};
struct Vert {
 V p;
 signed char n[4];
 unsigned char rgba[4];
 Tex tex;
};
static_assert(sizeof(Vert)==36);
struct Chunk {V mid;float radius,limit;int start,n;};
struct Mesh {
 vector<Vert> data;
 vector<Chunk> blocks;
 int start=0;
 void vertex(V p,V n,int c,Material m,Tex t={}){
  auto sn=[](float x){return (signed char)(127.f*clamp(x,-1.f,1.f));};
  data.push_back({p,{sn(n.x),sn(n.y),sn(n.z),0},{(unsigned char)(c>>16),(unsigned char)(c>>8),(unsigned char)c,(unsigned char)m},t});
 }
 void tri(V a,V b,V c,int tint,Material m,Tex x={},Tex y={},Tex z={}){
  V n=(b-a).cross(c-a).unit();
  vertex(a,n,tint,m,x);vertex(b,n,tint,m,y);vertex(c,n,tint,m,z);
 }
 void quad(V a,V b,V c,V d,int tint,Material m=Steel,Tex t0={},Tex t1={},Tex t2={},Tex t3={}){
  V n=(c-a).cross(d-b).unit();
  vertex(a,n,tint,m,t0);vertex(b,n,tint,m,t1);vertex(c,n,tint,m,t2);
  vertex(a,n,tint,m,t0);vertex(c,n,tint,m,t2);vertex(d,n,tint,m,t3);
 }
 void quadN(V a,V b,V c,V d,V n0,V n1,V n2,V n3,int tint,Material m,Tex t0={},Tex t1={},Tex t2={},Tex t3={}){
  vertex(a,n0,tint,m,t0);vertex(b,n1,tint,m,t1);vertex(c,n2,tint,m,t2);
  vertex(a,n0,tint,m,t0);vertex(c,n2,tint,m,t2);vertex(d,n3,tint,m,t3);
 }
 void block(V p,V x,V y,V z,int c,Material m=Steel,bool bottom=true){
  V a=p-x-y,b=p+x-y,d=p-x+y,e=p+x+y;
  quad(a-z,b-z,b+z,a+z,c,m);
  quad(b-z,e-z,e+z,b+z,c,m);
  quad(e-z,d-z,d+z,e+z,c,m);
  quad(d-z,a-z,a+z,d+z,c,m);
  quad(a+z,b+z,e+z,d+z,c,m);
  if(bottom)quad(d-z,e-z,b-z,a-z,c,m);
 }
 void box(V p,float x,float y,float z,int c,Material m=Steel,bool bottom=true){
  block(p,east*x,north*y,Z*z,c,m,bottom);
 }
 void beam(V a,V b,float r,int c,Material m=Steel,float aspect=1){
  V u=(b-a).unit(),x=u.cross(abs(u.z)>.98f?north:Z).unit()*r;
  block((a+b)*.5f,x,u.cross(x)*aspect,(b-a)*.5f,c,m);
 }
 void tube(V a,V b,float ra,float rb,int c,Material m,int count=7,float ao=.72f){
  V f=(b-a).unit(),x=f.cross(abs(f.z)>.95f?east:Z).unit(),y=f.cross(x);
  V r=x;
  for(int k=1;k<=count;k++){
   float t=2*PI*k/count;V s=k==count?x:x*cosf(t)+y*sinf(t);
   quadN(a+r*ra,a+s*ra,b+s*rb,b+r*rb,r,s,s,r,c,m,{0,0,0,ao},{0,0,0,ao});
   if(ra>.44f)tri(a+s*ra,a+r*ra,a,c,m);
   if(rb>.44f)tri(b+r*rb,b+s*rb,b,c,m);
   r=s;
  }
 }
 void end(float clip=1800){
  int stop=int(data.size());if(stop==start)return;
  V lo=data[start].p,hi=lo;
  for(int i=start+1;i<stop;i++){
   auto p=data[i].p;
   lo={min(lo.x,p.x),min(lo.y,p.y),min(lo.z,p.z)};
   hi={max(hi.x,p.x),max(hi.y,p.y),max(hi.z,p.z)};
  }
  blocks.push_back({(lo+hi)*.5f,(hi-lo).len()*.5f,clip,start,stop-start});
  start=stop;
 }
} mesh;
// 光晕按实际可见发光件建立；对角线在顶点着色器面向摄像机，仍由深度缓冲遮挡。
struct Glow {V p;int colour;float size,energy;};
vector<Glow> glows;
vector<pair<V,float>> lamps;
void glow(V p,int colour,float radius,float energy){glows.push_back({p,colour,radius,energy});}
void scatter(){
 int batch=0;
 for(auto &lamp:glows){
  float r=lamp.size,a=lamp.energy;V o=lamp.p;
  mesh.quad(o,o,o,o,lamp.colour,Star,{-1,-1,r,a},{1,-1,r,a},{1,1,r,a},{-1,1,r,a});
  if(++batch%16==0)mesh.end(155);
 }
 mesh.end(155);
}
// 横向占用查询。桥柱、大树和建筑均检查所有交叠路段；不拿最接近的楼层替代最低净空。
struct Survey {
 static constexpr int side=68;
 vector<int> bins[side][side];
 vector<float> jump;
 vector<int> pane;
 float launch(int i)const{return jump[wrap(i)];}
 int key(float x)const{return clamp(int((x+816.f)/24),0,side-1);}
 void map(){
  for(auto &row:bins)for(auto &v:row)v.clear();
  jump.assign(N,0);pane.assign(N,0);
  for(auto g:gaps)for(int j=0;j<g.length;j++){
   float f=float(j)/g.length;
   jump[g.start+j]=4*g.height*f*(1.f-f);
  }
  for(int i=0;i+1<int(panes.size());i+=2)
   for(int s=panes[i]-2;s<=panes[i+1]+2;s++)pane[wrap(s)]=1;
  for(int i=0;i<N;i+=2){V p=route[i].p;bins[key(p.x)][key(p.y)].push_back(i);}
 }
 template<class F>void around(float x,float y,float r,F visit)const{
  int left=key(x-r),right=key(x+r),lo=key(y-r),hi=key(y+r);
  for(int i=left;i<=right;i++)for(int j=lo;j<=hi;j++)for(int t:bins[i][j]){
   V p=route[t].p;
   float a=p.x-x,b=p.y-y,d2=a*a+b*b;if(d2<r*r)visit(t,d2);
  }
 }
 bool clear(V p,float r,int own=-1,int skip=0)const{
  bool ok=true;
  around(p.x,p.y,r,[&](int k,float){
   if(own<0||abs(remainderf(float(k-own),float(N)))>skip)ok=false;
  });
  return ok;
 }
 float nearest(float x,float y,float limit=55)const{
  float d=limit*limit;
  around(x,y,limit,[&](int,float d2){d=min(d,d2);});return sqrtf(d);
 }
} survey;
