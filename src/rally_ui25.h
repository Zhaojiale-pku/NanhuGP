#ifdef CHIJING_RETAIL
#include "rally32_ui.h"
#else
// 在同一套安全坐标内绘制，小路书直接采样本场的中心线。
namespace Rally{
constexpr int fire25=0xff773a,night25=0x101b21,gold25=0xffd596,sea25=0x6df5d1;
string num25(float f){char b[48];snprintf(b,sizeof(b),"%.2f",f);return b;}
void pointer25(bool fire,float wheel){
 auto hit=[&](int x,int y,int w,int h,int key){
  if(pointerX>=x&&pointerX<x+w&&pointerY>=y&&pointerY<y+h){hover={x,y,w,h,key};if(fire)pressed[key]=true;}
 };
 if(scene==Card){
  if(ss==3){
   for(int j=0;j<8;j++)hit(1081+j%2*221,330+j/2*54,215,48,'1'+j);
   hit(1077,551,444,49,'0');
  }
  if(wheel)pressed[wheel>0?VK_LEFT:VK_RIGHT]=true;
  hit(69,235,234,64,VK_LEFT);hit(303,235,239,64,VK_RIGHT);
  hit(67,502,438,59,'T');hit(67,562,177,54,'N');hit(244,562,194,54,'G');
  hit(72,696,282,66,VK_RETURN);hit(361,696,191,66,VK_ESCAPE);
 }else if(scene==Results){hit(68,689,290,76,VK_RETURN);hit(359,689,198,76,'F');hit(69,780,220,65,'R');}
 else if(scene==Hold||scene==Replay){hit(0,0,1600,900,VK_ESCAPE);}
}
void route25(float x,float y,float w,float h){
 float l=0,r=0,t=0,b=0;
 for(int j=0;j<length;j+=16){auto p=sample(j).p;l=min(l,p.x);r=max(r,p.x);b=max(b,p.y);t=min(t,p.y);}
 float scale=min(w/(r-l),h/max(1.f,b-t));
 auto pos=[&](int j){V p=sample(j).p;return V{x+w*.5f+(p.x-(l+r)*.5f)*scale,y+h*.5f-(p.y-(b+t)*.5f)*scale};};
 for(int n=0;n<2;n++){
  glBegin(GL_QUAD_STRIP);for(int j=0;j<=length;j+=8){
   color(n?gold25:night25,n?1:.65f);V p=pos(j),v=(pos(j+3)-pos(j-3)).unit().cross(Z)*(n?1.7f:3.8f);
   vertex(p-v);vertex(p+v);
  }glEnd();
 }
 for(int j=0;j<5;j++){V p=pos(length*j/4);rect(p.x-5,p.y-5,10,10,j==4?fire25:white);}
}
void limitBadge29(float x){
 rect(x,69,178,35,night25,.86,6);
 label("opt11",x+13,77,19,white);
 label(speedLimit?"capped":"openSpeed",x+166,76,20,speedLimit?gold25:sea25,1);
}
void title25(){
 fade(-660,-500,2280,2000,0x031016,1,0);fade(-90,584,1800,390,0x050e15,0,.92,true);
 rect(78,75,4,24,fire25);label("ryOver",96,75,23,gold25);limitBadge29(500);
 label("ryName",71,109,88,white,0,1,5);label("ryR5",80,201,21,white);
 rect(78,247,453,56,night25,.86);rect(78,247,5,56,fire25);
 label(practice()?"ryPractice":ss==3?"ryLong":series?"rySeries":"rySingle",305,258,32,white,.5);
 for(int j:{-1,1}){float x=299+j*192;rect(x,265,4,10,gold25,1,-j*8);rect(x-j*8,275,4,10,gold25,1,j*8);}
 for(int j=0;j<5;j++)rect(78+j*91,307,84,3,j==slot?fire25:white,j==slot?1:.35);
 if(ss==3){
  label("ryHill",82,335,20,gold25);
  rect(1075,271,452,329,night25,.84);
  label("rySelect27",1099,292,21,gold25);
  for(int i=0;i<8;i++){
   bool on=i==practice27;
   int x=1082+i%2*221,y=330+i/2*54;
   rect(x,y,215,48,on?fire25:white,on?1.f:.065f);
   digits(to_string(i+1),x+15,y+12,23,on?night25:gold25);
   label(id("ryCut",i),x+54,y+11,23,on?night25:white);
   auto &c=cuts27[i];rect(80+446*c.start/length,441,446*(c.end-c.start)/length,5,on?sea25:gold25,on?1.f:.67f);
  }
  rect(1082,551,435,42,practice()?night25:fire25);
  digits("0",1096,561,21,practice()?gold25:night25);
  label("ryFull27",1136,560,21,practice()?white:night25);
  if(practice()){
   digits(num25((goal27()-start27())/1000),1431,560,22,sea25,1);
   label("ryKm",1496,562,18,sea25,1);
  }
  for(int j=0;j<223;j++){
   float h=3+sample(j*length/223.f).p.z*.16f;
   rect(80+2*j,435-h,2,h,j%56<2?white:fire25,.85);
  }
  if(practice()){
   label(id("ryCut",practice27),82,468,19,sea25);
   label("ryNoPB",524,468,19,white,1);
  }else{label("ryPB",82,468,20,gold25);digits(best[3]>0?timer(best[3]):"--:--.--",524,465,24,white,1);}
 }else{
 for(int j=0;j<3;j++){
  int c=series||j==ss?white:0x879ca3;float y=335+j*45;
  label(id("ryS",j+1),81,y,22,series||j==ss?gold25:c);label(id("ryStage",j),174,y-2,26,c);
  digits(best[j]>0?timer(best[j]):"--:--.--",522,y-2,24,c,1);
 }
 label("ryLap",82,469,20,gold25);digits(bestTour>0?timer(bestTour):"--:--.--",523,465,24,white,1);
 }
 rect(79,504,449,1,white,.35);
 label(id("ryT",tyre),80,524,24,white);label(id("ryTire",tyre),526,527,20,gold25,1);
 label(id("ryNOS",int(allNitro)),81,574,21,sea25);label(id("ryGhost",showGhost),252,574,21,showGhost?sea25:muted);
 label("ryHow",80,636,22,white);
 rect(72,699,275,61,fire25,1,10);label("ryEnter",213,714,29,night25,.5);label("ryEsc",386,718,22,white);
 label("ryKeys",79,819,22,white);
 label("ryNotes",1516,818,21,gold25,1);
 if(series){rect(1075,260,452,49,night25,.69);label("ryLapText",1101,277,17,white);label("ryChamp",1497,276,18,gold25,1);}
 rect(1075,66,452,188,night25,.72);label(id("ryStage",ss),1101,85,25,white);
 digits(num25(length/1000.f),1444,85,26,gold25,1);label("ryKm",1497,88,20,gold25,1);
 route25(1106,127,391,64);
 label(id("ryDesc",ss),1102,215,20,white);
}
void results25(){
 fade(-300,-500,1680,1900,0x020b10,1,.06);fade(-90,625,1800,344,0x04101a,0,.83,true);
 bool complete=series&&ss==2;
 label("ryOver",80,75,22,gold25);limitBadge29(468);label(practice()?"ryPick27":complete?"ryEnd":"ryResult",72,117,75,white);
 label(id("ryS",ss+1),82,220,25,gold25);label(id("ryStage",ss),185,217,29,white);
 digits(timer(elapsed+penalty),76,262,74,white);
 if(newRecord)label("ryGold",536,280,24,sea25);
 rect(81,370,474,2,white,.36);
 for(int j=0;j<4;j++){
  string k[]={"ryPace","ryPenalty","ryTop","ryAir"};
  string v[]={timer(elapsed),"+"+num25(penalty),to_string(int(peak+.5f)),num25(topAir)};
  float y=395+j*44;
  label(k[j],82,y,23,white);digits(v[j],j<2?547:467,y-2,26,j==1&&penalty?gold25:white,1);
  if(j>=2)label(j==2?"speed":"ryM",546,y+3,17,gold25,1);
 }
 rect(81,582,474,2,white,.35);
 if(practice()){label(id("ryCut",practice27),82,608,24,sea25);label("ryNoPB",547,609,21,white,1);}
 else{label(series?"ryTotal":"ryPB",82,608,24,gold25);digits(timer(series?tour:best[ss]),547,600,36,white,1);}
 rect(77,699,260,61,fire25,1,10);label("ryNext",209,716,26,night25,.5);
 label("ryFilm",389,717,23,gold25);label("ryEndKeys",81,798,22,white);
 if(series){
  rect(1121,68,405,302,night25,.79);
  rect(1149,281,347,1,white,.28);
  if(complete)label(id("ryWin",rank25()),1151,305,37,gold25);
  else{label("ryRank",1152,317,21,gold25);digits(to_string(rank25())+"/3",1247,311,31,white);}
  label("ryTarget",1495,294,18,gold25,1);digits(timer(leader(3)),1496,321,24,white,1);
  for(int j=0;j<3;j++){label(id("ryStage",j),1150,92+46*j,24,j==ss?gold25:white);digits(j<=ss?timer(times[j]):"--:--.--",1495,92+46*j,24,white,1);}
  label("ryLap",1150,242,21,gold25);digits(bestTour?timer(bestTour):"--:--.--",1495,241,23,gold25,1);
 }
}
void pace25(){
 int i=0;
 while(i<int(book.size())&&book[i].at+max(3,book[i].len*4/5)<a.s)i++;
 if(i>=int(book.size())||(practice()&&book[i].at>=goal27()))return;
 auto b=book[i];float d=max(0.f,b.at-a.s);
 int color25=b.sign?(b.level<2?0xff6544:b.level<=3?0xffba50:sea25):gold25;
 rect(626,54,333,72,night25,.87,10);rect(626,54,6,72,color25,1,10);
 label(id("ryB",b.sound()),707,70,38,color25,.5);
 if(d>.1f){digits(to_string(int(d+.5f)),906,73,32,white,1);label("ryM",912,83,18,white);}
 else label("ryNow",913,79,22,white,1);
 rect(625,130,333*sat(1-d/240),3,color25);
 if(i+1<int(book.size())&&book[i+1].at-a.s<295){
  rect(967,66,166,48,night25,.78,6);label("ryThen",988,81,18,muted);label(id("ryB",book[i+1].sound()),1068,77,26,white,.5);
 }
 float want=b.sign?sqrtf(6.23f*b.radius):b.level==15?31:b.level==16?29:60;
 float delta=(a.v*a.v-want*want)/13.1f+max(0.f,a.v-want)*.49f;
 if(a.v>want+1&&d<delta+18){
  rect(736,144,114,38,d<delta?0xe64622:night25,.93,6);
  label(d<delta?"ryHot":"ryLift",795,151,23,d<delta?white:gold25,.5);
 }
}
void race25(){
 fade(-900,-26,3400,243,night25,.94,0,true);fade(-900,681,3400,273,night25,0,.89,true);
 float pct=sat((a.s-start27())/(goal27()-start27()));
 label(id("ryS",ss+1),70,62,23,gold25);label(id("ryStage",ss),171,60,26,white);
 rect(72,105,367,4,white,.39);rect(72,105,367*pct,4,fire25);
 for(int j=1;j<4;j++)rect(72+367*j*.25f,101,3,12,white);
 digits(num25(max(0.f,goal27()-a.s)/1000.f),70,121,24,white);label("ryKm",165,125,18,white);
 auto cut=shelf27(a.s);
 if(cut.w>.04f){
  label(id("ryCut",cut.index),241,123,21,gold25);
  label(cut.side==1?"ryCliffR":"ryCliffL",73,164,20,white);
 }else if(practice())label("ryPractice",241,123,21,sea25);
 else if(ss==3)label(id("ryRegion",int(a.s>4210)+int(a.s>8330)+int(a.s>13250)+int(a.s>17720)+int(a.s>21920)),241,123,21,gold25);
 label("ryClock",1523,53,20,gold25,1);digits(timer(elapsed+penalty),1527,85,41,white,1);
 if(penalty>0)digits("+"+num25(penalty),1521,140,24,fire25,1);
 if(splitAge>0){
  rect(60,175,354,87,night25,.82);label("rySplit",78,190,18,gold25);digits(timer(passed[split-1]),145,186,24,white);
  label(series||best[ss]<=0?"ryVs":"ryVsPB",76,227,17,muted);digits((gap>0?"+":"")+num25(gap),401,186,24,gap>0?fire25:sea25,1);
 }
 if(scene==Live&&!wreck28.active)pace25();
 if(offSec>0&&!wreck28.active){rect(605,669,390,48,night25,.81);label("ryLimit",800,680,25,0xff8759,.5);}
 digits(to_string(int(kmh()+.5f)),1437,730,85,white,1,5);
 label("speed",1524,784,18,white,1);
 rect(1464,728,55,45,fire25,1,6);digits(to_string(gear),1491,733,34,night25,.5);
 for(int j=0;j<21;j++)rect(1210+j*15,833,11,10,j<17?white:fire25,j*355<a.rpm?1:.26,3);
 if(!wreck28.active)label(a.height>.18f?"ryJump":bridge(a.s)>.1f?"ryBridge":ford(a.s)>.1f?"ryWet":rocks(a.s)>.1f?"ryLoose":"ryDry",73,696,28,gold25);
 if(!wreck28.active){label("ryHp",218,702,19,white);rect(275,709,142,7,white,.36);rect(275,709,142*(1-damage),7,damage>.4f?orange:sea25);}
 if(wreck28.active){
  rect(543,709,514,118,night25,.86f,12);
  label(wreck28.rest||wreck28.wetAt>0?"ryOut":"ryRoll",800,725,37,gold25,.5);
  label("ryRetry28",800,782,21,white,.5);
 }else{
  auto &kit=bottles28;float k=sat(a.burst*.2f);
  int tone=k>.8f?0xffcd64:k>.35f?0x80e7ff:0x5df1da;
  if(k>.02f){
   float flash=k*(.105f+.14f*a.blast);
   fade(0,-100,139,1100,0x39ccff,flash,0);
   fade(1461,-100,139,1100,0x39ccff,0,flash);
  }
  rect(64,743,373,94,night25,.78f,12);
  label("ryBoost",86,759,20,white);
  digits(to_string(kit.count())+"/5",147,757,24,tone);
  string status=kit.links==5?"ryFive":kit.links?"ryBurn":kit.credit>0?"ryCharging":kit.count()?(pad.live?"ryRB":allNitro?"ryReady":"ryOne"):"ryEarn";
  label(status,421,758,21,tone,1);
  for(int j=0;j<5;j++){
   int x=87+68*j;
   rect(x,795,62,15,white,.155f,5);
   float fill=sat(kit.stock-j);
   if(fill>0)rect(x,795,62*fill,15,fill==1?tone:0x48b7d5,1,5);
   if(j<kit.links)rect(x,815,62*sat(kit.active[j]/kit.life),5,tone,1,1);
  }
 }
 if(scene==Live&&cin<.85f)label("ryGo",798,186,47,white,.5,1-cin*.9f);
}
void hud25(){
 if(scene==Card){title25();return;}
 if(scene==Results){results25();return;}
 if(scene==Replay){
  rect(-900,-900,3400,978,0);rect(-900,822,3400,1020,0);
  label(id("ryStage",ss),76,27,24,white);label("ryFilmOn",1524,852,19,gold25,1);
  for(int j=0;j<3;j++){rect(77+j*116,861,112,3,white,.4);rect(77+j*116,861,112*sat(cin/5-j),3,fire25);}
  return;
 }
 if(scene==Cross||scene==Count&&cin<3.15f){
  rect(-900,-900,3400,986,0);rect(-900,808,3400,1020,0);
  fade(-90,550,1800,265,night25,0,.81,true);
  label(id("ryS",ss+1),76,684,24,gold25);label(id("ryStage",ss),72,721,48,white);
  label(scene==Cross?"ryFinish":practice()?id("ryCut",practice27):id("ryH",ss+1),1527,727,32,white,1);
  if(scene==Cross)digits(timer(elapsed+penalty),1527,680,37,gold25,1);
  return;
 }
 race25();
 if(scene==Count){
  rect(736,149,132,114,night25,.76,9);digits(to_string(clamp(int(ceilf(5.75f-cin)),1,3)),800,164,84,white,.5,6);
  label("ryCharge28",800,690,22,white,.5);
 }
 if(scene==Hold){rect(-900,-900,3400,2700,night25,.85);label("ryPause",800,339,65,white,.5);label("ryUnpause",800,472,28,gold25,.5);label("ryKeys",800,580,23,white,.5);}
}
}
#endif
