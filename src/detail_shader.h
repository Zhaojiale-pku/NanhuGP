R"gl(
// 发车位、计时器和弯前标牌共用一个材质分支，纹理与正常赛道使用同一套日照和天气。
uniform float start101;
vec4 trackDetail(){
 int id=int(tint.a*255.+.5);
 vec3 toEye=eye-p;
 float dst=max(.02,length(toEye));
 vec3 normal=n*inversesqrt(max(dot(n,n),1.e-8));
 if(dot(toEye,normal)<0.)normal=-normal;
 vec3 view101=toEye/dst;
 vec3 base=tint.rgb;
 bool stripe=id==1||id==2;
 vec2 plane=p.xy+vec2(.77,-.28)*p.z;
 vec2 fleck=texture(grain,plane*.83).rg;
 float cloud=mix(1.,.56,cloudId==1||wetSky()?1.:0.);
 float albedo=.66+.14*normal.z+.23*cloud*max(0.,dot(normal,light));
 float edge=1.-abs(dot(normal,view101));
 vec3 c=controlColor(base*albedo);
 float a=1.;
 if(stripe){
  float shadow=0.;
  if(dst<65.)for(int j=0;j<count;j++){
   vec3 q=blobs[2*j]-p;vec2 fw=blobs[2*j+1].xy;
   vec2 xy=vec2(-dot(q.xy,vec2(fw.y,-fw.x)),-dot(q.xy,fw));
   if(dot(q,q)<30.)shadow=max(shadow,tireOcclusion101(xy,footprint[j].yxz,axles101[2*j],axles101[2*j+1],abs(dot(q,normal))));
  }
  float rub=texture(grain,plane*.14).r;
  if(id==1){
   c=mix(c,base,.21)*(.82+.18*fleck.x+.035*fleck.y);
   a=(wetSky()?.63:.86)*(.69+.24*rub+.08*fleck.y);
   c+=vec3(.088,.111,.135)*pow(edge,3.);
  }else{
   c=vec3(.026,.029,.035);
   a=(.12+.22*rub)*(.68+.26*fleck.x)*wallUV.x;
  }
  c*=1.-.96*shadow;
  a*=1.-smoothstep(91.,143.,dst);
 }else if(id==3){
  // 阳极硬件、拉丝金属。高光随视点移动。
  float spec=pow(max(dot(reflect(-view101,normal),light),0.),34.);
  c+=vec3(.89,.91,1.)*(.05*pow(edge,3.)+.40*spec*cloud);
  c*=.93+.09*fleck.g;
 }else if(id==4){
  c=mix(c,base,.41)*(.95+.065*fleck.r);
 }else if(id==5){
  // 黑色镜头和机柜玻璃。
  vec3 r=reflect(-view101,normal);
  c=mix(c,airborne(vec3(.4,.62,.78),r.z),(.11+.32*edge)*smoothstep(-.45,.3,r.z));
 }else if(id==6){
  c=mix(c,base,.69)+.27*base;
 }else if(id==7){
  // 安全网按实际米数布线。线距不足一像素时逐渐消隐，避免远景摩尔纹。
  vec2 q=vec2(wallUV.x+wallUV.y,wallUV.x-wallUV.y)*6.25;
  vec2 fw=max(vec2(.015),fwidth(q));
  vec2 d=abs(fract(q+.5)-.5);
  vec2 coverage=(1.-smoothstep(vec2(.014),vec2(.014)+fw,d))*min(vec2(1.),.045/fw);
  a=max(coverage.x,coverage.y)*.76*(1.-smoothstep(18.,61.,dst));
  if(a<.035)discard;
 }else if(id==9){
  a=texture(signage,wallUV.xy).a;
  if(a<.022)discard;
  c=mix(base,controlColor(base),.093);
 }else if(id>=10&&id<15){
  // 两排主灯和遮光罩分开建模。光点由实际发车时钟驱动。
  float r=length(wallUV.xy);
  if(r>1.)discard;
  vec2 dots=wallUV.xy*7.;
  float cells=1.-smoothstep(.26,.51,length(fract(dots)-.5));
  bool go=start101<-.5;
  bool on=go||start101>=float(id-9);
  float led=mix(.64+.52*cells,1.,smoothstep(.24,.78,length(fwidth(dots))));
  vec3 lightCol=go?vec3(.021,.99,.49):vec3(1.0,.057,.014);
  c=on?lightCol*led*(1.34-.33*r*r)+vec3(.085)*(1.-r):vec3(.153,.054,.047)*(.6+.34*led);
 }
 if(id<10)c=mix(c,mist(),1.-exp(-dst*foggy()));
 return vec4(c,a);
}
)gl"
