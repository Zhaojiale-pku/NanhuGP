// 双机位对切，救护站监护声和灯光共用同一导演时间。
namespace Cinema {
void suit24(int index,V pos,V dir,float len,int side){
 auto &a=May::cast;a.init("cloudship24.bin");a.begin();glUseProgram(shader);
 if(len>0)Field::bone24(a,index,pos,pos+dir,len,side);
 else a.at(index,pos,-90);
 a.end();
}
void facialMesh23(bool f,float speech,float blink,float glance){
 auto &a=May::cast;a.init("cloudship24.bin");a.begin();glUseProgram(shader);
 glUniform3f(field("expression23"),speech,blink,glance);glUniform1f(field("faceRole23"),f?2.f:1.f);
 a.at(performer22==3&&scene>=4?23:f?22:20,{0,-.007f,-.811f},-90,{1.09f,1.06f,1.08f});
 a.end();glUniform1f(field("faceRole23"),0);
}
void set22(int s,bool radio){
 bool sick=s==5||(s==1&&radio),home=s==6||(s==3&&radio);
 int glow=home?0xffbf69:sick?0xc9f7e5:0xff9949;
 box({0,0,-.09f},{45,48,.16f},0x25333c,4);
 box({0,14,3},{49,.6,9},0x142630);
 for(int j=-8;j<=8;j++){
  float z=2+.3f*sinf(j);
  box({j*1.71f,8.f,z},{1.37f,.15f,2.9f},0x224158,4);
  for(int i=0;i<3;i++)box({j*1.71f+i*.21f,7.74f,z-1+i*.49f},{.135,.09,.074},i?glow:0x90e1ff,1);
 }
 for(int j=-5;j<6;j++){
  float x=j*2.18f+.52f;
  box({x,3.9f,1.96f},{.11f,.15f,4.1f},0x384048,5);
  box({x,3.7f,3.13f},{1.48f,.11f,.055f},glow,1);
  if(sick||home){
   box({x+1.08f,3.94f,1.9f},{2.05f,.05f,3.8f},sick?0x527676:0x585f6b,3);
   box({x+1.08f,3.8f,1.02f},{2.09f,.06f,.067f},0x8e9d8f,5);
  }else{
   rod({x,3.89f,2.99f},{x+1.57f,3.89f,3.77f},.05f,0x819898);
   for(int k=0;k<30;k++){
    float h=fmodf(t*8+k*.831f,4.1f),y=4.7f+1.6f*cosf(k*21+j);
    float xx=x+sinf(k*4+j)*1.25f;
    rod({xx,y,4-h},{xx+.022f,y,3.88f-h},.0024f,0x678290);
   }
  }
 }
 sign(home?"rest22":sick?"tent22":s==3?"night22":s==1?"trailer22":"hill22",{.11f,3.53f,2.31f},1.69f);
 for(int d:{1,-1}){
  float x=2.8f*d;
  box({x,1.75f,1.56f},{.088f,.11f,3.18f},0x56616c,5);
  box({x,1.61f,1.93f},{.14f,.22f,1.46f},glow,1);
  for(int i=0;i<3;i++){
   box({x+d*.09f*i,2.51f,.244f+.481f*i},{1.65f,.85f,.46f},home?0x745647:0x3f5045,3);
   for(int j:{-1,1})box({x+d*.09f*i+j*.63f,2.51f,.245f+.481f*i},{.063f,.89f,.48f},0x777767,5);
  }
 }
 if(sick){
  for(int j=0;j<2;j++){
   float x=j*3.51f-1.88f;
   box({x,2.1f,.74f},{2.04f,.84f,.152f},0xc0cfc8,3);
   for(int d:{-1,1})rod({x+.7f*d,2,.017f},{x+.7f*d,2,.81f},.046f,0x819397,5);
   rod({x,2.4f,.1f},{x,2.4f,1.94f},.023f,0xbed3c7,5);
   box({x,2.44f,1.52f},{.85f,.28f,.54f},0x1a2427);
   box({x,2.292f,1.52f},{.77f,.014f,.47f},0x041622,1);
   float beat=0;for(float u:{8.13f,9.79f,11.65f})beat+=within(u,u+.29f,.065f);
   if(s==5)for(int i=0;i<65;i++){
    float v=fmodf(i*.016f+t*.69f,1.f);
    box({x-.34f+i*.0106f,2.265f,1.55f+.122f*sinf(v*44)*expf(-89*(v-.6f)*(v-.6f))},{.012,.014,.017},0x5ae8ae,1);
   }
   if(beat>.04)oval({x+.34f,2.238f,1.73f},{.071f,.044f,.065f},0xa1ffd8,1);
  }
 }else if(!home){
  auto &kit=s==3?Field::kit:Field::hardware22;kit.init(s==3?"convoy24.bin":"hardware24.bin");
  kit.begin();glUseProgram(shader);
  for(int d:{1,-1}){
   V p{d*5.34f,3.8f,0};
   push(p,184-d*23);kit.at(s==3?2:3,{});
   if(s==3){for(int a:{-1,1})for(float y:{-1.66f,1.681f})kit.at(3,{a*.918f,y,.477f},0,{a*.366f,.477f,.477f});}
   else for(int a:{-1,1})for(float y:{-2.357f,-1.107f,2.368f})kit.at(4,{a*.938f,y,.556f},0,{float(a),1,1});
   pop();
  }
  kit.end();
 }
}
void screen22(){
 compile();int s=mission.reel;scene=4+s;t=mission.film;
 glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,atlas);glUseProgram(shader);
 glUniform1i(field("place"),scene);glUniform1f(field("tick"),t);
 glViewport(0,0,W,H);glDepthMask(true);glDisable(GL_BLEND);glEnable(GL_DEPTH_TEST);
 glClearColor(.033,.054,.082,1);glClear(GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT);
 int left=s==3||s==6?4:s==4?2:0,right=s==1||s==5?1:s==2?2:s==4?0:3;
 bool phone=s==1||s==3||s==4;
 bool b=false;float since=t;
 for(auto &a:lines22)if(a.scene==s&&t+.22f>a.start){b=a.role==right;since=t-a.start+.22f;}
 bool establishing=t<1.4f||(!phone&&t>lengths22[s]-2.4f);
 float spread=s==5?.396f:.53f;
 V first{-spread,0,0},second{spread,.024f,0};
 bool detail=(s==6&&t>4.1f&&t<7.54f)||(s==5&&t>16.4f);
 if(establishing)dolly({-1.78f+t*.14f,-5.21f+.18f*sin(t),1.214f},{0,.31f,1.29f},33);
 else if(detail)dolly({-.026f,-1.39f,1.274f},{s==5?0.f:.243f,-.092f,1.052f},24);
 else if(s==5&&t>7.6f&&t<12.9f)dolly({.08f,-2.72f+(t-7.6f)*.17f,1.64f},{0,-.106f,1.493f},26);
 else{
  int who=b?right:left;float x=b?spread:-spread;
  float z=(who==4||who==1)?1.496f:1.588f;
  dolly({(b?-1:1)*(.431f-.032f*since),-1.14f+.037f*since,z+.027f*sinf(.56f*t)},{x*.79f,-.035f,z-.015f},25.f+.34f*cosf(t));
 }
 set22(s,phone&&b);lensPass(2,establishing?.72f:detail?3.38f:2.54f);
 for(int j=0;j<2;j++){
  if(phone&&j!=int(b))continue;
  performer22=j?right:left;
  int role=performer22==1||performer22==4?2:performer22==2?3:1;
  float down=3.1f+sinf(t*1.67f+j)*1.4f+(phone?5.4f:0);
  if(s==5)down+=9*at(12.3f,14.13f);
  if(s==6)down+=13*within(3.8,11.7,1.38);
  float give=phone?.98f:s==6&&j?1:s==5?(j?.74f:0.f)+(j?.26f:1.f)*at(14.8f,17.03f):s==2&&j?.45f:0;
  float yaw=phone?32:64;
  person(role,j?second:first,(j?-yaw:yaw)+sinf(t)*2,down,(j?-1:1)*(6+cosf(t*2)*2),j?-.43:.43,0,0,give);
 }
 performer22=-1;lensPass(3);glUseProgram(0);glActiveTexture(GL_TEXTURE0);ui();
}
}
