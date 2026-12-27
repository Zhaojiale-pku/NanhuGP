#pragma once
// 所有存档接口的入参是相对存档名，例如 records/limited/lap-4.bin。
// 游戏资源按原方式只读。测试程序仍用 src/test-...，绝不启动个人版档案迁移。
#include <set>
#include <cstring>
namespace Bind31 {bool enabledKey(int);}
namespace Storage31 {
namespace fs=std::filesystem;
inline bool active=false,testing=false;
inline int imported=0,recovered=0;
inline fs::path base;
inline HANDLE writer=INVALID_HANDLE_VALUE;
inline fs::path profileDir(){return base/L"profile";}
inline bool readOnly(){return active&&writer==INVALID_HANDLE_VALUE;}
// 当前窗口能否写入与旧档是否完整分开处理。只有共享冲突才提示多开。
enum class Block { None,Path,Busy,Permission,Index };
inline Block block=Block::None;
inline DWORD lastError=0;
inline bool alternate=false,importIssue=false,backupIssue=false;
inline string statusText(){
 switch(block){
  case Block::Busy:return "另一个窗口正在使用存档，请回到先打开的游戏窗口";
  case Block::Path:return "找不到可用存档目录，当前进度无法保存";
  case Block::Permission:return "存档目录不可写，请检查权限和磁盘空间";
  case Block::Index:return "无法读取存档目录，已保留原件，本窗口无法保存";
  default:break;
 }
 if(saveIssue)return "部分进度未保存，请检查磁盘或存档文件";
 if(backupIssue)return "主档已保存，备用副本未更新";
 if(importIssue)return "部分旧档暂时无法导入，新比赛仍可保存";
 if(recovered)return "已从备份恢复存档";
 return "";
}

inline bool fail(const char* what,const string& name){
 saveIssue=true;
 report<<"profile: "<<what<<" "<<name<<"\n"<<flush;
 return false;
}
inline bool directory(const fs::path& p){
 error_code ec;
 fs::create_directories(p,ec);
 return !ec&&fs::is_directory(p,ec);
}
inline bool legal(const string& name){
 if(name.empty()||name.front()=='/'||name.back()=='/'||name.find("//")!=string::npos||
    name.find("..")!=string::npos||name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_./")!=string::npos)return false;
 return true;
}
// 旧文件保持原二进制/文本格式，开发工具也能直接读取。回退副本带校验信息。
constexpr size_t maxBytes=64ull<<20;
enum class Load {Ok,Missing,Failed};
inline Load readBytes(const fs::path& p,string& data,size_t limit=maxBytes){
 data.clear();
 DWORD attr=GetFileAttributesW(p.c_str());
 if(attr==INVALID_FILE_ATTRIBUTES){
  DWORD e=GetLastError();return e==ERROR_FILE_NOT_FOUND||e==ERROR_PATH_NOT_FOUND?Load::Missing:Load::Failed;
 }
 if(attr&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))return Load::Failed;
 ifstream in;
 for(int i=0;i<4;i++){
  in.open(p,ios::binary|ios::ate);
  if(in)break;
  if(i==3)return Load::Failed;
  in.clear();Sleep(4u<<i);
 }
 streamoff n=in.tellg();
 if(n<0||uint64_t(n)>limit)return Load::Failed;
 data.resize(size_t(n));
 in.seekg(0);
 if(!in.read(data.data(),n))return Load::Failed;
 return Load::Ok;
}
// 本地临时文件和目标处于同一目录。只有完整写入并刷盘后才能替换。
// 目标永远不会以截断模式打开，硬盘写满时保留旧文件。
inline bool replace(const fs::path& p,const string& data,bool noReplace=false){
 if(!directory(p.parent_path().empty()?fs::path(L"."):p.parent_path()))return false;
 auto tmp=p;tmp+=L".writing";
 // 清理上次强退留下的临时文件，不在旧文件或硬链接上直接截断。
 if(GetFileAttributesW(tmp.c_str())!=INVALID_FILE_ATTRIBUTES&&!DeleteFileW(tmp.c_str()))return false;
 HANDLE h=CreateFileW(tmp.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,
                      FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;
 DWORD n=0;
 bool ok=data.size()<=MAXDWORD&&WriteFile(h,data.data(),DWORD(data.size()),&n,nullptr)&&n==data.size();
 if(ok&&active)ok=FlushFileBuffers(h)!=0;
 if(!CloseHandle(h))ok=false;
 for(int i=0;ok&&i<4;i++){
  if(MoveFileExW(tmp.c_str(),p.c_str(),MOVEFILE_WRITE_THROUGH|(noReplace?0:MOVEFILE_REPLACE_EXISTING)))return true;
  auto e=GetLastError();
  if(i==3||(e!=ERROR_SHARING_VIOLATION&&e!=ERROR_ACCESS_DENIED))break;
  Sleep(4u<<i);
 }
 DeleteFileW(tmp.c_str());
 return false;
}
inline uint32_t crc(const char *p,size_t n){
 static const auto tab=[](){
  array<uint32_t,256> t{};
  for(unsigned i=0;i<t.size();++i){
   unsigned c=i;for(int j=0;j<8;j++)c=(c>>1)^((c&1)?0xedb88320u:0u);
   t[i]=c;
  }
  return t;
 }();
 uint32_t c=~0u;
 for(size_t i=0;i<n;i++)c=(c>>8)^tab[(c^uint8_t(p[i]))&255u];
 return ~c;
}
inline uint32_t crc(const string& s){return crc(s.data(),s.size());}
inline fs::path history(const string& name){return base/L"history"/(name+".bak");}
struct Revision{
 uint32_t magic,length,checksum,integrity;
};
static_assert(sizeof(Revision)==16);
inline string backup(const string& now,const string& old){
 Revision h{0x31334a43u,uint32_t(now.size()),crc(now),0};
 string bytes(reinterpret_cast<const char*>(&h),sizeof h);
 bytes.append(old);
 h.integrity=crc(bytes);
 memcpy(bytes.data(),&h,sizeof h);
 return bytes;
}
inline bool unpack(string& blob,Revision& h){
 if(blob.size()<=sizeof h)return false;
 memcpy(&h,blob.data(),sizeof h);
 if(h.magic!=0x31334a43u||!h.length||h.length>maxBytes)return false;
 auto expected=h.integrity;h.integrity=0;
 memcpy(blob.data(),&h,sizeof h);
 if(crc(blob)!=expected)return false;
 blob.erase(0,sizeof h);
 return true;
}
struct Entry{
 bool checked=false,invalid=false;
};
inline map<string,Entry> index;
inline const char* folders[]={"","records/limited/","records/unlimited/"};
inline bool scan(const fs::path& root,const string& folder,bool backups){
 for(const auto& parent:{root,folder.empty()?root:root/L"records"}){
  auto x=GetFileAttributesW(parent.c_str());
  if(x!=INVALID_FILE_ATTRIBUTES&&(x&FILE_ATTRIBUTE_REPARSE_POINT))return false;
 }
 auto path=root/folder;
 auto attr=GetFileAttributesW(path.c_str());
 if(attr==INVALID_FILE_ATTRIBUTES){
  DWORD e=GetLastError();
  return e==ERROR_FILE_NOT_FOUND||e==ERROR_PATH_NOT_FOUND;
 }
 if((attr&FILE_ATTRIBUTE_REPARSE_POINT)||!(attr&FILE_ATTRIBUTE_DIRECTORY))return false;
 error_code ec;
 fs::directory_iterator it(path,ec),end;
 for(;!ec&&it!=end;it.increment(ec)){
  auto file=it->path().filename().u8string();
  if(!legal(file))continue;
  // 根层含 records 子目录。目录不能当成同名存档送进整档校验。
  DWORD a=GetFileAttributesW(it->path().c_str());
  if(a==INVALID_FILE_ATTRIBUTES)return false;
  if(a&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT))continue;
  if(backups){
   if(file.size()<=4||file.compare(file.size()-4,4,".bak"))continue;
   file.resize(file.size()-4);
  }
  if(file.size()>8&&file.compare(file.size()-8,8,".writing")==0)continue;
  index.try_emplace(folder+file);
 }
 return !ec;
}
// 未建立校验档的 v30 文件仅按已知扩展名、版本和容量接受。
// 未标记的旧成绩不进入任何榜单。旧的 series.txt 仅用于读取冠军涂装资格。
inline bool ends(const string& s,const string& suffix){
 return s.size()>=suffix.size()&&!s.compare(s.size()-suffix.size(),suffix.size(),suffix);
}
inline bool plausible(const string& name,const string& bytes){
 if(bytes.empty()||bytes.size()>maxBytes)return false;
 if(ends(name,".ghost")){
  if(bytes.size()<60)return false;
  int n=0;memcpy(&n,bytes.data(),4);
  if(n<2||n>180000)return false;
  size_t end=size_t(n)*28+4;
  if(bytes.size()==end)return true;
  if(bytes.size()!=end+32)return false;
  uint32_t magic;memcpy(&magic,bytes.data()+end,4);return magic==0x34305353;
 }
 if(ends(name,".bin")){
  if(bytes.size()<60||bytes.size()>21602u*28+20)return false;
  float t=0;memcpy(&t,bytes.data(),4);
  size_t n=(bytes.size()-4)/28,r=(bytes.size()-4)%28;
  return sampleCount35(t,n)&&(r==0||r==16);
 }
 if(ends(name,".csv"))return bytes.find(',')!=string::npos;
 if(bytes.size()>1048576||bytes.find('\0')!=string::npos)return false;
 istringstream in(bytes);
 string tag;in>>tag;
 if(name=="prefs31.txt"){
  int aa,limit,dead,sense,fov;bool sync,reduced,tips,skip,overlay;
  if(tag!="P31"||!(in>>aa>>limit>>dead>>sense>>fov>>sync>>reduced>>tips>>skip>>overlay)||
     (aa!=0&&aa!=2&&aa!=4)||limit<0||limit>6||dead<0||dead>35||
     sense<50||sense>150||fov<-8||fov>14)return false;
  bool seen[256]={};
  for(int j=0,k;j<10;j++){
   if(!(in>>k)||k<1||k>=256||seen[k]||!Bind31::enabledKey(k))return false;
   seen[k]=true;
  }
  in>>ws;if(in.eof())return true; // 兼容未追加手套、播放列表及震动的原版。
  bool gloves;int playlist,force;
  if(!(in>>gloves>>playlist>>force)||playlist<0||playlist>3||force<0||force>100)return false;
  in>>ws;return in.eof();
 }
 if(ends(name,"journey32.txt")){
  int mode,last;
  if(tag!="T32"||!(in>>mode>>last)||mode<0||mode>1||last<0||last>15)return false;
  if((mode==0&&name.find("records/limited/")!=string::npos)||
     (mode==1&&name.find("records/unlimited/")!=string::npos))return false;
  for(int i=0,stars,wins,attempts;i<16;i++){
   float best;
   if(!(in>>stars>>wins>>attempts>>best)||stars<0||stars>3||wins<0||wins>attempts||
      attempts>10000000||!isfinite(best)||best<0||best>1e10f)return false;
  }
  in>>ws;return in.eof();
 }
 if(name=="settings.txt"){
  int w,track,model,paint,level,event,cam;float m,e;bool b;
  if(tag!="GP04"||!(in>>w>>m>>e>>b>>b>>b>>track>>model>>paint>>level>>event>>b>>b>>b>>cam))return false;
  return w>=0&&w<=3&&isfinite(m)&&isfinite(e)&&track>=0&&track<slotCount&&model>=0&&model<playable31&&
         paint>=0&&paint<=(retail31?10:6)&&level>=0&&level<=3&&event>=0&&event<=4&&cam>=0&&cam<=(retail31?3:2);
 }
 if(name=="tianshan25.cfg")return tag=="TS25"||tag=="TS28";
 if(name=="lantern24.txt")return tag=="LAMP24";
 if(ends(name,"map-records.txt"))return tag=="GP14";
 if(ends(name,"chapter1.txt"))return tag=="PARALLEL";
 if(ends(name,"series.txt"))return tag=="GP04";
 if(ends(name,"tianshan25.txt"))return tag=="SS25A";
 if(ends(name,"record.txt")){
  int n=10;float f;int a;
  if(tag=="GP11"){if(!(in>>n)||n<1||n>models)return false;}
  else if(tag!="GP07")return false;
  for(int k=0;k<n;k++)if(!(in>>f)||!isfinite(f)||f<0)return false;
  for(int k=0;k<8;k++)if(!(in>>a))return false;
  for(int k=0;k<n*2;k++)if(!(in>>f)||!isfinite(f)||f<0)return false;
 }
 return !tag.empty();
}
// 圈速和影车除历史版本外，保留带完整长度与校验的本次数据。
// 冲线时先提交校验档，再提交最新副本，最后原子替换兼容旧版的主文件。
inline bool timed(const string& name){
 return name.rfind("records/",0)==0&&(ends(name,".bin")||ends(name,".ghost")||
        ends(name,"record.txt")||ends(name,"map-records.txt")||ends(name,"tianshan25.txt")||
        ends(name,"tianshan26.txt")||ends(name,"rally32.txt"));
}
inline fs::path latest(const string& name){return base/L"latest"/(name+".bak");}
inline bool quarantine(const string& name,const string& bytes){
 auto path=base/L"damaged"/name;
 if(GetFileAttributesW(path.c_str())!=INVALID_FILE_ATTRIBUTES){
  string old;if(readBytes(path,old,maxBytes+sizeof(Revision))==Load::Ok&&old==bytes)return true;
  path+=L"."+to_wstring(GetTickCount64())+L"-"+to_wstring(GetCurrentProcessId());
 }
 return replace(path,bytes,true);
}
inline bool verified(const string& data,const Revision& r){
 return data.size()==r.length&&crc(data)==r.checksum;
}
inline bool actualFile(const string& name,string& data){
 if(!legal(name)||base.empty())return false;
 auto it=index.find(name);
 if(it==index.end()||it->second.invalid)return false;
 auto& e=it->second;
 auto path=profileDir()/name;
 auto stop=[&](const char* why){e.invalid=true;return fail(why,name);};
 auto state=readBytes(path,data);
 if(state==Load::Failed)return stop("cannot read or oversized");
 string old;
 auto back=readBytes(history(name),old,maxBytes+sizeof(Revision));
 if(back==Load::Failed)return stop("cannot read recovery file");
 Revision h{};
 bool ok=back==Load::Ok&&unpack(old,h);
 auto accept=[&](){
  // 已有成绩在首次读取时补齐保护，主文件保持原样。
  if(!e.checked&&timed(name)&&!readOnly()&&plausible(name,data)){
   if(back==Load::Missing&&!replace(history(name),backup(data,data),true))backupIssue=true;
   string copy;Revision check{};
   auto s=readBytes(latest(name),copy,maxBytes+sizeof(Revision));
   if(s==Load::Missing||(s==Load::Ok&&(!unpack(copy,check)||!verified(copy,check)||copy!=data))){
    if(!replace(latest(name),backup(data,data),s==Load::Missing))backupIssue=true;
   }else if(s==Load::Failed)backupIssue=true;
  }
  e.checked=true;return true;
 };
 if(state==Load::Ok&&ok&&verified(data,h))return accept();
 // 正常读取主档只读两份文件。缺失、损坏或写到一半时才需要打开最新副本。
 string fresh;Revision r{};
 bool current=timed(name)&&readBytes(latest(name),fresh,maxBytes+sizeof(Revision))==Load::Ok&&
              unpack(fresh,r)&&verified(fresh,r)&&(!ok||verified(fresh,h))&&plausible(name,fresh);
 if(!ok&&state==Load::Ok&&plausible(name,data)&&(!current||data==fresh)){
  if(back==Load::Ok&&!readOnly()){
   string raw;
   if(readBytes(history(name),raw,maxBytes+sizeof(Revision))!=Load::Ok||
      !quarantine(name+".bak",raw))return stop("preserve recovery");
   if(!replace(history(name),backup(data,data)))return stop("rebuild recovery");
   report<<"profile: rebuilt recovery "<<name<<endl;++recovered;
  }
  return accept();
 }
 // 只写了上一代备份、尚未发布新副本时，保持之前的完整主档。
 if(ok&&state==Load::Ok&&data==old&&!current){
  if(!readOnly()&&!replace(history(name),backup(data,data)))backupIssue=true;
  return accept();
 }
 if(!current&&(!ok||!plausible(name,old)))return stop("no usable copy");
 if(readOnly())return stop("recovery requires write access");
 string& good=current?fresh:old;
 if(state==Load::Ok&&data!=old&&!quarantine(name,data))return stop("quarantine");
 if(!replace(path,good))return stop("restore");
 if((!ok||!current)&&!replace(history(name),backup(good,good)))backupIssue=true;
 if(!current&&timed(name)&&!replace(latest(name),backup(good,good)))backupIssue=true;
 ++recovered;e.checked=true;data=std::move(good);
 report<<"profile: restored "<<(current?"latest":"previous")<<" save "<<name<<endl;
 return true;
}
inline fs::path localFile(const string& name){
#ifdef CHIJING_DIAGNOSTICS
 if(testing&&name.rfind("src/test-",0)==0)return fs::path(L".stage33")/name;
#endif
 return fs::path(name);
}
inline fs::path readPath(const string& name){
 if(!active)return localFile(name);
 if(!legal(name)||base.empty())return {};
 auto it=index.find(name);
 if(it==index.end()||it->second.invalid)return {};
 if(!it->second.checked){
  string data;if(!actualFile(name,data))return {};
 }
 return profileDir()/name;
}
inline bool hasSettings(){
 if(active)return !readPath("settings.txt").empty();
 error_code ec;return fs::is_regular_file(testing?"src/test-"+sandbox29+"settings.txt":"settings.txt",ec);
}
inline bool save(const string& name,const string& data,bool importOnly=false){
 if(!legal(name)||data.empty()||data.size()>maxBytes)return fail("invalid save",name);
 if(!active){
  // 旧单元测试与离线示范生成工具无用户目录。测试入口不允许误写安装目录个人文件。
  if(testing&&name.find("src/test-")!=0&&name.find("data/")!=0)return fail("test isolation",name);
  return replace(localFile(name),data)||fail("test write",name);
 }
 if(readOnly()||base.empty())return fail("read only",name);
 fs::path main=profileDir()/name;
 bool found=index.count(name)>0;
 string old;
 if(found){
  if(importOnly)return true;
  if(!actualFile(name,old))return false;
  if(old==data)return true;
 }else{
  // 防止外部拷入一个新文件后被这次进程覆盖。
  if(GetFileAttributesW(main.c_str())!=INVALID_FILE_ATTRIBUTES||GetFileAttributesW(history(name).c_str())!=INVALID_FILE_ATTRIBUTES||
     (timed(name)&&GetFileAttributesW(latest(name).c_str())!=INVALID_FILE_ATTRIBUTES))
   return fail("file added externally",name);
 }
 // 校验档保存上一个完整版本及预期新版本的长度和 CRC。首写保存双份。
 if(!replace(history(name),backup(data,found?old:data),!found))return fail("backup failed",name);
 if(timed(name)&&!replace(latest(name),backup(data,data))){
  backupIssue=true;report<<"profile: latest snapshot failed "<<name<<endl;
 }
 if(!replace(main,data,!found)){
  index[name].checked=false;
  return fail("commit failed",name);
 }
 index[name]={true,false};
 return true;
}
inline bool legacyName(const string& folder,const string& file){
 if(folder.empty())return file=="settings.txt"||file=="lantern24.txt"||file=="tianshan25.cfg"||
   file=="itineraries22.txt"||file=="series.txt";
 static const auto whitelist=[](){
  set<string> files{"chapter1.txt","series.txt","map-records.txt","speed-history.csv","dispatch22.txt",
   "heavy24.txt","tianshan25.txt","tianshan26.txt","tianshan25-0.ghost","tianshan25-1.ghost","tianshan25-2.ghost","tianshan26.ghost"};
  for(int j=0;j<slotCount;++j){
   string key=historicKey(j);files.insert(key+"record.txt");
   for(int i=0;i<models;i++)for(auto mode:{"lap-","rush-","drift-","best-"})
    files.insert(key+mode+to_string(i)+".bin");
  }
  return files;
 }();
 return whitelist.count(file)>0;
}
#include "import33.h"
inline void finish(){
 if(writer!=INVALID_HANDLE_VALUE){CloseHandle(writer);writer=INVALID_HANDLE_VALUE;}
 if(report.is_open())report.close();
 report.clear();active=testing=false;index.clear();base.clear();
}
// 默认目录不受可执行文件或工作目录的变化影响。环境变量缺失时查询 Windows 用户目录。
inline fs::path shellFolder(int which){
 wchar_t p[MAX_PATH]={};
 if(SHGetFolderPathW(nullptr,which,nullptr,SHGFP_TYPE_CURRENT,p)!=S_OK||!fs::path(p).is_absolute())return {};
 return fs::path(p);
}
inline bool existing(const fs::path& p){return !p.empty()&&GetFileAttributesW(p.c_str())!=INVALID_FILE_ATTRIBUTES;}
inline bool probe(const fs::path& dir,bool flushDisk){
 if(!directory(dir)||!Import33::folderOK(dir)){lastError=ERROR_DIRECTORY;return false;}
 auto name=dir/(L".probe-"+to_wstring(GetCurrentProcessId())+L"-"+to_wstring(GetTickCount64()));
 HANDLE f=CreateFileW(name.c_str(),GENERIC_READ|GENERIC_WRITE|DELETE,0,nullptr,CREATE_NEW,
                      FILE_ATTRIBUTE_TEMPORARY|FILE_FLAG_DELETE_ON_CLOSE,nullptr);
 DWORD n=0;char byte=0;
 bool ok=f!=INVALID_HANDLE_VALUE&&WriteFile(f,"S",1,&n,nullptr)&&n==1&&(!flushDisk||FlushFileBuffers(f))&&
         SetFilePointer(f,0,nullptr,FILE_BEGIN)==0&&ReadFile(f,&byte,1,&n,nullptr)&&n==1&&byte=='S';
 if(!ok)lastError=GetLastError();
 if(f!=INVALID_HANDLE_VALUE)CloseHandle(f);
 return ok;
}
inline bool writablePaths(){
 if(!probe(base,true))return false;
 for(auto section:{L"profile",L"history",L"latest"}){
  auto dir=base/section;
  if(!probe(dir,false)||!directory(dir/L"records")||!Import33::folderOK(dir/L"records")||
     !probe(dir/L"records"/L"limited",false)||!probe(dir/L"records"/L"unlimited",false))return false;
 }
 return true;
}
inline bool lockProfile(const fs::path& p){
 if(p.empty()||!p.is_absolute()){lastError=ERROR_BAD_PATHNAME;return false;}
 base=p;
 if(!directory(base)||!Import33::folderOK(base)){lastError=ERROR_PATH_NOT_FOUND;return false;}
 auto file=base/L".writer";
 DWORD attr=GetFileAttributesW(file.c_str());
 if(attr!=INVALID_FILE_ATTRIBUTES&&(attr&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY))){
  lastError=ERROR_ACCESS_DENIED;return false;
 }
 writer=CreateFileW(file.c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,
                    FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
 if(writer==INVALID_HANDLE_VALUE){
  lastError=GetLastError();
  if(lastError==ERROR_SHARING_VIOLATION||lastError==ERROR_LOCK_VIOLATION)block=Block::Busy;
  return false;
 }
 if(writablePaths())return true;
 CloseHandle(writer);writer=INVALID_HANDLE_VALUE;return false;
}
inline bool initIndex(){
 index.clear();bool ok=true;
 for(auto folder:folders){
  // 一处异常不能让另一档的有效记录消失。写入仍要逐个比对目标是否已存在。
  if(!scan(profileDir(),folder,false))ok=false;
  if(!scan(base/L"history",folder,true))ok=false;
  if(!scan(base/L"latest",folder,true))ok=false;
 }
 return ok;
}
inline void relinquish(){
 if(writer!=INVALID_HANDLE_VALUE)CloseHandle(writer);
 writer=INVALID_HANDLE_VALUE;
}
inline void startAt(const fs::path& primary,const fs::path& spare,bool forceImport=false){
 finish();imported=recovered=0;saveIssue=alternate=backupIssue=importIssue=false;
 block=Block::None;lastError=0;active=true;
 const auto marker=spare/L"active-v104.txt";
 // 使用过备用目录后固定在该目录，防止一次临时权限变化产生两套排行榜。
 bool pinned=!spare.empty()&&existing(marker);
 auto acquire=[&](const fs::path& path){
  if(!lockProfile(path))return false;
  if(initIndex())return true;
  lastError=ERROR_DIRECTORY;block=Block::Index;relinquish();return false;
 };
 bool acquired=false;
 if(!pinned)acquired=acquire(primary);
 if(!acquired&&block!=Block::Busy&&!spare.empty()&&spare!=primary){
  block=Block::None;
  if(acquire(spare)){
   if(pinned||replace(marker,"NanhuGP 1.0.4\n",true)){
    acquired=true;alternate=true;
   }else relinquish();
  }
 }
 if(!acquired){
  if(block==Block::None)block=base.empty()?Block::Path:Block::Permission;
  saveIssue=true;
  if(!base.empty())initIndex();
  return;
 }
 block=Block::None;
 report.open(base/L"run.log");
 report<<"profile: writer ready / "<<(alternate?"fallback":"primary")<<" / prior error "<<lastError<<endl;
 // 迁移不是写入本场新纪录的前提。失败的来源保留原件，下一次只补缺项。
 if(alternate&&!primary.empty())Import33::carry(primary);
 if(!Import33::mergeProfiles(forceImport,alternate?primary:base)){
  importIssue=true;report<<"profile: import deferred, keeping writer"<<endl;
 }
}
// 在游戏同级预留 NanhuGP-Saves 时，按 Windows 用户独立存放。
// 实际启用后由目录内的标记固定位置。未预留时沿用 Windows 的用户目录。
inline fs::path spare104(const fs::path& user,const fs::path& install){
 if(user.empty()||user.filename().empty())return {};
 auto parent=install.parent_path()/L"NanhuGP-Saves";
 if(Import33::folderOK(parent))return parent/user.filename();
 return user/L"Saved Games"/L"NanhuGP";
}
inline void start(bool testMode,bool forceImport=false){
 if(testMode){
  finish();testing=true;imported=recovered=0;saveIssue=alternate=backupIssue=importIssue=false;
  block=Block::None;lastError=0;
  if(sandbox29.empty())sandbox29="v31-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64())+"-";
  report.open("run.log");return;
 }
 wchar_t path[32768]={};
 DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",path,DWORD(size(path)));
 fs::path systemLocal=shellFolder(CSIDL_LOCAL_APPDATA);
 fs::path local=n&&n<size(path)&&fs::path(path).is_absolute()?fs::path(path):systemLocal;
 fs::path primary,spare;
#ifdef NANHU_COMMUNITY
 // 专用命名空间。即使开发工作树紧邻正式安装，也不扫描或导入玩家档案。
 if(!local.empty())primary=local/L"NanhuGP-Dev";
 if(local==systemLocal){
  const auto user=shellFolder(CSIDL_PROFILE);
  if(!user.empty())spare=user/L"Saved Games"/L"NanhuGP-Dev";
 }
#else
 if(!local.empty())primary=local/L"Chijing";
 // 测试、便携启动器显式重定向了 LOCALAPPDATA 时，绝不读取桌面用户的备用档案。
 if(local==systemLocal){
  spare=spare104(shellFolder(CSIDL_PROFILE),fs::current_path());
 }
#endif
 startAt(primary,spare,forceImport);
}
}
inline bool writeAtomic(const string& filename,const string& data){
 return Storage31::save(filename,data);
}
