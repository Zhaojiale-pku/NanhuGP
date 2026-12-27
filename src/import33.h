#pragma once
// 合并一次后只使用 Chijing/profile。旧两份档案及退回副本始终以只读方式访问。
// 写入沿用原子替换和恢复校验。断电后只补缺失的目标，不会重复添加历史行。
namespace Import33 {
struct File {
 fs::path main,bak;
 bool touring=false,installed=false;
 uint64_t age=0;
};
using Source=map<string,File>;
inline bool folderOK(const fs::path& d){
 auto a=GetFileAttributesW(d.c_str());
 return a!=INVALID_FILE_ATTRIBUTES&&(a&FILE_ATTRIBUTE_DIRECTORY)&&!(a&FILE_ATTRIBUTE_REPARSE_POINT);
}
inline bool scanFiles(Source& to,fs::path root,bool touring,bool installed=false){
 // 迁移只接受项目定义的固定目录和文件名。不会递归跟随目录联接。
 const auto absent=[](const fs::path& p){
  if(GetFileAttributesW(p.c_str())!=INVALID_FILE_ATTRIBUTES)return false;
  auto e=GetLastError();return e==ERROR_FILE_NOT_FOUND||e==ERROR_PATH_NOT_FOUND;
 };
 if(absent(root))return true;
 if(!folderOK(root))return false;
 for(bool backups:{false,true}){
  if(backups&&installed)continue;
  auto dir=installed?root:root/(backups?L"history":L"profile");
  if(absent(dir))continue;
  if(!folderOK(dir))return false;
  for(string folder:folders){
   if(!folder.empty()&&absent(dir/L"records"))continue;
   if(!folder.empty()&&!folderOK(dir/L"records"))return false;
   auto target=dir/folder;
   if(absent(target))continue;
   if(!folderOK(target))return false;
   error_code ec;
   fs::directory_iterator it(target,ec),end;
   for(;!ec&&it!=end;it.increment(ec)){
    auto raw=it->path().filename().u8string();
    if(!legal(raw))continue;
    if(backups){if(!ends(raw,".bak"))continue;raw.resize(raw.size()-4);}
    if(!legacyName(folder,raw)&&!(raw=="prefs31.txt"&&folder.empty())&&
       !(touring&&!folder.empty()&&(raw=="journey32.txt"||raw=="rally32.txt")))continue;
    WIN32_FILE_ATTRIBUTE_DATA meta{};
    if(!GetFileAttributesExW(it->path().c_str(),GetFileExInfoStandard,&meta))return false;
    if(meta.dwFileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY))continue;
    auto& file=to[folder+raw];
    if(backups)file.bak=it->path();else file.main=it->path();
    if(!backups||!file.age){
     auto t=meta.ftLastWriteTime;file.age=(uint64_t(t.dwHighDateTime)<<32)|t.dwLowDateTime;
    }
    file.touring=touring;file.installed=installed;
   }
   if(ec)return false;
  }
 }
 return true;
}
inline bool loadOld(const File& f,const string& key,string& data){
 string old;Revision check{};
 auto primary=f.main.empty()?Load::Missing:readBytes(f.main,data);
 bool paired=!f.bak.empty()&&readBytes(f.bak,old,maxBytes+sizeof(Revision))==Load::Ok&&unpack(old,check);
 if(primary==Load::Ok&&(!paired||(check.length==data.size()&&check.checksum==crc(data))||data==old)&&plausible(key,data))return true;
 if(paired&&plausible(key,old)){
  data.swap(old);report<<"profile: recovered old revision on import "<<key<<endl;return true;
 }
 data.clear();report<<"profile: ignored damaged source "<<key<<endl;return false;
}
inline int remap(int oneBased){
 int id=oneBased-1;
 if(id<0||id>=originalRoutes+archived)return 0;
 int mapped=venueFor(decodeTrack(id));
 return mapped<0?0:persisted(mapped)+1;
}
inline bool convertSettings(string& bytes){
 istringstream in(bytes);vector<string> a;string v;
 while(in>>v)a.push_back(v);
 if(a.size()<16||a[0]!="GP04")return false;
 int ix=-1,m=-1;
 if(!(istringstream(a[7])>>ix)||!(istringstream(a[8])>>m)||ix<0||ix>=originalRoutes+archived||m<0||m>=gtCount)return false;
 int road=remap(ix+1);if(!road)return false;
 a[7]=to_string(road-1);a[8]=to_string(gt(m));
 ostringstream out;
 for(auto& s:a)out<<s<<" ";
 out<<"\n";bytes=out.str();return true;
}
inline bool convertTimes(string& bytes){
 // v32 文件中的车型表头仍可能为 21，实际只有首六项是山海车队。
 istringstream in(bytes);string tag;int n,who;
 if(!(in>>tag>>n)||tag!="GP11"||n<gtCount||n>models)return false;
 auto block=[&](ostringstream& out){
  for(int i=0;i<classicCount;i++)out<<"0 ";
  for(int i=0;i<n;i++){string v;if(!(in>>v))return false;if(i<gtCount)out<<v<<" ";}
  for(int i=rallyBase101;i<models;i++)out<<"0 ";
  return true;
 };
 ostringstream out;out<<"GP11 "<<models<<" ";
 if(!block(out)||!(in>>who)||who<0||who>=gtCount)return false;
 out<<gt(who)<<" ";
 for(int i=0,k;i<7;i++){if(!(in>>k))return false;out<<k<<" ";}
 out<<"\n";
 if(!block(out)||!block(out))return false;
 out<<"\n";bytes=out.str();return true;
}
inline string convertName(const string& folder,const string& file,string& bytes){
 if(file=="journey32.txt"||file=="rally32.txt")return folder+file;
 if(file.rfind("tianshan",0)==0)return folder+"ridge-"+file;
 for(int i=0;i<int(size(series32));i++){
  int id=originalRoutes+i;string p=prefixes[series32[i]],dest=folder+recordKey(id);
  if(file==p+"record.txt")return convertTimes(bytes)?dest+"record.txt":"";
  for(int j=0;j<gtCount;j++)for(string kind:{"lap-","best-","rush-","drift-"})
   if(file==p+kind+to_string(j)+".bin")return dest+kind+to_string(gt(j))+".bin";
 }
 return {};
}
inline bool submit(const string& file,const string& data){
 if(file.empty()||data.empty()||index.count(file))return true;
 if(!plausible(file,data)){report<<"profile: invalid converted record "<<file<<endl;return false;}
 if(!save(file,data,true))return false;
 imported++;return true;
}
inline string mergedTable(string first,const string& second,bool historyTable){
 if(second.empty())return first;
 istringstream in(second);string row;
 if(!getline(in,row))return first;
 if(first.empty())first=historyTable?row+"\n":"GP14\n";
 if(first.back()!='\n')first+='\n';
 while(getline(in,row)){
  if(!row.empty()&&row.back()=='\r')row.pop_back();
  if(row.empty())continue;
  if(historyTable){
   auto a=row.find(',');if(a==string::npos)continue;
   auto b=row.find(',',a+1);if(b==string::npos)continue;
   auto c=row.find(',',b+1);if(c==string::npos)continue;
   int slot=0,who=0;
   if(!(istringstream(row.substr(a+1,b-a-1))>>slot)||!(istringstream(row.substr(b+1,c-b-1))>>who))continue;
   if(int k=remap(slot);k&&who>=1&&who<=gtCount)
    first+=row.substr(0,a+1)+to_string(k)+","+to_string(classicCount+who)+row.substr(c)+"\r\n";
  }else{
   int slot=0;string peak,lap;
   if(!(istringstream(row)>>slot>>peak>>lap))continue;
   if(int k=remap(slot))first+=to_string(k)+" "+peak+" "+lap+"\n";
  }
 }
 return first;
}
// 切换到备用目录只补空位，绝不回写或覆盖来源。只接收已知的存档类型和正确的档位。
inline void carry(const fs::path& root){
 if(!folderOK(root))return;
 for(string folder:folders){
  set<string> names;set<wstring> readable;
  for(const auto section:{L"profile",L"history",L"latest"}){
   auto top=root/section;
   if(!folderOK(top)||(!folder.empty()&&!folderOK(top/L"records")))continue;
   auto dir=top/folder;if(!folderOK(dir))continue;
   readable.insert(section);
   error_code ec;fs::directory_iterator i(dir,ec),end;
   for(;!ec&&i!=end;i.increment(ec)){
    string file=i->path().filename().u8string();
    if(wstring(section)!=L"profile"){
     if(!ends(file,".bak"))continue;
     file.resize(file.size()-4);
    }
    if(!legal(file)||index.count(folder+file))continue;
    if(legacyName(folder,file)||(folder.empty()&&file=="prefs31.txt")||
       (!folder.empty()&&(file=="journey32.txt"||file=="rally32.txt"||
        ends(file,"rally32.txt")||ends(file,"tianshan25.txt")||ends(file,"tianshan26.txt")||
        ends(file,".ghost"))))names.insert(folder+file);
   }
   if(ec)importIssue=true;
  }
  for(const auto& key:names){
   string b,old,fresh;Revision h{},r{};
   bool has=readable.count(L"profile")&&readBytes(root/L"profile"/key,b)==Load::Ok;
   bool ok=readable.count(L"history")&&readBytes(root/L"history"/(key+".bak"),old,maxBytes+16)==Load::Ok&&unpack(old,h);
   if(!has||(ok&&!verified(b,h))||!plausible(key,b)){
    if(timed(key)&&readable.count(L"latest")&&readBytes(root/L"latest"/(key+".bak"),fresh,maxBytes+16)==Load::Ok&&
       unpack(fresh,r)&&verified(fresh,r)&&(!ok||verified(fresh,h)))b=std::move(fresh);
    else if(ok)b=std::move(old);
    else{importIssue=true;continue;}
   }
   if(!plausible(key,b)||!submit(key,b))importIssue=true;
  }
 }
}
inline bool mergeProfiles(bool force,const fs::path& prior){
 const auto mark=base/L"merged-v33.done";
 if(!force&&GetFileAttributesW(mark.c_str())!=INVALID_FILE_ATTRIBUTES)return true;
 Source personal,retail,local;
 bool complete=true;
 auto collect=[&](Source& dst,const fs::path& path,bool touring,bool installed=false){
  if(!scanFiles(dst,path,touring,installed)){
   complete=false;report<<"profile: optional import directory unavailable "<<(installed?"installed":touring?"tour":"personal")<<endl;
  }
 };
 if(!prior.empty()&&folderOK(prior)){
  collect(personal,prior/L"personal",false);
  collect(retail,prior/L"retail",true);
 }
 collect(local,fs::current_path(),false,true);
 for(const auto& [k,v]:local)personal.try_emplace(k,v);
 auto read=[](Source& from,const string& k){
  string b;auto it=from.find(k);
  if(it!=from.end())loadOld(it->second,k,b);
  return b;
 };
 // 设置冲突时采用最后一次有效的游戏偏好。安装目录里的旧设置只在没有用户偏好时使用。
 for(string k:{"settings.txt","prefs31.txt","tianshan25.cfg"}){
  if(index.count(k))continue;
  string a=read(personal,k),b=read(retail,k);
  if(!b.empty()&&k=="settings.txt"&&!convertSettings(b))b.clear();
  bool useB=!b.empty()&&(a.empty()||personal[k].installed||personal[k].age<retail[k].age);
  if(k=="tianshan25.cfg"){
   if(useB)b+=" 0\n";else if(!a.empty())a+=" 1\n";
  }
  if(k=="prefs31.txt"&&!useB&&!a.empty()&&!b.empty()){
   // P31 末尾新增手套、播放列表和手柄力度。
   istringstream in(b);string s;
   for(int n=0;n<21;n++)in>>s;
   int hands,playlist,rumble;
   if(in>>hands>>playlist>>rumble)a+=" "+to_string(hands)+" "+to_string(playlist)+" "+to_string(rumble)+"\n";
  }
  if(!submit(k,useB?b:a))complete=false;
 }
 for(string folder:folders)if(!folder.empty())for(string f:{"map-records.txt","speed-history.csv"}){
  string k=folder+f;
  if(!index.count(k)&&!submit(k,mergedTable(read(personal,k),read(retail,k),f=="speed-history.csv")))complete=false;
 }
 for(auto src:{&personal,&retail})for(auto& [name,file]:*src){
  auto split=name.find_last_of('/');
  string folder=split==string::npos?"":name.substr(0,split+1),leaf=name.substr(split+1);
  if(leaf=="settings.txt"||leaf=="prefs31.txt"||leaf=="tianshan25.cfg"||leaf=="map-records.txt"||leaf=="speed-history.csv")continue;
  if(file.touring&&folder.empty())continue;
  if(!file.touring&&index.count(name))continue;
  string b;if(!loadOld(file,name,b))continue;
  string dest=file.touring?convertName(folder,leaf,b):name;
  if(!submit(dest,b))complete=false;
 }
 report<<"profile: v33 imported "<<imported<<" files; original profiles unchanged"<<endl;
 return complete&&replace(mark,"v33 imported "+to_string(imported)+"\n");
}
}
