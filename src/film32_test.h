#pragma once
// 可选的无声实机预览。像素直接送到诊断工具的管道，不把未压缩帧堆在磁盘上。
struct FrameStream103{
 bool video;int sampleTick=0,samples=0;
 vector<unsigned char> pixels;
 explicit FrameStream103(bool active):video(active){
  if(!active)return;
  check(W==1600&&H==900&&GetFileType(GetStdHandle(STD_OUTPUT_HANDLE))==FILE_TYPE_PIPE,"video requires 1600x900 pipe");
  pixels.resize(size_t(W)*H*3);
 }
 void roll(){
  if(!video||sampleTick++%4)return;
  draw();glPixelStorei(GL_PACK_ALIGNMENT,1);
  glReadPixels(0,0,W,H,GL_RGB,GL_UNSIGNED_BYTE,pixels.data());
  check(glGetError()==GL_NO_ERROR,"video GL");
  DWORD bytes=0;
  check(WriteFile(GetStdHandle(STD_OUTPUT_HANDLE),pixels.data(),DWORD(pixels.size()),&bytes,nullptr)&&bytes==pixels.size(),"video frame");
  samples++;
 }
};
// 从主菜单选车到结算。按正常物理时钟前进，镜头只按时间采样，不传送赛车。
void filmTest101(bool video=false){
 using namespace Game32;
 testHistory=true;cleanInput();
 FrameStream103 stream(video);auto roll=[&](){stream.roll();};auto& samples=stream.samples;
 check(lobby&&choice==0&&pick==ferrari458,"initial garage");
 auto shot=[](string name){snap("take-"+name);check(!Ink31::missing,"glyph "+name+" "+to_string(Ink31::missing));};
 hit(VK_RETURN);hit(VK_F2);
 for(int i=ferrari458;i<worksBase102;i++)hit(VK_DOWN);
 shot("list");hit(VK_RETURN);check(pick==worksBase102&&me.id==pick,"EVO VI selection");
 shot("garage");hit('I');hit('2');shot("evo");hit(VK_ESCAPE);
 auto run=[&](string label,bool photos){
  bool active=!Bind31::cfg.skip;
  cleanInput();hit(VK_SPACE);check(phase==Start&&parade23.on()==active,"intro state");
  auto capture=[&](string name,float u){
   float keep=elapsed,s=me.s,v=me.v,top=me.peak,old=countdown;
   while(parade23.on()&&RaceFilm::progress()<u){roll();clockT+=dt;Game32::tick();}
   check(parade23.on(),"movie progress");
   if(photos)shot(label+name);else draw();
   check(elapsed==keep&&me.s==s&&me.v==v&&me.peak==top&&countdown==old,"display changed race");
   check(isfinite(eye.x+eye.y+eye.z+view.x+view.y+view.z)&&view.len()>.99f,"camera state");
  };
  if(active){
   capture("-rim",.17f);capture("-front",.435f);capture("-line",.705f);capture("-hold",.94f);
   if(video||label=="sky")while(parade23.on()){roll();clockT+=dt;Game32::tick();}else hit(VK_SPACE);
   check(!parade23.on()&&elapsed==0&&phase==Start&&countdown>3.34f,"no false start");
  }
  bool live=false,signal=false;
  for(int t=0;t<120*310&&phase!=Finish;t++){
   // 起步、加速和冲线片段均来自同一场比赛。省略中间路程以压缩预览时长。
   if(video&&((phase==Start&&countdown<=1.22f)||(phase==Drive&&(elapsed<5.65f||me.s>laps*N-148))))roll();
   drive(2,t);clockT+=dt;Game32::tick();
   if(photos&&phase==Start&&countdown<.62f&&!signal){shot(label+"-ready");signal=true;}
   if(photos&&phase==Drive&&!live&&elapsed>2.8f){shot(label+"-live");live=true;}
  }
  cleanInput();check(phase==Finish&&parade23.on()==active,"outro state");
  if(active){
   check(RaceFilm::frames>40&&RaceFilm::cuts[0]>RaceFilm::cuts[1]&&RaceFilm::cuts[1]>RaceFilm::cuts[2]&&RaceFilm::cuts[2]>.01f,"real race frames");
   float s=-1e6f;
   for(int i=0;i<=100;i++){
    float age=RaceFilm::frameAge(i*.01f);auto& frame=RaceFilm::ago(int(max(0.f,age)));
    check(frame.cars[0].s>=s-.001f,"finish moves forward");s=frame.cars[0].s;
   }
   check(abs(me.s-s)<.001f,"crossing position");
   report<<"replay "<<label<<" finish "<<elapsed<<" s, "<<speedKmh(me.peak)<<" km/h, "<<RaceFilm::frames<<" samples, cuts ";
   for(auto age:RaceFilm::cuts)report<<age<<" ";report<<endl;
   capture("-rear",.194f);capture("-pass",.581f);capture("-finish",.788f);capture("-stripe",.959f);
   if(video||label=="sky")while(parade23.on()){roll();clockT+=dt;Game32::tick();}else hit(VK_RETURN);
   check(!parade23.on()&&phase==Finish,"finish end");
  }else check(!RaceFilm::frames,"skip buffer");
  if(photos)shot(label+"-result");
  if(video)report<<"video segment "<<label<<" through frame "<<samples<<endl;
  hit(VK_ESCAPE);check(phase==Menu&&!lobby&&panel==Home,"return to garage");
 };
 speedLimit=true;difficulty=1;style=0;applyClimate(2,0,1);garageEnter();run("sky",true);
 hit(VK_F2);hit(VK_DOWN);hit(VK_RETURN);check(me.id==worksBase102+1,"WRC97 selection");
 changeTrack(26);applyClimate(5,0,1);style=1;garageEnter();run("lights",true);
 hit(VK_RIGHT);check(pick==worksBase102+2,"S1 E2 selection");changeTrack(27);applyClimate(4,2,3);style=1;garageEnter();
 run("coast",true);
 hit(VK_RIGHT);check(pick==worksBase102+3,"Delta HF");changeTrack(14);applyClimate(2,0,2);style=1;garageEnter();run("delta",true);
 if(nanhuS8==rallyEnd102){hit(VK_RIGHT);check(pick==nanhuS8,"daily S8");}
 hit(VK_RIGHT);check(!pick,"garage wrap");
 hit(VK_F2);for(int i=0;i<16;i++)hit(VK_DOWN);hit(VK_RETURN);check(pick==16,"Mazda 787B");
 changeTrack(6);applyClimate(3,0,2);style=1;garageEnter();run("rotor",true);
 if(video){
  // 从竞技车库返回主页。用同一个安装目录进入拉力，展示选车、发车及完整连续的一段临崖驾驶。
  hit(VK_ESCAPE);check(lobby,"back to homepage");hit(VK_F6);check(Rally::active&&Rally::scene==Rally::Card,"rally");
  hit(VK_F2);
  for(int j:{2,3,5,4}){
   hit('1'+j);check(Rally::preview102==j,"rally bay");
   for(int n=0;n<152;n++){roll();clockT+=dt;}
   if(j!=4)hit(VK_DOWN);
  }
  hit(VK_RETURN);check(Rally::machine102==4,"S1 on gravel");
  for(int n=0;n<3;n++)hit(VK_RIGHT);
  hit('3');check(Rally::ss==3&&Rally::practice27==2,"cliff road");
  for(int n=0;n<166;n++){roll();clockT+=dt;}
  hit(VK_RETURN);check(Rally::scene==Rally::Count,"rally grid");
  for(int n=0;n<1200&&Rally::scene==Rally::Count;n++){roll();clockT+=dt;Rally::step({});}
  check(Rally::scene==Rally::Live,"rally start");
  for(int n=0;n<1776&&Rally::scene==Rally::Live&&!Rally::wreck28.active;n++){
   roll();clockT+=dt;Rally::step(Rally::pilot(.97f));
   if(n==1090||n==1626)shot("cliff-"+to_string(n));
  }
  check(Rally::elapsed>=10&&!Rally::wreck28.active&&!Ink31::missing,"rally preview");
  report<<"rally film seconds "<<Rally::elapsed<<", station "<<Rally::a.s<<endl;
  check(samples>1200,"short film");report<<"video101 OK / "<<samples<<" frames"<<endl;return;
 }
 hit('O');hit(VK_TAB);for(int i=0;i<6;i++)hit(VK_DOWN);
 check(panel==Options&&Pit31::tab==1&&option==6,"display page");hit(VK_RIGHT);shot("options");
 check(Bind31::cfg.skip,"toggle off");Bind31::save();Bind31::cfg.skip=false;Bind31::load();
 check(Bind31::cfg.skip,"toggle persisted");hit(VK_ESCAPE);
 run("disabled",false);
 check(!saveIssue,"save");report<<"film101 OK / intro, finish, skips, disabled, reload"<<endl;
}
