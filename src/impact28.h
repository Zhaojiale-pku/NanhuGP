// 落石尘团和入水水花在接触点生成。落水后扩散的水圈留在原始水线。
void impact28(){
 auto &b=wreck28;float time=b.age;
 V u=view.cross(Z).unit(),v=u.cross(view);
 glPushAttrib(GL_COLOR_BUFFER_BIT|GL_CURRENT_BIT|GL_DEPTH_BUFFER_BIT);
 // 翻车可见的防护底板、加强筋、传动轴和排气段，和轮组共用同一车体坐标。
 glUniform1i(un("group25"),1);
 glBegin(GL_QUADS);
 auto plate=[&](float x,float y,float z,float dx,float dy,float dz,int tint){
  V p=b.center()+b.world({x,y,z-.72f});
  V a=b.front*dx,l=b.left*dy,h=b.up*dz;
  glColor4ub(tint>>16,tint>>8,tint,5);
  auto slab=[&](V x,V y,V z){
   for(int d:{-1,1}){
    V n=z.unit()*d;glNormal3f(n.x,n.y,n.z);
    V o=p+z*d;vertex(o-x-y);vertex(o+x-y);vertex(o+x+y);vertex(o-x+y);
   }
  };
  slab(a,l,h);slab(h,a,l);slab(l,h,a);
 };
 plate(.031f,0,.158f,1.82f,.659f,.028f,0x363638);
 for(int side:{-1,1}){
  plate(.01f,side*.62f,.128f,1.73f,.04f,.038f,0x655f57);
  for(int i=0;i<8;i++){
   plate(-1.18f+i*.32f,side*.375f,.125f,.027f,.19f,.017f,0x4b4742);
   plate(-1.17f+i*.32f,side*.62f,.082f,.018f,.02f,.012f,0x989184);
  }
  plate(1.28f*side,0,.12f,.068f,.75f,.048f,0x28282a);
 }
 plate(1.46f,0,.104f,.412f,.58f,.036f,0x807970);
 plate(.18f,.02f,.105f,1.25f,.068f,.046f,0x605d59);
 plate(-.19f,-.27f,.119f,1.32f,.042f,.041f,0x93887c);
 plate(-1.49f,-.334f,.142f,.277f,.189f,.062f,0x837b70);
 plate(-1.79f,-.467f,.167f,.166f,.047f,.047f,0x766657);
 glEnd();
 glDepthMask(false);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glUniform1i(un("group25"),3);glBegin(GL_QUADS);
 auto fog=[&](V p,float w,float h,float seed,int tint,float alpha){
  color(tint,sat(alpha));
  glNormal3f(-1,-1,seed);vertex(p-u*w-v*h);glNormal3f(1,-1,seed);vertex(p+u*w-v*h);
  glNormal3f(1,1,seed);vertex(p+u*w+v*h);glNormal3f(-1,1,seed);vertex(p-u*w+v*h);
 };
 for(auto d:b.dust){
  float t=time-d.time;
  if(t<0||t>3.6f)continue;
  for(int i=0;i<18;i++){
   float h=hash25(i,337),j=hash25(i,977),a=i*2.4f;
   float spread=(.42f+3.46f*(1-expf(-t*2)))*d.strength;
   V p=d.p+V{cosf(a)*h,sinf(a)*h,j*.51f}*spread+Z*(.23f+t*.6f);
   fog(p,spread*.87f,spread*.76f,j+t*.061f,0xc4ab89,.42f*(1-ease(t/2.36f)));
  }
 }
 float t=b.wetAt>0?time-b.wetAt:99.f;
 if(t<2.9f)for(int i=0;i<166;i++){
  float a=i*2.4f,r=hash25(i,45),h=hash25(i,46);
  float dist=1.1f+t*(1.1f+r*5.4f);
  float z=t*(3.1f+h*7.6f-4.905f*t);if(z<0)continue;
  V p=b.splash+V{cosf(a)*dist,sinf(a)*dist,z};
  fog(p,.41f+r*.61f,.68f+.82f*h,h+t*.26f,0xe8faff,.81f*(1-ease(t/2.21f)));
 }
 glEnd();
 if(t<9.3f){
  glUniform1i(un("group25"),4);
  for(int j=0;j<6;j++){
   float age=t-j*.27f;if(age<0)continue;
   glBegin(GL_QUAD_STRIP);
   for(int i=0;i<=224;i++){
    float angle=2*PI*i/224.f;
    V f{cosf(angle),sinf(angle),0};
    float chop=fb(8*f.x+j*7.13f,8*f.y+t*.73f);
    float froth=fb(32*f.y-j*1.3f,32*f.x+t*.57f);
    float r=1.24f+3.38f*sqrtf(age+.13f)+.183f*sinf(7*angle+age)+.38f*(chop-.5f);
    float intensity=(.15f+.35f*froth)*ease(chop*1.2f)*(1-ease(t/6.3f));
    color(0xd6f6fd,intensity);vertex(b.splash+f*r+Z*.022f);
    color(0x93cfeb,0);vertex(b.splash+f*(r+.13f+.32f*froth)+Z*.021f);
   }
   glEnd();
  }
 }
 glPopAttrib();
}
