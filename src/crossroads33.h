#pragma once
// 剧集、行迹、车队、联赛共同使用游戏内字体和逻辑坐标。按键与鼠标共用选择状态。
void storyMenu33(bool journeys){
 vignette();
 grad(800-rangeX,450-rangeY,rangeX*2,rangeY-217,0x050a11,.68f,0,true);
 grad(800-rangeX,352,rangeX*2,rangeY+98,0x050a11,0,.98f,true);
 grad(620,394,rangeX+180,355,0x040a12,0,.83f,true);
 storyTop();
 int count=journeys?8:5,active=journeys?ride:story33;
 int tone=journeys?mint:sun;
 say(journeys?"时代与载具":"章节与任务",86,160,18,quiet);
 for(int i=0;i<count;i++){
  float y=chapterLine33(journeys,i),h=journeys?61:88;
  bool sel=i==active,hover=over(65,y,550,h);
  int k=sel?dark:cloud;
  if(sel||hover){box(74,y,530,h,sel?cloud:edge,sel?1:.55,9);if(sel)box(58,y,8,h,tone,1,10);}
  else box(79,y+h+2,514,1,quiet,.28);
  say(two(i+1),100,y+h*.5f-9,18,sel?0xb34419:quiet,number);
  say(journeys?rideTitle33[i]:storyTitle33[i],161,y+h*.5f-14,26,k,text,0,1,.25,244);
  say(journeys?transit33[i]:dispatch33[i],566,y+h*.5f-10,18,sel?edge:quiet,text,1,1,0,145);
 }
 int x=700;
 string tag=journeys?string(ridePlace33[active])+"     /     "+transit33[active]:episode33[active];
 say(tag,x,503,20,tone,text,0,1,.55f,761);
 say(journeys?rideTitle33[active]:storyTitle33[active],x-5,548,60,cloud,bold,0,1,1,810,.10f);
 storyLine(journeys?rideLine33[active]:synopsis33[active],x,657,767,24,paper,regular);
 float t=journeys?tale.best[active]:active<4?stage22.best[active]:0;
 if(t>0)say("最佳用时    "+timer(t),1506,170,19,mint,text,1);
 footer(journeys?"开始行程":"进入章节",journeys?"左右    切换篇章          上下    选择行程":"左右    切换篇章          上下    选择故事");
}
void catalogue33(){
 pageTop("选择赛车","GARAGE     /     "+to_string(models));
 for(int c=0;c<3;c++){
  float x=74+c*493;
  say(c==0?"01    /    公路经典":c==1?"02    /    性能传奇":"03    /    GT 与高原拉力",x+7,159,18,quiet);
  for(int r=0;r<garageRows101;r++){
   int i=r+c*garageRows101;if(i>=models)break;float y=carLine33(r);bool sel=i==carCursor33;
   if(sel||over(x,y,460,49))box(x,y,460,48,sel?cloud:edge,sel?1:.44f,7);
   else box(x+6,y+49,445,1,edge,.52f);
   if(pick==i)box(x-5,y+4,5,40,hot);
   say(two(i+1),x+19,y+16,17,sel?0xbc3914:quiet,number);
   say(carName[i],x+60,y+12,22,sel?dark:cloud,text,0,1,.10f,176);
   if(isGT(i)||isRallyRoad(i))say(isGT(i)?"GT":"RALLY",x+315,y+17,15,sel?edge:mint,number,1);
   say(to_string(int(cars[i].top*3.6f+.5f))+" KM/H",x+436,y+16,16,sel?dark:quiet,number,1,1,.7);
  }
 }
 footer("选用赛车","");
 say(carKind[carCursor33]+string("     /     ")+carTip[carCursor33],320,821,18,quiet,regular,0,1,.2,624);
 Front31::optionKey(976,818,188,Bind31::padLast?"X":"I","展厅");
}
void leagueMenu33(){
 static const char* leagues[]={"南湖挑战","飞跃大师","夜幕之下","极速天梯","白驹过隙"};
 int z=currentCup33(),model=cup.running?cup.model:pick;
 pageTop("三站联赛","CUP     /     "+modeCap());
 say(cup.running?"当前赛季":"选择赛历",82,157,18,mint);
 for(int i=0;i<5;i++){
  int y=202+79*i;bool sel=z==i;
  if(sel||(!cup.running&&over(73,y,536,72)))box(73,y,532,70,sel?cloud:edge,sel?1:.54,8);
  else box(83,y+73,506,1,edge,.61);
  say(two(i+1),98,y+25,19,sel?0xb04515:quiet,number);
  say(leagues[i],176,y+20,25,sel?dark:cloud);
  say(cup.running&&sel?"进行中":i==0?"CLASSIC":i==1?"JUMP":i==2?"NIGHT":i==3?"SPEED":"CAMPUS",568,y+26,16,sel?dark:quiet,text,1);
 }
 if(!cup.running){
  box(75,614,529,61,night,.95,8);
  stepArrow(104,644,-1,14,mint);stepArrow(574,644,1,14,mint);
  say(carName[model],332,631,24,cloud,text,.5f,1,0,400);
  box(75,683,529,62,edge,.42,8);say("对手",104,703,20,quiet);
  say(levelName[difficulty],566,700,23,mint,text,1);
 }else{
  say(string(carName[model])+"    /    "+levelName[cup.level],86,612,23,cloud);
  actButton(81,669,514,cupReset?"再次确认放弃本季":"放弃本季",cupReset,rose,"R");
 }
 bool finished=!cup.running&&cup.completed==3;
 say(finished?"上季成绩":"本季赛程",679,164,24,mint);
 for(int i=0;i<3;i++){
  float y=221+i*81;int courseId=leagueMaps33[z][i];
  box(666,y,844,72,i==cup.completed?edge:night,.7f,5);
  say(two(i+1),684,y+25,18,sun,number);
  say(cup.running||!finished?map33(courseId).place:"分站 "+to_string(i+1),741,y+19,26,cloud);
  if(i<cup.completed){
   say(timer(cup.times[i]),1040,y+23,20,quiet,number);
   say(to_string(speedKmh(cup.peaks[i]))+" KM/H",1298,y+23,18,paper,number,1);
   say("第 "+to_string(cup.place[i][0])+" 名",1475,y+22,22,mint,text,1);
  }else say(to_string(roundLaps[i])+" 圈",1473,y+22,21,paper,text,1);
 }
 auto order=cup.order();int rank=find(order.begin(),order.end(),0)-order.begin()+1;
 say(cup.completed?"累计 "+to_string(cup.score(0))+" 分     /     第 "+to_string(rank)+" 名":"前三名分别获得 10、7、5 分",680,495,28,cloud);
 say("同分时，最近一站名次优先。冠军可解锁流金车漆。",683,565,19,quiet);
 for(int i=0;i<3;i++){
  float x=682+280*i;
  box(x,632,244,1,quiet,.5);
  say(i==0?"冠军":i==1?"亚军":"季军",x,678,21,i==0?sun:quiet);
  say(to_string(cup.trophies[i]),x+202,663,47,cloud,number,1);
 }
 footer(cup.running?"继续联赛":"开始联赛",cup.running?"积分自动保存。中途退出后，可从当前分站重新出发。":"上下    选择赛历       左右    选择车辆       Z / X    切换难度");
}
