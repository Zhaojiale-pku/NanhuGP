// 静态山体和标志共用正交深度图。光空间以整数个纹素移动，只有车驶出缓存中心区才更新。
namespace RockLight27{
constexpr int resolution=3072;
GLuint fb=0,depth=0;
V center{999999,0,0};
bool ready=false,bound=false;
GLint prev=0;
void begin(V p){
#ifdef CHIJING_RETAIL
 static int prevStage=-1;
 if(prevStage!=ss){center={999999,0,0};prevStage=ss;}
#else
 if(ss!=3)return;
#endif
 static auto gen=(PFNGLGENFRAMEBUFFERSPROC)wglGetProcAddress("glGenFramebuffers");
 static auto bind=(PFNGLBINDFRAMEBUFFERPROC)wglGetProcAddress("glBindFramebuffer");
 static auto attach=(PFNGLFRAMEBUFFERTEXTURE2DPROC)wglGetProcAddress("glFramebufferTexture2D");
 static auto check=(PFNGLCHECKFRAMEBUFFERSTATUSPROC)wglGetProcAddress("glCheckFramebufferStatus");
 if(!(gen&&bind&&attach&&check))return;
 glActiveTexture(GL_TEXTURE11);glGetIntegerv(GL_TEXTURE_BINDING_2D,&prev);bound=true;
 if(!fb){
  gen(1,&fb);bind(GL_FRAMEBUFFER,fb);
  depth=tex(11,resolution,resolution,GL_DEPTH_COMPONENT,GL_UNSIGNED_INT,GL_DEPTH_COMPONENT24,nullptr);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
  attach(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,depth,0);
  glDrawBuffer(GL_NONE);glReadBuffer(GL_NONE);
  ready=check(GL_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE;bind(GL_FRAMEBUFFER,0);
  report<<"SS04 rock light "<<resolution<<" ready "<<ready<<endl;
 }
 if(ready&&(p-center).len()>52){
#ifdef CHIJING_RETAIL
  constexpr V lights[]={{.64f,.59f,.47f},{-.23f,.72f,.49f},{1.f,.18f,.155f},{.914f,.42f,.358f}};
  V l=lights[ss].unit(),u=l.cross(Z).unit(),v=l.cross(u);
#else
  V l=V{.914f,.42f,.358f}.unit(),u=l.cross(Z).unit(),v=l.cross(u);
#endif
  auto round27=[](float x){return roundf(x*8)*.125f;};
  center=u*round27(p.dot(u))+v*round27(p.dot(v))+l*round27(p.dot(l));
  bind(GL_FRAMEBUFFER,fb);glViewport(0,0,resolution,resolution);
  glUseProgram(0);glDisable(GL_CULL_FACE);glDisable(GL_BLEND);glEnable(GL_DEPTH_TEST);glDepthMask(true);glClear(GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(-192,192,-192,192,-560,560);
  float m[]={u.x,v.x,l.x,0,u.y,v.y,l.y,0,u.z,v.z,l.z,0,-u.dot(center),-v.dot(center),-l.dot(center),1};
  glMultMatrixf(m);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
  glBindBuffer(GL_ARRAY_BUFFER,meshes);glEnableClientState(GL_VERTEX_ARRAY);glVertexPointer(3,GL_FLOAT,sizeof(Point25),0);
#ifdef CHIJING_RETAIL
  // 草叶使用带透明区域的交叉面，不让其整个矩形投下方块阴影。
  glPushAttrib(GL_COLOR_BUFFER_BIT|GL_ENABLE_BIT);
  glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_NOTEQUAL,7.f/255.f);
  glEnableClientState(GL_COLOR_ARRAY);glColorPointer(4,GL_UNSIGNED_BYTE,sizeof(Point25),(void*)24);
#endif
  for(auto b:batches){
   if(b.bound<0||b.bound>500)continue;
   V delta=b.p-center;
   if(abs(delta.dot(u))>192+b.bound||abs(delta.dot(v))>192+b.bound||abs(delta.dot(l))>560+b.bound)continue;
   glDrawArrays(GL_QUADS,b.i,b.n);
  }
#ifdef CHIJING_RETAIL
  glDisableClientState(GL_COLOR_ARRAY);glPopAttrib();
#endif
  glDisableClientState(GL_VERTEX_ARRAY);glBindBuffer(GL_ARRAY_BUFFER,0);bind(GL_FRAMEBUFFER,0);
 }
 glBindTexture(GL_TEXTURE_2D,depth);glActiveTexture(GL_TEXTURE0);
}
void finish(){
 if(!bound)return;
 glActiveTexture(GL_TEXTURE11);glBindTexture(GL_TEXTURE_2D,prev);glActiveTexture(GL_TEXTURE0);bound=false;
}
}
