const char*vsSrc=R"gl(#version 400 compatibility
out vec3 p,n,localVertex;
out vec4 tint;
out float cavity;
out vec4 wallUV;
uniform int terrain,carShell;
out vec2 carShade20;
uniform float words23;uniform vec3 face24;
uniform int italia30,pilot32;
uniform float popAngle101;
uniform vec3 wheel32,shaft32,instrument32,instrumentAlt32,angles32;
vec3 axle32(vec3 v,vec3 axis,float angle){
 float c=cos(angle);
 return v*c+cross(axis,v)*sin(angle)+axis*dot(axis,v)*(1.-c);
}
void main(){
 wallUV=gl_MultiTexCoord0;
 localVertex=gl_Vertex.xyz;
 if(dot(face24,face24)>0.00001&&localVertex.z>.60&&localVertex.z<.87){
  float mask=smoothstep(.074,.093,localVertex.x)*(1.-smoothstep(.009,.019,abs(localVertex.z-.754)))*(1.-smoothstep(.012,.021,abs(abs(localVertex.y)-.037)));
  localVertex.z+=mask*face24.x*(.753-localVertex.z);
  localVertex.y+=mask*.0012*face24.y;
  localVertex.z+=.0017*face24.z*sin(words23*6.28)*(1.-smoothstep(.005,.025,abs(localVertex.z-.778)));
 }
 if(words23>0.)localVertex.z-=words23*.013*(1.-smoothstep(.662,.678,localVertex.z))*(1.-smoothstep(.011,.039,abs(localVertex.y)))*smoothstep(.078,.115,localVertex.x);
 vec3 changedNormal=gl_Normal;tint=gl_Color;
 if((italia30==1||italia30==2)&&shaft32.y<-.5){
  int tag=int(gl_Color.a*255.+.5);
  if(tag>=80){
   vec3 hinge=vec3(0.,1.537,.688),axis=vec3(1.,0.,0.);
   localVertex=hinge+axle32(localVertex-hinge,axis,popAngle101);
   changedNormal=axle32(changedNormal,axis,popAngle101);
   if(tag!=81&&popAngle101<.001)localVertex.z-=.105;
   tint.a=float(tag-80)/255.;
  }else if(tag>=40||tag==29||tag==30||pilot32==1){
   bool dial=tag==29||tag==30;
   vec3 pivot=dial?(tag==29?instrument32:instrumentAlt32):wheel32;
   vec3 axis=normalize(dial?vec3(0,-1,.185):shaft32);
   float turn=dial?(tag==29?angles32.x:angles32.y):angles32.z;
   if(pilot32==1)turn*=1.-smoothstep(.202,.375,length(localVertex-wheel32));
   else if(tag>=40)tint.a=float(tag-40)/255.;
   localVertex=pivot+axle32(localVertex-pivot,axis,turn);
   changedNormal=axle32(changedNormal,axis,turn);
  }
 }
 p=vec3(gl_ModelViewMatrix*vec4(localVertex,1));
 n=gl_NormalMatrix*changedNormal;
 cavity=terrain==1?clamp(gl_MultiTexCoord0.x/18432.,0.,1.):0.;
 carShade20=vec2(0.);
 if(carShell==1){
  vec3 light=transpose(gl_NormalMatrix)*vec3(1.29,-.94,1.);
  float theta=mod(atan(light.y,light.x)*2.546479089,16.);
  int index=int(floor(theta)),mask=int(wallUV.y);
  float u=float((mask>>index)&1),v=float((mask>>((index+1)%16))&1);
  carShade20=vec2(clamp(wallUV.x/24000.,0.,1.),mix(u,v,smoothstep(0.,1.,fract(theta))));
 }
 gl_Position=gl_ProjectionMatrix*vec4(p,1.);
})gl";
const char*fsSrc=R"gl(#version 400 compatibility
uniform sampler2D sky,sun,top,grain,loam,surface,normals,trees,pool;
uniform vec3 screen;
uniform int climate,hourId,cloudId,seasonId,renewed,festival23;
uniform float cargo23;
bool wetSky(){return cloudId==2||cloudId==5;}
float foggy(){return cloudId==3?.016:cloudId==4?.0048:cloudId==5?.006:cloudId==2?.0034:hourId==0?.002:cloudId==1?.0012:.00069;}
uniform vec3 lamps[24];
uniform sampler2D frameImage,signage;
in vec4 wallUV;
uniform vec3 showGlow,flameLight;
uniform float rush,filmTime;
vec3 airborne(vec3 rgb,float elevation){
 if(climate==3)return mix(vec3(.18,.12,.315),vec3(.021,.039,.116),smoothstep(-.08,.32,elevation))*(.59+.63*rgb);
 if(climate==1){
  float gray=dot(rgb,vec3(.3,.59,.11));
  return mix(vec3(.61,.677,.717),vec3(.24,.32,.406),smoothstep(.01,.83,elevation))*(.38+.72*gray);
 }
 if(hourId==0)return mix(vec3(.85,.48,.47),vec3(.083,.147,.346),smoothstep(-.03,.25,elevation))*(.60+.6*rgb);
 if(hourId==1)return mix(vec3(1.,.666,.392),vec3(.262,.588,.843),smoothstep(.01,.31,elevation))*(.51+.93*rgb);
 if(hourId==3)return rgb*vec3(1.14,.931,.827)+vec3(.086,.044,.013);
 if(climate==2){
  vec3 grad=mix(vec3(1.,.468,.224),vec3(.36,.294,.525),smoothstep(-.05,.095,elevation));
  grad=mix(grad,vec3(.038,.105,.265),smoothstep(.04,.55,elevation));
  return grad*(.36+.91*rgb);
 }
 return rgb;
}
vec3 mist(){
 if(climate!=3){
  if(cloudId==4)return vec3(.825,.865,.915);
  if(cloudId==3)return vec3(.674,.737,.786);
  if(hourId==0)return vec3(.56,.436,.572);
  if(hourId==1||hourId==3)return vec3(.95,.72,.54);
 }
 return climate==3?vec3(.103,.105,.224):climate==2?vec3(.54,.382,.436):climate==1?vec3(.543,.644,.707):vec3(.84,.865,.88);}
vec3 controlColor(vec3 c){
 if(climate==3)return c*vec3(.245,.32,.54)+vec3(.009,.017,.047);
 if(climate==1)c=(c*.72+dot(c,vec3(.07,.145,.045)))*vec3(.81,.933,1.03);
 if(hourId==0)return c*vec3(.49,.55,.826)+vec3(.03,.026,.065);
 if(hourId==1)c=c*vec3(1.024,.856,.763)+vec3(.053,.019,.03);
 if(hourId==3)c=c*vec3(1.057,.889,.72)+vec3(.042,.017,.0);
 if(cloudId==1)c=mix(c,vec3(dot(c,vec3(.3,.5,.2))),.14)*vec3(.91,.969,1.);
 if(cloudId==5)c*=vec3(.71,.786,.826);
 if(climate==2)c=c*vec3(.49,.533,.724)+vec3(.012,.022,.051);
 return c;
}
uniform int railway,prototype21,windowPass,fieldRun;
uniform vec3 blobs[12],zone,footprint[6];
bool dayCampus(){return railway==0 && hourId>=1 && hourId<=3 && climate!=3;}

