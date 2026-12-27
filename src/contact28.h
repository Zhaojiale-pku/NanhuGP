// 只保留近景网格的高度与路桩索引。横向行距和纵向偏移取自实际渲染网格。
struct ContactGrid28 {
 struct Strip {
  float axis=0,water=-1e5f;
  int lo=10000,hi=-1;
  float riverL=1,riverR=-1,nextL=1,nextR=-1;
 };
 int stage=-1,cols=0,rows=0;
 vector<float> z,offset;
 vector<unsigned short> station;
 vector<Strip> strips;
 void build(int nx,int ny,const vector<V>&grid,const vector<int>&marks){
  stage=ss;cols=nx;rows=ny;
  z.resize(grid.size());station.resize(grid.size());
  strips.assign(nx,{});offset.resize(ny);
  for(int i=0;i<nx;i++)strips[i].axis=grid[i*ny+156].y;
  for(int j=0;j<ny;j++)offset[j]=grid[j].y-strips[0].axis;
  for(size_t k=0;k<grid.size();k++){
   z[k]=grid[k].z;station[k]=static_cast<unsigned short>(marks[k]+1);
  }
 }
 void lake(int i,int j,float h){
  auto& s=strips[i];s.lo=min(s.lo,j);s.hi=max(s.hi,j);s.water=h;
 }
 void riverbed(int i,float a,float b,float w,float v){
  auto& s=strips[i];s.riverL=a-w;s.riverR=a+w;s.nextL=b-v;s.nextR=b+v;
 }
 // 近带按八米直接寻址，远带改用行表。沿四边形 0→2 对角线分成两个三角形。
 bool height(float x,float y,float& h,int& seed,float *surface=nullptr,bool solidWater=true)const{
  if(stage!=ss||!cols)return false;
  float gx=(x+3072.f)*.125f;
  if(gx<0||gx>=cols-1)return false;
  int i=int(gx);float u=gx-i;
  auto& s=strips[i];float off=y-mix(s.axis,strips[i+1].axis,u);
  if(off<offset.front()||off>=offset.back())return false;
  int j=abs(off)<928.f?int(off*.125f+156.f):int(upper_bound(offset.begin(),offset.end(),off)-offset.begin())-1;
  int k=i*rows+j;float v=(off-offset[j])/(offset[j+1]-offset[j]);
  h=(1-max(u,v))*z[k]+min(u,v)*z[k+rows+1]+abs(u-v)*z[k+(u>=v?rows:1)];
  // 未铺水的内陆孔洞四角均高于水线，max 不会填平其上的地形。
  float water=-1.e5f;
  if(j>=s.lo&&j<=s.hi)water=s.water;
  if(y>=mix(s.riverL,s.nextL,u)&&y<=mix(s.riverR,s.nextR,u))water=max(water,.015f);
  if(surface)*surface=water>h?water:-1.e5f;
  if(solidWater)h=max(h,water);
  seed=int(station[k+(u>.5f?rows:0)+(v>.5f?1:0)])-1;
  return true;
 }
} grid28;

// 翻滚、滑行和撞击镜头均按世界坐标查询。nearS 只是求最近路桩的初值，
// 即使车辆已冲下山谷，也绝不能把一个很远的点投到原路桩的无限横断面上。
float contact28(float x,float y,float nearS,bool solidWater=true){
 V at{x,y,0};float terrainZ;int seed=-1;
 bool cached=grid28.height(x,y,terrainZ,seed,nullptr,solidWater);
 if(!cached)terrainZ=ground(x,y)-.12f;
 if(road.size()<2)return terrainZ;
 if(cached&&seed<0)return terrainZ;
 float s=seed>=0?float(seed-70):nearS;
 auto q=sample(s);
 if(cached){
  V d=at-q.p;
  if(d.x*d.x+d.y*d.y>32*32)return terrainZ;
 }
 // 一米路桩按曲率校正纵向误差。极紧回头弯处限幅，避免跳到另一侧支路。
 for(int i=0;i<4;i++){
  V d=at-q.p;float along=d.dot(q.f());
  if(abs(along)<.005f)break;
  s+=clamp(along/max(.35f,1-q.k*d.dot(q.r())),-90.f,90.f);
  s=clamp(s,-62.f,float(length+129));q=sample(s);
 }
 V d=at-q.p;
 if(abs(d.dot(q.f()))>.18f)return terrainZ;
 float across=d.dot(q.r());int side=across>0?1:-1;
 auto cut=shelf27(s);float lip=lip27(s,side,cut);
 float beyond=abs(across)-lip;
 if(!cached&&cut.w>0){
  // 无窗口试车没有地形缓存，渐变深度与山谷生成器一致。
  float below=12.6f;
  if(side==cut.side)below+=(cuts27[cut.index].depth-13)*ease((abs(across)-8)/92);
  terrainZ=mix(terrainZ,ground(x,y)-below,cut.w);
 }
 if(beyond>0&&(!cut.side||beyond>16))return terrainZ;
 float lateral=side*min(abs(across),lip);V p=q.at(lateral);
 float z=mix(zAt(s,lateral),ground(p.x,p.y)-.46f,ease((abs(lateral)-4.9f)/4.5f)*(1-cut.w));
 if(beyond>0){
  // 用连续折坡近似断面的碎石与层岩。临崖一侧只向下降，直至与谷地相交。
  float u=beyond/max(.005f,cut.w);
  if(side==cut.side)z-=cut.w*(.65f*min(.25f,u)+3.25f*max(0.f,u-.25f));
  else{
   float top=cuts27[cut.index].high;
   float rise=min(top,.84f*min(u,1.f)+3.85f*max(0.f,u-1.f));
   z+=cut.w*mix(rise,-24.f,ease((u-11)/4));
  }
 }
 return max(terrainZ,z);
}
