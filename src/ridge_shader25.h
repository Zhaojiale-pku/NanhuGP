// 拉力赛独立着色器。保持引擎公共的天空与噪声纹理单元。
const char*rvs=R"glsl(#version 400 compatibility
out vec3 P,N,loc;out vec4 col;out float worksAO25;
uniform int group25;
#ifdef RIDGE32
uniform float time25;
#endif
uniform vec3 eye25;
void main(){
 worksAO25=clamp(gl_MultiTexCoord0.x/32767.,0.,1.);
 loc=gl_Vertex.xyz;P=(gl_ModelViewMatrix*gl_Vertex).xyz;
 N=group25==2?gl_NormalMatrix*gl_Normal:gl_Normal;
 // 在相机相对坐标里做投影，避免二十多公里处路牌与薄面深度相互穿插。
#ifdef RIDGE32
 if(group25==1){
  int id=int(gl_Color.a*255.+.5);
  if(id==10){
   float phi=.742*time25+.013*gl_Normal.x;
   vec2 edge=P.yz-gl_Normal.yz;
   P.yz=gl_Normal.yz+mat2(cos(phi),sin(phi),-sin(phi),cos(phi))*edge;
   N=vec3(1,0,0);
  }
  if(id==7){
   float swing=sin(.83*P.x+.21*P.y+time25*2.34)+.31*sin(1.61*P.y+time25*3.10);
   P.xy+=vec2(.043,.021)*swing*(1.-gl_Normal.y);
  }
 }
#endif
 gl_Position=gl_ProjectionMatrix*vec4(P-eye25,1);
 col=gl_Color;
})glsl";
const char*rfs=R"glsl(#version 400 compatibility
in vec3 P,N,loc;in vec4 col;out vec4 pix;
in float worksAO25;
uniform int workshop25;
)glsl"
#include "works_uv.h"
R"glsl(
uniform sampler2D cloud25,stone25,noise25,decal25,soil26,brush26;
uniform vec3 eye25,car25,dir25,origin27;
uniform sampler2D depth27;
uniform int lit27,wreck28;
#ifdef RIDGE32
uniform int livery32;
#endif
uniform int group25,stage25;
uniform float time25,mud25,stop25,ghost25,ghostOpacity25;
const vec3 haze=vec3(.78,.806,.813);
float sat(float x){return clamp(x,0.,1.);}
float noise(vec2 x){return texture(noise25,x).g;}
vec3 sun(){return normalize(stage25==3?vec3(.914,.42,.358):stage25==0?vec3(.64,.59,.47):stage25==1?vec3(-.23,.72,.49):vec3(1.,.18,.155));}
float rockShade(vec3 p,vec3 n){
 if(lit27==0)return 0.;
 vec3 l=sun(),u=normalize(cross(l,vec3(0,0,1))),v=cross(l,u);
 vec3 d=p-origin27;
 vec2 uv=vec2(dot(d,u),dot(d,v))/384.;
 float edge=1.-smoothstep(.37,.493,max(abs(uv.x),abs(uv.y)));
 if(edge<.001)return 0.;
 float z=.5-dot(d,l)/1120.;
 float bias=.045+.139*(1.-abs(dot(n,l)));
 float shadow=0.;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
  float oc=(z-texture(depth27,uv+.5+vec2(i,j)*.79/3072.).r)*1120.;
  shadow+=smoothstep(bias,bias+.21,oc);
 }
 return shadow*edge/9.;
}
vec3 air(vec3 V){
 float l=max(dot(sun(),V),0.);
#ifdef RIDGE32
 if(stage25==0)return mix(vec3(.668,.777,.808),vec3(.976,.885,.721),pow(l,8.));
 if(stage25==1)return mix(vec3(.613,.687,.768),vec3(.86,.89,.89),pow(l,4.));
 if(stage25==2)return mix(vec3(.729,.472,.393),vec3(1.18,.76,.397),pow(l,6.));
#endif
 return stage25==2?mix(vec3(.77,.612,.499),vec3(1.13,.795,.488),pow(l,7.)):haze+vec3(.15,.112,.066)*pow(l,12.);
}
vec3 sky(vec3 V){
 vec3 L=sun();float u=atan(V.y,V.x)*.159155+.5;
 vec3 c=textureLod(cloud25,vec2(u,.53+asin(clamp(V.z,-1.,1.))*.309),0.).rgb;
 float l=max(dot(L,V),0.);
 float cum=smoothstep(.53,.92,c.r);
 vec3 blue=mix(vec3(.68,.79,.855),vec3(.148,.363,.576),sat(V.z*1.43));
 if(stage25==3)blue=mix(vec3(.85,.835,.775),vec3(.138,.321,.477),sat(V.z*1.55));
 if(stage25==2)blue=mix(vec3(1.,.713,.497),vec3(.204,.328,.477),sat(V.z*1.78));
 vec3 cloud=stage25==2?vec3(1.,.814,.669):vec3(.98,.978,.97);
 cloud*=mix(vec3(.643,.706,.754),vec3(1.04,1.01,.99),smoothstep(.658,.949,c.r));
#ifdef RIDGE32
 if(stage25==0){
  blue=mix(vec3(.71,.825,.86),vec3(.116,.377,.511),sat(V.z*1.83));
  cloud*=vec3(1.03,.976,.864);
 }else if(stage25==1){
  blue*=vec3(.63,.736,.832);
  cloud*=vec3(.745,.793,.87);
  cum=.36+.64*cum;
 }else if(stage25==2){
  blue=mix(vec3(.981,.557,.346),vec3(.227,.242,.388),sat(V.z*1.59));
  cloud=mix(vec3(.359,.287,.338),vec3(1.136,.685,.365),smoothstep(.616,.945,c.r));
 }
#endif
 vec3 airColor=mix(blue,cloud,cum*.888);
 airColor=mix(air(V),airColor,smoothstep(-.04,.19,V.z));
 airColor+=vec3(1.,.8,.46)*(.068*pow(l,10.)+.24*pow(l,143.)+.51*pow(l,1040.)+.9*pow(l,12500.));
#ifdef RIDGE32
 if(stage25==2)airColor+=vec3(1.,.372,.095)*(.116*pow(l,17.)+.112*pow(l,371.));
#endif
 return airColor;
}
float soft(vec2 q){return texture(stone25,q).a;}
// 四组真实地表采样，保留未取余的梯度，消除远处纹理摩尔纹。
vec4 field26(vec2 p,vec2 tile){
 vec2 u=fract(p)*.988+.006;
 return textureGrad(soil26,(tile+u)*.5, dFdx(p)*.5,dFdy(p)*.5);
}
float luma26(vec3 c){return dot(c,vec3(.29,.59,.12));}
float rand(vec2 p){return fract(52.982*fract(dot(p,vec2(.06711,.00584))));}
void main(){
 vec3 D=normalize(P-eye25),L=sun(),c=col.rgb;
 int id=int(col.a*255.+.5);
 float dist=distance(P,eye25),alpha=1.;
 vec3 sunlight=stage25==2?vec3(1.17,.812,.52):stage25==1?vec3(.964,.978,.997):vec3(1.08,1.,.86);
 if(group25==0)c=sky(D);
 if(group25==1){
  vec2 p=P.xy;
  vec3 n=normalize(cross(dFdx(P),dFdy(P)));if(n.z<0.)n=-n;
  vec4 sample1=texture(stone25,p*.263);
  vec2 slope=sample1.rg-.5;
  float fine=sample1.b-.5,wide=soft(p*.07)-.5;
  float shade=1.;
  if(id==2||id==3)n=normalize(N);
  if(id==1){
   float x=N.x,s=N.y,w=N.z;
   float grit=texture(stone25,vec2(x*.31,s*.055)).b;
   float rut=abs(abs(x+.085*sin(s*.14)+.037*sin(s*.4))-.812);
   float lane=abs(abs(x)-2.25);
   float tire=(1.-smoothstep(.075,.34,rut))+.46*(1.-smoothstep(.05,.27,lane));
   float edge=smoothstep(w-.52,w+.75,abs(x)+.26*sample1.a+.18*grit);
   float ripple=.043*sin(s*14.+4.*grit)*sat(1.-dist*.019);
   vec4 grains=field26(vec2(x*.216,s*.147),vec2(1,1));
   float track=texture(stone25,vec2(x*.68,s*.011)).b-.5;
   vec3 base=stage25==1?vec3(.45,.405,.373):vec3(.558,.462,.355);
   base*=.84+.44*luma26(grains.rgb)+.40*(grains.a-.5);
   base+=vec3(.19,.178,.164)*(grains.r-.48);
#ifdef RIDGE32
   float wet=sat(2.*col.g-1.);
   float mud=col.g<=.50?min(1.,2.*col.g):0.;
   if(stage25==2)base*=vec3(1.07,.94,.836);
   if(stage25==0)base*=vec3(.883,.916,.953);
#else
   float wet=col.g;
#endif
   float loose=col.r;
   base=mix(base,vec3(.468,.421,.367),loose);
   c=base*(.966+fine*(.59+.42*loose)+wide*.25+.15*sample1.a+track*.41+ripple*.35-.137*tire-.296*edge+.129*(soft(vec2(x*.48,s*.009))-.5));
#ifdef RIDGE32
   vec3 vergeTint=stage25==0?vec3(.327,.375,.209):stage25==1?vec3(.381,.358,.305):
                          stage25==2?vec3(.584,.421,.206):vec3(.437,.396,.256);
   float soil=soft(p*.027);
   c=mix(c,vergeTint*(.73+sample1.a*.33+fine*.483+.26*soil),smoothstep(w+.41,w+1.62,abs(x)+fine+.21*soil)*.92);
#else
   c=mix(c,vec3(.425,.401,.229)*(.81+sample1.a*.39+fine*.483),smoothstep(w+.48,w+1.48,abs(x)+fine)*.89);
#endif
   if(stage25==3&&col.b>.003&&col.b<.386){
    float left=step(.19,col.b);
    float w27=sat((255.*col.b-64.*left)/29.);
    float wall=w+mix(x,-x,left);
    float occlusion=(1.-smoothstep(-1.5,2.2,wall))*.33;
    float penumbra=1.-smoothstep(.0,1.8,wall-1.5-1.35*sin(s*.064)-.67*sin(s*.26)-wide);
    shade*=1.-w27*(occlusion+.092*penumbra);
    c=mix(c,vec3(.414,.347,.296)*(1.+.69*fine+.4*wide),w27*smoothstep(w-.04,w+1.,abs(x)));
   }
   if(col.b>.5&&abs(x)<3.7)c=vec3(.413,.344,.264)*(.85+.25*grit-.34*step(.95,fract(s*4.3))+.27*track);
   n=normalize(n+vec3(slope*(.33+.25*loose),0));
#ifdef RIDGE32
   if(mud>.016){
    // 干结块、车辙和积水分区反射。边缘噪声锚定到路桩，视角变化不会游移。
    vec2 roadUV=vec2(x,s);
    float brown=soft(roadUV*vec2(.21,.016));
    float trench=smoothstep(.04,.88,tire);
    float earth=sat(mud*(1.02+.36*(brown-.5)+.62*trench));
    vec3 soil=mix(vec3(.252,.193,.146),vec3(.131,.105,.084),trench);
    soil*=.86+.44*brown+.52*fine+.30*(grains.a-.5);
    float water=earth*smoothstep(.39,.69,brown*.56+trench*.33+grit*.26+wide*.33);
    vec3 pebble=normalize(n+vec3(slope*(.21+.7*earth),0.));
    vec2 rippleMap=texture(stone25,roadUV*vec2(.36,.098)+time25*vec2(.034,.009)).rg-.5;
    vec3 waterN=normalize(vec3(rippleMap*.052+.042*slope,1.));
    vec3 ray=reflect(D,waterN);
    float facing=pow(1.-max(.0,dot(-D,waterN)),3.);
    vec3 mirror=sky(ray)*(.26+.59*facing)+vec3(1.,.846,.569)*.95*pow(max(dot(ray,L),0.),160.);
    c=mix(c,mix(soil,mirror,water),earth);
    n=mix(pebble,waterN,water);
   }
#endif
   if(wet>.02){
    vec3 wave=normalize(vec3(.065*slope,1));vec3 r=reflect(D,wave);
    c=mix(c,c*.41+sky(r)*(.25+.51*pow(1.-abs(D.z),6.)),wet*.96);
   }
   if(stage25==3&&col.b>.003&&col.b<.386)shade*=1.-.12*smoothstep(w+.45,w+1.28,abs(x)+.43*wide);
   else if(abs(x)>w+.6&&abs(x)<w+1.04)shade*=.71;
   vec3 delta=P-car25;
   vec2 q=vec2(dot(delta,dir25),dot(delta,vec3(-dir25.y,dir25.x,0.)));
   float cover=length(max(abs(q)-vec2(1.45,.58),vec2(0.)));
   shade*=1.-.78*(1.-smoothstep(.18,.81,cover))*sat(1.-abs(delta.z)*.5);
   vec2 ls=vec2(dot(L,dir25),dot(L,vec3(-dir25.y,dir25.x,0.)));
   float lift=max(.0,-delta.z);
   vec2 offset=q+ls*min(5.8,(.58+lift)*.75/L.z);
   // 把阳光沿车高方向投到路面，保留轮胎下的深色接触区。
   float boxShadow=length(max(abs(offset)-vec2(1.85,.81),vec2(0)));
   vec2 roof=q+ls*min(6.1,(1.36+lift)*.78/L.z)+vec2(.33,0.);
   boxShadow=min(boxShadow,length(max(abs(roof)-vec2(1.21,.65),vec2(0))));
   shade*=1.-.41*(1.-smoothstep(.07,.38+lift*.17,boxShadow));
  }else if(id==2||id==3){
   vec2 g=p*.012;
   float wind=soft(p*.00146+vec2(.04*wide,.021*fine));
   float field=soft(p*.0035+.045*vec2(wind,wide));
   float season=stage25==0?.23:stage25==1?.58:stage25==2?.91:.41;
   float moisture=smoothstep(.17,.78,season*.38+wind*.39+field*.35+wide*.16-.075);
   float sunPatch=smoothstep(.31,.72,soft(p*.00037)*.82+.18*soft(p*.00098));
   float alt=P.z;
   if(id==3){
    // 雪线按真实山脊的海拔和坡向变化，背光面保留岩壁分层。
    vec2 q=(p+vec2(.41,.86)*alt);
    float crag=soft(q*.00112)+.42*soft(q*.0043)+.21*soft(q*.013)-.815;
    float snow=smoothstep(820.,1150.,alt+240.*n.z+175.*n.y+crag*590.-142.);
#ifdef RIDGE32
   vec2 scarf=p+vec2(.713,.463)*alt;
   float relief=(soft(scarf*.008)-.5)+.64*(soft(scarf*.016)-.5);
   float veins=soft(vec2(p.x+.54*p.y,alt-p.x*.217)*vec2(.013,.058));
   float glacier=soft(p*.0015+vec2(.13*relief,.04*veins));
   crag+=relief*.63+.24*(veins-.5);
   snow=smoothstep(805.,1240.,alt+316.*n.z+152.*n.y+crag*681.+glacier*200.-295.);
#endif
    float grazing=1.-n.z;
    vec3 cliff=mix(vec3(.394,.359,.315),vec3(.274,.257,.241),smoothstep(.065,.24,grazing+.24*crag));
    vec3 low=mix(vec3(.33,.346,.217),vec3(.498,.443,.297),wind);
    c=mix(low,cliff,smoothstep(55.,405.,alt+grazing*320.));
    c=mix(c,vec3(.985,.99,1.0),snow);
    c*=.90+.41*crag+.076*sunPatch;
#ifdef RIDGE32
   c*=.93+.25*(veins-.5)+.14*relief;
   c=mix(c,vec3(.308,.403,.478),.22*(1.-snow));
#endif
    n=normalize(n+vec3((vec2(wind,field)-.5)*.245,0.));
    shade=.95;
   }else{
    vec4 ar=field26(p*.0111,vec2(0));
    vec4 close26=field26(p*.227,vec2(1,0));
    vec4 strata=field26((p+vec2(.28,.7)*alt)*.067,vec2(0,1));
    float dry=sat(moisture*.85+(.47-ar.g)*.76+.038+.14*(soft(p*.035)-.5));
    vec3 fresh=stage25==2?vec3(.345,.318,.178):vec3(.248,.340,.175);
    vec3 straw=stage25==3?vec3(.666,.544,.345):vec3(.651,.538,.316);
#ifdef RIDGE32
    if(stage25==0){
     fresh=vec3(.242,.313,.208);straw=vec3(.548,.491,.286);
     dry=sat(dry*.76+.13+.24*(soft(p*.019)-.5));
    }
    if(stage25==1){fresh=vec3(.264,.308,.289);straw=vec3(.578,.511,.414);dry*=.86;}
    if(stage25==2){fresh=vec3(.402,.282,.173);straw=vec3(.758,.542,.216);}
#endif
    vec3 grass=mix(fresh,straw,dry);
    float grassV=luma26(ar.rgb)-.37;
    grass*=.976+grassV*.91+(ar.a-.5)*.32+wide*.27+.23*fine;
    grass+=vec3(.051,.042,.028)*(soft(p*.127)-.5);
    grass*=1.+(.62*(luma26(close26.rgb)-.6)+.425*(close26.a-.5))*(1.-smoothstep(19.,184.,dist));
    if(stage25==3){
     float fold=soft(vec2(P.x+.56*P.y,P.z+.13*P.x)*vec2(.018,.039));
     float cut=soft(vec2(P.y+.3*P.x,P.z+.3*P.x)*vec2(.027,.012));
     grass*=.93+.28*fold+.29*(cut-.5);
     n=normalize(n+vec3((fold-.48)*.46,(cut-.5)*.4,0));
    }
    float rock=smoothstep(.063,.252,1.-n.z+.16*wide+.075*(field-.48)+grassV*.16);
    vec3 slabs=vec3(.406,.376,.339)*(.964+.82*(luma26(strata.rgb)-.43)+.36*(strata.a-.5)+.52*fine);
    if(stage25==3){
     float band=soft(vec2(P.x+.44*P.y,P.z-P.x*.14)*vec2(.019,.071));
     slabs*=.82+.48*band+.35*(field-.52);
    }
#ifdef RIDGE32
    if(stage25==1){
     rock=max(rock,.31*smoothstep(.24,.59,field));
     float ice=smoothstep(.61,.98,.38*wind+.52*field+.53*wide+.32*sat(P.z/158.));
     grass=mix(grass,vec3(.718,.773,.816),ice*.63);
    }
#endif
    c=mix(grass,slabs,rock);
    n=normalize(n+vec3(slope*.217,0));
    shade=.826+.178*sunPatch+.13*field;
   }
  }else if(id==4){
   vec3 r=reflect(D,normalize(vec3(.162*(texture(stone25,vec2(p.x*.038,p.y*.275+time25*.016)).rg-.5),1.)));
   c=mix(vec3(.061,.147,.172),vec3(.102,.31,.313),soft(p*.011))+sky(r)*(.208+.11*soft(p*.046)+.22*pow(1.-abs(D.z),8.))+vec3(1.,.854,.48)*pow(max(dot(r,L),0.),143.);
  }else if(id==9){
   // 岩壁垂直和水平投影分开采样，节理按世界坐标连续贯穿各个米桩。
   vec3 face=normalize(N);
   if(dot(D,face)>0.)face=-face;
   vec3 w=pow(abs(face),vec3(4));w/=max(.001,w.x+w.y+w.z);
   vec3 g=P*vec3(.263,.263,.214);
   g.z+=P.x*.047+P.y*.033;
   vec4 slate=field26(g.yz,vec2(0,1))*w.x+field26(g.xz,vec2(0,1))*w.y+field26(g.xy,vec2(0,1))*w.z;
   vec2 layer=vec2(P.x+.69*P.y,P.z-.175*P.x+.188*P.y);
   float broad=soft(layer*vec2(.028,.094));
   float striation=soft(layer*vec2(.13,.772)+.12*broad);
   float stain=soft(vec2(P.x+.741*P.y,P.z)*vec2(.061,.013)+.034*broad);
   float crack=1.-smoothstep(.038,.117,abs(soft(layer*vec2(.16,.085)+.048*stain)-.46)*5.);
   c=mix(c,c*vec3(.54,.596,.672),.69*smoothstep(.41,.73,stain)+.25*crack);
   vec4 detail=texture(stone25,layer*vec2(.48,.75));
   float split=1.-smoothstep(.17,.38,slate.a*.64+striation*.36);
   float lightness=.96+1.18*(luma26(slate.rgb)-.399)+.38*(slate.a-.5)+.44*(detail.b-.5);
   c=mix(c,vec3(.518,.477,.416),.39*broad);
   c*=lightness*(.97+.55*(broad-.5)+.44*(striation-.5)-split*.34);
   n=normalize(face+vec3(detail.rg-.5,slate.g-.45)*.62);
   shade=.82+.21*broad;
  }else if(id==8){
   vec2 uv=p+vec2(P.z*.65,.95*P.z);
   vec4 tx=texture(stone25,uv*.26);
   vec4 grit=texture(stone25,uv*.7);
   float vein=soft(uv*vec2(.067,.22)+P.z*.14);
   float k=.52+.42*vein+.48*(tx.a-.5)+.47*tx.b+.69*(grit.b-.5);
   vec4 face=field26(uv*.34,vec2(0,1));
   c=mix(c,vec3(.425,.389,.341),.74)*k*(.69+.683*luma26(face.rgb)+.32*(face.a-.5));
   n=normalize(n+vec3((tx.rg-.5)*.55,grit.g-.5));
   shade=.72+.19*smoothstep(.27,.63,vein);
  }else if(id==6){
   vec4 t=texture(decal25,N.xy);c=mix(vec3(.067,.091,.119),t.rgb,t.a);
  }else if(id==7){
   vec2 tile=vec2(mod(floor(N.z+.5),2.),floor((N.z+.5)*.5));
   vec4 grass26=texture(brush26,(N.xy*.986+.007+tile)*.5);
   if(grass26.a<.38+.51*smoothstep(29.,136.,dist))discard;
   n=vec3(0,0,1);c*=grass26.rgb;
#ifdef RIDGE32
   if(stage25==0)c*=vec3(.795,.881,.725);
   if(stage25==1)c*=vec3(.85,.866,.92);
   if(stage25==2)c*=vec3(1.21,.981,.862);
#endif
   shade=1.2-.28*N.y;
  }
#ifdef RIDGE32
  else{
   n=normalize(N);
   if(dot(n,D)>0.)n=-n;
   c*=.92+.19*wide+.16*fine;
   if(id==5)c*=.894+.184*soft(vec2(P.x+P.y,P.z)*vec2(.429,1.927));
  }
#else
  else{n=N;c*=.95+.14*wide+.11*fine;}
#endif
  if(id==1||id==2||id==8||id==9){
   float shadow=soft(p*.00073+vec2(.000051*time25,0.))*.72+soft(p*.0028)*.28;
   shade*=.758+.315*smoothstep(.338,.543,shadow);
  }
  if(wreck28!=0&&id==2){
   vec3 toCar=P-car25;
   vec2 box28=vec2(dot(toCar.xy,dir25.xy),dot(toCar.xy,vec2(-dir25.y,dir25.x)));
   float coverage=length(max(abs(box28)-vec2(1.36,.59),vec2(0)));
   shade*=1.-.68*(1.-smoothstep(.12,.84,coverage))*(1.-smoothstep(.84,2.46,abs(toCar.z)));
  }
#ifdef RIDGE32
  if(id!=4&&lit27!=0){
#else
  if(id!=4&&stage25==3){
#endif
   float wall=rockShade(P,n);
   sunlight*=1.-.71*wall;
   shade*=1.035-.082*wall;
  }
#ifdef RIDGE32
  if(id!=4)c*=shade*(vec3(.428,.476,.557)*(.74+.26*n.z)+sunlight*(.228+.665*max(dot(n,L),0.)));
#else
  if(id!=4)c*=shade*(vec3(.455,.508,.596)*(.75+.25*n.z)+sunlight*(.235+.57*max(dot(n,L),0.)));
#endif
  float fog=1.-exp(-dist*(id==3?.000066:.000289));
  if(id==3)fog=mix(fog,1.-exp(-dist*.000242),1.-smoothstep(104.,528.,P.z));
#ifdef RIDGE32
  if(id==3)fog=max(fog,1.-exp(-dist*.000134));
#endif
  c=mix(c,air(D),min(.894,fog));
  c+=vec3(1.,.73,.46)*(.081*pow(max(0.,dot(D,L)),14.)+.29*pow(max(0.,dot(D,L)),256.))*smoothstep(45.,210.,dist);
 }
 if(group25==2){
  vec3 n=normalize(N);if(dot(n,D)>0.)n=-n;
  vec3 r=reflect(D,n),reflection=sky(r);
  float edge=pow(max(0.,1.+dot(n,D)),3.);
  float k=max(dot(n,L),0.);
  if(r.z<.102)reflection=mix(vec3(.301,.255,.187),reflection,smoothstep(-.05,.102,r.z));
#ifdef RIDGE32
  // 给近处清漆和玻璃一层有山脊轮廓的远场反射，避免黑色水平线随车身跳动。
  float az=atan(r.y,r.x);
  float ridge=.097+.033*sin(az*13.+stage25)+.014*cos(az*38.)+.006*sin(az*81.);
  vec3 mountains=stage25==2?vec3(.277,.178,.142):vec3(.191,.24,.289);
  reflection=mix(mountains,reflection,smoothstep(ridge-.021,ridge+.021,r.z));
  vec3 verge=stage25==0?vec3(.182,.229,.121):vec3(.306,.235,.167);
  reflection=mix(verge,reflection,smoothstep(-.245,-.027,r.z));
#endif
  float occluded=rockShade(P,n);
  sunlight*=1.-occluded*.76;
  vec3 illum=vec3(.408,.47,.557)*(.82+.28*n.z)+sunlight*(.18+.53*k);
  if(workshop25!=0){
   bool paint=id==1||(id>=36&&id<=39),glass=id==2||id==3;
   bool metal=id==4||id==5||id==8||id==10||id==11;
   bool lit=id==18||id==19||id==20||id==21||id==27;
   if(id==31)c=worksDye102(decal25,vec3(.05),31,col.rgb);
   else if(id>=36&&id<=39)c=worksDye102(decal25,c,id,loc);
#ifdef RIDGE32
   if(paint&&livery32!=0){
    vec3 pigment=livery32==1?vec3(.012,.654,.602):livery32==2?vec3(.446,.143,.721):vec3(.977,.618,.059);
    if(id==1||distance(c,col.rgb)<.07)c=pigment;
   }
#endif
   if(glass){
    c=vec3(.025,.049,.064)+reflection*(.54+.46*edge);
    alpha=id==2?.48+.47*edge:.105+.46*edge;
   }else if(lit){
    c*=id==19?1.24+stop25*.77:id==21?1.23:1.02;
   }else{
    c*=illum*(.35+.65*worksAO25);
    float gloss=paint?.093:metal?.28:id==14?.14:.022;
    float amount=(gloss+(paint?.47:metal?.46:.058)*edge)*mix(.42,1.,worksAO25);
    c=mix(c,reflection,amount);
    c+=sunlight*pow(max(dot(r,L),0.),paint?346.:metal?168.:68.)*(paint?.85:metal?.57:.052);
    vec2 d=vec2(loc.y+.79*loc.x,loc.z);
    float m=texture(stone25,d*.76).b+.36*soft(d*.24)-.61;
    float specks=texture(stone25,vec2(.78*loc.y-loc.x,loc.z+.19*loc.y)*vec2(2.15,1.72)).b-.5;
    float spray=.43*smoothstep(.22,1.23,abs(loc.y))*(1.-smoothstep(.18,1.0,loc.z));
    float skin=sat(mud25)*smoothstep(.12,.59,.709-loc.z+spray+m*.62+specks*.31);
    vec3 muck=stage25==0?vec3(.271,.194,.135):vec3(.457,.331,.244);
    c=mix(c,muck*illum*(.85+.51*m+.31*specks),skin*.69);
    c*=.62+.38*smoothstep(.03,.42,loc.z);
   }
  }else{
  vec3 flank=vec3(.048,.086,.134),stripe=vec3(.986,.212,.055),trim=vec3(.978,.583,.124);
#ifdef RIDGE32
  if(livery32!=0){
   bool one=livery32==1,two=livery32==2;
   vec3 enamel=one?vec3(.012,.654,.602):two?vec3(.446,.143,.721):vec3(.977,.618,.059);
   flank=one?vec3(.011,.099,.138):two?vec3(.109,.038,.267):vec3(.524,.039,.028);
   stripe=one?vec3(.893,.989,.778):two?vec3(1.,.532,.063):vec3(.108,.069,.113);
   trim=one?vec3(.639,.994,.056):two?vec3(1.,.89,.672):vec3(1.,.954,.829);
   if(id==11)c=enamel;
   if(id==12&&distance(col.rgb,vec3(.086,.188,.290))<.035)c=flank*1.17;
  }
#endif
  if(id==11){
   float coord=loc.x+loc.z*.83;
   if(coord<-.57)c=flank;
   if(coord>-.69&&coord<-.42||coord>.37&&coord<.52)c=stripe;
   if(coord>-.388&&coord<-.328)c=trim;
   if(abs(loc.y)>.79&&abs(loc.x)<.76&&loc.z>.44&&loc.z<.807){
    vec4 logo=texture(decal25,vec2((-loc.x*sign(loc.y)+.76)/1.52,(.807-loc.z)*1.35));
    c=mix(c,vec3(.046,.075,.098),.92);
    c=mix(c,logo.rgb,logo.a);
   }
  }
  c*=illum;
#ifdef RIDGE32
  if(id==11||id==12||id==71){
   c=mix(c,reflection,(id==11?.165:id==71?.43:.19)+.33*edge);
   c+=vec3(.96,.804,.607)*sunlight*.76*pow(max(dot(r,L),0.),382.);
  }
  if(id==74&&loc.x< -2.093){
   vec4 badge=texture(decal25,vec2((.262-loc.y)/.524,.5+(.705-loc.z)*3.74));
   c=mix(c,badge.rgb,badge.a);
  }
#else
  if(id==11||id==12||id==71)c=mix(c,reflection,(id==11?.134:.23)+.28*edge);
#endif
  if(id==16){
#ifdef RIDGE32
   c=vec3(.021,.045,.059)+reflection*(.44+.47*edge);
   alpha=.74+.23*edge;
#else
   c=vec3(.025,.052,.066)+reflection*(.19+.49*edge);
#endif
   if(loc.x< -1.48&&abs(loc.y)<.564&&loc.z>1.114&&loc.z<1.407){
    vec4 logo=texture(decal25,vec2((.565-loc.y)/1.13,.5+(1.407-loc.z)*1.68));
    c=mix(c,logo.rgb,logo.a);
#ifdef RIDGE32
    alpha=mix(alpha,1.,logo.a);
#endif
   }
  }
#ifdef RIDGE32
  if(id==73)c=col.rgb*1.14;
  else
#endif
  if(id==72)c=col.rgb*(1.18+stop25*.63);
#ifdef RIDGE32
  else if(id==13)c=(livery32==0?col.rgb:livery32==3?trim:stripe)*.92;
#else
  else if(id==13)c=col.rgb*.92;
#endif
  else {
   c+=sunlight*pow(max(dot(r,L),0.),id==16?240.:114.)*(id==15?.052:.55);
   vec2 dirt=vec2(loc.x+loc.y*.892,loc.z);
   float m=texture(stone25,dirt*.76).b+.36*soft(dirt*.24)-.6;
#ifdef RIDGE32
   vec2 fling=vec2(.74*loc.x+loc.y,loc.z+.18*loc.x);
   float spits=texture(stone25,fling*vec2(1.9,1.22)).b-.5;
   float wheelSpray=smoothstep(.22,1.36,abs(loc.x))*(1.-smoothstep(.16,1.11,loc.z))*.44;
   float skin=sat(mud25)*smoothstep(.12,.59,.704-loc.z+wheelSpray+m*.60+spits*.29);
   vec3 muck=stage25==0?vec3(.271,.194,.135):vec3(.457,.331,.244);
   c=mix(c,muck*illum*(.85+.53*m+.35*spits),skin*.68);
#else
   c=mix(c,vec3(.429,.324,.218)*illum,sat(.62*mud25)*smoothstep(.0,.48,1.1-loc.z+m*.74));
#endif
   c*=.55+.45*smoothstep(.045,.47,loc.z);
  }
  }
  if(ghost25>.5){
   float edge=pow(1.-clamp(abs(dot(n,D)),0.,1.),2.);
   c=mix(mix(c,vec3(.016,.76,1.),.56),vec3(.43,1.,1.),.72*edge);
   alpha=ghostOpacity25*(.68+.22*edge)*smoothstep(1.55,2.35,dist)*(1.-smoothstep(305.,410.,dist));
  }
 }
 if(group25==3){
  // 同一尘团的核、卷边和迎光面共用稳定的局部噪声。
  vec2 q=N.xy;float phase=N.z;
  vec2 off=vec2(phase*1.78,phase*.736);
  float loft=soft(q*.24+off)-.5;
  float curl=soft(q*.59+off.yx+loft*.106)-.5;
  float density=1.-dot(q,q)+loft*.74+curl*.286;
  float shape=sat(density)*smoothstep(.0,.51,1.-max(abs(q.x),abs(q.y)));
  float highlight=.7+.17*q.y+.42*loft+.16*curl+.29*pow(max(0.,dot(D,L)),5.);
#ifdef RIDGE32
  float rim=smoothstep(.07,.31,shape)*(1.-smoothstep(.31,.60,shape));
  highlight+=rim*max(0.,dot(D,L))*.28;
  if(stage25==2)highlight*=1.088;
#endif
  alpha=col.a*shape*(.52+.6*shape);
  c*=mix(vec3(1.),sunlight,.66)*highlight*(1.-.21*rockShade(P,vec3(0,0,1)));
 }
 if(group25==4){c*=sunlight;alpha=col.a;}
 if(group25==5){
  // 轮后 4 米的密集细尘在车速较高时仍连续，画面中线保留后窗和前路。
  float t=length(N.xy);
  float a=soft(vec2(.216,.26)*N.xy+N.z)-.5;
  float b=soft(N.xy*.52+N.z*.481)-.5;
  float m=sat(1.-t*t+a*.435+b*.18)*smoothstep(.0,.33,1.-t);
  alpha=col.a*m;
  c*=mix(vec3(1.),sunlight,.51)*(.927+.32*a+.14*b+.121*N.y);
 }
 vec2 uv=gl_FragCoord.xy/vec2(1920,1080);
 c=max(vec3(.0),c);
 c=(c-.42)*1.095+.414;
 c+=.009*(rand(gl_FragCoord.xy)-.5);
 pix=vec4(c,alpha);
})glsl";
