// 独立 CPU 验收程序。共用真实比赛、计时和轨迹回放，仅在指定的一次性目录注入故障。
#define CHECK_REAL_STORAGE104
#include "ghost101_test.cpp"
namespace Check104 {
using Check101::need;
namespace S=Storage31;
namespace fs=std::filesystem;
fs::path root,mainHome,alt;
void open(){
 S::startAt(mainHome,alt);
 need(S::active&&!S::readOnly()&&S::base==mainHome&&!saveIssue&&!S::backupIssue,"profile unavailable");
 need(!S::index.count("records"),"directory in profile file index");
}
string raw(const fs::path& p){
 string b;need(S::readBytes(p,b,S::maxBytes+16)==S::Load::Ok,"read "+p.u8string());return b;
}
void setFixture(const fs::path& p,const string& data){
 need(fs::canonical(p.parent_path()).u8string().find(root.u8string()+"/")==0||
      fs::canonical(p.parent_path()).u8string().find(root.u8string()+"\\")==0,"outside test root");
 need(S::replace(p,data),"fixture");
}
void faults(){
 open();Check101::choose(16,true);
 auto clip=ghostName(0,16),scores=saveName(),mapKey=recordPath29("map-records.txt");
 const auto dir=S::profileDir();
 const auto good=raw(dir/clip),txt=raw(dir/scores),mapData=raw(dir/mapKey);
 const float time=best[16];
 need(time==ghostTime&&time>0,"preflight");
 S::finish();
 setFixture(dir/clip,good.substr(0,11));
 setFixture(dir/scores,"");setFixture(dir/mapKey,"GP14\n");
 open();Check101::readBack(true);
 need(S::recovered==3&&raw(dir/clip)==good&&raw(dir/scores)==txt&&raw(dir/mapKey)==mapData&&
      raw(mainHome/L"damaged"/clip)==good.substr(0,11)&&!saveIssue,"torn recover");
 cout<<"PASS newest ghost, empty personal record, truncated map, quarantine"<<endl;
 const string older=Check101::data(rallyBase101);
 need(older!=good&&S::plausible(clip,older),"older");
 S::finish();
 // 崩溃点一，下一次的历史文件已落盘，未写新的最新副本。
 setFixture(mainHome/L"history"/(clip+".bak"),S::backup(older,good));
 open();need(raw(S::readPath(clip))==good,"before snapshot");S::finish();
 // 崩溃点二，影车最新副本落盘，主文件仍是前一代。
 setFixture(dir/clip,older);setFixture(mainHome/L"history"/(clip+".bak"),S::backup(good,older));
 open();need(raw(S::readPath(clip))==good&&S::recovered==1,"after snapshot");S::finish();
 // 崩溃点三，影车已完成但还没有计时表。
 fs::path stash=root/L"prior";fs::create_directory(stash);
 for(auto section:{L"profile",L"history",L"latest"}){
  auto key=wstring(section)==L"profile"?scores:scores+".bak";
  fs::rename(mainHome/section/key,stash/section);
 }
 open();Check101::choose(16,true);need(ghostTime==time&&best[16]==time&&routeRecords[8].fastest==time,"time from ghost");
 save();need(!saveIssue&&!S::readPath(scores).empty(),"persist recovered time");S::finish();
 cout<<"PASS loss before or after snapshot, reconstruct absent timing table"<<endl;
 // 当前副本、校验档分别损坏，以及两份当前数据同时损坏时的上一代。
 setFixture(mainHome/L"latest"/(clip+".bak"),"cut");
 open();need(raw(S::readPath(clip))==good&&raw(S::latest(clip))==S::backup(good,good),"repair newest");S::finish();
 setFixture(mainHome/L"history"/(clip+".bak"),"cut");
 open();need(raw(S::readPath(clip))==good&&raw(S::history(clip))==S::backup(good,good),"repair history");S::finish();
 setFixture(mainHome/L"history"/(clip+".bak"),S::backup(good,older));
 setFixture(dir/clip,"cut again");setFixture(mainHome/L"latest"/(clip+".bak"),"cut again");
 open();need(raw(S::readPath(clip))==older&&S::recovered==1,"previous generation");
 need(writeAtomic(clip,good),"restore fixture");
 Check101::readBack(false);Check101::readBack(true);S::finish();
 cout<<"PASS isolated corruption, previous revision, other cap unaffected"<<endl;
 HANDLE h=CreateFileW((mainHome/L".writer").c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 need(h!=INVALID_HANDLE_VALUE,"locked");
 S::startAt(mainHome,alt);
 need(S::readOnly()&&S::block==S::Block::Busy&&!S::alternate&&!fs::exists(alt)&&
      !writeAtomic(clip,"x")&&raw(dir/clip)==good,"contended");S::finish();CloseHandle(h);
 open();need(raw(S::readPath(clip))==good,"unlocked");S::finish();
 auto other=root/L"partial";fs::create_directory(other);setFixture(other/L"personal","old folder issue");
 S::startAt(other,alt);need(!S::readOnly()&&S::importIssue&&!saveIssue&&writeAtomic(clip,good),"unrelated migration");
 S::finish();cout<<"PASS real lock contention, orphan lock, optional import failure"<<endl;
 // 禁止向源写入时，只从可读目录接续。恢复原路径后仍使用同一档案。
 fs::rename(mainHome/L"latest"/L"records"/L"limited",stash/L"latest-limited");
 setFixture(mainHome/L"latest"/L"records"/L"limited","unusable");
 S::startAt(mainHome,alt);need(!S::readOnly()&&S::alternate&&S::base==alt&&!saveIssue,"fallback");
 Check101::readBack(true);Check101::readBack(false);S::finish();
 fs::rename(mainHome/L"latest"/L"records"/L"limited",stash/L"obstruction");
 fs::rename(stash/L"latest-limited",mainHome/L"latest"/L"records"/L"limited");
 S::startAt(mainHome,alt);need(S::alternate&&S::base==alt&&raw(S::readPath(clip))==good,"pinned");
 S::finish();cout<<"PASS unwritable leaf, copied existing data, pinned after access restored"<<endl;
}
}
int main(int n,char** v){
 using namespace Check104;
 if(n!=3||!fs::is_directory(".stage33")||fs::canonical(".stage33")!=fs::current_path()/L".stage33")return 2;
 string token=v[2],action=v[1];
 if(token.size()<4||token.size()>20||token.find_first_not_of("0123456789")!=string::npos)return 3;
 root=fs::canonical(".stage33")/("save104-"+token);
 try{
  if(action=="write")need(fs::create_directory(root),"fresh root");
  need(fs::canonical(root)==root&&S::Import33::folderOK(root),"test directory");
  mainHome=root/L"Chijing";alt=root/L"spare";
  test=false;testHistory=true;
  if(action=="fault"){readRoute(8);faults();return 0;}
  if(action!="write"&&action!="read")return 4;
  open();Check101::run(action=="write");need(!saveIssue&&!S::backupIssue,"commit");
  S::finish();cout<<"PASS "<<action<<" through production storage"<<endl;
 }catch(const exception& e){cerr<<"FAIL "<<e.what()<<endl;return 1;}
}
