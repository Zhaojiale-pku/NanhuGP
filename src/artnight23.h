// 黄高校园科技文化艺术节。实景舞台、沿路连续光拱和点阵飞行表演，反射光按世界位置计算。
void lanternFair23(){
 if(course!=26||chapter||sortie||eraPage)return;
 float beat=clockT*1.91f;
 V side=view.cross(Z).unit(),up=side.cross(view);
 const int cyan=0x36ebff,pink=0xff428e,gold=0xffb653,violet=0x9052ff;
 glActiveTexture(GL_TEXTURE0);glUseProgram(0);glDisable(GL_TEXTURE_2D);
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 auto line=[&](V a,V b,float r,int tint,float alpha=1){
  V w=(b-a).cross(view).unit()*r;
  color(tint,alpha);vertex(a-w);vertex(a+w);vertex(b+w);vertex(b-w);
 };
 auto arc=[&](int i,float th){
  auto s=road(i);float r=8.14f+.33f*cosf(i*.32f);
  return s.pos(r*cosf(th),.2f+9.34f*sinf(th));
 };
 auto in=[&](V p){return (p-eye).len()<247&&(p-eye).dot(view)>-8;};
 glBegin(GL_QUADS);
 for(auto [start,len]:{pair<int,int>{20,72},{258,142},{944,169},{1518,90},{2090,130},{2748,154},{3294,87},{3648,86}}){
  for(int i=start;i<start+len;i+=start==944?4:7){
   if(!in(road(i).p))continue;
   int rgb=(i/21)%3==0?pink:(i/21)%3==1?cyan:violet;
   for(int j=0;j<34;j++){
    float a=PI*j/34,b=PI*(j+1)/34;
    V x=arc(i,a),y=arc(i,b);
    line(x,y,.155f,0x182136);line(x-view*.16f,y-view*.16f,.051f,j%9==1?gold:rgb);
    if(start==944&&i<start+len-4){
     color(0x171938,.5f);vertex(x);vertex(y);vertex(arc(i+4,b));vertex(arc(i+4,a));
     if(!(j%4))line(x,arc(i+4,a),.038f,0xa09fff,.79f);
    }
   }
  }
 }
 glEnd();
 auto stage=[&](V base,V x,float scale){
  if((base-eye).len()>426)return;
  V y=Z.cross(x);x=x*scale;y=y*scale;V z=Z*scale;
  auto p=[&](float a,float b,float c){return base+x*a+y*b+z*c;};
  auto slab=[&](float w,float a,float h,float b,float c,int tint){
   color(tint,1);vertex(p(w,b,h));vertex(p(a,b,h));vertex(p(a,b,c));vertex(p(w,b,c));
  };
  glBegin(GL_QUADS);
  slab(-23,23,0,.2f,2.14,0x0c1626);
  slab(-14,14,1.8f,0,11,0x080e26);
  for(int i=0;i<93;i++){
   float j=i*.298f-13.84f,k=1.17f+.42f*cosf(.31f*i+beat)+.294f*sinf(i*.73f+beat*1.8f);
   slab(j,j+.237f,2,-.021f,2+k*.49f,i<46?0x1b89aa:0xb32c68);
  }
  for(int d:{-1,1}){
   for(int i=0;i<6;i++){
    float j=14.47f+i*1.39f;
    float h=14.f-i*1.42f;
    slab(d*j,d*(j+1.22f),1.75f,.15f,h,0x142347);
    for(int r=0;r<(h-2)*4;r++)slab(d*j,d*(j+1.11f),1.97f+r*.25f,.06f,2.11f+r*.25f,
     (r+int(beat*5)+i*2)%25<6?gold:(d==1?cyan:pink));
   }
   for(int j=0;j<7;j++){
    line(p(d*14.1f,0,2+j*1.5f),p(d*14.6f,0,3.5f+j*1.5f),.053f,0x8b99a2);
    line(p(d*14.6f,0,2+j*1.5f),p(d*14.1f,0,3.5f+j*1.5f),.053f,0x596982);
   }
  }
  for(int j=0;j<7;j++)line(p(-23,-.11f,.3f+j*.24f),p(23,-.11f,.3f+j*.24f),.022f,j==6?gold:violet);
  for(int j=0;j<4;j++)line(p(-14,-.12f,10.86f+j*.12f),p(14,-.12f,10.86f+j*.12f),.026f,j%2?pink:cyan);
  glEnd();
  auto text3=[&](string key,float a,float b,float w,int tint){
   imageUV(key,p(-w,-.15f,b),p(w,-.15f,b),p(w,-.15f,a),p(-w,-.15f,a),tint);
  };
  text3("festTitle",4.72f,8.32f,12.43f,0xfff5dd);
  text3("festSite",8.92f,9.89f,10.4f,cyan);
  text3("festTheme",3.08f,4.09f,6.72f,gold);
  glDepthMask(false);glBlendFunc(GL_SRC_ALPHA,GL_ONE);glBegin(GL_TRIANGLES);
  for(int j=0;j<28;j++){
   float k=beat*.43f+j*.43f;int tint=j%5==0?gold:j%2?cyan:pink;
   V a=p(-20+j*1.5f,1.36f,11.3f);
   V b=a+z*(48+12*sinf(k))+y*(18*cosf(k))+x*(36*sinf(k));
   V w=(b-a).cross(view).unit()*(3.6f*scale);
   for(int i=0;i<7;i++){
    float h=1-i*.13f;color(tint,.061f);vertex(a);color(tint,.001f);vertex(b-w*h);vertex(b+w*h);
   }
  }
  glEnd();glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(true);
 };
 stage({-23,-8,1.3f},{.87f,.493f,0},.95f);
 stage({281,-54,1.31f},{.095f,-.995f,0},1.13f);
 stage({-131,-125,1.54f},{-.76f,.65f,0},.69f);
 glBlendFunc(GL_SRC_ALPHA,GL_ONE);glDepthMask(false);
 glBegin(GL_TRIANGLES);
 auto star=[&](V p,float r,int c,float alpha){
  if((p-eye).dot(view)<.5f)return;
  for(int i=0;i<6;i++){
   color(c,alpha);vertex(p);color(c,0);
   for(int j:{i,i+1})vertex(p+(side*cosf(j*PI/3)+up*sinf(j*PI/3))*r);
  }
 };
 // 双螺旋光点，在操场上方组成花瓣
 for(int i=0;i<576;i++){
  float a=i*PI/288,q=.24f*beat;
  float r=22+8*cosf(7*a+q)+2*sinf(19*a-q);
  V p=V{242,-30,76}+V{r*cosf(a),6*sinf(a*5+q),r*sinf(a)};
  star(p,.97f,i%7==0?pink:gold,.92f);star(p,2.6f,gold,.14f);
 }
 for(int i=0;i<480;i++){
  float a=i*PI/240,h=13+8*sinf(5*a+beat*.44f);
  star({-20+h*cosf(a),-5+4*cosf(3*a),53+h*sinf(a)},.58f,i%5?cyan:pink,.94f);
 }
 for(int i=0;i<790;i++){
  float x=cosf(i*42.716f),y=sinf(i*63.47f);
  V base=V{-25+x*13,-30+9*y,2.6f+1.03f*y+.27f*cosf(beat*2+i*3)};
  star(base,.123f,i%3==0?pink:i%3==1?cyan:gold,.98f);
 }
 for(int j=-8;j<85;j++){
  float s=me.s+j*2.5f;
  if(inGap(s))continue;
  auto r=road(s);int c=sinf(s*.089f)>.32?pink:cyan;
  float q=eased((s-me.s+7)/9)*eased((61-s+me.s)/49);
  for(int d:{-1,1}){
   V p=r.pos(d*6.81f,.91f);
   star(p,.49f,c,.79f);star(p,1.84f,c,.344f*q);
  }
 }
 glEnd();glDepthMask(true);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDisable(GL_BLEND);glUseProgram(program);
}
// 竞技演出与比赛状态分开，冲线时可重播最后数秒的真实驾驶数据。
#include "race_film32.h"
