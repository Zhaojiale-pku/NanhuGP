// 在一次性子目录中建立冲突的两套老档案，调用成品的导入、读档与影车解码代码。
// 此程序没有创建图形窗口，不访问真实用户的 AppData。
#include "main.cpp"
#include "rally_pilot25.h"
#include <iostream>
namespace SaveTest33 {
namespace fs=std::filesystem;
void require(bool ok,string title){if(!ok)throw runtime_error(title);}
string read(const fs::path& p){
 string b;require(Storage31::readBytes(p,b,Storage31::maxBytes+16)==Storage31::Load::Ok,p.u8string());return b;
}
map<fs::path,string> fixtures;
void put(fs::path p,string data){
 require(!fs::exists(p)&&Storage31::replace(p,data,true),"fixture "+p.u8string());fixtures[p]=data;
}
string times(int t,int who){
 ostringstream f;
 auto block=[&](int v){for(int i=0;i<21;i++)f<<(i==who?v:0)<<" ";};
 f<<"GP11 21 ";block(t);f<<who<<" 0 1 0 1 0 1 2\n";
 block(804+t);block(t+2);f<<"\n";return f.str();
}
string lap(int duration){
 float t=duration;int n=duration*30;
 string b((char*)&t,4);
 for(int i=0;i<n;i++){
  Trace pt={2828.f*i/(n-1),.2f,0,0,0,0,0};
  b.append((char*)&pt,sizeof(pt));
 }
 int metadata[]={0x34304748,3,1,2122};b.append((char*)metadata,16);return b;
}
void seed(const fs::path& root,bool touring,bool older){
 auto p=root/"profile",bak=root/"history";
 put(p/"settings.txt",string("GP04 0 .7 .9 1 1 0 8 ")+(touring?"0":"16")+" 0 1 1 1 0 1 0 1 0 2 0 1 1 1 1 1\n");
 string prefs=string("P31 4 0 ")+(touring?"11":"15")+" 100 0 1 0 1 0 0 87 83 65 68 32 16 66 67 81 82";
 put(p/"prefs31.txt",prefs+(touring?" 0 2 75\n":"\n"));
 put(p/"tianshan25.cfg","TS28 0 0 1\n");
 if(older)for(string k:{"settings.txt","prefs31.txt","tianshan25.cfg"})
  fs::last_write_time(p/k,fs::file_time_type::clock::now()-chrono::hours(12));
 for(int m:{0,1}){
  auto board=fs::path("records")/(m?"limited":"unlimited");
  int t=(touring?40:50)+m,top=(touring?410:360)-m,driver=touring?0:16;
  put(p/board/"orbit-record.txt",times(t,driver));
  string header="at,track,car,style,peak\r\n";
  put(p/board/"speed-history.csv",header+"Jan,9,"+to_string(driver+1)+",1,"+to_string(top)+"\r\n");
  put(p/board/"map-records.txt","GP14\n9 "+to_string(top-1)+" "+to_string(t)+"\n");
  put(p/board/("orbit-lap-"+to_string(driver)+".bin"),lap(t));
  put(p/board/"tianshan25.txt","SS25A\n"+to_string(t+60)+" 25 55 89\n0 0 0 0\n0 0 0 0\n0\n");
  put(p/board/"tianshan26.txt",to_string(t+301)+" 85 155 239\n");
  if(touring){
   string j="T32 "+to_string(m)+" 2\n"+to_string(m+2)+" 1 2 39\n";
   for(int i=1;i<16;i++)j+="0 0 0 0\n";
   if(m){
    put(p/board/"journey32.txt","damaged");
    put(bak/board/"journey32.txt.bak",Storage31::backup(j,j));
   }else put(p/board/"journey32.txt",j);
   string s="RIDGE32B 0 0\n";
   for(int i=0;i<4;i++)s+="1 2 1 168 10 17 26 39\n";
   put(p/board/"rally32.txt",s+"PAINT32 2\n");
  }else{
   put(p/board/"series.txt","GP04 1 1 16 2 1\n2 1 0\n57 1 2 3 4 5 6\n0 1 0 0\n302 0 0\n");
   put(p/board/"chapter1.txt","PARALLEL 2 47.8\n");
  }
 }
}
// 走正式读写路径跑完一个 SS。模拟影车已提交但文字计时表未提交时退出。
void stage104(const fs::path& root){
 namespace R=Rally;
 auto start=[&](){
  Storage31::startAt(root,{});
  require(!Storage31::readOnly()&&!saveIssue&&Storage31::base==root,"rally profile");
 };
 start();
 speedLimit=true;R::machine102=2;R::series=false;R::slot=1;R::practice27=-1;R::tyre=1;
 R::layout(0);R::records();R::start();
 while(R::scene==R::Count)R::step({});
 for(int i=0;i<120*500&&R::scene==R::Live&&!R::wreck28.active;i++)R::step(R::pilot(.97f));
 require(R::newRecord&&R::best[0]>0&&!saveIssue&&!Storage31::backupIssue,"rally finish");
 const float best=R::best[0];float splits[3];copy_n(R::pbs[0],3,splits);
 auto file=R::recordFile(),clip=R::runFile();auto g=read(Storage31::readPath(clip));
 require(Storage31::plausible(clip,g),"rally metadata");
 Storage31::finish();start();R::records();R::readGhost();
 require(!R::ghost.empty()&&R::best[0]==best,"rally restart");
 Storage31::finish();
 for(auto folder:{L"profile",L"history",L"latest"}){
  auto key=wstring(folder)==L"profile"?file:file+".bak";
  fs::rename(root/folder/key,root/(wstring(folder)+L"-previous"));
 }
 start();R::records();R::readGhost();
 require(R::ghost.size()>100&&R::best[0]==best&&equal(splits,splits+3,R::pbs[0])&&!saveIssue,"recovered splits");
 speedLimit=false;R::records();R::readGhost();
 require(R::best[0]==0&&R::ghost.empty(),"rally separate caps");
 speedLimit=true;R::records();R::readGhost();
 require(R::best[0]==best&&!R::ghost.empty()&&g==read(Storage31::readPath(clip)),"round trip");
 cout<<"PASS SS01 "<<best<<" seconds / "<<R::ghost.size()<<" samples / 3 exact splits, restart and missing table"<<endl;
 Storage31::finish();
}
void testCase(const fs::path& here,bool newer){
 const auto home=here/(newer?L"test A":L"test B");
#ifdef NANHU_COMMUNITY
 const auto data=home/L"NanhuGP-Dev";
#else
 const auto data=home/L"Chijing";
#endif
 require(fs::create_directory(home)&&SetEnvironmentVariableW(L"LOCALAPPDATA",home.c_str()),"sandbox");
 seed(data/"personal",false,newer);seed(data/"retail",true,!newer);
 auto start=[&](bool force=false){
  Storage31::start(false,force);
  require(Storage31::base==data&&Storage31::active&&!Storage31::readOnly()&&!saveIssue,"storage init");
 };
 start();int total=Storage31::imported;require(total==31,"missing files "+to_string(total));
 Bind31::load();
 require(Bind31::cfg.dead==(newer?11:15)&&!Bind31::cfg.gloves&&Bind31::cfg.playlist==2&&Bind31::cfg.force==75,"preferences");
 Rally::loadOptions();require(Rally::machine102==int(!newer),"rally choice");
 routeId=newer?27:8;course=8;N=2828;
 loadPreferences(true);
 require(pick==(newer?gt(0):16)&&routeId==(newer?27:8)&&speedLimit&&redCampus,"selected driver and venue");
 for(int m:{0,1}){
  speedLimit=m;
  loadRouteRecords();cup.restore();
  require(cup.running&&cup.nocturne&&cup.model==16&&cup.completed==1&&cup.score(0)==10,"old cup");
  Tour32::progress.load(true);
  require(Tour32::progress.total()==m+2&&Tour32::progress.last==2,"tour recovery");
  auto lines=read(Storage31::readPath(recordPath29("speed-history.csv")));
  require(lines.find("Jan,9,17,1,")!=string::npos&&lines.find("Jan,43,22,1,")!=string::npos&&count(lines.begin(),lines.end(),'\n')==3,"merged speed log");
  for(bool sea:{false,true}){
   routeId=sea?27:8;int t=(sea?40:50)+m,who=sea?gt(0):16;
   require(routeRecords[routeId].peak==(sea?410:360)-m&&routeRecords[routeId].fastest==t,"map record");
   load();require(pick==who&&best[who]==t&&driftBest[who]==804+t&&rushBest[who]==t+2&&best[sea?16:gt(0)]==0,"vehicle record");
   ghost.clear();ghostTime=0;
   require(readTrace(1,who)&&ghostTime==t&&ghostCar==who&&clipWorld==2122&&tracePaint==3&&ghost.size()==size_t(t*30),"playback");
   ghostTime=0;require(!readTrace(1,sea?16:gt(0)),"ghost collision");
   Rally::machine102=int(!sea);Rally::records();
   require(Rally::best[0]==t+60&&Rally::best[3]==t+301&&Rally::passport32.points()==12,"rally isolation");
  }
 }
 auto fn=boardDirectory29(true)+"speed-history.csv";
 string changed=read(Storage31::readPath(fn))+"new,9,2,1,380\r\n";
 require(writeAtomic(fn,changed),"new progress");
 Storage31::finish();start();require(!Storage31::imported&&read(Storage31::readPath(fn))==changed,"restart");
 Storage31::finish();start(true);require(!Storage31::imported&&read(Storage31::readPath(fn))==changed,"no duplicates");
 for(auto& f:fixtures)require(read(f.first)==f.second,"original changed");
 Storage31::finish();fixtures.clear();
 cout<<"PASS newer "<<(newer?"tour":"personal")<<", imported "<<total<<" files, caps x2, cars, maps, ghost playback, cup, tour, rally, backup recovery, restart and source isolation"<<endl;
}
}
int main(){
 using namespace SaveTest33;
 try{
  auto base=fs::current_path(),dir=base/("test-save33-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64()));
  require(base.filename()==L".stage33"&&fs::canonical(base)==base&&fs::create_directory(dir),"only run from clean .stage33");
  fs::current_path(dir);testCase(dir,true);testCase(dir,false);stage104(dir/L"stage");return 0;
 }catch(exception& e){cerr<<"FAIL "<<e.what()<<endl;return 1;}
}
