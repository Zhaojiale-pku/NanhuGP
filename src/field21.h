namespace Field {
using Cinema::push;using Cinema::pop;
struct Kit {
 GLuint buf=0;vector<pair<int,int>> part;
 void init(string name){
  if(buf)return;
  auto data=readFile<char>(name);
  size_t pos=0,bytes=0;
  while(pos<data.size()){
   int n;if(pos+4>data.size())throw runtime_error(name);
   memcpy(&n,data.data()+pos,4);pos+=4;
   if(n<1||pos+20ull*n>data.size())throw runtime_error(name);
   memmove(data.data()+bytes,data.data()+pos,20ull*n);
   part.push_back({bytes/20,n});pos+=20ull*n;bytes+=20ull*n;
  }
  glGenBuffers(1,&buf);glBindBuffer(GL_ARRAY_BUFFER,buf);glBufferData(GL_ARRAY_BUFFER,bytes,data.data(),GL_STATIC_DRAW);glBindBuffer(GL_ARRAY_BUFFER,0);
 }
 void begin(){
  glUseProgram(program);mode(0);glBindBuffer(GL_ARRAY_BUFFER,buf);
  glVertexPointer(3,GL_FLOAT,20,0);glNormalPointer(GL_BYTE,20,(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,20,(void*)16);
  glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
 }
 void end(){glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glBindBuffer(GL_ARRAY_BUFFER,0);}
 void at(int i,V p,float yaw=0,V scale={1,1,1},float pitch=0,float roll=0){
  auto a=part.at(i);push(p,yaw,pitch,roll);glScalef(scale.x,scale.y,scale.z);glDrawArrays(GL_QUADS,a.first,a.second);pop();
 }
} kit,hardware22,globe22;
#include "actor24.h"
float heading(Section r){return atan2f(r.ty,r.tx)/D;}
float lead(float m){
 if(m<=100)return 184-.78f*m;
 if(m<193)return 106-(m-100)*.62f;
 if(m<364)return mix(48.34f,0,eased((m-193)/171));
 if(m<=462)return 0;
 float t=(m-462)/178;
 return 49*t*t;
}
V plane(float m){
 float u=clamp(m,0.f,640.f),a=atanf(road(u).slope);
 float q=lead(m);
 return V{m+q,0, (m<193?5:road(u).p.z)+q*tanf(a)+max(0.f,m-640)*.21f};
}
// 货舱底板为机体原点。由同一条路径计算履带相对位移与尾板位置。
float offset22(float m){
 if(m<154)return 20.403f+(154-m)*.91f;
 if(m<174)return 12+(174-m)*.42015f;
 if(m<211)return 12*powf((211-m)/37,1.39f);
 if(m<690)return 0;
 float t=sat((m-690)/97);
 return 24.32f*t*t+max(0.f,m-787)*.98f;
}
float angle22(float m){return -.231f*(1-eased((m-156)/18))-.134f*eased((m-709)/54);}
float slope22(float m){
 if(m<640)return road(clamp(m,0.f,638.f)).slope*eased((m-170)/16);
 float u=sat((m-640)/140);
 return -.25643f*u*(4-3*u)+.49f*eased((m-748)/72);
}
V carrier22(float m){
 if(m>=640){
  float dz=max(0.f,m-787),off=offset22(m),z=m<787?me.pos().z:6.2665f;
  float theta=atanf(slope22(min(m,787.f))),hinge=12*cosf(theta),q=min(24.32f,off);
  float drop=min(q,hinge)*tanf(theta)+max(0.f,q-hinge)*tanf(theta-angle22(m));
  return {m+off,0,z+drop+.403f*dz};
 }
 float z=road(clamp(m,0.f,640.f)).p.z;
 float dz=max(0.f,m-640);
 float off=offset22(m);
 return {m+off,0,z+(m<174?-min(8.403f,off-12)*tanf(angle22(m)):0)+min(21.f,off)*slope22(m)+dz*.29f};
}
void planeBody22(float ramp,float gear){
 globe22.init("globe24.bin");globe22.begin();
 globe22.at(0,{});globe22.at(1,{-12,0,0},0,{1,1,1},0,ramp);
 if(gear>.002f)globe22.at(2,{},0,{1,1,gear});
 globe22.end();
}
void airlift(float m){
 if(m>N-90)m-=N;
 if(m< -90||m>980)return;
 if(sortie&&mission.part==1){
  push(carrier22(m),0,0,-atanf(slope22(m))/D);
  planeBody22(angle22(m)/D,1-eased((m-192)/49));pop();
  if(m>265&&m<880)for(int i:{-1,1}){
   V plane=carrier22(m)+V{float(i>0?-112:-168),float(i*104),66+21*sinf(m*.007f+i)};
   push(plane,i*3,6*i*sinf(m*.011f),-3);planeBody22(-53,0);pop();
  }
  if(m>415&&m<1080)for(int j=452;j<905;j+=3){
   auto wet=[](float x,float y){return V{x,y,.039f+.021f*sinf(.41f*x+clockT*2+.39f*y)};};
   for(int d:{1,-1})for(int l=0;l<12;l++){
    float width=4.6f+1.74f*sinf(j*.024f)+.69f*cosf(j*.041f);
    float a=d*(l*width),b=a+width*d;float w2=4.6f+1.74f*sinf((j+3)*.024f)+.69f*cosf((j+3)*.041f);
    Stunt::quad(wet(j,a),wet(j,b),wet(j+3,d*(l+1)*w2),wet(j+3,d*l*w2),0x486777,77);
   }
  }
  if(m<220)for(int j=134;j<155;j++){
   auto pt=[&](int i,float y,float z){return V{float(i),y,road(float(i)).p.z+z};};
   auto strip=[&](float a,float b,float z,int c){Stunt::quad(pt(j,a,z),pt(j,b,z),pt(j+1,b,z),pt(j+1,a,z),c,82);};
   strip(-6.74,6.74,-.007,0x454b50);
   for(int d:{1,-1})strip(2.55f*d,2.685f*d,.016,0xfbb334);
  }
  return;
 }
 V p=plane(m);float slope=m<193?0:m<640?road(m).slope:.21f*eased((m-640)/55);
 glUseProgram(program);mode(0);
 push(p,0,0,-atanf(slope)/D);
 Stunt::freighter.draw(0,.47f*(1-eased((m-221)/93)));pop();
 if(m<224){
  float x=p.x-48.7f;
  for(int j=0;j<57;j++){
   auto pt=[&](int i,float off,float dh){
    float t=i/57.f;
    return V{x-57+i,off,5*t*t*(3-2*t)+dh};
   };
   int c=j%5==1?0x6c7377:0x424a53;
   auto face=[&](float a,float b,float lo,float hi,int tint,int mat){Stunt::quad(pt(j,a,lo),pt(j,b,hi),pt(j+1,b,hi),pt(j+1,a,lo),tint,mat);};
   face(-7.55,7.55,-.002,-.002,c,73);
   for(int d:{-1,1}){face(7.15*d,7.35*d,.08,.08,0xfca327,72);face(7.42*d,7.42*d,0,.49,0x485569,70);}
  }
 }
}
void cut(float m){
 if(m>=340&&m<470){V p=plane(m);float u=eased((m-340)/130);eye=p+V{-79+66*u,-54,26};aim=p+Z*5;}
 if(m>=643&&m<755){eye=me.pos()+V{-22,-20,9};aim=me.pos()+V{11,0,6};}
}
// 空投切镜始终在净空走廊内。跟拍、翼侧、着陆机位不把摄影机埋进地形。
void camera(){
 auto a=road(me.s);V p=me.pos(),f=a.forward(),r=a.right();
 float s=me.s;
 if(mission.reel==8){
  float u=mission.film;
  float cut=eased((u-2.61f)/1.46f);
  eye=p+f*(5.2f-8.62f*cut)+r*(6.4f+1.38f*sinf(u*.51f))+Z*(1.27f+.55f*cut);
  aim=p+r*(2.18f-1.13f*cut)+Z*1.24f;look(37);return;
 }
 if(mission.part==3&&thread24.braced){
  auto h=road(1485);float u=thread24.progress;
  V hand=h.pos(5.43f,1.27f)+h.forward()*(4.75f-3.8f*u);
  eye=hand-h.forward()*(3.31f+.64f*u)-h.right()*4.16f+Z*(.76f+.16f*sin(6*u));
  aim=hand-h.forward()*.63f+Z*.04f;look(35);return;
 }
 if(mission.part==3&&!mission.brief&&phase==Drive&&s>1310&&s<1471&&mission.cam==0){
  float u=eased((s-1310)/161);float q=eased((s-1310)/30)*eased((1471-s)/34);
  V e=p-f*8.6f+Z*3.2f;eye=e+(p+r*(1.3f-2.6f*u)+Z*13.6f-f*3.7f-e)*q;aim=p+f*(3-1.6f*q)+Z;look(54-15*q,0,0,false,.215f+q*9.3f);return;
 }
 if(mission.brief||phase==Finish){
  float theta=clockT*.23f;V axis=f*(mission.brief?1.f:-1.f);
  eye=p+axis*9.5f+r*(6+1.56f*sinf(theta))+Z*(2.91f+.59f*cosf(theta));
  if(!mission.brief&&mission.part==3){
   auto a=road(me.s-7);eye=a.pos(2.62f+1.14f*sinf(theta),2.15f);aim=p+Z*1.11f;look(42,.18f);return;
  }
  aim=p+Z*1.52f;look(37,.28f);return;
 }
 float w=mission.vehicle()==1?1.f:0.f,angle=.59f*me.followYaw;
 float speed=sat(me.v/58),z=mission.vehicle()==0?1.57f:w?1.89f:1.06f;
 float back=(mission.vehicle()==0?10.44f:w?11.8f:8.35f)+me.jetZoom*1.1f+.72f*speed;
 float t=elapsed-mission.land;float shake=t<.87f?.25f*expf(-4*t)*sinf(28*t):0;
 shake+=.06f*max(0.f,mission.impact)*sinf(elapsed*46)+.17f*mission.heave;
 int cam=mission.cam;
 if(cam==1)back*=.77f;if(cam==2)back*=1.31f;
 eye=p-f*back-r*(sinf(angle)*back)+Z*((cam==1?z+.82f:cam==2?z+4.21f:z+2.19f)+.47f*w-back*a.slope+shake);
 aim=road(me.s+9).pos(me.x*.73f,z+.36f+me.lift*.82f);
 float lens=53+7*speed+me.jetZoom*6;
 if(course==23){
  if(mission.reel==7){
   float u=mission.film;
   float h=slope22(s);
   if(u<3.8f){eye=p+V{-8.95f+.51f*u,-1.76f,2.19f-8*h};aim=p+Z*1.46f;}
   else{eye=p+V{9.62f-.22f*(u-3.8f),1.62f,2.75f+9*h};aim=p+Z*1.86f;}
   look(45);return;
  }
  if(s>=384&&s<551){
   float q=eased((s-384)/167);V b=carrier22(s);
   eye=b+V{-39+68*q,-39-13*sinf(PI*q),14+9*sinf(PI*q)};
   aim=b+Z*3;look(56);return;
  }
  if(s>=135&&s<630){
   float h=slope22(s);
   eye=p+V{-9.44f,-.32f,3.19f-9.44f*h};aim=p+V{1,0,1.65f+h};look(51);return;
  }
  if(s>=630&&s<709){
   float u=eased((s-630)/79);V jet=carrier22(s);
   eye=jet+V{-42-10*u,33-14*u,-6+7*u};aim=jet+V{9,0,3};look(45,0,4*sinf(PI*u));return;
  }
  if(s>=709&&s<751){
   float q=eased((s-709)/42);
   eye=p+V{7.76f-q*1.18f,-1.75f,1.22f+7*slope22(s)};aim=p+Z*1.61f;look(51);return;
  }
  if(s>=751&&s<788){
   float q=eased((s-751)/37);
   eye=p+V{-20+7*q,-8-4*q,2.58f-4.1f*q};aim=p+V{5-3*q,0,1.62f};look(51-7*q,0,2.2f-2*q);return;
  }
  if(s>=788&&s<874){
   float t=mission.land>=0?elapsed-mission.land:(s-809)/21.5f;
   float u=eased((s-828)/46),q=eased((s-788)/43),x=max(0.f,t);
   // 低机位锁定水线，车体入画后先俯冲再回弹。冲击仅在落水事件之后。
   float bump=(mission.land>=0?expf(-4.73f*x):0);
   float impact=bump*(.29f*sinf(38*x)+.066f*sinf(87*x));
   V e=V{p.x+4.4f-14.2f*q,-11.44f-2.47f*q+.41f*impact,.51f+.92f*q+impact};
   V a=p+V{.51f+1.87f*q,0,1.54f-.23f*sinf(PI*q)-.29f*impact};
   eye=e+(eye-e)*u;aim=a+(aim-a)*u;lens=mix(45.7f-4.6f*q+7.f*bump*sinf(15*x),lens,u);
   look(lens,0,(1-u)*(-2+3*q+3.3f*bump*sinf(26*x)));return;
  }
 }
 look(lens,0,-me.lean*12-mission.roll*16);
}
void vehicle(){
 auto r=road(me.s);int k=mission.vehicle();
 // 低空尾板投送，车体贴舱滑出。
 float pitch=me.pitch;
 if(k==0&&me.s>153&&me.s<=787)pitch=atanf(slope22(me.s))-angle22(me.s)*eased((me.s-153)/7)*(me.s>640?eased((offset22(me.s)-8.6f)/6.8f):1);
 push(me.pos(),heading(r)-90-me.yaw/D,pitch/D,-(me.lean+mission.roll)/D);
 if(k<2)hardware22.init("hardware24.bin");
 Kit& mesh=k==2?kit:hardware22;
 mesh.begin();
 float age=mission.land<0?10.f:elapsed-mission.land;
 float impact=!k?expf(-3.9f*age)*(mission.release23==2?.72f:1.f):0;
 float bodySink=-impact*.19f*sinf(17*age);
 float nose=-impact*2.62f*sinf(17*age);
 mesh.at(k==1?3:k,{0,0,.55f*me.compression+mission.heave+bodySink},0,{1,1,1},nose,me.tilt/D);
 for(int d:{-1,1}){
  if(!k){
   const float R=.457f,L=6.30f,period=2*L+2*PI*R;
   float path=me.s<154?me.s:me.s<211?174.403f-offset22(me.s):174.403f-offset22(min(787.f,me.s))+max(0.f,me.s-809);
   path-=d*me.yaw*1.48f;
   auto shock=[&](float y){float t=age-(3.15f-y)*.0125f;return t<=0?0.f:.071f*expf(-4.52f*t)*sinf(19*t);};
   for(int j=0;j<9;j++){
    float y=j<7?-2.56f+j*.854f:(j==7?-3.15f:3.15f);
    mesh.at(1,{d*1.48f,y,(j<7?.412f:.536f)+shock(y)},0,{float(d),1,1},-path/.318f/D);
   }
   for(int j=0;j<98;j++){
    float t=fmodf(period*(j/98.f+2)+path,period);
    float y,z,a;
    if(t<L){y=t-.5f*L;z=R;a=0;}
    else if(t<L+PI*R){a=(t-L)/R;y=L*.5f+R*sinf(a);z=R*cosf(a);}
    else if(t<2*L+PI*R){y=L*1.5f+PI*R-t;z=-R;a=PI;}
    else{a=(t-2*L)/R;y=-.5f*L+R*sinf(a);z=R*cosf(a);}
    mesh.at(2,{d*1.48f,y,z+.536f+shock(y)},0,{1,1,1},-a/D);
   }
  }else if(k==1){
   for(float y:{2.368f,-1.107f,-2.357f})mesh.at(4,{d*(y>0?.938f:.935f),y,.556f},y>0?-me.steer*24:0,{float(d),1,1},-me.s/.556f/D);
  }else{
   for(float y:{1.681f,-1.66f})mesh.at(3,{d*.918f,y,.477f},y>0?-me.steer*18:0,{d*.366f,.477f,.477f},-me.s/.477f/D);
  }
 }
 mesh.end();pop();
}
Kit actors24;
void draw(){
 float s=localS(me.s);
 if(eraPage){kit.init("convoy24.bin");return;}
 if(course==23)airlift(s);
 kit.init("convoy24.bin");kit.begin();
 for(int j=1;j<N;j+=9){
  auto r=route[j];V diff=r.p-eye;
  if(diff.len()>394||diff.dot(view)<-50||inGap(j))continue;
  float rot=heading(r);
  for(int d:{1,-1}){
   float q=.5f+.5f*sinf(j*73.f+d*4.45f);
   if(course==23&&j<950){
    if(j>=525&&j<950){
     if(j>=750&&j<923){
      for(int i=0;i<5;i++){
       float u=.5f+.5f*sinf(j*19.1f+i*7.6f+d),z=.77f+1.34f*u;
       kit.at(21,{j+2.59f*i-5.f,d*((d>0?10.8f:17.f)+i*2.65f+q*3.71f),-.123f},i*42+j*17,{1.7f,1.74f,z});
      }
     }
     float size=1.1f+q*3.6f;kit.at(5+(j/9)%4,{j*1.f,d*(j<750?(4.6f+1.74f*sinf(j*.024f)+.69f*cosf(j*.041f))*12:16+8*q),-.86f},j*31,{size,size,size*.7f});
     if(j%18==1)kit.at(17,{j*1.f,d*(j<750?71+18*q:24+18*q),-1.67f},j*73,{1.47,1.55,1.71});
    }
    if(j%144==1&&j<360)kit.at(12,{float(j),d*102.f,0},0,{1.5f,1.4f,1.23f});
    if(j%72==1&&j<190)kit.at(14,{float(j),d*(44+q*10),0},0,{1,1,1});
    continue;
   }
   if(course==24&&j%99==1)kit.at(11,r.pos(22*d,-1.3f),rot,{1,1,1});
   if(course==25&&j>=1302&&j<=1630){
    float z=1.91f+4.27f*q;
    kit.at(5+j%4,r.pos(d*(z+8.96f),-2.27f),j*37,{z,z*1.35f,z*(1.4f+.5f*q)});
    if(j%27==1)kit.at(17,r.pos(d*(z+7.76f),z*.53f),j*29,{1.4f,1.52f,1.84f});
    continue;
   }
   if(course==25&&j>1980&&j<2100&&j%27==1)kit.at(20,r.pos(15*d,-.67f),rot,{1,1,1});
   if(course==25&&j>=2010&&j<=2070)continue;
   if(j%27!=1||course==23){
    float sc=.7f+.96f*q;
    kit.at(q>.39f?17:9,r.pos(d*(11.58f+5*q),-1.26f),j%230,{sc,sc,sc*(.88f+.31f*q)});
    if(diff.len()<220)kit.at(17,r.pos(d*(17.7f+8*q),-2.6f),j%140,{1.28f,1.17f,1.54f});
   }
   if(j%27==1||(course==25&&j%18==1)){
    float size=(course==25?4.9f:2.5f)*(1+q);
    kit.at(5+(j/9)%4,r.pos(d*(size*1.61f+8.91f),-1),j%143,{size*.996f,size,size*(course==25?1.41f:.81f)});
   }
   if(course==23&&j%45==1)kit.at(14,r.pos(10*d,0),rot,{1.5f,1,1});
  }
 }
 if(sortie){
  if(mission.part<3){
   for(int i=0;i<3;i++){
    float s=thread24.pos(i);if(abs(s-me.s)>224)continue;
    int on=(thread24.marks>>i)&1;
    float side=thread24.lane(i);
    auto r=road(s);kit.at(18+on,r.pos(5.8f*side,.016f),heading(r));
    for(int j=1;j<=5;j++){
     auto w=road(s-j*8);kit.at(18+on,w.pos(6.96f*side),heading(w),{.43f,.43f,.39f});
    }
   }
   if(mission.part==2&&me.s>3250){
    for(int i=0;i<3;i++){auto h=road(3490+i*16);kit.at(18+(thread24.points()>i),h.pos(-6.85f),heading(h));}
   }
  }
  if(mission.part==3&&me.s>1180&&me.s<1610){
   auto r=road(1485);float t=thread24.good()?1.f:thread24.progress;
   kit.at(2,r.pos(6.56f,-.48f),heading(r)-111,{1,1,1},-7,13);
   kit.at(19,r.pos(4.81f,.008f),heading(r));
   kit.end();actors24.init("cloudship24.bin");actors24.begin();
   V person=r.pos(5.31f,1.21f)+r.forward()*(4.75f-3.8f*t);
   actor24(actors24,person,heading(r)+170,3,t>.97f?Idle:Help,t*6*PI,t>.01f&&t<.97f?.77f:0,t);
   actors24.end();kit.begin();
  }
  if(mission.part==3&&!mission.rescued&&me.s>1890){
   kit.end();actors24.init("cloudship24.bin");actors24.begin();
   for(int j=0;j<2;j++){
    auto a=road(me.s);float u=mission.reel==8?eased((mission.film-1.69f*j)/4.32f):0;
    auto h=road(2051+1.8f*j);V door=a.pos(me.x+1.02f)-a.forward()*.33f;
    V start=h.pos(6.48f);V walk=start+(door-start)*u+Z*(.062f*abs(sinf(mission.film*13)));
    if(u<.98f)actor24(actors24,walk+Z*(j?.861f:.931f),atan2f(door.y-start.y,door.x-start.x)/D,j?2:3,Idle,(door-start).len()*u*5.18f,1.8f*sinf(PI*u),0,j?.927f:1.f,j);
   }actors24.end();kit.begin();
  }
  for(auto &h:mission.risks){
   float m=mission.meter(h),d=m-me.s;if(d>224||d< -30)continue;
   float x=mission.lane(h,d);auto r=road(m);
   if(!h.kind){
    if(!h.spent)kit.at(5,r.pos(x,.04),heading(r),{1.58f,1.8f,.41f});
   }else if(h.kind==1)kit.at(13,r.pos(x,.46f),heading(r)+69+elapsed*17,{1,1,1});
   else{
    float fall=sat((d-35)/72);
    kit.at(6+(h.s%3),r.pos(x,1.06f+fall*fall*16),h.s,{1.29,1.49,1.38},247*fall);
    for(int n=1;n<6;n++)kit.at(6+n%3,r.pos(x+n*.18f,.24f+fall*fall*14)+r.forward()*((n-2)*1.21f),n*45,{.36,.46,.38},156*fall);
   }
  }
  for(int hand:{1,-1}){
   int f=mission.part==1?3170:mission.part==2?3560:2770;
   if(abs(f-me.s)<230)kit.at(11,road(f).pos(hand*15,-.44f),heading(road(f)),{1,1,1});
  }
 }
 kit.end();
 if(course==25&&s>1090&&s<1800){
  glUseProgram(program);mode(0);
  for(int j=1301;j<1631;j+=2){
   auto water=[](int i,float x){
    auto r=road(i);float u=eased((i-1300)/28.f)*eased((1632-i)/34.f);
    float h=.06f+.16f*u+.056f*sinf(.64f*i+clockT*4+x)*u+.058f*sinf(x*3+clockT*3.9f+i*.131f)*u;
    return r.pos(x,h-.14f*(1-u));
   };
   glBegin(GL_QUAD_STRIP);glNormal3f(0,0,1);
   for(int x=-10;x<=10;x++)for(int i:{j,j+2}){
    glColor4ub((i-1300)/2,0,(x+11)*255/22,84);vertex(water(i,x));
   }glEnd();
  }
 }
}
void effects(){
 if(phase==Menu||eraPage)return;
 glUseProgram(0);glEnable(GL_BLEND);glDepthMask(false);
 V ax=view.cross(Z).unit(),ay=ax.cross(view);
 auto plume=[&](V p,float size,int tint,float alpha,float h=1){
  if((p-eye).dot(view)<2)return;
  for(int j=0;j<8;j++){
   color(tint,sat(alpha));vertex(p);color(tint,0);
   for(int n:{j,j+1})vertex(p+(ax*cosf(n*PI/4)+ay*(h*sinf(n*PI/4)))*size);
  }
 };
 auto roadNow=road(me.s);float s=localS(me.s);
 float hit=course==23?(sortie?elapsed-mission.land:(s>=809&&s<881?(s-809)/max(15.f,me.v):8)):8;
 glBegin(GL_TRIANGLES);
 #include "spray23.h"
 #include "impact24.h"
 if(sortie&&mission.part<3){
  for(int i=0;i<3;i++){
   float m=thread24.pos(i);if(abs(me.s-m)>178)continue;
   int on=(thread24.marks>>i)&1;float side=thread24.lane(i);
   auto r=road(m);
   float pulse=on?1.f:.42f+.19f*sinf(elapsed*7);
   int col=on?0xffc464:0xff6c2b;
   for(int j=0;j<6;j++){
    auto w=road(m-j*8);
    V top=w.pos((j?6.96f:5.8f)*side,j?1.051f:2.7f);
    plume(top,j?.61f:1.53f,col,.33f*pulse);plume(top,j?.194f:.398f,0xffefb9,.96f*pulse);
   }
   for(int j=0;j<14;j++){
    auto w=road(m-j*3);
    plume(w.pos(4.86f*side,.12f),.64f,col,.32f*pulse,.26f);
   }
  }
 }
 if(sortie&&mission.part==3&&me.s>1260&&me.s<1540){
  V a=road(1485).pos(4.81f,2.64f);plume(a,1.8f,0xf38939,.52f);
  if(thread24.braced){
   V b=me.pos()+Z*.74f+roadNow.forward()*2.18f;
   auto h=road(1485);float t=thread24.progress;
   V c=h.pos(5.25f,1.19f+.068f*t)+h.forward()*(4.51f-3.8f*t);
   for(int j=0;j<45;j++){
    auto rope=[&](float u){return b+(c-b)*u-Z*(.44f*sinf(PI*u)*(1-thread24.progress));};
    V l=rope(j/45.f),r=rope((j+1)/45.f);color(j%5==1?0x231e12:0xe2ab43);
    V side=ay*.012f;for(V v:{l-side,r-side,r+side,l-side,r+side,l+side})vertex(v);
   }
  }
 }
 if(sortie){
  auto &m=mud22;
  for(int i=0;i<m.n;i++){
   auto &a=m.cloud[i];float t=elapsed-a.at;
   if(t<0||t>a.life)continue;
   float u=t/a.life;
   V b=a.p+a.v*t-Z*(4.905f*t*t);
   if((b-eye).dot(view)<2.66f)continue;
   float fade=1-u*u;
   if(a.mist){plume(b,a.r*(.44f+u*2.8f),course==23&&s<870?0xb7ccce:a.c,.069f*fade,1.22f);continue;}
   float r=a.r*(1-.48f*u)*(course==23&&s<870?.365f:.68f);
   V tip=(a.v-Z*(9.81f*t)).unit()*r*2.75f;
   color(a.c,.86f*fade);vertex(b-ax*r);vertex(b+ax*r);vertex(b+tip+ay*r);
   color(0x452e21,.87f*fade);vertex(b-ax*r);vertex(b+ax*r);vertex(b-tip*.6f-ay*r);
  }
  glEnd();glBegin(GL_QUADS);
  for(int d:{0,1})for(int i=max(1,m.idx-281);i<m.idx;i++){
   auto &a=m.track[d][(i-1)%282],&b=m.track[d][i%282];
   if(elapsed-a.at>7||abs(b.s-a.s)>1.6f||b.at-a.at>.23f)continue;
   float u=.63f*sat((a.at+7-elapsed)*.4f);
   color(0x271911,u);
   vertex(a.p-a.r*a.w);vertex(a.p+a.r*a.w);vertex(b.p+b.r*b.w);vertex(b.p-b.r*b.w);
   if(i%2==0){
    color(0xc1986f,u*.56f);V step=(b.p-a.p)*.26f;
    vertex(a.p-a.r*a.w);vertex(a.p+a.r*a.w);vertex(a.p+a.r*a.w+step);vertex(a.p-a.r*a.w+step);
   }
  }
  glEnd();glBegin(GL_TRIANGLES);
  if(hit>=0&&hit<1.2f)for(int d:{1,-1})for(int i=0;i<32;i++){
   float u=hit-.0061f*i;if(u<0)continue;
   float radius=1+u*8.f;
   V p=m.touchdown+V{(i-16)*.369f+u*10,d*radius,.42f+u*(4.38f+1.4f*sinf(i*2)-4.3f*u)};
   plume(p,.48f+u*2.6f,i%2?0x716050:0xc3b095,.048f*sat(1-u),1.65f);
  }
 }
 if(!sortie&&me.lift<.03f&&me.v>6&&!roofed(me.s)&&(course!=23||s>807)){
  for(int hand:{1,-1})for(int n=0;n<235;n++){
   float q=fmodf(elapsed*2.67f+.618034f*n,1.f),r=.5f+.5f*sinf(n*98.14f);
   float h=.5f+.5f*cosf(n*76.414f);
   float z=4*q*(1-q)*(.11f+.87f*r)*(1+abs(me.drift)+2*sat(.62f-hit));
   V p=me.pos()+roadNow.right()*(hand*((sortie?1.44f:.81f)+q*2.42f*h))-roadNow.forward()*((sortie?2.9f:1.9f)+q*4.46f)+Z*z;
   plume(p,.026f+.22f*q*r,n%3==1?0xbcb9ab:course==25?0x9b8668:0x754f36,(1-q)*.82f*sat(me.v/28),1.75f);
  }
 }
 if(!sortie&&hit>=0&&hit<1.04f)for(int hand:{-1,1})for(int n=0;n<720;n++){
  float t=hit-n%13*.011f;if(t<0)continue;
  float q=.5f+.5f*sinf(n*6.73f),r=.5f+.5f*cosf(n*161.52f);
  V p=me.pos()+roadNow.right()*(hand*(1.32f+(4+q*19)*t))+roadNow.forward()*(2-5*q+me.v*t*(r*.61f-.66f))+Z*(t*(4+17*r-22*t));
  if(p.z>-.1f){
    if(n%4==0)plume(p,.071f+q*.283f,0xc1b5a5,.42f*(1-t),1.66f);
    float a=.024f+q*.073f;
    color(n%9==0?0xffeacc:n%2==1?0x5c3019:0x9c673d,.93f*(1-t));
    vertex(p-ax*a);vertex(p+ax*a);vertex(p+Z*(a*2.5f)+roadNow.right()*(hand*a*1.66f));
   }
 }
 glEnd();
 if(sortie){
  glBlendFunc(GL_SRC_ALPHA,GL_ONE);glBegin(GL_TRIANGLES);
  for(auto &h:mission.risks){
   float t=h.s-me.s;if(t>200||t< -110)continue;auto r=road(h.s);V p=r.pos(h.lane,.45f);
   if(t>0)for(int j=0;j<18;j++){
    float a=j*PI/9+elapsed*1.7f;V b=p+(r.right()*cosf(a)+r.forward()*sinf(a))*2.51f;
    plume(b,.56f,0xff5720,.79f+.18f*sinf(15*elapsed));
   }
   if(h.kind)continue;
   float age=clamp((48.f-t)/73.f,0.f,2.3f);
   if(age<=0)continue;
   for(int j=0;j<34;j++){
    V f=p+V{sinf(j*11.39f)*age,cosf(j*41.f)*age,age*(j%7)*1.39f};
    plume(f,(1+.88f*cosf(j))*min(3.f,age*10),j%3?0xff4a0a:0xffdd64,.261f*sat(1-age*.77f));
   }
   for(int j=0;j<95;j++){
    V v=r.right()*(sinf(j*44.18f)*8)+Z*(9+8*cosf(j*86.11f))+r.forward()*(sinf(j*19.f)*9);
    plume(p+v*age-Z*(7*age*age),.09f,0xffcc77,1-age*.56f,2);
   }
  }
  if(mission.part<3&&!(mission.part==1&&s<808))for(int n=0;n<11;n++){
   float m=floorf(me.s/66)*66+25+n*21;auto r=road(m);
   float t=fmodf(elapsed*1.17f+n*.71f,1.f);
   for(int j=0;j<34;j++){
    float u=t-.00098f*j;
    plume(r.pos((u-.5f)*161*(n%2?1:-1),5.9f+n%6+3*sinf(m)-5*u),.127f,0xffbc48,.99f-j/35.f);
   }
  }
  glEnd();glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 }
 glDepthMask(true);glDisable(GL_BLEND);
}
}
