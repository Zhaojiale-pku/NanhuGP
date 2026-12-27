// 场地专用程序。静态投影直接由赛道几何生成，纹理坐标以米为单位。
// 太阳方向与车漆的直射项一致。车辆的接触暗部、灯束、潮湿反射只在主视图求值。
static const char* venueVertex=R"gl(#version 400 compatibility
uniform int shadowPass;
uniform float tick;
uniform vec3 sideCamera,upCamera,camera;
out vec3 p,n,colour,sunCoord;
out vec4 uv;
flat out int mat;
const vec3 dir=normalize(vec3(1.29,-.94,1));
const vec3 u=normalize(vec3(.94,1.29,0));
const vec3 v=cross(dir,u);
void main(){
 vec3 q=gl_Vertex.xyz;
 uv=gl_MultiTexCoord0;
 colour=gl_Color.rgb;
 mat=int(gl_Color.a*255.+.5);
 if(mat==33){
  float theta=tick*(.69+.07*cos(uv.z*18.));
  q.xz+=mat2(cos(theta),sin(theta),-sin(theta),cos(theta))*uv.xy;
 }else if(mat==32){
  float azimuth=tick*.74+uv.z*.037;
  vec3 ray=vec3(cos(azimuth),sin(azimuth),.041);
  vec3 lateral=vec3(-sin(azimuth),cos(azimuth),0);
  q+=ray*(2.18+uv.x*94.)+(lateral*cos(uv.y)+vec3(0.,0.,sin(uv.y)))*(.52+uv.x*6.);
 }else if(mat==28||mat==31){
  q+=uv.z*(uv.x*sideCamera+uv.y*upCamera)+normalize(camera-q)*.17;
 }else if(mat==11){
  float f=sin(uv.y+tick*1.37);
  q.xy+=vec2(cos(uv.y),sin(uv.y))*(f*uv.w+uv.x*sin(tick*3.64+uv.y+2.*uv.x));
  q.z+=cos(uv.y+tick*.82)*uv.z;
 }else if(mat==17){
  q.xy+=vec2(.36,.18)*uv.y*sin(dot(q.xy,vec2(.2,.13))+tick*1.52+q.z*.9);
 }else if(mat==26){
  q.xy+=vec2(.046,.035)*uv.y*sin(q.x*2.+q.y*.34+tick*2.52);
 }
 p=q;n=gl_Normal;
 vec3 rel=q-vec3(73.,-21.,6.);
 vec3 clip=vec3(dot(u,rel)/625.,dot(v,rel)/529.,dot(-dir,rel)/1038.);
 sunCoord=clip*.5+.5;
 gl_Position=shadowPass==1?vec4(clip,1.):gl_ProjectionMatrix*vec4(p,1.);
})gl";
static const char* venueFragment=R"gl(#version 400 compatibility
in vec3 p,n,colour,sunCoord;
in vec4 uv;
flat in int mat;
out vec4 frag;
uniform sampler2D noiseTex,skyTex,mirrorTex,landTex,branchTex,quayside;
uniform sampler2DShadow depthTex;
uniform vec3 camera,res,hot,warm,body[12],measure[6];
uniform int shadowPass,reflected,world,key,objects,hour,sky,season,climate;
uniform float tick,plane,overlook,mileage;
const vec3 dir=normalize(vec3(1.29,-.94,1.));
float cap(float x){return clamp(x,0.,1.);}
float h21(vec2 k){
 vec3 x=fract(k.xyx*vec3(.1031,.1030,.0973));
 x+=dot(x,x.yzx+33.33);
 return fract((x.x+x.y)*x.z);
}
float shine(float key){return key<=0.?1.:smoothstep(key-2.,key+4.,mileage);}
float line(float x,float width){
 float aa=min(.39,max(fwidth(x)*.6,.0006));
 return 1.-smoothstep(width-aa,width+aa,abs(x));
}
float repeatLine(float x,float width){
 float aa=clamp(fwidth(x)*.54,.0006,.47);
 return 1.-smoothstep(width-aa,width+aa,abs(fract(x+.5)-.5));
}
float sunVisibility(float cosine,float dist){
 if(any(greaterThan(abs(sunCoord-.5),vec3(.499))))return 1.;
 float spread=.97/4096.;
 vec3 m=sunCoord;
 m.z-=.000034+.000081*(1.-cosine);
 if(dist>133.)return texture(depthTex,m);
 return .25*(texture(depthTex,m+vec3(spread*.95,spread*.35,0))+
             texture(depthTex,m+vec3(-spread*.33,spread*.97,0))+
             texture(depthTex,m+vec3(-spread*.94,-spread*.34,0))+
             texture(depthTex,m+vec3(spread*.32,-spread*.96,0)));
}
vec3 env(vec3 r,float night,float dusk){
 vec3 a=textureLod(skyTex,vec2(.36+atan(r.y,r.x)*.159155,.5+asin(clamp(r.z,-1.,1.))*.31831),2.).rgb;
 a=mix(a,vec3(.78,.48,.307)*(.55+.52*a),dusk);
 return mix(a,vec3(.055,.084,.172)*(.8+.5*a),night);
}
vec3 reflection(vec3 r,float night,float dusk,vec2 ripple,float strength){
 vec3 c=env(r,night,dusk);
 if(res.z<.5||reflected==1)return c;
 vec2 t=gl_FragCoord.xy/res.xy;
 t.y=1.-t.y;
 t+=clamp(ripple,vec2(-.04),vec2(.04));
 float edge=min(min(t.x,t.y),min(1.-t.x,1.-t.y));
 vec3 m=texture(mirrorTex,clamp(t,.002,.998)).rgb;
 vec2 smear=vec2(.0008,.0044);
 m=m*.52+.24*(texture(mirrorTex,clamp(t+smear,.002,.998)).rgb+texture(mirrorTex,clamp(t-smear,.002,.998)).rgb);
 return mix(c,m,strength*smoothstep(.001,.036,edge));
}
float spec(vec3 N,vec3 H,float power){return pow(max(.00001,dot(N,H)),power);}
)gl"
#include "tire_contact.h"
R"gl(
float sq(float t){return t*t;}
vec4 layer(vec2 st,vec2 corner){
 vec2 q=corner+.003+.494*fract(st);
 return textureGrad(landTex,q,.494*dFdx(st),.494*dFdy(st));
}
float caustic(vec2 q){
 q*=.31;
 vec2 v=vec2(sin(q.y*1.5+tick*.65),cos(q.x*1.6+tick*.54));
 float r=texture(noiseTex,q*.054+v*.032+tick*.0018).g;
 float a=1.-smoothstep(.01,.16,abs(r-.5));
 return a*a;
}
void main(){
 if(shadowPass==1){
  if(mat==25||mat==11||mat==28||mat>30)discard;
  if(mat==4&&textureLod(branchTex,uv.xy,3.).r<.24)discard;
  if(mat==29&&textureLod(branchTex,.5+.5*uv.xy,3.).g<.27)discard;
  frag=vec4(1);return;
 }
 if(reflected==1&&(p.z<plane+.04||mat==7))discard;
 vec3 V=camera-p;
 float dist=max(length(V),.0001);
 V/=dist;
 vec3 N=n*inversesqrt(max(dot(n,n),.0001));if(dot(N,V)<0.)N=-N;
 vec3 R=reflect(-V,N),H=normalize(dir+V);
 float a=cap(dot(N,dir)),f=pow(1.-cap(dot(N,V)),4.);
 float night=climate==3?1.:0.;
 float dusk=hour==4?.92:hour==0?.53:hour==1?.44:hour==3?.31:0.;
 float cloud=sky==3?.95:sky==4?.75:sky==1?.42:sky==2||sky==5?.85:.0;
 float wet=sky==2||sky==5?1.:0.;
 float dark=max(night,hour==0?.58:hour==4?.61:hour==1?.29:0.);
 float snow=sky==4?1.:season==3?.36:0.;
 if(mat==32){
  float lit=shine(uv.z);
  float falloff=pow(1.-cap(uv.x),1.73)*smoothstep(.0,.05,uv.x);
  frag=vec4(colour,falloff*lit*(.023+.048*dark));return;
 }
 if(mat==28||mat==31){
  float r2=dot(uv.xy,uv.xy);
  float halo=exp(-r2*5.6)*.28+exp(-r2*28.)*.43+exp(-r2*108.)*.24;
  float lightPower=max(.105+.87*dark,.39*float(world==1));
  float fade=(1.-smoothstep(78.,155.,dist))*smoothstep(.65,2.38,dist);
  float strength=halo*uv.w*lightPower*fade;
  if(mat==31)strength=halo*shine(uv.w)*(.73+.42*lightPower)*(1.-smoothstep(210.,446.,dist));
  frag=vec4(mix(colour,vec3(1.),.15),strength);return;
 }
 float occ=clamp(uv.w,.14,1.);
 float sun=(1.-night)*(1.-cloud*.95);
 float visibility=sun>.04?sunVisibility(a,dist):.74;
 vec3 direct=mix(vec3(.633,.612,.554),vec3(.81,.465,.23),dusk)*a*sun*visibility;
 vec3 ambient=(vec3(.438,.486,.534)+vec3(.047,.047,.039)*cloud)*(.71+.29*cap(N.z+.21));
 ambient=mix(ambient,vec3(.29,.307,.373),dusk*.78);
 ambient=mix(ambient,vec3(.149,.195,.327),night);
 vec3 surface=colour,glow=vec3(0.);
 vec3 tex=texture(noiseTex,p.xy*.057).rgb;
 float haze=sky==3?.009:sky==5?.0036:sky==4?.0025:sky==2?.0021:sky==1?.00133:.00088;
 float seaFog=0.;
 // 1 柏油。横纵坐标连续，近处可见沥青骨料、填缝和行车压实的两条轮迹。
 if(mat==1){
  vec2 st=uv.xy;
  float x=st.x,t=st.y;
  float across=abs(x);
  float edge=cap((across-5.3)*.63);
  vec3 grit=texture(noiseTex,st*vec2(.168,.143)).rgb;
  vec3 aggregate=texture(noiseTex,st*vec2(.46,.41)).rgb;
  vec3 mottled=texture(noiseTex,st*vec2(.043,.0048)).rgb;
  float grooves=texture(noiseTex,st*vec2(.28,.0028)).r;
  float tread=1.-smoothstep(.15,.64,abs(abs(across-2.43)-.84));
  float speck=.4*(grit.r-.5)+.41*(aggregate.r-.5)+.17*(mottled.g-.5)+.115*(grooves-.5);
  float fade=smoothstep(5.,130.,dist);
  surface=vec3(.315,.328,.344)*(.99+speck-.092*tread*(.6+grooves)-.17*edge);
  float chips=layer(st*.138,vec2(.5,.5)).a;
  surface*=1.+.48*(chips-.5);
  float expansion=repeatLine(t*.04545,.0017);
  surface*=1.-.44*expansion*(1.-fade);
  float wear=cap(.846+grit.r*.32-.42*smoothstep(.54,.82,mottled.r+aggregate.g*.166));
  float dash=line(x,.070)*smoothstep(.0,.044,fract(t*.091))*(1.-smoothstep(.411,.47,fract(t*.091)));
  float flank=line(across-5.97,.084)+line(across-6.3,.036);
  float stud=line(across-6.69,.206);
  // 起终点棋盘线由实际计时线上的互动标记绘制。
  float mark=cap(max(dash,flank));
  surface=mix(surface,vec3(.91,.923,.892),mark*wear);
  surface=mix(surface,mix(hot,vec3(.819,.81,.765),step(.49,fract(t/5.))),stud*wear);
  surface*=1.-.23*smoothstep(6.58,7.07,across);
  surface=mix(surface,vec3(.773,.828,.86),snow*cap((mottled.g-.515)*3.64+edge*.64-.43*tread));
  float damp=cap(.092+.084*tread+.73*wet+.29*dark+.13*uv.z);
  float pools=cap((mottled.g-.445)*5.8+wet*.56-.22)*wet;
  float glint=spec(normalize(N+vec3((grit.rg-.5)*.12,0)),H,67.)*.28*sun*visibility;
  surface*=1.-damp*.33;
  glow+=vec3(1.,.85,.67)*glint;
  if(f+wet+dark+uv.z>.03){
   vec2 smear=(grit.rg-.5)*(.046-.034*pools);
   vec3 reflectedLight=reflection(R,night,dusk,smear,.92);
   float planar=1.-smoothstep(.7,3.8,abs(p.z-plane));
   glow+=reflectedLight*(.14+.86*planar)*max(.036,damp*.62+pools*.36)*(.18+.68*f)*(.62+.38*visibility);
  }
  float tube=cap(uv.z);
  if(uv.z>1.01){
   float wave=.63+.37*sin(t*.41888+.3);
   glow+=vec3(.027,.119,.179)*(.69+wave*.29)+hot*(.06+.19*edge)*wave;
   glow+=hot*cap(f*.52)*(.7+.3*cos(t*.42))*.37;
  }
  if(tube>.01){
   direct*=1.-.91*tube;
   ambient=mix(ambient,vec3(.246,.367,.461),tube*.72);
   glow+=hot*(.014+.053*edge*edge)*tube*(.87+.13*sin(t*.47));
  }
  glow+=hot*(.014+.093*dark+.064*wet)*exp(-1.6*(7.08-across))*(.76+.24*sin(t*.3927));
  // 路灯和檐灯照亮同一段柏油。湿润时拉长高光，灯池与护栏立柱对应。
  float pool=0.;
  for(int side=-1;side<=1;side+=2){
   float sign=float(side);
   float spacing=world==3?36.:72.;
   float offset=world==3?0.:(side==1?18.:54.);
   float gap=mod(t-offset+.5*spacing,spacing)-.5*spacing;
   float dx=x-(world==3?7.45:4.41)*sign;
   pool+=exp(-.033*gap*gap-.073*dx*dx)*(.185+.055*wet);
   pool+=wet*.16*exp(-.019*sq(gap-3.)-.29*dx*dx);
  }
  if(world!=1){
   vec3 lamp=world==3?vec3(1.,.378,.122):vec3(1.,.782,.528);
   glow+=lamp*pool*(.073+.93*dark+.25*wet)*(.77+grit.r*.48)*(1.-tube);
  }
  if(tube>.1&&world!=1){
   float band=.5+.5*cos(t*.349);
   glow+=warm*(.051+.066*band)*tube+hot*.15*edge*tube;
  }
  glow+=vec3(1)*mark*dark*.143;
  for(int i=0;i<objects;i++){
   vec3 d=p-body[2*i];if(dot(d,d)>940.)continue;
   vec2 forward=body[2*i+1].xy,right=vec2(forward.y,-forward.x);
   float l=dot(d.xy,forward),w=dot(d.xy,right),lengthHalf=measure[i].x,width=measure[i].y;
   float vertical=abs(d.z-dot(d.xy,N.xy)*(-1./max(N.z,.48)));
   occ*=1.-tireOcclusion101(vec2(w,l),vec3(width,lengthHalf,0.),axles101[2*i],axles101[2*i+1],vertical);
   if(dark+wet>.08&&abs(d.z)<6.2){
    float cone=smoothstep(1.56,4.72,l)*(1.-smoothstep(7.,33.,l))*exp(-sq((abs(w)-.82)/max(.55,.29*l)))*(.52+.33*grit.g);
    float tail=smoothstep(1.76,3.,-l)*(1.-smoothstep(2.8,7.1,-l))*exp(-sq((abs(w)-.81)*1.32));
    glow+=(dark+.49*wet)*(vec3(.205,.24,.26)*cone+vec3(.33,.035,.012)*tail);
   }
  }
 }else if(mat==25){
  float a=.043+.28*f;
  float seam=repeatLine(uv.x/5.,.0037);
  float streak=repeatLine((uv.y+.13*uv.x)/4.5,.021)*(.41+.38*sin(p.z*.64));
  vec3 rib=mix(vec3(.07,.33,.54),vec3(.72,.95,1.),f);
  vec3 shine=hot*(.35+.67*spec(N,H,45.));
  frag=vec4(rib+shine*.39,cap(a+seam*.18+streak*.21));return;
 }else if(mat==2){
  float r=uv.y*12.36;
  float ridge=.79+.18*sin(r)+.089*cos(r*2.);
  surface*=ridge*(1.-.32*repeatLine(uv.x*.25,.008));
  float bolt=repeatLine(uv.x*.5,.017)*line(uv.y-.55,.03);
  surface=mix(surface,vec3(.15,.186,.192),bolt);
  glow+=hot*dark*(.038+.068*sq(cos(uv.x*.08727)))+vec3(.35,.39,.44)*f*.36;
 }else if(mat==3||mat==21){
  // 三向投影岩壁，平台随法向和天气过渡到草地或积雪。
  vec3 b=abs(N);b*=b;b*=b;b/=max(.0001,b.x+b.y+b.z);
  vec3 q=p*.10;
  vec4 rock=layer(q.yz,vec2(0.,.5))*b.x+layer(q.xz,vec2(0.,.5))*b.y+layer(q.xy,vec2(0.,.5))*b.z;
  vec4 field=layer(q.xy*.54,vec2(0.));
  vec4 scatter=layer(q.xy*.097,vec2(.5,0.));
  float moss=smoothstep(.59,.91,N.z+.39*(field.g-.4)+.51*(scatter.b-.52));
  vec3 soil=vec3(.28,.31,.20)+field.rgb*vec3(.14,.32,.33);
  if(key==4||season==2)soil=vec3(.41,.37,.23)+.28*scatter.rgb;
  float crest=pow(max(.11,rock.a*2.),.56);
  vec3 stone=mix(rock.rgb,vec3(dot(rock.rgb,vec3(.35,.5,.15))),.77)*colour*2.23;
  stone*=mix(.69,1.31,smoothstep(.27,.71,scatter.r));
  if(key==4){
   float band=p.z+.064*p.x+.052*p.y;
   band+=1.8*sin(.067*p.x+.042*p.y)+2.43*scatter.r;
   float coarse=sin(band*.89+.51*scatter.r)+.39*cos(band*3.317+.613*rock.g);
   stone*=vec3(1.037,.944,.872)*(.934+.074*coarse*(1.-smoothstep(140.,650.,dist)));
  }
  surface=mix(stone,soil,mat==3?moss:0.);
  surface*=mix(.62+.41*crest,.39+1.31*field.a,moss);
  float heightLimit=key==13?76.:key==4?308.:142.;
  float peak=smoothstep(heightLimit-25.,heightLimit+48.,p.z+scatter.g*54.);
  float frost=max(snow*.94,peak)*smoothstep(.015,.68,N.z+rock.g*.53-.25);
  surface=mix(surface,vec3(.899,.942,.968),frost);
  surface*=1.-.21*wet;
 }else if(mat==4||mat==26||mat==17||mat==29){
  float pores=texture(noiseTex,vec2(p.x+p.y,p.z)*.224).r;
  if(mat==4){
   float needles=texture(branchTex,uv.xy,-.68).r;
   if(needles<mix(.41,.143,smoothstep(19.,128.,dist)))discard;
   surface*=.77+.88*needles;
   glow+=vec3(.008,.021,.011)*cap(N.z+.3);
  }
  if(mat==29){
   float radial=dot(uv.xy,uv.xy);
   float edge=texture(branchTex,.5+.5*uv.xy,-.46).g;
   if(edge<mix(.32,.18,smoothstep(20.,149.,dist)))discard;
   surface*=.59+.86*edge-.17*radial;
   if(season==0&&world==3)surface=mix(surface,vec3(.96,.68,.72),.61*edge);
  }
  if(mat==4||mat==26||mat==29){
   if(season==2&&world==3)surface=mix(surface,vec3(.78,.26,.078),.63);
   surface=mix(surface,vec3(.76,.854,.886),snow*smoothstep(.0,.73,N.z+.39*pores));
  }else{
   glow+=vec3(.12,.44,.31)*(.12+.33*uv.y);
   seaFog=.13;
  }
  surface*=.73+.5*pores;
  direct+=vec3(.043,.077,.038)*sun;
 }else if(mat==5||mat==18||mat==22){
  vec2 q=uv.xy;
  vec2 unit=mat==5?vec2(2.19,3.47):mat==18?vec2(2.13,3.2):vec2(.83,1.19);
  vec2 t=q/unit;
  vec2 grid=floor(t);
  float stableSeed=floor(uv.z*6.+.35);
  float seed=h21(grid+vec2(stableSeed,0.));
  float floorNo=h21(vec2(grid.y,stableSeed));
  float exposed=(1.-repeatLine(t.x,mat==22?.045:.06))*(1.-repeatLine(t.y,mat==22?.087:.13));
  float frame=repeatLine(t.y-.139,.018)+repeatLine(t.x-.5,.012);
  float floorFade=smoothstep(.2,1.7,length(fwidth(t)));
  exposed=mix(exposed,.66,floorFade);
  vec3 skyPanel=env(R,night,dusk);
  vec3 glass=colour*(.39+.24*seed+.14*floorNo)+skyPanel*(.16+.16*f);
  glass=mix(glass,vec3(.056,.071,.081),cap(frame*.74)*(1.-floorFade));
  vec3 stone=mat==22?colour:mat==18?vec3(.7,.655,.588):colour*1.23;
  surface=mix(stone,glass,exposed);
  if(mat==22)surface=mix(colour,vec3(.938,.677,.378),exposed*.74);
  float lit=smoothstep(.43,.75,seed*.64+floorNo*.49);
  vec3 lamp=mix(vec3(1.,.704,.355),vec3(.536,.789,1.),smoothstep(.5,.82,floorNo));
  if(mat==22){lit=.59+.37*seed;lamp=mix(vec3(1.,.39,.072),vec3(1.,.684,.315),floorNo);}
  float shade=1.-smoothstep(.72,1.,fract(t.y)+(.09*seed-.07));
  float slats=mat==22?.83-.23*repeatLine(t.x*3.,.043):1.-.19*repeatLine(t.y*12.,.19)*step(.36,seed);
  slats=mix(slats,.96,smoothstep(.03,.46,length(fwidth(t))));
  if(mat!=22){
   // 远处窗格的灯色和亮度趋向同一座楼的平均值，避免高速掠过时整栋闪动。
   float cool=h21(vec2(stableSeed,4.49));
   vec3 temper=mix(vec3(1.,.676,.392),vec3(.566,.808,1.),cool);
   lamp=mix(lamp,temper,.36+.64*floorFade);
   lit=mix(lit,.42+.21*cool,floorFade);
   shade=mix(shade,.92,floorFade);
   float blind=repeatLine(t.y-.28,.088);
   vec3 curtain=vec3(.637,.564,.445)*(.48+.38*floorNo);
   surface=mix(surface,curtain,blind*smoothstep(.52,.62,seed)*exposed*.52*(1.-floorFade));
  }
  glow+=exposed*lit*lamp*(.041+.83*dark)*(.64+.31*seed)*(.78+.22*shade)*slats;
  if(mat==22)glow+=vec3(.091,.028,.009)*dark*lit;
  if(mat==5||mat==18){
   float windowLine=repeatLine(t.y*.25,.009);
   glow+=hot*windowLine*.059*dark;
   glow+=skyPanel*(.21+.18*f)*exposed*(1.-dark);
   glow+=vec3(.019,.052,.085)*(1.-exposed)*dark;
  }
 }else if(mat==7){
  vec2 travel=p.xy*.018;
  vec3 r=texture(noiseTex,travel+tick*vec2(.004,.008)).rgb;
  vec3 wave=texture(noiseTex,travel*.37-tick*vec2(.003,.004)).rgb;
  // 不同波长的波列以各自的频率传播。斜率叠加后再求视线反射方向。
  vec2 wind=normalize(vec2(.81,.54));
  vec2 crosswind=normalize(vec2(-.62,.77));
  // 波长接近一个屏幕像素时逐级滤去高频，避免相机移动时整片水面跳点。
  float a=dot(p.xy,wind),b=dot(p.xy,crosswind);
  float w=fwidth(a),s=fwidth(b);
  vec2 flow=wind*(.034*cos(a*1.79+tick*4.19)*(1.-smoothstep(.53,1.85,w))
                 +.022*cos(a*.91+tick*2.98)*(1.-smoothstep(.82,3.15,w)));
  flow+=crosswind*(.029*cos(b*3.42+tick*5.79)*(1.-smoothstep(.19,.97,s))
                 +.018*cos(b*.42+tick*2.03)*(1.-smoothstep(1.74,5.8,s)));
  flow+=(r.xy-.5)*.086+(wave.xy-.5)*.119;
  flow*=mix(1.,.38,smoothstep(79.,290.,dist));
  float footprint=length(fwidth(p.xy));
  vec3 normal=normalize(vec3(flow,1.));
  vec3 sampleLight=reflection(reflect(-V,normal),night,dusk,flow*.52,.42*exp(-abs(plane-p.z)*.071));
  // 水平反射线查询实际街区，波面越斜，高楼倒影越长。
  if(world==2||world==3){
   vec3 ray=reflect(-V,normal);
   float stride=2.4,prior=0.;
   for(int i=0;i<25&&ray.z>.003;i++){
    vec3 h=ray*stride;
    vec2 q=p.xy+h.xy;
    vec4 b=textureLod(quayside,(q+696.)/1536.,0.);
    if(h.z+1.6<255.*b.w){
     float hi=stride,lo=prior;
     for(int j=0;j<3;j++){
      float check=(lo+hi)*.5;
      vec4 o=textureLod(quayside,(p.xy+ray.xy*check+696.)/1536.,0.);
      if(ray.z*check+1.6<o.w*255.)hi=check;else lo=check;
     }
     h=ray*hi;q=p.xy+h.xy;
     vec2 panel=floor(vec2((q.x+q.y)*.29,h.z*.34));
     float lit=smoothstep(.36,.81,h21(panel));
     vec3 hue=world==3?vec3(1.,.418,.115):mix(warm,vec3(.46,.691,1.),h21(panel.yx));
     float shrink=smoothstep(.2,1.32,footprint+hi*.0033);
     hue=mix(hue,world==3?vec3(.99,.461,.19):vec3(.65,.731,.842),shrink);
     lit=mix(lit,.371,shrink);
     vec3 image=b.rgb*(.84-.64*dark)+hue*(.03+.57*dark)*lit;
     sampleLight=mix(sampleLight,image,.84-.17*shrink);break;
    }
    prior=stride;stride+=4.5+stride*.069;
   }
  }
  float glimmer=pow(cap(.69*wave.g+.61*r.r-.22),3.);
  float sparkling=spec(normal,H,165.)*visibility*sun*(.056+.763*r.r*r.r);
  surface*=.72+.35*wave.g;
  glow+=sampleLight*(.19+.41*f)+vec3(.92,.805,.61)*sparkling;
  glow+=hot*dark*.17*glimmer;
 }else if(mat==8||mat==15||mat==24||mat==28){
  float l=mat==15?1.11:mat==24?.24:mat==28?.71:.77;
  glow+=colour*(l+dark*.48);
  surface*=.48;
 }else if(mat==9||mat==10||mat==11){
  vec2 a=vec2(uv.x*.078,uv.y*.27);
  float caustics=caustic(p.xy+vec2(.1,.67)*p.z);
  float ripple=texture(noiseTex,a*.104).r;
  if(mat==9){
   if(dot(n,V)>0.){
    float panel=repeatLine(uv.x/5.,.015);
    float band=repeatLine(uv.x/29.,.038);
    float longitudinal=repeatLine(uv.y/4.,.018);
    surface=mix(vec3(.146,.265,.303),vec3(.61,.706,.721),band);
    surface*=1.-.46*cap(panel+longitudinal);
    glow+=hot*(.19*band+.53*repeatLine((uv.y+1.)/8.,.024))*(.72+.45*dark);
    glow+=env(R,night,dusk)*(.091+.18*f);
   }else{
   float up=cap(uv.z);
   vec3 abyss=mix(vec3(.012,.057,.133),vec3(.015,.47,.617),smoothstep(.1,.96,up));
   float beam=pow(cap(.43+.42*sin(a.x*2.4+uv.y*.067+tick*.15)+.2*ripple),4.);
   glow=abyss*(.62+.49*ripple)+vec3(.24,.745,.87)*(.12*beam+.15*caustics)*up;
   glow+=vec3(.29,.532,.6)*smoothstep(.73,.98,up)*(.16+.59*beam);
   surface=vec3(0);
   }
  }else{
   ambient=vec3(.26,.55,.72);
   direct=vec3(.19,.41,.48)*cap(.42+N.z);
   glow+=vec3(.027,.148,.214)*(.64+.78*caustics);
   glow+=colour*(.27+.46*caustics)*cap(.28+.84*N.z);
   if(mat==10){
    vec3 st=p*.126;
    vec4 bed=layer(st.xy+st.zz*vec2(.156,.816),vec2(0.,.5));
    float textureStrength=.39+.8*bed.a+.85*(bed.g-.5);
    glow*=mix(.36,.82,textureStrength);
    glow+=colour*.21*textureStrength;
    surface*=textureStrength;
   }
   if(mat==11){
    occ=1.;
    glow+=vec3(.17,.326,.48)*f*.65;
    glow*=.77;surface*=.79;
   }
  }
  seaFog=mat!=9||dot(n,V)<0.?1.:.08;
 }else if(mat==12||mat==16){
  vec2 uvw=vec2(p.x+p.y,p.z)*.245;
  vec3 g=texture(noiseTex,uvw).rgb;
  surface*=.856+.21*g.g+.1*tex.r-.12*repeatLine(p.z*.51,.012);
  if(mat==16)surface*=.83+.18*sin((p.x-p.y)*20.+g.g*2.);
 }else if(mat==13){
  vec2 t=p.xy*vec2(2.62,2.11);
  float rib=sin(t.x*6.283);
  surface*=.79+.13*rib+.11*tex.r-.19*repeatLine(t.y,.04);
  glow+=vec3(.56,.385,.16)*dark*cap(N.z)*.118;
 }else if(mat==14){
  float rib=.9+.07*cos(uv.x*6.283)-.22*repeatLine(uv.y*5.,.034);
  float self=.78+.22*cos(6.28*(uv.y-.5));
  glow+=colour*(.29+.78*dark)*rib*self+vec3(.46,.186,.037)*self*dark*dark;
  surface*=rib*.58;
 }else if(mat==30){
  float beam=pow(max(.001,cos(uv.x-.74*tick-.037*uv.z)),4.);
  float light=shine(uv.z);
  glow+=colour*(.04+light*(.74+.32*beam));
  surface*=.41;
 }else if(mat==33){
  surface=vec3(.678,.697,.694);glow=colour*(.229+.104*dark);
 }else if(mat==27){
  float ring=repeatLine(uv.y*7.,.062),mark=repeatLine(uv.x*3.81972,.16);
  glow+=colour*(.12+.2*dark)+hot*ring*mark*.67;
  glow+=warm*repeatLine(uv.y*3.+.23,.014)*.48;
 }else {
  float shine=spec(N,H,61.)*sun*visibility;
  glow+=vec3(.944,.817,.599)*shine*.37;
  glow+=env(R,night,dusk)*f*.13;
  if(mat==19)glow+=vec3(.42,.235,.047)*(shine+.14*dark);
  surface*=.92+.15*tex.r;
 }
 vec3 c=(surface*(ambient+direct)+glow)*occ;
 if(night>.0&&world==3)c+=vec3(.027,.012,.003)*exp(-max(0.,p.z-12.)*.12)*cap(1.-dist/160.);
 if(night>.0&&mat==3)c+=vec3(.031,.027,.058)*(.39+.61*cap(N.z));
 if(mat==3&&world==3){
  float slope=.74+.26*cap(N.z);
  c*=slope;
 }
 vec3 mist=mix(vec3(.782,.841,.881),vec3(.926,.595,.409),dusk);
 mist=mix(mist,vec3(.602,.671,.74),cloud);
 mist=mix(mist,world==3?vec3(.181,.101,.171):vec3(.104,.148,.251),night);
 if(seaFog>.01){
  mist=mix(mist,vec3(.034,.233,.364),seaFog);
  haze=mix(haze,.0064,seaFog);
 }
 float vapour=1.-exp(-haze*max(0.,dist-15.)*mix(1.,.12,overlook));
 c=mix(c,mist,vapour);
 frag=vec4(c,1.);
})gl";
