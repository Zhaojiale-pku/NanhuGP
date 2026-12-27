void village(int k,float t){
 float h=atan2f(g.axis.y,g.axis.x)/D;
 auto at=[&](int id,V q,float ang=0,float s=1,float tilt=0){cast.at(id,site(q),ang+h,{s,s,s},0,tilt);};
 at(13,{18,0});at(13,{30,-18},90,.82f);at(13,{37,12},180,.86f);at(13,{1,5},90,.94f);
 at(14,{42,-12});at(14,{52,13},-22,1.68f);at(14,{14,-26},-91,1.66f);
 at(17,{11.7f,18});at(17,{24,26},-40);
 for(int i=0;i<12;i++){
  float a=i*2.399963f;
  at(13,{73+28*cosf(a),64*sinf(a),-.4f},i*32,.84f+.16f*(i%4));
 }
 if(k==4){
  Field::actor24(cast,site({2.23f+8.11f*(1-eased(t/5)),.44f,.936f}),h+181,2,Field::Idle,8.11f*eased(t/5)*5,2.61f*sin(PI*sat(t/5)));
  Field::actor24(cast,site({4.8f,2.3f,.867f}),h+211,3,Field::Idle,0,0,0,.93f,2.f);
 }
 if(k==3)return;
 if(k!=9&&k!=5)Field::actor24(cast,site({40.27f,-12,.316f}),h+176,4,Field::Child,0,0,k==8?g.link:0,.716f);
 if(k==4||k==6||k==7){
  Field::actor24(cast,site({17.93f,.24f,.42f}),h+182,2,Field::Seated,0,0,0,.963f);
  at(16,{17.38f,.18f,.59f+(k==7?g.link*.55f:0)},0);
  Field::actor24(cast,site({17,-1.49f,.937f}),h+25,1,Field::Beam,0,0,k==7?g.link:0);
 }else{
  at(16,{16.97f,2.64f,.39f},42);
  Field::actor24(cast,site({7.34f,16.68f,.94f}),h+171,2,k==5?Field::Help:Field::Idle);
 }
 for(int i=0;i<4;i++)rescuer(site({(i<2?9.f:38.f),i<2?14.78f+i*6.59f:-14.44f+(i-2)*4.08f,.944f}),h+(i<2?187:4),0,0,0,.119f);
 if(k>=6||k==5){
  float w=sin(g.stride)*sat(g.walkSpeed*.45f);
  V u{cosf(g.head),sinf(g.head),0};float yaw=h+g.head/D;
  bool carry=k==9||k==5;
  if(!carry){
   float press=k==6?sinf(PI*g.hand/.29f):g.link;
   V stance=k==7?site({16.97f,.21f,.935f}):g.p;
   bool giving=k==8&&g.link>0;
   Field::actor24(cast,stance,k==7?h:yaw,giving?0:1,k==7?Field::Beam:k==6&&g.hand>0?Field::Help:giving?Field::PassHelmet:Field::Idle,g.stride,g.walkSpeed,press);
  }
  else{
   float z=k==5?.447f:.763f+.023f*sinf(2*g.stride)-g.link*.251f;
   V middle=site(g.walk)+Z*z;
   cast.at(15,middle,yaw,{1,1,1},g.sway*4*sinf(g.stride*.5f));
   Field::actor24(cast,middle+Z*.141f,yaw,4,Field::Patient,0,0,0,.716f);
   for(int d:{-1,1})Field::actor24(cast,g.p+g.axis*(d*1.135f*u.x)+Z.cross(g.axis)*(d*1.135f*u.y),yaw,d<0?0:1,Field::Carry,g.stride+d*.09f,g.walkSpeed,k==5?1.26f:g.link,1,d);
  }
 }
}
void dust23(int k,float t){
 glUseProgram(0);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(false);
 V side=view.cross(Z).unit(),up=side.cross(view);
 glBegin(GL_TRIANGLES);
 for(int j=0;j<174;j++){
  float a=clockT*.127f+j*1.618f;a-=floorf(a);
  float b=sinf(j*317.32f);
  bool quake=k==8&&t>2.41f&&t<7;
  V q=site({j%2?42+8*b:20+5*b,j%2?-12+8*cosf(j*7):4*cosf(j*41),.57f+a*(quake?8:4)});
  q=q-g.axis*(a*8);float size=(.45f+a*3.97f)*(quake?1.62f:1);
  for(int i=0;i<7;i++){
   color(0xc0ac94,(quake?.149f:.052f)*sinf(a*PI));vertex(q);color(0xb4987c,0);
   for(int l:{i,i+1})vertex(q+(side*cosf(PI*l/3.5f)+up*sinf(PI*l/3.5f))*size);
  }
 }
 glEnd();glDisable(GL_BLEND);glDepthMask(true);glUseProgram(program);mode(0);
}
