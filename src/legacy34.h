#pragma once
// 无档位的旧版比赛单独陈列。只读回放允许指定一个旧文件，跟跑与写入从不查这个目录。
namespace Legacy34 {
namespace fs=std::filesystem;
struct Row {
 int track,model,kind;
 bool ground;
 float score,seconds;
 fs::path clip;
};
inline vector<Row> rows;
inline int selected=0,back=-1,playable=0;
inline bool opened=false;
inline int first(){return selected/7*7;}
inline void scan(const fs::path& source){
 using namespace Storage31;
 selected=playable=0;opened=false;rows.clear();
 map<string,fs::path> files;
 fs::path dest=base/L"legacy";
 bool cache=active&&!readOnly()&&directory(dest)&&Import33::folderOK(dest);
 auto collect=[&](const fs::path& folder,bool fromGame){
  if(!Import33::folderOK(folder))return;
  error_code ec;fs::directory_iterator it(folder,ec),end;
  for(;!ec&&it!=end;it.increment(ec)){
   string key=it->path().filename().u8string();
   if(!legal(key)||!legacyName("records/",key))continue;
   string bytes;
   if(readBytes(it->path(),bytes,1048576)!=Load::Ok||bytes.empty())continue;
   // 源文件包括很早期无表头的四车纪录。保留原始字节，不给它们猜测极速档位。
   if(ends(key,".bin")&&!plausible(key,bytes))continue;
   auto path=it->path();
   if(fromGame&&cache&&!existing(dest/key)){
    if(replace(dest/key,bytes,true))path=dest/key;
    else importIssue=true;
   }
   files.emplace(key,path);
  }
  if(ec&&active)importIssue=true;
 };
 if(active)collect(dest,false);
 collect(source,true);
 if(files.empty())return;
 float mapTime[slotCount]={};
 if(auto f=files.find("map-records.txt");f!=files.end()){
  ifstream in(f->second);string tag;int i,k;float t;
  if(in>>tag&&tag=="GP14")while(in>>i>>k>>t)if(i>0&&i<=slotCount&&validLap35(t))mapTime[i-1]=t;
 }
 for(int i=0;i<slotCount;i++){
  int id=decodeTrack(i);string prefix=historicKey(i);
  float pb[4][models]={};
  if(auto f=files.find(prefix+"record.txt");f!=files.end()){
   ifstream in(f->second);string ver;int count=4;
   if(in>>ver){
    if(ver=="GP11")in>>count;else if(ver=="GP07")count=10;else in.seekg(0);
    if(count>0&&count<=models){
     for(int col:{0,2,3}){
      if(col==2)for(int k=0,v;k<8;k++)in>>v;
      for(int m=0;m<count;m++){float t;if(in>>t&&validLap35(t))pb[col][m]=t;}
     }
    }
   }
  }
  const char* mode[]={"best-","lap-","drift-","rush-"};
  bool shown=false;
  for(int j=0;j<4;j++)for(int m=0;m<playable31;m++){
   auto f=files.find(prefix+mode[j]+to_string(m)+".bin");
   fs::path path=f==files.end()?fs::path{}:f->second;
   float t=path.empty()?0:previewClip35(path,lengths[baseCircuit(id)]);
   if(t<=0&&!pb[j][m])continue;
   if(t>0)++playable;
   float value=j==1?t:pb[j][m];
   if((value>0&&j!=2&&abs(value-mapTime[i])<.002f)||(t>0&&abs(t-mapTime[i])<.002f))shown=true;
   rows.push_back({id,m,category[j],formerGround(i),value,t,t>0?path:fs::path{}});
  }
  if(!shown&&mapTime[i]>0)rows.push_back({id,-1,-1,formerGround(i),mapTime[i],0,{}});
 }
 stable_sort(rows.begin(),rows.end(),[](const Row& a,const Row& b){return a.clip.empty()<b.clip.empty();});
 report<<"legacy library: "<<files.size()<<" files / "<<rows.size()<<" entries / "<<playable<<" clips"<<endl;
}
inline void restore(){
 if(back>=0&&routeId!=back)switchWorld(back);
 back=-1;
}
inline bool play(){
 if(selected<0||selected>=int(rows.size())||rows[selected].clip.empty())return false;
 const auto& r=rows[selected];
 back=routeId;
 if(back!=r.track)switchWorld(r.track);
 ghost.clear();ghostTime=0;
 if(!readOne(r.kind,r.model,r.ground,r.clip)){restore();startTrace();return false;}
 return beginClip(r.model);
}
}
