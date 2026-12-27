#include <xinput.h>
// 动态检测手柄。扳机保持模拟量，摇杆使用渐进曲线。
struct Pad {
 using Poll=DWORD(WINAPI*)(DWORD,XINPUT_STATE*);
 Poll poll=nullptr;
 using Rumble=DWORD(WINAPI*)(DWORD,XINPUT_VIBRATION*);
 Rumble rumble=nullptr;
 WORD down=0;
 bool live=false;
 int slot31=-1,axis31=0;ULONGLONG next31=0;
 float gas=0,brake=0,turn=0;
 void setup(){
  for(auto dll:{"xinput1_4.dll","xinput9_1_0.dll","xinput1_3.dll"}){
   auto lib=LoadLibraryExA(dll,NULL,LOAD_LIBRARY_SEARCH_SYSTEM32);if(!lib)continue;
   poll=(Poll)GetProcAddress(lib,"XInputGetState");if(poll){rumble=(Rumble)GetProcAddress(lib,"XInputSetState");break;}
  }
 }
 void update(){
  static ULONGLONG next=0;
  if(!poll||GetTickCount64()<next)return;
  XINPUT_STATE s={};
  if(slot31<0&&focus)for(int i=0;i<4;i++)if(poll(i,&s)==ERROR_SUCCESS){slot31=i;break;}
  if(!focus||slot31<0||poll(slot31,&s)!=ERROR_SUCCESS){
   if(focus&&live&&Bind31::racing)Bind31::padWaiting=true;
   live=false;slot31=-1;axis31=0;gas=brake=turn=0;down=0;next=GetTickCount64()+400;return;
  }
  auto &g=s.Gamepad;live=true;
  float v=g.sThumbLX/32768.f;float dz=Bind31::cfg.dead*.01f;float k=sat((abs(v)-dz)/(1-dz));
  turn=copysignf(sat(k*(.64f+.36f*k*k)*(.01f*Bind31::cfg.sense)),v);
  gas=sat((g.bRightTrigger-12)/243.f);brake=sat((g.bLeftTrigger-12)/243.f);
  WORD edge=g.wButtons&~down;down=g.wButtons;
  if(edge||abs(v)>.52f||gas>.2f||brake>.2f)Bind31::padLast=true;
  if(Bind31::padNav){
   int x=g.sThumbLX,y=g.sThumbLY;
   int dir=max(abs(x),abs(y))<19400?0:abs(x)>abs(y)?(x>0?VK_RIGHT:VK_LEFT):(y>0?VK_UP:VK_DOWN);
   if(dir&&(dir!=axis31||GetTickCount64()>=next31)){
    pressed[dir]=true;next31=GetTickCount64()+(dir==axis31?148:405);
   }
   axis31=dir;
  }else axis31=0;
  auto mapButton=[&](WORD btn,int vk){if(edge&btn)pressed[vk]=true;};
  mapButton(XINPUT_GAMEPAD_DPAD_LEFT,VK_LEFT);mapButton(XINPUT_GAMEPAD_DPAD_RIGHT,VK_RIGHT);
  mapButton(XINPUT_GAMEPAD_DPAD_UP,VK_UP);mapButton(XINPUT_GAMEPAD_DPAD_DOWN,VK_DOWN);
  mapButton(XINPUT_GAMEPAD_LEFT_SHOULDER,'L');mapButton(XINPUT_GAMEPAD_RIGHT_SHOULDER,'O');
  mapButton(XINPUT_GAMEPAD_START,VK_ESCAPE);mapButton(XINPUT_GAMEPAD_BACK,VK_TAB);
  mapButton(XINPUT_GAMEPAD_A,VK_RETURN);mapButton(XINPUT_GAMEPAD_Y,'C');mapButton(XINPUT_GAMEPAD_B,'Q');
  mapButton(XINPUT_GAMEPAD_LEFT_THUMB,'T');mapButton(XINPUT_GAMEPAD_X,'X');mapButton(XINPUT_GAMEPAD_RIGHT_THUMB,'R');
 }
 bool held(WORD k)const{return (down&k)!=0;}
} pad;
