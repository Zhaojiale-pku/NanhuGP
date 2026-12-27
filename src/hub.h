constexpr int cyan=0x81e0f7,gold=0xffce62,slate=0x192537;
int medal[]={gold,0xc0d8ef,0xdc9465};
void plate(float x,float y,float w,float h,int k=ink,float a=.94f){rect(x,y,w,h,k,a,7);}
void keyButton(string title,float x,float y,float w,bool active=false){
 plate(x,y,w,54,active?lime:slate,active?1:.96);label(title,x+w/2+4,y+16,21,active?ink:white,.5);
}
void boardBadge29(float x,float y){
 plate(x,y,184,35,slate,.97);
 rect(x,y+6,3,23,speedLimit?gold:cyan);
 label("opt11",x+14,y+9,18,muted);
 label(speedLimit?"capped":"openSpeed",x+170,y+7,21,speedLimit?gold:cyan,1);
}
void panelBase(string title,string subtitle){
 rect(-1800,-1000,5300,3100,ink,.61);
 rect(108,64,1384,772,ink,.974);rect(108,64,1384,4,lime);
 badge(166,113,34,lime);label(title,239,105,50);
 label(subtitle,1432,125,18,muted,1);
 boardBadge29(708,114);
 rect(164,188,1272,1,muted,.32);
}
void cupIcon(float x,float y,float s,int c){
 glBegin(GL_TRIANGLES);
 color(c);glVertex2f(x-s*.6f,y);glVertex2f(x+s*.6f,y);glVertex2f(x,y+s*1.04f);
 glEnd();
 for(float d:{-1.f,1.f}){
  color(c);glBegin(GL_LINE_STRIP);
  for(int i=0;i<=18;i++){float t=PI*(i/18.f);glVertex2f(x+d*s*(.43f+.27f*sin(t)),y+s*(.36f-.28f*cos(t)));}glEnd();
 }
 rect(x-.067f*s,y+.62f*s,.134f*s,.53f*s,c);
 rect(x-.38f*s,y+1.096f*s,.76f*s,.12f*s,c);
}
void trophies(float x,float y){
 for(int j=0;j<3;j++){
  cupIcon(x+j*101,y+1,22,medal[j]);
  digits(to_string(cup.trophies[j]),x+26+j*101,y,25,white);
 }
}
void cupPage(){
 bool special=cup.running?cup.extreme:course>=2;
 bool school=cup.running?cup.campus:course>=9;
 bool fast=cup.running?cup.highSpeed:course>=6&&course<9;
 bool night=cup.running?cup.nocturne:course==5;
 panelBase(school?"schoolCup":fast?"fastSeason":night?"nightCup":special?"flightCup":"season","seasonEn");
 int model=cup.running?cup.model:pick;
 label("legs",166,230,26);
 label(id("diff",cup.running?cup.level:difficulty),1423,226,23,lime,1);
 label(id("name",model),1320,222,30,white,1);
 for(int i=0;i<3;i++){
  int x=164+i*430;bool done=cup.running&&cup.completed>i;
  bool next=(cup.running?cup.completed:0)==i;
  plate(x,293,399,225,next?0x253846:slate);
  rect(x+6,293,399,5,next?lime:0x405367);
  digits("0"+to_string(1+i),x+27,321,57,next?lime:white,0,8);
  label((fast||school)?id("hour",clockSlot):id("weather",night?3:i),x+369,332,21,cyan,1);
  label(id(school?"schoolRound":fast?"extreme":night?"moon":special?"fancy":"round",i),x+29,416,29,white);
  if(done){
   if(cup.peaks[i]>0)peakStat(cup.peaks[i],x+30,382,x+248,20);
    label("saved",x+31,469,20,lime);digits(timer(cup.times[i]),x+359,466,24,white,1);
   digits(to_string(cup.place[i][0])+"/6",x+365,381,22,lime,1);
  }else{
   digits(to_string(roundLaps[i]),x+30,467,26);
   label("lapUnit",x+58,473,18,muted);
   digits(school?(i==0?"1.753":i==1?"1.581":"1.980"):fast?(i==0?"4.166":i==1?"2.832":"2.828"):night?(i==2?"1.820":i?"2.532":"1.036"):special?(i==2?"2.163":i?"2.532":"2.685"):i==1?"1.036":"2.685",x+305,467,22,muted,1);
   label("km",x+317,474,14,muted);
  }
 }
 label("ptsGuide",166,559,21,muted);
 label("cupTip",166,612,21,lime);
 trophies(1144,566);
 if(cup.running){
  label("scores",166,669,19,muted);
  int x=323;for(int n:cup.order()){
   label(id("pilot",n),x,667,20,n?white:lime);digits(to_string(cup.score(n)),x+89,665,22,n?white:lime);x+=179;
  }
 }
 rect(165,724,1269,1,muted,.29);
 label("out",166,760,22,muted);
 label(cup.running?(cupReset?"sure":"abandon"):"cupSelect",425,760,22,cupReset?orange:white);
 keyButton(cup.running?"cupCont":"cupStart",1120,742,305,true);
}
void podium(){
 panelBase(cup.running?"legResults":"cupResults","seasonEn");
 auto order=cup.order();
 int r=cup.completed-1;
 peakStat(cup.peaks[r],609,112,957,34);
 label(id(cup.campus?"schoolRound":cup.highSpeed?"extreme":cup.nocturne?"moon":cup.extreme?"fancy":"round",r),167,225,27,lime);label("cupTime",551,232,19,muted);digits(timer(cup.times[r]),673,221,30);
 int columns[]={521,659,788};
 for(int j=0;j<3;j++)label(id("col",j),columns[j],301,17,muted,.5);
 label("field",240,301,17,muted);label("pointsHead",918,301,17,muted,1);
 for(int j=0;j<6;j++){
  float y=340+j*60;int i=order[j],c=i==0?lime:white;
  rect(164,y,794,54,i==0?0x304136:slate,i==0?.91f:.68f);
  digits(to_string(j+1),189,y+12,27,j<3?medal[j]:muted);
  label(id("pilot",i),239,y+16,21,c);
  label(id("name",(i+cup.model)%models),310,y+19,16,muted);
  for(int k=0;k<3;k++){
   if(k<=r)digits(to_string(cup.place[k][i]),columns[k],y+16,22,c,.5);
   else label("dash",columns[k],y+23,8,muted,.5);
  }
  digits(to_string(cup.score(i)),910,y+12,28,c,1);
 }
 label("colPeak",239,706,18,muted);label("speed",335,710,13,muted);
 for(int k=0;k<3;k++){
  if(cup.peaks[k]>0&&k<=r)digits(to_string(speedKmh(cup.peaks[k])),columns[k],703,22,k==r?lime:white,.5);
  else label("dash",columns[k],711,8,muted,.5);
 }
 rect(997,220,437,474,slate,.69);
 label(cup.running?"status":order[0]==0?"cupWin":"podium",1213,260,31,lime,.5);
 for(int j=0;j<3;j++){
  float x=1212+(j==1?-131:j==2?131:0),y=465+(j==1?58:j==2?95:0);
  rect(x-61,y,122,646-y,medal[j],.83);rect(x-61,y,122,5,white,.62);
  label(id("pilot",order[j]),x,y-42,25,order[j]?white:lime,.5);
  cupIcon(x,y-112,39,medal[j]);digits(to_string(j+1),x,y+20,48,ink,.5);
 }
 label(!cup.running&&order[0]==0?"award":cup.running?"continued":"total",1214,659,18,lime,.5);
 label("backToHub",167,759,24,muted);
 label("placeHead",541,763,19,muted);digits(to_string(rankNow)+"/6",631,751,32,lime);
 keyButton(cup.running?"cupNext":"cupDone",1101,742,319,true);
}
void historyPage(){
 panelBase("history","histTop");
 label(id("track",course),166,222,30,lime);
 trophies(1144,226);
 label("carTitle",188,307,19,muted);
 for(int j=0;j<4;j++)label(id("event",j),576+239*j,304,20,j==historyColumn?lime:muted,.5);
 int start=historyRow/4*4;
 digits(to_string(start/4+1)+"/"+to_string((models+3)/4),593,222,25,cyan);
 label("lastPage",558,228,17,muted,1);label("nextPage",659,228,17,muted);
 for(int i=start;i<min(models,start+4);i++){
  float y=349+72*(i-start);rect(164,y,1271,66,i==historyRow?0x263945:slate,.85);
  label(id("name",i),188,y+21,23,i==historyRow?lime:white);
  for(int j=0;j<4;j++){
   auto &r=book[i];float x=576+j*239;bool selected=i==historyRow&&j==historyColumn;
   if(selected){plate(x-109,y,219,65,lime);if(r.trace[j]>0){color(ink);glBegin(GL_TRIANGLES);glVertex2f(x-93,y+24);glVertex2f(x-93,y+41);glVertex2f(x-80,y+32);glEnd();}}
   if(r.pb[j]>0)digits(j==2?to_string(int(r.pb[j])):timer(r.pb[j]),x,y+19,26,selected?ink:white,.5);
   else label("dash",x,y+29,8,selected?ink:muted,.5);
  }
 }
 auto &r=book[historyRow];float t=r.trace[historyColumn];
 label(t?"replayTime":r.pb[historyColumn]?"oldScore":"missing",168,673,20,cyan);
 if(t)digits(timer(t),308,667,25);
 label("archiveKeys",1425,675,20,muted,1);
 rect(165,722,1268,1,muted,.3);
 label("out",168,762,22,muted);keyButton("watch",1105,741,319,t>0);
}
void replayBar(){
 fade(-2000,-40,5600,210,ink,.95,0,true);fade(-2000,668,5600,292,ink,0,.9,true);
 badge(60,52,27,lime);label("playHead",125,47,35);label(id("name",pick),320,54,24);
 label(id("angle",angle),1542,55,22,white,1);
 if(pauseClip){plate(658,320,284,76);label(elapsed>=ghostTime?"ended":"stopped",800,341,34,lime,.5);}
 digits(timer(elapsed),67,727,35);digits(timer(ghostTime),1535,727,35,muted,1);
 label(id("rate",paceIndex),800,728,26,lime,.5);
 rect(65,783,1472,5,muted,.67);float x=sat(elapsed/ghostTime)*1472;
 rect(65,783,x,5,lime);disc(65+x,785,8,lime);
 label("replayKeys",800,827,21,white,.5);
}
void optionsPage(){
 rect(-1800,-1000,5300,3100,ink,.48);
 if(option==12){
  rect(86,327,596,221,ink,.96);rect(86,327,6,221,lime);
  label(allNitro?"allGas":"eachGas",129,365,33,lime);
  label(allNitro?"allHint":"eachHint",130,428,23,white);
  label("gasHint",130,490,19,muted);
 }
 if(option==11){
  plate(86,318,596,264,ink,.98);rect(86,318,6,264,speedLimit?gold:cyan);
  label("rySeparate29",129,354,32,speedLimit?gold:cyan);
  label("ryDetail29",130,419,23,white);
  label(mixedNotice29()?"ryRestart29":"ryPolicy29",130,466,21,mixedNotice29()?gold:white);
  label("ryLegacy29",130,530,18,muted);
 }
 if(option==5){
  rect(86,327,596,255,ink,.96);rect(86,327,6,255,lime);
  label("opt5",129,364,33,white);label(assist?"on":"off",638,368,27,lime,1);
  label(assist?"assistOnInfo":"assistOffInfo",130,428,23,white);
  label(assist?"assistOnEdge":"assistOffEdge",130,466,23,white);
  label("assistHint",130,530,18,muted);
 }
 rect(748,56,789,788,ink,.967);rect(748,56,789,5,lime);
 label("tune",813,103,41);rect(809,172,669,1,muted,.4);
 for(int i=0;i<13;i++){
  float y=175+i*44;
  if(i==option)plate(799,y,674,43,lime);
  int c=i==option?ink:white;
  label(id("opt",i),834,y+16,22,c);
  bool on[]={false,false,false,reflections,ghostOn,assist,false,full,mute,guideLine,filmFX,speedLimit};
  if(i==1||i==2){
   int v=roundf((i==1?(music?musicGain:0):effectGain)*10);
   for(int j=0;j<10;j++)rect(1116+j*25,y+22,19,11,c,j<v?1:.19);
   digits(to_string(v*10),1434,y+14,24,c,1);
  }else if(i==0&&!championship){
   label(id("hour",clockSlot),1346,y+16,21,c,1);
   label(id("sky",skyType),1436,y+16,21,c,1);
  }else{
   string item=i==12?(allNitro?"allGas":"eachGas"):i==11?(speedLimit?"capped":"openSpeed"):i==0?"locked":i==6?id("angle",cam):on[i]?"on":"off";
   label(item,1436,y+16,22,c,1);
  }
 }
 label("tuneKeys",1135,779,20,muted,.5);
}
