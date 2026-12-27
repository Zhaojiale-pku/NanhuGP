// 个人赛道统计不加载影车对象，预览其他路线不会切换当前存档或覆盖录像。
struct RouteRecord {
 int peak=0;
 float fastest=0;
 void lap(float t){if(validLap35(t)&&(!fastest||t<fastest))fastest=t;}
 void speed(int kmh){if(kmh>peak)peak=kmh;}
 float average(int id)const{return fastest>0?lengths[baseCircuit(id)]*3.6f/fastest:0;}
};
RouteRecord routeRecords[trackCount];
void storeRouteRecords(){
 ostringstream out;out.precision(9);out<<"GP14\n";
 for(int i=0;i<trackCount;i++)out<<persisted(i)+1<<" "<<routeRecords[i].peak<<" "<<routeRecords[i].fastest<<"\n";
 writeAtomic(recordPath29("map-records.txt"),out.str());
}
void recordCourse(float t,int kmh){
 if(mixed29||(test&&!testHistory)||archivePlay||recordDemo)return;
 auto &r=routeRecords[routeId];auto old=r;
 r.lap(t);r.speed(kmh);
 if(old.peak!=r.peak||old.fastest!=r.fastest)storeRouteRecords();
}
void loadRouteRecords(){
 fill_n(routeRecords,trackCount,RouteRecord{});
 ifstream in(Storage31::readPath(recordPath29("map-records.txt")));string version;
 if(in>>version&&version=="GP14"){
  int i,s;float lap;
  while(in>>i>>s>>lap)if(i>0&&i<=slotCount){routeRecords[decodeTrack(i-1)].speed(s);routeRecords[decodeTrack(i-1)].lap(lap);}
 }
 // 第十三版的逐场文件保存了实测极速。不会根据平均速度或示范影车推算极速。
 ifstream csv(Storage31::readPath(recordPath29("speed-history.csv")));string row;getline(csv,row);
 while(getline(csv,row)){
  int id=0,s=0;size_t a=row.find(','),b=row.rfind(',');
  if(a<b&&sscanf(row.c_str()+a+1,"%d",&id)==1&&sscanf(row.c_str()+b+1,"%d",&s)==1&&id>=1&&id<=slotCount)routeRecords[decodeTrack(id-1)].speed(s);
 }
 for(int i=0;i<slotCount;i++){
  auto &r=routeRecords[decodeTrack(i)];string prefix=recordPath29(historicKey(i));
  ifstream f(Storage31::readPath(prefix+"record.txt"));string tag;int m=4;
  if(f>>tag){
   if(tag=="GP11")f>>m;else if(tag=="GP07")m=10;else f.seekg(0);
   for(int j=0;j<min(m,models);j++){float t;if(f>>t)r.lap(t);}
  }
  for(int j=0;j<models;j++)for(string key:{"best-","lap-","rush-","drift-"}){
   auto path=Storage31::readPath(prefix+key+to_string(j)+".bin");if(path.empty())continue;
   r.lap(previewClip35(path,lengths[baseCircuit(decodeTrack(i))]));
  }
 }
}
