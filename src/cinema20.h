// 过场使用真正的三维摄影机和关节动画。世界坐标与赛道相同，单位米。
namespace Cinema{
GLuint shader=0,film=0,sphere=0,cube=0;
float t=0;int scene=0;
const char *vCode=R"v(#version 400 compatibility
out vec3 p,n,object24;out vec4 base;out vec2 uv;
uniform int pass;
uniform vec3 expression23;uniform float faceRole23;
void main(){
 vec3 v=gl_Vertex.xyz;object24=v;
 if(faceRole23>.5){
  float lip=(1.-smoothstep(.011,.045,abs(v.y)))*smoothstep(.077,.115,v.x);
  float jaw=(1.-smoothstep(.662,.676,v.z))*lip;
  v.z-=.013*expression23.x*jaw;
  float eyeMask=(1.-smoothstep(.006,.017,abs(v.z-.754)))*(1.-smoothstep(.01,.024,abs(abs(v.y)-.037)))*smoothstep(.069,.089,v.x);
  v.z+=eyeMask*(1.-expression23.y)*(.754-v.z);
  v.y+=expression23.z*.002*eyeMask;
  if(faceRole23>1.5)v.y*=.93+.06*smoothstep(.69,.78,v.z);
 }
 p=(gl_ModelViewMatrix*vec4(v,1.)).xyz;
 n=gl_NormalMatrix*gl_Normal;base=gl_Color;uv=gl_MultiTexCoord0.xy;
 gl_Position=pass>=2?gl_Vertex:gl_ProjectionMatrix*vec4(p,1.);
})v";
const char *fCode=R"f(#version 400 compatibility
uniform int pass,place;uniform float tick,blur;
uniform float faceRole23;uniform vec3 lens;uniform sampler2D glyph,photo;
in vec3 p,n,object24;in vec4 base;in vec2 uv;out vec4 pixel;
float hash(vec2 a){return fract(52.982*fract(dot(a,vec2(.06711,.00584))));}
void main(){
 if(pass>=2){
  vec3 raw=textureLod(photo,uv,0.).rgb,c=raw;
  if(pass==2){
   vec3 b=textureLod(photo,uv,blur).rgb;
   c=mix(c,b,min(blur,1.));
   vec2 delta=exp2(blur)*.83/textureSize(photo,0);
   for(int i=0;i<10;i++){
    float a=float(i)*2.4;
    vec3 lit=textureLod(photo,uv+delta*vec2(cos(a),sin(a)),max(0.,blur-.8)).rgb;
    c+=lit*lit*lit*.061*min(blur,1.);
   }
  }else{
   vec3 halo=textureLod(photo,uv,4.).rgb;
   c=c*.94+max(halo-.32,vec3(0.))*.39+max(textureLod(photo,uv,2.).rgb-.72,vec3(0.))*.18;
   c*=1.-.84*dot(uv-.5,uv-.5);c+=vec3(.016,.022,.035);
   c+=(hash(gl_FragCoord.xy+floor(tick*24.))-.5)*.021;
  }
  pixel=vec4(c,1);return;
 }
 if(pass==1){float a=texture(glyph,uv).a;if(a<.25)discard;pixel=vec4(base.rgb*(.68+.4*a),1);return;}
 vec3 N=normalize(n),V=normalize(lens-p);
 if(dot(N,V)<0.)N=-N;
 vec3 L=normalize(vec3(-.5,-.5,.68)),F=normalize(vec3(.71,.3,.41));
 float x=dot(N,L),v=max(0.,dot(N,V)),rim=pow(1.-v,3.);
 float d=length(lens-p),back=pow(max(dot(N,F),0.),2.);
 vec3 shade=vec3(.23,.32,.49)+vec3(.77,.602,.383)*smoothstep(-.28,.77,x)+vec3(.06,.23,.36)*back;
 vec3 c=base.rgb*shade;
 int m=int(round(base.a*255.));
 if(m==86||(m==70&&base.r>.51&&base.r>base.b*1.29)){
  m=2;
 }
 if(m==2){
  c=base.rgb*(vec3(.56,.507,.475)+vec3(.51,.493,.438)*smoothstep(-.64,.71,x));
  c+=vec3(.102,.037,.017)*pow(1.-v,2.)+vec3(.054,.049,.045)*pow(max(dot(N,normalize(L+V)),0.),36.);
  vec3 u=object24;
  c*=.977+.046*hash(floor(u.zy*1931.+u.x*989.));
  if(faceRole23>.5){
   vec2 e=(vec2(abs(u.y),u.z)-vec2(.037,.757))*vec2(44,70);
   float socket=exp(-dot(e,e)),cheek=exp(-dot(e+vec2(-.4,2.95),e+vec2(-.4,2.95)));
   float line=exp(-abs(u.z-.670-.001*cos(122.*u.y))*1210.)*(1.-smoothstep(.018,.028,abs(u.y)))*smoothstep(.067,.102,u.x);
   c*=.77+.23*smoothstep(.622,.703,u.z)-.17*socket-.21*smoothstep(.778,.819,u.z)-.47*line;
   c+=vec3(.05,-.018,-.016)*cheek;
  }
 }
 if(m==87){c*=.92+.09*hash(floor(p.zy*583.+p.x*734.));c*=vec3(.82,.87,.91);}
 if(m==3){
  float line=dot(N,normalize(F+V));
  c+=vec3(.077,.078,.12)*pow(max(0.,line),14.);
 }
 if(m==4){
  vec2 cell=abs(fract(p.xy*vec2(.65,1.))-.5);
  c*=.68+.32*smoothstep(.0,.005,.5-max(cell.x,cell.y));
  c+=pow(1.-v,2.)*(vec3(.17,.33,.43)*(.4+.6*cos(p.x*1.9))+vec3(.4,.225,.126)*pow(max(0.,cos(p.x*2.77)),5.));
 }
 if(m==43||m==45||m==46||m==5){
  c+=vec3(.29,.36,.42)*pow(1.-v,2.);
  c+=vec3(.54,.6,.78)*pow(max(dot(N,normalize(L+V)),0.),68.);
 }
 c+=rim*(m==2?.22:1.)*(vec3(.97,.51,.24)*max(x+.18,0.)+vec3(.22,.6,.92)*(.22+back));
 if(place>=4&&m!=1){
  c*=vec3(.81,.89,.95);
  if(m==2)c=c*vec3(1.027,.984,.957)*(.883+.18*smoothstep(-.38,.6,x));
  c+=vec3(.23,.145,.07)*pow(max(0.,dot(N,normalize(L+V))),9.)*(m==2?.26:.54);
  if(m==3)c*=.81+.12*hash(floor(p.xy*524.))+ .084*cos(p.z*93.+sin(p.x*22.));
  c+=vec3(.04,.14,.18)*pow(1.-v,1.8);
 }
 if(place==1)c+=pow(1.-v,1.5)*(.5+.5*sin(tick*12.))*(sin(tick*6.)>0.?vec3(.34,.06,.08):vec3(.06,.21,.52));
 if(m==1||m==42)c=base.rgb;
 if(place==0&&m!=1){c*=m==2?vec3(.94,.893,.875):vec3(.7,.76,.89);if(m==42)c*=vec3(1.,.911,.814);}
 if(place==1&&m==45)c*=vec3(.74,.79,.89);
 if(place==2&&m!=1){
  float wave=sin(p.x*3.6+sin(3.*p.y+tick)+.73*tick+p.z*3.1);
  c=c*vec3(.45,.91,1.09)+vec3(.06,.33,.44)*pow(abs(wave),19.)*.66+vec3(.01,.08,.13);
 }
 if(m==6)c=vec3(.055,.082,.124);
 if(faceRole23>.5&&base.r<.49&&object24.z>.78){c=mix(base.rgb*shade,c,.31)+vec3(.013,.009,.006);}
 if(place==0&&m!=1&&m!=2&&m!=42)c*=vec3(.81,.905,1.)*(.89+.14*smoothstep(1.,2.5,p.z));
 if(m==2)c*=vec3(.982,.969,.972);
 if(faceRole23>.5&&m!=2&&all(lessThan(abs(vec3(object24.x,abs(object24.y),object24.z)-vec3(.095,.037,.754)),vec3(.004,.015,.007)))){
  c=base.rgb*vec3(.85,.87,.915)+vec3(.94,.91,.84)*smoothstep(.9,1.,base.r);
 }
 if(place==0&&p.y>3.&&m==42)c*=vec3(.96,.82,.725);
 c=mix(c,vec3(.115,.19,.32),1.-exp(-d*.0088));pixel=vec4(c,1.);
})f";
int field(const char*k){return glGetUniformLocation(shader,k);}
float ease(float a,float b,float x){float q=sat((x-a)/(b-a));return q*q*(3-2*q);}
float at(float a,float b){return ease(a,b,t);}
float within(float a,float b,float f=.55f){return at(a,a+f)*(1-at(b-f,b));}
void paint(int c,int m=0){glColor4ub(c>>16,c>>8,c,m);}
void push(V p,float az=0,float pitch=0,float roll=0){
 glPushMatrix();glTranslatef(p.x,p.y,p.z);if(az)glRotatef(az,0,0,1);if(pitch)glRotatef(pitch,1,0,0);if(roll)glRotatef(roll,0,1,0);
}
void pop(){glPopMatrix();}
void form(GLuint id,V o,V r,int c,int m=0){push(o);glScalef(r.x,r.y,r.z);paint(c,m);glCallList(id);pop();}
void oval(V o,V r,int c,int m=0){form(sphere,o,r,c,m);}
void box(V o,V whd,int c,int m=0){form(cube,o,whd*.5f,c,m);}
void rod(V a,V b,float r,int c,int m=0,float thin=1){
 V u=b-a;float len=max(u.len(),.001f);
 push((a+b)*.5f);glRotatef(atan2f(u.y,u.x)/D,0,0,1);glRotatef(acosf(clamp(u.z/len,-1.f,1.f))/D,0,1,0);
 glScalef(r,r*thin,len*.55f);paint(c,m);glCallList(sphere);pop();
}
void strand(V a,V b,V c,float r,int k,int m=0,float end=.3f){
 // 以连续截面的曲线生成发丝和眉形，消除近景一节一节的接缝。
 V oldU={1,0,0};paint(k,m);
 V prev[11],pn[11];
 for(int i=0;i<=14;i++){
  float q=i/14.f;V p=a*((1-q)*(1-q))+b*(2*q*(1-q))+c*(q*q);
  V axis=((b-a)*(1-q)+(c-b)*q).unit();
  V v=axis.cross(oldU);if(v.len()<.03f)v=axis.cross(Z);
  v=v.unit();V u=v.cross(axis).unit();oldU=u;
  float w=r*mix(1,end,q*q);
  if(i)glBegin(GL_QUAD_STRIP);
  for(int j=0;j<=10;j++){
   float ang=j*PI*.2f;
   V normal=u*cosf(ang)+v*sinf(ang);
   V pos=p+normal*w;
   if(i){glNormal3fv(&pn[j].x);vertex(prev[j]);glNormal3fv(&normal.x);vertex(pos);}
   prev[j]=pos;pn[j]=normal;
  }
  if(i)glEnd();
 }
}
void compile(){
 if(shader)return;
 shader=glCreateProgram();
 for(int i=0;i<2;i++){
  auto sh=glCreateShader(i?GL_FRAGMENT_SHADER:GL_VERTEX_SHADER);auto code=i?fCode:vCode;
  glShaderSource(sh,1,&code,0);glCompileShader(sh);int ok;
  glGetShaderiv(sh,GL_COMPILE_STATUS,&ok);if(!ok){char log[4096];glGetShaderInfoLog(sh,4096,0,log);throw runtime_error(log);}
  glAttachShader(shader,sh);
 }
 glLinkProgram(shader);int ok;glGetProgramiv(shader,GL_LINK_STATUS,&ok);if(!ok)throw runtime_error("cinema shader");
 glUseProgram(shader);glUniform1i(field("glyph"),0);glUniform1i(field("photo"),11);
 film=tex(11,1,1,GL_RGB,GL_UNSIGNED_BYTE,GL_RGB8,nullptr,true);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 sphere=glGenLists(2);cube=sphere+1;
 glNewList(sphere,GL_COMPILE);
 for(int j=0;j<16;j++){
  glBegin(GL_QUAD_STRIP);
  for(int i=0;i<=24;i++)for(int k:{j,j+1}){
   float a=i*PI/12,b=(k-8)*PI/16;V p{cosf(a)*cosf(b),sinf(a)*cosf(b),sinf(b)};
   glNormal3fv(&p.x);vertex(p);
  }glEnd();
 }glEndList();
 glNewList(cube,GL_COMPILE);glBegin(GL_QUADS);
 for(auto n:{V{1,0,0},V{-1,0,0},V{0,1,0},V{0,-1,0},V{0,0,1},V{0,0,-1}}){
  V u=n.cross(abs(n.z)>.5f?V{1,0,0}:Z),v=n.cross(u);glNormal3fv(&n.x);
  for(auto q:{n-u-v,n+u-v,n+u+v,n-u+v})vertex(q);
 }
 glEnd();glEndList();
}
void dolly(V e,V a,float angle){
 eye=e;aim=a;view=(a-e).unit();V r=view.cross(Z).unit(),u=r.cross(view);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();float h=.048f*tanf(angle*D*.5f),w=h*W/H;
 glFrustum(-w,w,-h,h,.048,320);
 float m[]={r.x,u.x,-view.x,0,r.y,u.y,-view.y,0,r.z,u.z,-view.z,0,-e.dot(r),-e.dot(u),e.dot(view),1};
 glMultMatrixf(m);glMatrixMode(GL_MODELVIEW);glLoadIdentity();glUniform3fv(field("lens"),1,&eye.x);
}
void lensPass(int pass,float blur=0){
 glActiveTexture(GL_TEXTURE11);glBindTexture(GL_TEXTURE_2D,film);
 static int w=0,h=0;
 if(w!=W||h!=H){w=W;h=H;glTexImage2D(GL_TEXTURE_2D,0,GL_RGB8,W,H,0,GL_RGB,GL_UNSIGNED_BYTE,nullptr);}
 glCopyTexSubImage2D(GL_TEXTURE_2D,0,0,0,0,0,W,H);glGenerateMipmap(GL_TEXTURE_2D);glActiveTexture(GL_TEXTURE0);
 glUniform1i(field("pass"),pass);glUniform1f(field("blur"),blur);glDisable(GL_DEPTH_TEST);
 glBegin(GL_QUADS);for(auto p:{V{-1,-1,0},V{1,-1,0},V{1,1,0},V{-1,1,0}}){glTexCoord2f(.5f+.5f*p.x,.5f+.5f*p.y);vertex(p);}glEnd();
 glUniform1i(field("pass"),0);glEnable(GL_DEPTH_TEST);
}
void sign(string key,V p,float w,int col=0xffedb4){
 auto g=glyphs[key];V u{w*.5f,0,0},z=Z*(w*g.h/g.w*.5f);
 glUniform1i(field("pass"),1);imageUV(key,p-u+z,p+u+z,p+u-z,p-u-z,col);glUniform1i(field("pass"),0);
}
// 眼皮、眉毛、口形、发梢相互独立，嘴部跟随预录人声的短时包络。
int performer22=-1;
float talk(int role){
 if(scene>=4){
  int i=mission.cue();if(i<0||performer22!=lines22[i].role)return 0;
  auto a=lines22[i];float u=mission.film-a.start;
  return sat(u*7)*sat((a.n/44100.f-u)*7)*(.39f+.17f*sinf(u*20)+.12f*sinf(29*u));
 }
 const auto &env=scene?lipEnd:lipOpen;
 int i=int(t*60);if(i<0||i>=int(env.size()))return 0;
 auto speaks=[&](auto &lines){for(auto &s:lines)if(s.who==role&&t>=s.at&&t<s.at+s.length)return true;return false;};
 return (scene?speaks(after20):speaks(before20))?env[i]/255.f:0;
}
const int skin=0xffc39b;
void facialMesh23(bool f,float speech,float blink,float glance);
void suit24(int index,V pos,V dir={},float len=0,int side=1);
void head(int role,float down,float turn,float glance,float lean){
 bool f=role==2,pol=role==3;
 int sk=f?0xffcbb2:pol?0xd7956c:0xf6b58d,hair=f?0x462934:0x201e29;
 if(scene>=4&&performer22==3){sk=0xc78e6d;hair=0x74665c;}
 if(scene>=4&&performer22==4)hair=0x191a1c;
 float speech=talk(role);
 float b=abs(remainderf(t*.298f+.271f*role,1.f));
 float blink=ease(.002f,.032f,b)*(1-.4f*sat(down/21));
 push({0,-.017f,1.61f},turn,down+1.5f*sinf(t*2+role)+speech*.75f,lean);
 facialMesh23(f,speech,blink,glance);
 if(f)for(int s:{-1,1}){
  oval({s*.096f,-.012f,-.037f},{.005f,.005f,.009f},0xefca86,5);
  strand({s*.078f,-.048f,.071f},{s*.114f,-.029f,-.04f},{s*(.101f+.009f*sinf(t*2)),-.055f,-.165f},.0021f,hair,3,.06f);
 }
 if(scene>=4&&pol){
  oval({0,.008f,.141f},{.169f,.187f,.087f},0x484e34,3);
  oval({0,-.125f,.103f},{.144f,.12f,.014f},0x35372a);
  for(int d:{1,-1})oval({d*.134f,0,.006f},{.035f,.068f,.076f},0x212828,5);
  rod({-.156f,-.035f,-.018f},{-.038f,-.204f,-.078f},.008f,0x292e29);
 }else if(pol){
  oval({0,.008f,.144f},{.167f,.17f,.067f},0x1d2b44);
  oval({0,-.115f,.099f},{.14f,.125f,.013f},0x0b1528,5);
  oval({0,-.003f,.12f},{.156f,.159f,.021f},0xbbc6db,5);
  oval({0,-.167f,.15f},{.022f,.008f,.026f},0xffd68d,5);
 }
 pop();
}
void hand(V p,bool grasp){
 oval(p,{.039f,.032f,.049f},skin,2);
 for(int i=-1;i<3;i++)rod(p+V{.015f*i-.006f,0,-.018f},p+V{.014f*i-.008f,grasp?-.033f:-.006f,-.076f+.004f*abs(i)},.0094f,skin,2);
}
void person(int role,V pos,float yaw,float chin,float turn,float glance,float walk=0,float strength=0,float give=0){
 bool f=role==2,pol=role==3;
 int coat=f?0xe0ba93:pol?0x244262:scene==2?0x69503e:0x273655;
 if(scene>=4)coat=performer22==0?0x374543:performer22==1?0x478e8d:performer22==2?0x565d40:performer22==3?0x6c4d39:0xb24b29;
 float scale=f?.938f:pol?1.023f:1.f;
 push(pos,yaw);glScalef(scale,scale,scale);
 oval({0,0,.008f},{.397f,.221f,.006f},0x081129,6);
 float rise=.022f*strength*fabsf(sinf(walk));
 for(int s:{-1,1}){
  float a=strength*sinf(walk)*s,h=strength*sat(cosf(walk)*s);
  V hip{s*.103f,0,.849f+rise},knee{s*.111f,-.041f-a*.133f-h*.124f,.458f+h*.059f},foot{s*.112f,-.303f*a,.089f+h*.122f};
  suit24(42,hip,knee-hip,.433f,s);suit24(43,knee,foot-knee,.43f,s);suit24(30,foot);
 }
 push({0,0,rise+.004f*sinf(t*2.6f)},strength*4*sinf(walk));
 int style24=scene>=4?(performer22==1?33:performer22==4?32:performer22==3?32:31):f?32:33;
 suit24(style24,{0,0,.896f});
 for(int s:{-1,1}){
  V shoulder{s*.196f,0,1.349f},elbow{s*.26f,-.027f+strength*s*.092f*sinf(walk),1.078f},wrist{s*.263f,-.119f+strength*s*.197f*sinf(walk),.853f};
  if(f&&s==1)wrist={.31f,.048f+.171f*strength,.948f};
  if(scene>=4&&s==-1&&give>0){
   V target=V{-.085f,-.319f,1.142f};
   if(scene==5||scene==7||scene==8)target={-.165f,-.112f,1.424f};
   if(scene==9&&performer22==0)target={-.109f,-.398f,1.056f};
   if(scene==9&&performer22==1)target={-.12f,-.412f,1.119f};
   wrist=wrist+(target-wrist)*give;
   V mid={-.229f,-.171f,1.078f};elbow=elbow+(mid-elbow)*give;
   if(scene==5||scene==7||scene==8){
    push(wrist+V{0,-.034f,.031f},14+2*sinf(t),-9);
    box({},{.074f,.011f,.152f},0x20232b,5);
    box({-.016f,-.007f,.052f},{.031f,.004f,.037f},0x2c3137,5);
    for(int j:{0,1}){oval({-.019f,-.011f,.06f-.016f*j},{.007f,.002f,.007f},0x0a1519,5);}
    oval({-.008f,-.01f,.058f},{.002f,.001f,.002f},0xeccf91,1);
    for(int j=0;j<4;j++){
     V tip={-.023f+j*.001f,-.012f,.012f-.016f*j};
     rod({-.039f,.024f,tip.z+.008f},{-.041f,-.007f,tip.z},.008f,skin,2);
     rod({-.041f,-.007f,tip.z},tip,.008f,skin,2);
     oval(tip,{.0078f,.006f,.007f},skin,2);
    }
    rod({.012f,.024f,-.049f},{.039f,.003f,-.018f},.011f,skin,2);
    rod({.039f,.003f,-.018f},{.031f,.010f,.019f},.009f,skin,2);pop();
   }
   if(scene==10&&performer22==3){
    push(wrist+V{0,-.032f,.049f},0,0,16);
    box({},{.107f,.066f,.72f},0x995d2d);
    for(int j=0;j<10;j++)box({.017f,-.034f,-.302f+.061f*j+.01f*sinf(j)},{j%3?.044f:.067f,.006f,.005f},0xffce78);
    pop();
   }
   if(scene==8&&performer22==2){
    box(wrist-Z*.091f,{.086f,.093f,.236f},0x263529);
    box(wrist-Z*.132f,{.095f,.096f,.118f},0xffb151,1);
   }
  }else if(s==(pol?1:-1)&&give>0){
   V target=pol?(t<16?V{.095f,-.59f,1.345f}:V{-.064f,-.386f,1.08f}):V{.035f,-.418f,1.157f};
   wrist=wrist+(target-wrist)*give;
   V e=pol?(t<16?V{.219f,-.319f,1.26f}:V{.033f,-.261f,1.049f}):V{-.052f,-.177f,1.068f};elbow=elbow+(e-elbow)*give;
  }
  int index24=style24==31?25:style24==32?36:40;
  suit24(index24,shoulder,elbow-shoulder,.30f,s);
  suit24(index24+1,elbow,wrist-elbow,.275f,s);
  if(s==-1&&give>0&&(scene==5||scene==7||scene==8))oval(wrist,{.041f,.027f,.06f},skin,2);
  else hand(wrist,give>.3f||f);
  if(scene==1&&t>16&&give>.08f&&((pol&&s==1&&t>=19.91f)||(!pol&&s==-1&&t<19.91f))){
   V key=wrist+V{0,-.032f,pol?.03f:-.033f};
   oval(key,{.026f,.031f,.043f},0x161e26,5);oval(key+V{pol?-.023f:.023f,0,.016f},{.007f,.015f,.009f},0xffb851,1);
   box(key+V{0,0,-.061f},{.012f,.024f,.073f},0xe6dbc6,5);
  }
  if(!pol&&!f&&s==-1&&give>.15f){
   if(scene==0){
    push(wrist+V{0,-.042f,.042f},-14,-13);box({0,0,0},{.154f,.004f,.085f},0xf6e3c4);box({0,-.003f,.029f},{.154f,.002f,.018f},0x4499b4);pop();
   }
  }

 }
 if(scene>=4){
  if(performer22==1){box({.124f,-.163f,1.186f},{.018f,.004f,.071f},0xf1f2e8,1);box({.124f,-.165f,1.186f},{.068f,.004f,.017f},0xf1f2e8,1);}
 }else if(f){
  for(int i=0;i<3;i++)oval({0,-.018f,1.36f+i*.03f},{.179f-.013f*i,.164f,.06f},i==1?0xb92534:0xa21b29,3);
  rod({.064f,-.134f,1.366f},{.126f+.018f*sinf(3*t),-.162f,.747f},.082f,0xb42736,3,.48f);
 }else if(pol){
  for(int i=0;i<2;i++)oval({0,0,1.077f+i*.076f},{.249f,.157f,.023f},0xc3df51,1);
  oval({0,0,.955f},{.245f,.166f,.048f},0x131927);box({.105f,-.125f,1.268f},{.076f,.021f,.046f},0xe6f3fa,5);
 }else{
  for(int s:{-1,1})rod({s*.163f,-.046f,1.415f},{s*.068f,-.128f,1.298f},.051f,0x44516c);
  oval({0,.057f,1.368f},{.208f,.144f,.091f},0x343e5a);
  rod({0,-.122f,.947f},{0,-.133f,1.322f},.005f,0x9ba5b4,5);
  for(int j=0;j<5;j++)oval({-.027f,-.123f,1.028f+.059f*j},{.008f,.009f,.009f},0x80706a,5);
 }
 head(role,chin,turn,glance,1.5f*sinf(t*1.17f+role));
 pop();pop();
}

