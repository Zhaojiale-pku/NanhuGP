#include "product.h"
// 同一套源码。协作包使用独立存档，日常客户端额外保留已安装的 458。
#if __has_include("community.h")
#include "community.h"
#endif
// v33 原生客户端统一使用新版控制、拉力与渲染组件。
#ifndef CHIJING_RETAIL
#define CHIJING_RETAIL
#endif
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shlobj.h>
#include <mmsystem.h>
#include <GL/gl.h>
#include <GL/glext.h>
// 去掉 16 位内存模型遗留宏，允许在相机与拉力代码中表达远近关系。
#undef near
#undef far
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <array>
#include <string>
#include <map>
#include <chrono>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <filesystem>
#include <atomic>
#include <thread>
using namespace std;
extern "C" {__declspec(dllexport) DWORD NvOptimusEnablement=1;__declspec(dllexport) int AmdPowerXpressRequestHighPerformance=1;}
const float PI=3.14159265f, D=PI/180;
float sat(float f){return clamp(f,0.f,1.f);}
float mix(float a,float b,float t){return a+(b-a)*t;}
struct V{
 float x=0,y=0,z=0;
 V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 V operator*(float d)const{return{x*d,y*d,z*d};}
 float dot(V v)const{return x*v.x+y*v.y+z*v.z;}
 V cross(V v)const{return{y*v.z-z*v.y,z*v.x-x*v.z,x*v.y-y*v.x};}
 float len()const{return sqrtf(dot(*this));}
 V unit()const{return *this*(1/max(.00001f,len()));}
};
V Z{0,0,1},eye,aim,view;
int W=1440,H=810;
float clockT=0,dt=1.f/120;
ofstream report;
struct Section{V p;float tx,ty,curve,bank,slope;
 V forward()const{return{tx,ty,0};}
 V right()const{return{ty,-tx,0};}
 V pos(float x,float h=0)const{return p+right()*x+Z*(h+x*bank);}
};
#include "guard31.h"
vector<Section> route;
int N;
bool flying=false;
int weather=0;
float musicGain=.7f,effectGain=.9f;
bool archivePlay=false,guideLine=false;
int replayWeather=-1,tracePaint=-1;
bool saveIssue=false;
int gates[]={534,1024,1662,2270,2685};
const vector<int> oldPanes={85,99,129,143,173,187,509,523,553,567,597,611};
vector<int> panes,hallSigns;
int arches[]={5,534,1024,1662,2270};
vector<int> jumps={284,1090,1741,2397};
struct Gap {int start,length;float height;};
struct PadZone {int s;float x;};
vector<Gap> gaps;
vector<PadZone> zones;
constexpr int circuits=19,originalRoutes=27,classicCount=21,gtCount=6;
// 车位编号用于历史圈速和影车。拉力区间固定，新增公路车只追加到队尾。
constexpr int rallyBase101=classicCount+gtCount,worksBase102=rallyBase101+2;
constexpr int rallyEnd102=worksBase102+4,ferrari458=20;
#ifdef NANHU_COMMUNITY
constexpr int nanhuS8=ferrari458,models=rallyEnd102;
#else
constexpr int nanhuS8=rallyEnd102,models=nanhuS8+1;
#endif
constexpr int playable31=models;
constexpr bool isRallyRoad(int id){return id>=rallyBase101&&id<rallyEnd102;}
constexpr bool roadV8(int id){return id==ferrari458||id==nanhuS8;}
static_assert(rallyEnd102-rallyBase101==6&&!isRallyRoad(nanhuS8));
constexpr bool retail31=true;
constexpr bool isGT(int id){return id>=classicCount&&id<rallyBase101;}
constexpr int gt(int id){return classicCount+id;}
constexpr float wheelbase31[gtCount]={2.48f,2.82f,2.50f,2.70f,2.90f,2.88f};
// 与山海巡回的站序一致。编号只在这里映射到道路中心线，界面、存档、场景都用独立编号。
constexpr int series32[]={8,2,6,18,3,7,16,15,0,4,13,14,5,12,17,26};
constexpr int trackCount=originalRoutes+int(size(series32));
constexpr bool newVenue(int id){return id>=originalRoutes&&id<trackCount;}
constexpr int baseCircuit(int id){return newVenue(id)?series32[id-originalRoutes]:id;}
constexpr int venueFor(int roadId){
 for(int i=0;i<int(size(series32));i++)if(series32[i]==roadId)return i+originalRoutes;
 return -1;
}
bool inTour32=false;
int season=1,clockSlot=2,skyType=0,clipWorld=0;
bool redCampus=false;
bool currentCampus(){return archivePlay?(clipWorld>=2000&&clipWorld<=2355):redCampus;}
bool speedLimit=false,allNitro=true,chapter=false;
struct Hairpin{int start,end,side;float curvature;};
vector<Hairpin> hairpins,roadTurns;
int course=0;
bool sortie=false;
bool may22=false;int jumpStage22=0;float chuteSound22=0;int knock24=-1;
bool lobby=false,fromTitle=false,eraPage=false,trial=false;int choice=0,ride=0;
bool fieldMap(){return course>=23&&course<=25&&!chapter;}
const string prefixes[]={"","fly-","rush-","jet-","turn-","pulse-","mach-","chain-","orbit-","plaza-","dorm-","hall-","relay-","comet-","switch-","lake-","twin-","glow-","bolt-","reef-","tower-","cargo-","abyss-","drop-","monsoon-","ridge-","lantern-"};
const int accent[]={0xcfff35,0xffce73,0x40ffcb,0x58cbff,0xff9843,0x81f5ff,0xffe43d,0x4affad,0xc684ff,0xffd369,0x7df9d3,0x8ee8ff,0xff7456,0x90ff42,0xffad42,0x30eaff,0xf875d8,0xffb940,0x5cffe4,0x54edff,0xffb052,0xab98ff,0x57e4bc,0xffb057,0xe5dba7,0x58d8ff,0xffbc68};
const int lengths[]={2685,1036,2685,2532,2163,1820,4166,2832,2828,1753,1581,1980,1960,3173,2431,2614,2788,2256,4870,2726,2109,3252,4557,4069,4060,4089,3855};
static_assert(size(lengths)==originalRoutes && size(accent)==originalRoutes && size(prefixes)==originalRoutes);
// 旧版地面组不再占选图页。存盘编号仍跳过原有的 15 个位置。
constexpr int editions[]={2,3,4,6,7,8,9,10,11,12,13,15,16,17,18};
constexpr int archived=int(size(editions)),slotCount=trackCount+archived;
int routeId=0;
bool formerGround(int id){return id>=circuits&&id<circuits+archived;}
int persisted(int id){return id<circuits?id:id+archived;}
int decodeTrack(int id){return formerGround(id)?editions[id-circuits]:id<circuits?id:id-archived;}
bool onStage33(){return newVenue(routeId)&&!chapter&&!sortie&&!eraPage;}
int mapTab(int id,bool stunt){return stunt?(id<circuits?circuits:id):(id>=circuits?0:id);}
string pathKey(){return prefixes[course];}
string recordKey(int id){return (newVenue(id)?"tour-":"")+prefixes[baseCircuit(id)];}
string historicKey(int id){return (formerGround(id)?"air-":"")+recordKey(decodeTrack(id));}
bool merged(int id){return find(begin(editions),end(editions),id)!=end(editions);}
float localS(float s){float t=fmodf(s,N);return t<0?t+N:t;}
const Gap* currentGap(float s){
 float t=localS(s);
 for(auto&g:gaps)if(t>=g.start&&t<g.start+g.length)return &g;
 return nullptr;
}
bool inGap(float s){return currentGap(s)!=nullptr;}
vector<pair<int,int>> tunnels;
vector<int> fireworks;
bool inTunnel(float s,float guard=0){
 float m=localS(s);
 for(auto [a,b]:tunnels)if(m>=a-guard&&m<=b+guard)return true;
 return false;
}
#include "launch.h"
#include "gantry_plan.h"
#include "station.h"
void readRoute(int index){
 if(index<0||index>=trackCount)throw runtime_error("track index");
 routeId=index;index=baseCircuit(index);
 tunnels.clear();fireworks.clear();
 course=index;flying=index==1;
 panes.clear();hallSigns.clear();
 if(flying)panes=oldPanes;
 if(index==5){
  ifstream f("data/pulse-windows.txt");int pos;
  while(f>>pos)panes.push_back(pos);
  if(panes.size()!=24)throw runtime_error("Invalid gallery");
 }
 string path=pathKey();
 route=readFile<Section>(path+"route.bin");N=route.size();
 if(N!=lengths[index])throw runtime_error("Route mismatch");
 hairpins.clear();
 // 只在新赛道检测折返段，使用整个弯道的转角，避免把局部颠簸识别成发卡弯。
 if(index>=12&&index<15)for(int i=0;i<N;){
  if(abs(route[i].curve)<=.034f){i++;continue;}
  int start=i;float angle=0,peak=0;
  while(i<N&&abs(route[i].curve)>.034f){angle+=route[i].curve;peak=max(peak,abs(route[i].curve));i++;}
  if(abs(angle)>2.5f)hairpins.push_back({start,i-1,angle>0?1:-1,peak});
 }
 // 折返训练仍保留八弯。其他连接段也按实际曲率识别，包含广场 S 弯和西区出口。
 roadTurns=hairpins;
 if(index==14){
  for(int i=0;i<N;){
   if(abs(route[i].curve)<=.012f){i++;continue;}
   int first=i;float a=0,peak=0;
   while(i<N&&abs(route[i].curve)>.012f){a+=route[i].curve;peak=max(peak,abs(route[i].curve));i++;}
   bool separate=true;
   for(auto &b:hairpins)if(first<=b.end&&i>b.start)separate=false;
   if(separate&&abs(a)>.78f)roadTurns.push_back({first,i-1,a>0?1:-1,peak});
  }
  sort(roadTurns.begin(),roadTurns.end(),[](auto &a,auto &b){return a.start<b.start;});
 }
 if(index>=15){
  ifstream in("data/"+path+"show.txt");
  int n=0,m=0,last=0;
  if(!(in>>n>>m)||n<1||n>8||m<1||m>40)throw runtime_error("show layout");
  for(int i=0,a,b;i<n;i++){
   if(!(in>>a>>b)||a<=last||a>=N||b<=a+55||b>=N)throw runtime_error("tunnel");
   tunnels.push_back({a,b});last=b;
  }
  for(int i=0,s;i<m;i++){
   if(!(in>>s)||s<=0||s>=N||inTunnel(s))throw runtime_error("launch line");
   fireworks.push_back(s);
  }
 }else if(index>=9){
  ifstream in("data/"+path+"windows.txt");
  int a,b,id;
  while(in>>a>>b>>id){
   if(a<=0||b<=a||b>=N||(!panes.empty()&&a<=panes.back())||id<5||id>10)throw runtime_error("Window range");
   panes.push_back(a);panes.push_back(b);hallSigns.push_back(id);
  }
  if(panes.size()!=(index==11?8:index==12?12:index>=13?4:6))throw runtime_error("Window count");
 }
 if(index==20)panes={331,420};
 gaps.clear();zones.clear();jumps.clear();
 if(index>=2){
  ifstream f("data/"+path+"layout.txt");
  int len,n,p;
  f>>len;for(int&v:arches)f>>v;f>>n>>p;
  if(!f||len!=N||n<1||p<1||n>60||p>60)Guard31::invalid(path+"layout.txt","赛道参数文件头错误");
  for(int i=0;i<5;i++)if(arches[i]<0||arches[i]>=N||(i&&arches[i]<=arches[i-1]))Guard31::invalid(path+"layout.txt","检查点顺序无效");
  gaps.resize(n);zones.resize(p);
  for(auto&g:gaps){
   f>>g.start>>g.length>>g.height;
   if(!f||g.start<1||g.length<1||g.length>=N||g.start>=N-g.length||!(abs(g.height)<1000))Guard31::invalid(path+"layout.txt","飞跃坡道参数错误");
   jumps.push_back(g.start);
  }
  for(auto&z:zones)if(!(f>>z.s>>z.x)||z.s<0||z.s>=N||!(abs(z.x)<1000))Guard31::invalid(path+"layout.txt","加速带位置错误");
 }else{
  int a[]={5,214,404,667,861},b[]={5,534,1024,1662,2270};
  copy_n(flying?a:b,5,arches);
  if(flying){
   jumps={99,143,523,567};
   for(int j:jumps)gaps.push_back({j,29,1.45f});
  }else jumps={284,1090,1741,2397};
 }
 if(index<15){
  // 老路线也设独立发射区，避开穿楼段和急弯。
  int step=index==8||index==6?378:565;
  for(int j=65;j<N-100;j+=step){
   int best=-1;float score=1e9f;
   for(int k=max(28,j-77);k<min(j+114,N-85);k+=4){
    bool covered=false;
    for(int m=0;m+1<int(panes.size());m+=2)if(k>=panes[m]-105&&k<=panes[m+1])covered=true;
    if(covered||inGap(k))continue;
    float cost=abs(k-j)*.004f;
    for(int r=0;r<115;r+=12)cost+=abs(route[(k+r)%N].curve)*15;
    if(cost<score){score=cost;best=k;}
   }
   if(best>0)fireworks.push_back(best);
  }
 }
 placeGantries();
 copy_n(arches+1,4,gates);gates[4]=N;
}
int wrap(int i){return (i%N+N)%N;}
Section road(float s){
 if(chapter){if(s<0){auto b=route.front();b.p=b.p+b.forward()*s;return b;}s=min(s,float(N-2));}
 int i=int(floor(s));float t=s-i;
 auto a=route[wrap(i)],b=route[wrap(i+1)];
 return {a.p+(b.p-a.p)*t,mix(a.tx,b.tx,t),mix(a.ty,b.ty,t),mix(a.curve,b.curve,t),mix(a.bank,b.bank,t),mix(a.slope,b.slope,t)};
}
float upcoming(float s,int j){return localS(j-s);}
void color(int k,float a=1){glColor4ub(k>>16,k>>8,k,(unsigned char)roundf(a*255));}
uint32_t col(float r,float g,float b){return(int(r*255)<<16)|(int(g*255)<<8)|int(b*255);}
HWND hwnd;HDC dc;bool overview=false;
bool quit=false,focus=true,full=false,test=false;
string sandbox29;
// 竞速无硬限速，连续飞跃能跑出十秒以内的完整圈。校验改用正时长、采样数和过线位置。
inline bool validLap35(float t){return isfinite(t)&&t>0.f;}
inline bool validClip35(float t){return validLap35(t)&&t<=720.f;}
inline bool sampleCount35(float t,size_t count){
 return validClip35(t)&&count>=2&&fabs(t*30.f-float(count))<=3.f;
}
#include "storage31.h"
string userFile(string file){return (test?"src/test-"+sandbox29:"")+file;}
// 测试路径仅在表层拼接一次，避免相对父目录标记进入存档文件名。
// 只有成绩和轨迹按极速分档。偏好、涂装、剧情进度仍共用，v28 以前的无标记文件保留原位。
bool inspectLegacy29=false;
string boardDirectory29(bool capped){return userFile("records/")+(capped?"limited/":"unlimited/");}
string recordPath29(string base){
 if(inspectLegacy29)return userFile(base);
 string root=boardDirectory29(speedLimit);
 static string ready;
 if(!Storage31::active&&ready!=root){
  error_code ec;filesystem::create_directories(Storage31::localFile(root),ec);
  if(ec){saveIssue=true;report<<"record directory "<<root<<" "<<ec.message()<<endl;}
  else ready=root;
 }
 return root+base;
}
bool mixed29=false,runMode29=false,cupMode29=false;
bool keys[256]={},pressed[256]={};
int jetEdges=0;
bool tap(int k){return pressed[k];}
float pointerX=-1000,pointerY=-1000;
bool clicked=false,leftDown=false;
float scrollSteps=0;
#include "bind31.h"
LRESULT CALLBACK winproc(HWND h,UINT u,WPARAM w,LPARAM l){
 switch(u){
 case WM_LBUTTONDOWN:case WM_MOUSEMOVE:{
  float scale=min(W/1600.f,H/900.f);
  pointerX=(short(LOWORD(l))-W*.5f)/scale+800;
  pointerY=(short(HIWORD(l))-H*.5f)/scale+450;
  if(u==WM_LBUTTONDOWN){Bind31::padLast=false;clicked=true;leftDown=true;SetCapture(h);}
  return 0;
 }
 case WM_LBUTTONUP:leftDown=false;if(GetCapture()==h)ReleaseCapture();return 0;
 case WM_CAPTURECHANGED:leftDown=false;return 0;
 case WM_MOUSEWHEEL:scrollSteps+=short(HIWORD(w))/float(WHEEL_DELTA);return 0;
 case WM_RBUTTONDOWN:pressed[VK_ESCAPE]=true;return 0;
 case WM_ACTIVATEAPP:focus=w;if(!focus){Bind31::clear();leftDown=clicked=false;scrollSteps=0;Bind31::caught=0;}break;
 case WM_GETMINMAXINFO:{
  auto info=reinterpret_cast<MINMAXINFO*>(l);auto work=Guard31::monitor(h).rcWork;
  info->ptMinTrackSize={min<LONG>(656,work.right-work.left),min<LONG>(408,work.bottom-work.top)};
  return 0;
 }
 case WM_DPICHANGED:{
  RECT rect=full?Guard31::monitor(h).rcMonitor:*reinterpret_cast<const RECT*>(l);
  SetWindowPos(h,nullptr,rect.left,rect.top,rect.right-rect.left,rect.bottom-rect.top,SWP_NOZORDER|SWP_NOACTIVATE);
  return 0;
 }
 case WM_SIZE:if(w!=SIZE_MINIMIZED){W=max(1,(int)LOWORD(l));H=max(1,(int)HIWORD(l));}break;
 case WM_CLOSE:quit=true;return 0;
 case WM_KEYDOWN:case WM_SYSKEYDOWN:if(w==VK_F4&&GetKeyState(VK_MENU)<0)quit=true;
 Bind31::down(int(w),(l&(1L<<30))!=0);return 0;
 case WM_KEYUP:case WM_SYSKEYUP:Bind31::up(int(w));return 0;
 }
 return DefWindowProcW(h,u,w,l);
}
void toggleFull(){
 static RECT prev{};static bool maximized=false;
 if(!hwnd)return;
 bool next=!full;
 if(next){
  maximized=IsZoomed(hwnd);
  if(maximized)ShowWindow(hwnd,SW_RESTORE);
  if(!GetWindowRect(hwnd,&prev))return;
 }
 RECT dest=next?Guard31::monitor(hwnd).rcMonitor:prev;
 if(!next&&!MonitorFromRect(&dest,MONITOR_DEFAULTTONULL)){
  auto work=Guard31::monitor(hwnd).rcWork;
  auto w=min(work.right-work.left,dest.right-dest.left),h=min(work.bottom-work.top,dest.bottom-dest.top);
  dest={work.left,work.top,work.left+w,work.top+h};
 }
 DWORD visible=(DWORD)GetWindowLongPtrW(hwnd,GWL_STYLE)&WS_VISIBLE;
 SetLastError(0);
 LONG_PTR old=SetWindowLongPtrW(hwnd,GWL_STYLE,(next?WS_POPUP:WS_OVERLAPPEDWINDOW)|visible);
 if(!old&&GetLastError()){report<<"window style error "<<GetLastError()<<endl;return;}
 full=next;
 if(!SetWindowPos(hwnd,HWND_TOP,dest.left,dest.top,dest.right-dest.left,dest.bottom-dest.top,
                  SWP_FRAMECHANGED|SWP_NOACTIVATE|SWP_NOOWNERZORDER)){
  report<<"window placement error "<<GetLastError()<<endl;full=!next;
  SetWindowLongPtrW(hwnd,GWL_STYLE,old);return;
 }
 if(!full&&maximized)ShowWindow(hwnd,SW_MAXIMIZE);
}
#define FUNCTIONS(X) \
 X(TexImage3D,TEXIMAGE3D) X(Uniform3fv,UNIFORM3FV) X(ActiveTexture,ACTIVETEXTURE) X(GenBuffers,GENBUFFERS) X(BindBuffer,BINDBUFFER) X(BufferData,BUFFERDATA) \
 X(CreateShader,CREATESHADER) X(ShaderSource,SHADERSOURCE) X(CompileShader,COMPILESHADER) X(GetShaderiv,GETSHADERIV) X(GetShaderInfoLog,GETSHADERINFOLOG) \
 X(CreateProgram,CREATEPROGRAM) X(AttachShader,ATTACHSHADER) X(LinkProgram,LINKPROGRAM) X(GetProgramiv,GETPROGRAMIV) X(UseProgram,USEPROGRAM) X(GetUniformLocation,GETUNIFORMLOCATION) X(Uniform1i,UNIFORM1I) X(Uniform1f,UNIFORM1F) X(Uniform3f,UNIFORM3F) X(GenerateMipmap,GENERATEMIPMAP)
