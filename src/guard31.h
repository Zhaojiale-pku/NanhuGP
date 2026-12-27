#pragma once
// 发行构建的按需资源验证、显卡能力检查和可读错误。所有诊断只读。
// 文件清单在 src/manifest31.py 生成。SHA-256 由 Windows CNG 计算。
#include <bcrypt.h>
#include <cstring>
#include <type_traits>
#include <memory>
namespace Guard31 {
namespace fs=std::filesystem;
constexpr size_t maxFile=512ull<<20;
constexpr size_t quickLimit=2ull<<20;
constexpr const char *manifest="manifest31.txt";
struct Error:runtime_error{using runtime_error::runtime_error;};
[[noreturn]] inline void invalid(const string& name,const string& why){
 throw Error("游戏资源无法使用\n\ndata/"+name+"\n"+why+"\n\n请从同一构建恢复文件。若通过 Steam 安装，可在库中打开「属性 → 已安装文件 → 验证游戏文件的完整性」。");
}
inline wstring wide(const string& s){
 int n=MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,nullptr,0);
 if(n<=1)return {};
 wstring w(size_t(n),0);MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,w.data(),n);w.pop_back();
 return w;
}
inline string explain(const exception& e){
 if(dynamic_cast<const Error*>(&e))return e.what();
 if(dynamic_cast<const bad_alloc*>(&e))return "内存不足。请关闭占用大量内存的应用后再启动游戏。";
 string detail=e.what();
 if(detail.size()>540)detail=detail.substr(0,540)+"…";
 string lower=detail;for(auto& c:lower)if(c>='A'&&c<='Z')c+=32;
 if(lower.find("shader")!=string::npos||lower.find("glsl")!=string::npos||
    lower.find("error c")!=string::npos||lower.find("0(")!=string::npos)
  return "显卡无法编译游戏着色器。请更新显卡厂商提供的驱动，选择高性能显卡后重试。\n\n"+detail;
 return "游戏无法继续。请确认数据文件完整、系统有足够可用内存并更新显卡驱动。\n\n"+detail;
}
inline void showError(HWND owner,const exception& e){
 try{auto msg=wide(explain(e));MessageBoxW(owner,msg.c_str(),L"南湖飞车  ·  运行提示",MB_OK|MB_ICONERROR|MB_SETFOREGROUND);}
 catch(...){MessageBoxW(owner,L"游戏无法继续，请检查可用内存与安装文件。",L"南湖飞车",MB_OK|MB_ICONERROR);}
}
inline bool validName(const string& name){
 return !name.empty()&&name.size()<=170&&name[0]!='.'&&name.find("..")==string::npos&&
  name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.")==string::npos;
}
inline bool suffix(const string& name,const string& key){
 return name.size()>=key.size()&&!name.compare(name.size()-key.size(),key.size(),key);
}
inline fs::path path(const string& name){
 if(!validName(name))invalid("manifest31.txt","资源名无效");
 return fs::path(L"data")/name;
}
struct HashProvider{
 HMODULE dll=nullptr;
 BCRYPT_ALG_HANDLE sha=nullptr;
 decltype(&BCryptOpenAlgorithmProvider) open=nullptr;
 decltype(&BCryptCloseAlgorithmProvider) close=nullptr;
 decltype(&BCryptCreateHash) begin=nullptr;
 decltype(&BCryptHashData) feed=nullptr;
 decltype(&BCryptFinishHash) end=nullptr;
 decltype(&BCryptDestroyHash) destroy=nullptr;
 HashProvider(){
  dll=LoadLibraryExW(L"bcrypt.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
  if(!dll)throw Error("Windows 无法载入系统组件 bcrypt.dll，资源完整性检查未完成。");
  open=(decltype(open))GetProcAddress(dll,"BCryptOpenAlgorithmProvider");
  close=(decltype(close))GetProcAddress(dll,"BCryptCloseAlgorithmProvider");
  begin=(decltype(begin))GetProcAddress(dll,"BCryptCreateHash");
  feed=(decltype(feed))GetProcAddress(dll,"BCryptHashData");
  end=(decltype(end))GetProcAddress(dll,"BCryptFinishHash");
  destroy=(decltype(destroy))GetProcAddress(dll,"BCryptDestroyHash");
  if(!open||!close||!begin||!feed||!end||!destroy||open(&sha,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0){
   FreeLibrary(dll);throw Error("Windows 无法初始化 SHA-256，资源完整性检查未完成。");
  }
 }
 ~HashProvider(){if(sha)close(sha,0);if(dll)FreeLibrary(dll);}
};
inline HashProvider& provider(){static HashProvider p;return p;}
struct Digest{
 BCRYPT_HASH_HANDLE state=nullptr;
 Digest(){if(provider().begin(provider().sha,&state,nullptr,0,nullptr,0,0)<0)throw Error("资源校验初始化失败。");}
 Digest(const Digest&)=delete;
 ~Digest(){if(state)provider().destroy(state);}
 void add(const void* data,size_t length){
  if(length>MAXDWORD||provider().feed(state,(PUCHAR)data,ULONG(length),0)<0)throw Error("读取资源校验值失败。");
 }
 string hex(){
  UCHAR hash[32];
  if(provider().end(state,hash,32,0)<0)throw Error("生成资源校验值失败。");
  const char digits[]="0123456789abcdef";
  string result;
  for(auto x:hash){result+=digits[x>>4];result+=digits[x&15];}
  return result;
 }
};
struct Asset {size_t bytes;string sha;};
inline map<string,Asset> assets;
inline map<string,size_t> fixedSizes={
 {"sky.bin",2048*1024*3},{"soil22.bin",1536*1536*4},{"grain.bin",1024*1024*3},
 {"surface.bin",4096*4096*4},{"normal.bin",4096*4096*2},{"twigs.bin",2048*2048*4},
 {"ui.bin",4096*8192},{"signs.bin",4096*2944*4},{"gantry.bin",2048*2048},
 {"led21.bin",2048*2048*3},{"stunt-signs.bin",1024*512*4},{"ridge25.bin",2048*2048},
 {"brush26.bin",1024*1024*4},{"soil26.bin",2048*2048*4},{"gravel25.bin",1024*1024*4},
 {"livery25.bin",1024*512*4},{"softbox30.bin",1024*512*6},{"valley22.bin",361*361*4},
 {"basin26.bin",2048*1536*2},{"*sun.bin",8192*8192*2},{"*height.bin",4096*4096*2}
};
inline void expect(const string& name,size_t bytes){fixedSizes[name]=bytes;}
inline size_t expected(const string& name){
 auto known=fixedSizes.find(name);
 if(known!=fixedSizes.end())return known->second;
 if(name.rfind("sea-",0)==0&&fixedSizes.count(name.substr(4)))return fixedSizes.at(name.substr(4));
 if(name=="sun.bin"||suffix(name,"-sun.bin"))return fixedSizes.at("*sun.bin");
 if(name=="height.bin"||suffix(name,"-height.bin"))return fixedSizes.at("*height.bin");
 return 0;
}
inline size_t validateSize(const string& name,streamoff size,size_t stride){
 if(size<1||uint64_t(size)>maxFile||size%stride!=0)invalid(name,"文件长度异常或未完整写入");
 auto n=size_t(size);
 auto found=assets.find(name);
 if(!assets.empty()&&found==assets.end())invalid(name,"此文件未列入当前构建清单");
 if(found!=assets.end()&&found->second.bytes!=n)invalid(name,"文件长度与构建清单不符");
 size_t fixed=expected(name);
 if(fixed&&fixed!=n)invalid(name,"贴图尺寸不匹配，应有 "+to_string(fixed)+" 字节");
 if(suffix(name,".bin")&&n<4)invalid(name,"二进制文件头不完整");
 if(suffix(name,"route.bin")&&n>200000u*32u)invalid(name,"路线点数量异常");
 return n;
}
inline size_t byteCount(const string& name,ifstream& in,size_t stride=1){
 if(!in)invalid(name,"文件缺失，或当前用户没有读取权限");
 auto n=validateSize(name,in.tellg(),stride);in.seekg(0);
 if(!in)invalid(name,"无法读取文件开头");
 return n;
}
inline void verifySmall(const string& name,const void* data,size_t length){
 if(assets.empty()||length>quickLimit)return;
 auto it=assets.find(name);
 if(it==assets.end())invalid(name,"缺少校验信息");
 Digest d;d.add(data,length);
 if(d.hex()!=it->second.sha)invalid(name,"文件校验不一致");
}
inline uint64_t verifyAll(){
 if(assets.empty())invalid(manifest,"缺少数据清单，无法执行完整检查");
 vector<char> buf(1<<20);uint64_t total=0;
 for(auto& item:assets){
  const auto& key=item.first;
  ifstream f(path(key),ios::binary|ios::ate);
  auto n=byteCount(key,f);total+=n;
  Digest digest;
  while(n){
   auto count=min(n,buf.size());
   if(!f.read(buf.data(),count))invalid(key,"读取时文件中断");
   digest.add(buf.data(),count);n-=count;
  }
  if(digest.hex()!=item.second.sha)invalid(key,"文件校验不一致");
 }
 return total;
}
inline void init(const fs::path& source=path(manifest)){
 assets.clear();
 error_code ec;
 if(!fs::exists(source,ec)){
  if(ec)invalid(manifest,"启动时无法访问文件清单");
  return;
 }
 ifstream file(source,ios::binary|ios::ate);
 if(!file||file.tellg()<1||file.tellg()>(4<<20))invalid(manifest,"清单长度错误");
 file.seekg(0);
 string tag,name,sha;
 unsigned version=0,count=0;
 if(!(file>>tag>>version>>count)||tag!="CHIJING31"||version!=1||count<1||count>40000)invalid(manifest,"清单版本或文件数错误");
 for(unsigned i=0;i<count;i++){
  size_t n=0;
  if(!(file>>n>>sha>>name)||n==0||n>maxFile||sha.size()!=64||sha.find_first_not_of("0123456789abcdef")!=string::npos||
     !validName(name)||name==manifest||!assets.emplace(name,Asset{n,sha}).second)
   invalid(manifest,"清单第 "+to_string(i+2)+" 行无效");
 }
 if(file>>tag)invalid(manifest,"清单中存在多余条目");
 // 地图参数、字符索引等由流式文本加载器直接读取。仅在启动时检查这些小文件。
 for(const auto& entry:assets)if(suffix(entry.first,".txt")){
  auto& name=entry.first;
  ifstream f(path(name),ios::binary|ios::ate);auto n=byteCount(name,f);
  if(n>quickLimit)invalid(name,"文本参数体积超限");
  string data(n,'\0');if(!f.read(data.data(),n))invalid(name,"读取时文件中断");
  verifySmall(name,data.data(),n);
 }
}
// 读取场景顶点块。包围盒和计数字段验证后再搬运，避免负数、乘法溢出和截断。
template<class Emit>size_t compactChunks(vector<char>& raw,const string& name,bool quads,Emit emit){
 size_t pos=0,total=0,chunks=0;
 if(raw.empty())invalid(name,"场景为空");
 while(pos<raw.size()){
  if(raw.size()-pos<28||++chunks>100000)invalid(name,"场景分块头不完整或分块过多");
  int n;V a,b;
  memcpy(&n,raw.data()+pos,4);memcpy(&a,raw.data()+pos+4,12);memcpy(&b,raw.data()+pos+16,12);
  pos+=28;
  if(n<=0||n%(quads?4:3)||size_t(n)>(raw.size()-pos)/20)invalid(name,"顶点数量错误或场景被截断");
  auto valid=[](float lo,float hi){return lo<=hi&&lo>=-1.e6f&&hi<=1.e6f;};
  if(!valid(a.x,b.x)||!valid(a.y,b.y)||!valid(a.z,b.z))invalid(name,"场景包围盒错误");
  emit(a,b,int(total/20),n);
  size_t bytes=size_t(n)*20;
  memmove(raw.data()+total,raw.data()+pos,bytes);total+=bytes;pos+=bytes;
 }
 return total;
}
struct Requirements{int texture=8192,layers=2016,units=16,cube=128;};
inline Requirements required;
inline float maxAniso=1.f;
inline void anisotropy(float requested){
 if(maxAniso>1.f)glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_MAX_ANISOTROPY_EXT,clamp(requested,1.f,maxAniso));
}
inline PROC procedure(const char *name){
 auto p=wglGetProcAddress(name);
 auto code=reinterpret_cast<intptr_t>(p);
 return code==-1||(code>=0&&code<=3)?nullptr:p;
}
[[noreturn]] inline void graphics(const string& detail){
 throw Error("当前显卡环境无法启动游戏。\n\n"+detail+"\n\n需要支持 OpenGL 4.0 兼容模式的驱动。请更新显卡厂商驱动，在 Windows 图形设置中选择高性能显卡，或在本机桌面重试。");
}
inline void inspectDevice(){
 auto v=reinterpret_cast<const char*>(glGetString(GL_VERSION));
 int major=0,minor=0;
 if(!v||sscanf(v,"%d.%d",&major,&minor)!=2||major<4)graphics("OpenGL 版本不足，检测值为 "+string(v?v:"未知"));
 GLint profile=0;glGetIntegerv(GL_CONTEXT_PROFILE_MASK,&profile);
 auto profileStatus=glGetError();
 report<<"WGL "<<v<<" profile "<<profile<<" status "<<profileStatus<<endl;
 // 部分驱动的传统 WGL 上下文不报告兼容位。实际调用矩阵栈验证本游戏的固定管线需求。
 if(!(profile&GL_CONTEXT_COMPATIBILITY_PROFILE_BIT)){
  GLint mode=0;glGetIntegerv(GL_MATRIX_MODE,&mode);
  glMatrixMode(GL_MODELVIEW);glPushMatrix();glPopMatrix();
  if(mode)glMatrixMode(mode);
  auto err=glGetError();report<<"compatibility probe "<<mode<<" status "<<err<<endl;
  if(!mode||err!=GL_NO_ERROR)graphics("显卡未提供兼容模式。");
 }
 auto capacity=[](GLenum token,int minimum,const string& label){
  GLint got=0;glGetIntegerv(token,&got);
  report<<"GL "<<token<<" "<<got<<" required "<<minimum<<endl;
  if(got<minimum)graphics(label+"需要 "+to_string(minimum)+"，当前为 "+to_string(got));
 };
 capacity(GL_MAX_TEXTURE_SIZE,required.texture,"单张纹理边长");
 capacity(GL_MAX_ARRAY_TEXTURE_LAYERS,required.layers,"反射探针纹理层数");
 capacity(GL_MAX_TEXTURE_IMAGE_UNITS,required.units,"片元纹理单元数");
 capacity(GL_MAX_CUBE_MAP_TEXTURE_SIZE,required.cube,"立方体贴图边长");
 auto ext=reinterpret_cast<const char*>(glGetString(GL_EXTENSIONS));
 if((major>4||(major==4&&minor>=6))||(ext&&(strstr(ext,"GL_EXT_texture_filter_anisotropic")||
      strstr(ext,"GL_ARB_texture_filter_anisotropic"))))
  glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT,&maxAniso);
}
inline void glCheck(const string& stage){
 auto e=glGetError();
 if(e==GL_NO_ERROR)return;
 if(e==GL_OUT_OF_MEMORY)throw Error(stage+"时显存不足，关闭其他占用显存的程序后重试。");
 graphics(stage+"时 OpenGL 报错 "+to_string(e));
}
inline void dpi(){
 auto ui=GetModuleHandleW(L"user32.dll");
 using SetDpi=BOOL(WINAPI*)(HANDLE);
 auto set=(SetDpi)GetProcAddress(ui,"SetProcessDpiAwarenessContext");
 if(!set||!set(reinterpret_cast<HANDLE>(intptr_t(-4))))SetProcessDPIAware();
}
inline MONITORINFO monitor(HWND h){
 MONITORINFO m{};m.cbSize=sizeof m;
 if(!GetMonitorInfoW(MonitorFromWindow(h,MONITOR_DEFAULTTONEAREST),&m)){
  m.rcMonitor={0,0,GetSystemMetrics(SM_CXSCREEN),GetSystemMetrics(SM_CYSCREEN)};
  m.rcWork=m.rcMonitor;
 }
 return m;
}
}
template<class T>vector<T> readFile(const string& name){
 static_assert(is_trivially_copyable_v<T>);
 ifstream f(Guard31::path(name),ios::binary|ios::ate);
 auto n=Guard31::byteCount(name,f,sizeof(T));
 vector<T> values(n/sizeof(T));
 if(!f.read(reinterpret_cast<char*>(values.data()),n))Guard31::invalid(name,"数据被截断");
 Guard31::verifySmall(name,values.data(),n);
 if constexpr(is_same_v<T,Section>){
  static_assert(sizeof(Section)==32);
  for(auto& v:values){
   float norm=v.tx*v.tx+v.ty*v.ty;
   if(!(abs(v.p.x)<1e6f&&abs(v.p.y)<1e6f&&abs(v.p.z)<1e5f&&norm>.5f&&norm<1.5f&&
       abs(v.curve)<10.f&&abs(v.bank)<3.2f&&abs(v.slope)<100.f))
    Guard31::invalid(name,"路线坐标或方向异常");
  }
 }
 return values;
}