uniform float aquarium;
uniform int count;
vec3 env(vec3 d);
uniform samplerCubeArray probes;
vec3 sampleRoad(vec3 r,float lod){
 if(fieldRun>0)return env(r)*(.66+.31*smoothstep(.02,.3,r.z));
 if(railway!=0)return mix(vec3(.13,.19,.31),vec3(.025,.036,.09),smoothstep(.02,.32,abs(r.z)))+vec3(.21,.15,.07)*pow(max(0.,sin(r.x*19.+r.y*12.)),10.);
 vec3 a=textureLod(probes,vec4(r,zone.x),lod).rgb;
 vec3 b=textureLod(probes,vec4(r,zone.y),lod).rgb;
 return mix(a,b,zone.z);
}
uniform float level;
uniform int mirrored;
in float cavity;
in vec2 carShade20;
uniform vec3 eye,coat;
uniform float brake,ghostAlpha;
uniform int mode;
uniform float haze;
uniform int rescueMode;
in vec3 p,n,localVertex;
uniform int trophyPaint;
in vec4 tint;
out vec4 frag;
const vec3 light=normalize(vec3(1.29,-.94,1));
vec3 clouds(vec3 inputColor,vec3 d){
 if(cloudId==0)return inputColor;
 vec2 coord=d.xy/(.15+abs(d.z))*.09;
 float layer=texture(grain,coord).g*.61+texture(grain,coord*2.65).g*.26+texture(grain,coord*5.6).g*.13;
 float gray=dot(inputColor,vec3(.299,.587,.114));
 vec3 cloud=climate==3?vec3(.126,.144,.254):mix(mist(),vec3(gray)*vec3(.87,.954,1.04),.29);
 if(cloudId==5)cloud*=.57;
 if(cloudId==1)cloud=mix(cloud,vec3(.95,.954,.982),climate==3?.06:.56);
 float alpha=cloudId==1?smoothstep(.31,.63,layer)*.97:cloudId==3?.99:cloudId==4?.88:.86;
 return mix(inputColor,cloud*(cloudId==3?1.:.65+.66*layer),alpha);
}
vec3 env(vec3 d){
 // 经度越过负 X 时只差几个像素，隐式导数却会跨过一整张全景图，进而错误地选中最小 mip。
 vec2 spherical=vec2(.36+atan(d.y,d.x)*.15915494309,.5+asin(clamp(d.z,-1.,1.))*.31830988618);
 vec2 gx=dFdx(spherical),gy=dFdy(spherical);
 gx.x-=round(gx.x);gy.x-=round(gy.x);
 vec3 c=textureGrad(sky,spherical,gx,gy).rgb;
 if(climate==3){
  vec3 l=normalize(vec3(-.22,-1.,.244));
  float theta=length(d-l);
  vec3 sky=airborne(c,d.z);
  vec2 star=d.xy/max(d.z+.22,.04)*310.;
  vec2 cell=floor(star);
  float u=fract(sin(dot(cell,vec2(32.73,41.362)))*4519.42);
  float strength=smoothstep(.12,.43,d.z)*smoothstep(.995,1.,u)*(1.-smoothstep(.035,.36,length(fract(star)-.5)));
  sky+=vec3(.37,.57,.9)*exp(-theta*8.)*.45+vec3(.72,.93,1.)*(1.-smoothstep(.021,.024,theta));
  sky+=strength*vec3(.42,.58,.72);
  return clouds(sky,d);
 }
 float s=max(0.,dot(light,d));
 c=c*vec3(.82,.913,.993)+vec3(.38,.23,.128)*pow(s,9.)+vec3(1,.75,.43)*pow(s,270.);
 vec3 skyCol=airborne(mix(vec3(.925,.881,.8),c,smoothstep(-.055,.2,d.z)),d.z);
 if(hourId==1||hourId==3||hourId==4){
  vec3 dir=normalize(vec3(hourId==1?.43:-.37,hourId==1?-1.:1.,hourId==3?.27:.092));
  float dist=length(dir-d);
  skyCol+=vec3(1.,.54,.215)*(.62*exp(-dist*8.)+1.35*(1.-smoothstep(.026,.031,dist)));
 }
 return clouds(skyCol,d);
}
float shadowTap(vec3 q,float bias){
 vec2 uv=(q.xy-vec2(64,0)+vec2(-1.29,.94)*q.z)/768.+.5;
 if(any(greaterThan(abs(uv-.5),vec2(.499))))return 1.;
 vec4 d=textureGather(sun,uv,0)*127.998-16.;
 vec2 b=fract(uv*8192.-.5);vec4 v=smoothstep(vec4(-.08),vec4(.1),q.z+bias-d);
 return mix(mix(v.w,v.z,b.x),mix(v.x,v.y,b.x),b.y);
}
)gl"
#ifdef CHIJING_RETAIL
R"gl(
#define INTERIOR32 1
uniform sampler2D rearImage32,navImage32;
uniform vec3 navCenter32,navGhost32;
uniform bool cockpit32;
uniform sampler2DShadow venueDepth;
uniform bool coast33;
float projShadow(vec3 p,float bias){
 if(!coast33){
  float t=.088;
  return .36*shadowTap(p,bias)+.16*(shadowTap(p+vec3(t,.03,0),bias)+shadowTap(p-vec3(t,.03,0),bias)+shadowTap(p+vec3(.03,-t,0),bias)+shadowTap(p-vec3(.03,-t,0),bias));
 }
 vec3 axis=normalize(vec3(.94,1.29,0));
 vec3 v=cross(light,axis);
 vec3 q=p-vec3(73.,-21.,6.);
 vec3 m=vec3(dot(axis,q)/625.,dot(v,q)/529.,dot(-light,q)/1038.)*.5+.5;
 if(any(greaterThan(abs(m-.5),vec3(.499))))return 1.;
 m.z-=.00005+.000025*clamp(bias*15.,0.,1.);
 vec2 delta=vec2(.72,.24)/4096.;
 return .25*(texture(venueDepth,m+vec3(delta,0))+texture(venueDepth,m-vec3(delta,0))+
             texture(venueDepth,m+vec3(-delta.y,delta.x,0))+texture(venueDepth,m+vec3(delta.y,-delta.x,0)));
}
)gl"
#else
R"gl(
float projShadow(vec3 p,float bias){
 float t=.088;
 return .36*shadowTap(p,bias)+.16*(shadowTap(p+vec3(t,.03,0),bias)+shadowTap(p-vec3(t,.03,0),bias)+shadowTap(p+vec3(.03,-t,0),bias)+shadowTap(p-vec3(.03,-t,0),bias));
}
)gl"
#endif
R"gl(
float ambient(vec3 q){
 vec2 uv=(q.xy-vec2(64,0))/768.+.5;
 if(any(greaterThan(abs(uv-.5),vec2(.495))))return 1.;
 vec4 diff=textureGather(top,uv)*127.998-16.-q.z;
 return 1.-dot(smoothstep(vec4(.18),vec4(2.),diff),vec4(.064));
}
// 河面缓流与冲击波各自按游戏时间平移，避免把一张水纹沿路线拉长。
float floodNoise(vec2 pt){
 vec2 k=floor(pt),f=fract(pt);
 f=f*f*(3.-2.*f);
 vec4 x=vec4(k.x,k.x+1.,k.x,k.x+1.),y=vec4(k.y,k.y,k.y+1.,k.y+1.);
 vec4 a=fract(x*.1031),b=fract(y*.11369),c=fract(x*.13787);
 vec4 t=a*(b+33.33)+b*(c+33.33)+c*(a+33.33);
 vec4 h=fract((a+b+t*2.)*(c+t));
 return mix(mix(h.x,h.y,f.x),mix(h.z,h.w,f.x),f.y);
}
// 区分整车漆色与影车。保留原车明暗，轮廓在亮天和暗隧道中都可识别。
vec4 ghostSurface(vec3 c,float cosine){
 float edge=pow(1.-clamp(abs(cosine),0.,1.),2.);
 vec3 dye=mix(c,vec3(.012,.76,1.),.56);
 return vec4(mix(dye,vec3(.43,1.,1.),.72*edge),ghostAlpha*(.95+.33*edge));
}
)gl"
#include "tire_contact.h"
#include "works_uv.h"
#include "lacquer30.h"
#include "detail_shader.h"
R"gl(
void main(){
 if(mode==42){frag=trackDetail();return;}
 // 实体屏幕和沥青漫反射共用触发相位。远处按像素覆盖率平滑降采样点阵。
 if(mode==33){
  // 文字边缘使用多级纹理过滤。近处可分辨灯珠，远处合成连续笔画。
  vec2 q=wallUV.xy;
  float a=texture(signage,q).a;
  vec2 cell=q*vec2(477.,588.);
  float far=smoothstep(.29,1.21,length(fwidth(cell)));
  float bead=1.-smoothstep(.32,.53,length(fract(cell)-.5));
  float v=mix(.52+.48*bead,1.,far);
  a=mix(a,smoothstep(.14,.75,a),far*.77);
  frag=vec4(tint.rgb*v,a*tint.a);return;
 }
 if(mode==31||mode==32){
  vec2 st=wallUV.xy;
  float u=st.x,v=st.y,front=wallUV.z;
  float sweep=smoothstep(0.,.036,front);
  float charge=sweep*(1.-smoothstep(.25,.92,front));
  vec3 neon=tint.rgb;
  vec3 contrast=mix(vec3(.34,.7,1.),vec3(1.,.71,.31),step(.54,neon.r));
  float head=exp(-abs(front-.045)*22.)*sweep;
  if(mode==32){
   float grainVal=texture(grain,p.xy*.23).r;
   float scatter=pow(max(v,0.),2.3)*(.32+.69*grainVal);
   vec3 bounce=(neon*.122+vec3(.062)*head)*charge*scatter;
   frag=vec4(bounce*(climate==3||p.z<0.?1.:.6),1);return;
  }
  vec2 cells=vec2(572.,78.);
  vec2 local=st*cells;
  vec2 dots=fract(local)-.5;
  float aa=smoothstep(.22,1.02,length(fwidth(local)));
  float leds=mix(1.-smoothstep(.30,.49,length(dots)),.83,aa);
  float t=max(0.,front);
  int style=int(abs(wallUV.w)+.01);
  float line=abs(v-.5);
  vec3 mark=texture(signage,vec2(.002+.996*u,(float(style)+.01+.98*(1.-v))/8.)).rgb;
  vec3 dual=neon.g>.56?vec3(1.,.25,.48):vec3(.1,.86,1.);
  vec3 fill=neon*mark.r*.85+mix(dual,contrast,.24)*mark.g*.86+mix(neon,vec3(.97),.68)*mark.b;
  float pulse=.67+.33*cos(13.*u-11.*t);
  fill+=neon*(.15*step(.447,line)+mark.r*.09*pulse)+head*vec3(.18,.23,.26);
  vec3 off=vec3(.016,.028,.043)+neon*.037*step(.464,line);
  if(dayCampus()&&p.z>-.4){
   // 休眠的屏幕保留夹层玻璃和金属边框的反射，充电动画仍由车辆点亮。
   vec3 rayPanel=normalize(p-eye),wallN=normalize(cross(dFdx(p),dFdy(p)));
   vec3 incident=reflect(rayPanel,wallN);
   float fogEdge=pow(max(0.,1.-abs(dot(wallN,rayPanel))),2.);
   float bevel=1.-smoothstep(.012,.039,min(min(v,1.-v),min(fract(u*4.),1.-fract(u*4.))));
   vec3 glass=vec3(.035,.062,.085)+(.085+.26*fogEdge)*env(normalize(incident+vec3(0.,0.,.16)))*(.57+.39*v);
   glass*=.88+.12*smoothstep(.12,.93,cos(19.*incident.x+7.*incident.y));
   glass+=vec3(.12,.165,.19)*exp(-abs(v-.88)*25.);
   off=mix(glass,mix(vec3(.065,.085,.107),vec3(.49,.54,.58),smoothstep(.84,1.,v)),bevel);
   vec2 bolt=vec2(abs(fract(4.*u)-.5)-.461,abs(v-.5)-.42);
   float stud=1.-smoothstep(.008,.019+fwidth(u)*.4,length(bolt*vec2(1.68,1.)));
   off=mix(off,vec3(.44,.51,.58),stud);
   off+=vec3(.12,.155,.17)*smoothstep(.952,.991,v);
   float seams=abs(fract(v*4.)-.5);
   off*=.91+.09*smoothstep(.009,.06,.5-seams);
   off+=vec3(.018,.022,.028)*(leds-.43);
   off+=vec3(.024,.032,.04)*step(.62,fract(9.*u+abs(v-.5)*.86))*(1.-smoothstep(.22,.34,line));
   off*=1.-.59*charge;
  }
  vec3 luminous=off+(.145+.855*charge)*min(fill,vec3(.87))*(.16+.84*leds);
  luminous+=neon*.08*exp(-140.*abs(line-.455))*charge;
  float edge=min(min(u,1.-u)*5.,min(v,1.-v));
  luminous=mix(vec3(.027,.046,.077),luminous,smoothstep(.006,.024,edge));
  float distanceFade=smoothstep(96.,176.,length(p-eye));
  frag=vec4(mix(luminous,mist(),distanceFade*.61),1);return;
 }
 if(mode==30){
  vec2 uv=gl_FragCoord.xy/screen.xy;
  vec2 from=uv-vec2(.5,.56);
  float r=length(from);
  vec3 raw=textureLod(frameImage,uv,0.).rgb;
  vec3 low=textureLod(frameImage,uv,2.2).rgb;
  vec3 wide=textureLod(frameImage,uv,5.).rgb;
  vec3 col=raw+.089*(raw-low);
  float v=rush*smoothstep(.14,.64,r);
  if(v>.01){
   vec3 blur=vec3(0.);
   for(int j=1;j<=5;j++)blur+=textureLod(frameImage,uv-from*(float(j)*.0068*v),0.).rgb;
   col=mix(col,blur*.2,v*.72);
  }
  float k=climate==2?.93:.32;
  col+=k*(max(low-.737,0.)*.49+max(wide-.59,0.)*.47);
  if(climate==3){
   vec3 g=textureLod(frameImage,uv,3.55).rgb;
   col+=(.43*max(low-.35,0.)+.38*max(g-.285,0.)+.35*max(wide-.245,0.))*(1.-.68*raw);
   col+=.067*max(textureLod(frameImage,uv+vec2(.006,0),2.5).rgb-.55,0.);
  }
  if(dayCampus()){
   float y=dot(col,vec3(.24,.64,.12));
   float dark=1.-smoothstep(.04,.44,y);
   col+=vec3(.009,.016,.023)*dark;
   col=vec3(.39)+(col-.39)*1.046;
   col+=max(wide-.52,0.)*vec3(.091,.067,.042);
   col=mix(vec3(dot(col,vec3(.262,.622,.116))),col,1.071);
  }
  if(fieldRun>0){
   float luma=dot(col,vec3(.2126,.7152,.0722));
   col+=vec3(.009,.019,.028)*(1.-smoothstep(.078,.48,luma));
   col*=mix(vec3(.94,1.026,1.033),vec3(1.026,.996,.931),smoothstep(.16,.7,luma));
   col=mix(vec3(luma),col, .94);
   col=col*(1.085-.046*col)-.018;
   col+=max(wide-.59,0.)*.123;
   col*=1.-.122*smoothstep(.2,.77,r);
  }
  col*=1.-.27*smoothstep(.29,.79,r);
  frag=vec4(col,1.);return;
 }
 vec3 ray=p-eye;float dst=length(ray);ray/=max(dst,.0001);
 if(italia30!=0){frag=surface30(ray,dst);return;}
 if(mode==9){
  if(aquarium>0.){frag=vec4(.006,.027,.042,1.);return;}
  vec3 skyColor=env(ray);
  if(renewed==1&&climate==3&&abs(ray.y)>.01){
   float t=(11.78-eye.y)/ray.y;
   vec3 at=eye+ray*t;
   if(t>0.)skyColor+=vec3(.33,.019,.015)*exp(-.005*at.x*at.x-.043*(at.z-28.)*(at.z-28.));
  }
  if(fieldRun==1&&ray.z<.6){
    float angle=atan(ray.y,ray.x);
    for(int band=0;band<3;band++){
     float b=float(band);
     vec2 uv=normalize(ray.xy+vec2(.00001,.0))*vec2(.54,.61)+.006*eye.xy/(36.-b*8.)+b*.173;
     float ridges=.5*texture(grain,uv*.41).g+.26*texture(grain,uv*1.85).g+.13*texture(grain,uv*4.1).g+.07*texture(grain,uv*13.).g;
     float y=.175-.047*b+.082*cos(angle*4.+b*1.64)+.186*(ridges-.41)-eye.z/(1100.-b*231.);
     float face=texture(loam,uv*3.+ray.z*vec2(.38,1.71)).b;
     vec3 cliff=mix(vec3(.39,.421,.436),vec3(.135,.192,.213),b*.49);
     cliff*=.69+.19*face+.27*texture(grain,uv*1.1+ray.z*.333).g;
     cliff+=vec3(.19,.179,.145)*smoothstep(.144,.254,ray.z+.04*face)*smoothstep(.29,.63,face);
     skyColor=mix(skyColor,cliff,(1.-smoothstep(y-.001,y+.004,ray.z))*(.57+.17*b));
    }
    skyColor=mix(skyColor,skyColor*vec3(.73,.84,.97)+vec3(.026,.026,.031),.57);
   }
   if(rescueMode!=0)skyColor=mix(vec3(.337,.432,.546),skyColor/(.76+.72*skyColor),.59);
  frag=vec4(skyColor,1);return;
 }
 if(mirrored==1&&p.z<level+.075)discard;
 int mat=mode>0?mode:int(tint.a*255.+.5);
 if(mat==86||mat==87){
  vec3 N=normalize(n);if(dot(N,ray)>0.)N=-N;
  vec3 v=localVertex;
  vec2 uv=v.xy+v.zz*vec2(.371,.872);
  float m=texture(grain,uv*1.65).r-.5;
  vec3 key=normalize(vec3(.34,-.57,.72));
  float shade=clamp((dot(N,key)+.41)/1.41,.0,1.);
  float rim=pow(max(0.,1.+dot(N,ray)),3.);
  vec3 c=tint.rgb;
  if(mat==86){
   float warm=clamp(.5-.5*dot(key,N),0.,1.);
   vec2 pore=vec2(v.y+.374*v.x,v.z+.092*v.x);
   float scatter=floodNoise(pore*88.);
   float skin_detail=floodNoise(pore*273.);
   float crease=exp(-pow(abs((v.z-.782+.002*sin(84.*v.y))/.0014),2.))*smoothstep(.087,.11,v.x);
   float socket=exp(-dot(vec2(abs(v.y)-.036,v.z-.756)*vec2(52,82),vec2(abs(v.y)-.036,v.z-.756)*vec2(52,82)));
   float temple=exp(-abs(v.z-.749)*28.)*smoothstep(.052,.091,abs(v.y));
   c*=vec3(.918,.955,.976)*(.93+.073*scatter+.053*skin_detail-.121*socket-.135*temple-.09*crease);
   c+=vec3(.035,.0,.002)*max(0.,scatter-.45);

   float under=1.-.37*(1.-smoothstep(.591,.70,v.z));
   c*=under*(vec3(.53,.551,.612)+vec3(.68,.572,.424)*shade);
   c+=vec3(.074,.019,.012)*warm*c.r+vec3(.058,.067,.089)*rim;
   c+=vec3(.046,.045,.036)*pow(max(dot(reflect(ray,N),key),0.),28.);
   c*=1.+.053*m;
  }else{
   float weave=texture(grain,uv*.084).g;
   c*=.91+.19*weave+.21*m;
   c*=vec3(.44,.49,.53)+shade*vec3(.77,.69,.53);
   c+=vec3(.102,.093,.065)*rim;
  }
  if(p.z>2800.)c*=vec3(.684,.772,.839)+vec3(.328,.285,.206)*max(0.,dot(N,normalize(vec3(.687,.50,.54))));
  if(climate==3)c*=vec3(.49,.59,.76);
  frag=vec4(mix(c,mist(),1.-exp(-.0024*dst)),1);return;
 }
 if(mat==83){
  // 在一组不同海拔的云层上累积光学厚度，噪声在世界空间漂移。
  vec2 slide=vec2(filmTime*3.7,-filmTime*.6);
  vec2 xy=p.xy+slide;
  vec2 a=xy*.00037+vec2(.00013,-.00021)*p.z;
  float u=texture(grain,a).g;
  float v=texture(grain,a*2.88).g;
  float w=texture(grain,a*7.6).g;
  float b=texture(grain,a*24.).g;
  float f=.55*u+.22*v+.16*w+.07*b;
  float cap=smoothstep(850.,1580.,p.z)*(1.-smoothstep(2540.,3440.,p.z));
  float density=cap*smoothstep(.305,.634,f)*.84;
  float norm=smoothstep(975.,3180.,p.z+330.*v+690.*(f-.5));
  vec3 col=mix(vec3(.336,.398,.447),vec3(.96,.95,.896),norm);
  col+=vec3(.38,.35,.29)*(f-.46)+vec3(.12,.1,.07)*pow(max(0.,dot(ray,light)),5.);
  float rift=smoothstep(.51,.77,texture(grain,xy*.000139).g);
  float light22=texture(grain,a+vec2(.028,-.031)).g;
  float streak=texture(grain,a*1.42+.004*vec2(1.,-1.)).g;
   col*=vec3(.768,.843,.921)*(.69+.74*(f-light22)+.29*w+.189*b);
   col+=vec3(.266,.241,.19)*smoothstep(.26,.64,streak)*max(0.,norm-.42);
   col=mix(col,vec3(.213,.291,.378),.42*(1.-smoothstep(.29,.64,f)));
   density*=.85+.26*streak;
  density*=1.-.93*rift;
  col=mix(col,vec3(.38,.467,.53),smoothstep(3300.,9800.,dst));
  frag=vec4(col,density*smoothstep(2.,74.,dst));return;
 }
 if(mat>=78&&mat<=80){
  vec3 norm=normalize(n);if(dot(ray,norm)>0.)norm=-norm;
  vec2 uv=p.xy+p.z*vec2(.25,.52);
  float m0=texture(grain,uv*.00047).g,m1=texture(grain,uv*.0031).g,m2=texture(grain,uv*.019).g;
  vec4 grit=texture(loam,uv*.083);
  vec3 rock=tint.rgb;
  if(mat==78){
   float cliff=smoothstep(.23,.73,1.-norm.z+.28*(m2-.5));
   float snow=smoothstep(265.,367.,p.z+(m0-.5)*107.+m1*89.)*smoothstep(.43,.96,norm.z);
   rock=mix(rock,vec3(.281,.257,.228),cliff);
   rock*=.31+.43*m0+.39*m1+.38*m2+.19*grit.b;
   if(rescueMode!=0)snow*=smoothstep(1880.,2600.,p.z);
   rock=mix(rock,vec3(.82,.873,.91),snow);
   norm=normalize(norm+vec3(grit.rg-.5,0)*.45);
  }
  if(mat==80){
   vec2 cell=vec2((abs(norm.x)>.5?p.y:p.x)*.351,p.z*.315);
   float win=step(.186,fract(cell.x))*step(.36,fract(cell.y))*step(fract(cell.x),.82)*step(fract(cell.y),.84);
   float lamp=fract(sin(dot(floor(cell),vec2(7.33,16.72)))*357.35);
   rock=mix(rock,mix(vec3(.144,.219,.251),vec3(.82,.594,.242),step(.68,lamp)*float(climate==3)),win);
  }
  vec3 key=vec3(.75,.64,.41)*max(0.,dot(norm,light)),fill=vec3(.37,.405,.46)*(.73+.31*norm.z);
  vec3 c=rock*(key+fill)*(.86+.27*m1);
  if(climate==3)c*=vec3(.31,.43,.76);
  float d=1.-exp(-dst*(rescueMode!=0?.000176:cloudId==5?.00269:.00121));
  frag=vec4(mix(c,mist(),d),1.);return;
 }
 if(mat==85){
   // 世界坐标上的枝叶纹理和不规则轮廓共用三面采样，不随相机游动
   vec3 N=normalize(n+vec3(.00001,.00001,.00001));if(dot(N,ray)>0.)N=-N;
   vec2 uv=p.xy*.297+p.zz*vec2(.24,.317);
   float g=texture(grain,uv*.051).g;
   float cell=texture(grain,uv*.32+g*.024).r;
   vec2 q=p.xy*.673+p.zz*vec2(.612,.547);
   float shadow=floodNoise(q*1.43);
   float fleck=floodNoise(q*9.+shadow*1.18);
   float hole=floodNoise(q*17.5+fleck);
   if((.33*fleck+.46*shadow+.21*hole)<mix(.434,.32,smoothstep(28.,141.,dst)))discard;
   float veil=texture(grain,uv*.154).g;
   if((.49*veil+.51*cell)<.424-.107*smoothstep(34.,92.,dst))discard;
   float high=smoothstep(.4,8.,localVertex.z);
   vec3 c=tint.rgb*(.34+1.31*g+.63*(veil-.48)+.53*(cell-.43));
   c*=vec3(.51,.61,.69)*(.53+.63*high)+vec3(.87,.74,.42)*(.28+.72*high)*max(.0,dot(light,N));
   c*=vec3(.79,.846,.834)*(.54+.5*fleck+.34*shadow+.126*hole);
   c+=vec3(.21,.19,.066)*pow(max(0.,dot(ray,light)),3.)*smoothstep(.44,.79,veil);
   if(climate==3)c*=vec3(.24,.31,.56);
   float fog=1.-exp(-dst*(fieldRun==3?.0058:.0037));
   frag=vec4(mix(c,mist(),fog),1);return;
  }
  if(mat==84){
   float d=tint.r*255.+tint.g,x=tint.b*22.-11.;
   vec2 q=vec2(x,2.*d+filmTime*3.6);
   float bend=floodNoise(q*vec2(.31,.226))-.5;
   q+=vec2(.76*bend+.24*sin(.64*q.y),.81*bend);
   float curl=floodNoise(q*vec2(1.56,.96)+filmTime*.28);
   float folds=floodNoise(q*vec2(.74,1.65)+.44*curl);
   float chop=floodNoise(q*vec2(4.7,4.14)+curl*1.4);
   float deep=.5+bend*.63+.29*(folds-.5)+.22*(curl-.5);
   vec2 flow=texture(loam,q*.13+.27*folds).rg-.5;
   vec3 N=normalize(vec3(flow*.54+vec2(curl+chop-1.,folds+chop-1.)*.28,1.));
   vec3 R=reflect(ray,N);
   float white=.48*folds+.33*curl+.19*chop+.17*bend;
   float froth=smoothstep(.701,.88,white+.135*smoothstep(4.,9.,abs(x)));
   float fr=pow(1.-abs(dot(ray,N)),3.);
   vec3 c=mix(vec3(.194,.093,.046),vec3(.567,.338,.158),deep);
   c=mix(c,env(R),.11+.46*fr);
   c+=vec3(.71,.66,.52)*pow(max(dot(R,light),0.),87.);
   if(count>0){
     vec2 v=p.xy-blobs[0].xy,fwd=normalize(blobs[1].xy);
     float a=dot(v,fwd),b=abs(dot(v,vec2(-fwd.y,fwd.x)));
     float tail=clamp(1.83-a,0.,16.);
     float arc=b-(1.03+.205*tail+(.13+.038*tail)*(curl-.5));
     float wave=exp(-arc*arc*11./(1.+.62*tail)-tail*.131)*smoothstep(-.4,.47,2.13-a);
     float bow=length(vec2(a-1.52,b*.8))-.98;
     wave+=exp(-17.*bow*bow)*smoothstep(1.65,2.07,a);
     froth+=min(1.,wave)*(.43+.67*chop+.44*folds);
     c*=1.-.62*exp(-.166*a*a-.81*b*b);
   }
   c=mix(c,vec3(.93,.824,.668),clamp(froth*.88,0.,.93));
   if(climate==3)c*=vec3(.38,.47,.63);
   frag=vec4(mix(c,mist(),1.-exp(-.0041*dst)),1.);return;
  }
  if(mat==77){
  vec2 stream=p.xy*vec2(.007,.026);
  float channel=texture(grain,p.xy*.002).g;
  vec2 n1=texture(loam,stream*.53+vec2(filmTime*.021,0)).rg-.5;
  vec2 n2=texture(loam,stream*.23-vec2(.002,filmTime*.019)).rg-.5;
  vec3 wn=normalize(vec3(n1*.17+n2*.24,1));
  vec3 R=reflect(ray,wn);
  float fr=pow(1.-abs(dot(wn,ray)),2.9);
  vec3 w=mix(vec3(.042,.163,.167),vec3(.13,.274,.266),channel);
  vec3 c=mix(w,env(R),.21+.39*fr);
   if(fieldRun==1){
    float sand=floodNoise(p.xy*.26+vec2(-filmTime*.26,0));
    float churn=floodNoise(p.xy*1.71+sand);
    float shoal=smoothstep(729.,810.,p.x)*(1.-smoothstep(852.,892.,p.x));
    vec3 bank=mix(vec3(.102,.155,.178),vec3(.216,.148,.085)*(.65+.59*sand),shoal);
    c=mix(bank,min(vec3(.69,.71,.77),env(R)),.18+.48*fr);
    c+=vec3(.135,.114,.083)*smoothstep(.67,.91,churn+.19*sand)*shoal;
    if(count>0){
     vec3 q=p-blobs[0];c*=1.-.53*exp(-.021*q.x*q.x-.061*q.y*q.y-.088*abs(q.z));
     float wake=max(0.,-q.x)*.112;
     c+=vec3(.4,.43,.44)*smoothstep(.52,.78,texture(grain,p.xy*.18+filmTime*.081).g)*exp(-.16*pow(abs(abs(q.y)-1.5-wake),2.)-.021*abs(q.x)-.49*abs(q.z));
    }
   }
  c+=vec3(1.,.8,.48)*pow(max(dot(R,light),0.),166.)*.87;
  c+=smoothstep(.72,.93,texture(grain,p.xy*vec2(.008,.155)+.005*filmTime).g)*.071;
  frag=vec4(mix(c,mist(),1.-exp(-dst*.00192)),1.);return;
 }
 if((mat>=74&&mat<=76)||mat==81||mat==82){
  vec3 N=normalize(n);if(dot(N,ray)>0.)N=-N;
  vec3 hull=vec3(.81,.83,.88)*(.47+.23*N.z)+vec3(.81,.62,.37)*max(0.,dot(light,N));
  if(cloudId==5)hull=mix(hull,vec3(.53,.63,.69)*(.67+.55*N.z),.74);
  bool night=climate==3;
  if(night)hull*=vec3(.275,.37,.55);
  vec2 uv=p.xy+p.z*vec2(.4,.22);
  float farNoise=texture(grain,uv*.0043).g;
  float fine=texture(grain,uv*.213).r;
  float grain2=texture(grain,uv*.038).g;
  vec3 cc=tint.rgb*hull*(.45+.59*farNoise+.53*fine+.36*grain2);
  if(mat==74){
   vec2 bankUV=vec2(dot(p.xy,vec2(.141,.098)),.47*p.z+.028*p.y);
   float strata=texture(grain,bankUV*vec2(.074,.166)).g;
   float patches=texture(grain,bankUV*.012+uv*.004).g;
   float upward21=abs(N.z);float moss=smoothstep(.63,.84,.61*patches+.52*upward21+.19*strata-.23);
   cc*=.64+.19*strata+.49*patches+.27*texture(grain,bankUV*.06).r;
    if(fieldRun>0&&p.z>.09){
     vec3 t=abs(N);t/=max(.0001,t.x+t.y+t.z);
     vec4 chip=texture(loam,p.zy*.187)*t.x+texture(loam,p.xz*.187)*t.y+texture(loam,p.xy*.187)*t.z;
     float vein=texture(grain,bankUV*vec2(.062,.256)).g;
     cc*=.39+.72*chip.b+.56*vein+.27*chip.a;
     cc=mix(cc,cc*vec3(.48,.54,.53),smoothstep(.5,.72,vein)*.49);
    }
   cc=mix(cc,cc*vec3(.53,.81,.48),moss*.83);
   cc+=vec3(.043,.039,.031)*smoothstep(.62,.9,strata);
   if(rescueMode!=0&&abs(p.z)<.19){
    vec4 rubble=texture(loam,p.xy*.34);
     float debris=texture(grain,p.xy*.29+.07*rubble.xy).g;
     float clay=texture(grain,p.xy*.034).g;
     cc=mix(vec3(.163,.176,.117),vec3(.381,.306,.212),smoothstep(.27,.72,clay))*(.65+.56*rubble.b+.49*(debris-.5));
     cc+=vec3(.075,.064,.046)*smoothstep(.65,.89,rubble.a);
}
  }
  if(mat==81||mat==82){
   vec2 v=p.xy;
   vec4 grit=texture(loam,v*.31);
   vec2 cells=v/(mat==81?vec2(.78,.49):vec2(4.,3.15));
   cells.x+=mod(floor(cells.y),2.)*.5;
   vec2 q=abs(fract(cells)-.5);
   float line=smoothstep(.457,.5,max(q.x,q.y)+.032*(grit.b-.5))*(1.-smoothstep(13.,52.,dst));
   float wear=texture(grain,floor(cells)*.073).g;
   float polish=texture(grain,v*.08).g;
   cc*=.67+.43*grit.b+.32*wear;
   cc*=1.-line*.5;
   cc+=mix(vec3(.05,.07,.09),vec3(.32,.34,.31),smoothstep(.62,.84,polish))*(.07+.23*pow(1.-abs(dot(N,ray)),2.));
  }
  if(mat==75||mat==76){
   float s=dot(tint.rg,vec2(65280.,255.)),x=tint.b*17.-8.;
   float groove=x-.65*sin(.044*s)-.34*cos(.079*s);
   float rut=exp(-pow(abs(abs(groove)-1.31)/.44,2.));
   vec2 track=vec2(x,s);
   vec4 bed=texture(loam,track*.154+vec2(.039*sin(.4*s),.06*sin(.5*x)));
   vec4 detail=texture(loam,track*.385);
   float soft=.49+.28*sin(.097*s+.63*x)+.19*cos(.193*s-.94*x)+.12*sin(.34*s);
   float flood=mat==76?.39+.28*sin(s*.047)+.13*sin(s*.11):0.;
   if(fieldRun==1)soft+=.83*(1.-smoothstep(825.,887.,s));
   float runway=fieldRun==1?1.-smoothstep(135.,155.,s):0.;
   float wet=clamp(.09+.85*soft+flood-.17*rut,0.,1.)*(1.-runway);
   float height=.53*bed.b+.28*detail.b+.19*grain2;
   float pond=smoothstep(.108,.24,wet*.78-height-.27*bed.a+.12*rut)*(1.-runway);
   float shallows=fieldRun==1?smoothstep(790.,808.,s)*(1.-smoothstep(853.,912.,s)):(mat==76?.84:0.);
   pond=max(pond,shallows);
   vec2 bump=bed.rg-.5+(detail.rg-.5)*.46;
   vec2 wave=texture(loam,track*vec2(.19,.13)+vec2(.01,.35)*filmTime).rg-.5;
   vec3 wn=normalize(N+vec3(mix(bump*.83,(wave*.153+vec2(.014*cos(24.*s+filmTime*8.),0.)),pond),0.));
   vec3 R=reflect(ray,wn);
   float fres=pow(1.-abs(dot(wn,ray)),3.);
   vec3 earth=mix(vec3(.405,.285,.189),vec3(.162,.089,.057),wet);
   earth=mix(earth,vec3(.31,.304,.292),runway);
   earth=mix(earth,vec3(.38,.338,.282),smoothstep(.47,.95,bed.a)*.54);
   float rib=smoothstep(.38,.78,cos(31.*s+abs(fract(groove*1.7)-.5)*6.));
   earth*=1.-.28*rut*(1.-.56*rib)*(1.-runway);
   earth*=.51+.86*height+.24*grain2;
   cc=earth*hull*(.68+.42*max(0.,dot(wn,light))+.36*wn.z);
   vec3 refl=env(R)*vec3(.8,.89,1.);
   float bank=smoothstep(-.04,.14,R.z+.06*grain2);
   refl=mix(earth*.5,refl,.28+.72*bank);
   float shine=pow(max(0.,dot(R,light)),mix(14.,90.,pond));
   cc=mix(cc,vec3(.16,.102,.053)*(.86+.22*bed.b),pond*.83);
   cc=mix(cc,refl,mix(.09*wet,.39+.51*fres,pond)+.27*fres*wet*(1.-pond));
   cc+=vec3(.76,.56,.34)*shine*(.16*wet+.71*pond);
   if(mat==76){
    float swirl=texture(grain,vec2(.08*x,.033*s+.174*filmTime)+wave*.034).g;
    float crest=smoothstep(.48,.72,swirl+.11*wave.x+.08*sin(x*3.+s*.56+filmTime*5.));
    cc=mix(cc,vec3(.48,.301,.139)*(.59+.58*swirl+.28*bed.a)+refl*.31,.73);
    cc+=vec3(.55,.49,.37)*crest*pond*(.46+.48*smoothstep(2.7,6.8,abs(x)));
   }
   if(count>0){
    vec3 a=blobs[0],head=blobs[1],side=vec3(head.y,-head.x,0.);
    float dx=dot(p-a,head),dy=dot(p-a,side);
    cc+=vec3(1.,.855,.62)*smoothstep(2.,4.,dx)*(1.-smoothstep(7.,32.,dx))*exp(-.19*pow(abs(abs(dy)-1.14),2.))*(night?.52:.14);
    cc+=vec3(.52,.043,.011)*exp(-.75*abs(dx+3.6)-2.*abs(abs(dy)-1.1))*pond;
   }
   for(int j=0;j<count;j++){
    vec3 d=p-blobs[2*j];float x=dot(d.xy,blobs[2*j+1].xy),y=length(d.xy-blobs[2*j+1].xy*x);
    vec2 ext=footprint[j].xy;
    cc*=1.-.91*exp(-.5*abs(d.z)-pow(abs(x)/(ext.x+.17),4.)-pow(y/(ext.y+.24),4.));
   }
  }
  vec3 air=cloudId==5?vec3(.286,.361,.422):mist();
  float depth=1.-exp(-dst*(rescueMode!=0?.00035:night?.0052:cloudId==5?.005:.00282));
  frag=vec4(mix(cc,air,depth),1.);return;
 }
 if(mat>=70&&mat<=73){
  vec3 N=normalize(n);if(dot(N,ray)>0.)N=-N;
  vec3 reflection=reflect(ray,N);
  float incidence=1.-max(0.,dot(-ray,N));
  float spec=pow(max(dot(reflection,light),0.),68.);
  float night=climate==3?1.:0.;
  vec3 c=tint.rgb;
  if(mat==70||mat==71){
   vec3 skyR=env(reflection);
   vec3 amb=mix(vec3(.185,.24,.315),vec3(.55,.65,.724),max(N.z,0.));
   amb+=vec3(.94,.82,.62)*max(0.,dot(light,N));
   vec3 lit=mix(amb,vec3(.145,.224,.437)*(.85+.6*N.z)+vec3(.48,.403,.265)*max(0.,dot(N,normalize(vec3(.26,.53,.16)))),night);
   vec3 q=localVertex;
   float grainR=texture(grain,q.xy*.174+q.z*.041).x;
   c*=lit*(.96+.095*grainR);
   if(fieldRun>0&&mat==70){
    vec2 metal=q.xy+.76*q.z;
    vec4 dirt=texture(loam,metal*.32);
    float edge=pow(incidence,3.);
    float ao=smoothstep(-.38,1.75,q.z);
    c*=.754+.23*ao+.231*dirt.b+.108*texture(grain,metal*.038).g;
    c+=vec3(.086,.076,.065)*smoothstep(.68,.85,dirt.a)*(.28+.72*edge);
    float film=texture(grain,metal*vec2(.17,.06)).g;
    if(count>0&&distance(p,blobs[0])<5.4){
     float stain=(1.-smoothstep(.24,1.94,q.z))*(.27+.61*film);
     c=mix(c,vec3(.187,.106,.056)*(.36+dirt.b),stain*smoothstep(.22,.53,dirt.b+.2*film));
     c+=vec3(.14,.18,.21)*(.4+.6*film)*edge;
     c+=vec3(.15,.086,.033)*smoothstep(.2,1.,N.z)*dirt.a;
    }
   }
   if(rescueMode!=0){
     vec3 axis=abs(N);axis=axis/max(.001,axis.x+axis.y+axis.z);
     vec4 texel=texture(loam,p.xy*.23)*axis.z+texture(loam,p.zy*.23)*axis.x+texture(loam,p.xz*.23)*axis.y;
     float rock=smoothstep(1.5,3.8,length(q))*float(p.z<24.);
     c*=mix(vec3(.82,.852,.876),vec3(.74,.724,.68)*(.51+texel.b*.83+.21*texture(grain,p.xy*.073+p.zz*.086).g),rock);
     c*=.77+.23*smoothstep(.0,1.7,p.z);
     if(p.z>2900.&&q.z<1.1&&length(q)<1.32)c*=vec3(.91,.87,.87)+vec3(.63,.52,.43)*pow(max(0.,N.y),2.);
    }
   if(mat==71)c=mix(c,skyR,.18+.77*incidence);
   else c+=skyR*(.037+.26*pow(incidence,3.));
   c+=vec3(1.,.9,.81)*spec*(mat==71?.97:.33)*(1.-.87*night);
   c+=vec3(.09,.165,.26)*night*pow(incidence,4.);
    if(rescueMode!=0&&mat==70)c-=vec3(1.,.9,.81)*spec*.306;
    if(cargo23>0.&&fieldRun==1&&count>0){
     vec3 dl=p-blobs[0];
     float cabin=cargo23*(1.-smoothstep(2.62,3.42,abs(p.y)))*(1.-smoothstep(8.,18.,abs(dl.x)))*(1.-smoothstep(4.,6.,dl.z));
     float edge=pow(incidence,2.);
     float alert=.71+.29*cos(filmTime*4.);
     vec3 lamp=mix(vec3(.026,.21,.39),vec3(.93,.051,.016),smoothstep(551.,651.,blobs[0].x));
     vec3 lit2=(.17+vec3(.12,.18,.29)*max(0.,N.z))*c+lamp*alert*(.17+edge*.27+.49*abs(N.y))*(.41+.59*cos(dl.x*1.72)*cos(dl.x*1.72));
     c=mix(c,lit2,cabin*.91);
    }
   c=mix(c,mist(),.26*smoothstep(72.,261.,dst));
  }else if(mat==73){
   vec3 q=localVertex;
   float bar=pow(.5+.5*cos(1.570796*q.x-.76),6.);
   float door=smoothstep(22.,44.,abs(q.x));
   c*=vec3(.52,.71,.86)*(.61+.59*bar+.83*door);
   if(abs(q.z)<.9){
    c+=vec3(.07,.14,.165)*(.2+bar)*exp(-abs(abs(q.y)-2.4)*2.1);
    c+=vec3(.39,.134,.015)*exp(-abs(abs(q.y)-6.8)*3.4);
    c*=.71+.44*texture(grain,q.xy*.25).x;
    for(int j=0;j<count;j++)c*=1.-.92*exp(-.5*dot(p-blobs[2*j],p-blobs[2*j]));
   }
  }
  frag=vec4(c,1.);return;
 }
 if(mat>=60&&mat<=63){
  // 分区色谱、波面焦散和透过水层的光束。所有光纹锁定在世界坐标系。
  float progress=mat<63?tint.r:0.;
  float t=filmTime*.52;
  float zoneDeep=smoothstep(.285,.435,progress)*(1.-smoothstep(.614,.774,progress));
  float blue=smoothstep(.644,.88,progress);
  vec3 dusk=mix(vec3(.008,.146,.219),vec3(.005,.041,.15),zoneDeep);
  vec3 horizon=mix(vec3(.008,.56,.645),vec3(.13,.125,.45),zoneDeep);
  vec3 sunbeam=mix(vec3(.42,1.,.88),vec3(.31,.479,1.),zoneDeep);
  horizon=mix(horizon,vec3(.037,.31,.59),blue);
  vec2 q=p.xy+vec2(.42,.17)*p.z;
  vec2 b=q*.73+vec2(sin(q.y*.64+t),cos(q.x*.53-t))*.71;
  float caustic=0.;
  for(int j=0;j<3;j++){
   b=mat2(-.84,.64,.63,.85)*b+vec2(sin(b.y*1.21+t),cos(b.x-t*.67));
   float a=sin(b.x*1.7+t)+sin(b.y*1.49-t*.83)+.63*cos(b.x+b.y);
   caustic+=.29*exp(-abs(a)*6.7);
  }
  if(mat==60){
   float sky=smoothstep(-.19,.84,ray.z);
   vec3 c=mix(dusk,horizon,.19+.81*sky);
   float haze21=texture(grain,q*.019+t*.002).g;
   vec2 wav=q*.06+vec2(.145*t,.05*t);
   float rays=0.;
   for(int j=0;j<5;j++){
    float density=texture(grain,wav*.061+vec2(j*.27,.062*t)).g;
    rays+=pow(.5+.5*cos(3.*wav.x+1.1*wav.y+.72*sin(wav.x*.82-t)+.35*float(j)),14.)*.13;
    wav=mat2(.98,.14,-.14,.98)*wav*1.57;
   }
   float shine=pow(max(dot(ray,normalize(vec3(.34,.13,.92))),0.),6.);
   c+=sunbeam*((.06+.55*sky)*rays+sky*caustic*.68+.45*shine);
   c+=vec3(.032,.17,.23)*smoothstep(.51,.61,haze21)*(.33+sky);
   c=mix(c,dusk,.48*smoothstep(24.,145.,dst));
   frag=vec4(c,1.);return;
  }
  if(mat==61){
   float fr=pow(1.-abs(ray.z),5.);
   float lightLane=smoothstep(.11,.71,abs(ray.z));
   vec3 c=mix(vec3(.012,.063,.112),horizon,.12+fr*.32);
   c+=sunbeam*(.15+.53*lightLane)*caustic*.5;
   if(screen.z>.5&&mirrored==0){
    vec2 pixel=gl_FragCoord.xy/screen.xy;
    vec3 above=texture(pool,vec2(pixel.x,1.-pixel.y)+vec2(.0017*sin(b.x),.0013*cos(b.y))).rgb;
    c=mix(c,above*vec3(.77,.93,1.),.18+.31*fr);
   }
   for(int j=0;j<count;j++){
    vec3 a=blobs[2*j]-p;vec2 axis=blobs[2*j+1].xy;
    vec2 d=vec2(dot(a.xy,axis)*.45,dot(a.xy,axis.yx*vec2(1.,-1.)));
    c*=1.-.84*exp(-.94*dot(d,d));
    c+=vec3(.54,.018,.042)*exp(-pow(abs(d.x-1.18),2.)*3.-abs(abs(d.y)-.7)*11.);
   }
   frag=vec4(c,1);return;
  }
  vec3 rock=mat==62?vec3(.44,.65,.69):tint.rgb;
  vec3 norm=normalize(n);if(dot(norm,ray)>0.)norm=-norm;
  rock*=.47+.48*max(0.,norm.z)+.72*caustic;
  if(mat==63&&max(tint.r,tint.g)>.42)rock+=tint.rgb*.22;
  float depth=1.-exp(-dst*.023);
  frag=vec4(mix(rock,vec3(.013,.19,.31),depth),1);return;
 }
 if(dayCampus()){
  // 白天以独立街区代替旧城区方盒及其檐线。按原材质精确筛选，避免伤及校内同色构件。
  if(mat==8)discard;
  if(mat==0&&length(p.xy-vec2(68,0))>338.){
   vec3 tag=tint.rgb*255.;
   if(distance(tag,vec3(152,157,164))<.4||distance(tag,vec3(210,205,194))<.4||distance(tag,vec3(69,90,97))<.4)discard;
  }
  if(mat>=50&&mat<=56){
   vec3 normal=normalize(n);
   vec2 wall=vec2(abs(normal.x)>.75?p.y:p.x,p.z);
   vec3 col=tint.rgb;
   float direct=max(0.,dot(normal,light));
   if(mat<=52){
    vec2 windows=wall*vec2(mat==50?.273:mat==51?.406:.553,.3125);
    vec2 fw=clamp(fwidth(windows),.003,.83),q=abs(fract(windows)-.5);
    vec2 span=mat==50?vec2(.241,.27):mat==51?vec2(.325,.32):vec2(.447,.408);
    vec2 glass=1.-smoothstep(span-fw*.5,span+fw*.5,q);
    float u=fract(sin(dot(floor(windows),vec2(72.2,67.4)))*1143.);
    vec3 pane=mix(vec3(.115,.19,.252),vec3(.525,.66,.718),mat==52?.67:.17+.26*u);
    pane+=vec3(.29,.212,.131)*smoothstep(.794,.93,u);
    col=mix(col,pane,glass.x*glass.y*(1.-.52*max(fw.x,fw.y)));
    if(mat==51)col*=.86+.14*smoothstep(.05,.18,fract(windows.y));
   }
   if(mat==54)col*=.76+.41*texture(grain,p.xy*.015).g;
   col*=vec3(.385,.496,.66)+vec3(.74,.59,.412)*direct;
   col*=.69+.31*smoothstep(-1.,16.,p.z);
   if(mat>=55){
    float trees=texture(grain,p.xy*.0038+p.zz*.0014).g;
    col=tint.rgb*(.663+.18*trees+.191*smoothstep(0.,130.,p.z));
   }
   vec3 air=mix(vec3(.646,.738,.818),mist(),.31);
   if(hourId!=2)air=mix(air,mist(),.69);
   if(cloudId==4)air=mix(air,mist(),.74);
   float depth=dst*((cloudId==3?.013:cloudId==4?.005:cloudId>=2?.0036:.00195)+.00000077*dst);
   col=mix(controlColor(col),air,1.-exp(-depth));
   frag=vec4(col,1);return;
  }
 }
 if(railway==1 && mat>=40 && mat<=46){
  vec3 col=tint.rgb;
  vec3 normal=normalize(n);
  float lamp=pow(max(0.,cos(p.y*.19635)),5.)*.54;
  if(mat==40)col*=vec3(.37,.49,.7)*(.52+.47*abs(normal.z)+.23*abs(normal.x)+lamp);
  if(mat==43)col*=vec3(.55,.66,.86)*(.91+lamp*.38);
  if(mat==41||mat==44){
   float grit=texture(grain,p.xy*.122).r;
   vec3 to=p-blobs[0];vec2 axis=normalize(blobs[1].xy);
   float u=dot(axis,to.xy),v=dot(vec2(axis.y,-axis.x),to.xy);
   float beam=exp(-.053*abs(u)-.022*v*v)*smoothstep(0.,5.,u);
   float lane=pow(max(0.,cos((p.y-4.)*.19635)),4.)+pow(max(0.,cos(p.x*.19635)),8.)*.36;
   col=col*(.42+.27*grit+vec3(.58,.41,.24)*lane+.7*beam);
   if(screen.z>0. && mirrored==0){
    vec2 uv=gl_FragCoord.xy/screen.xy;
    uv.y+=(grit-.5)*(mat==44?.059:.013);
    vec3 poolColor=texture(pool,uv).rgb;
    col+=poolColor*(mat==44?.51:.18)*(.61+.55*grit);
   }
   col*=1.-.86*exp(-.45*v*v-.17*u*u);
   col+=flameLight*exp(-.18*(u+3.)*(u+3.)-.4*v*v)*.61;
  }
  if(mat==42)col*=.91;
  if(mat==45||mat==46){
   vec3 d=reflect(ray,normal);
   float f=pow(1.-abs(dot(normal,ray)),3.);
   float strip=pow(max(0.,1.-abs(d.z-.18)),28.);
   float house=pow(max(0.,cos(d.x*32.+d.y*7.)),14.)*exp(-2.*abs(d.z));
   float under=clamp((p.z-.12)*1.4,.35,1.);
   if(mat==45)col*=vec3(.64,.72,.86)*(.54+.32*abs(normal.z)+under*.166+lamp*.246);
   else col*=vec3(.75,1.,1.25)*.78;
   col+=vec3(.67,.81,1.)*(strip*.18+house*.118+f*.235);
   col+=vec3(1.,.68,.34)*pow(max(0.,dot(normal,normalize(vec3(-.54,-.57,.63)-ray))),32.)*.37;
  }
  if(aquarium>0.){
   float beam=.5+.5*sin(2.73*p.x+2.19*p.y+p.z+sin(p.x*3.+aquarium)*1.42+.73*aquarium);
   col=col*vec3(.13,.69,.85)*(.54+.46*beam)+vec3(.01,.061,.083)+vec3(.045,.23,.26)*pow(beam,15.);
  }
  col=mix(col,vec3(.069,.086,.161),1.-exp(-dst*.0024-dst*dst*.000003));
  frag=vec4(col,1);return;
 }
 if(mat>=22&&mat<26){
  int l=mat-22;
  vec2 st=vec2(l%2,l/2)*.5+.25+.247*n.xy;
  vec4 leaf=texture(trees,st,-.45);
  float alpha=smoothstep(.08,.76,leaf.a);if(alpha<.035)discard;
  vec3 L=leaf.rgb*tint.rgb*1.85;
  float shade=shadowTap(p,.45);
  L*=vec3(.46,.56,.65)*(1.-.53*cavity)+vec3(.95,.735,.36)*shade*(.84+.79*pow(max(dot(light,ray),0.),4.));
  float foliagePatch=texture(grain,p.xy*.008+.1*p.z*.012).g;
  float v=dot(L,vec3(.28,.58,.14));
  if(seasonId==0)L=mix(L*vec3(1.23,1.26,.95),vec3(1.61,.97,1.05)*(v+.19),smoothstep(.52,.79,foliagePatch)*float(l<2));
  if(seasonId==2&&l<2)L=mix(vec3(1.34,.255,.078),vec3(1.73,1.12,.21),smoothstep(.26,.75,foliagePatch))*(v+.082);
  if(seasonId==3)L=mix(L,vec3(.85,.86,.94)*(.21+v),.63);
  if(cloudId==4||seasonId==3)L=mix(L,vec3(.79,.875,.95)*(.44+v),smoothstep(.31,.66,foliagePatch)*.86);
  L=mix(controlColor(L),mist(),1.-exp(-haze*dst*(foggy()+.000004*dst)));
  frag=vec4(L,alpha);return;
 }
 vec3 N=normalize(n);if(dot(N,ray)>0.)N=-N;
 int k=mode>0?mode:int(tint.a*255.+.5);
 vec3 c=tint.rgb;
 vec3 refl=reflect(ray,N);
 vec2 uv=abs(N.z)>.65?p.xy:vec2(abs(N.x)>abs(N.y)?p.y:p.x,p.z);
 // 限定原始白面砖与外侧构件，保留内墙、穿楼赛道护栏和白色连廊。
 bool terracotta=k==26;
 bool warmEdge=k==27;
 if(terracotta||warmEdge)k=0;
 if(renewed==1&&mode==0&&!terracotta&&!warmEdge){
  float x=abs(p.x);
  bool hall=x<86.&&p.y>-8.&&p.y<42.6&&p.z>.48;
  float side=p.x<0.?x-61.8:x-54.8;
  float row=min(abs(p.y+29.625),abs(p.y+117.225));
  float mid=abs(p.y+73.625);
  bool facade=side> -2.&&side<92.&&(row<7.93||mid<(side<24.?14.5:7.93))&&p.z>.44;
  bool facing=facade&&side<2.;
  if(k==5&&tint.g<.15&&tint.r<.85&&((facing&&p.z>11.&&p.z<13.6)||(hall&&x<6.&&p.z>13.&&p.z<16.)))discard;
  if(k==4&&c.r>.95&&(hall||facade)){
   bool edge=hall||(side<1.9||side>73.||row>6.55&&row<8.||mid>(side<23.?13.28:6.55));
   if(edge&&abs(N.z)<.88){
    if(hall&&x>26.9&&(p.z>17.89||p.z<6.79))c=vec3(.239,.266,.281);
    else{terracotta=true;c=vec3(.776,.351,.243);k=0;}
   }
  }
  if(k==0&&hall&&distance(tint.rgb,vec3(67,96,119)/255.)<.009)c=vec3(.182,.204,.216);
  if(k==0&&hall&&x>26.9&&p.z>21.&&c.r>.78)c=vec3(.29,.306,.312);
  if(k==1&&(hall||facing))c*=vec3(.8,.86,.88);
 }
 bool ground=k==0&&abs(N.z)>.85&&p.z<.35;
 vec2 noise=texture(grain,uv*.041).rg-.5;
 float wet=0.;
 float rough=.6;
 if(k==7||k==2||k==4||k==0||k==21){
  vec2 tile=k==7?vec2(0):k==2?vec2(0,1):k==4?vec2(1,0):vec2(1,1);
  vec2 st=uv*(k==7?.127:k==2?.15:k==4?.285:.226);
  if(k==21)st*=vec2(4.,.5);
  vec2 u=.5*(tile+.001+.998*fract(st));
  vec2 dx=dFdx(st)*.5,dy=dFdy(st)*.5;
  vec4 diffuse=textureGrad(surface,u,dx,dy);
  rough=diffuse.a;
  vec2 bump=textureGrad(normals,u,dx,dy).rg-.5;
  vec3 norm=abs(N.z)>.65?vec3(bump,0):abs(N.x)>abs(N.y)?vec3(0,bump):vec3(bump.x,0,bump.y);
  if(k==7||ground)wet=smoothstep(.05,.36,noise.g+.29*(.83-rough)+.05*noise.r);
  if(wetSky()&&(k==7||ground))wet=.68+.31*wet;
  if(climate==3&&k==7)wet=.45+.54*wet;
  N=normalize(N+norm*(k==7?.41:k==4?.62:.66)*(1.-.91*wet));
  refl=reflect(ray,N);
  if(k==7){
   vec3 offset=texture(surface,.5*(.001+.998*fract(st.yx*vec2(1.38,-1.38)+.31))).rgb;
   diffuse.rgb=mix(diffuse.rgb,offset,smoothstep(-.26,.28,texture(grain,p.xy*.0203).g-.5));
  }
  if(k==7)c*=mix(vec3(.76),diffuse.rgb*2.55,.69)*(1.-.39*wet);
  if(k==2)c=mix(c*vec3(.8,.87,.78),diffuse.rgb*vec3(.75,1.14,.75),.78);
  if(k==4){
   c*=mix(1.,diffuse.r*2.14,.28);
   c*=1.-.14*smoothstep(.56,.92,texture(grain,uv*vec2(.43,.04)).g);
   c*=.82+.18*smoothstep(.25,2.,p.z);
  }
  if(k==0||k==21)c*=mix(1.,diffuse.r*2.13,k==21?.92:ground?.61:.24);
 }
 if(terracotta){
  // 近处看见细竖砖和分区色差，远景用屏幕导数淡出细缝
  vec2 q=uv*vec2(13.4,4.75);
  vec2 d=abs(fract(q+.5)-.5);
  vec2 w=max(fwidth(q),vec2(.001));
  vec2 joint=(1.-smoothstep(vec2(.014),.036+w,d))*(1.-smoothstep(vec2(.16),vec2(.64),w));
  vec2 seam=abs(fract(uv/vec2(2.69,3.65)+.5)-.5);
  float belt=(1.-smoothstep(.002,.011,min(seam.x,seam.y)))*(1.-smoothstep(34.,119.,dst));
  float variation=texture(grain,uv*.039).g-.5;
  c*=1.-.19*max(joint.x,joint.y)-.098*belt+.076*variation+.04*noise.r;
 }
 float nl=dot(light,N);
 float sh=projShadow(p+N*.068,.052);if(climate==1)sh=.26+.098*sh;
 if(cloudId>0)sh=mix(sh,.31,cloudId==1?.59:.83);
 if(climate==3)sh=.12+.13*sh;
 float ao=ambient(p+N*.27)*(1.-.42*cavity);
 float gloss=pow(max(dot(refl,light),0.),66.);
 float fres=pow(1.-abs(dot(ray,N)),3.);
 float skyF=.5+.5*N.z;
 vec3 lightMix=(vec3(.335,.414,.526)+vec3(.21,.19,.16)*skyF+.054*nl)*ao+vec3(.77,.566,.36)*sqrt(max(nl,0.))*sh;
 if(k==0||k==4)lightMix+=vec3(.09,.054,.027)*ao;
 float contact20=0.;
 float roadSide=0.,wheelLine=0.;
 if(dayCampus()){
  // 柔和的天空漫射和太阳直射分开，外墙近地更暗，屋檐和树荫留出冷色反光。
  float cloud=cloudId==0?1.:cloudId==1?.63:.32;
  sh*=1.-.87*carShade20.y;
  ao*=1.-.37*carShade20.x;
  vec3 skyLight=mix(vec3(.171,.22,.338),vec3(.435,.546,.698),skyF)*ao;
  vec3 sunLight=vec3(1.017,.822,.563)*pow(max(nl,0.),.71)*sh;
  vec3 fill=vec3(.083,.066,.059)*(1.19-skyF)*ao;
  if(k==4||terracotta||k==0)fill+=vec3(.058,.044,.02)*ao;
  lightMix=mix(lightMix,skyLight+sunLight+fill,.49+.43*cloud);
  if(k==4||terracotta||(k==0&&abs(N.z)<.31)){
   vec2 stucco=texture(grain,uv*vec2(.017,.008)).gb;
   float runoff=smoothstep(.47,.79,texture(grain,uv*vec2(.071,.0024)).g);
   float ageing=(.42-stucco.x)*.18+runoff*.10;
   c*=1.-ageing-.185*exp(-.41*max(0.,p.z));
   c+=vec3(.068,.082,.097)*fres*ao*(1.-.38*rough);
   c+=vec3(.119,.087,.051)*gloss*sh*(1.-rough*.45);
  }
  if(k==7){
   roadSide=abs(wallUV.x/30720.)*7.2;
   float lane=abs(roadSide-(.91+.068*noise.g+.18*sin(.032*p.x+.02*p.y)));
   wheelLine=exp(-lane*lane*3.1)+.39*exp(-5.*pow(abs(roadSide-3.62),2.));
   float shoulder=smoothstep(4.91,6.99,roadSide);
   float low=texture(grain,p.xy*.0073).g;
   float damp=smoothstep(.34,.81,low*.68+(.98-rough)*.36+.24*noise.g);
   wet=clamp(wet+(1.-wet)*(.066+.42*damp+.097*wheelLine),0.,1.);
   c*=.976-.22*damp-.132*wheelLine-.32*shoulder;
   c+=shoulder*vec3(.073,.059,.042)*(.78+noise.g);
   c+=vec3(.067,.081,.096)*smoothstep(.28,.872,fres)*(.31+wheelLine);
  }
 }
 if(k==7&&dst<86.){
  float carShade=0.;
  for(int j=0;j<count;j++){
   vec3 q=blobs[j*2]-p;vec3 axis=blobs[2*j+1];
   if(abs(q.z)>8.||dot(q.xy,q.xy)>324.)continue;
   vec2 dir=axis.xy;vec2 side=vec2(dir.y,-dir.x);
   vec3 size=footprint[j];
   if(railway==0&&fieldRun==0){
    vec2 local=vec2(-dot(q.xy,side),-dot(q.xy,dir));
    float clearance=abs(dot(q,normalize(n)));
    contact20=max(contact20,tireOcclusion101(local,size.yxz,axles101[2*j],axles101[2*j+1],clearance));
   }
   for(int i=0;i<2;i++){
    vec2 local=q.xy+vec2(-1.29,.94)*(max(0.,q.z)+(i==0?.57:1.21));
    vec2 from=abs(vec2(dot(local,dir),dot(local,side)))-size.xy*(i==0?vec2(.91,.964):vec2(.52,.77));
    carShade=max(carShade,1.-smoothstep(.0,.19+.085*max(0.,q.z),length(max(from,0.))));
   }
  }
  lightMix*=1.-carShade*(.066+.338*sh);
 }
 if(k==3){lightMix=vec3(.76,.83,.74)*(.91+.29*N.z+.3*sh*max(nl,0.))*ao;}
 if(k==7){
  vec3 gr=texture(grain,uv*.094).rgb;
  c+=vec3(.073*(gr.r-.5)+.063*(gr.g-.5));
  c+=vec3(.055,.065,.074)*fres+gloss*.11*sh;
 }else if(k==4||k==2||k==0||k==3){
  vec3 gr=texture(grain,uv*.072).rgb;c*=1.+.11*(gr.g-.5)+.098*(gr.r-.5);
  if(k==4)c*=1.-.058*smoothstep(.46,.5,abs(fract(uv.y*11.)-.5))*(1.-smoothstep(4.,27.,dst));
  if(k==2)c*=1.+.19*(gr.g-.5);
 }else if(k==8){
  vec2 g=fract(uv*vec2(.38,.295));c*=mix(.49,1.,step(.64,g.x)+step(.65,g.y)-step(.64,g.x)*step(.65,g.y));
 }
 if(k==2){
  if(seasonId==0)c*=vec3(1.05,1.25,.96);
  if(seasonId==2)c=mix(c,vec3(.48,.31,.113),.38);
 }
 if((seasonId==3||cloudId==4)&&N.z>.59&&(k==2||k==4||ground||k==8)){
  float frost=k==2?.87:ground?.56:.68;
  c=mix(c,vec3(.79,.872,.937),frost*(.86+.21*noise.g));
 }
 if(k==7&&cloudId==4)c=mix(c,vec3(.5,.596,.713),.22+.2*noise.g);
 c*=lightMix;
 bool curtainWall=renewed==1&&k==1&&abs(p.x)<5.5&&p.y>10.5&&p.y<10.8&&p.z>4.1&&p.z<16.;
 if(k==1||k==10||k==11||k==12){
  vec3 e=env(refl);
  if(refl.z<.1)e=mix(vec3(.14,.17,.18),vec3(.77,.75,.68),smoothstep(-.1,.1,refl.z))*(.74+.25*sin(refl.x*23.+refl.y*7.));
  if(k==1){
   vec2 pane=floor(uv*vec2(.79,.26));
   float curtain=fract(sin(dot(pane,vec2(12.7,31.3)))*1732.);
   c=mix(c*.54+vec3(.095,.067,.036)*smoothstep(.74,.83,curtain),e*vec3(.67,.78,.835),.13+.47*fres+.09*curtain);
   c*=.78+.32*ao;
   if(dayCampus()){
    float skyBand=smoothstep(-.18,.37,refl.z+.023*noise.g);
    vec3 skyTint=mix(vec3(.07,.117,.15),env(normalize(refl+vec3(0.,0.,.087)))*vec3(.52,.695,.812),skyBand);
    vec3 interior=mix(vec3(.044,.063,.084),vec3(.34,.275,.195),smoothstep(.65,.86,curtain));
    float louver=1.-.158*smoothstep(.23,.54,cos(uv.y*31.))*smoothstep(.41,.72,curtain);
    c=mix(c,mix(interior*louver,skyTint,.38+.5*fres)*(.64+.31*ao+.221*sh),.67);
   }
   if(curtainWall){
    float skyBand=smoothstep(-.23,.1,refl.z+.026*sin(p.x*1.6));
    c=mix(vec3(.065,.128,.158),vec3(.316,.486,.571),skyBand)*(.87+.096*curtain+.06*sin(3.14*p.z));
   }
  }
  if(k==10)c=c*1.12+e*(.12+.56*fres)+.085*max(0.,N.z);
  if(k==11){
   float mask=smoothstep(.78,1.31,localVertex.z);
   c=mix(c*vec3(.23,.31,.34),sampleRoad(refl,.44)*vec3(.65,.79,.87),.34+.44*fres);
   c+=vec3(.052,.084,.103)*mask*(.42+skyF)*smoothstep(-.3,.48,refl.z);
   if(dayCampus()){
    vec3 glazing=sampleRoad(refl,.15);
    c=mix(c,glazing*vec3(.585,.76,.925),.44);
    c+=skyF*env(refl)*(.052+.12*fres)+vec3(.056,.082,.098)*mask;
   }
  }
  if(k==12)c=mix(c,sampleRoad(refl,1.32),.64);
  c+=sh*gloss*(k==1?.17:.68);
 }
 vec3 bodyTone=coat;
 if(k==16&&prototype21==1){
  vec3 q=localVertex;
  float y=q.y+q.z*.26;
  float seam=abs(q.x)+.87*q.z;
  vec2 pattern=vec2(y+seam,y-seam)*.668+vec2(.19,.68);
  vec2 edge=abs(fract(pattern)-.5);
  float border=.5-max(edge.x,edge.y);
  float fade=clamp(fwidth(border),.001,.026);
  float part=mod(dot(floor(pattern),vec2(1.)),2.);
  float chromeLine=1.-smoothstep(.006-fade,.009+fade,border);
  float dashEdge=.5-max(abs(fract(pattern.x+.026)-.5),abs(fract(pattern.y-.026)-.5));
  float dash=(1.-smoothstep(.004,.009+fade,dashEdge))*step(.37,fract(18.*(pattern.x+pattern.y)));
  bodyTone=mix(coat,vec3(.012,.477,.282),part);
  bodyTone=mix(bodyTone,vec3(.98,.958,.836),max(chromeLine,dash*.85));
 }
 if(k==16){
  vec3 R=reflect(ray,N);
  vec3 e=env(R);
  float val=R.z+.09*sin(13.*R.x+2.*R.y)+.035*sin(29.*R.y);
  float skyline=smoothstep(-.01,.185,val);
  vec3 mirror=mix(vec3(.058,.071,.09)+vec3(.085)*smoothstep(.54,.87,sin(R.x*41.+R.y*18.)),e,skyline);
  float band=exp(-abs(R.z-.36)*14.);
  vec3 world=sampleRoad(R,1.);
  vec3 base=bodyTone;
  // 近处可见的金属漆微粒与裙边遮蔽。按车身坐标固定，远处随像素覆盖率淡出。
  vec2 paintUV=vec2(localVertex.y+localVertex.x*.87,localVertex.z+.36*localVertex.x);
  vec3 speckle=texture(grain,paintUV*.38).rgb-.5;
  base*=.85+.15*smoothstep(.08,.44,localVertex.z);
  base*=1.+.16*speckle.r*(1.-smoothstep(3.,10.,dst));
  if(trophyPaint==1){
   float line=abs(localVertex.x+.267);
   float aa=clamp(fwidth(line),.001,.12);
   float stripe=1.-smoothstep(.084-aa,.084+aa,line);
   stripe+=1.-smoothstep(.017-aa,.017+aa,abs(line-.129));
   base=mix(base,vec3(.058,.082,.14),clamp(stripe,0.,1.)*smoothstep(.2,.45,localVertex.z));
   world*=vec3(1.26,.94,.58);
  }
  c=base*(lightMix*lightMix*.682+.035)*(1.-.35*fres)+mix(mirror,world,.91)*(.254+.58*fres)+band*vec3(.08,.1,.13)*sh;
  c+=vec3(1.,.925,.81)*sh*(pow(max(0.,dot(R,light)),200.)+.16*gloss);
  c+=vec3(.08,.09,.098)*exp(-abs(R.z-.72)*19.)*(.38+fres)*ao;
  if(dayCampus()){
   // 清漆层反射真实赛道探针。钣金曲率随车体局部坐标变化，跟拍时仍能读出天空和建筑边界。
   vec3 panelN=normalize(N+vec3(0.,0.,.099*(localVertex.z-.54))+.044*vec3(p.xy-blobs[0].xy,0.)*float(distance(p,blobs[0])<3.4));
   vec3 r=reflect(ray,panelN);
   vec3 coatEnv=sampleRoad(r,.19);
   vec3 mid=sampleRoad(r,2.3);
   coatEnv+=.39*(coatEnv-mid);
   float ridge=smoothstep(-.09,.12,r.z);
   vec3 sheen=mix(coatEnv,env(r),.14*ridge);
   float baseLight=.61+.39*smoothstep(.12,.97,localVertex.z);
   float edge=pow(max(0.,1.-abs(dot(-ray,panelN))),2.);
   float luminance=dot(base,vec3(.26,.55,.19));
   vec3 pigment=base*baseLight*(.064+.625*lightMix*lightMix)*(.86+.19*sh);
   pigment+=base*(.131*ridge+.039)*ao;
   vec3 clear=mix(vec3(.086,.119,.142),max(sheen,0.),.89);
   float spec=pow(max(dot(r,light),0.),312.)*1.86+.32*pow(max(dot(r,light),0.),68.);
   vec3 highlight=vec3(1.,.897,.746)*spec*sh;
   float horizon=exp(-abs(r.z-.115)*29.)+.24*exp(-abs(r.z-.45)*18.);
   vec3 lacquer=pigment*(1.-.41*edge)+clear*(.299+.52*edge+.14*(1.-luminance))*(.46+.54*baseLight);
   lacquer+=vec3(.21,.262,.323)*horizon*(.21+.79*ao)+highlight;
   lacquer*=1.-.269*carShade20.x-.096*carShade20.y;
   lacquer+=base*vec3(.058,.059,.065)*ao*(.44+.74*luminance);
   c=mix(c,lacquer,.91);
  }
 }
 if(k==11||k==16||k==12){
  vec3 R=reflect(ray,N);
  float ridge=.67*exp(-abs(R.z-.24)*32.)+.38*exp(-abs(R.z-.52)*47.);
  if(k==11){
   c=mix(c,sampleRoad(R,.23)*vec3(.46,.61,.73),.22);
   c+=vec3(.17,.21,.25)*ridge*skyF;
  }
  if(climate==3||p.z<-.8){
   vec3 striplight=mix(vec3(.04,.69,.98),vec3(.89,.08,.39),smoothstep(-.14,.1,R.x));
   c+=striplight*(ridge*.34+.088*fres)*(.59+.41*abs(N.x));
  }
 }
 if(k==17)c=mix(vec3(.52,.03,.06),vec3(1.,.205,.067),brake);
 if(k==18)c=mix(vec3(.97,.079,.033),vec3(1.,.84,.58),brake);
 if(k==17||k==18){float t=fract(localVertex.z*273.);c*=.72+.28*smoothstep(.07,.38,t+fwidth(t));c+=vec3(.018,.006,.012)*fres;}
 if(k==15){
  vec2 wave=texture(grain,p.xy*vec2(.041,.29)).rg-.5;
  vec3 e=env(normalize(refl+vec3(wave*.074,0.)));
  c=mix(vec3(.13,.38,.389)*(.67+.42*sh),e,.17+.43*fres+wave.y*.09)+vec3(.22)*pow(max(dot(refl,light)+wave.y*.07,0.),78.);
 }
 if(k==5||k==13)c=mix(c,tint.rgb,k==5?.65:1.);
 if(mirrored==0&&screen.z>0.&&(k==7||ground||k==15)){
  vec2 st=gl_FragCoord.xy/screen.xy;
  st.y=1.-st.y;
  st+=vec2(N.x+noise.r*.009,N.y+noise.g*.017)*.135;
  vec3 reflected=texture(pool,clamp(st,.003,.997)).rgb;
  float r=(ground?.24:k==15?.6:.064)+wet*.42;
  if(climate==2||climate==3)r+=.17;
  if(dayCampus()&&k==7){
   r+=.049+.121*fres+.036*wheelLine;
   if(!wetSky())r*=.51+.31*wheelLine;
   r*=1.-.45*smoothstep(5.,7.,roadSide);
   vec2 smear=vec2(.00083,.0037)*(.6+rough);
   reflected=reflected*.46+.27*(texture(pool,clamp(st+smear,.003,.997)).rgb+texture(pool,clamp(st-smear,.003,.997)).rgb);
   reflected*=vec3(.843,.928,.986);
  }
  c=mix(c,reflected,r*(.49+.6*fres)*(1.-smoothstep(.47,3.8,abs(p.z-level))));

 }
 if(dayCampus()){
  if(k==0&&(distance(tint.rgb,vec3(136,149,161)/255.)<.004||distance(tint.rgb,vec3(198,203,209)/255.)<.004)){
   vec3 metal=env(normalize(refl+vec3(0.,0.,.14)));
   c=mix(c,metal*vec3(.79,.85,.925),.22+.45*fres)+vec3(.33,.24,.138)*gloss*sh;
  }
 }
 if(k==0&&dst>234.&&distance(tint.rgb,vec3(69,90,97)/255.)<.006)discard;
 if(k!=13&&k!=17&&k!=18)c=controlColor(c);
 if(climate==3){
  // 保留车漆的固有色，用两侧不同色温的补光勾勒车身。
  if(k==16){
   float side=smoothstep(-.62,.62,dot(N,vec3(-ray.y,ray.x,0)));
   vec3 rim=mix(vec3(.02,.68,1.),vec3(1.,.085,.48),side);
   c+=bodyTone*(.28+.14*skyF)+rim*(.064+.31*fres+.115*pow(max(0.,dot(N,normalize(vec3(.12,.67,.74)))),8.));
  }
  if(k==17||k==18)c+=vec3(.34,.045,.055);
  if(k==5)c+=tint.rgb*.91;
  if(k==1||k==8){
   vec2 idx=uv*(k==1?vec2(.265,.253):vec2(.38,.295));
   vec2 section=floor(idx);
   float random=fract(sin(dot(section,vec2(7.19,29.31)))*1524.);
   float mask=k==1?.84:(1.-smoothstep(.50,.61,fract(idx.x)))*(1.-smoothstep(.47,.57,fract(idx.y)))*.55;
   vec3 glow=mix(vec3(1.,.64,.3),vec3(.37,.735,1.),step(.78,random));
   if(curtainWall)c+=vec3(.049,.047,.033)*(1.+.35*sin(p.z*1.83));
   else if(random>.43){
    if(renewed==1&&k==1&&p.y>-127.&&p.y<42.&&abs(p.x)<149.){
     glow=mix(vec3(1.,.733,.471),vec3(.832,.883,.971),smoothstep(.54,.86,random));
     mask*=p.y> -8.?.53:.92;
    }
    c+=glow*mask*(.42+.47*random);
   }
  }
  if((k==7||k==4||k==0||k==3||k==21)&&dst<118.){
   vec3 glow=vec3(0.);
   for(int j=0;j<24;j++){
    vec3 q=p-lamps[j];
    float r2=dot(q,q);
    if(r2>231.)continue;
    vec3 tintL=j%2==0?vec3(.018,.59,1.):vec3(1.,.037,.304);
    float span=max(0.,1.-r2/231.);
    float attenuation=span*span*8./(9.+r2);
    glow+=tintL*attenuation;
   }
   c+=glow*(k==7?(.25+wet*.16+noise.r*.14):.21);
  }
  if(k==7&&dst<35.){
   for(int j=0;j<count;j++){
    vec3 q=p-blobs[2*j];vec2 h=blobs[2*j+1].xy;
    vec2 b=vec2(dot(q.xy,h)*.48,dot(q.xy,vec2(-h.y,h.x)));
    c+=vec3(.036,.126,.211)*exp(-dot(b,b)*.66-abs(q.z)*1.14)*.27;
   }
  }
 }
 if(climate>0&&k==7&&dst<95.){
  vec3 lamp=vec3(0.);
  for(int j=0;j<count;j++){
   vec3 d=p-blobs[j*2];if(abs(d.z)>5.)continue;
   vec2 dir=blobs[2*j+1].xy;
   float along=dot(dir,d.xy),side=abs(dot(vec2(dir.y,-dir.x),d.xy));
   // 两枚近光灯在中距离相叠，随距离和路面粗糙度柔化明暗交界。
   float cone=1.-smoothstep(.47,1.,abs(side-.69)/max(.001,.53+along*.22));
   float lead=smoothstep(1.96,3.82,along)*(1.-smoothstep(5.,climate==3?34.:23.,along));
   if(climate==3){
    float aperture=.46+max(0.,along)*.185;
    cone=exp(-1.38*pow(abs(side-.83)/aperture,2.));
    lead=smoothstep(2.,5.7,along)*(1.-smoothstep(5.,30.,along))*(.81+.19*rough+.10*noise.r);
   }
   float tail=smoothstep(2.,2.58,-along)*(1.-smoothstep(2.7,8.,-along));
   float spec=exp(-4.*abs(side-.67)+noise.r*1.23);
   if(j==0&&along<0.)lamp+=flameLight*(.25+wet*.48)*tail*exp(-.81*side*side-.47*abs(d.z))*(.81+.23*noise.r);
   lamp+=vec3(.67,.766,.85)*cone*lead*.34+vec3(.9,.073,.039)*tail*spec*(.15+.55*wet);
  }
  c+=lamp*(climate==1?.78:climate==3?1.09:1.);
  if(climate==2)c+=vec3(.23,.177,.098)*pow(max(0.,sin(p.x*.11+p.y*.101)),14.)*wet;
 }
 if(climate==2&&k==1){
  vec2 win=floor(uv*vec2(.18,.256));
  float t=fract(sin(dot(win,vec2(13.17,39.52)))*1953.18);
  if(t>.61)c=mix(c,vec3(1.,.687,.37),(.53+.24*t)*(.94+.06*sin(uv.x*9.)));
 }
 if(renewed==1&&climate==3){
  if(k==5&&abs(p.x)<13.&&p.z>26.&&abs(p.y-11.8)<.3)c+=vec3(.93,.307,.219);
  if(p.y> -8.&&p.y<25.&&abs(p.x)<82.&&p.z>18.&&p.z<26.){
   float eave=abs(p.x)>26.?24.25:25.62;
   c+=vec3(.495,.337,.156)*exp(-.73*abs(p.z-eave))*(.78+.22*cos(p.x*2.68));
  }
  if(ground&&p.y<7.&&p.y> -132.){
   float u=p.x+.73*sin(p.y*2.)+noise.r;
   c+=vec3(.264,.008,.006)*exp(-.007*u*u)*(.65+.37*noise.g)*smoothstep(-132.,-36.,p.y);
  }
 }
 if(warmEdge)c=mix(c,tint.rgb*(climate==3?1.49:1.),climate>=2?.94:.37);
 if(terracotta&&climate>=2)c+=vec3(.115,.038,.012)*(.6+.4*skyF);
 if(climate==2&&k==5)c+=tint.rgb*.29;
 // 地下拱顶的冷白灯会在沥青上漫反射，保留车漆和路肩对比度。
 float covered=1.-smoothstep(-6.5,-.5,p.z);
 if(covered>0.&&k!=13&&k!=5){
  vec3 roofLight=vec3(.54,.68,.92);
  float key=.64+.18*abs(N.z);
  if(k==16)c+=bodyTone*.35*covered;
  else if(k!=17&&k!=18&&k!=12)c+=covered*(tint.rgb*roofLight*key+vec3(.028,.041,.067))*(k==7?.41:.58);
 }
 float fog=1.-exp((-foggy()*dst-.000004*dst*dst)*haze);
 if(dayCampus()&&cloudId==0){
  vec3 distanceHue=hourId==2?vec3(.618,.723,.819):mist();
  c=mix(c,distanceHue,fog*.91);
  c=mix(c,vec3(.089,.173,.213)+c*.694,.11*(1.-sh));
 }else c=mix(c,mist(),fog);
 c=mix(vec3(dot(c,vec3(.25,.61,.14))),c,.894);
 if(climate!=1&&climate!=3)c+=vec3(.195,.108,.054)*pow(max(0.,dot(ray,light)),10.);
 c=max(c-.033,vec3(0.));
 c=1.078*c+.012+vec3(.009,.016,.023)*(1.-smoothstep(.08,.48,c.g));
 c=min(c,vec3(.775))+.225*(1.-exp(-max(c-.775,vec3(0.))*4.45));
 if(k==7)c*=1.-contact20*vec3(.965,.954,.917);
 if(k==16||k==12)c+=showGlow*(.07+.24*fres)*(.5+.5*abs(N.x));
 if(festival23==1){
   vec3 rim=mix(vec3(.07,.73,1.),vec3(1.,.078,.38),.5+.5*sin(.13*p.y+.04*p.x+filmTime*1.7));
   c+=rim*(.033+.267*pow(1.-abs(dot(normalize(n),normalize(ray))),3.))*(.67+.29*cos(p.y*.17+filmTime));
 }
 if(ghostAlpha>0.)frag=ghostSurface(c,dot(ray,N));
 else frag=vec4(c,windowPass==1?.64:1.);
})gl";
GLuint program;
struct Batch{V mid;float rad;int start,count;};
vector<Batch> batches;
GLuint campus,atlas,rollingStock;
int stockCount=0;
struct SpecialMesh{
 GLuint buf=0;int count=0;
 void load(string name){
  auto raw=readFile<char>(name+".bin");memcpy(&count,raw.data(),4);
  if(count<3||raw.size()!=28+size_t(count)*20)throw runtime_error(name);
  if(!buf)glGenBuffers(1,&buf);
  glBindBuffer(GL_ARRAY_BUFFER,buf);glBufferData(GL_ARRAY_BUFFER,raw.size()-28,raw.data()+28,GL_STATIC_DRAW);glBindBuffer(GL_ARRAY_BUFFER,0);
 }
 void show()const{
  glBindBuffer(GL_ARRAY_BUFFER,buf);glVertexPointer(3,GL_FLOAT,20,0);glNormalPointer(GL_BYTE,20,(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,20,(void*)16);
  glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
  glDrawArrays(GL_TRIANGLES,0,count);
  glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glBindBuffer(GL_ARRAY_BUFFER,0);
 }
} ats,patrol,atsWheel,civil,officer,tank,district;
void railGeometry(){
 if(!ats.buf){ats.load("ats-body");patrol.load("patrol");atsWheel.load("ats-rim");civil.load("driver");officer.load("officer");tank.load("tank");}
 auto raw=readFile<char>("rail-train.bin");
 memcpy(&stockCount,raw.data(),4);
 if(stockCount<3||raw.size()!=28+size_t(stockCount)*20)throw runtime_error("rail train");
 if(!rollingStock)glGenBuffers(1,&rollingStock);
 glBindBuffer(GL_ARRAY_BUFFER,rollingStock);glBufferData(GL_ARRAY_BUFFER,raw.size()-28,raw.data()+28,GL_STATIC_DRAW);glBindBuffer(GL_ARRAY_BUFFER,0);
}
int uni(const char*k){return glGetUniformLocation(program,k);}
void mode(int m){glUniform1i(uni("mode"),m);}
GLuint tex(int unit,int w,int h,int fmt,int type,int store,void*data,bool mip=false){
 glActiveTexture(GL_TEXTURE0+unit);GLuint t;glGenTextures(1,&t);glBindTexture(GL_TEXTURE_2D,t);
 glTexImage2D(GL_TEXTURE_2D,0,store,w,h,0,fmt,type,data);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,mip?GL_LINEAR_MIPMAP_LINEAR:GL_LINEAR);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 if(mip)glGenerateMipmap(GL_TEXTURE_2D);return t;
}
GLuint solar=0,zenith=0,reflection=0,frameImage=0;
bool filmFX=true;
bool reflections=true;
int rw=0,rh=0;
float planeZ=0;
bool baking=false;
int cells=0;
GLuint cubeSets[2]={},facades=0,stageProbe33=0;
int facadeSize=0;
V upwards=Z;
#ifdef CHIJING_RETAIL
namespace Venues32 {
 void init();
 void build(int);
 void draw(bool,float,float,float,V,V);
}
unsigned sceneSerial32=0;
#endif
void switchWorld(int index){
 // 同样的中心线可能有两个完整的场景。切图时一并切换阴影、车漆反射和后视镜缓存。
 ++sceneSerial32;
 bool coastal=newVenue(index)&&!chapter&&!sortie&&!eraPage;
 glUseProgram(program);glUniform1i(uni("coast33"),coastal);
 if(coastal){
  readRoute(index);Venues32::build(course);
  glUseProgram(program);glActiveTexture(GL_TEXTURE0);Guard31::glCheck("生成山海场地 "+to_string(index));return;
 }
 if(chapter){station.read();railGeometry();}else{readRoute(index);if(!district.buf)district.load("district20");}index=course;
 string path=chapter?"rail-":pathKey();
 if(!chapter&&!fieldMap()){
 cells=min(336,(N+9)/10);
 if(!baking)for(int era=0;era<2;era++){
  auto &cubes=cubeSets[era];
  auto raw=readFile<char>(path+(era?"red-probes.bin":"probes.bin"));
  // 每个位置使用六张完整分辨率的反射面，拒绝误用旧缩略数据。
  constexpr int side=128;
  if(raw.size()!=size_t(cells)*6*side*side*3)throw runtime_error("Light probe count");
  glActiveTexture(GL_TEXTURE9);if(!cubes)glGenTextures(1,&cubes);
  glBindTexture(GL_TEXTURE_CUBE_MAP_ARRAY,cubes);
  glTexImage3D(GL_TEXTURE_CUBE_MAP_ARRAY,0,GL_RGB8,side,side,cells*6,0,GL_RGB,GL_UNSIGNED_BYTE,raw.data());
  glGenerateMipmap(GL_TEXTURE_CUBE_MAP_ARRAY);
  glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
  glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
 }
 auto skin=readFile<char>(index>=13?"renewal-comet.bin":index==11?"renewal-hall.bin":"renewal.bin");
 if(skin.size()%60)Guard31::invalid("renewal*.bin","立面顶点数据被截断");
 if(!facades)glGenBuffers(1,&facades);
 glBindBuffer(GL_ARRAY_BUFFER,facades);glBufferData(GL_ARRAY_BUFFER,skin.size(),skin.data(),GL_STATIC_DRAW);
 facadeSize=int(skin.size()/20);
 if(solar){glDeleteTextures(1,&solar);glDeleteTextures(1,&zenith);}
 solar=tex(2,8192,8192,GL_RED,GL_UNSIGNED_SHORT,GL_R16,readFile<char>(path+"sun.bin").data());
 zenith=tex(3,4096,4096,GL_RED,GL_UNSIGNED_SHORT,GL_R16,readFile<char>(path+"height.bin").data());
 }
 auto scene=path+(fieldMap()?"ravine.bin":"campus.bin");
 auto raw=readFile<char>(scene);
 vector<Batch> nextBatches;
 size_t size=Guard31::compactChunks(raw,scene,fieldMap(),[&](V a,V b,int start,int n){
  nextBatches.push_back({(a+b)*.5f,(b-a).len()*.5f,start,n});
 });
 batches.swap(nextBatches);
 // 只在运行时填充路面顶点预留的一个字节。两端横向坐标供沥青磨损和路侧积尘使用。
 if(!chapter&&!fieldMap())for(size_t i=0;i+60<=size;i+=60){
  auto ptr=raw.data()+i;
  if(ptr[19]!=7||ptr[16]!=68||ptr[17]!=73||ptr[18]!=80)continue;
  V start;memcpy(&start,ptr,12);
  for(int j=0;j<3;j++){V point;memcpy(&point,ptr+20*j,12);ptr[15+20*j]=(point-start).len()>7?120:-120;}
 }
 if(!campus)glGenBuffers(1,&campus);
 glBindBuffer(GL_ARRAY_BUFFER,campus);glBufferData(GL_ARRAY_BUFFER,size,raw.data(),GL_STATIC_DRAW);glBindBuffer(GL_ARRAY_BUFFER,0);glActiveTexture(GL_TEXTURE0);
 Guard31::glCheck("载入赛道 "+scene);
}
void prepare(){
 program=glCreateProgram();
 for(int i:{0,1}){
  auto sh=glCreateShader(i?GL_FRAGMENT_SHADER:GL_VERTEX_SHADER);auto src=i?fsSrc:vsSrc;
  glShaderSource(sh,1,&src,0);glCompileShader(sh);int ok;glGetShaderiv(sh,GL_COMPILE_STATUS,&ok);
  if(!ok){char log[4000];glGetShaderInfoLog(sh,4000,0,log);throw runtime_error(log);}glAttachShader(program,sh);
 }
 glLinkProgram(program);int ok;glGetProgramiv(program,GL_LINK_STATUS,&ok);if(!ok)throw runtime_error("Shader link failed");glUseProgram(program);
 glUniform1i(uni("probes"),9);glUniform1i(uni("sky"),1);glUniform1i(uni("sun"),2);glUniform1i(uni("top"),3);glUniform1i(uni("grain"),4);
 tex(1,2048,1024,GL_RGB,GL_UNSIGNED_BYTE,GL_RGB8,readFile<char>("sky.bin").data(),true);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 glUniform1i(uni("loam"),12);
 tex(12,1536,1536,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,readFile<char>("soil22.bin").data(),true);
 Guard31::anisotropy(8.f);
 tex(4,1024,1024,GL_RGB,GL_UNSIGNED_BYTE,GL_RGB8,readFile<char>("grain.bin").data(),true);
 glUniform1i(uni("surface"),5);glUniform1i(uni("normals"),6);glUniform1i(uni("trees"),7);glUniform1i(uni("pool"),8);
 tex(5,4096,4096,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,readFile<char>("surface.bin").data(),true);
 Guard31::anisotropy(8.f);
 tex(6,4096,4096,GL_RG,GL_UNSIGNED_BYTE,GL_RG8,readFile<char>("normal.bin").data(),true);
 Guard31::anisotropy(4.f);
 tex(7,2048,2048,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,readFile<char>("twigs.bin").data(),true);
 glUniform1i(uni("frameImage"),10);glUniform1i(uni("signage"),0);
 frameImage=tex(10,1,1,GL_RGB,GL_UNSIGNED_BYTE,GL_RGB8,nullptr,true);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 reflection=tex(8,1,1,GL_RGB,GL_UNSIGNED_BYTE,GL_RGB8,nullptr);
 atlas=tex(0,4096,8192,GL_ALPHA,GL_UNSIGNED_BYTE,GL_ALPHA8,readFile<char>("ui.bin").data(),true);
 glEnable(GL_MULTISAMPLE);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthFunc(GL_LEQUAL);
#ifdef CHIJING_RETAIL
 glUniform1i(uni("venueDepth"),11);glUniform1i(uni("rearImage32"),15);glUniform1i(uni("navImage32"),14);
 Venues32::init();glUseProgram(program);glActiveTexture(GL_TEXTURE0);
#endif
}
void develop(float factor){
 if(!filmFX)return;
 glActiveTexture(GL_TEXTURE10);
 static int lastW=0,lastH=0;
 if(W!=lastW||H!=lastH){glTexImage2D(GL_TEXTURE_2D,0,GL_RGB8,W,H,0,GL_RGB,GL_UNSIGNED_BYTE,nullptr);lastW=W;lastH=H;}
 glCopyTexSubImage2D(GL_TEXTURE_2D,0,0,0,0,0,W,H);
 glGenerateMipmap(GL_TEXTURE_2D);glActiveTexture(GL_TEXTURE0);
 glUseProgram(program);mode(30);glUniform1f(uni("rush"),factor);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glDisable(GL_DEPTH_TEST);glDisable(GL_BLEND);
 glBegin(GL_QUADS);glVertex2f(-1,-1);glVertex2f(1,-1);glVertex2f(1,1);glVertex2f(-1,1);glEnd();
 glUseProgram(0);
}
void vertex(V a){glVertex3fv(&a.x);}
void stripLights();
int activeHour();int raceWeather();
#include "surface22.h"
#ifdef CHIJING_RETAIL
#include "venues32.h"
#endif
void look(float fovy,float shift=0,float roll=0,bool mirror=false,float clearNear=.215f){
 bool enabled=!baking&&!may22&&reflections&&!(chapter&&station.museum())&&!overview&&eye.z>planeZ+.3;
 if(!mirror&&enabled){
  rw=max(1,W/2);rh=max(1,H/2);
  V pos=eye,target=aim;eye.z=2*planeZ-eye.z;aim.z=2*planeZ-aim.z;
  look(fovy,shift,-roll,true);
  glActiveTexture(GL_TEXTURE8);
  static int oldW=0,oldH=0;
  if(oldW!=rw||oldH!=rh){glTexImage2D(GL_TEXTURE_2D,0,GL_RGB8,rw,rh,0,GL_RGB,GL_UNSIGNED_BYTE,0);oldW=rw;oldH=rh;}
  glCopyTexSubImage2D(GL_TEXTURE_2D,0,0,0,0,0,rw,rh);
  glActiveTexture(GL_TEXTURE0);eye=pos;aim=target;
 }
 glUseProgram(program);glUniform1i(uni("mirrored"),mirror);glUniform1i(uni("rescueMode"),may22);
 glUniform1i(uni("fieldRun"),fieldMap()?course-22:0);glUniform1i(uni("renewed"),!chapter&&!fieldMap()&&currentCampus());glUniform1i(uni("railway"),chapter);glUniform1f(uni("aquarium"),chapter&&station.museum()?station.tail:0);
 if(!baking){glActiveTexture(GL_TEXTURE9);glBindTexture(GL_TEXTURE_CUBE_MAP_ARRAY,onStage33()?stageProbe33:cubeSets[currentCampus()]);glActiveTexture(GL_TEXTURE0);}
 glUniform1i(uni("festival23"),course==26&&!chapter&&!eraPage);glUniform1f(uni("filmTime"),clockT);glUniform1f(uni("level"),planeZ);glUniform3f(uni("screen"),W,H,enabled?1:0);
 glViewport(0,0,mirror?rw:W,mirror?rh:H);
 glClearColor(.72,.83,.92,1);glClear(GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();
 float nearZ=overview?32.f:clearNear;
 float h=nearZ*tanf(fovy*D*.5f),w=h*W/H;
 glFrustum(-w*(1+shift),w*(1-shift),-h,h,nearZ,may22?12000:1800);
 view=(aim-eye).unit();V r=view.cross(upwards).unit(),u=r.cross(view);
 float m[]={r.x,u.x,-view.x,0,r.y,u.y,-view.y,0,r.z,u.z,-view.z,0,-eye.dot(r),-eye.dot(u),eye.dot(view),1};
 glRotatef(roll,0,0,1);glMultMatrixf(m);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glUseProgram(program);glUniform1f(uni("haze"),overview?.115f:1.f);glUniform3f(uni("eye"),eye.x,eye.y,eye.z);mode(9);
 glDisable(GL_DEPTH_TEST);glDisable(GL_BLEND);glBegin(GL_QUADS);
 for(int i:{-1,1})vertex(eye+view*80+r*(320.f*i)-u*160);
 for(int i:{1,-1})vertex(eye+view*80+r*(320.f*i)+u*160);
 glEnd();glEnable(GL_DEPTH_TEST);
 if(onStage33())Venues32::draw(mirror,shift,w/nearZ,h/nearZ,r,u);
 else {
 glEnable(GL_SAMPLE_ALPHA_TO_COVERAGE);glUniform1i(uni("terrain"),1);
 mode(0);glBindBuffer(GL_ARRAY_BUFFER,campus);glVertexPointer(3,GL_FLOAT,20,0);glNormalPointer(GL_BYTE,20,(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,20,(void*)16);
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
 glTexCoordPointer(2,GL_SHORT,20,(void*)14);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 if(!chapter||!station.museum())for(auto&b:batches){
  if(eraPage)continue;
  V d=b.mid-eye;float z=d.dot(view);
  if(mirror&&z-b.rad>175)continue;
  if(z<-b.rad||fabsf(d.dot(r)+shift*z*w/nearZ)>max(z,0.f)*w/nearZ+b.rad*2.7||fabsf(d.dot(u))>max(z,0.f)*h/nearZ+1.6*b.rad)continue;
  glDrawArrays(fieldMap()?GL_QUADS:GL_TRIANGLES,b.start,b.count);
 }
 glDisableClientState(GL_TEXTURE_COORD_ARRAY);glDisable(GL_SAMPLE_ALPHA_TO_COVERAGE);glUniform1i(uni("terrain"),0);
 relief22.draw(r,u,w/nearZ,h/nearZ);
 if(chapter&&!station.museum()){
  glPushMatrix();glTranslatef(16,station.train(railTime),0);
  glBindBuffer(GL_ARRAY_BUFFER,rollingStock);glVertexPointer(3,GL_FLOAT,20,0);
  glNormalPointer(GL_BYTE,20,(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,20,(void*)16);
  glDrawArrays(GL_TRIANGLES,0,stockCount);glPopMatrix();
 }else if(!eraPage&&!chapter&&!fieldMap()&&currentCampus()){
  glBindBuffer(GL_ARRAY_BUFFER,facades);glVertexPointer(3,GL_FLOAT,20,0);
  glNormalPointer(GL_BYTE,20,(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,20,(void*)16);
  glDrawArrays(GL_TRIANGLES,0,facadeSize);
 }
 glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glBindBuffer(GL_ARRAY_BUFFER,0);
 if(!eraPage&&!fieldMap()&&!chapter&&activeHour()>=1&&activeHour()<=3&&raceWeather()!=3)district.show();
 }
 if(!baking&&!overview&&!chapter&&!sortie&&!eraPage)stripLights();
}
// 在行车高度按弧长采集六面环境，图像行顺序与 OpenGL 立方体一致。
void captureProbes(){
 W=H=128;reflections=false;
 V dir[]={{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
 V up[]={{0,-1,0},{0,-1,0},{0,0,1},{0,0,-1},{0,-1,0},{0,-1,0}};
 vector<unsigned char> pixels(3*128*128);
 ofstream file("data/"+pathKey()+(redCampus?"red-probes.bin":"probes.bin"),ios::binary);
 for(int j=0;j<cells;j++){
  float s=j*float(N)/cells;
  float h=1.24f;
  if(auto g=currentGap(s)){float t=(s-g->start)/g->length;h+=4*g->height*t*(1-t);}
  eye=road(s).pos(0,h);
  for(int k=0;k<6;k++){
   aim=eye+dir[k];upwards=up[k];look(90);
   glReadPixels(0,0,128,128,GL_RGB,GL_UNSIGNED_BYTE,pixels.data());
   file.write((char*)pixels.data(),pixels.size());
  }
 }
 report<<cells<<" probes GL "<<glGetError()<<endl;
}
