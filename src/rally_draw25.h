namespace Rally{
#include "ridge_shader25.h"
GLuint program25=0,meshes=0,brush26=0,atlas25=0,decal=0,stones=0;
#ifdef CHIJING_RETAIL
#include "rally32_rig.h"
RallyRig32 veteran33;GLuint oldDecal33=0;
#include "rally_circuit.h"
#else
Field::Kit polo;
#endif
struct Point25 {V p,n;unsigned char r,g,b,m;};
struct Batch{int i,n;V p;float bound;};
vector<Point25>points;
vector<Batch>batches;
int from=0;
void batch(V p,float radius){
 int i=int(points.size());if(i>from)batches.push_back({from,i-from,p,radius});from=i;
}
void pt(V p,V n,int col,int m){points.push_back({p,n,(unsigned char)(col>>16),(unsigned char)(col>>8),(unsigned char)col,(unsigned char)m});}
void quad(V a,V b,V c,V d,int color,int kind=5){
 V n=(b-a).cross(d-a).unit();
 for(V p:{a,b,c,d})pt(p,n,color,kind);
}
void box(V p,V x,V y,V z,int c){
 auto side=[&](V a,V b,V h){for(int d:{1,-1})quad(p+h*d-a-b,p+h*d+a-b,p+h*d+a+b,p+h*d-a+b,c);};
 side(x,y,z);side(y,z,x);side(z,x,y);
}
void panel(V p,V u,V v){
 pt(p-u+v,{.012f,.501f},0,6);pt(p+u+v,{.99f,.501f},0,6);pt(p+u-v,{.99f,.992f},0,6);pt(p-u-v,{.012f,.992f},0,6);
}
unsigned state25=0;
float random25(){state25=1664525*state25+1013904223;return (state25>>8)/16777216.f;}
float hash25(int x,int y){unsigned a=unsigned(x)*319886239u+unsigned(y)*16712731u;a^=a>>16;a*=0x7feb352d;a^=a>>15;return float(a&0xffffff)/16777215.f;}
float fb(float x,float y){
 int i=int(floorf(x)),j=int(floorf(y));float u=ease(x-i),v=ease(y-j);
 return mix(mix(hash25(i,j),hash25(i+1,j),u),mix(hash25(i,j+1),hash25(i+1,j+1),u),v);
}
#include "basin26.h"
void rock(V p,float r){
 V edge[8],cap[8];float h=r*(.48f+.56f*random25());
 for(int j=0;j<8;j++){
  V v={cosf(j*PI/4),sinf(j*PI/4),0};float l=r*(.7f+.4f*random25());
  edge[j]=p+v*l-Z*.26f*r;
  cap[j]=p+v*(l*.65f)+Z*(h*(.53f+.32f*random25()));
 }
 int c=random25()<.5f?0x7a6756:0x62594f;
 for(int j=0;j<8;j++){int k=(j+1)%8;quad(edge[j],edge[k],cap[k],cap[j],c,8);quad(cap[j],cap[k],p+Z*h,p+Z*h,0x8a7a68,8);}
}
void gateway(float s,bool start){
 auto q=sample(s);V r=q.r(),f=q.f();
 for(int d:{-1,1}){
  box(q.at(d*5,2.81f),r*.37f,f*.51f,Z*2.81f,0x18222a);
  for(int i=0;i<10;i++)box(q.at(d*5,1.24f+.38f*i),r*.39f,f*.53f,Z*.066f,start?0xf1542a:0xecebe4);
  for(int j=0;j<8;j++){
   auto t=sample(s+(start?-1:1)*(6+5*j));V o=t.at(5.91f*d);
   box(o+Z*2,r*.025f,f*.026f,Z*2.29f,0x302721);
   box(o+r*(d*.41f)+Z*2.68f,r*.38f,f*.026f,Z*1.59f,j%2?0xfc4c18:0x182939);
  }
 }
 box(q.at(0,5.26f),r*5.4f,f*.45f,Z*.688f,0x192832);
 panel(q.at(0,5.28f)-f*.46f,r*2.24f,Z*.574f);
 for(int d:{-1,1})for(int j=0;j<5;j++)for(int k=0;k<3;k++)
  box(q.at(d*(2.686f+j*.507f),4.874f+.39f*k)-f*.465f,r*.25f,f*.025f,Z*.191f,(j+k)%2?0xff5324:0xf7efe4);
}
#include "crag27.h"
#ifdef CHIJING_RETAIL
#include "rally32_world.h"
#endif
void corridor(){
#ifdef CHIJING_RETAIL
 gateway(-2,true);batch(sample(-2).p,62);gateway(length,false);batch(sample(length).p,62);
 scape32();
#else
 gateway(-2,true);gateway(length,false);batch({},10000);
#endif
 if(ss==3)viaduct27();
 for(int m=-62;m<length+129;m++){
  auto q=sample(m);V f=q.f(),r=q.r();
  const float sides[]={-11,-6.6f,-4.55f,-2,0,2,4.55f,6.6f,11};
  auto edge=[](int s,float x){
   V v=verge27(s,x);auto cut=shelf27(s);
   int material=int(bridge(s)*255);
   if(cut.w>0)material=cut.side==1?int(29*cut.w):int(64+29*cut.w);
#ifdef CHIJING_RETAIL
   int fluid=ford(s)>.001f?129+int(ford(s)*126):int(mud32(s,x)*126);
   int c=(int(loose32(s)*255)<<16)|(fluid<<8)|material;
#else
   int c=(int(rocks(s)*255)<<16)|(int(ford(s)*255)<<8)|material;
#endif
   pt(v,{(v-sample(s).p).dot(sample(s).r()),float(s),half(s)},c,1);
  };
  for(int j=0;j<8;j++){edge(m,sides[j]);edge(m+1,sides[j]);edge(m+1,sides[j+1]);edge(m,sides[j+1]);}
  for(int side:{1,-1}){
   auto cut=shelf27(m+.5f);
   if(cut.w>0)bank27(m,side,cut);
   int color=side==1?0xf25018:0xf6f0d9;
   if((m%34==0||abs(q.k)>.016f&&m%10==0)&&(!cut.side||cut.side==side&&m%10!=0)){
    V base=q.at((half(m)+.82f)*side,-.27f);
    if(cut.w>0)base.z=zAt(m,(half(m)+.82f)*side)-.27f;
#ifdef CHIJING_RETAIL
    else base.z=zAt(m,(half(m)+.82f)*side)-.37f;
#endif
    box(base+Z*.59f,r*.05f,f*.055f,Z*.62f,0xd3c6b1);
    box(base+Z*1.04f,r*.056f,f*.061f,Z*.115f,0x23292d);
    box(base+Z*1.09f,r*.059f,f*.065f,Z*.044f,color);
   }
   if(m%10==0&&q.k*side<-.012f){
    V h=q.at((half(m)+(cut.side?.76f:1.36f))*side,1.16f);
    box(h-Z*.756f,r*.05f,f*.04f,Z*.78f,0x615344);
    box(h,r*.55f,f*.038f,Z*.46f,0xffc435);
    quad(h-r*.553f-Z*.463f+f*.041f,h+r*.553f-Z*.463f+f*.041f,h+r*.553f+Z*.463f+f*.041f,h-r*.553f+Z*.463f+f*.041f,0x807b6f);
    for(int k:{-1,1}){V p=h-f*.088f;quad(p+r*(.14f*side),p+r*(.49f*side)+Z*(k*.417f),p+r*(.08f*side)+Z*(k*.417f),p-r*(.27f*side),0x191c1a);}
   }
   if(bridge(m)>.21f){
#ifdef CHIJING_RETAIL
    auto foot=[&](float t){
     auto p=sample(t).at(3.744f*side);p.z=zAt(t,3.744f*side);return p;
    };
    V b=foot(m),next=foot(m+1),mid=(b+next)*.5f;
    // 护木沿桥面坡度连接，板端与立柱均有锚固，避免一米一节的台阶。
    for(float h:{.436f,.79f}){
     box(mid+Z*h,(next-b)*.504f,r*.063f,Z*.079f,h>.53f?0x806548:0x614b39);
    }
    if(m%3==0){
     box(b+Z*.354f,f*.089f,r*.094f,Z*.576f,0x463933);
     box(b+Z*.904f,f*.092f,r*.101f,Z*.046f,0xe6d198);
     for(float h:{.436f,.79f})rod32(b-r*(.09f*side)+Z*h,b-r*(.107f*side)+Z*h,.021f,0x303a39,6);
    }
#else
    V b=q.at(3.744f*side);box(b+Z*.62f,f*.54f,r*.094f,Z*.108f,0x5d4634);
    if(m%3==0)box(b+Z*.34f,f*.07f,r*.08f,Z*.5f,0x463933);
#endif
   }
   if(cut.w>.001f){
    // 山壁脚下的耐旱草簇与碎岩间生，崖外不再按原坡高放草。
    if(side==cut.side||cut.index==2||cut.index==3||hash25(m,650)>.63f)continue;
    float x=side*(half(m)+.84f+.49f*hash25(m,651));
    V c=q.at(x);c.z=zAt(m,x)-.073f;
    V top=c+Z*(.18f+hash25(m,654)*.53f);
    float k=int(hash25(m,655)*4);
    for(float t:{-.7f,.71f}){
     V u=(r*t+f)*.45f;
     pt(c-u,{0,1,k},0xc8b994,7);pt(c+u,{1,1,k},0xc8b994,7);
     pt(top+u,{1,0,k},0xc8b994,7);pt(top-u,{0,0,k},0xc8b994,7);
    }
    continue;
   }
   if((ss==1||ss==3&&pass26(q.p.x)>135)&&m%6==0||random25()<.056f){
    V b=q.at((7+random25()*5)*side);b.z=ground(b.x,b.y)+.1f;
    rock(b,(ss==1?.34f:0.13f)+random25()*(ss==1?2.22f:ss==3&&pass26(q.p.x)>109?1.67f:.52f));
   }
   if(bridge(m)<.02f&&ford(m)<.25f){
    float density=fb(m*.019f,side*224.f);
    for(int n=0;n<5;n++){
     if(random25()>.53f+density*.47f)continue;
     float x=side*(half(m)+.84f+random25()*(n>=3?8:3.9f));
     V c=q.at(x)+f*(random25()-.5f);
     c.z=mix(zAt(m,x),ground(c.x,c.y)-.16f,ease((abs(x)-4.86f)/4.5f))-.18f;
     float h=(.29f+random25()*.49f)*(.66f+.76f*density);
     int variety=int(random25()*4),shade=random25()>.5f?0xebe8d6:0xc5c6af;
     V top=c+Z*h+r*.057f;
     for(float d:{-.64f,.69f}){
      V axis=(r+f*d)*(.38f+.33f*random25());
      pt(c-axis,{0,1,float(variety)},shade,7);pt(c+axis,{1,1,float(variety)},shade,7);
      pt(top+axis,{1,0,float(variety)},shade,7);pt(top-axis,{0,0,float(variety)},shade,7);
     }
    }
   }
  }
  if((m+62)%72==71)batch(sample(m-36).p,ss==3?95:62);
 }
 batch(sample(length+115).p,132);
}
GLint un(const char*k){return glGetUniformLocation(program25,k);}
void boot(){
 if(program25)return;
 program25=glCreateProgram();
 for(int j:{0,1}){
  auto s=glCreateShader(j?GL_FRAGMENT_SHADER:GL_VERTEX_SHADER);const char*code=j?rfs:rvs;
#ifdef CHIJING_RETAIL
  string source(code);source.insert(source.find('\n')+1,"#define RIDGE32 1\n");code=source.c_str();
#endif
  glShaderSource(s,1,&code,0);
  glCompileShader(s);int ok=0;glGetShaderiv(s,GL_COMPILE_STATUS,&ok);char msg[4096]={};
  if(!ok){glGetShaderInfoLog(s,sizeof(msg)-1,0,msg);throw runtime_error(msg);}glAttachShader(program25,s);((PFNGLDELETESHADERPROC)wglGetProcAddress("glDeleteShader"))(s);
 }
 glLinkProgram(program25);int ok=0;glGetProgramiv(program25,GL_LINK_STATUS,&ok);if(!ok)throw runtime_error("rally shader link");
 glUseProgram(program25);
 glUniform1i(un("cloud25"),1);glUniform1i(un("noise25"),4);
 glUniform1i(un("brush26"),0);
 brush26=tex(0,1024,1024,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,readFile<char>("sea-brush26.bin").data(),true);
 glUniform1i(un("soil26"),15);
 atlas25=tex(15,2048,2048,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,readFile<char>("soil26.bin").data(),true);
 Guard31::anisotropy(8.f);
 glUniform1i(un("stone25"),13);glUniform1i(un("decal25"),14);
 stones=tex(13,1024,1024,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,readFile<char>("sea-gravel25.bin").data(),true);
 Guard31::anisotropy(12.f);
 loadCars101();
 glGenBuffers(1,&meshes);glActiveTexture(GL_TEXTURE0);
}
void loadStage(int k){
 if(ss==k&&meshes)return;
 boot();layout(k);points.clear();points.reserve(ss==3?15500000:6500000);batches.clear();from=0;
 state25=76344+ss;alpine();if(test)report<<"terrain base "<<points.size()<<endl;terrain();if(test)report<<"near field "<<points.size()<<endl;corridor();
 glBindBuffer(GL_ARRAY_BUFFER,meshes);glBufferData(GL_ARRAY_BUFFER,points.size()*sizeof(Point25),points.data(),GL_STATIC_DRAW);
 glBindBuffer(GL_ARRAY_BUFFER,0);
#ifdef CHIJING_RETAIL
 Guard31::glCheck("拉力赛道网格");
#endif
 report<<"Tianshan SS "<<ss+1<<" length "<<length<<" notes "<<book.size()<<" vertices "<<points.size()<<endl;
 vector<Point25>().swap(points);
}
void projection(V p,V aim,float lens,float roll){
 eye=p;view=(aim-p).unit();V right=view.cross(Z).unit(),up=right.cross(view);
 glViewport(0,0,W,H);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 glDisable(GL_CULL_FACE);glDisable(GL_SAMPLE_ALPHA_TO_COVERAGE);glDepthMask(true);glDisable(GL_BLEND);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();
 float dist25=.148f,h=dist25*tanf(lens*.5f*D),w=h*float(W)/H;
 glFrustum(-w,w,-h,h,dist25,40500);
 float m[]={right.x,up.x,-view.x,0,right.y,up.y,-view.y,0,right.z,up.z,-view.z,0,0,0,0,1};
 glRotatef(roll,0,0,1);glMultMatrixf(m);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
#ifdef CHIJING_RETAIL
 // 车库拍照、设置和重切赛道可能改写多纹理绑定。每帧进入拉力时明确恢复自己的贴图。
 glActiveTexture(GL_TEXTURE13);glBindTexture(GL_TEXTURE_2D,stones);
 glActiveTexture(GL_TEXTURE14);glBindTexture(GL_TEXTURE_2D,decal);
 glActiveTexture(GL_TEXTURE15);glBindTexture(GL_TEXTURE_2D,atlas25);
#endif
 glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,brush26);
 glUseProgram(program25);glUniform3f(un("eye25"),p.x,p.y,p.z);glUniform1i(un("stage25"),ss);
 glUniform1f(un("time25"),clockT);glUniform1i(un("group25"),0);
 glDisable(GL_DEPTH_TEST);glBegin(GL_QUADS);for(int d:{-1,1})vertex(eye+view*4+right*(12.f*d)-up*8);for(int d:{1,-1})vertex(eye+view*4+right*(12.f*d)+up*8);glEnd();
 glEnable(GL_DEPTH_TEST);
}
#ifdef CHIJING_RETAIL
#include "works_ridge.h"
#endif
void shell(Trace t,bool shade){
 Pos q=sample(t.s);V p=q.at(t.x);p.z=zAt(t.s,t.x)+t.h;
 if(!shade)p.z+=a.dip+.009f*a.shake*sinf(117*elapsed);
 float yaw=q.yaw+t.yaw;
#ifdef CHIJING_RETAIL
 if(showCar102()>=2){drawWorks102(t,shade,p,yaw);return;}
#endif
 const bool polo33=showCar102()==1;
 glActiveTexture(GL_TEXTURE14);glBindTexture(GL_TEXTURE_2D,polo33?oldDecal33:decal);glActiveTexture(GL_TEXTURE0);
 if(polo33)veteran33.begin();else polo.begin();
 auto shell33=[polo33](){if(polo33)veteran33.at(0,{});else polo.at(0,{});};
 auto wheel33=[polo33](int d){(polo33?veteran33:polo).wheel(a.spin,d);};
 glUseProgram(program25);glUniform1i(un("group25"),2);
#ifdef CHIJING_RETAIL
 glUniform1i(un("livery32"),boardMode29==int(speedLimit)&&showCar102()==machine102?passport32.finishPaint:0);
#endif
 glUniform1f(un("ghost25"),shade);glUniform1f(un("mud25"),a.dirt);glUniform1f(un("stop25"),a.brake+a.hand);
 if(!shade&&wreck28.active){
  auto &b=wreck28;V f=b.front,l=b.left,z=b.up,o=b.center();
  float m[]={f.x,f.y,f.z,0,l.x,l.y,l.z,0,z.x,z.y,z.z,0,o.x,o.y,o.z,1};
  glPushMatrix();glMultMatrixf(m);glTranslatef(0,0,-.72f);shell33();
  for(float x:{-1.29f,1.27f})for(int d:{-1,1}){
   glPushMatrix();glTranslatef(x,d*.834f,.325f);
#ifdef CHIJING_RETAIL
   wheel33(d);
#else
   glRotatef(a.spin/D,0,1,0);glScalef(1,d,1);polo.at(1,{});
#endif
   glPopMatrix();
  }
  glPopMatrix();polo.end();return;
 }
 glPushMatrix();glTranslatef(p.x,p.y,p.z+.013f);glRotatef(-yaw/D,0,0,1);
 glPushMatrix();glTranslatef(0,0,.451f);glRotatef(-t.pitch/D,0,1,0);glRotatef(t.roll/D,1,0,0);
 glTranslatef(0,0,-.451f);shell33();glPopMatrix();
 for(float x:{-1.29f,1.27f})for(int d:{-1,1}){
  float y=d*.834f;
  float z=.325f+(t.h>.04f?t.pitch*x-.046f:zAt(t.s+x*cosf(t.yaw)+y*sinf(t.yaw),t.x+x*sinf(t.yaw)-y*cosf(t.yaw))-p.z);
  glPushMatrix();glTranslatef(x,y,z);
#ifdef CHIJING_RETAIL
  if(x>0)glRotatef(-a.steer*(.072f+.489f/(1+a.v*a.v*.00297f))/D,0,0,1);
  wheel33(d);
#else
  if(x>0)glRotatef(-a.steer*19.f,0,0,1);
  glRotatef(a.spin/D,0,1,0);glScalef(1,d,1);polo.at(1,{});
#endif
  glPopMatrix();
 }
 glPopMatrix();polo.end();
}
// 基于同一条实跑轨迹计算车身、里程差与到达状态。静止发车也能取到第一个样本。
Trace ghostPose32(){
 if(ghost.empty())return {};
 float now=elapsed+penalty;
 auto it=lower_bound(ghost.begin(),ghost.end(),now,[](const Trace& t,float x){return t.time<x;});
 if(it==ghost.begin())return ghost.front();
 if(it==ghost.end())return ghost.back();
 auto l=it[-1],r=*it;float u=sat((now-l.time)/max(.001f,r.time-l.time));
 for(auto m:{&Trace::s,&Trace::x,&Trace::yaw,&Trace::h,&Trace::pitch,&Trace::roll})l.*m=mix(l.*m,r.*m,u);
 l.time=now;return l;
}
void ghostDraw(){
 if(wreck28.active||!showGhost||ghost.empty()||!(scene==Live||(scene==Count&&cin>=3.15f)))return;
 if(elapsed+penalty>=ghost.back().time)return;
 Trace l=ghostPose32();Pos q=sample(l.s);
 V p=q.at(l.x);p.z=zAt(l.s,l.x)+l.h;
 V line=p-eye;float d=line.len();
 if(d>=500||line.dot(view)<-2.9f)return;
 if(d>2.44f&&d<420.f){
  float separation=hypotf(l.s-a.s,l.x-a.x);
  glUseProgram(program25);
  glUniform1f(un("ghostOpacity25"),.38f+.62f*sat(separation/3.6f));
  Ghost32::shell([&](){shell(l,true);});
  glUniform1f(un("ghost25"),0);
 }
 float c=cosf(l.yaw),s=sinf(l.yaw);
 Ghost32::beacon(p,q.f()*c+q.r()*s+Z*tanf(clamp(l.pitch,-.8f,.8f)),
                 q.r()*c-q.f()*s-Z*tanf(clamp(l.roll,-.8f,.8f)),true,program25);
}
#include "light27.h"
#include "wake26.h"
#ifdef CHIJING_RETAIL
#include "rally32_spray.h"
#include "rally32_weather.h"
#endif
#include "flame28.h"
#include "impact28.h"
void view25(bool menu){
 if(ss<0)loadStage(retail31?0:3);
 auto q=sample(a.s);V f=q.f(),r=q.r(),p=q.at(a.x,a.height);p.z=zAt(a.s,a.x)+a.height;
 float h=cin;bool beauty=menu||scene==Card||scene==Results;
 V u=f*cosf(a.camTurn)+r*sinf(a.camTurn),eye25=p-u*6.22f+Z*(2.25f-q.grade*6.f),at=p+f*6+Z*(.89f+q.grade*6);
 float lens=50+sat(a.v/52)*6,tilt=0;
 if(camera==1){eye25=p-u*4.43f+Z*(1.744f-q.grade*4);lens=63;}
 if(camera==2){
  eye25=p+u*.36f+Z*(retail31?1.67f:1.48f);at=p+u*9+Z*(1.046f+a.pitch*8);lens=69;
 }
 if(scene==Replay&&!menu){
  float t=cin-5*shot;
  auto b=sample(filmMark);
  if(shot==0){
   float side=practice()?float(cuts27[practice27].side):ss==1?-1.f:1.f;
   eye25=b.at(7.27f*side,ss==1?1.62f:1.04f)+b.f()*(4-t*.83f);
   at=p+Z*.77f;lens=23+21*sat(1-(p-eye25).len()/36);
  }else if(shot==1){
   if(ss==3){
    // 在外弯临空侧跟随，车身和身后盘旋的尘带同时可见。
    eye25=p+r*((practice()?cuts27[practice27].side:1)*(21.5f+t*.9f))+Z*(12.5f+t*2.4f)+f*(10-t*5.5f);
   }else eye25=p-r*(20-t*1.6f)+Z*(18+t*1.44f)+f*(13-t*3.75f);
   at=p+Z*.65f-f*2;lens=47;
  }else{
   eye25=p+f*(5.89f-.49f*t)-r*(2.39f+.481f*t)+Z*(1.395f+q.grade*(5.89f-.49f*t)+.26f*cosf(t));
   at=p+Z*.67f;lens=34;
  }
 }else if(beauty){
  float t=clockT*.246f;
  float shift=menu?1.42f:1.53f;
#ifdef CHIJING_RETAIL
  shift=menu?1.44f:.34f;
#endif
  eye25=p+f*(-5.76f+.47f*sinf(t))+r*(3.39f+1.32f*cosf(t))+Z*(1.29f+.36f*cosf(t*.81f));
  at=p+Z*.815f-r*shift-f*.22f;lens=34.6f;
#ifdef CHIJING_RETAIL
  if(!menu){
   // 操作卡片占据左右栏，中间留足整车轮廓；冲线后避免追拍镜头压过车顶。
   at=p+Z*.724f-r*shift-f*.18f;lens=43.8f;
   eye25=eye25-f*.48f+Z*.092f;
   if(scene==Card&&preview102>=0){
    const float yaw=(view102==0?.735f:view102==1?1.571f:2.43f)+.118f*sinf(clockT*.42f);
    const float dist=view102==1?7.62f:7.36f;
    float front=dist*cosf(yaw),side=dist*sinf(yaw);
    eye25=p+f*front+r*side+Z*((view102==1?1.23f:1.57f)+q.grade*front+.102f*cosf(clockT*.356f));
    at=p+Z*.557f;lens=32.4f;
   }
  }
#endif
 }else if(scene==Count&&h<3.15f){
  // 拉力摄影机沿碎石路的切线移动，最后退到玩家所选的追尾高度。
  auto slope=[&](float y,float x,float z){return p+f*y+r*x+Z*(z+y*q.grade+x*q.bank);};
  float hand=ss%2?1.f:-1.f,motion=Bind31::cfg.reduced?.24f:1.f;
  if(h<1.38f){
   float s=ease(h/1.38f)*motion;
   eye25=slope(5.29f-.53f*s,hand*(1.74f+1.36f*s),1.44f-.89f*s);
   at=slope(.33f,0,.71f);lens=35.f+3*s;tilt=motion*(-.76f+s*.63f);
  }else{
   float s=ease((h-1.38f)/1.77f),v=1-(1-s)*motion;
   bool close=camera==1;
   eye25=slope(-mix(4.82f,close?4.43f:6.22f,v),-hand*2.38f*(1-v),mix(.72f,close?1.744f:2.25f,v));
   at=slope(mix(-.32f,6.f,s*s),0,.747f+.143f*s);lens=mix(38.f,close?63.f:50.f,v);
  }
 }else if(scene==Cross){
  float d=a.x>0?-1.f:1.f;
  if(h<1.17f&&!Bind31::cfg.reduced){
   // 路肩固定机位跟焦，随后从扬尘中抬起，看到完整赛段与山体。
   float y=goal27()+9.44f;
   auto trip=sample(y);
   eye25=trip.at(d*4.08f);eye25.z=max(eye25.z,zAt(y,d*4.08f))+1.04f;
   at=p+Z*.79f;
   lens=clamp(2*atanf(1.79f/max(1.f,(p-eye25).len()))/D,19.f,51.f);
  }else{
   float v=Bind31::cfg.reduced?.21f:ease((h-1.17f)/1.93f);
   float dist=6.42f+9.8f*v;
   eye25=p-f*dist+r*(d*(2.52f+1.65f*v))+Z*(1.71f+6.52f*v-q.grade*dist);
   at=p+Z*.768f+f*(v*4.f);lens=35.f+8.f*v;
  }
 }else{
  float j=Bind31::motion()*(a.shake*.045f+impact*.369f)*(scene==Hold?0.f:1.f);
  eye25=eye25+Z*(j*sinf(elapsed*74)+.18f*a.height);
  tilt=a.lean*18+impact*1.36f*sinf(elapsed*24);
  if(camera!=2)at=at+r*(a.side*.106f);
#ifdef CHIJING_RETAIL
  if(camera!=2){
   // 快弯沿下一小段路书轻微预瞄。镜头依旧由车辆姿态驱动，不改动物理朝向。
   auto farPoint=sample(a.s+clamp(a.v*.42f,4.f,18.f));
   float yawAhead=remainderf(farPoint.yaw-q.yaw,2*PI);
   at=at+r*(clamp(yawAhead,-.58f,.58f)*1.8f);
  }
#endif
  auto c=shelf27(a.s);
  if(c.w>0&&camera==0){
   eye25=eye25+Z*(c.w*1.07f)+r*(c.side*c.w*.68f);
   at=at+r*(c.side*c.w*.43f)-Z*(.12f*c.w);
   lens+=3.3f*c.w;
  }
  if(camera==0&&(retail31||ss==3)){
   float slide=a.driftView;
   eye25=eye25-u*(slide*2.21f)+Z*(slide*(.47f-q.grade*2.21f));
   at=at-Z*(.64f*c.w+.92f*slide);
   lens+=1.85f*slide;
  }
 }
 if(lookingBack26()&&!menu){
  eye25=p+u*6.28f-r*2.26f+Z*(1.71f+q.grade*6.2f);at=p+Z*1.01f;lens=44;tilt*=.31f;
 }
 if(ss==3&&(scene!=Replay||shot==2)&&!beauty){
  // 回望和大幅甩尾时镜头不能钻进山体，按镜头所在的路桩限制横移。
  float t=a.s+(eye25-p).dot(f);auto c=shelf27(t);
  if(c.w>0){
   Pos b=sample(t);float d=(eye25-b.p).dot(b.r())*c.side;
   float x=lip27(t,-c.side,c)-.55f;
   eye25=eye25+b.r()*(c.side*max(0.f,-x-d));
  }
 }
 if(!menu&&wreck28.active){
  auto &b=wreck28;
  p=b.center();u=V{b.front.x,b.front.y,0}.unit();
  if(b.wetAt>0){p.z=max(p.z,b.water+.25f);p=p+(b.splash-p)*ease((b.age-b.wetAt)/2.01f);}
  float d=ease(b.age/1.32f),shake=b.shock*Bind31::motion()*.091f*sinf(b.age*63.f);
  eye25=p+b.lookFrom*(6.8f+3.43f*d)+Z*(2.84f+1.7f*d+shake);
  // 车落下山坡后，让镜头越过近处凸起，避免穿过地表。
  for(int j=1;j<=7;j++){
   float t=j/7.f;V c=p+(eye25-p)*t;
   eye25.z+=max(0.f,b.groundAt(c)+.42f-c.z)/t;
  }
  at=p+Z*(b.wetAt>0?1.06f:0.f);tilt=shake*4;lens=54-10*d;
 }else if(!menu&&(scene==Live||scene==Hold||scene==Replay)){
  float surge=sat(a.burst*.2f);
  lens+=Bind31::cfg.fov+Bind31::motion()*(6.4f*surge+1.85f*surge*a.blast)*(scene==Replay?.33f:1.f);
  if(camera!=2&&scene==Live&&!lookingBack26())eye25=eye25-u*(.43f*surge);
 }
 RockLight27::begin(p);
 projection(eye25,at,lens,tilt);
 V origin=RockLight27::center;
 glUniform1i(un("depth27"),11);glUniform1i(un("lit27"),(retail31||ss==3)&&RockLight27::ready);
 glUniform3f(un("origin27"),origin.x,origin.y,origin.z);
 glUniform1i(un("wreck28"),int(wreck28.active));
 glUniform3f(un("car25"),p.x,p.y,p.z);glUniform3f(un("dir25"),u.x,u.y,u.z);glUniform1i(un("group25"),1);
 glBindBuffer(GL_ARRAY_BUFFER,meshes);glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_COLOR_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);
 glVertexPointer(3,GL_FLOAT,sizeof(Point25),0);glNormalPointer(GL_FLOAT,sizeof(Point25),(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,sizeof(Point25),(void*)24);
 for(auto b:batches){
  V d=b.p-eye;float forward=d.dot(view);
  float bounds=abs(b.bound),dist=d.len();
  if(dist<(b.bound<0?39300:3560)+bounds&&forward+bounds*1.61f>dist*.22f)glDrawArrays(GL_QUADS,b.i,b.n);
 }
 glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glBindBuffer(GL_ARRAY_BUFFER,0);
 shell(trace(),false);ghostDraw();
 if(!wreck28.active){
  tail();
#ifdef CHIJING_RETAIL
  spray32();rain32(menu,lens);
#endif
  flame28();
 }else impact28();
 RockLight27::finish();glUseProgram(0);glActiveTexture(GL_TEXTURE0);
}
}
