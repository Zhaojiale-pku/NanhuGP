#pragma once
// 只给 3 号漂移赛制提供评分反馈，不参与转向。简化镜头模式也能读懂数字和箭头。
void judge(){
 namespace S=Slide32;
 auto z=S::current();
 float v=max(me.v,0.f),d=z?z->start-me.s:10000;
 bool throttle=gear&&me.v>4,close=z&&d<max(94.f,v*2.05f);
 bool now=z&&d<=S::window(*z,v)&&d>=-9.f;
 bool tight=z&&z->peak>.034f;
 bool stop=tight&&d>14.f&&v>max(39.f,sqrtf(112.f/max(.001f,z->peak))+5);
 bool side=z&&z->side<0;
 int tone=sun;
 string label,minor;
 if(S::status==S::Drop){
  tone=rose;label="擦碰断连";minor="- "+to_string(int(S::lost))+" PTS";
 }else if(S::status==S::Entry||S::status==S::Linked){
  label=S::status==S::Entry?"精准入弯":"连弯切换";tone=mint;minor="+ "+to_string(145*combo)+" PTS";
 }else if(S::status==S::Early){label="起漂过早";minor="下次晚一点按手刹";}
 else if(S::status==S::Late){label="起漂略晚";minor="青色标线处起漂";}
 else if(S::status==S::Miss){label="未形成侧滑";minor="给油并向弯内转向";}
 else if(S::status==S::Cashed){label="连段入账";minor="+ "+to_string(int(S::bank))+" PTS";tone=mint;}
 if(Bind31::cfg.tips&&throttle&&close&&(now||label.empty()||(d>8&&d<v*.72f&&S::status!=S::Drop))){
  tone=now?mint:stop?rose:d<0?cloud:sun;
  label=side?"左弯":"右弯";
  if(now)label+="    起漂";
  else if(d<0)label+="    "+to_string(int(min(90.f,S::angle)+.5f))+"°";
  else label+="    "+to_string(max(1,int(ceilf(d))))+" M";
  minor=now?(Guide31::binding(4,Bind31::padLast)+"    "+(side?"向左转":"向右转")):stop?"直线刹车":d<0?"稳住油门":"准备入弯";
 }
 if(!label.empty()){
  box(632,53,336,91,dark,.84f,8);box(633,53,5,91,tone,.98f,3);
  say(label,801,68,25,tone,text,.5f,1,.3f,301);
  say(minor,801,108,17,paper,text,.5f,1,.2f,292);
 }
 if(chain>1){
  int y=cam==3?133:202;
  box(77,y,272,68,dark,.84f,8);
  say(to_string(int(chain)),110,y+14,33,sun,fast);
  say("x"+to_string(combo),320,y+15,29,mint,fast,1);
  box(83,y+62,260,4,edge,1,1);
  box(83,y+62,260*sat(linkTime/1.52f),4,linkTime<.45f?sun:mint,1,1);
 }
}
string driftHint(){
 if(Slide32::breaks)return "擦碰丢了 "+to_string(Slide32::breaks)+" 段连击。先把车摆正，再给氮气。";
 if(Slide32::early>Slide32::late)return "这圈有 "+to_string(Slide32::early)+" 次起漂偏早。等车头压到青色横线，再点手刹。";
 if(Slide32::perfect==0)return "在青色标线处朝弯内转向，轻点手刹并保持油门，出弯回正。";
 return "这圈有 "+to_string(Slide32::perfect)+" 次精准入弯。连弯时在计分条走完前反打方向，接住下一段。";
}
