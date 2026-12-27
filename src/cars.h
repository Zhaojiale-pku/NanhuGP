// 车身和轮圈分别绘制，局部 X 指向外侧
struct Model{
 float w,L,wb,h,r,hub,tyre;
 int start[2],count[2],windows=0;
};
Model fleet[models];GLuint vehicles,metal20;
#ifdef CHIJING_RETAIL
#include "probe32.h"
#include "gloves32.h"
V seatPoint32(int i){
 static constexpr V seat[]={{-.336f,-.377f,1.057f},{-.357f,-.383f,1.147f},{-.336f,-.307f,1.180f},{-.333f,-.220f,.959f},{-.358f,-.296f,1.352f},{0,-.218f,.874f}};
 V p=seat[clamp(i,0,5)];if(i==2||i==4)p.z-=.037f;return p;
}
#endif
namespace Rally {void loadCars101();void circuit101(const Driver&,bool);}
void drawClassic33(const Driver&,bool);
V wheelContact101(int id,int front);
void carFinish101(int id,V center);
namespace Works102 {void draw(const Driver&,bool);bool has(int);}
#include "italia30.h"
#include "works102.h"
bool Works102::has(int id){return info[id]!=nullptr;}
#ifdef CHIJING_RETAIL
Italia30 touring32[gtCount],vintage33,rotary101;
#ifndef NANHU_COMMUNITY
Italia30 nanhuMesh;
#endif
Italia30& studio33(int id){
 if(id==0)return rotary101;
 if(isGT(id))return touring32[id-classicCount];
 if(id==ferrari458)return italia30;
#ifndef NANHU_COMMUNITY
 if(id==nanhuS8)return nanhuMesh;
#endif
 if(vintage33.legacy!=id){vintage33.legacy=id;vintage33.accum=0;}
 return vintage33;
}
#endif
// 返回半轮距、相对车身中心的纵坐标和胎宽。前后桥各自采样，不假设轴心关于原点对称。
V wheelContact101(int id,int front){
 auto& f=fleet[id];
 if(Works102::has(id)){
  auto& mesh=Works102::rig[id];V c=mesh.center[2*front];
  float width=id==16?.350f:id==9?.315f:id==7?.254f:id==3?.267f:id==31?.248f:id==2?.196f:f.tyre;
  return {abs(c.x),c.y,front?f.tyre:width};
 }
 if(isRallyRoad(id))return {.834f,front?1.27f:-1.29f,f.tyre};
 if(id==0||roadV8(id)||isGT(id)){
  auto& mesh=studio33(id);
  V a=mesh.center[front*2],b=mesh.center[front*2+1];
  return {abs(a.x-b.x)*.5f,(a.y+b.y)*.5f,f.tyre};
 }
 return {f.w-f.tyre*.5f-.019f,(front?.5f:-.5f)*f.wb,f.tyre};
}
void carFinish101(int id,V center){
 auto& f=fleet[id];
 glUniform3f(uni("shape101"),f.w,f.L,f.h);
 glUniform3f(uni("center101"),center.x,center.y,center.z);
}
void loadFleet(){
#ifdef CHIJING_RETAIL
 const float dims[][5]={{4.16f,1.82f,1.27f,.323f,.225f},{4.78f,1.98f,1.365f,.352f,.268f},{4.06f,1.78f,1.395f,.311f,.218f},{4.52f,2.f,1.165f,.348f,.292f},{4.86f,1.98f,1.585f,.374f,.267f},{4.78f,2.04f,1.080f,.357f,.31f}};
 for(int i=0;i<gtCount;i++){
  const auto& m=dims[i];
  fleet[gt(i)]={.5f*m[1],.5f*m[0],wheelbase31[i],m[2],m[3],m[3]*.81f,m[4]};
  touring32[i].init("gt31-"+to_string(i)+".bin",i);
  Guard31::glCheck("车库模型 "+to_string(i));
 }
 fleet[rallyBase101]={.965f,2.127f,2.56f,1.61f,.327f,.199f,.226f};
 fleet[rallyBase101+1]={.987f,2.144f,2.56f,1.57f,.326f,.202f,.230f};
 Rally::loadCars101();
 Gloves32::init();
#endif
 const string garage="garage.bin";
 ifstream stream(Guard31::path(garage),ios::binary|ios::ate);
 size_t remaining=Guard31::byteCount(garage,stream);
 vector<char> buf;
 auto take=[&](void* ptr,size_t n){
  if(n>remaining||!stream.read((char*)ptr,n))Guard31::invalid(garage,"车身或车轮数据被截断");
  remaining-=n;
 };
 for(int index=0;index<ferrari458;index++){
  auto &f=fleet[index];f={};
  float dims[7];take(dims,sizeof dims);
  for(auto value:dims)if(!(value>0&&value<100))Guard31::invalid(garage,"第 "+to_string(index+1)+" 辆车的尺寸无效");
  f.w=dims[0];f.L=dims[1];f.wb=dims[2];f.h=dims[3];f.r=dims[4];f.hub=dims[5];f.tyre=dims[6];
  for(int j=0;j<2;j++){
   take(&f.count[j],4);auto p=buf.size();f.start[j]=int(p/20);
   if(f.count[j]<=0||f.count[j]%4||f.count[j]>2000000||size_t(f.count[j])>remaining/20)
    Guard31::invalid(garage,"第 "+to_string(index+1)+" 辆车的顶点数量异常");
   size_t bytes=20ull*f.count[j];buf.resize(p+bytes);take(buf.data()+p,bytes);
   if(!j)while(f.windows<f.count[0]&&buf[buf.size()-1-size_t(f.windows)*20]==11)f.windows+=4;
  }
 }
 if(remaining)Guard31::invalid(garage,"车辆文件含有未知尾部数据");
 fleet[ferrari458]={.969f,2.264f,2.65f,1.236f,.3575f,.282f,.277f};
#ifdef NANHU_COMMUNITY
 italia30.init("s8.bin",3);
#else
 italia30.init();
 fleet[nanhuS8]=fleet[ferrari458];
 nanhuMesh.init("s8.bin",3);
#endif
 rotary101.rotary=true;rotary101.init("rotary.bin",0);
 Guard31::glCheck("RX-7 翻灯总成");
 Works102::load();
 // 经典车共用一套展厅离屏附件，避免为每辆车常驻两张全屏纹理。
 vintage33.studioMap=italia30.studioMap;
 glGenTextures(1,&vintage33.reflection);glGenTextures(1,&vintage33.history);
 auto occ=readFile<char>("clearcoat20.bin");if(occ.size()!=buf.size()/5)throw runtime_error("clearcoat layout");
 glGenBuffers(1,&metal20);glBindBuffer(GL_ARRAY_BUFFER,metal20);glBufferData(GL_ARRAY_BUFFER,occ.size(),occ.data(),GL_STATIC_DRAW);
 glGenBuffers(1,&vehicles);glBindBuffer(GL_ARRAY_BUFFER,vehicles);glBufferData(GL_ARRAY_BUFFER,buf.size(),buf.data(),GL_STATIC_DRAW);glBindBuffer(GL_ARRAY_BUFFER,0);
}
void drawClassic33(const Driver&a,bool studio){
 auto& f=fleet[a.id];
 glUniform1i(uni("italia30"),studio?4:5);glUniform1i(uni("cockpit32"),0);
 glBindBuffer(GL_ARRAY_BUFFER,vehicles);glVertexPointer(3,GL_FLOAT,20,0);glNormalPointer(GL_BYTE,20,(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,20,(void*)16);
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
 glPushMatrix();glTranslatef(0,0,a.compression*.52f);glRotatef(a.tilt/D,1,0,0);
 {
  glBindBuffer(GL_ARRAY_BUFFER,metal20);glTexCoordPointer(2,GL_SHORT,4,0);
  glBindBuffer(GL_ARRAY_BUFFER,vehicles);glEnableClientState(GL_TEXTURE_COORD_ARRAY);glUniform1i(uni("carShell"),1);
 }
 glDrawArrays(GL_QUADS,f.start[0],f.count[0]-f.windows);
 if(f.windows){
  bool blend=glIsEnabled(GL_BLEND);
  if(!blend)glEnable(GL_BLEND);
  glUniform1i(uni("windowPass"),1);glDrawArrays(GL_QUADS,f.start[0]+f.count[0]-f.windows,f.windows);glUniform1i(uni("windowPass"),0);
  if(!blend)glDisable(GL_BLEND);
 }
 glPopMatrix();glUniform1i(uni("prototype21"),0);
 glDisableClientState(GL_TEXTURE_COORD_ARRAY);glUniform1i(uni("carShell"),0);
 for(int s:{-1,1})for(int j:{-1,1}){
  glPushMatrix();glTranslatef(s*(f.w-f.tyre*.5f-.019f),f.wb*j*.5f,f.r);
  if(j>0){
   // 前轮反打跟随车身侧偏，避免起漂时与车头同时打满。
   float slip=remainderf(a.bodyYaw,PI);
   float lock=clamp(-a.steer*15.f+sin(2*slip)*33.f*abs(a.drift),-31.f,31.f);
   glRotatef(lock,0,0,1);
  }
  glScalef(s,1,1);
  glBegin(GL_QUADS);glColor4ub(186,25,14,14);glNormal3f(1,0,0);
  if(a.id!=4)for(int k=0;k<9;k++){
   auto p=[&](int i,float b){float t=(i-4.5f)*.115f;glVertex3f(f.tyre*.5f-.029f,-cosf(t)*f.hub*b,sinf(t)*f.hub*b);};
   p(k,.54);p(k,.86);p(k+1,.86);p(k+1,.54);
  }
  glEnd();
  glRotatef(-a.spin/D,1,0,0);glDrawArrays(GL_QUADS,f.start[1],f.count[1]);glPopMatrix();
 }
 glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glBindBuffer(GL_ARRAY_BUFFER,0);
 glUniform1i(uni("italia30"),0);
}
void saloon(bool police,float spin,float steer){
 (police?patrol:ats).show();
 for(int side:{-1,1})for(int end:{-1,1}){
  glPushMatrix();glTranslatef(.832f*side,1.43f*end,.35f);if(end>0)glRotatef(steer*8,0,0,1);
  glScalef(side,1,1);glRotatef(-spin/D,1,0,0);atsWheel.show();glPopMatrix();
 }
}
void car(const Driver&a){
 Section r=road(a.s);V base=a.pos();auto &f=fleet[a.id];
 glPushMatrix();glTranslatef(base.x,base.y,base.z);glRotatef(atan2f(-r.tx,r.ty)/D-a.yaw/D,0,0,1);glRotatef(a.pitch/D,1,0,0);glRotatef(-a.lean/D,0,1,0);
 mode(0);glUniform1i(uni("prototype21"),!chapter&&a.id==16&&a.color==cars[16].paint);
 carFinish101(a.id,base);
 int col=a.color;glUniform1i(uni("trophyPaint"),col==paints[5]);
 if(onStage33())Probe32::zone(a.s);
 else{
  int n=max(1,cells);float u=localS(a.s)*n/N;int index=int(u)%n;
  glUniform3f(uni("zone"),index,(index+1)%n,u-floorf(u));
 }
 glUniform3f(uni("coat"),(col>>16)/255.f,((col>>8)&255)/255.f,(col&255)/255.f);glUniform1f(uni("brake"),a.brake);
 bool hero=chapter && &a==&me;
 const auto* coach=hero?nullptr:Works102::info[a.id];
 if(coach)Works102::draw(a,false);
 else if(isRallyRoad(a.id))Rally::circuit101(a,false);
 else if(isGT(a.id))touring32[a.id-classicCount].drawCar(a);
 else if(hero){glPushMatrix();glRotatef(a.tilt/D,1,0,0);saloon(false,a.spin,a.steer);glPopMatrix();}else if(a.id==0){rotary101.drawCar(a);}else if(roadV8(a.id)){studio33(a.id).drawCar(a);}else{
 drawClassic33(a,false);
 }
 if(a.bottleForce>.015f||a.padForce>.015f){
  glPushMatrix();glTranslatef(0,0,a.compression*.52f);glRotatef(a.tilt/D,1,0,0);
  glUseProgram(0);glActiveTexture(GL_TEXTURE0);glDisable(GL_TEXTURE_2D);
  glDepthMask(false);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE);
  glBegin(GL_TRIANGLES);
  // 同一根排气管有两层独立的燃流。加速带从两侧散开，氮气沿中轴延伸。
  auto nozzle=[&](float x,float z,float rad,float reach){
   float y=coach?-f.L-coach->reach-.005f:isRallyRoad(a.id)?-2.116f:isGT(a.id)?-f.L-.022f:hero?-2.393f:a.id==0?-2.238f:roadV8(a.id)?-2.268f:-f.L-.154f;
   float seed=x*11+z*9+a.id;
   auto plume=[&](float len,float spread,float width,float height,int hot,int hue,float alpha,float offset){
    V root{x+spread*offset,y-len*offset,z+.02f*offset};
    for(int t=0;t<12;t++){
     auto rim=[&](int j){return root+V{cosf(j*PI/6)*width,0,sinf(j*PI/6)*height};};
     color(hot,alpha);vertex(rim(t));vertex(rim(t+1));
     color(hue,alpha*.24f);vertex({x+spread,y-len,z+.018f});
    }
   };
   if(a.padForce>.015f){
    float p=sat(a.padForce/.92f);
    float len=reach*(.62f+.76f*p)*(.97f+.041f*sinf(elapsed*31+seed));
    for(int j:{-1,1}){
     float spread=sat(a.bottleForce/1.8f)*(.2f+.16f*a.jetLevel);
     float split=j*(rad*2.3f+.086f+.72f*spread)*p;
     // 强喷时把加速带蓝焰向外分流，避免被高亮的氮气主焰淹没。
     if(spread>0){
      float L=len*(1+.4f*spread);
      plume(L,split,rad*2.15f,rad*1.68f,0x0073f8,0x008cff,.68f*p*spread,.38f);
      plume(L,split,rad*1.04f,rad*.90f,0x00faff,0x00cdff,.91f*p*spread,.38f);
     }
     plume(len,split,rad*2.55f,rad*1.95f,0x037be8,0x177dff,.18f*p,0);
     plume(len,split,rad*1.35f,rad,0x10e9ff,0x008bff,.75f*p,0);
     plume(len*.45f,split*.55f,rad*.8f,rad*.62f,0xadffff,0x29cbff,.75f*p,0);
    }
   }
   if(a.bottleForce>.015f){
    int n=clamp(a.jetLevel,1,5);
    int hue=jetHue[n],core=jetCore[n];
    float energy=sat(a.bottleForce/1.65f);
    float flare=(&a==&me)?sat(gasKit.pulse*5.f):0;
    float r=rad*(.72f+.35f*energy+.105f*(n-1));
    float rhythm=sinf(elapsed*38+seed)*.032f+sinf(elapsed*19+seed*3)*.025f;
    float len=(reach*.83f+.14f)*(1.73f+.28f*energy+.268f*(n-1)+.18f*flare)*(1+rhythm);
    // 内芯、膨胀锥和马赫环随推力变化，外焰在高档分叉。
    plume(len,0,r*(2.34f+.14f*n),r*2.26f,hue,hue,.20f*energy,0);
    plume(len,0,r*1.26f,r*1.18f,hue,hue,.90f*energy,0);
    plume(len*.62f,0,r*.78f,r*.78f,core,hue,.83f*energy,0);
    for(int i=0;i<n+2;i++){
     float h=.11f+.67f*i/(n+1)+.012f*sinf(elapsed*27+seed+i);
     plume(len*(h+.135f),0,r*(.98f-.49f*h),r*.82f,core,hue,(.72f-.44f*h)*energy,h/(h+.135f));
    }
    if(n>=2)for(int side:{-1,1}){
     float spread=side*(.072f*n+rad)*energy;
     plume(len*(.47f+.047f*n),spread,r*.89f,r*.78f,hue,hue,.59f*energy,0);
     plume(len*.45f,spread*.73f,r*.54f,r*.63f,core,hue,.57f*energy,0);
    }
    // 高温外圈的离散星火随车向后扩散，所有位置从比赛时钟重建。
    if(n>=3)for(int i=0;i<(n==5?32:n*3);i++){
     float u=fmodf(elapsed*(1.63f+.16f*(i%6))+seed+31.f+i*.381966f,1.f);
     float a0=i*2.39996f+seed;
     float size=(rad+.052f*n+.21f*u)*u;
     float dx=cosf(a0)*size, dz=sinf(a0)*size*.62f;
     V p={x+dx,y-len*(.13f+.91f*u),z+dz+.055f*u};
     V w={.008f+.009f*energy,0,.007f};
     color(core,energy*(1-u)*.96f);vertex(p+w);vertex(p-w);
     color(hue,0);vertex(p+V{dx*.21f,-len*(.046f+.022f*(i%5)),dz*.25f});
    }
    if(n==5){
     for(int hand:{-1,1})plume(len*.49f,hand*.57f,r*1.45f,r*.94f,0xff9130,0xff640e,.48f*energy,0);
     // 喷口冲击环，沿排气方向衰减，始终留出路面。
     for(int ring=0;ring<3;ring++){
      float u=fmodf(elapsed*1.42f+ring/3.f,1.f);
      float rr=rad*(1+u*5.3f);
      V center{x,y-len*(.14f+.78f*u),z+.09f*u};
      for(int t=0;t<24;t++){
       auto p=[&](int j,float b){return center+V{cosf(j*PI/12)*rr*b,0,sinf(j*PI/12)*rr*b*.8f};};
       color(0xffcb53,(1-u)*.76f*energy);vertex(p(t,.89f));vertex(p(t+1,.89f));vertex(p(t+1,1.04f));
       vertex(p(t,.89f));vertex(p(t+1,1.04f));vertex(p(t,1.04f));
      }
     }
    }
   }
  };
  if(coach){
   for(float side:{1.f,-1.f}){
    if(side<0&&a.id!=16&&a.id!=9)continue;
    nozzle(side*coach->x,coach->z,coach->r*.95f,a.id==9?.71f:1.02f);
    if(a.id==9)nozzle(side*coach->x,.282f,.044f,.76f);
   }
  }else if(isRallyRoad(a.id))nozzle(.47f,.319f,.067f,1.04f);
  else if(isGT(a.id)){
  int model=a.id-classicCount;
  const float tip[]={.521f,.627f,.483f,.245f,.647f,.18f},alt[]={.254f,.290f,.25f,.42f,.357f,.492f};
  for(float k:{-1.f,1.f}){
   float x=k*tip[model],h=alt[model];
   if(model==1||model==4){
    nozzle(x-.055f,h,.042f,.70f);nozzle(x+.055f,h,.042f,.83f);
   }else nozzle(x,h,.060f,.93f);
  }
  }else if(hero){nozzle(-.62f,.205f,.064f,.97f);nozzle(.62f,.205f,.064f,.97f);}
  else if(a.id<=3){
   nozzle(-.566f,.188f,.063f,.72f);if(a.id==3)nozzle(.566f,.188f,.063f,.72f);
  }else if(a.id==4)nozzle(-.371f,.21f,.032f,.48f);
  else if(a.id<8){for(int k:{-1,1})nozzle(.546f*k,.222f,.04f,.57f);}
  else if(a.id==8){for(int k=-1;k<=1;k++)nozzle(k*.116f,.239f,.04f,k?.59f:.85f);}
  else if(a.id>=10){
   if(a.id==nanhuS8)for(int j:{-1,1})nozzle(j*.245f,.420f,.046f,.94f);
#ifndef NANHU_COMMUNITY
   else if(a.id==ferrari458)for(int j:{-1,0,1})nozzle(j*.109f-.004f,.412f,.039f,j?.76f:.94f);
#endif
   else if(a.id==19)nozzle(0,.193f,.075f,.94f);
   else if(a.id==16)nozzle(-.51f,.244f,.069f,1.05f);
   else for(int s:{-1,1}){
    if(s==1&&(a.id==15||a.id==18))continue;
    float x=a.id==11?.11f:.54f;
    nozzle(x*s,.206f,.042f,.67f);
    if(a.id==14||a.id==13)nozzle((x-.11f)*s,.206f,.042f,.63f);
   }
  }
  else for(int x:{-1,1})for(int z:{-1,1})nozzle(x*.198f,.236f+.051f*z,.039f,.52f);
  glEnd();glPopMatrix();glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  glDepthMask(true);glDisable(GL_BLEND);glUseProgram(program);
 }
 glPopMatrix();
}
// 从后轮安装点和实际车身朝向求轮胎接地点，按脚下路面校正横坡。
V rearContact(const Mark &m,float side){
 auto q=road(m.s);V wheel=wheelContact101(me.id,0);
 float x=side*wheel.x;
 float ds=wheel.y*cosf(m.yaw)-x*sinf(m.yaw);
 float dx=x*cosf(m.yaw)+wheel.y*sinf(m.yaw);
 V point=q.pos(m.x+dx)+q.forward()*ds;
 auto base=road(m.s+ds/clamp(1-q.curve*(m.x+dx),.67f,1.33f));
 point.z=base.p.z+(point-base.p).dot(base.right())*base.bank+.038f;
 return point;
}
void rubberMarks(){
 if(tracks.size()<2)return;
 for(float side:{-1.f,1.f}){
  V previous={},edge={};float last=-1,oldAlpha=0;
  for(auto &m:tracks){
   V point=rearContact(m,side);
   float alpha=(.34f+.36f*m.slip)*sat(1.f-(elapsed-m.t)/6.f);
   V delta=point-previous;
   if(m.t-last<.085f&&delta.dot(delta)<6.25f&&delta.dot(delta)>.0001f){
    V width=delta.cross(Z).unit()*(wheelContact101(me.id,0).z*.47f);
    if(edge.dot(edge)==0)edge=width;
    color(0x0a0b10,oldAlpha);vertex(previous-edge);vertex(previous+edge);
    color(0x0a0b10,alpha);vertex(point+width);vertex(point-width);
    edge=width;
   }else edge={};
   last=m.t;previous=point;oldAlpha=alpha;
  }
 }
}
void smoke(){
 if(tracks.empty())return;
 glUseProgram(0);glDepthMask(false);glEnable(GL_BLEND);
 V r=view.cross(Z).unit(),u=r.cross(view);
 glBegin(GL_TRIANGLES);
 for(auto it=tracks.rbegin();it!=tracks.rend();it++){
  auto t=*it;float age=elapsed-t.t;
  if(age>.78f)break;
  if(t.slip<.1f||age<.014f)continue;
  float rad=.166f+(1.18f+.73f*t.slip)*age;
  for(float k:{-1.f,1.f}){
   V p=rearContact(t,k)+Z*(.087f+age*1.42f);
   p=p+road(t.s).right()*(age*(k*.52f-.76f*sinf(t.yaw)));
   for(int j=0;j<9;j++){
    color(0xdde4e7,.32f*(1.f-age/.78f)*t.slip);vertex(p);
    color(0xb9c3c9,0);for(int a=j;a<=j+1;a++)vertex(p+(r*cosf(a*.69813f)+u*sinf(a*.69813f))*rad);
   }
  }
 }
 glEnd();glDepthMask(true);glDisable(GL_BLEND);
}
void shadow(const Driver&a){
 if(inGap(a.s))return;
 glBegin(GL_QUADS);
 for(int i=0;i<32;i++){
  auto tick=[&](int j,float t){float q=j*PI/16;float y=2.94f*cosf(q)*t;
   float x=1.57f*sinf(q)*t;return road(a.s+y*cosf(a.yaw)-x*sinf(a.yaw)).pos(a.x+x*cosf(a.yaw)+y*sinf(a.yaw),.035f+a.level());};
  for(float b:{.01f,.68f}){
   float x=b<.5f?.68f:1;
   for(auto [j,t]:{pair{i,b},pair{i+1,b},pair{i+1,x},pair{i,x}}){color(0x080a12,(t==1?0:t>.6?.68:.94)/(1+a.lift));vertex(tick(j,t));}
  }
 }
 glEnd();
}
