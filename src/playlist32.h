#pragma once
// 只对随游戏提供的成品立体声录音做音量匹配及交叉淡化。
namespace Playlist32 {
vector<short> title,summit;
void load(){
 title=readFile<short>("tide32.pcm");summit=readFile<short>("summit32.pcm");
 if(title.size()!=4214637*2||summit.size()!=5284062*2)throw runtime_error("playlist32");
}
struct Fade {
 size_t cursor[3]={};
 float gain[3]={};
 void sample(int id,bool enabled,bool pause,float &l,float &r){
  const vector<short>* tracks[]={&title,&signalMusic,&summit};
  constexpr float scale[]={1,.452f,1};
  l=r=0;
  for(int i=0;i<3;i++){
   float target=enabled&&id==i?1.f:0.f;
   if(gain[i]==target&&target==0)continue;
   auto& pcm=*tracks[i];if(pcm.empty())continue;
   // 急切换时从当前电平平滑转向目标值。静音后保留上次播放位置。
   gain[i]+=clamp(target-gain[i],-1.f/(44100*.59f),1.f/(44100*.85f));
   gain[i]=sat(gain[i]);
   float w=gain[i]*gain[i]*(3.f-2.f*gain[i])*scale[i]/32768.f;
   l+=pcm[cursor[i]]*w;r+=pcm[cursor[i]+1]*w;
   if(!pause){cursor[i]+=2;if(cursor[i]>=pcm.size())cursor[i]=0;}
  }
 }
};
}
