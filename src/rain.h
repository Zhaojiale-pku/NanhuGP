// 基于世界坐标的雨丝和轮胎水雾，镜头转动时粒子留在原处。
void precipitation(){
 int kind=activeSky();
 bool snow=kind==4,petals=activeSeason()==0,leaves=activeSeason()==2;
 if((sortie&&roofed(me.s))||(!rainy()&&!snow&&!petals&&!leaves))return;
 glUseProgram(0);glEnable(GL_BLEND);glDepthMask(false);
 unsigned seed=72;
 auto random=[&](){seed=seed*1664525+1013904223;return float(seed>>8)/16777216;};
 V right=view.cross(Z).unit(),up=right.cross(view);
 float time=phase==Menu?clockT:elapsed;
 if(!roofed(me.s)&&!rainy()){
  // 粒子锚定在世界坐标里，暂停时保持原位。
  int amount=snow?6200:740;
  glBegin(GL_QUADS);
  for(int i=0;i<amount;i++){
   float drift=random()*6.28f,w=snow?.52f:1.2f;
   auto wrap=[](float x,float n){return x-n*floorf(x/n+.5f);};
   float h=wrap(random()*31-eye.z-time*(snow?2.6f:1.6f),31);
   V d={wrap(random()*65-eye.x+time*w+.58f*sinf(time+drift),65),wrap(random()*65-eye.y+time*.76f,65),h};
   float depth=d.dot(view);if(depth<1.5f||depth>32||abs(right.dot(d))>depth*1.34f)continue;
   float a=snow?.024f:.062f;V center=eye+d;
   V u=right*(a*cosf(drift+time*w))+up*(a*sinf(drift+time*w));
   V v=view.cross(u)*(snow?.89f:.48f);
   color(snow?0xdbeaff:petals?0xffb1c9:(i%2?0xff903a:0xfac65b),.86f*sat(depth/5)*sat((32-depth)*.14f));
   vertex(center-u);vertex(center+v);vertex(center+u);vertex(center-v);
  }
  glEnd();
 }
 if(!rainy()){glDepthMask(true);glDisable(GL_BLEND);return;}
 if(!roofed(me.s)){
  auto cycle=[](float x,float n){return x-n*floorf(x/n+.5f);};
  glBegin(GL_LINES);
  for(int i=0;i<(kind==5?9900:5000);i++){
   float t=time*(16+random()*5);
   V d={cycle(74*random()-eye.x+t*.16f,74),cycle(74*random()-eye.y+t*.04f,74),cycle(25*random()-eye.z-t,25)};
   float forward=d.dot(view);
   if(forward<.96f||abs(d.dot(right))>forward*1.46f||d.z< -8)continue;
   float a=sat(1.f-forward/40)*sat(forward/5)*(kind==5?.48f:.31f);
   V q=eye+d;
   color(0xacd7f8,0);vertex(q);
   color(0xe7f4ff,a);vertex(q+V{.068f,.017f,-.42f}-road(me.s).forward()*max(0.f,me.v*.009f));
  }
  glEnd();
 }
 glBegin(GL_TRIANGLES);
 for(int i=0;i<num;i++){
  auto &car=grid[i];if(car.v<8||car.lift>.1f||car.finished||(car.pos()-eye).len()>72)continue;
  auto base=road(car.s);
  for(float s:{-1.f,1.f})for(int j=0;j<52;j++){
   float t=fmodf(random()+time*2.45f,1.f);
   float sz=.11f+.6f*t;
   V p=car.pos()+base.right()*(s*(.71f+.48f*t)+.48f*t*(random()-.5f))-base.forward()*(1.77f+t*car.v*.128f)+Z*(.07f+t*random()*.79f);
   if((p-eye).len()<1.3f)continue;
   for(int k=0;k<6;k++){
    color(0xc8d6df,.103f*(1-t)*sat(car.v/35));vertex(p);
    color(0xcddeed,0);for(int l=k;l<=k+1;l++)vertex(p+(right*cosf(l*PI/3)+up*sinf(l*PI/3))*sz);
   }
  }
 }
 glEnd();glDepthMask(true);glDisable(GL_BLEND);
}