void skyline(){
 for(int i=-14;i<=14;i++){
  float x=i*5.18f,h=4+8*abs(sinf(i*2.84f+.28f));
  box({x,27,-5+h/2},{5.1f,4,h+10},0x192642);
  for(int j=-1;j<=1;j++)for(int a=0;a<int(2*h);a++)
   if(abs(sinf(5.345f*i+81*j+6.83f*a))>.52f)box({x+j,24.92f,a*.66f},{.48f,.02f,.227f},(i+a)%4?0x406692:0xf9b46a,1);
 }
}
void platform(){
 skyline();
 box({0,-2,-.16f},{106,10,.306f},0x536174,4);
 for(float y:{1.88f,2.18f})box({0,y,.005f},{106,.064f,.009f},0xe8a249,1);
 for(int i=-55;i<=55;i++)box({i*.172f,2.03f,.007f},{.088f,.129f,.014f},0xf4b558);
 for(int s:{-1,1}){
  box({0,5+s*.8f,-.985f},{140,.143f,.18f},0x657987);
  box({0,float(s*3),5.25f},{120,6.14f,.129f},0x243c54);
  for(int i=0;i<5;i++)box({0,s*(.62f+i*1.075f),5.11f},{120,.084f,.241f},0x7e8079);
 }
 for(int i=-7;i<=7;i++){
  float x=i*9.4f-4.7f;
  box({x,-1.22f,2.47f},{.51f,.55f,5},0x344660,5);
  box({x,-1.22f,.385f},{.62f,.64f,.77f},0x1b2849);
  for(int s:{-1,1}){
   rod({x,-1.22f,3.39f},{x+1.2f*s,-1.22f,4.94f},.112f,0x6e8898);
   box({x,s*2.f,4.99f},{.277f,6,.31f},0x576280);
   box({x,s*.95f,4.81f},{.19f,2.67f,.046f},0xffebb3,1);
   box({x+4.7f,s*2.54f,4.83f},{8.8f,.063f,.049f},0xffd399,1);
  }
  box({x,1.64f,1.717f},{1.94f,.089f,.49f},0x143357);
  for(int s:{-1,1})box({x+s*.81f,1.68f,.79f},{.052f,.071f,1.58f},0x47556b);
  sign("signF",{x,1.565f,1.746f},1.03f,0xe8ecff);
 }
 box({-.79f,.64f,3.52f},{5.04f,.17f,1.04f},0x0d2136);
 for(int s:{-1,1})box({-.79f+1.91f*s,.64f,4.44f},{.061f,.072f,1.08f},0x4f596b);
 box({-.79f,.544f,3.018f},{5.04f,.02f,.033f},0xe39039,1);
 sign("signA",{-1.90f,.538f,3.65f},2.12f,0xf2f6fc);sign("signB",{-1.91f,.533f,3.263f},2.09f,0x90bedb);
 sign("signC",{.504f,.537f,3.736f},1.91f,0xffcb69);sign("signD",{.492f,.535f,3.312f},1.97f);
 // 停靠的十二节车组。站台边缘与车门齐平。
 float train=35+1.43f*powf(max(0.f,t-29.35f),2);
 push({train,5.08f,-5.31f},-90);
 glBindBuffer(GL_ARRAY_BUFFER,rollingStock);glVertexPointer(3,GL_FLOAT,20,0);glNormalPointer(GL_BYTE,20,(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,20,(void*)16);
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
 glDrawArrays(GL_TRIANGLES,0,stockCount);
 glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glBindBuffer(GL_ARRAY_BUFFER,0);pop();
 float dx=2.55f+train-35;
 box({dx,3.225f,1.18f},{1.47f,.128f,2.406f},0x162637);
 box({dx,3.142f,1.204f},{1.258f,.039f,2.283f},0xffdca0,1);
 for(int s:{-1,1}){
  float doorX=dx+s*(.33f+.64f*(1-at(28.69f,29.38f)));
  box({doorX,3.078f,1.19f},{.654f,.072f,2.342f},0xb6bec7,5);
  box({doorX,3.029f,1.625f},{.397f,.035f,.886f},0x17243a,5);
  box({doorX,3.014f,1.625f},{.314f,.027f,.793f},0x958b71,1);
 }
}
void bag(V p,float a){
 push(p,a);box({0,0,.373f},{.363f,.222f,.573f},0x793d2e,5);
 for(int i=-3;i<=3;i++)box({.046f*i,-.119f,.369f},{.017f,.021f,.529f},0xb07450,5);
 for(int s:{-1,1}){
  oval({s*.137f,0,.06f},{.033f,.058f,.058f},0x191925);
  box({s*.063f,0,.787f},{.019f,.022f,.258f},0xa78367,5);
 }
 box({0,0,.92f},{.159f,.046f,.041f},0x271927);pop();
}
void departure(){
 float depart=at(25.65f,26.8f),walk=at(26.04f,29.28f);
 float a=70+10*at(7.2f,9.04f)-14*at(26,28)+59*at(27.6f,30.65f);
 V hers{.733f+1.85f*walk,walk*3.49f,0};
 float angle=-69-140*depart+29*at(27.2f,28.6f);
 if(walk<.88f){
  person(2,hers,angle,3+11*within(5.5f,8.4f)+10*within(11,16.8f)+6*within(24.65f,26.76f),-12+11*depart+13*within(11.4f,16.5f),-.59f,walk*21,within(26,29.06f,.62f));
  bag(hers+V{.291f*cosf(angle*D)-.144f*sinf(angle*D),.291f*sinf(angle*D)+.144f*cosf(angle*D),0},angle);
 }
 person(1,{-.725f,.016f,0},a,5+13*within(14.3f,17.78f)+8*at(31.5f,34.86f),8+9*within(26.1f,31.5f),.57f,0,0,within(7.52f,15.96f,1.3f));
}
void shoulder(){
 skyline();
 box({0,0,-.128f},{71,15,.235f},0x344458,4);
 for(int i=-11;i<=11;i++){
  float x=i*4.f;
  box({x,5.81f,.41f},{.105f,.15f,.85f},0x687996);
  box({x,5.81f,.68f},{4.01f,.14f,.15f},0xb7c1c2,5);
  box({x,5.81f,.54f},{.15f,.165f,.077f},0xffc170,1);
  box({x,-1.35f,.005f},{2.01f,.12f,.012f},0xbdbac0);
  if(i%3==0){
   box({x-2,5.95f,3.65f},{.125f,.125f,7.3f},0x748da8);
   box({x-2,5.41f,7.33f},{.35f,1.21f,.09f},0xffd47f,1);
  }
 }
 push({1.22f,1.51f,0},-90);saloon(false,0,0);pop();
 push({-5.11f,.801f,0},-79);saloon(true,0,0);pop();
 for(int s:{-1,1}){
  float x=-5.16f+.16f*s;
  box({x,.86f+.298f*s,1.64f},{.215f,.56f,.129f},sinf(t*11)*s>0?(s<0?0xff150e:0x288aff):0x201c39,1);
 }
}
void consoleScene(){
 float walk=at(8.25f,10.5f),out=at(23,27.96f);
 float reach=within(10.27f,14.1f,.89f)+within(18.15f,20.94f,1.04f);
 person(3,{-.374f-2.24f*(1-walk)-out*3.63f,-.032f-.17f*out,0},77-171*at(22.3f,23.7f),5+6*within(11.6f,13.4f)+10*within(17.28f,20.8f),5,.47f,walk*12+out*18,within(8.2f,10.56f,.45f)+within(23,28),reach);
 person(1,{.413f-out*3.08f,-.021f-out*.04f,0},-71-23*at(23,24),21-14*within(12,14.52f)+6*within(17.02f,20.96f)-13*at(21.81f,24),-8,-.43f,out*17,within(23,28),within(17.79f,21.08f,1.28f));
}

void gallery(){
 box({0,-1,-.113f},{41,24,.225f},0x394355,4);
 box({0,5,2.9f},{36,.25f,6.8f},0x102336);
 for(int j=-5;j<=5;j++){
  box({j*1.91f,4.52f,2.18f},{.068f,.081f,5.1f},0x358c9a,1);
  box({j*1.91f,3,.048f},{.055f,3,.021f},0x32848e,1);
 }
 // 透明展柜内的白车、鱼、光束和上升的气泡
 // 正面为通透的长边。两侧端板放在车头车尾之外。
 box({0,1.62f,.12f},{7.76f,4.14f,.22f},0x203448);
 box({0,3.68f,1.99f},{7.69f,.057f,3.87f},0x0d3544);
 for(int s:{-1,1}){
  box({3.82f*s,1.62f,1.933f},{.081f,4.22f,3.98f},0x173945);
  box({2.71f*s,1.64f,3.66f},{.115f,3.81f,.074f},0x66dce9,1);
 }
 for(int i=0;i<137;i++){
  float w=.124f+.059f*sinf(i*3.519f);
  oval({3.47f*sinf(i*17.42f),1.618f+1.812f*cosf(i*9.775f),.221f},{w,w*.67f,w*.58f},i%2?0x304e57:0x477076);
 }
 push({0,1.66f,.242f},-76);saloon(false,0,0);pop();
 for(int i=0;i<105;i++){
  float frac=fmodf(t*(.113f+.015f*sinf(i))+i*.341f,1.f),a=.006f+.011f*(.5f+.5f*sinf(i));
  oval({3.36f*sinf(i*19.83f)+.046f*sinf(5*t+i),-.191f+.092f*cosf(i*81),.33f+3.18f*frac},{a,a,a},0x70b8cc,1);
 }
 for(int i=0;i<6;i++){
  float a=t*.84f+i*11.298f;
  push({3.2f*sinf(.35f*a),-.117f+.08f*sinf(a+4),1.66f+.75f*sinf(a*.48f)+.046f*sinf(4*a)},(cosf(.35f*a)>0?0:180)+8*sinf(a*4));
  oval({0,0,0},{.093f,.025f,.033f},0xe69f43,1);
  rod({-.064f,0,0},{-.119f,.021f*sinf(a*6),.029f},.011f,0xffc354,1);
  rod({-.064f,0,0},{-.119f,.021f*sinf(a*6),-.029f},.011f,0xffc354,1);
  oval({.058f,-.024f,.008f},{.005f,.006f,.006f},0x1b2430);pop();
 }
 box({0,-.438f,.146f},{7.85f,.32f,.29f},0x0c1323);
 for(int s:{-1,1})box({s*3.78f,-.46f,1.99f},{.036f,.032f,3.96f},0x80d9df,1);
 box({0,-.445f,3.69f},{7.66f,.028f,.018f},0xadeae4,1);
 box({0,-.51f,3.32f},{7.82f,.061f,.63f},0x0c1a2a);
 sign("signG",{-.28f,-.556f,3.42f},1.76f);sign("signH",{-.28f,-.556f,3.144f},1.871f,0x97c7cd);
 sign("signI",{1.58f,-.62f,.164f},1.86f,0xb7e0dd);
}
void screen20(){
 compile();
 t=station.intro?station.sceneTime:station.tail;
 scene=station.intro?0:t<28.96f?1:2;
 glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,atlas);glUseProgram(shader);
 glUniform1i(field("place"),scene);glUniform1f(field("tick"),t);
 glViewport(0,0,W,H);glDepthMask(true);glDisable(GL_BLEND);glEnable(GL_DEPTH_TEST);
 glClearColor(.033f,.055f,.115f,1);glClear(GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT);
 if(scene==0){
  float blur=0;
  if(t<5.09f){
   dolly({-2.45f+.25f*t,-7.79f+.44f*t,2.02f-.112f*t},{-.26f,.82f,2.12f-.089f*t},40);
  }else if(t<25.83f){
   bool woman=t<8.07f||(t>=11.8f&&t<16.57f)||t>=21.05f;
   float sign=woman?1:-1,qt=woman?at(5,25):at(8,20);
   float shift=woman?-.024f:.072f;
   dolly({-sign*(.684f-qt*.36f),-1.021f+.216f*qt,1.557f+.027f*sinf(.8f*t)},{sign*.576f,.009f,1.526f+shift},28.4f-qt*2.5f);
   blur=3.27f;
  }else if(t<29.46f){
   dolly({-1.651f+.23f*(t-26),-3.67f,1.21f},{.88f+.239f*(t-26),.92f,1.025f},29);
  }else{
   float q=at(29.46f,35.7f);
   dolly({-1.51f+.881f*q,-3.06f-.64f*q,1.6f},{-.35f,.046f,1.369f},26);blur=1.43f;
  }
  platform();if(blur>0)lensPass(2,blur);departure();
 }else if(scene==1){
  if(t<12.74f)dolly({-1.66f+.39f*(t-8),-2.36f,1.382f},{-.074f,0,1.367f},32);
  else if(t<15.91f)dolly({-.56f,-1.044f,1.574f},{.31f,0,1.551f},23.6f);
  else if(t<18.16f)dolly({.61f,-1.18f,1.62f},{-.289f,0,1.617f},28);
  else if(t<20.57f)dolly({-.1f,-1.24f,1.29f},{0,-.102f,1.122f},24.3f);
  else if(t<23.6f)dolly({.74f,-1.32f,1.52f},{-.233f,0,1.624f},25);
  else dolly({-1.26f,-5.5f-(t-23.6f)*.37f,1.32f},{-.75f-(t-23.6f)*.277f,0,1.09f},31.5f);
  shoulder();lensPass(2,t<12.74f?1.31f:t<23.6f?2.78f:0);consoleScene();
 }else{
  float out=at(39.4f,46.7f);
  if(t<34.9f)dolly({-3.7f+.42f*(t-29),-7.48f,1.58f},{.037f,.61f,1.825f},36.7f);
  else if(t<39.31f)dolly({2.48f-.28f*(t-35),-4.2f,1.16f},{.02f,.8f,1.166f},30);
  else dolly({.045f,-6.72f-out*2,1.19f},{-.1f,.34f,1.762f},36);
  gallery();
  if(t<34.9f||t>=39.31f)person(1,{-1.53f-out*5.8f,-1.36f-.52f*out,0},145+123*at(39.39f,41.23f),7+11*at(33,35)-10*at(40,42),10,.23f,out*33,within(39.85f,46.7f,1.1f));
 }
 lensPass(3);glUseProgram(0);glActiveTexture(GL_TEXTURE0);ui();
}
}
