// 采样点放在碰撞和限速处理之后，使用与 HUD 相同的绝对速度，单位为 m/s。
int speedKmh(float v){return int(roundf(abs(v)*3.6f));}
void trackPeak(){
 for(int i=0;i<num;i++){
  Driver &d=grid[i];d.peak=max(d.peak,abs(d.v));
 }
}
// 每一场单独保留，重开和自由练习不写入。测试程序只允许写隔离的测试目录。
bool testHistory=false;
void logResult(){
 if(mixed29||style==2||archivePlay||recordDemo||(test&&!testHistory))return;
 string path=recordPath29("speed-history.csv");
 // 独立暂存新内容，避免断电在 CSV 尾部留下半条比赛。旧数据不能读取时禁止覆盖。
 string previous;auto original=Storage31::readPath(path);
 if(!original.empty()&&Storage31::readBytes(original,previous)==Storage31::Load::Failed){Storage31::fail("history read",path);return;}
 ostringstream file;
 if(previous.empty())file<<"\xef\xbb\xbf日期时间,赛道编号,车辆编号,模式,联赛站次,结果,名次,用时秒,最高时速(km/h)\r\n";
 const char* events[]={"竞速","计时","练习","漂移","闯关"};
 SYSTEMTIME t;GetLocalTime(&t);
 char date[40];snprintf(date,sizeof date,"%04d-%02d-%02d %02d:%02d:%02d",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond);
 file<<date<<","<<persisted(routeId)+1<<","<<me.id+1<<","<<(championship?"联赛":events[style])<<",";
 if(championship)file<<cup.completed+1;
 file<<","<<(failed?"超时":"完赛")<<",";
 if(num>1)file<<rankNow;
 file<<","<<round(elapsed*1000)/1000.<<","<<speedKmh(me.peak)<<"\r\n";
 if(!previous.empty()&&previous.back()!='\n')previous+="\r\n";
 previous+=file.str();writeAtomic(path,previous);
}
