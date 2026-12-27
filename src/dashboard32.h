#pragma once
#include "driftguide32.h"
void parade(){
 float u=RaceFilm::progress();bool finish=parade23.end;
 auto& e=map33(routeId);
 // 赛前最后一秒撤掉字幕和遮幅，将取景框交给实际驾驶镜头。
 float alpha=finish?1:1-RaceFilm::smooth((u-.801f)*5.9f);
 float y=450-rangeY,base=450+rangeY;
 float edgeY=77.f*alpha;
 if(alpha>.002f){
  box(800-rangeX,y,2*rangeX,max(0.f,edgeY-y),0x07090d,alpha);
  box(800-rangeX,900-edgeY,2*rangeX,max(0.f,base-900+edgeY),0x07090d,alpha);
  int kind=finish?mint:sun;
  box(72,36,28,4,kind,alpha);
  say(finish?"FINISH   /   REPLAY":"NANHU GP   /   STARTING GRID",115,27,18,paper,number,0,alpha,1.85f);
  say(Bind31::padLast?"A    跳过":"空格    跳过",1525,28,18,quiet,text,1,alpha);
  string caption=finish?string(carName[pick])+"     /     "+e.place:
   Tour32::active()?string("本站目标    ")+goal(entered,1):eventName[style]+string("     /     ")+modeCap();
  say(caption,75,849,18,quiet,text,0,alpha,.32f,840);
  say(finish?timer(RaceFilm::ago(0).time):string(carKind[pick])+"    /    "+carName[pick],1525,849,19,paper,text,1,alpha,.54f,591);
  box(75,823,1450,2,0x243341,alpha);
  box(75,823,1450*u,2,kind,alpha);
 }
 float begin=RaceFilm::smooth((u-.012f)*12);
 float caption=begin*alpha*alpha;
 if(!finish&&u<.265f){
  // 第一个近景只显示车型。切到正面后再揭示地图，留出画面中心。
  float a=begin*(1-RaceFilm::smooth((u-.215f)*20));
  grad(800-rangeX,595,rangeX*2,229,0x05090f,0,.68f*a,true);
  say("CAR  "+two(1+pick)+"   /   "+string(carKind[pick]),81,683,18,sun,text,0,a,1.26f);
  say(carName[pick],77,718,56,cloud,bold,0,a,.26f,680,.09f);
 }else if(caption>.002f){
  if(!finish)caption*=RaceFilm::smooth((u-.265f)*15);
  else if(u>.72f)caption*=1-RaceFilm::smooth((u-.72f)*12);
  grad(800-rangeX,555,rangeX*2,268,0x03070d,0,.82f*caption,true);
  float x=78+(Bind31::cfg.reduced?0.f:22*(1-caption));
  string cue=finish?(newBest?"个人新纪录":"冲线回放"):e.map;
  say(cue,x+3,665,19,finish?mint:sun,text,0,caption,1.6f);
  string title=finish?(style==0?"第 "+to_string(rankNow)+" 名":timer(lastLap)):string(e.place);
  say(title,x,708,61,cloud,bold,0,caption,.5f,733,.13f);
  say(finish?"最高时速":"单圈长度",1521,676,19,paper,text,1,caption);
  say(finish?to_string(speedKmh(me.peak))+" KM/H":fmt(N/1000.f,3)+" KM",1520,719,44,cloud,fast,1,caption);
 }
}
void playback(){
 grad(800-rangeX,450-rangeY,2*rangeX,rangeY-218,dark,.8,0,true);
 grad(800-rangeX,604,2*rangeX,rangeY-154,dark,0,.95,true);
 Front31::optionKey(64,52,196,Bind31::padLast?"B":"ESC","返回");
 say("影车回放",291,48,31);
 say(carName[historyRow],479,54,23,mint);
 say("C   视角 "+two(angle+1),1530,56,22,cloud,text,1);
 say(timer(elapsed),67,686,47,cloud,fast);say("/  "+timer(ghostTime),367,705,26,quiet,number);
 say(to_string(speedKmh(me.v))+" KM/H",1534,699,33,sun,number,1);
 float v=sat(elapsed/max(.01f,ghostTime));
 box(65,781,1470,5,edge);box(65,781,1470*v,5,mint);disk(65+1470*v,783,9,mint);
 say(pauseClip?"播放":"暂停",799,723,20,mint,text,.5);
 say("空格   播放与暂停        左右   跳转 5 秒        上下   调速        R   重播",65,826,20,quiet);
 say(fmt(pace[paceIndex],1)+"x",1532,825,24,cloud,number,1);
}
// 库存仍在转速表下方。这里的每一小段表示一包已点燃的氮气，长度为它自己的剩余时间。
void boostClocks35(float x,float y){
 constexpr int cyan=0x65e3ff;
 if(!Bind31::cfg.tips){
  if(me.turbo>0)say("助推带",x,y-33,18,cyan);
  return;
 }
 auto row=[&](float top,bool nitro,float left,int hue){
  box(x,top,1530-x,32,dark,.84f,5);
  box(x,top,4,32,hue,1,3);
  string name=nitro?"氮气  x"+to_string(gasKit.links):"助推带";
  say(name,x+14,top+7,17,cloud,text,0,1,0,71);
  float begin=x+93,end=1461;
  int n=nitro?Nitrous::capacity:1;
  float w=(end-begin+4)/n;
  for(int i=0;i<n;i++){
   float f=nitro?(i<gasKit.links?gasKit.clocks[i]/Nitrous::duration:0):left/padDuration35();
   box(begin+w*i,top+12,w-4,8,quiet,.27f,2);
   if(f>0)box(begin+w*i,top+12,(w-4)*sat(f),8,hue,1,2);
  }
  say(fmt(max(.1f,roundf(left*10.f)*.1f),1)+" S",1519,top+7,17,hue,number,1,1,0,50);
 };
 if(gasKit.links)row(y-44,true,gasKit.left,jetHue[gasKit.links]);
 if(me.turbo>0)row(y-82,false,me.turbo,cyan);
}
void speedometer(){
 bool cabin=cam==3&&isGT(pick)&&!backwards();float x=cabin?1319:1196,y=cabin?697:673;
 grad(x-140,y-50,800+rangeX-x+140,rangeY+500-y,dark,0,.77f);
 int km=speedKmh(me.v),edgeHue=gasKit.links?jetHue[gasKit.links]:me.padForce>.05f?0x65e3ff:mint;
 int tone=km==0?quiet:gasKit.full()?sun:cloud;
 float h=cabin?65:95;
 say(to_string(km),1424,y,h,tone,fast,1,1,0,cabin?180:249);
 box(1462,y+8,62,47,gear?cloud:hot,1,9);
 say(gear?to_string(gear):"R",1498,y+18,26,dark,fast,.5);
 say("KM/H",1529,y+64,19,cloud,number,1,1,1.65f);
 float barStart=cabin?1273:1199;
 float l=(1530-barStart)/28;
 for(int i=0;i<28;i++)box(barStart+l*i,797,l-2,8,i<rev*28?(i<22?cloud:hot):edge,.94f,3.f);
 for(int j=0;j<5;j++){
  float width=(1530-barStart)/5-6,v=sat(boost-j);
  box(barStart+j*(width+6),818,width,15,dark,.89f,4);
  box(barStart+j*(width+6),818,width,15,quiet,.25f,4);
  if(v>0)box(barStart+j*(width+6),818,width*v,15,v>=1?edgeHue:quiet,1,4);
 }
 say("NITRO    "+to_string(gasKit.count())+" / 5",barStart,845,15,cloud,number,0,1,1.3f);
 string fuel=!Bind31::cfg.tips&&gasKit.links?to_string(gasKit.links)+" 包喷射":allNitro?"全喷":"叠加";
 say(fuel,1526,843,17,edgeHue,text,1);
 boostClocks35(barStart,y);
}
void edgeFX(){
 if(phase!=Drive||Bind31::cfg.reduced)return;
 float hit=sat(wall*3.2f),hotJet=sat(me.jetZoom*1.2f);
 float scale=sat((abs(me.v)-44)*.009f)+.63f*hotJet;
 if(hit>0||hotJet>.02f){
  int k=hit>.15f?0xff4716:gasKit.links?jetHue[gasKit.links]:ice;
  float a=max(.23f*hit,.29f*hotJet);
  grad(800-rangeX,450-rangeY,154,rangeY*2,k,a,0);
  grad(800+rangeX-154,450-rangeY,154,rangeY*2,k,0,a);
 }
 if(scale<.1f)return;
 glBegin(GL_TRIANGLES);
 for(int j=0;j<39;j++){
  float a=j*2.399963f,w=fmodf(clockT*(1.26f+.12f*(j%4))+j*.78311f,1.f);
  float px=rangeX*cosf(a),py=rangeY*sinf(a),m=.785f+w*.57f;
  float d=max(abs(px)/rangeX,abs(py)/rangeY);px/=d;py/=d;
  color(ice,.23f*sat(scale)*sinf(w*PI));glVertex2f(800+px*m,405+py*m);
  color(ice,0);float tail=m+.055f+.13f*scale;
  glVertex2f(800+px*tail+py*.003f,405+py*tail-px*.003f);
  glVertex2f(800+px*tail-py*.003f,405+py*tail+px*.003f);
 }
 glEnd();
}
void gauges(){
 const auto &e=map33(routeId);
 edgeFX();
 grad(800-rangeX,450-rangeY,rangeX*2,rangeY-224,dark,.64f,0,true);
 grad(800-rangeX,624,rangeX*2,rangeY-174,dark,.01f,.56f,true);
 bool cabin=cam==3&&isGT(pick)&&!backwards();
 if(!cabin){
  box(62,45,305,93,dark,.74f,13);box(62,45,5,93,hot,1,13);
  if(style==0){
   say("名次",94,60,16,quiet);say(to_string(rankNow),93,85,41,cloud,fast);
   say("/ 6",142,102,21,quiet,number);
   box(207,66,1,52,edge,.77f);
   say("圈数",247,60,16,quiet);say(to_string(lap),244,85,41,cloud,fast);
   say("/ "+to_string(laps),293,102,21,quiet,number);
  }else{
   say(eventName[style],97,61,19,quiet);
   if(style==3)say(to_string(int(driftPoints))+" PTS",94,90,32,sun,fast);
   else if(style==4)say("GATE   "+to_string(min(stage,4))+" / 4",94,90,30,sun,number);
   else say(e.place,94,92,27,cloud);
  }
  box(1185,45,331,93,dark,.75f,13);
  say(style==4?"剩余时间":"当前圈速",1221,61,17,quiet);
  say(timer(style==4?remaining:max(0.f,elapsed-lastLine)),1488,85,36,style==4&&remaining<8?rose:cloud,number,1,1,.4f);
  routeArt(routeId,75,585,232,202,true);
  say(modeCap()+"     /     "+(assist?"辅助开":"辅助关"),76,830,16,cloud);
 }else{
  box(58,49,562,49,dark,.82f,5);
  say(style==0?"第 "+to_string(rankNow)+" 名    /    "+to_string(lap)+" 圈":style==3?to_string(int(driftPoints))+" 分":eventName[style],80,62,20,paper);
  say(timer(style==4?remaining:elapsed-lastLine),590,60,24,cloud,number,1);
 }
 float targetY=cabin?106.f:146.f;
 Ghost32::circuitCard(cabin?58.f:62.f,targetY,carName[ghostCar]);
 if(Tour32::active())say("目标     "+goal(entered,1),78,targetY+84,17,paper);
 speedometer();
 if(phase==Start){
  int n=clamp(1+int(countdown),1,3);
  // 发车灯保持在驾驶员视野中，读秒与油门窗口固定在画面上方。
  bool launch=countdown<=.42f;
  float x=613.f,y=49.f;
  box(x,y,374,92,dark,.83f,11);
  say(to_string(n),x+46,y+16,56,launch?mint:cloud,fast,.5f);
  box(x+88,y+17,1,57,edge,.91f);
  for(int i=0;i<5;i++)box(x+110+i*49,y+23,41,7,countdown<=(4-i)*.65f+.42f?(launch?mint:hot):edge,1,3);
  say(launch?primed?"保持油门":"现在给油":"末格亮起时踩油门",x+229,y+45,18,launch?mint:cloud,text,.5);
  return;
 }
 string hint;int tone=cloud;
 if(style==3)judge();
 else if(air>.07f){hint="腾空   "+to_string(int(jumpDist))+" M";tone=mint;}
 else if(wall>.2f){hint="擦碰护栏";tone=rose;}
 else if(gasKit.links>1&&gasKit.pulse>0){hint=gasKit.full()?"五倍爆发":"叠加喷射  x"+to_string(gasKit.links);tone=jetHue[gasKit.links];}
 else if(perfectStart&&elapsed<1.56f){hint="完美起步";tone=sun;}
 else if(style==4&&sectionFlash>0){hint="通过龙门   "+two(stage);tone=mint;}
 else if(ringBonus&&bonusTime>.16f){hint="穿环奖励";tone=sun;}
 else if(gasKit.received>.22f){hint="氮气   + 1";tone=mint;}
 if(!hint.empty()){
  box(675,124,250,54,dark,.80f,7);say(hint,801,139,23,tone,text,.5,1,0,220);

 }
 if(mixed29){box(613,43,383,48,dark,.88f,6);say("极速档位已更换    /    本场不计榜",803,57,18,sun,text,.5);}
 if(noteTime>0){
  string note=message=="t40"?"驾驶辅助已开":message=="t41"?"驾驶辅助已关":message=="t42"?"音乐开启":message=="t43"?"音乐暂停":message=="t44"?"已静音":message=="t79"?"声音开启":message=="guideOn"?"走线开启":message=="guideOff"?"走线关闭":message=="filmOn"?"电影效果开启":message=="filmOff"?"电影效果关闭":message=="wetOn"?"倒影开启":message=="wetOff"?"倒影关闭":message=="ghostOn"?"影车开启":message=="ghostOff"?"影车关闭":message=="t65"?"返回赛道":message=="turnWait"?"暂时无法掉头":message=="showOn"?"灯光演出开启":message=="showOff"?"灯光演出关闭":"";
  if(!note.empty()){box(634,701,332,46,dark,.84,5);say(note,801,714,19,cloud,text,.5);}
 }
 if(saveIssue)Front31::status();
}
void results(){
 auto &e=map33(routeId);
 wash(dark,.87f);
 grad(800-rangeX,450-rangeY,rangeX*2,rangeY*2,0x1d3a58,.57f,0,true);
 pageTop(Tour32::active()?e.name:failed?"时间耗尽":newBest?"个人新纪录":"冲线成绩",modeCap()+"     /     "+e.map);
 float fastest=0;for(float t:lapLog)if(t>0&&(!fastest||t<fastest))fastest=t;
 say(string(eventName[style])+"    /    "+carName[pick],86,196,26,quiet);
 if(style==0){
  say(two(rankNow),79,269,107,sun,fast);say("/ 06",288,326,43,cloud,number);
 }else if(style==3){
  say(to_string(int(driftPoints))+" PTS",77,286,80,sun,fast,0,1,0,554);
 }else say(timer(elapsed),80,281,77,failed?rose:mint,fast);
 auto stat=[](string n,string v,int k,int i){
  int y=440+i*74;box(85,y-17,573,1,edge,.9);
  say(n,88,y+4,21,quiet);say(v,646,y,29,k,number,1);
 };
 stat("最高时速",to_string(speedKmh(me.peak))+" KM/H",sun,0);
 stat("总用时",timer(elapsed),cloud,1);
 stat("最快单圈",fastest?timer(fastest):"—",cloud,2);
 stat(style==3?"最高连击":style==4?"剩余时间":"最快圈均速",style==3?"x "+to_string(topCombo):style==4?timer(remaining):fastest?fmt(3.6f*N/fastest,1)+" KM/H":"—",mint,3);
 if(Tour32::active()){
  say(failed?"未抵达":won?"本站完成":"未达到目标",793,199,35,won?cloud:rose);
  stars(won,1376,221,32);
  for(int i=0;i<3;i++){
   int y=288+i*61;box(797,y-8,712,1,edge);
   stars(3-i,819,y+24,20);say(goal(entered,3-i),941,y+9,22,cloud);
   say(won>=3-i?"达成":"未达成",1497,y+12,18,won>=3-i?mint:quiet,text,1);
  }
  say(won?"路书背面":"再试一次",795,500,20,sun);
  storyLine(!won&&style==3?driftHint():won?string(e.letter):string(e.story),795,542,712,24,cloud,regular);
  int total=progress.total();
  say("巡回星数    "+to_string(total)+" / 48",796,673,21,paper);
  if(progress.coloursOpen()>priorPaints)say("新车漆    "+string(colours[progress.coloursOpen()-1]),1504,672,21,mint,text,1);
  else if(total>before)say("+ "+to_string(total-before)+"  星",1504,672,21,mint,text,1);
 }else if(style==0){
  say("完赛顺序",792,194,30);
  int order[6]={0,1,2,3,4,5};sort(order,order+6,[](int a,int b){
   if(grid[a].finished&&grid[b].finished)return grid[a].finished<grid[b].finished;
   if(grid[a].finished||grid[b].finished)return bool(grid[a].finished);
   return grid[a].s>grid[b].s;
  });
  for(int i=0;i<num;i++){
   auto& q=grid[order[i]];bool mine=order[i]==0;
   int y=279+i*70;box(783,y,723,62,mine?cloud:edge,mine?1:.22f,8);
   int k=mine?dark:cloud;
   say(two(i+1),808,y+19,22,k,number);
   say(carName[q.id],919,y+19,22,k);
   if(mine)say("你",1188,y+21,20,0xb93612);
   say(q.finished?timer(q.finished):"比赛中",1472,y+18,23,k,number,1);
  }
 }else{
  say("本圈数据",800,200,31);
  auto line=[](string tag,string value,int i){
   float y=294+i*83;
   box(799,y+50,696,1,edge);say(tag,802,y,22,quiet);say(value,1483,y-2,27,cloud,number,1);
  };
  line("赛道",e.place,0);
  if(style==3){
   line("精准入弯",to_string(Slide32::perfect)+" / "+to_string(Slide32::zones.size()),1);
   line("单段最高",to_string(Slide32::bestChain)+" PTS",2);
   line("擦碰断连",to_string(Slide32::breaks),3);
  }else{
   line("穿环次数",to_string(rings),1);line("加速带",to_string(padHits),2);
   line("氮气消耗",to_string(gasKit.hits)+" 包",3);
  }
  line("个人最好",style==3?score(style,driftBest[pick]):style==4?score(style,rushBest[pick]):ownTrace?timer(personalTime101):"—",4);
 }
 box(75,774,1452,1.4f,edge);
 say(mixed29?"本场混用极速档位，成绩不入榜。":saveIssue?Storage31::statusText():newBest?"刷新个人纪录":"成绩已记录",82,821,20,mixed29||saveIssue?rose:quiet);
 if(Tour32::active()){
  actButton(709,800,250,won?"下一站":"再试一次",exitRow==0,hot,"-");
  actButton(984,800,250,won?"重跑本站":"重看目标",exitRow==1,hot,"-");
  actButton(1259,800,247,"返回巡回",exitRow==2,hot,"-");
 }else{
  actButton(981,800,247,championship?(cup.running&&!mixed29?"下一站":"联赛积分"):"再来一场",exitRow==0,hot,"-");
  actButton(1259,800,247,championship?"返回联赛":"返回车库",exitRow==2,hot,"-");
 }
}
