// 界面按 1600 × 900 的安全区域缩放
struct Glyph{float x,y,w,h;};
map<string,Glyph> glyphs;
namespace Rally{extern bool active;void pointer25(bool fire,float wheel);void hud25();}
GLuint ui25=0;
void loadArt(){
 ifstream f("data/ui.txt");string key;Glyph s;while(f>>key>>s.x>>s.y>>s.w>>s.h)glyphs[key]=s;
 // 先为本机新增的 S8 保留独立车名，再恢复旧车位的 Spider 图集。
#ifndef NANHU_COMMUNITY
 for(string base:{"name","brand","motor"}){
  auto it=glyphs.find(base+to_string(ferrari458));
  if(it!=glyphs.end())glyphs[base+to_string(nanhuS8)]=it->second;
 }
 for(const char* tag:{"name20","brand20","motor20","jump458","help458"}){
  auto it=glyphs.find(string("spider_")+tag);
  if(it!=glyphs.end())glyphs[tag]=it->second;
 }
#endif
 ifstream g("data/ridge25.txt");
 while(g>>key>>s.x>>s.y>>s.w>>s.h){s.x*=2;s.w*=2;s.y*=4;s.h*=4;glyphs[key]=s;}
 ui25=tex(0,2048,2048,GL_ALPHA,GL_UNSIGNED_BYTE,GL_ALPHA8,readFile<char>("ridge25.bin").data(),true);
}
const int lime=0xd0ff3d,white=0xffffff,ink=0x0b1220,muted=0xb9c5cf,orange=0xff623c;
bool help=false;
float noteTime=0;string message;
void note(string s){message=s;noteTime=1.55;}
string id(string k,int i){return k+to_string(i);}
void imageUV(string tag,V a,V b,V c,V d,int k,float alpha=1){
 auto t=glyphs[tag];glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,(tag.rfind("ry",0)==0||tag=="launch6"||tag=="subtitle6")?ui25:atlas);color(k,alpha);
 glBegin(GL_QUADS);
 glTexCoord2f(t.x/4096,t.y/8192);vertex(a);glTexCoord2f((t.x+t.w)/4096,t.y/8192);vertex(b);
 glTexCoord2f((t.x+t.w)/4096,(t.y+t.h)/8192);vertex(c);glTexCoord2f(t.x/4096,(t.y+t.h)/8192);vertex(d);
 glEnd();glDisable(GL_TEXTURE_2D);
}
#include "heritage.h"
void banners(){
 glEnable(GL_BLEND);glDepthMask(false);if(!onStage33()&&!fieldMap())decorate();if(!sortie)flightTargets();
 if(guideLine&&phase!=Menu&&!archivePlay){
  // 对相邻弯角采样，给出切向弯心的入弯线。制动提示随当前车速变化。
  glBegin(GL_QUADS);
  for(int i=4;i<92;i+=4){
   float dir=cosf(me.yaw)<0?-1:1;float s=4*floorf(me.s/4)+i*dir;
   if(inGap(s)||inGap(s+dir*3.25f))continue;
   float speed=safeSpeed(s,cars[pick].grip*.97f,int(dir));
   int tint=(abs(me.v)>speed+2)?0xff4728:(abs(me.v)>speed-4)?0xffc93b:0x58f4e5;
   float x=clamp(road(s).curve*123-43*road(s+dir*29).curve,-3.65f,3.65f);
   for(auto&z:zones){
    float d=remainderf(s-z.s,N);
    x=mix(x,z.x,sat((36-abs(d))/29));
   }
   float a=.73f*sat((92-i)/22.f)*sat((s-me.s)*dir*.19f);
   for(int k:{1,-1}){
    color(tint,a);vertex(road(s).pos(x+k*.68f,.059f));vertex(road(s).pos(x+k*.42f,.059f));
    vertex(road(s+.99*dir).pos(x,.059f));vertex(road(s+1.62*dir).pos(x,.059f));
   }
  }
  glEnd();
 }
 glBegin(GL_QUADS);
 rubberMarks();
 glEnd();
 if(!onStage33())for(int i=0;i<num;i++)if(i==0||!grid[i].finished)shadow(grid[i]);
 glDepthMask(true);glDisable(GL_BLEND);
}
float width(string k,float h){return h*glyphs.at(k).w/glyphs.at(k).h*((k.rfind("ry",0)==0||k=="launch6"||k=="subtitle6")?2:1);}
void label(string tag,float x,float y,float h,int k=white,float align=0,float alpha=1,float skew=0){
 float w=width(tag,h);x-=w*align;imageUV(tag,{x+skew,y},{x+w+skew,y},{x+w,y+h},{x,y+h},k,alpha);
}
float digits(string s,float x,float y,float h,int k=white,float align=0,float skew=0){
 float w=0;for(char c:s)w+=c==' '?h*.28f:width(string("d_")+c,h)+h*.03f;x-=align*w;
 for(char c:s){if(c==' '){x+=h*.28f;continue;}string name=string("d_")+c;label(name,x,y,h,k,0,1,skew);x+=width(name,h)+h*.03f;}return x;
}
string timer(float t){
 char buf[32];int i=int(t*100+.001);snprintf(buf,32,"%02d:%02d.%02d",i/6000,i/100%60,i%100);return buf;
}
void rect(float x,float y,float w,float h,int k,float a=1,float lean=0){
 color(k,a);glBegin(GL_QUADS);glVertex2f(x+lean,y);glVertex2f(x+w+lean,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();
}
void fade(float x,float y,float w,float h,int k,float a,float b,bool vert=false){
 glBegin(GL_QUADS);color(k,a);glVertex2f(x,y);color(k,vert?a:b);glVertex2f(x+w,y);
 color(k,b);glVertex2f(x+w,y+h);color(k,vert?b:a);glVertex2f(x,y+h);glEnd();
}
void badge(float x,float y,float size,int k){
 for(int i:{0,1})rect(x+i*size*.62,y,size*.5,size,k,1,.44*size);
}
void disc(float x,float y,float r,int k){
 color(k);glBegin(GL_TRIANGLE_FAN);glVertex2f(x,y);for(int j=0;j<=28;j++)glVertex2f(x+r*cosf(j*PI/14),y+r*sinf(j*PI/14));glEnd();
}
void trackMap(float x,float y,float scale,bool play){
 auto px=[&](V p){if(fieldMap())return V{x+(p.x+208)*.221f,y+(657-p.y)*.251f,0};return V{x+(p.x+219)*scale,y+(224-p.y)*scale,0};};
 for(int k:{0,1}){
  float m=k?2.15:4.2;color(k?(play?white:lime):ink,k?1:.71);
  glBegin(GL_QUAD_STRIP);
  for(int j=0;j<=N+5;j+=5){auto t=road(j);V a=px(t.p),d={t.ty,t.tx,0};vertex(a+d*m);vertex(a-d*m);}
  glEnd();
 }
 for(int j:jumps){auto t=px(road(j).p);disc(t.x,t.y,4,ink);disc(t.x,t.y,2.7,orange);}
 if(play&&ghostTime&&ghostOn){auto p=px(replay().pos());disc(p.x,p.y,6,ink);disc(p.x,p.y,4.5,0x56dcfa);}
 if(play)for(int i=num-1;i>=0;i--){auto t=px(grid[i].pos());disc(t.x,t.y,i?5:8,ink);disc(t.x,t.y,i?3.6:6,i?orange:lime);}
}
string eventTitle(){return style<3?id("t",5+style):id("s",style);}
float recordValue(){return style==1?(ownTrace?personalTime101:0):style==3?driftBest[pick]:style==4?rushBest[pick]:best[pick];}
string recordText(){return style==3?to_string(int(driftBest[pick])):timer(recordValue());}
// 所有结算共用同一个读数，靠右预留单位，按 HUD 的规则取整。
void peakStat(float peak,float x,float y,float right,float h){
 label("peak",x,y+h*.16f,h*.72f,muted);
 digits(to_string(speedKmh(peak)),right-width("speed",h*.5f)-12,y,h,lime,1);
 label("speed",right,y+h*.4f,h*.5f,white,1);
}
#include "hub.h"
#include "selector.h"
#include "pointer.h"
#include "result.h"
void climatePanel(){
 fade(-200,-100,1100,1200,ink,1,0);
 rect(54,105,576,684,ink,.93);rect(54,105,576,5,lime);
 badge(96,155,32,lime);label("conditions",159,146,49);
 label("envPreview",101,219,22,muted);
 label("envHelp",101,263,17,cyan);
 string names[]={id("hour",clockSlot),id("sky",skyType),id("season",season),redCampus?"era1":"era0"};
 for(int i=0;i<4;i++){
  float y=294+i*85;bool active=climateRow==i;
  plate(96,y,484,76,active?lime:slate);
  label(id("setting",i),162,y+26,21,active?ink:muted);
  label(names[i],446,y+20,33,active?ink:white,1);
  for(int k:{-1,1}){
   float x=k<0?125:553;
   color(active?ink:muted);glBegin(GL_TRIANGLES);glVertex2f(x+k*6,y+38);glVertex2f(x-k*6,y+29);glVertex2f(x-k*6,y+47);glEnd();
  }
 }
 label(id("skyHelp",skyType),100,648,20,cyan);
 label(pad.live?"envPadClose":"envClose",100,718,21,muted);keyButton(pad.live?"applyPad":"applySky",293,701,286,true);
}
void studioPage(){
 fade(-1200,-40,4000,265,ink,.92,0,true);fade(-1200,694,4000,243,ink,0,.9,true);
 badge(53,60,30,lime);label(id("brand",pick),128,46,21,lime);
 label(id("name",pick),125,84,49,white);
 label(id("motor",pick),128,150,18,white);
 keyButton("out",1323,45,211);
 keyButton("carPrev",50,793,183);keyButton("carNext",252,793,183,true);
 if(pick==ferrari458)label("close458",1528,759,20,cyan,1);
 label("studioKeys",1528,810,20,white,1);
}
void garage(){
 rect(-1700,-900,1700,2800,ink,.97);fade(0,-900,915,2700,ink,.98,0);
 fade(-1600,540,4800,367,ink,0,.96,true);rect(-1600,900,5000,1200,ink,.96);
 badge(62,56,30,lime);label("hdr2",132,63,17);
 label("title",50,122,112,white);
 plate(341,159,176,46,pick==ferrari458?0xb31515:slate,.96);
 label("jump458",429,173,18,white,.5);
 label(course>=2?id("page",course):flying?"skyRun":"track",64,251,21,accent[course]);
 label(pad.live?"padTrack":id("circuit",course),64,292,20,white);
 rect(63,329,445,1,white,.31);
 label("car",64,367,19,muted);digits((pick>=9?"":"0")+to_string(pick+1),130,364,23,lime);digits("/"+to_string(models),165,364,23,muted);
 label(id("brand",pick),66,421,21,lime);
 string title=id("name",pick);float hh=min(81.f,526/width(title,1));label(title,56,459,hh);
 label(id("motor",pick),65,562,min(22.f,532/width(id("motor",pick),1)),white);
 auto q=cars[pick];float stats[]={q.accel/15.8f,q.grip/20.8f,q.top/91};
 for(int i=0;i<3;i++){label(id("t",i+2),66,631+37*i,19,muted);
 for(int j=0;j<18;j++)rect(147+19*j,636+37*i,15,9,j<stats[i]*18?lime:0x516170,1,3);}
 rect(1176,44,358,123,ink,.89,14);rect(1176,44,5,123,lime,1,14);
 label(eventTitle(),1217,69,35);label(style<3?id("t",8+style):id("mode",style),1214,124,20,muted);
 if(style==0){rect(1191,181,329,44,ink,.92,6);label(id("level",difficulty),1215,192,21,lime);}
 {float y=style==0?291:238;rect(1191,y,329,43,ink,.86,6);label(!ghostTime?"ghostNone":ghostOn?(demoTrace?"demoCar":hasPB()?"ghost":"ghostOther"):"ghostOff",1213,y+11,20,0x87e7ff);if(ghostTime&&ghostOn)digits(timer(ghostTime),1504,y+13,17,white,1);}
 boardBadge29(1191,style==0?341:289);
 if(pad.live)label("pad",1515,347,19,lime,1);
 rect(1193,395,341,97,ink,.94,9);rect(1193,395,5,97,0xffb654,1,9);
 label("storyKey",1218,408,20,0xffc870);label("storySmall",1218,448,17,white);
 rect(1193,495,341,32,ink,.9,5);label("chapter2",1218,501,17,0xffcf7a);
 rect(1193,530,341,29,ink,.9,5);label("chapter3",1218,535,17,0x77daff);label("rideHome",1532,371,16,muted,1);
 for(int i=0;i<5;i++)rect(1495,63+18*i,8,11,style==i?lime:0x586370,1,2);
 {int y=style==0?237:181;rect(1191,y,329,46,ink,.84,6);label(style==3?"driftbest":style==4?"rush":"record",1216,y+15,17,muted);if(recordValue()>0)digits(recordText(),1496,y+10,23,lime,1);else label("dash",1496,y+18,10,muted,1);}
 rect(63,774,1475,1,white,.34);
 label(pad.live?"padmenu":"hotMenu",64,823,21);label("hubHelp",688,823,20,muted);
 keyButton(pad.live?"padCup":cup.running?"cupBack":course>=9?"schoolKey":course>=6?"fastKey":course==5?"nightHot":course>=2?"flightHot":"cupHot",567,695,245,true);
 keyButton(pad.live?"padRecord":"recordHot",828,695,208);
 keyButton(pad.live?"padOpt":"optionsHot",1052,695,160);
 plate(1229,562,299,52,slate,.94);
 label(redCampus?"eraKey1":"eraKey0",1379,577,21,redCampus?0xffad88:cyan,.5);
 plate(1229,626,299,52,weather==3?0x253364:slate,.92);
 label(weather==3?"dayKey":"nightKey",1380,640,21,weather==3?cyan:gold,.5);
 plate(1229,695,299,54);label(pad.live?"envPad":"envKey",1246,712,18,white);
 label(id("season",season),1397,713,16,cyan,.5);label(id("sky",skyType),1441,713,16,white,.5);label(id("hour",clockSlot),1493,713,16,gold,.5);
 plate(226,350,153,46);label("studio",302,364,18,cyan,.5);
 plate(393,350,153,46);label(pick<10?"toNew":"toOld",469,364,18,lime,.5);
 if(paint==6)label("paintGold",545,421,18,gold,1);
 rect(1197,799,321,67,lime,1,17);label(pad.live?"padgo":"go",1365,818,29,ink,.5);
}
float overviewM[16];
void overhead(float hx,float hy){
 auto screen=[&](V a){
  auto v=[&](int k){return a.x*overviewM[k]+a.y*overviewM[k+4]+a.z*overviewM[k+8]+overviewM[k+12];};
  return V{800+hx*v(0)/v(3),450-hy*v(1)/v(3),0};
 };
 rect(-1700,-1000,5000,3000,ink,.16);
 for(int pass:{0,1}){
  color(pass?lime:ink,pass?.87f:.73f);
  glBegin(GL_QUAD_STRIP);
  for(int i=0;i<=N;i+=3){auto q=road(i);float x=pass?1.47:3.54;vertex(screen(q.pos(x)));vertex(screen(q.pos(-x)));}
  glEnd();
 }
 if(course>=9){
  for(auto [a,b]:tunnels){
   color(0xa58bff);glBegin(GL_QUAD_STRIP);
   for(int j=a;j<=b;j++){auto q=road(j);vertex(screen(q.pos(2.81)));vertex(screen(q.pos(-2.81)));}
   glEnd();
  }
  for(int i=0;i<int(hallSigns.size());i++){
   color(0xff67a5);glBegin(GL_QUAD_STRIP);
   for(int j=panes[2*i];j<=panes[2*i+1];j++){
    auto q=road(j);vertex(screen(q.pos(2.81)));vertex(screen(q.pos(-2.81)));
   }glEnd();
   V p=screen(road((panes[2*i]+panes[2*i+1])*.5f).p);
   float x=p.x+(p.x>710?86.f:-86.f),y=p.y+(course==11?(i<2?40.f:-42.f):0.f);
   rect(x-53,y-14,106,28,ink,.93,4);label(id("where",hallSigns[i]),x,y-9,17,0xffbbda,.5);
  }
 }
 for(int j=50;j<N;j+=115){
  V a=screen(road(j).p),b=screen(road(j+4).p),f=(b-a).unit(),r={-f.y,f.x,0};
  color(white);glBegin(GL_TRIANGLES);vertex(a+f*9);vertex(a-f*6+r*5);vertex(a-f*6-r*5);glEnd();
 }
 for(auto z:zones){V t=screen(road(z.s).pos(z.x));disc(t.x,t.y,8,ink);disc(t.x,t.y,5,cyan);}
 for(int i=0;i<=int(jumps.size());i++){
  V p=screen(road(i?jumps[i-1]:0).p);
  if(course>=2&&i){
   disc(p.x,p.y,15,ink);digits(to_string(i),p.x,p.y-8,16,gold,.5);continue;
  }
  disc(p.x,p.y,10,ink);disc(p.x,p.y,6,i?orange:lime);
  float y=p.y+(i==2||i==4?28:-59);
  if(flying&&i){p.x+=i<3?104:-104;y=p.y+(i%2?-38:4);}
  if(!flying&&(i==3||i==4)){
   float x=p.x+(i==3?86:-69);
   color(white,.82);glBegin(GL_LINES);glVertex2f(p.x,p.y+(i==3?-11:11));glVertex2f(x,y+15);glEnd();
   p.x=x;
  }
  rect(p.x-74,y,148,35,ink,.92,5);label(i?id(flying?"cross":"jump",i):"line",p.x,y+7,20,i?white:lime,.5);
 }
 if(phase!=Menu){V p=screen(me.pos());disc(p.x,p.y,13,ink);disc(p.x,p.y,9,0x29eeff);}
 fade(-1700,-100,5000,252,ink,.95,0,true);fade(-1700,733,5000,298,ink,0,1,true);
 badge(53,48,34,lime);label("overview",132,43,44);label("mapnote",1546,55,23,white,1);
 label(course>=2?id("overview",course):flying?"skySub":"mapsub",57,832,22);label("mapclose",1542,832,22,lime,1);
}
namespace Guide31 {bool paused();}
#ifdef CHIJING_RETAIL
namespace Game32 {void overlay();}
#endif
void mayUI22();void title21();void story21();void rideUI();
void ui(){
 if(Guide31::paused())return;
#ifdef CHIJING_RETAIL
 if(!chapter&&!sortie&&!eraPage&&!overview){Game32::overlay();return;}
#endif
#ifdef BAKE_MENU22
 return;
#endif
 glUseProgram(0);glDisable(GL_DEPTH_TEST);glEnable(GL_BLEND);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();float hx=max(800.f,450.f*W/H),hy=max(450.f,800.f*H/W);
 glOrtho(800-hx,800+hx,450+hy,450-hy,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 if(Rally::active){Rally::hud25();glDisable(GL_BLEND);return;}
 if(lobby||sortie||eraPage){if(lobby)title21();else if(sortie)story21();else if(may22)mayUI22();else rideUI();glDisable(GL_BLEND);return;}
 if(parade23.on()){
  int accentColor=accent[course];
  rect(-900,-900,3400,976,0);rect(-900,824,3400,1020,0);
  label("drive23",73,29,19,accentColor);label("skip23",1524,29,18,white,1);
  fade(-90,490,1840,344,0x030713,0,.88,true);
  rect(80,656,4,110,accentColor);
  label(parade23.end?"end23":"intro23",106,655,22,accentColor);
  label(id("track",course),103,695,61,white);
  if(parade23.end){label("peak23",1512,658,19,muted,1);digits(to_string(speedKmh(me.peak)),1442,696,51,white,1);label("speed",1457,720,18,white);}
  rect(0,819,1600*(1-parade23.left/(parade23.end?3.7f:4.68f)),4,accentColor);
  glDisable(GL_BLEND);return;
 }
 if(chapter&&phase==Start){
  rect(-900,-900,3400,970,0);rect(-900,798,3400,982,0);
  label("chapterLine",74,25,20,gold);
  digits(to_string(min(3,int(countdown)+1)),1495,19,36,white,1);
  label("openTips",800,838,26,white,.5);
  if(fabsf(countdown-1.32f)<.16f)rect(-900,-900,3600,2900,0,sat(1-abs(countdown-1.32f)*6.25f));
  glDisable(GL_BLEND);return;
 }
 if(chapter&&(station.intro||phase==Finish)){
  if(station.ending||station.intro){
   bool intro=station.intro;float t=intro?station.sceneTime:station.tail;
   float end=intro?openingTime:closingTime;
   rect(-900,-900,3400,1000,0);rect(-900,800,3400,1100,0);
   if(t<end){
    if(t<4.91f)label(intro?"preStation":"police",75,44,20,0xffdeae);
    if(!intro&&t>29.3f&&t<34.62f)label("gallery",75,44,20,0x8de3ed);
    label("skipScene",1521,44,17,muted,1);
    auto sub=[&](auto &lines,int offset){
     int k=0;for(auto &l:lines){
      float q=t-l.at+.064f,r=l.length+.165f-q;
      if(q>0&&r>0)label(id("cue",offset+k),800,831,30,0xfffbf1,.5f,min(sat(q*8),sat(r*8)));
      k++;
     }
    };
    if(intro)sub(before20,0);else sub(after20,int(size(before20)));
    float fadeOut=intro?max(1-sat(t*1.09f),sat((t-end+1.46f)/1.46f)):max(sat(1-abs(t-28.96f)*1.31f),sat((t-end+1.38f)/1.38f));
    if(!intro&&abs(t-8.25f)<.35f)fadeOut=max(fadeOut,sat(1-abs(t-8.25f)*3.1f));
    if(fadeOut>0)rect(-900,-900,3400,2900,0,fadeOut);
   }else{
    rect(-900,-900,3400,2900,0x040914,.96f);
    if(intro){
     label("chapterLine",800,317,21,0xf4bf77,.5f);
     label("storyName",800,388,66,white,.5f);
     label("quiet20",800,529,23,muted,.5f);
     label("storyStart",800,825,24,0xffce8c,.5f);label("storyLeave",79,44,17,muted);
    }else{
     label("epilogue20",800,341,21,0x86c6dc,.5f);label("outro20",800,420,36,white,.5f);
     label("storyRetry",460,838,22,white,.5f);label("storyLeave",1120,838,22,white,.5f);
    }
   }
  }else{
   fade(800-hx,-500,hx+313,2000,ink,.99,0);
   rect(81,150,620,603,ink,.82,10);rect(81,150,620,4,0xffbd67,1,3);
   label("chapterLine",111,200,18,0xffc573);
   label(station.intro?"storyName":station.hits>=5?"storyCrash":"storyMiss",108,262,51,white);
   for(int i=0;i<3;i++)label(id(station.intro?"prologue":station.hits>=5?"crash":"miss",i),110,361+i*49,i==2?25:21,i==2?0xffcc83:white);
   label("goal19",110,546,18,muted);
   if(!station.intro){label("storyTime",109,596,18,cyan);digits(timer(elapsed),298,591,23,white);digits(to_string(speedKmh(me.peak)),514,591,23,white,1);label("speed",529,598,14,muted);}
   else label("storyControls",108,596,17,cyan);
   rect(90,652,376,72,0xffbe61,1,10);label(station.intro?"storyStart":"storyRetry",275,676,24,ink,.5);
   label("storyLeave",580,679,20,white,.5);
  }
  drawHover();glDisable(GL_BLEND);return;
 }
 if(overview){overhead(hx,hy);glDisable(GL_BLEND);return;}
 if(archivePlay){replayBar();drawHover();glDisable(GL_BLEND);return;}
 if(phase==Finish&&style==0&&!help){if(championship&&!mixed29)podium();else regularResult();drawHover();if(saveIssue)label("saveError",800,854,19,orange,.5);glDisable(GL_BLEND);return;}
 if(phase==Menu){if(panel==Home)garage();else if(panel==CupPage)cupPage();else if(panel==History)historyPage();else if(panel==Courses)routePage();else if(panel==Showroom)studioPage();}
 else{
  auto palette=terminal();int jetColor=gasKit.links?jetHue[gasKit.links]:gasKit.received>0?gold:palette.main;
  if((me.nitro||me.turbo>0)&&phase==Drive){
   int edge=me.turbo>0?0x10dfff:jetColor;
   float flare=gasKit.full()?sat((gasKit.ignition-.36f)*2.3f):0.f;
   float strength=.135f+.022f*gasKit.links+.17f*flare;
   fade(800-hx,-500,170,2000,edge,strength,0);fade(800+hx-170,-500,170,2000,me.nitro?jetColor:edge,0,strength);
   if(gasKit.links>=2){
    // 向画面边缘扫动，保持车和弯心区域清晰。
    glBegin(GL_TRIANGLES);
    for(int j=0;j<12*gasKit.links;j++){
     float a=2*PI*j*.618034f;
     float t=fmodf(elapsed*(1.75f+.15f*(j%8))+j*.381966f,1.f);
     float dx=cosf(a)*hx,dy=sinf(a)*hy;
     float start=.68f-.18f*flare+.47f*t,end=start+.045f+.015f*gasKit.links;
     color(j%4?jetColor:0xfffcdb,0);glVertex2f(800+start*dx,450+start*dy);
     color(j%4?jetColor:0xfffcdb,(.18f+.27f*flare)*sinf(t*PI));
     glVertex2f(800+end*dx+dy*.003f,450+end*dy-dx*.003f);
     glVertex2f(800+end*dx-dy*.003f,450+end*dy+dx*.003f);
    }
    glEnd();
   }
   for(int j=1;j<55;j++){
    float a=2*PI*j*.618f,b=.71f+fmodf(clockT*(.95f+(j%4)*.24f)+j*.47f,.52f);
    float dx=cosf(a)*hx,dy=sinf(a)*hy;
    color(0xdafaff,.19);glBegin(GL_TRIANGLES);glVertex2f(800+b*dx,450+b*dy);
    glVertex2f(800+(b+.14f)*dx+2,450+(b+.14f)*dy);glVertex2f(800+(b+.14f)*dx-2,450+(b+.14f)*dy+2);glEnd();
   }
  }
  fade(-1600,450-hy,4800,216,ink,.67,0,true);fade(-1600,hy+450-242,4800,242,ink,0,.71,true);
  rect(45,44,315,91,ink,.86,14);rect(45,44,6,91,lime,1,14);
  if(num>1){
   label("pos",85,61,15,lime);digits(to_string(rankNow),82,84,38,white,0,5);digits("/6",119,96,24,muted);
   rect(184,63,1,55,muted,.43);
  }else label(chapter?"storyHUD":practiceTurn>=0?"pCorner":eventTitle(),78,78,26,lime);
  if(practiceTurn>=0){digits(to_string(practiceTurn+1)+"/8",300,73,31,white,1);}
  else if(chapter){label("traffic",222,60,16,lime);digits(to_string(station.overtakes),222,84,30);}
  else if(style==4){label("gate",221,60,16,lime);digits(to_string(min(stage+1,5))+"/5",222,84,33);}
  else{label("lap",227,61,15,lime);digits(to_string(lap),223,84,38,white,0,5);if(style!=2)digits("/"+to_string(laps),263,96,24,muted);}
  rect(1211,34,340,107,ink,.79,13);
  if(chapter){
   label("railSpeed",1240,54,19,white);digits(to_string(int(ceilf(station.vRail*3.6f))),1458,44,30,cyan,1);label("speed",1470,60,13,cyan);
   label("enRoute",1240,98,18,muted);digits(to_string(int(station.lead)),1458,90,25,station.lead>195?orange:white,1);label("meters",1472,100,16,cyan);
  }else{
   label(practiceTurn>=0?"endBend":style==3?"driftScore":style==4?"timer":"t15",1246,54,21);
   digits(style==3?to_string(int(driftPoints)):timer(practiceSplit>0?practiceSplit:style==4?remaining:style==0&&lap==1&&me.s<0&&lastLine==0?0:elapsed-lastLine),1528,45,36,style==4&&remaining<5?orange:white,1);
  }
  if(style==3&&chain>0){
   rect(1210,154,338,69,ink,.81,9);label("bank",1230,172,18);digits("+"+to_string(int(chain)),1309,167,25,lime);label("combo",1439,172,18);digits(to_string(combo),1521,165,28,lime,1);
   rect(1210,215,332*sat(linkTime/1.52f),6,lime);
  }else if(sectionFlash>0&&style>=3){
   rect(1252,152,293,47,ink,.86,8);
   if(style==3)label("scored",1390,162,23,lime,.5);
   else{label("gate",1271,166,19);digits(timer(split),1375,166,20,lime);}
  }
  if(chapter){
   rect(47,145,313,49,ink,.8,7);label(checkpointTTL>0?"checked":"toGate",70,159,19,cyan);digits(to_string(int(max(0.f,station.finish-me.s))),310,155,23,white,1);label("meters",318,162,15);
  }else if(course>=2){
   if(phase==Start&&style<3&&Bind31::cfg.tips){plate(523,483,551,53);label("padIntro",800,498,21,white,.5);}
   if(phase==Drive){
    int y=championship?200:148;
    rect(48,y,290,45,ink,.85,8);label("mapAir",67,y+14,17,gold);
    digits(to_string(rings),166,y+10,24,white,1);
    label("mapBoost",189,y+14,17,accent[course]);digits(to_string(padHits),318,y+10,24,white,1);
    if(course>=9){
     auto p=road(me.s).p;
     int place= p.x>339?14:p.y>80?17:p.x>200?(p.y<-130?15:13):p.y>42&&p.x>85?18:p.y<-140?16:abs(p.x)<85?(p.y>-24?4:12):19;
     for(int q=0;q<int(hallSigns.size());q++)if(localS(me.s)>panes[2*q]-36&&localS(me.s)<panes[2*q+1]+3)place=hallSigns[q];
     int broken=0;for(int j=0;j<int(panes.size());j++)broken+=smashed[j].time>=0;
     rect(49,y+51,288,40,ink,.82,7);label(fieldMap()?id("track",course):inTunnel(me.s)?((course==19||course==22)?"aquarium":course==20?"jumpRoof":course==21?"freight":"tunnelIn"):id("where",place),67,y+60,19,accent[course]);
     if(course>=15&&showLights){
      label("fireStat",209,y+62,15,muted);
      digits(to_string(showCount())+"/"+to_string(fireworks.size()),318,y+58,22,white,1);
     }else if(!panes.empty()){label("smashCount",200,y+62,15,muted);digits(to_string(broken)+"/"+to_string(panes.size()),318,y+58,22,white,1);}
    }
    float m=localS(me.s);
    if((course==20&&m<530)||(course==21&&m<590)){
     int tier=m<218?floorAt(me.v):me.deck;
     int tint=course==20?(tier==2?0xfd87bb:tier==1?gold:cyan):accent[course];
     rect(49,y+98,288,43,ink,.88,6);
     label(course==20?id("tier",tier):m<156?"takePlane":m<443?"inPlane":"offPlane",192,y+110,18,tint,.5);
     rect(50,y+140,285*sat(m/(course==20?218.f:579.f)),3,tint);
    }
    if(me.turbo>0){
     rect(1257,581,279,38,ink,.87,7);label("padWin",1396,590,18,0x56ecff,.5);
     rect(1257,619,279*sat(me.turbo/(course==4?.63f:.83f)),4,0x23dcff);
    }else if(bonusTime>0&&ringBonus&&boost<Nitrous::capacity){
     float a=sat(bonusTime*6);
     rect(1257,581,279,38,ink,.86*a,7);label("ringWin",1396,590,18,gold,.5,a);
    }
   }
  }
  if(phase==Start&&style>=3){rect(523,483,551,53,ink,.89,9);label(id("rule",style),800,498,21,white,.5);}
  if(style==2&&course==14&&phase==Drive){
   rect(48,254,290,41,ink,.87,8);
   label(practiceTurn<0?"trainHint":"practiceInfo",65,264,18,cyan);
  }
  if(chapter){
   rect(49,203,308,41,ink,.79,6);label("strikes",70,215,17,white);
   for(int j=0;j<5;j++)rect(152+36*j,218,29,10,j<5-station.hits?(station.hits>2?orange:cyan):0x41506b);
   if(station.flash>0)label("passTitle",67,271,19,gold,0,sat(station.flash*3));
   if(phase==Drive)for(int j=0;j<4;j++){
    float d=me.s-station.finish*array<float,4>{.013f,.23f,.54f,.93f}[j];
    if(d>=0&&d<480){float a=sat(d/55)*sat((480-d)/48);rect(484,745,632,54,ink,.79f*a,6);label(id("teaser",j),800,761,22,white,.5,a);}
   }
  }
  else if(practiceTurn>=0)label("skipRecord",1246,102,18,muted);
  else {
  label(style==3?"driftbest":style==4?"rush":"record",1246,105,15,white);if(recordValue()>0)digits(recordText(),1528,97,26,lime,1);else label("dash",1528,107,10,lime,1);
  }
  if(ghostOn&&ghostTime>0&&(phase==Drive||phase==Start)){
   float d=me.s-(lap-1)*N-replay().s;
   rect(62,521,212,37,ink,.78,6);
   label(phase==Start?(demoTrace?"demo":hasPB()?"pb":"target"):d>=0?"ahead":"behind",77,531,18,0x88eaff);
   if(phase==Start)digits(timer(ghostTime),259,530,19,white,1);
   else{digits(to_string(int(abs(d))),232,530,20,white,1);label("meters",239,534,14);}
  }
  if(num>1&&phase==Drive)neighbours();
  if(championship){plate(46,147,295,40);label("cupHud",78,158,18,white);label(id("stage",min(3,cup.completed+1)),313,156,21,lime,1);}
  if(phase==Drive&&ghostOn&&ghostTime&&checkpointTTL>0){
   plate(50,450,297,49);label("sector",67,466,17,muted);digits(to_string(segment),144,462,22);
   int cc=advantage<=0?lime:orange;label(advantage<=0?"gain":"loss",183,463,21,cc);
   char buf[22];snprintf(buf,sizeof(buf),"%.2f",abs(advantage));digits(buf,292,462,21,cc,1);label("seconds",305,468,15);
  }
  if(chapter){
   rect(60,757,379,75,ink,.85,9);label("station",80,774,19,white);
   rect(83,809,331,4,muted);rect(83,809,331*sat(me.s/station.finish),4,cyan);
   for(int k=0;k<5;k++)disc(83+331.f*gates[k]/station.finish,811,5,k<station.passed?lime:white);
   disc(83+331.f*sat(me.s/station.finish),811,7,0xffb85c);
  }else trackMap(58,633,.434,true);
  if(assist){rect(62,570,96,32,ink,.68,6);label("t40",111,577,17,lime,.5);}
  int v=speedKmh(me.v);
  digits(to_string(v),1483,697,100,palette.code,1,15);label("speed",1549,782,16,palette.speed,1);
  rect(1491,706,54,55,palette.main,1,9);digits(gear?to_string(gear):"R",1522,717,32,ink,.5);
  for(int j=0;j<30;j++)rect(1228+10.4f*j,811,8,13,j<rev*30?(j>=26?orange:white):0x536374,1,3);
  auto &kit=gasKit;
  label("nitro",1226,839,16,palette.code);
  for(int n=0;n<5;n++){
   float x=1303+47*n,q=sat(boost-n);
   rect(x,839,43,16,0x34495e,.98,4);
   if(q>.005f)rect(x,839,43*q,16,q>=1?(kit.received>0?gold:palette.main):palette.speed,q>=1?1:.65f,4);
   if(q>=1)rect(x+3,841,36,2,white,.54f,1);
  }
  if(phase==Drive&&!archivePlay){
   bool active=kit.left>0;
   const char *state=active?(kit.full()?"maxBag":kit.links>1?"multiBag":"jetBlast"):kit.empty>0?"noBag":
     kit.received>0?"oneBag":kit.count()?(allNitro?(pad.live?"rbAll":"tapAll"):(pad.live?"rbBag":"tapBag")):"gainBag";
   rect(1216,639,321,42,ink,.91,7);
   label(state,1231,650,18,!active&&kit.empty>0?orange:jetColor);
   digits(to_string(kit.count())+"/5",1520,649,20,white,1);
   if(active){
    rect(1391,643,55,32,jetColor,1,5);
    label("mulJet",1402,653,13,ink);digits(to_string(kit.links),1439,648,21,ink,1);
    for(int i=0;i<5;i++){
     float x=1216+i*65.f;
     rect(x,682,60,6,0x2d4058,.8f,2);
     if(i<kit.links)rect(x,682,60*sat(kit.clocks[i]/Nitrous::duration),6,jetColor,1.f,2);
    }
   }
  }
  if(phase==Start){
   // 驾驶键提示统一交给 Guide31，显示实际键位。
   float left=clamp(countdown,0.f,3.f);
   plate(613,406,368,62);
   for(int k=0;k<5;k++){
    bool lit=left<=(4-k)*.65f+.42f;
    rect(635+k*67,418,57,9,lit?(left<=.42f?lime:orange):0x435062);
   }
   label(left<=.42f?(primed?"holdGas":"revNow"):"launchHelp",800,437,left<=.42f?22:16,left<=.42f?lime:muted,.5);
   string n=to_string(min(3,int(countdown)+1));digits(n,797,254,142,ink,.5,17);digits(n,792,247,142,lime,.5,17);
  }else if(phase==Drive){
   float jump=10000;for(int j:jumps)jump=min(jump,upcoming(me.s,j));
   string hint;int c=lime;int distance=-1;
   Corner corner(me.s,maneuver.sign);
   if(maneuver.turn>0)hint="uSpin";
   else if(corner.turn&&gear&&(corner.toStart<=68||corner.toStart<=corner.braking(abs(me.v),corner.target(cars[pick].grip*1.29f))+23)){
    float d=corner.toStart,v=abs(me.v),target=corner.target(cars[pick].grip*1.29f);
    bool seen=coach.id==corner.turn->start;
    const char* tip=d>0?"turnHint":"holdArc";
    if(d>13){
     distance=int(d);
     float stopping=corner.braking(v,target);
     if(d<stopping+9&&v>target+2){tip="braking";c=orange;}
     else if(d<stopping+20&&v>target+2){tip="wind";c=gold;}
    }else if(seen&&coach.bumped){tip="scrape";c=orange;}
    else if(d>=3&&(!seen||coach.held==0)){tip="flick";c=cyan;}
    else if(seen&&coach.held>0&&coach.started>13){tip="early";c=gold;}
    else if(seen&&coach.held>0&&coach.started<3){tip="late";c=gold;}
    else if(me.arc.side&&me.arc.beta*me.steer<-.13f){tip="arcCatch";c=cyan;}
    else if(me.arc.active&&corner.untilExit>11){
     tip=me.power<.26f?"arcGas":abs(me.arc.beta)>.45f?"arcLock":"holdArc";c=cyan;
    }
    else if(seen&&coach.apexV>target*1.18f&&v>target*1.17f&&corner.untilExit>16){tip="fastIn";c=orange;}
    else if(corner.untilExit<8&&seen&&coach.held>.5f){tip="clean";c=lime;}
    else if(corner.untilExit<17){tip="counter";c=cyan;}
    else if(d<2&&(!seen||coach.held==0)&&corner.side*me.steer<.3f){tip="late";c=gold;}
    hint=tip;
    rect(664,143,267,36,ink,.88,8);
    if(me.arc.side&&abs(me.arc.beta)>.13f&&d<=6&&maneuver.turn<=0){
     // 读数取实际显示姿态与速度方向的夹角，掉头和倒车不显示。
     float delta=remainderf(me.bodyYaw-maneuver.base-atan2f(maneuver.sign*me.vx,max(1.f,v)),2*PI);
     int deg=min(90,int(abs(delta)/D+.5f));
     label("slideAngle",686,151,17,cyan);
     rect(757,157,82,5,muted,.3f,2);
     if(deg>0)rect(757,157,82*sat(deg/42.f),5,cyan,.98f,2);
     digits(to_string(deg),893,150,21,white,1);
     label("degree",897,150,9,white);
    }else{
     label(corner.hairpin?(corner.side>0?"apexRight":"apexLeft"):(corner.side>0?"t27":"t28"),685,151,17,cyan);
     digits(to_string(int(target*3.6f)),854,151,20,white,1);
     label("speed",913,154,13,muted,1);
    }
   }
   else if(!gear)hint="backGear";
   else if(maneuver.sign<0){hint="against";c=orange;}
   else if(perfectStart&&elapsed<1.59f)hint="launch";else if(elapsed<.81)hint="t37";
   else if(air>.025||flash>0){hint=air>.025?"t23":"t25";distance=round(jumpDist);}
   else if(jump<100){hint="t22";distance=int(jump);}
   else if(wall>0){hint="t64";c=orange;}
   else if(abs(me.drift)>.3)hint="t66";
   else if(me.nitro)hint="nos";
   else if(slipstream>.37f)hint="tow";
   else {
    float curve=road(me.s+min(65.f,me.v*1.48f)).curve;
    if(abs(curve)>.017&&me.v>12){hint=curve>0?"t27":"t28";if(me.v>safeSpeed(me.s,17)+2)c=orange;}
   }
   if(!hint.empty()){
    rect(669,73,251,61,ink,.84,13);label(hint,distance<0?800:750,90,27,c,.5);
    if(distance>=0){digits(to_string(distance),869,88,30,white,1);label("meters",876,100,16);}
   }
   if(lastLap&&elapsed-lastLine<3&&bonusTime<=0&&!Corner(me.s,maneuver.sign).turn){label("t47",743,166,24,lime,1);digits(timer(lastLap),760,161,31);}
  }
 }
 if(panel==Conditions)climatePanel();else if(panel==Options)optionsPage();
 else if(phase==Finish||phase==Pause||help){
  rect(-1700,-950,5000,2850,ink,.67);
  float y=help?91:204;rect(443,y,714,900-2*y,ink,.97);rect(443,y,714,6,lime);
  if(help){
   label("guide",503,142,49);label("help458",1095,160,21,lime,1);
   for(int j=0;j<14;j++)label(id("help",j),510,222+j*36,20,j%2?muted:white);
   label("close",510,741,22,lime);label("lightKeys",1095,741,20,muted,1);
  }else if(phase==Pause){
   label("t29",508,271,56);peakStat(me.peak,510,344,1085,28);label("resume",511,401,29,lime);label("reset",511,474,27);label("leave",511,547,27);label("optsGuide",511,617,21,muted);
  }else{
   label(failed?"timeup":newBest?"t34":"t33",509,262,55,failed?orange:lime);
   peakStat(me.peak,512,332,1085,30);
   if(num>1)digits(to_string(rankNow)+"/6",1080,261,61,white,1,7);
   label(style==3?"driftScore":"t35",512,391,26,muted);digits(style==3?to_string(int(driftPoints)):timer(elapsed),1085,372,44,white,1);
   label(style==3?"driftbest":style==4?"rush":style==1?"trial":"t74",512,468,26,muted);if(recordValue()>0)digits(recordText(),1085,452,44,lime,1);else label("dash",1085,462,14,lime,1);
   if(course>=2&&style!=3){label("mapAir",512,517,18,muted);digits(to_string(rings)+"/"+to_string(gaps.size()),1085,511,22,gold,1);}
   if(style==3){label("maxcombo",512,517,18,muted);digits(to_string(topCombo),1085,511,22,lime,1);}
   rect(510,553,573,1,muted,.37);label("again",512,605,24,lime);label("leave",1087,605,24,white,1);
  }
 }
 if(panel==Home&&!help&&(phase==Pause||phase==Finish)){
  boardBadge29(708,146);
  if(mixedNotice29()){plate(535,714,530,48);label(mixed29?"ryMixed29":"ryPolicy29",800,725,24,gold,.5);}
 }
 drawHover();
 if(saveIssue)label("saveError",800,864,20,orange,.5);
 if(noteTime>0&&panel==Home){rect(640,749,306,53,ink,.92,10);label(message,800,764,23,lime,.5);}
 glDisable(GL_BLEND);
}
