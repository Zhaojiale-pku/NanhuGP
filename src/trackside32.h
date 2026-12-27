#pragma once
// 竞技场地的小尺度设施。按道路弧长布置，换图才重建。场景物件均在碰撞边界外。
namespace Trackside101 {
enum Material {Ink=1,Scuff,Alloy,Reflector,Glass,LED,Net,Fibre};
struct Vertex{V point,normal;float u,v;unsigned char r,g,b,material;};
struct Range{V center;int first,size;float reach;};
struct Layout{
 vector<Vertex> v;
 vector<Range> batches;
 GLuint buffer=0;
 int track=-1,base=0,palette=0,pins=0,signals=0;
 int paint=0xf2ebdb,red=0xec4a2b;
 Section origin{};
 static constexpr int gunmetal=0x34424e,cast=0x84949b,black=0x101820;
 void area(float s){origin=road(s);base=int(v.size());}
 void seal(float reach=12){
  if(int(v.size())>base)batches.push_back({origin.p,base,int(v.size())-base,reach});
 }
 V at(float x,float y,float z)const{return origin.pos(x,z)+origin.forward()*y+Z*(origin.slope*y);}
 void quad(V a,V b,V c,V d,int rgb,int tag,float x=1,float y=1,float u=0,float w=0){
  V n=(b-a).cross(d-a).unit();
  auto put=[&](V p,float a,float b){
   v.push_back({p,n,a,b,(unsigned char)(rgb>>16),(unsigned char)(rgb>>8),(unsigned char)rgb,(unsigned char)tag});
  };
  put(a,u,w);put(b,x,w);put(c,x,y);put(d,u,y);
 }
 void panel(float x,float y,float z,float width,float high,int rgb,int tag=Fibre){
  quad(at(x,y,z),at(x+width,y,z),at(x+width,y,z+high),at(x,y,z+high),rgb,tag);
 }
 void block(float x,float y,float z,float w,float depth,float h,int color,int tag=Alloy){
  float l=x-w*.5f,r=x+w*.5f,a=y-depth*.5f,b=y+depth*.5f;
  auto point=[&](int k,int j){return at(k==0||k==3?l:r,k>1?b:a,z+(j?.5f:-.5f)*h);};
  for(int k=0;k<4;k++){
   int j=(k+1)%4;
   quad(point(k,0),point(j,0),point(j,1),point(k,1),color,tag);
  }
  for(int j:{0,1})quad(point(0,j),point(1,j),point(2,j),point(3,j),color,tag);
 }
 void pipe(V a,V b,float r,int rgb,int sides=6,int tag=Alloy){
  V t=(b-a).unit(),e=t.cross(abs(t.z)>.81f?V{1,0,0}:Z).unit(),f=t.cross(e);
  V prev=e*r;
  for(int i=1;i<=sides;i++){
   float q=i*2*PI/sides;V next=(e*cosf(q)+f*sinf(q))*r;
   quad(a+prev,a+next,b+next,b+prev,rgb,tag);prev=next;
  }
 }
 // 七段数字使用实际几何。白漆贴合路面，制动牌使用逆反射膜。
 template<class Rect>void numeral(int value,float x,float z,float w,float h,Rect rect){
  constexpr int digits[]={63,6,91,79,102,109,125,7,127,111};
  int bits=digits[value%10];float t=w*.191f;float s=(h-t)*.5f;
  for(int k=0;k<7;k++)if(bits&(1<<k)){
   if(k==0||k==3||k==6)rect(x+t*.27f,z+(k==0?2:k==3?0:1)*s,w-t*.54f,t);
   else rect(x+((k==1||k==2)?w-t:0),z+((k==1||k==5)?s:0)+t*.63f,t,s-t*.26f);
  }
 }
 // 将短线按整米节点再切片，变坡路面的标记不会跳动或埋进路面。
 void stripe(float x,float s,float w,float len,int color,float z=.028f,int tag=Ink,float strength=1){
  float end=s+len;
  for(float k=s;k+.0001f<end;){
   float q=min(end,floorf(k+.0001f)+1.f);
   if(!inGap(k)&&!inGap(q)){
    Section a=road(k),b=road(q);
    quad(a.pos(x,z),a.pos(x+w,z),b.pos(x+w,z),b.pos(x,z),color,tag,strength,1,strength);
   }
   k=q;
  }
 }
 void gridPaint(){
  // 与 resetGrid 的排列和纵向间隔一致，1 号车从计时线出发。
  for(int i=0;i<6;i++){
   float s=-7.f*i,x=(i%2?-2.36f:2.36f);
   area(s);
   if(inGap(s)||inGap(s+2)||inGap(s-2))continue;
   stripe(x-1.48f,s+2.47f,2.96f,.13f,paint);
   for(float side:{-1.f,1.f}){
    float col=x+side*1.42f-.055f;
    stripe(col,s+1.21f,.11f,1.35f,paint);stripe(col,s-2.55f,.11f,.89f,paint);
    stripe(col+.055f-(side>0?.37f:0.f),s-2.57f,.37f,.088f,paint);
    stripe(x+side*1.605f-.032f,s+1.23f,.064f,.42f,0xffb42b);
    stripe(x+side*.809f-.104f,s-1.42f,.216f,5.69f,black,.019f,Scuff,.75f);
    stripe(x+side*.809f-.041f,s-1.09f,.049f,3.74f,black,.022f,Scuff,.46f);
   }
   float outer=x+(x<0?-2.28f:1.76f);
   auto stencil=[&](float a,float b,float w,float h){stripe(a,b,w,h,paint,.029f);};
   if(i)numeral(i+1,outer,s-.59f,.57f,1.26f,stencil);
   for(int k=0;k<3;k++)stripe(outer+k*.215f,s+(i?.96f:1.27f),.152f,.18f,k==0?red:paint);
   seal();
  }
 }
 const char* title(bool english);
 // 按菜单当前的中英文地名就地排版，避免场景复用一条路线时显示另一条赛道的名字。
 void lettering(string value,float cx,float y,float z,float cap,float width,float spacing,int rgb,int style,float dir){
  float h=cap;
  float w=Ink31::measure(value,h,style,spacing);
  if(w>width){h*=width/w;spacing*=width/w;w=width;}
  float x=cx-.5f*w;
  auto cursor=reinterpret_cast<const unsigned char*>(value.c_str());
  while(*cursor){
   unsigned c=Ink31::next(cursor);bool han=c>255;
   auto it=Ink31::font.find((han?4:style)*65536+c);
   if(it==Ink31::font.end()){++Ink31::missing;continue;}
   auto &g=it->second;float scale=h*(han?1.055f:1.38f)/g.em;
   float top=z+.5f*h-h*(han?.888f:.971f)-g.top*scale;
   float low=top-g.h*scale,x0=x+g.left*scale,x1=x0+g.w*scale;
   if(g.w&&g.h&&c!=32){
    auto pt=[&](float u,float v){return at((u+(v-z)*.096f)*dir,y,v);};
    quad(pt(x0,top),pt(x1,top),pt(x1,low),pt(x0,low),rgb,9,
     (g.x+g.w)/4096.f,(g.y+g.h)/4096.f,g.x/4096.f,g.y/4096.f);
   }
   x+=g.step*scale+spacing;
  }
 }
 void archTitle(float dir){
  float y=-.129f*dir;
  auto dash=[&](float x,float z,float w,float h,int rgb,int kind){
   panel(dir>0?x:-x-w,y,z,w,h,rgb,kind);
  };
  dash(-7.445f,5.246f,14.89f,1.68f,0x0e1a29,Fibre);
  y-=.013f*dir;
  for(int i=0;i<3;i++){
   float x=-7.15f+.23f*i;
   quad(at(x*dir,y,5.41f),at((x+.142f)*dir,y,5.41f),at((x+.58f)*dir,y,6.759f),at((x+.444f)*dir,y,6.759f),i==1?0xf7efe0:palette,LED);
  }
  dash(-3.09f,5.486f,.031f,1.166f,0x667a8a,Reflector);
  dash(4.32f,5.486f,.031f,1.166f,0x667a8a,Reflector);
  lettering("NANHU",-4.665f,y,6.292f,.462f,2.52f,.053f,0xf5f4ef,Ink31::fast,dir);
  lettering("GRAND PRIX",-4.665f,y,5.743f,.219f,2.43f,.052f,palette,Ink31::number,dir);
  lettering(title(false),.59f,y,6.305f,.784f,6.98f,.134f,0xf9f6ed,Ink31::number,dir);
  lettering(title(true),.56f,y,5.616f,.285f,6.9f,.103f,palette,Ink31::number,dir);
  lettering(Ink31::two(routeId+1),5.84f,y,6.075f,1.094f,2.08f,.047f,palette,Ink31::fast,dir);
 }
 void naming(){
  if(onStage33()||fieldMap())return;
  for(int j=0;j<(course==26?5:1);j++){
   if(course==22&&inTunnel(arches[j]))continue;
   area(arches[j]);archTitle(1);seal(14);
   area(arches[j]+3.f);archTitle(-1);seal(14);
  }
 }
 // 正反两侧发车灯。金属框架、遮光罩、散热孔和各灯模组是独立的面。
 void gate(){
  float s=clamp(float(arches[0]),4.f,15.f);
  if(inGap(s))return;
  area(s);++signals;
  bool stage=onStage33()||fieldMap();
  float high=stage?5.04f:4.58f;
  if(stage){
   for(float d:{-1.f,1.f}){
    block(d*7.36f,0,2.9f,.22f,.26f,5.86f,gunmetal);
    pipe(at(d*7.36f,0,4.64f),at(d*6.28f,0,5.76f),.064f,cast);
   }
   block(0,.0f,5.82f,14.95f,.26f,.23f,gunmetal);
   block(0,-.14f,5.84f,14.93f,.035f,.05f,palette,LED);
   for(int d:{-1,1}){
    block(d*4.15f,0,5.23f,4.06f,.25f,.965f,0x0f1a28);
    panel(d*4.15f-2.015f,-.133f,4.747f,4.03f,.034f,palette,LED);
    lettering(title(d>0),d*4.15f,-.157f,5.247f,d>0?.411f:.526f,3.81f,d>0?.048f:.061f,d>0?palette:0xfff8ed,Ink31::number,1);
   }
  }
  for(float d:{-1.f,1.f}){
   block(d*1.39f,0,high+.64f,.096f,.15f,.53f,cast);
   block(d*1.39f,-.025f,high+.435f,.184f,.24f,.106f,gunmetal);
   pipe(at(1.39f*d,-.07f,high+.57f),at(d*2.13f,-.04f,high+.94f),.027f,cast);
  }
  block(0,-.045f,high,3.73f,.42f,1.08f,black);
  block(0,-.07f,high+.527f,3.82f,.54f,.058f,cast);
  block(0,-.015f,high-.526f,3.78f,.41f,.067f,gunmetal);
  for(float d:{-1.f,1.f}){
   panel(1.76f*d-.041f,-.265f,high-.415f,.082f,.833f,palette,Reflector);
   for(int j=0;j<4;j++)panel(1.76f*d-.052f,-.269f,high-.33f+j*.197f,.107f,.064f,black);
  }
  for(int col=0;col<5;col++){
   float x=(col-2)*.657f;
   block(x,-.273f,high,.56f,.068f,.983f,0x273039);
   for(float z:{high-.232f,high+.232f}){
    for(int j=0;j<16;j++){
     auto rim=[&](int k,float r,float offset){
      float a=k*PI/8;
      return at(x+r*cosf(a),offset,z+r*sinf(a));
     };
     quad(rim(j,.221f,-.31f),rim(j+1,.221f,-.31f),rim(j+1,.205f,-.356f),rim(j,.205f,-.356f),black,Alloy);
    }
    float q=.196f;
    quad(at(x-q,-.36f,z-q),at(x+q,-.36f,z-q),at(x+q,-.36f,z+q),at(x-q,-.36f,z+q),0xffffff,10+col,1,1,-1,-1);
    block(x,-.41f,z+.212f,.496f,.245f,.021f,0x141c24);
   }
   for(int j=0;j<5;j++)panel(x-.164f,.174f,high-.27f+.133f*j,.328f,.047f,0x354354);
  }
  seal(15);
 }
 // 三脚广播机、镜头遮光罩与沿栏布线，底座骑在路肩外侧。
 void timingCamera(float s,float side){
  if(inGap(s)||roofed(s))return;
  area(s);float x=side*7.38f;
  for(float k:{-1.f,1.f}){
   pipe(at(x,k*.41f,.86f),at(x,0,2.25f),.043f,cast);
   pipe(at(x+side*.28f,k*.08f,1.16f),at(x,0,2.14f),.029f,gunmetal);
  }
  block(x,0,1.17f,.38f,.53f,.24f,black);
  block(x,0,2.153f,.41f,.45f,.181f,gunmetal);
  block(x,0,2.34f,.17f,.17f,.33f,cast);
  block(x,.11f,2.54f,.402f,.756f,.293f,0xbac0c5);
  block(x,.237f,2.718f,.287f,.274f,.082f,black);
  block(x,.25f,2.761f,.149f,.144f,.029f,0xff4026,LED);
  block(x,.527f,2.54f,.30f,.14f,.24f,gunmetal);
  block(x,-.52f,2.73f,.405f,.199f,.032f,gunmetal);
  for(float k:{-1.f,1.f})block(x+k*.197f,-.51f,2.565f,.024f,.18f,.292f,gunmetal);
  for(int i=0;i<5;i++){
   float y=-.273f-i*.048f;
   pipe(at(x,y,2.54f),at(x,y-.048f,2.54f),.127f+.009f*i,i%2?gunmetal:black,12);
  }
  panel(x-.141f,-.516f,2.411f,.282f,.26f,0x194774,Glass);
  for(float k:{-.09f,.032f}){
   V last=at(x+k,.54f,2.51f);
   for(int i=1;i<=9;i++){
    float t=i/9.f;V p=at(x+k,.54f-.51f*t+.367f*sinf(t*PI),2.51f-1.46f*t);
    pipe(last,p,.021f,black);last=p;
   }
  }
  seal();
 }
 vector<float> boardAt;
 bool clear(float s){
  if(s<37||s>N-64||inGap(s)||roofed(s))return false;
  for(auto& a:arches)if(abs(s-a)<5)return false;
  for(auto& g:gantries)if(abs(s-g.meter)<6)return false;
  for(auto& pos:boardAt)if(abs(s-pos)<22)return false;
  for(auto& g:gaps)if(s>=g.start-9&&s<=g.start+g.length+11)return false;
  return true;
 }
 void board(int bend,int d,int distance){
  int s=bend-distance;
  if(!clear(s))return;
  boardAt.push_back(s);area(float(s));++pins;
  float x=d*7.28f,z=3.08f;
  for(float k:{-.517f,.517f})block(x+k,0,2.07f,.067f,.12f,2.49f,cast);
  block(x,0,z,1.86f,.126f,.99f,black);
  panel(x-.886f,-.066f,z-.451f,1.772f,.902f,0xe8e8dd,Reflector);
  int n=distance==50?2:3;
  for(int i=0;i<n;i++){
   int v=int(distance/(i==n-1?1:i==n-2?10:100))%10;
   numeral(v,x-.223f*n+.037f+.446f*i,z-.315f,.372f,.63f,[&](float a,float b,float w,float h){
    panel(a,-.071f,b,w,h,0x141a24,Fibre);
   });
  }
  int tint=distance==50?red:distance==100?0xffb136:palette;
  panel(x-.928f,-.079f,z+.41f,1.856f,.087f,tint,LED);
  for(int j=0;j<distance/50;j++)panel(x-.753f+.14f*j,-.076f,z-.458f,.078f,.072f,tint,LED);
  block(x,0,z-.52f,1.79f,.233f,.064f,gunmetal);
  // 警示牌两侧的紧固件与底部橙色测距片。
  for(float k:{-.814f,.814f})for(float j:{-.36f,.34f})panel(x+k-.029f,-.075f,z+j,.048f,.048f,cast);
  seal();
 }
 void bendMarkers(){
  vector<int> starts;
  for(int b=57;b<N-35;){
   if(abs(route[b].curve)<.0092f){++b;continue;}
   int first=b,d=route[b].curve>0?1:-1;float arc=0,peak=0;
   while(b<N&&route[b].curve*d>.0061f){
    arc+=route[b].curve*d;peak=max(peak,abs(route[b].curve));b++;
   }
   if((arc>.465f&&peak>.0105f||arc>.28f&&peak>.026f)&&(starts.empty()||first-starts.back()>95))starts.push_back(first);
  }
  int last=12;
  for(int bend:starts){
   int side=route[bend].curve>0?-1:1;
   board(bend,side,50);
   if(bend-last>133)board(bend,side,100);
   if(bend-last>204)board(bend,side,150);
   last=bend;
  }
 }
 // 细丝网、端部拉索与防撞立柱。在建筑开口、断桥和狭窄隧道让出净空。
 void fence(float s,float side){
  for(int k=-1;k<=7;k++)if(inGap(s+k)||roofed(s+k))return;
  for(int k=0;k<8;k+=3)if(abs(road(s+k).slope)>.14f)return;
  area(s);
  float x=side*7.81f;
  V bottom=at(x,0,1.06f),top=at(x,0,3.45f),lip=at(x-side*.33f,0,3.84f);
  pipe(bottom,top,.054f,cast,7);pipe(top,lip,.051f,cast,7);
  block(x,0,1.277f,.207f,.18f,.399f,gunmetal);
  block(x,0,2.977f,.136f,.144f,.198f,palette,Reflector);
  for(int j=0;j<3;j++){
   auto q=road(s+j*2),r=road(s+(j+1)*2);
   V a=q.pos(x,1.21f),b=r.pos(x,1.21f);
   V c=q.pos(x,3.45f),d=r.pos(x,3.45f);
   V e=q.pos(x-side*.33f,3.84f),f=r.pos(x-side*.33f,3.84f);
   pipe(c,d,.029f,gunmetal,4);pipe(e,f,.019f,cast,4);
   if(int(s)%30==0&&j==1)pipe(a,d,.014f,gunmetal,4);
   quad(a,b,d,c,0x495356,Net,2,2.24f);quad(c,d,f,e,0x59656a,Net,2,.50f);
  }
  seal();
 }
 void build(){
  track=routeId;boardAt.clear();batches.clear();v.clear();pins=signals=0;
  palette=onStage33()?0x24d5bf:course==26?0xff628e:course==8?0x9773ff:0xf49a38;
  gridPaint();gate();naming();bendMarkers();
  timingCamera(-19,1);timingCamera(-45,-1);timingCamera(14,1);
  for(int i=0;i<16;i++)for(float d:{-1.f,1.f})fence(-86+6.f*i,d);
  for(float p:boardAt){
   float d=road(p+50).curve>0?-1:1;
   if(p+64<N-92&&abs(road(p+50).curve)>.008f)
    for(int i=0;i<6;i++)fence(p+38+6.f*i,d);
  }
  if(!buffer)glGenBuffers(1,&buffer);glBindBuffer(GL_ARRAY_BUFFER,buffer);
  glBufferData(GL_ARRAY_BUFFER,v.size()*sizeof(Vertex),v.data(),GL_STATIC_DRAW);
  glBindBuffer(GL_ARRAY_BUFFER,0);
#ifdef CHIJING_DIAGNOSTICS
  report<<"trackside "<<routeId<<" boards "<<pins<<" start "<<signals<<" faces "<<v.size()/4<<endl;
#endif
 }
 void draw(){
  if(chapter||sortie||eraPage||Rally::active||phase==Menu||overview)return;
  if(track!=routeId)build();
  glUseProgram(program);mode(42);
  glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,Ink31::page);
  float lights=0;
  if(phase==Start&&!parade23.on())lights=clamp(1.f+floorf((3.02f-countdown)/.65f),0.f,5.f);
  else if(phase==Drive&&!archivePlay&&elapsed<1.52f)lights=-1;
  glUniform1f(uni("start101"),lights);
  glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
  glEnable(GL_DEPTH_TEST);glDisable(GL_CULL_FACE);glDepthMask(true);
  glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  glBindBuffer(GL_ARRAY_BUFFER,buffer);
  glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);
  glEnableClientState(GL_COLOR_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glVertexPointer(3,GL_FLOAT,sizeof(Vertex),(void*)offsetof(Vertex,point));
  glNormalPointer(GL_FLOAT,sizeof(Vertex),(void*)offsetof(Vertex,normal));
  glColorPointer(4,GL_UNSIGNED_BYTE,sizeof(Vertex),(void*)offsetof(Vertex,r));
  glTexCoordPointer(2,GL_FLOAT,sizeof(Vertex),(void*)offsetof(Vertex,u));
  for(auto& b:batches){
   V d=b.center-eye;if(d.dot(view)<-b.reach||d.dot(d)>214.f*214.f)continue;
   glDrawArrays(GL_QUADS,b.first,b.size);
  }
  glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_COLOR_ARRAY);glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glBindBuffer(GL_ARRAY_BUFFER,0);glPopAttrib();mode(0);
 }
} stage;
}
