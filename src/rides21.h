#include "journey22.h"
#include "panorama22.h"
void rideDraw(){
 using namespace Field;
 glUseProgram(program);mode(0);
 backdrop22();
 eras.begin();
 auto frame=point22(me.s);
 V p=ridePoint();
 push(p,(frame.h-me.yaw)/D,ride==6||ride==7?-tale.bank/D:-tale.bank/D,ride>=6?-climb*.63f:-atanf(tale.grade(me.s))/D);
 if(ride<2){
  float gallop=trial?sat(me.v/5):0;float a=me.s*1.62f,bounce=.068f*gallop*sinf(2*a);
  push({ride==1?3.02f:0,0,bounce});
  eras.at(0,{});
  for(int d:{-1,1})for(int front:{0,1}){
   float phase=a+(front?0.f:2.53f)+(d>0?0.f:1.48f);
   float theta=34*gallop*sinf(phase);
   push({front?.473f:-.728f,.204f*d,1.205f},0,0,theta);
   eras.at(front?1:2,{});
   float angle=theta*D;float footZ=1.205f+bounce-.585f*cosf(angle)-(front?-.058f:.068f)*sinf(angle);
   float swing=max(0.f,cosf(phase))*gallop;
   float z=max(.27f,footZ-swing*.306f);
   eras.at(3,{front?-.058f:.068f,0,-.585f},0,{1,1,z/.62f},0,-theta*.83f+(front?1:-1)*swing*32);
   pop();
  }
  if(!ride)eras.at(4,{-.128f,0,1.68f+bounce},0,{1,1,1},0,7*gallop);pop();
  if(ride==1){
   eras.at(6,{});eras.at(4,{.672f,0,1.249f});
   for(int d:{-1,1})for(int f:{-1,1})eras.at(5,{f*.901f,d*.842f,.541f},0,{.547,.547,.547},0,me.s/.547f/D);
  }
 }else if(ride==2||ride==3){
  float z=ride==3?1.59f:1;
  glScalef(z,z,z);eras.at(ride+5,{});
  for(int d:{-1,1})for(int j=0;j<(ride==3?4:2);j++){
   float r=ride==3?.642f:j==0?.88f:.474f;
   eras.at(5,{ride==3?-1.87f+j*1.25f:j==0?-1.71f:1.837f,d*.797f,r},0,{r,r,r},0,me.s/(z*r)/D);
  }

 }else if(ride==4){
  eras.at(9,{0,0,.09f});
 }else if(ride==6){
  float t=trial?elapsed:clockT;
  eras.at(11,{});eras.at(12,{0,0,3.971f},t*1246.f);
  push({-7.938f,-.239f,3.064f},0,90,0);eras.at(12,{},t*2027.f,{.184,.184,.184});pop();
 }
 eras.end();
 if(ride==7){
  planeBody22(27,1-eased(altitude/38));
 }
 if(ride==5){
  push({0,0,-4.19f},-90);glBindBuffer(GL_ARRAY_BUFFER,rollingStock);glVertexPointer(3,GL_FLOAT,20,0);glNormalPointer(GL_BYTE,20,(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,20,(void*)16);
  glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
  glDrawArrays(GL_TRIANGLES,0,stockCount);eras.end();pop();
 }
 pop();
 if(ride==3||ride==4){
  eras.begin();
  for(int j=0;j<(ride==3?4:6);j++){
   float m=me.s-(ride==3?15.2f:18.95f)-21.43f*j;
   auto a=point22(m);eras.at(10,a.at(0,.229f),a.h/D,{1,1,1},0,-atanf(tale.grade(m))/D);
  }
  eras.end();
 }
 glUseProgram(0);glEnable(GL_BLEND);glDepthMask(false);
 glBegin(GL_TRIANGLES);
 V side=view.cross(Z).unit(),up=side.cross(view);
 auto soft=[&](V p,V a,V b,float alpha,int c){
  for(int k=0;k<14;k++){
   color(c,alpha);vertex(p);color(c,0);for(int j:{k,k+1})vertex(p+a*cosf(j*PI/7)+b*sinf(j*PI/7));
  }
 };
 soft({p.x,p.y,frame.p.z+.173f},{ride==7?26.5f:train21()?14.f:5.1f,0,0},{0,ride==7?12.5f:train21()?3.21f:1.96f,0},.88f/(1+.03f*altitude),0x0c0f14);
 if(ride==2||ride==3)for(int j=0;j<80;j++){
  float t=fmodf((trial?elapsed:clockT)*.71f+j*.0125f,1.f),r=.21f+1.75f*t;
  V q=p+frame.f()*((ride==3?3.14f:1.97f)-t*(3+me.v*.66f))+V{0,r*.36f*sinf(j*17.f),(ride==3?4.56f:2.92f)+t*6.36f};
  soft(q,side*r,up*r,.24f*(1-t),j%2?0x373536:0xbbbbb6);
 }
 glEnd();glDepthMask(true);glDisable(GL_BLEND);
}
void rideUI(){
 auto &g=tale;int amber=0xffc372,paper=0xffefdc;
 bool end=trial&&phase==Finish;
 auto cue=[&](){
  if(g.voice<0)return;
  int i=g.voice;
  float alpha=sat(g.voiceT*4)*sat((roadVoice22[i][1]/44100.f-g.voiceT)*3);
  fade(128,588,1344,81,0x051018,0,.64f*alpha,true);
  label(id("roadcue",i),800,624,24,paper,.5,alpha);
 };
 if(!trial||end){
  fade(-40,-100,967,1250,0x08131c,.96,.016);
  fade(-30,611,1690,319,0x051017,.0,.98,true);
  label("source22",74,869,13,muted);
  rect(75,67,5,25,amber);
  label("life21",96,69,19,amber);
  digits("0"+to_string(ride+1)+"/08",1528,62,30,amber,1,5);
  label(id("tale",ride),70,137,78,paper);
  rect(76,254,67,4,amber);label(id("area",ride),165,241,26,amber);
  label(id("eraRide",ride),75,308,31,paper);
  label(id("itinerary",ride),75,376,23);
  digits(to_string(int(g.len())),75,441,27);label("meters",173,448,17);
  digits(to_string(int(g.limit[ride])),248,441,27,amber);label("limit22",318,448,17,amber);
  if(g.best[ride]>0){label("star22",75,514,18,amber);digits(timer(g.best[ride]),191,507,24,paper);}
  if(!trial){
   label(id("job",ride),76,673,26,paper);
   label(id("hint",ride),76,733,21,amber);label("rideHelp",76,820,22,white);
   label("rideTip22",1521,828,16,muted,1);
  }else{
   label(failed?"over22":"arrived22",76,617,34,failed?0xff875a:amber);
   digits(timer(g.run),76,688,31,white);
   if(failed)label(g.fault,370,690,25,paper);
   else label(id("roadcue",ride*3+2),76,746,23,paper);
   label("replay22",76,827,22);
  }
  return;
 }
 if(phase==Pause){rect(-20,-20,1660,960,0x03101c,.71);label("pause22",800,417,38,paper,.5);return;}
 fade(-50,-30,1750,244,0x06121a,.92,0,true);
 fade(-50,644,1750,294,0x06121a,0,.94,true);
 label(id("area",ride),60,46,19,amber);label(id("tale",ride),59,91,37);
 digits(timer(max(0.f,g.limit[ride]-elapsed)),1535,50,32,g.limit[ride]-elapsed<20?0xff814d:white,1);
 rect(484,67,613,4,paper,.4f);rect(484,67,613*sat(me.s/g.len()),4,amber);
 float d=g.target()-me.s;
 string objective=ride==0&&g.segment<3?"red22":ride==1?"bank22":ride==2&&!g.done?"depot22":ride==3&&g.segment<2?"job3":ride==4&&!g.done?"sw22":ride==5&&me.s<11750?"job5":train21()?"last22":ride==6?g.done?"return22":"hq22":ride==7?me.s<2370?"take22":me.s<5850?"gate22":"final22":"range";
 label(objective,800,99,ride==5?19:23,paper,.5);
 digits(to_string(int(abs(d))),790,147,26,amber,1);label("meters",814,153,16,amber);
 string action="";
 if(ride==7&&me.s>2050&&me.s<5630&&altitude<145)action="gate22";
 if(ride==0&&g.segment<3)action=g.side(g.segment)<0?"left22":"right22";
 if(ride==1)for(int i=0;i<10;i++)if(100+i*113>me.s&&100+i*113-me.s<67)action=g.side(i)<0?"right22":"left22";
 if(ride==3&&g.segment<2&&d<190)action="signal22";
 if(g.notice>0)action=ride==1?"bank22":ride==0||ride==3?"score22":"hp22";
 if(g.alarm>0)action="alarm22";
 bool braking=ride>=2&&(ride!=2||!g.done)&&(ride!=3||g.segment==2)&&(ride!=7||g.launched);
 if(braking){
  label("need22",59,665,18,paper);digits(to_string(int(g.braking())),222,662,24,amber);label("meters",320,669,16,amber);
  if(d<max(17.f,g.braking()+me.v*1.2f)&&(ride!=7||altitude<2))action=ride==6?"rideTip23":"slow22";
  if(train21()&&abs(d)<(ride==5?68.f:ride==4&&!g.done?42.f:46.f))action="platform22";
  if(g.dwell>.01f){action="partial22";rect(612,287,376*sat(g.dwell/(ride==2?2:3)),5,amber);}
 }
 if(action.size()){rect(570,216,460,55,0x04101a,.76,7);label(action,800,231,22,amber,.5);}
 if(ride>=6){
  label("altitude",1199,599,19);digits(to_string(int(altitude)),1429,595,25,paper,1);label("meters",1451,603,17);
  label(climb>=0?"up22":"down22",1199,644,19);digits(to_string(int(abs(climb)*10)/10)+"."+to_string(int(abs(climb)*10)%10),1429,640,25,paper,1);label("meters22",1451,648,17);
  if(ride==7&&me.s>5700){label("descent22",1199,549,18,amber);digits(to_string(int(g.descent())),1429,546,25,amber,1);label("meters",1451,553,17);}
 }
 cue();
 label(id("meter22",ride),60,733,20,amber);rect(60,775,270,6,paper,.35);rect(60,775,270*sat(g.meter),6,amber);
 label(id("hint",ride),62,824,20,paper);
 label("home22",1511,823,17,paper,1);label("pause22",1511,865,14,muted,1);
 digits(to_string(speedKmh(me.v)),1431,713,65,white,1,8);label("speed",1510,753,16,amber,1);
}
