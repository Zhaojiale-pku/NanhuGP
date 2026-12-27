// 专属镜头与布景。所有计时均走物理时钟，失败后不会误播最终场景。
void parallelLook(int camera){
 auto &q=station;float y=me.s,x=me.x,t=q.tail;
 if(q.intro){
  eye={-2.83f+.16f*sinf(clockT*.51f),-6.8f,1.25f};aim={1.24f,5.4f,1.91f};look(44);
 }else if(phase==Start&&countdown>1.32f){
  eye={1.f+countdown*1.55f,40+countdown*1.8f,7.8f};aim={15.3f,23.2f,6.48f};look(32);
 }else if(q.museum()){
  eye={x-1.75f+1.12f*sat((t-16)*.078f),y-6.34f,1.37f};
  aim={x,y+.4f,1.11f};look(41);
 }else if(q.ending&&t>=8.3f){
  eye={x-3.01f,y-3.24f,1.59f};aim={x-1.27f,y-.28f,1.04f};look(43);
 }else if(q.ending&&t>=4.25f){
  eye={x-4.47f,y+5.78f,1.24f};aim={x-.28f,y-1.6f,1.06f};look(45);
 }else if(q.ending){
  eye={x-4.05f,y+5.18f,1.42f};aim={x,y+.23f,.87f};look(42);
 }else if(backwards()){
  eye={x+1,y+7,2.35f};aim={x,y-20,1.55f};look(61);
 }else if(camera==2){
  eye={x,y+1.23f,1.51f};aim={x+3,y+32,1.98f};look(67);
 }else{
  float h=camera==1?2.34f:3.49f;
  float back=(camera==1?6.87f:8.85f)+me.jetZoom*.92f;
  float yaw=clamp(me.vx*.022f,-.18f,.18f);
  eye={x*.9f-.69f-yaw,y-back,h};
  aim={x*.84f+2.25f,y+18,1.01f+me.jetZoom*.54f};
  look((camera==1?53:57)+me.jetZoom*6+1.54f*me.burst,0,-yaw*4);
 }
}
void cinematicProps(){
 auto &q=station;float t=q.tail,x=me.x,y=me.s;
 glUseProgram(program);mode(0);
 if(!q.ending){
  for(auto &b:q.vehicles){
   float at=b.pos(elapsed);
   if(at-y< -17||at-y>395)continue;
   if(b.hit&&at-y<6&&at-y> -8)continue;
   Driver a;a.s=at;a.x=b.x();a.id=b.id;a.color=b.paint;a.v=b.speed;a.spin=at/.342f;
   if((eye-a.pos()).len()>3.2f)car(a);
  }
  return;
 }
 if(q.museum()){
  glPushMatrix();glTranslatef(x,y,0);tank.show();glPopMatrix();
 }else if(t>3.9f){
  float stop=sat((t-3.9f)/3.85f),p=y-7.14f-58*(1-stop)*(1-stop);
  glPushMatrix();glTranslatef(x-1.67f,p,.02f);saloon(true,p/.35f,0);glPopMatrix();
  if(t>8.26f){
   glPushMatrix();glTranslatef(x-1.21f,y-.33f,0);glRotatef(126,0,0,1);civil.show();glPopMatrix();
   float walk=1-sat((t-8.26f)/1.67f);
   glPushMatrix();glTranslatef(x-2.05f,y-.54f-walk*3,.028f*sinf(walk*29)*walk);
   glRotatef(-51,0,0,1);officer.show();glPopMatrix();
  }
 }
}
void endEffects(){
 if(!station.ending)return;
 float x=me.x,y=me.s,t=station.tail;
 glUseProgram(0);glDisable(GL_TEXTURE_2D);glEnable(GL_BLEND);glDepthMask(false);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 auto line=[](V a,V b,float r,int tint,float alpha){
  V u=(b-a).cross(view).unit()*r;
  color(tint,alpha);glBegin(GL_QUADS);vertex(a+u);vertex(b+u);vertex(b-u);vertex(a-u);glEnd();
 };
 auto glow=[](V p,float w,int c,float a){
  V u=view.cross(Z).unit(),v=u.cross(view);
  glBegin(GL_TRIANGLE_FAN);color(c,sat(a));vertex(p);
  color(c,0);for(int j=0;j<=20;j++)vertex(p+u*(w*cosf(j*PI*.1f))+v*(w*sinf(j*PI*.1f)));glEnd();
 };
 if(t<16){
  for(int j=0;j<58;j++){
   float q=fmodf(t*.45f+j*.618f,1.f);if(q>t*.51f)continue;
   V p{x+.61f*sinf(8*j+q*2)-q*.66f,y+1.71f+.22f*sinf(3*j)-q*min(6.f,me.v*.41f),.81f+q*(2.7f+.6f*cosf(j))};
   glow(p,.19f+q*.89f,0xc4d2dc,.24f*(1-q)*sat((16-t)*.25f));
  }
  if(t>8.25f){
   float walk=1-sat((t-8.26f)/1.67f),lift=sat((t-9.6f)*2)*sat((14.53f-t)*1.8f);
   float pat=.09f*abs(sinf((t-10.2f)*5.2f))*sat((12.14f-t)*2);
   V a{x-1.92f,y-.714f-walk*3,1.345f},b=a+V{.118f,.04f,-.259f+lift*.137f};
   V hand=b+V{.053f+lift*.303f,.124f,-.149f+lift*(.275f+pat)};
   auto limb=[](V a,V b,float r,float h,int c){
    V axis=(b-a).unit(),u=axis.cross(view).unit(),v=axis.cross(u);
    color(c,1);glBegin(GL_QUAD_STRIP);
    for(int i=0;i<=16;i++){V q=u*cosf(i*PI/8)+v*sinf(i*PI/8);vertex(a+q*r);vertex(b+q*h);}glEnd();
   };
   glDepthMask(true);
   limb(a,b,.077f,.066f,0x15243f);limb(b,hand,.067f,.047f,0x20304b);
   limb(hand,hand+V{.086f,.047f,-.021f},.046f,.036f,0xbd8665);
   for(int j=0;j<4;j++){
    V finger=hand+V{.067f,.017f+.017f*j,-.019f};
    limb(finger,finger+V{.059f,.012f,-.027f},.012f,.009f,0xc08a68);
   }
   glDepthMask(false);
  }
  if(t>4.25f){
   glBlendFunc(GL_SRC_ALPHA,GL_ONE);
   for(int side:{-1,1}){
    float pulse=.14f+.75f*sat(3*sinf(16*t+side*1.57f)),p=y-7.14f-58*powf(1-sat((t-3.9f)/3.85f),2);
    int tint=side<0?0x235afa:0xff2531;
    glow({x-1.67f+.35f*side,p-.12f,1.61f},1.05f,tint,pulse);
    glow({x-2+side,p+2,.05f},2.23f,tint,pulse*.41f);
    glow({x-1.5f+side,y,.1f},1.37f,tint,pulse*.19f);
   }
  }
 }else{
  color(0x329ab8,.112f);glBegin(GL_QUADS);
  for(auto p:{V{x-2.1f,y-3.8f,0},V{x+2.1f,y-3.8f,0},V{x+2.1f,y-3.8f,3.22f},V{x-2.1f,y-3.8f,3.22f}})vertex(p);glEnd();
  glBlendFunc(GL_SRC_ALPHA,GL_ONE);
  for(int j=0;j<156;j++){
   float q=fmodf(.147f*t+j*.41421f,1.f);
   V p{x+1.71f*sinf(j*3.78f)+.042f*sinf(t*4+j),y+3.58f*cosf(j*8.195f),q*3.24f};
   glow(p,.026f+.027f*sinf(j)*sinf(j),0x85f5ff,.59f*sinf(3.14f*q));
  }
  line({x-2.1f,y-3.8f,3.22f},{x+2.1f,y-3.8f,3.22f},.012f,0x69fff0,.56f);
 }
 glDepthMask(true);glDisable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glUseProgram(program);
}
