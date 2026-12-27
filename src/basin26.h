// 远山使用实际高程的投影网格。游戏里的水平距离略压缩，保留真实水系切割形成的山脊。
// 近景赛道独立整平，山谷按与道路的距离逐渐接回公开地形。
float spine26(float x){
 return ss==3?clamp(x*.054f,0.f,1250.f):ss==1?445.f:ss==2?-83.f:119.f;
}
float rim26(float x,float y){
 float dx=max(0.f,max(-x,x-(ss==3?22500:3800)));
 float dy=y-spine26(x);return sqrtf(dx*dx+dy*dy);
}
float foot26(float x,float y){
 float u=x*.0023f,v=y*.0023f;
 u+=.37f*fb(v*1.4f,u*2.1f);v+=.52f*fb(u*2.1f,v*1.8f);
 float h=fb(u,v)*.63f+fb(u*2.43f,v*2.43f)*.226f+fb(u*7.3f,v*7.3f)*.102f+fb(u*17,v*17)*.042f;
 return (h-.31f)*(ss==1?265:ss==3?197:104);
}
// 将网格中心差分的法线传给着色器，避免远处的雪线跟着四边形切换。
vector<V> terrainNorm(const vector<V>&p,int rows,int cols){
 vector<V> v(p.size());
 for(int i=0;i<rows;i++)for(int j=0;j<cols;j++){
  int n=i*cols+j;
  V a=p[n+(i+1<rows?cols:0)]-p[n-(i?cols:0)];
  V b=p[n+(j+1<cols?1:0)]-p[n-(j?1:0)];
  v[n]=a.cross(b).unit();if(v[n].z<0)v[n]=v[n]*-1;
 }
 return v;
}
void alpine(){
 static auto dem=readFile<unsigned short>("basin26.bin");
 if(dem.size()!=2048*1536)throw runtime_error("height grid");
 float mx=ss==3?1470.f:ss==1?910.f:ss==0?1095.f:798.f;
 float my=ss==3?704.f:ss==1?742.f:688.f;
 float scale=ss==3?20.8f:18.8f;
 // 每个高程样点仅求值一次。近处由独立、分辨率更高的网格接管。
 constexpr int w=1024,h=768;
 vector<V> pos(w*h);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  float x=(mx-i*2)*scale,y=(my-j*2)*scale;
  float z=dem[j*4096+i*2]*.25f;
  float d=rim26(x,y);
  float uplift=(ss==1?180:0)+max(0.f,z-2480.f)*1.046f;
  if(ss==3)uplift+=max(0.f,pass26(x)-40)*.57f;
  z=mix(-182.f,uplift,ease((d-740)/1830));
  pos[j*w+i]={x,y,z};
 }
 auto normals=terrainNorm(pos,h,w);
 for(int i=0;i<w-1;i+=16)for(int j=0;j<h-1;j+=16){
  for(int u=i;u<min(i+16,w-1);u++)for(int v=j;v<min(j+16,h-1);v++){
   int k=v*w+u;for(int l:{k,k+1,k+w+1,k+w})pt(pos[l],normals[l],0,3);
  }
  batch(pos[min(j+8,h-1)*w+min(i+8,w-1)],-1450);
 }
}
void terrain(){
 // 在横断面中按路距细分。8 m 的中带支撑路肩，外侧的丘陵逐步加大采样间距。
 int gx=ss==3?3625:1297,gy=313;
 constexpr float step=8;
 auto base=[&](int i,int j){
  float x=i*step-3072,off=float(j-156),y=off*8;
  if(abs(off)>116)y+=copysignf(powf((abs(off)-116)*.025f,1.86f)*1920,off);
  return V{x,y+spine26(x),0};
 };
 vector<float> closest(gx*gy,300);
 vector<int> marks27(gx*gy,-1);
 // 按宽度约 40 m 的带状区估计道路外缘，沿谷底刻出连续的水道。
 vector<float> bank(gx,1e5f);
 for(int m=0;m<int(road.size());m+=5){
  V p=road[m].p;int x=int((p.x+3072)/step),y=156+int((p.y-spine26(p.x))/8);
  bank[x]=min(bank[x],p.y);
  for(int i=x-24;i<=x+24;i++)for(int j=y-24;j<=y+24;j++){
   if(i<0||j<0||i>=gx||j>=gy)continue;
   V d=base(i,j)-p;float r=sqrtf(d.x*d.x+d.y*d.y);
   if(r<closest[i*gy+j]){closest[i*gy+j]=r;marks27[i*gy+j]=m;}
  }
 }
 if(ss==3){
  for(int i=1;i<gx;i++)bank[i]=min(bank[i],bank[i-1]+3.5f);
  for(int i=gx-2;i>=0;i--)bank[i]=min(bank[i],bank[i+1]+3.5f);
  for(int i=0;i<gx;i++)bank[i]=min(bank[i],spine26(i*step-3072));
  for(int l=0;l<10;l++){
   auto prev=bank;for(int i=3;i<gx-3;i++)bank[i]=(prev[i-3]+prev[i]*2+prev[i+3])*.25f;
  }
 }
 auto bed=[&](int i){
  float x=i*step-3072;
  return ss==3?bank[i]-135-38*sinf(x*.007f)-19*cosf(x*.017f)-121*ease((pass26(x)-72)/115):river(x);
 };
 auto channel=[&](float x){return ss==3?36.f+15*ease((x-12800)/1700)+14*sinf(x*.010f)+65*expf(-powf((x-15900)/1000,2)):35.f;};
 // 岩壁沿每一米的道路变化，谷地取数百米平均走向，避免道路外侧形成一堵平行的墙。
 struct Valley{float blend=0,axis=0;int which=-1;};
 vector<Valley> valleys(gx);
 if(ss==3)for(int n=0;n<8;n++){
  auto cut=cuts27[n];
  float a=sample(cut.start).p.x,b=sample(cut.end).p.x;
  for(int i=0;i<gx;i++){
   float x=base(i,156).x;
   float blend=ease((min(x-a,b-x)+96)/218);
   if(blend<=valleys[i].blend)continue;
   float sum=0,weight=0;
   for(int m=int(cut.start);m<cut.end;m+=6){
    auto p=sample(m).p;float k=1-ease(abs(p.x-x)/300);
    sum+=p.y*k;weight+=k;
   }
   valleys[i]={blend,sum/max(.01f,weight),n};
  }
 }
 vector<V> pointsGrid(gx*gy);
 for(int i=0;i<gx;i++){
  float wb=bed(i),x=base(i,156).x,width=channel(x);
  for(int j=0;j<gy;j++){
   V p=base(i,j);float y=p.y,d=closest[i*gy+j],r=rim26(x,y);
   float z=ground(x,y)-.12f;
   float steep=ss==3?ease((pass26(x)-55)/150):ss==1?.78f:0;
   float shoulder=ease((d-10)/61),hill=ease((d-12)/174);
   float strata=fb(x*.018f,y*.018f);
   float relief=hill*foot26(x,y)+shoulder*(strata-.34f)*8;
   float flank=ease((y-spine26(x)+108+47*sinf(x*.005f))/267);
   if(steep>0)relief+=steep*(1.37f*flank-.55f)*ease((d-9)/107)*(8+strata*22+hill*83);
   z+=relief;
   if(ss==3){
    float dist=abs(y-wb)-width+6*(strata-.45f);
    // 高山段从坡面过渡到干谷。低处的水线只切入谷底，避免形成垂直峡壁。
    float coast=(1-ease((pass26(x)-19)/60))*ease((d-10)/53);
    float bowl=1-ease((dist+8)/(65+1.34f*max(0.f,pass26(x)-20)));
    z=mix(z,-4+strata*3,bowl*coast);
    z-=steep*(1-flank)*ease((d-15)/160)*max(0.f,z-28.f)*.216f;
    Valley valley=valleys[i];
    if(valley.which>=0){
     auto &v=cuts27[valley.which];
     float lateral=(valley.axis-y)*v.side;
     float incise=ease((lateral+62)/124)*(1-ease((lateral-488)/796));
     float holes=fb(x*.004f+42,y*.0047f);
     float flutes=fb(x*.011f,y*.0052f+5);
     float slope=ease((lateral-242-237*holes)/386);
     float h=pass26(x)-v.depth*(1.06f-.60f*slope)+
       (holes-.52f)*(25+57*slope)+(flutes-.5f)*(9+21*slope)+(strata-.5f)*10;
     float amount=valley.blend*incise*ease((d-14)/52);
     z=mix(z,min(z,h),amount);
    }
    // 在内侧顺山势隆起，临空侧一直切入谷底；最近的 14 m 由一米间距的岩层网格封口。
    int nearest=marks27[i*gy+j];
    Shelf27 cut=shelf27(nearest-70);
    if(cut.w>0&&d<189){
     const auto &profile=cuts27[cut.index];auto &q=road[nearest];
     bool drop=(p-q.p).dot(q.r())*cut.side>0;
     float relief27=drop?-(profile.depth-13)*ease((d-8)/92)
        :profile.high*(1.23f+strata*.81f)*ease((d-14)/54);
     float target=ground(x,y)-12.6f+relief27+(strata-.5f)*22*ease((d-15)/31);
     float fade=1-ease((d-(drop?46:68))/(drop?95:121));
     z=mix(z,target,cut.w*fade);
    }
   }else if(abs(y-wb)<110)z-=relief*(1-ease((abs(y-wb)-46)/64));
   z=mix(z,foot26(x,y)+20,ease((r-730)/1190));
   z-=ease((r-1780)/510)*229;
   p.z=z;pointsGrid[i*gy+j]=p;
  }
 }
 grid28.build(gx,gy,pointsGrid,marks27);
 auto normals=terrainNorm(pointsGrid,gx,gy);
 for(int i=0;i<gx-1;i+=24)for(int j=0;j<gy-1;j+=12){
  for(int a=i;a<min(i+24,gx-1);a++)for(int b=j;b<min(j+12,gy-1);b++){
   int k=a*gy+b;for(int l:{k,k+gy,k+gy+1,k+1})pt(pointsGrid[l],normals[l],0,2);
  }
  batch(pointsGrid[min(i+12,gx-1)*gy+min(j+6,gy-1)],abs(j-150)>108?890:242);
 }
 // 高山冰湖与两段库湾。只在低于水面的地形单元上铺水，湖岸由坡面自然相交。
 if(ss==3){
  for(int i=0;i<gx-1;i++){
   float x=base(i,156).x;
   int region=valleys[i].which;
   if(region<0||region==2||region==4||region==5)continue;
   float water=region==1?161.f:region==3?234.f:region==7?18.f:.021f;

   for(int j=42;j<236;j++){
    int k=i*gy+j;
    if(pointsGrid[k].y>valleys[i].axis+132)continue;
    if(min({pointsGrid[k].z,pointsGrid[k+gy].z,pointsGrid[k+gy+1].z,pointsGrid[k+1].z})>=water)continue;
    grid28.lake(i,j,water);
    for(int a:{k,k+gy,k+gy+1,k+1}){
     V p=pointsGrid[a];p.z=water;pt(p,Z,0,4);
    }
   }
  }
  batch({},50000);
 }
 for(int i=118;i<gx-121;i++){
  float x=base(i,156).x;if(ss==3&&pass26(x)>79)continue;float a=bed(i),b=bed(i+1),w=ss==3?channel(x)+8:56,v=ss==3?channel(x+8)+8:56;
  grid28.riverbed(i,a,b,w,v);
  quad({x,a-w,.015f},{x+8,b-v,.015f},{x+8,b+v,.015f},{x,a+w,.015f},0,4);
 }
 batch({},50000);
}
