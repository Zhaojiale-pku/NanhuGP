// 山脊、水岸与近景植被。先从路网求地形上包络，山体和树木均服从过路净空。
// 用同一组格点计算地表与景物基座，边缘不靠隐藏贴片掩盖。
struct Ground {
 vector<float> xs,ys,z;
 int nx=0,ny=0;
 vector<float> axis(float start,float end)const{
  vector<float> q;
  for(float x=-1220;x<1370;){
   q.push_back(x);
   float outside=max(start-x,x-end);
   x+=outside>230?17.f:outside>63?7.f:palette.world==Highlands?3.9f:5.4f;
  }
  return q;
 }
 float eval(float x,float y)const{
  // 地壳频率从数百米逐步细化到三米，俯视能看到连续山脉而非均匀山包。
  float a=x-73,b=y+20,rad=sqrtf(a*a+b*b);
  float bend=2*noise(x*.005f,y*.005f,70)-1;
  float u=(a*.8f+b*.6f)+bend*38.f,v=-a*.6f+b*.8f;
  auto ridge=[](float n){float h=1.f-abs(2.f*n-1.f);return .42f*h*h+.58f*n;};
  float profile=.53f*ridge(noise(u/181,v/314,87))+.26f*ridge(noise(u/113,v/177,8))+
                .125f*ridge(noise(u/73,v/85,3))+.064f*ridge(noise(u/36,v/38,77))+
                .036f*ridge(noise(u/17,v/20,12))+.027f*ridge(noise(u/8,v/9,55));
  bool rock=palette.world==Highlands;
  bool lamps=palette.world==Lantern;
  float lake=palette.water,mid=noise(x/129,y/133,3);
  float mountain=smooth((rad-267+156*(mid-.42f))/466.f);
  float z0;
  if(rock){
   float base=id==4?6.f:id==13?13.f:id==14?3.f:4.f;
   float relief=id==4?104.f:id==14?70.f:74.f;
   z0=base+(profile-.43f)*relief+(mid-.54f)*32.f+mountain*(44.f+276.f*profile);
  }else if(lamps){
   z0=lake-(id==5?16.f:id==12?12.f:7.f)+34*profile+(mid-.5f)*32.f+mountain*(29+216*profile);
  }else{
   z0=lake-29+mountain*(13+(palette.world==Aquarium?116.f:161.f)*profile)+max(0.f,rad-365.f)*.019f;
  }
  if(id==4){
   // 红砂双崖保留粗大的沉积层和缓倾层面，不将整座山做成波浪纹。
   float strata=(z0+.071f*u)/7.52f,cell=floorf(strata);
   float block=(cell+smooth((strata-cell-.45f)*3.76f))*7.52f-.071f*u;
   z0=mix(z0,block,.34f*smooth((rad-51.f)/165.f)*(1.f-.72f*smooth((rad-385.f)/216.f)));
  }
  if((rock||lamps)&&rad<660){
   // 地形最高点以邻近路层中最低的一层为准。桥面和护栏之外才允许陡坡。
   float top=1.e6f,nearby=74;
   float grade=.41f+.78f*noise(x/22.f,y/36.f,39)+.47f*(profile-.26f);
   survey.around(x,y,74.f,[&](int i,float distance2){
    auto &a=route[i];float d=sqrtf(distance2);
    nearby=min(nearby,d);
    float candidate=a.p.z-2.25f-7.f*abs(a.bank)+max(0.f,d-11.5f)*grade;
    top=min(top,candidate);
   });
   if(top<1.e5f){
    float seam=max(0.f,6.f-abs(z0-top));
    z0=mix(min(z0,top)-seam*seam/24.f,z0,smooth((nearby-41.f)/32.f));
   }
  }
  return z0;
 }
 V pos(int i,int j)const{return {xs[i],ys[j],z[j*nx+i]};}
 float height(float x,float y)const{
  int i=clamp(int(upper_bound(xs.begin(),xs.end(),x)-xs.begin())-1,0,nx-2);
  int j=clamp(int(upper_bound(ys.begin(),ys.end(),y)-ys.begin())-1,0,ny-2);
  float a=sat((x-xs[i])/(xs[i+1]-xs[i])),b=sat((y-ys[j])/(ys[j+1]-ys[j]));
  float z0=pos(i,j).z,z1=pos(i+1,j).z,z2=pos(i+1,j+1).z,z3=pos(i,j+1).z;
  return a>b?z0*(1-a)+(a-b)*z1+b*z2:z0*(1-b)+(b-a)*z3+a*z2;
 }
 void form(){
  xs=axis(-330,469);ys=axis(-294,310);nx=int(xs.size());ny=int(ys.size());
  z.resize(nx*ny);
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++)z[j*nx+i]=eval(xs[i],ys[j]);
  vector<V> normals(nx*ny);
  for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   V a=pos(min(i+1,nx-1),j)-pos(max(i-1,0),j);
   V b=pos(i,min(j+1,ny-1))-pos(i,max(j-1,0));normals[j*nx+i]=a.cross(b).unit();
  }
  for(int by=0;by<ny-1;by+=18)for(int bx=0;bx<nx-1;bx+=18){
   for(int j=by;j<min(ny-1,by+18);j++)for(int i=bx;i<min(nx-1,bx+18);i++){
    V a=pos(i,j),b=pos(i+1,j),c=pos(i+1,j+1),d=pos(i,j+1);
    if(max({a.z,b.z,c.z,d.z})<palette.water-.3f)continue;
    int k=nx*j+i;
    int rock=id==4?0xa17153:id==13?0x6e747c:palette.world==Lantern?0x706d5e:0x847b6d;
    V norm=(c-a).cross(d-b).unit();
    auto soften=[&](V s){return lerp(norm,s,.74f).unit();};
    float occlusion=.75f+.25f*smooth((a.z-palette.water)/12);
    Tex t{0,0,0,occlusion};
    mesh.quadN(a,b,c,d,soften(normals[k]),soften(normals[k+1]),soften(normals[k+1+nx]),soften(normals[k+nx]),rock,Granite,t,t,t,t);
   }
   mesh.end();
  }
  // 单一连续水位，所有赛道最低点都留在水面以上。
  int tint=palette.world==Aquarium?0x09576d:palette.world==Harbour?0x22475c:0x275b60;
  for(int y=-1200;y<1200;y+=150)for(int x=-1200;x<1350;x+=150){
   V p={float(x),float(y),palette.water};
   mesh.quad(p,p+east*150,p+east*150+north*150,p+north*150,tint,Water);mesh.end();
  }
 }
} ground;
void boulder(Gen& g,V p,float radius,int c,Material m=Rock){
 V ring[7];float theta=g.f()*PI;
 float x=radius*g.range(.61f,1.5f),y=radius*g.range(.62f,1.28f);
 for(int k=0;k<7;k++){
  float t=theta+2*PI*k/7;
  ring[k]=p+V{x*cosf(t)*g.range(.81f,1.18f),y*sinf(t)*g.range(.80f,1.16f),radius*g.range(-.2f,.4f)};
 }
 V peak=p+V{g.range(-.3f,.4f),g.range(-.4f,.36f),g.range(.57f,1.27f)}*radius;
 for(int k=0;k<7;k++){
  V a=ring[k],b=ring[(k+1)%7],q=lerp(a,peak,.62f),r=lerp(b,peak,.62f);
  float foundation=radius*(m==Reef?.27f:.76f);
  mesh.quad(a-Z*foundation,b-Z*foundation,b,a,c,m);
  mesh.quad(a,b,r+Z*.13f*radius,q+Z*.13f*radius,c,m);
  mesh.tri(q+Z*.13f*radius,r+Z*.13f*radius,peak,c,m);
 }
}
void conifer(Gen& g,V base,float h,bool close){
 float twist=g.f()*PI;
 V axis=Z*h+V{.061f*h*cosf(twist),.066f*h*sinf(twist),0};
 float breadth=g.range(.14f,.255f);
 int leaf=shade(id==13?0x2b5146:id==4?0x536342:0x2e503d,g.range(.77f,1.28f));
 if(close)mesh.tube(base-Z*1.2f,base+axis*.94f,.019f*h,.006f*h,0x56483a,Bark,6);
 if(close){
  // 侧枝各自有生长方向和下垂曲率。四边形只限定枝叶范围，轮廓由针束遮罩决定。
  int count=85+g.index(36);
  for(int k=0;k<count;k++){
   float at=.123f+.852f*(k+g.f()*.62f)/count;
   V root=base+axis*at;
   twist+=2.39996f+g.range(-.76f,.76f);
   V out={cosf(twist),sinf(twist),0},cross=Z.cross(out);
   float length=h*breadth*powf(1.07f-at,.825f)*g.range(.51f,1.29f);
   float roll=g.range(-.59f,.59f),sag=g.range(.15f,.63f)-.41f*at;
   V tip=root+(out-Z*sag)*length;
   V span=(cross*cosf(roll)+Z*sinf(roll))*(length*g.range(.31f,.55f));
   V mid=lerp(root,tip,.57f)-Z*(length*.12f);
   int tint=shade(leaf,(.82f+.46f*at)*g.range(.8f,1.22f));
   V n=(Z*.68f+out*.48f+cross*(.54f*roll)).unit();
   V a=(n-cross*.46f).unit(),b=(n+cross*.46f).unit();
   V front=root-out*(length*.04f),tail=tip+Z*(.091f*length);
   mesh.quadN(front-span,front+span,mid+span,mid-span,a,b,b,a,tint,Needles,
    {0,0,0,.62f},{1,0,0,.62f},{1,.57f,0,.87f},{0,.57f,0,.87f});
   mesh.quadN(mid-span,mid+span,tail+span,tail-span,a,b,b,a,tint,Needles,
    {0,.57f,0,.87f},{1,.57f,0,.87f},{1,1},{0,1});
   if(k%3==0){
    // 斜生的小枝穿出主枝，在行车高度也能看见水平针叶轮廓。
    V axis=(Z*.41f+cross*(roll*.46f))*length;
    mesh.quadN(root-axis,root+axis,tip+axis,tip-axis,n,n,b,a,shade(tint,.88f),Needles,
     {0,0,0,.58f},{1,0,0,.58f},{1,1},{0,1});
   }
  }
  return;
 }
 // 远处仍有树干。每组针叶交错，尖梢不共用一个橡皮锥。
 mesh.tube(base,base+axis*.93f,.023f*h,.006f*h,0x594635,Bark,4);
 int tiers=4,edges=6;
 for(int i=0;i<tiers;i++){
  float f=float(i)/tiers,at=.12f+.76f*f;
  V pivot=base+axis*at;
  float spread=h*breadth*(1.03f-.86f*f)*g.range(.81f,1.15f);
  V cap=base+axis*(i==tiers-1?1.f:min(.985f,at+.36f-.14f*f));
  twist+=.82f;
  int colour=shade(leaf,.69f+.49f*f);
  V first{},prev{};
  for(int k=0;k<=edges;k++){
   float a=twist+2*PI*k/edges;
   V v=pivot+V{cosf(a),sinf(a),g.range(-.34f,.18f)}*(spread*g.range(.53f,1.14f));
   if(k==0)first=v;
   else{
    if(k==edges)v=first;
    mesh.tri(prev,v,cap,colour,Needles,{0,1,0,.63f},{1,1,0,.73f},{.5f,0,0,1});
   }
   prev=v;
  }
 }
}
void hardwood(Gen& g,V p,float height,bool close){
 V axis={g.range(-.54f,.54f),g.range(-.54f,.54f),height};
 V crown=p+axis*.55f;
 mesh.tube(p-Z*.74f,crown,.026f*height,.01f*height,0x645141,Bark,6);
 float turn=g.f()*6.28f;
 int tint=shade(g.f()<.41f?0x809547:0x4d7539,g.range(.67f,1.12f));
 for(int k=0;k<(close?10:7);k++){
  float a=k*2.398f+turn;
  V dir{cosf(a),sinf(a),0};
  float f=k/(close?10.f:7.f);
  V leaf=p+axis*(.481f+.49f*f)+dir*(height*.239f*g.range(.48f,1.36f)*(1-.54f*f));
  V start=lerp(p,crown,g.range(.55f,.96f));
  mesh.tube(start,leaf,.114f,.039f,0x624431,Bark,4);
  int tone=shade(tint,.72f+.51f*f);float radius=height*g.range(.154f,.24f);
  for(int n=0;n<(close?5:3);n++){
   float b=n*2.399f+a;
   V x={cosf(b)*radius,sinf(b)*radius,0};
   V y=(Z*cosf(b*.54f)+Z.cross(x.unit())*sinf(b*.54f))*radius;
   V root=(leaf-p-axis*.65f).unit();
   auto soften=[&](V v){return (root*.79f+v.unit()*.69f+Z*.46f).unit();};
   mesh.quadN(leaf-x-y,leaf+x-y,leaf+x+y,leaf-x+y,soften(V{}-x-y),soften(x-y),soften(x+y),soften(y-x),tone,Leaf,
    {-1,-1,.0f,.58f},{1,-1,.0f,.66f},{1,1},{-1,1});
  }
 }
}
void flora(){
 if(palette.world!=Highlands&&palette.world!=Lantern)return;
 Gen g{unsigned(621+id)};
 const bool lantern=palette.world==Lantern;
 for(int y=-450;y<450;y+=74)for(int x=-425;x<560;x+=74){
  for(int k=0;k<(lantern?13:27);k++){
   float u=x+74*g.f(),v=y+74*g.f();
   V p{u,v,ground.height(u,v)};
   if(p.z<palette.water+.72f||p.z>139||g.f()>.83f*noise(u*.027f,v*.025f,24)+.05f)continue;
   float gap=survey.nearest(u,v,78);
   if(gap<14.f||abs(ground.height(u+1.2f,v)-p.z)>1.78f)continue;
   float h=g.range(4.2f,14.3f)*(id==4?.73f:1.f);
   if((lantern&&value(x+k,y,21)<.72f)||(id==0&&p.z<28&&value(x+k,y,21)<.18f))
    hardwood(g,p-Z*.24f,h*.85f,gap<51);
   else conifer(g,p-Z*(gap<40?.22f:1.23f),h,gap<47);
  }
  mesh.end(lantern?655.f:815.f);
 }
 for(int i=0;i<N;i+=5){
  auto &a=route[i];
  float d=g.range(12.f,23.f)*(g.f()<.5f?-1.f:1.f);
  V p=a.pos(d);p.z=ground.height(p.x,p.y);
  if(p.z>palette.water&&p.z>a.p.z-13&&survey.clear(p,11.2f)){
   if(g.f()>.43f)boulder(g,p,g.range(.41f,min(3.1f,abs(d)-10)),id==4?0x9c6b4e:0x737065);
   for(int j=0;j<12;j++){
    V b=p+V{g.range(-1.45f,1.45f),g.range(-1.21f,1.21f),0};
    b.z=ground.height(b.x,b.y);
    float h=g.range(.21f,.81f);
    for(int k=0;k<4;k++){
     float angle=k*1.53f+g.f();
     V leaf={cosf(angle),sinf(angle),0};
     mesh.tri(b-leaf*.061f,b+leaf*.061f,b+Z*h+leaf*g.range(.0f,.33f),shade(id==4?0x978048:0x79813e,g.range(.86f,1.14f)),Plant,{0,0,0,.52f},{1,0,0,.52f},{.5f,1});
    }
   }
  }
  if(i%80==0)mesh.end(185.f);
 }
 mesh.end(185.f);
}
