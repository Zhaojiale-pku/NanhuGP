#pragma once
#ifdef CHIJING_DIAGNOSTICS
#include "bench32.h"
#endif
#ifndef CHIJING_DIAGNOSTICS
// 只激活同一路径的正式程序。其他进程持锁时不越过互斥锁另开一份存档。
struct ResumeWindow110 {const wchar_t* module;HWND match;};
inline BOOL CALLBACK findNanhu110(HWND w,LPARAM value){
 wchar_t name[64]{};
 if(!GetClassNameW(w,name,int(size(name)))||wcscmp(name,L"NanhuGP"))return TRUE;
 auto& lookup=*reinterpret_cast<ResumeWindow110*>(value);
 DWORD id=0;GetWindowThreadProcessId(w,&id);
 if(!id||id==GetCurrentProcessId())return TRUE;
 HANDLE process=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,id);
 if(!process)return TRUE;
 wchar_t owner[32768]{};DWORD n=DWORD(size(owner));
 bool same=QueryFullProcessImageNameW(process,0,owner,&n)&&!_wcsicmp(owner,lookup.module);
 CloseHandle(process);
 if(!same)return TRUE;
 lookup.match=w;
 return FALSE;
}
inline bool resumeNanhu104(const wchar_t* module){
 // 开发客户端与正式客户端使用同一窗口类，首个同名窗口可能属于另一份安装。
 ResumeWindow110 query{module,nullptr};
 EnumWindows(findNanhu110,reinterpret_cast<LPARAM>(&query));
 if(!query.match||!IsWindow(query.match))return false;
 if(IsIconic(query.match))ShowWindowAsync(query.match,SW_RESTORE);
 SetForegroundWindow(query.match);return true;
}
#endif
int WINAPI WinMain(HINSTANCE,HINSTANCE,LPSTR cmd,int){
 using namespace std;
 wchar_t module[32768]{};GetModuleFileNameW(nullptr,module,32768);
 filesystem::path exe=filesystem::path(module).parent_path();
 int result=0;thread audio;
 try{
#ifdef CHIJING_DIAGNOSTICS
  test=true;
  filesystem::current_path(exe);
  sandbox29="client32-"+to_string(GetCurrentProcessId())+"-";
  Storage31::start(true,false);filesystem::create_directories(exe/L"src");
  filesystem::current_path(exe.parent_path());
#else
  // 正式构建只从游戏根目录的 data 读资源，候选程序在隔离构建目录内做最后验证。
  if(exe.filename()==L".stage33"&&!filesystem::is_directory(exe/L"data"))exe=exe.parent_path();
  filesystem::current_path(exe);
  if(string(cmd)=="--check-data"){test=true;Guard31::init();Guard31::verifyAll();return 0;}
  for(int tries=0;;tries++){
   Storage31::start(false,string(cmd)=="--import-legacy");
   if(Storage31::block!=Storage31::Block::Busy||string(cmd)=="--check-saves")break;
   if(resumeNanhu104(module))return 0;
   if(tries==20)break;
   Sleep(100);
  }
  Legacy34::scan(exe);
  if(string(cmd)=="--check-saves"){
   for(auto& item:Storage31::index)Storage31::readPath(item.first);
   report<<"profile check: "<<Storage31::index.size()<<" indexed / "<<Storage31::recovered<<" restored"<<endl;
   int rc=saveIssue||Storage31::readOnly()?2:Storage31::backupIssue||Storage31::importIssue?3:0;
   Storage31::finish();return rc;
  }
#endif
  Guard31::init();
  if(Guard31::assets.empty())Guard31::invalid("manifest31.txt","缺少游戏资源清单");
  bool cold=test||!Storage31::hasSettings();
  if(!test)Bind31::load();
  window();Ink31::init();
  if(!test)Ink31::startup(.13f,"正在预热画面");
  prepare();
  if(!test)Ink31::startup(.37f,"正在准备车队");
  loadArt();loadFleet();loadSalutes();
  Stunt::freighter.init();
  signs=tex(0,4096,2944,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,readFile<char>("signs.bin").data(),true);
  Guard31::anisotropy(8.f);glActiveTexture(GL_TEXTURE0);
  speedLimit=true;assist=true;difficulty=1;pick=ferrari458;style=0;paint=0;applyClimate(4,0,1);
  if(!test)Ink31::startup(.63f,"正在准备赛道");
  int starting=8;
  if(!cold){
   ifstream f(Storage31::readPath("settings.txt"));string v;int index;double t;
   if(f>>v&&v=="GP04"){
    for(int i=0;i<6;i++)f>>t;
    if(f>>index&&index>=0&&index<slotCount){
     int id=decodeTrack(index);
     if(id>=0&&id<trackCount)starting=id;
    }
   }
  }
  switchWorld(starting);
  if(!test){
   Ink31::startup(.91f,"读取车手档案");
   loadPreferences(true);reloadBoards29(false);keepsake24.load();tale.loadBest();Rally::loadOptions();
  }
  garageEnter();Game32::enter();
  report<<"data loaded, ready"<<endl;
#ifdef CHIJING_DIAGNOSTICS
  Bench32::run(exe,cmd);
#else
  pad.setup();audio=thread(engine);nativeLoop32();
  if(sortie||eraPage)home21();
  if(archivePlay||chapter)garageEnter();
  Game32::restore();save();savePreferences();Bind31::save();
#endif
 }catch(exception&e){
  result=1;report<<e.what()<<endl;
  if(!test)Guard31::showError(hwnd,e);
 }
 Haptic32::off();playing=false;if(audio.joinable())audio.join();Storage31::finish();return result;
}
