#pragma once
// 菜单按键与驾驶按键分开。抬键沿用按下时的映射，暂停和切换窗口均不会粘键。
namespace Bind31 {
constexpr array<int,10> defaults={'W','S','A','D',VK_SPACE,VK_SHIFT,'B','C','Q','R'};
struct Config{
 int aa=4,limit=0,dead=14,sense=100,fov=0;
 bool sync=true,reduced=false,tips=true,skip=false,overlay=false;
 array<int,10> map=defaults;
 bool gloves=true;
 int playlist=0;
 int force=50;
} cfg;
float previewEnd=0;
int configuredAA=4,observedAA=0;
bool racing=false,padNav=false,padLast=false,padWaiting=false;
int capture=-1,caught=0,origin[256]={};
bool enabledKey(int v){
 return (v>='A'&&v<='Z')||(v>='0'&&v<='9')||(v>=VK_NUMPAD0&&v<=VK_NUMPAD9)
  ||v==VK_CONTROL||v==VK_SPACE||v==VK_SHIFT||v==VK_OEM_COMMA||v==VK_OEM_PERIOD||v==VK_OEM_2||v==VK_OEM_1;
}
string caption(int code){
 if(code>=VK_NUMPAD0&&code<=VK_NUMPAD9)return "NUM "+to_string(code-VK_NUMPAD0);
 if(code>='A'&&code<='Z'||code>='0'&&code<='9')return string(1,char(code));
 if(code==VK_SHIFT)return "SHIFT";if(code==VK_CONTROL)return "CTRL";if(code==VK_SPACE)return "SPACE";
 if(code==VK_OEM_COMMA)return ",";if(code==VK_OEM_PERIOD)return ".";if(code==VK_OEM_2)return "/";if(code==VK_OEM_1)return ";";
 return "?";
}
void clear(){
 fill_n(origin,256,0);fill_n(keys,256,false);fill_n(pressed,256,false);jetEdges=0;
}
int mapKey(int raw){
 if(!racing)return raw;
 for(unsigned i=0;i<defaults.size();i++)if(raw==cfg.map[i])return defaults[i];
 // 方向键始终可用。被移走的原键位不会再触发驾驶操作。
 if(find(defaults.begin(),defaults.end(),raw)!=defaults.end())return 0;
 if(raw==VK_CONTROL&&cfg.map[5]!=VK_SHIFT)return 0;
 return raw;
}
void down(int raw,bool repeat){
 if(raw<=0||raw>=256||origin[raw]||repeat)return;
 padLast=false;
 if(capture>=0){caught=raw;return;}
 int v=mapKey(raw);if(!v)return;
 origin[raw]=v;
 if(!keys[v]){pressed[v]=true;if(v==VK_SHIFT||v==VK_CONTROL)jetEdges++;}
 keys[v]=true;
}
void up(int raw){
 if(raw<=0||raw>=256)return;
 int v=origin[raw];origin[raw]=0;
 if(v>0&&find(begin(origin),end(origin),v)==end(origin))keys[v]=false;
}
void load(){
 ifstream f(Storage31::readPath(userFile("prefs31.txt")));Config c;string tag;
 if(!(f>>tag>>c.aa>>c.limit>>c.dead>>c.sense>>c.fov>>c.sync>>c.reduced>>c.tips>>c.skip>>c.overlay)||tag!="P31")return;
 if((c.aa!=0&&c.aa!=2&&c.aa!=4)||c.limit<0||c.limit>6||c.dead<0||c.dead>35||
    c.sense<50||c.sense>150||c.fov<-8||c.fov>14)return;
 for(int &k:c.map)if(!(f>>k)||!enabledKey(k))return;
 for(int k:c.map)if(count(c.map.begin(),c.map.end(),k)!=1)return;
 if(retail31){
  int hands=1,play=0,rumble=50;
  if(f>>hands>>play>>rumble){c.gloves=hands!=0;c.playlist=clamp(play,0,3);c.force=clamp(rumble,0,100);}
 }
 cfg=c;
}
void save(){
 auto &c=cfg;ostringstream out;
 out<<"P31 "<<c.aa<<" "<<c.limit<<" "<<c.dead<<" "<<c.sense<<" "<<c.fov<<" "<<c.sync<<" "<<c.reduced<<" "<<c.tips<<" "<<c.skip<<" "<<c.overlay;
 for(int k:c.map)out<<" "<<k;
 if(retail31)out<<" "<<c.gloves<<" "<<c.playlist<<" "<<c.force;
 out<<"\n";writeAtomic(userFile("prefs31.txt"),out.str());
}
using SwapInterval=BOOL(WINAPI*)(int);
SwapInterval swap=nullptr;
void applySync(){if(swap)swap(test?0:cfg.sync?1:0);}
constexpr int caps[]={0,30,60,90,120,144,165};
float motion(){return cfg.reduced?.10f:1.f;}
double averageMs=0;
using cl=chrono::steady_clock;
void pace(cl::time_point start,bool menu){
 int cap=caps[cfg.limit];if(menu&&(!cap||cap>90))cap=90;
 if(cap>0){
  auto target=start+chrono::microseconds(1000000/cap);
  auto left=chrono::duration_cast<chrono::microseconds>(target-cl::now()).count();
  if(left>1250)this_thread::sleep_for(chrono::microseconds(left-800));
  while(cl::now()<target)SwitchToThread();
 }
 double elapsedMs=chrono::duration<double,milli>(cl::now()-start).count();
 averageMs=averageMs==0?elapsedMs:averageMs*.94+elapsedMs*.06;
}
}
