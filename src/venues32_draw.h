// 使用固定世界投影生成深度，画面与重播中的阴影不会随镜头移动跳动。
// 枝叶图只需生成一次。以树枝为主轴画出二级枝杈和末端针束，近处剪影不再是整片三角形。
vector<unsigned char> branchMap(){
 constexpr int width=512;
 vector<unsigned char> map(width*width);
 auto segment=[&](V a,V b,float radius,float colour){
  V d=b-a;
  float L=max(.01f,d.dot(d));
  int x0=max(0,int(min(a.x,b.x)-radius-1)),x1=min(width-1,int(max(a.x,b.x)+radius+1));
  int y0=max(0,int(min(a.y,b.y)-radius-1)),y1=min(width-1,int(max(a.y,b.y)+radius+1));
  for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
   V v=V{x+.5f,y+.5f,0}-a;
   float t=sat(v.dot(d)/L),r=radius*(1-.62f*t);
   float q=sat(.74f+r-(v-d*t).len());
   auto& p=map[y*width+x];
   p=max(p,static_cast<unsigned char>(q*colour));
  }
 };
 Gen g{731};
 V root{256,0,0},tip{256,508,0};
 segment(root,tip,10.f,247.f);
 for(int i=0;i<36;i++)for(float sign:{-1.f,1.f}){
  float f=(i+.25f+g.f()*.56f)/36;
  V a=lerp(root,tip,f*.966f);
  float w=powf(max(.001f,sinf((f*.92f+.074f)*PI)),.79f);
  V b=a+V{sign*214.f*w*g.range(.52f,1.13f),g.range(25.f,117.f)*(1.f-.62f*f),0};
  segment(a,b,g.range(2.71f,4.64f),239);
  for(int j=0;j<15;j++){
   float t=(j+g.f())/15,spread=g.range(14,47)*(.56f+.44f*w);
   V m=lerp(a,b,t),e=m+V{sign*spread*g.range(.61f,1.07f),spread*g.range(-.7f,1.48f),0};
   segment(m,e,g.range(1.81f,3.43f),g.range(187,254));
   for(int q=0;q<6;q++){
    V next=lerp(m,e,g.f());
    segment(next,next+V{sign*g.range(-5,14),g.range(-9,16),0},g.range(.82f,1.77f),g.range(156,255));
   }
  }
 }
 // 第二通道给阔叶树。叶簇的暗面、叶尖和分枝空隙用独立笔划保留到缩小级别。
 vector<unsigned char> layers(width*width*2);
 for(int i=0;i<width*width;i++)layers[2*i]=map[i];
 fill(map.begin(),map.end(),0);
 Gen rng{8132};
 for(int k=0;k<87;k++){
  float theta=rng.f()*PI*2;
  V dir{cosf(theta),sinf(theta),0};
  V center=V{256,256,0}+dir*(sqrtf(rng.f())*204.f);
  float radius=rng.range(19.f,58.f);
  segment(V{256,256,0},center,1.61f,157);
  for(int j=0;j<53;j++){
   float a=rng.f()*6.283f;
   V x{cosf(a),sinf(a),0};
   V b=center+x*(sqrtf(rng.f())*radius);
   float length=rng.range(6.5f,18.f);
   float luminosity=rng.range(112,255);
   V lean=(x*.59f+dir*.5f+north*.36f).unit();
   segment(b-lean*(length*.37f),b+lean*length,rng.range(2.7f,6.4f),luminosity);
  }
 }
 for(int i=0;i<width*width;i++)layers[2*i+1]=map[i];
 return layers;
}
namespace GPU {
GLuint shader=0,buffer=0,fbo=0,shadow=0,soil=0,branches=0,harbourMap=0;
PFNGLGENFRAMEBUFFERSPROC genFbo=nullptr;
PFNGLBINDFRAMEBUFFERPROC bindFbo=nullptr;
PFNGLFRAMEBUFFERTEXTURE2DPROC depthImage=nullptr;
PFNGLCHECKFRAMEBUFFERSTATUSPROC status=nullptr;
GLint loc(const char* name){return glGetUniformLocation(shader,name);}
void number(const char* name,int n){glUniform1i(loc(name),n);}
void tone(const char* name,int c){glUniform3f(loc(name),((c>>16)&255)/255.f,((c>>8)&255)/255.f,(c&255)/255.f);}
void attributes(){
 glBindBuffer(GL_ARRAY_BUFFER,buffer);
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);
 glEnableClientState(GL_COLOR_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 glVertexPointer(3,GL_FLOAT,sizeof(Vert),(void*)offsetof(Vert,p));
 glNormalPointer(GL_BYTE,sizeof(Vert),(void*)offsetof(Vert,n));
 glColorPointer(4,GL_UNSIGNED_BYTE,sizeof(Vert),(void*)offsetof(Vert,rgba));
 glTexCoordPointer(4,GL_FLOAT,sizeof(Vert),(void*)offsetof(Vert,tex));
}
void release(){
 glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);
 glDisableClientState(GL_COLOR_ARRAY);glDisableClientState(GL_TEXTURE_COORD_ARRAY);
 glBindBuffer(GL_ARRAY_BUFFER,0);glActiveTexture(GL_TEXTURE0);glUseProgram(program);
}
void shoreline(){
 // 高度纹理像素覆盖三米方格；透明度编码当前水位以上的实际高度。
 constexpr int n=512;
 vector<unsigned char> map(n*n*4);
 auto coord=[](float x){return clamp(int((x+696.f)/3.f),0,511);};
 for(const auto& b:blocks){
  int left=coord(b.p.x-b.x),right=coord(b.p.x+b.x);
  int bottom=coord(b.p.y-b.y),top=coord(b.p.y+b.y);
  auto level=static_cast<unsigned char>(clamp(b.top-palette.water,0.f,255.f));
  for(int y=bottom;y<=top;y++)for(int x=left;x<=right;x++){
   auto *v=&map[(y*n+x)*4];
   if(level<=v[3])continue;
   v[0]=static_cast<unsigned char>(b.tint>>16);
   v[1]=static_cast<unsigned char>(b.tint>>8);
   v[2]=static_cast<unsigned char>(b.tint);
   v[3]=level;
  }
 }
 glActiveTexture(GL_TEXTURE13);GLint old=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&old);
 glBindTexture(GL_TEXTURE_2D,harbourMap);
 glTexSubImage2D(GL_TEXTURE_2D,0,0,0,n,n,GL_RGBA,GL_UNSIGNED_BYTE,map.data());
 glBindTexture(GL_TEXTURE_2D,old);glActiveTexture(GL_TEXTURE0);
}
void bake(){
 GLint old=0,oldViewport[4];glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING,&old);glGetIntegerv(GL_VIEWPORT,oldViewport);
 bindFbo(GL_DRAW_FRAMEBUFFER,fbo);glDrawBuffer(GL_NONE);
 if(status(GL_DRAW_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE){
  bindFbo(GL_DRAW_FRAMEBUFFER,old);throw runtime_error("venue depth buffer incomplete");
 }
 glPushAttrib(GL_DEPTH_BUFFER_BIT|GL_POLYGON_BIT|GL_ENABLE_BIT);
 glViewport(0,0,4096,4096);glEnable(GL_DEPTH_TEST);glDepthMask(true);glClear(GL_DEPTH_BUFFER_BIT);
 glEnable(GL_POLYGON_OFFSET_FILL);glPolygonOffset(1.35f,1.4f);
 glDisable(GL_BLEND);glDisable(GL_CULL_FACE);
 glActiveTexture(GL_TEXTURE7);GLint leafPrior=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&leafPrior);glBindTexture(GL_TEXTURE_2D,branches);
 glActiveTexture(GL_TEXTURE11);GLint prior=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&prior);glBindTexture(GL_TEXTURE_2D,0);
 glUseProgram(shader);number("shadowPass",1);
 attributes();glDrawArrays(GL_TRIANGLES,0,GLsizei(mesh.data.size()));
 number("shadowPass",0);glBindTexture(GL_TEXTURE_2D,prior);
 glActiveTexture(GL_TEXTURE7);glBindTexture(GL_TEXTURE_2D,leafPrior);release();
 glPopAttrib();bindFbo(GL_DRAW_FRAMEBUFFER,old);
 glViewport(oldViewport[0],oldViewport[1],oldViewport[2],oldViewport[3]);
}
}
void init(){
 using namespace GPU;
 if(shader)return;
 auto bind=[](auto& fn,const char* name){
  if(auto p=Guard31::procedure(name))fn=reinterpret_cast<remove_reference_t<decltype(fn)>>(p);
  else throw runtime_error("required OpenGL function "+string(name));
 };
 bind(genFbo,"glGenFramebuffers");bind(bindFbo,"glBindFramebuffer");
 bind(depthImage,"glFramebufferTexture2D");bind(status,"glCheckFramebufferStatus");
 shader=glCreateProgram();
 for(int pass:{0,1}){
  GLuint sh=glCreateShader(pass?GL_FRAGMENT_SHADER:GL_VERTEX_SHADER);
  const char* source=pass?venueFragment:venueVertex;
  glShaderSource(sh,1,&source,nullptr);glCompileShader(sh);
  GLint ok=0;glGetShaderiv(sh,GL_COMPILE_STATUS,&ok);
  if(!ok){char message[4096]={};glGetShaderInfoLog(sh,sizeof(message)-1,nullptr,message);throw runtime_error("venue GLSL "+string(message));}
  glAttachShader(shader,sh);
 }
 glLinkProgram(shader);GLint ok=0;glGetProgramiv(shader,GL_LINK_STATUS,&ok);
 if(!ok)throw runtime_error("venue shader link failed");
 glUseProgram(shader);
 number("skyTex",1);number("noiseTex",4);number("mirrorTex",8);number("depthTex",11);
 // 与拉力路线共用经校验的 Poly Haven CC0 扫描图集，数据选择见 field26.py。
 glActiveTexture(GL_TEXTURE6);GLint terrainPrior=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&terrainPrior);
 auto scan=readFile<char>("soil26.bin");
 if(scan.size()!=2048*2048*4)throw runtime_error("invalid terrain layers");
 number("landTex",6);soil=tex(6,2048,2048,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,scan.data(),true);
 Guard31::anisotropy(4.f);glBindTexture(GL_TEXTURE_2D,terrainPrior);
 glActiveTexture(GL_TEXTURE7);GLint leafPrior=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&leafPrior);
 number("branchTex",7);
 branches=tex(7,512,512,GL_RG,GL_UNSIGNED_BYTE,GL_RG8,branchMap().data(),true);
 Guard31::anisotropy(4.f);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 glBindTexture(GL_TEXTURE_2D,leafPrior);
 glActiveTexture(GL_TEXTURE13);GLint cityPrior=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&cityPrior);
 number("quayside",13);harbourMap=tex(13,512,512,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,nullptr);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 glBindTexture(GL_TEXTURE_2D,cityPrior);
 glGenBuffers(1,&buffer);genFbo(1,&fbo);
 glActiveTexture(GL_TEXTURE11);GLint old=0,prior=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&prior);
 glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING,&old);
 glGenTextures(1,&shadow);glBindTexture(GL_TEXTURE_2D,shadow);
 glTexImage2D(GL_TEXTURE_2D,0,GL_DEPTH_COMPONENT24,4096,4096,0,GL_DEPTH_COMPONENT,GL_UNSIGNED_INT,nullptr);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_COMPARE_MODE,GL_COMPARE_REF_TO_TEXTURE);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_COMPARE_FUNC,GL_LEQUAL);
 bindFbo(GL_DRAW_FRAMEBUFFER,fbo);depthImage(GL_DRAW_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,shadow,0);
 bindFbo(GL_DRAW_FRAMEBUFFER,old);glBindTexture(GL_TEXTURE_2D,prior);glActiveTexture(GL_TEXTURE0);glUseProgram(program);
 Guard31::glCheck("场地光照初始化");
}
void build(int routeID){
 if(!GPU::shader)init();
 geometry(routeID,[](const char*){});
 glBindBuffer(GL_ARRAY_BUFFER,GPU::buffer);
 glBufferData(GL_ARRAY_BUFFER,mesh.data.size()*sizeof(Vert),mesh.data.data(),GL_STATIC_DRAW);
 glBindBuffer(GL_ARRAY_BUFFER,0);
 GPU::shoreline();GPU::bake();
 if(test)report<<"venue "<<id<<" triangles "<<mesh.data.size()/3<<" chunks "<<mesh.blocks.size()<<endl;
#ifdef VENUE_VALIDATE
 printf("route %d geometry: %zu triangles %.1f MiB %zu chunks\n",id,mesh.data.size()/3,double(mesh.data.size())*sizeof(Vert)/1048576.,mesh.blocks.size());
#endif
 vector<Vert>().swap(mesh.data);mesh.start=0;
}
void draw(bool mirror,float shift,float tx,float ty,V right,V up){
 using namespace GPU;
 if(!shader||mesh.blocks.empty())return;
 glUseProgram(shader);glActiveTexture(GL_TEXTURE11);GLint prior=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&prior);glBindTexture(GL_TEXTURE_2D,shadow);
 glActiveTexture(GL_TEXTURE6);GLint landPrior=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&landPrior);glBindTexture(GL_TEXTURE_2D,soil);
 glActiveTexture(GL_TEXTURE7);GLint leafPrior=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&leafPrior);glBindTexture(GL_TEXTURE_2D,branches);
 glActiveTexture(GL_TEXTURE13);GLint oldMap=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&oldMap);glBindTexture(GL_TEXTURE_2D,harbourMap);
 number("reflected",mirror);number("world",int(palette.world));number("key",id);
 auto& l=lightFrame;
 bool cube=baking&&W==H;
 int cars=overview||baking||mirror?0:l.count;
 number("objects",cars);number("climate",l.climate);number("hour",l.hour);number("sky",l.sky);number("season",l.season);
 if(cars){
  glUniform3fv(loc("axles101"),cars*2,&l.axles[0].x);
  glUniform3fv(loc("body"),cars*2,&l.body[0].x);glUniform3fv(loc("measure"),cars,&l.size[0].x);
 }
 glUniform1f(loc("overlook"),overview?1.f:0.f);
 glUniform1f(loc("mileage"),odometer);
 glUniform1f(loc("plane"),planeZ);glUniform1f(loc("tick"),cube?0.f:clockT);
 glUniform3f(loc("camera"),eye.x,eye.y,eye.z);glUniform3f(loc("sideCamera"),right.x,right.y,right.z);glUniform3f(loc("upCamera"),up.x,up.y,up.z);
 bool reflected=!baking&&!mirror&&reflections&&!overview&&eye.z>planeZ+.3f;
 glUniform3f(loc("res"),float(W),float(H),reflected?1.f:0.f);tone("hot",palette.accent);tone("warm",palette.secondary);
 attributes();bool transparent=false;
 for(const auto& b:mesh.blocks){
  V d=b.mid-eye;float z=d.dot(view),radius=b.radius;
  if(z<-radius)continue;
  float depth=max(z,0.f);
  if(!overview&&z-radius>min(b.limit,mirror?248.f:baking?610.f:1800.f))continue;
  if(abs(d.dot(right)+shift*z*tx)>depth*tx+radius*(1.72f+tx*.56f))continue;
  if(abs(d.dot(up))>depth*(ty+.14f)+radius*(1.62f+ty*.49f))continue;
  if(cube&&b.start>=clearStart)break;
  if(!transparent&&b.start>=clearStart){
   transparent=true;glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(false);
  }
  glDrawArrays(GL_TRIANGLES,b.start,b.n);
 }
 if(transparent){glDisable(GL_BLEND);glDepthMask(true);}
 glBindTexture(GL_TEXTURE_2D,oldMap);glActiveTexture(GL_TEXTURE7);
 glBindTexture(GL_TEXTURE_2D,leafPrior);glActiveTexture(GL_TEXTURE6);
 glBindTexture(GL_TEXTURE_2D,landPrior);glActiveTexture(GL_TEXTURE11);
 glBindTexture(GL_TEXTURE_2D,prior);release();
}