#define declare(a,b) PFNGL##b##PROC gl##a;
FUNCTIONS(declare)
#define getGL(a,b) gl##a=(PFNGL##b##PROC)Guard31::procedure("gl"#a); if(!gl##a)Guard31::graphics("驱动缺少 gl"#a);
void window(){
 Guard31::dpi();
 WNDCLASSW wc={};wc.lpfnWndProc=winproc;wc.lpszClassName=L"NanhuGP";wc.style=CS_OWNDC;wc.hInstance=GetModuleHandleW(nullptr);
 wc.hCursor=LoadCursorW(nullptr,MAKEINTRESOURCEW(32512));wc.hIcon=LoadIconW(wc.hInstance,MAKEINTRESOURCEW(1));
 if(!RegisterClassW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)throw Guard31::Error("无法注册游戏窗口。请检查桌面环境。");
 RECT work=Guard31::monitor(nullptr).rcWork;
 int sw=work.right-work.left,sh=work.bottom-work.top;
 int width=test?1600:max(320,min(1664,min(sw-48,int((sh-82)*1.77778f))));
 RECT r={0,0,width,width*9/16};
 if(!AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE))throw Guard31::Error("无法确定游戏窗口尺寸。");
 int outerW=r.right-r.left,outerH=r.bottom-r.top;
 auto make=[&](){
  HWND h=CreateWindowW(wc.lpszClassName,L"南湖飞车   /   NANHU GP",WS_OVERLAPPEDWINDOW,
                       work.left+(sw-outerW)/2,work.top+(sh-outerH)/2,outerW,outerH,nullptr,nullptr,wc.hInstance,nullptr);
  if(!h)throw Guard31::Error("创建游戏窗口失败。请检查桌面环境，Windows 错误码 "+to_string(GetLastError()));
  return h;
 };
 struct WGLWindow {
  HWND h; HDC d; HGLRC context=nullptr;
  explicit WGLWindow(HWND handle):h(handle),d(GetDC(h)){}
  WGLWindow(const WGLWindow&)=delete;
  ~WGLWindow(){
   if(!h)return;
   if(context){
    if(wglGetCurrentContext()==context)wglMakeCurrent(nullptr,nullptr);
    wglDeleteContext(context);
   }
   if(d)ReleaseDC(h,d);
   DestroyWindow(h);
  }
  bool initialize(int fmt){
   PIXELFORMATDESCRIPTOR pf={};
   if(!d||fmt<=0||!DescribePixelFormat(d,fmt,sizeof(pf),&pf)||!SetPixelFormat(d,fmt,&pf))return false;
   context=wglCreateContext(d);
   return context&&wglMakeCurrent(d,context);
  }
 };
 int fallback=0;
 vector<int> formats;
 {
  WGLWindow temp(make());
  if(!temp.d)Guard31::graphics("找不到窗口显示设备。");
  PIXELFORMATDESCRIPTOR pf={};pf.nSize=sizeof(pf);pf.nVersion=1;
  pf.dwFlags=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;pf.iPixelType=PFD_TYPE_RGBA;pf.cColorBits=32;pf.cDepthBits=24;
  fallback=ChoosePixelFormat(temp.d,&pf);
  if(!temp.initialize(fallback))Guard31::graphics("无法建立临时 WGL 上下文，Windows 错误码 "+to_string(GetLastError()));
  using Choice=BOOL(WINAPI*)(HDC,const int*,const FLOAT*,UINT,int*,UINT*);
  auto choice=(Choice)Guard31::procedure("wglChoosePixelFormatARB");
  Bind31::configuredAA=Bind31::cfg.aa;
  for(int samples=Bind31::configuredAA;choice&&samples>=2;samples/=2){
   const int attrs[]={0x2001,1,0x2010,1,0x2011,1,0x2013,0x202b,0x2014,24,0x2022,24,0x2041,1,0x2042,samples,0};
   UINT count=0;int format=0;
   if(choice(temp.d,attrs,nullptr,1,&format,&count)&&count&&format>0)formats.push_back(format);
  }
 }
 // 更换像素格式必须创建新窗口。依次回退 4×、2×、普通双缓冲，绝不假报实际抗锯齿档位。
 formats.push_back(fallback);
 for(auto format:formats){
  WGLWindow current(make());
  if(!current.initialize(format))continue;
  RECT actual{};
  if(!GetClientRect(current.h,&actual))throw Guard31::Error("无法读取游戏窗口实际尺寸。");
  W=max(1,int(actual.right));H=max(1,int(actual.bottom));
  Guard31::inspectDevice();
  glGetIntegerv(GL_SAMPLES,&Bind31::observedAA);
  report<<glGetString(GL_RENDERER)<<" "<<glGetString(GL_VERSION)<<" MSAA "<<Bind31::observedAA<<endl;
  FUNCTIONS(getGL)
  Bind31::swap=(Bind31::SwapInterval)Guard31::procedure("wglSwapIntervalEXT");Bind31::applySync();
  Guard31::glCheck("初始化显示设备");
  hwnd=current.h;dc=current.d;current.h=nullptr;
  if(!test)ShowWindow(hwnd,SW_SHOW);
  return;
 }
 Guard31::graphics("无法创建支持双缓冲的游戏窗口。");
}
void grab(string name){
 vector<unsigned char> img(W*H*3);glPixelStorei(GL_PACK_ALIGNMENT,1);glReadPixels(0,0,W,H,GL_RGB,GL_UNSIGNED_BYTE,img.data());
 ofstream f("src/"+name+".ppm",ios::binary);f<<"P6\n"<<W<<" "<<H<<"\n255\n";for(int i=H-1;i>=0;--i)f.write((char*)img.data()+W*3*i,W*3);
}
