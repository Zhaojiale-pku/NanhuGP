#pragma once
// 诊断进程使用假的 XInput 端点，测试完整事件分发和马达停止，不触碰实际手柄。
struct FakePad32 {
 inline static WORD buttons=0,left=0,right=0;
 inline static bool connected=true;
 inline static int calls=0;
 static DWORD WINAPI read(DWORD slot,XINPUT_STATE* out){
  if(slot!=2||!connected)return ERROR_DEVICE_NOT_CONNECTED;
  *out={};out->Gamepad.wButtons=buttons;return ERROR_SUCCESS;
 }
 static DWORD WINAPI write(DWORD slot,XINPUT_VIBRATION* v){
  if(slot!=2)return ERROR_DEVICE_NOT_CONNECTED;
  calls++;left=v->wLeftMotorSpeed;right=v->wRightMotorSpeed;return ERROR_SUCCESS;
 }
 static void fire(WORD button){
  Bind31::racing=!lobby&&panel==Home&&(phase==Start||phase==Drive);
  Bind31::padNav=!Bind31::racing&&panel!=Showroom;
  buttons=button;fill_n(pressed,256,false);pad.update();controls();sendSound();
  Haptic32::update(.016f);
  buttons=0;fill_n(pressed,256,false);pad.update();
 }
 static void pointer(int x,int y){
  pointerX=x;pointerY=y;clicked=true;Bind31::padLast=false;
  fill_n(pressed,256,false);pointerControl();controls();fill_n(pressed,256,false);
  pointerX=pointerY=-100;
 }
};
void inputSuite(){
 using P=FakePad32;
 focus=true;pad={};pad.poll=P::read;pad.rumble=P::write;
 constexpr WORD A=XINPUT_GAMEPAD_A,B=XINPUT_GAMEPAD_B,UP=XINPUT_GAMEPAD_DPAD_UP,DOWN=XINPUT_GAMEPAD_DPAD_DOWN;
 constexpr WORD RG=XINPUT_GAMEPAD_DPAD_RIGHT,RB=XINPUT_GAMEPAD_RIGHT_SHOULDER,LB=XINPUT_GAMEPAD_LEFT_SHOULDER;
 constexpr WORD BACK=XINPUT_GAMEPAD_BACK,START=XINPUT_GAMEPAD_START;
 P::fire(BACK);check(help,"handbook");P::fire(B);check(lobby&&!help,"handbook close");
 P::fire(RB);check(Pit31::show(),"controller settings");
 P::fire(LB);check(Pit31::tab==3,"setting tab");P::fire(UP);P::fire(RG);
 check(Bind31::cfg.force==55,"rumble %");
 check(P::calls&&P::left>0&&P::right>0,"preview feedback");snap("vibration");
 P::fire(B);check(lobby&&!Pit31::show()&&P::left==0&&P::right==0,"leaving without rumble");
 P::fire(DOWN);P::fire(A);check(panel==Stories33,"controller stories");
 P::fire(RB);check(panel==Passages33,"controller journeys");
 P::fire(RB);check(panel==CupPage,"controller tour");
 P::fire(A);check(phase==Start&&inTour32,"tour start");
 if(parade23.on())P::fire(A);
 P::fire(START);check(phase==Pause,"pad pause");
 P::fire(B);check(phase==Start&&inTour32,"B should resume");
 P::fire(START);P::fire(UP);P::fire(A);check(panel==CupPage&&!inTour32,"select quit tour");
 P::fire(B);P::fire(UP);P::fire(A);check(!lobby&&panel==Home&&phase==Menu,"quick race screen");
 P::fire(DOWN);P::fire(A);check(panel==Garage33,"open list");P::fire(XINPUT_GAMEPAD_X);check(panel==Showroom,"open studio");
 P::fire(RG);P::fire(A);check(pick==gt(0)&&panel==Showroom,"switch car and camera");
 snap("pad-photo");P::fire(B);check(panel==Home,"leave studio");
 P::fire(UP);P::fire(A);check(phase==Start,"quick start");if(parade23.on())P::fire(A);
 pad.gas=1;
 for(int k=0;k<120*7;k++)Game32::tick();
 check(phase==Drive&&me.v>4,"driving");
 P::fire(RB);for(int i=0;i<10;i++)Game32::tick();
 P::fire(0);check(gasKit.hits>0&&(P::left||P::right),"nitro and feedback");
 P::connected=false;P::fire(0);check(!pad.live&&Bind31::padWaiting&&!P::left&&!P::right,"controller lost");
 Bind31::padWaiting=false;hit(VK_ESCAPE);check(phase==Pause,"pause by controller loss");
 Bind31::racing=false;hit('Q');check(phase==Menu,"return to garage");
 pad={};Bind31::clear();Bind31::padLast=false;
 P::pointer(171,86);check(lobby,"click home");
 P::pointer(303,830);check(Pit31::show(),"click options");
 P::pointer(122,271);check(Pit31::tab==1,"click video");
 P::pointer(1410,int(Pit31::pos(9))+15);check(!Bind31::cfg.gloves,"gloves off");
 P::pointer(1410,int(Pit31::pos(10))+15);check(Bind31::cfg.playlist==1,"music selector");
 snap("video");
 P::pointer(128,223);P::pointer(1422,int(Pit31::pos(11))+12);check(!speedLimit,"speed limit disabled");
 P::pointer(1422,int(Pit31::pos(12))+12);check(!allNitro,"nitro switch");P::pointer(1377,835);
 check(lobby&&!Pit31::show(),"save settings");
 Bind31::save();savePreferences();allNitro=speedLimit=true;Bind31::cfg={};
 Bind31::load();loadPreferences(true);check(!speedLimit&&!allNitro&&Bind31::cfg.playlist==1&&Bind31::cfg.force==55&&!Bind31::cfg.gloves,"reloaded preferences");
 P::pointer(201,Game32::homeLine(0)+26);check(phase==Menu&&!lobby,"mouse garage");
 P::pointer(683,825);check(panel==Courses,"mouse courses");
 P::pointer(651,194);P::pointer(238,Game32::listLine(4)+30);P::pointer(1424,824);
 check(panel==Home&&routeId==26,"mouse choose route");
 P::pointer(1441,828);check(phase==Start,"mouse start");
 if(parade23.on())P::pointer(770,431);
 P::pointer(720,391);check(phase==Pause,"mouse pause");
 P::pointer(300,Guide31::py(4)+23);check(phase==Menu,"mouse leave");
 hit(VK_ESCAPE);check(lobby,"return lobby");hit(VK_ESCAPE);check(Front31::question,"exit question");
 hit(VK_RETURN);check(!quit&&lobby&&!Front31::question,"cancel exit");
 P::pointer(485,824);snap("exit");
 P::pointer(923,528);check(quit,"exit confirmed");
 check(!saveIssue&&!Ink31::missing,"storage/characters");report<<"input verification OK, simulated XInput motor calls "<<P::calls<<endl;
}
