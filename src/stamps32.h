#pragma once
// 路面可交互物体的几何与物理共用里程和横向范围。普通加速带不产生垂向力。
void stamps(){
 glUseProgram(0);glDisable(GL_TEXTURE_2D);glEnable(GL_BLEND);glDepthMask(false);
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 bool nightView=raceWeather()==3;
 auto visible=[](float s,float limit=194){
  V d=road(s).p-eye;return d.dot(view)>-13&&d.dot(d)<limit*limit;
 };
 glBegin(GL_QUADS);
 auto block=[](float at,float x,float width,float length,float z,int tone,float alpha){
  auto a=road(at),b=road(at+length);
  color(tone,alpha);vertex(a.pos(x,z));vertex(a.pos(x+width,z));vertex(b.pos(x+width,z));vertex(b.pos(x,z));
 };
 for(auto& z:zones){
  if(!visible(z.s)||inGap(z.s))continue;
  const float x=z.x;
  for(int j=-4;j<4;j++){
   block(z.s+j,x-2.34f,4.68f,1,.036f,0x08699a,nightView?.39f:.65f);
   for(int s:{-1,1})block(z.s+j,x+2.08f*s-.04f,.08f,.96f,.052f,0x6af5ff,.92f);
  }
  for(int j=-2;j<2;j++){
   float s=z.s+1.95f*j;
   auto a=road(s),b=road(s+.61f),c=road(s+1.2f),d=road(s+1.78f);
   float t=.54f+.46f*sinf(j*1.33f-clockT*6.2f);
   for(int side:{-1,1}){
    color(0x53edff,.6f+.27f*t);vertex(a.pos(x+side*1.73f,.066f));vertex(b.pos(x+side*1.73f,.066f));
    color(0xd4ffff,.85f+.15f*t);vertex(d.pos(x,.066f));vertex(c.pos(x,.066f));
   }
  }
 }
 if(style==3&&!archivePlay&&phase!=Menu){
  for(auto& z:Slide32::zones){
   if(!visible(z.start,232))continue;
   float trigger=z.start-Slide32::window(z,max(16.f,me.v));
   for(int i=0;i<=2;i++){
    float line=trigger+2.f*i;
    if(inGap(line))continue;
    for(float side:{-1.f,1.f})block(line,side<0?-6.6f:2.02f,4.58f,.28f,.068f,0x46f3cf,.46f+.16f*i);
   }
   // 短箭头指向弯心。断桥和路面间保留空隙。
   for(int j=0;j<3;j++){
    float s=z.start-2.f-3*j;
    if(inGap(s)||inGap(s+1.7f))continue;
    auto r=road(s),a=road(s+1.5f);
    color(0x8ffbdb,.81f);
    for(float i:{-1.f,1.f}){
     auto b=road(s+1.5f+1.35f*i);
     vertex(b.pos(-z.side*1.25f,.083f));vertex(b.pos(-z.side*.42f,.083f));
     vertex(a.pos(z.side*1.17f,.083f));vertex(a.pos(z.side*.34f,.083f));
    }
   }
   for(int j=0;j<=int(z.finish-z.start);j+=3)if(!inGap(z.start+j))
    block(z.start+j,z.side*6.02f-.15f,.30f,2.05f,.068f,0xffb95e,.9f);
  }
 }
 if(visible(0)){
  for(int i=0;i<24;i++)for(int j=0;j<3;j++)block(-.82f+j*.56f,-6.72f+i*.56f,.556f,.558f,.048f,(i+j)%2?0xfaf4e7:0x0b1115,.91f);
 }
 for(int i=0;i<4;i++)if(visible(gates[i])){
  auto r=road(gates[i]);
  int k=style!=4?0xeaf4f2:i<stage?0x37687b:i==stage?0xffb132:mint;
  block(gates[i],-6.78,13.56,.27f,.05f,k,.78f);
  if(style==4){
   for(float d:{-1.f,1.f}){
    V a=r.pos(d*6.8f,.1f),b=r.pos(d*6.8f,5.5f);
    color(k,.85f);V stripe=r.right()*.08f;
    vertex(a-stripe);vertex(a+stripe);vertex(b+stripe);vertex(b-stripe);
    color(k,.17f);stripe=stripe*3.5f;
    vertex(a-stripe);vertex(a+stripe);vertex(b+stripe);vertex(b-stripe);
   }
   color(k,.98);vertex(r.pos(-6.81f,5.34f));vertex(r.pos(6.81f,5.34f));vertex(r.pos(6.81f,5.53f));vertex(r.pos(-6.81f,5.53f));
  }
 }
 glEnd();glDepthMask(true);glDisable(GL_BLEND);glUseProgram(program);
}
