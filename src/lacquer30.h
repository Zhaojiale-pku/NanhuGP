R"gl(
// 微表面清漆与金属底色分层着色。车展反射使用线性 HDR，赛道中使用当前位置的探针。
uniform int italia30,worksStock102;
uniform sampler2D lab30,reflection30;
vec3 display30(vec3 a){
 a=max(a,vec3(0.));
 return pow(clamp(a*(2.51*a+.03)/(a*(2.43*a+.59)+.14),0.,1.),vec3(.455));
}
uniform vec3 shape101,center101;
uniform int carShell;
// 摄影棚反射按面板位置求交，长条灯在车肩、门板和引擎盖上的倒影会随曲率转折。
vec3 soft30(vec3 R,vec3 mid,vec3 axis,vec2 span,vec3 hue,float rough){
 vec3 w=normalize(mid),v=normalize(cross(w,axis)),u=cross(v,w);
 float t=dot(R,w);
 vec3 d=p+R*((length(mid)-dot(p,w))/max(t,.001))-mid;
 vec2 st=abs(vec2(dot(d,u),dot(d,v)))/span;
 vec2 pen=vec2(.045,.13)+rough*vec2(.05,.47);
 vec2 mask=1.-smoothstep(vec2(1)-pen,vec2(1)+pen,st);
 return hue*mask.x*mask.y*smoothstep(.04,.29,t)*(.68+.32*(1.-min(st.y,1.)));
}
vec3 labLight30(vec3 R,float blur){
 vec2 uv=vec2(atan(R.y,R.x)*.15915494+.45,asin(clamp(R.z,-1.,1.))*.31830989+.5);
 vec3 room=min(textureLod(lab30,uv,blur).rgb,vec3(30.))*.19;
 vec3 Y=vec3(0,1,0),X=vec3(1,0,0);
 vec3 boxes=soft30(R,vec3(3.8,-.35,2.65),Y,vec2(3.59,.384),vec3(3.95,4.29,5.04),blur);
 boxes+=soft30(R,vec3(-4.2,-.12,3.14),Y,vec2(3.64,.69),vec3(4.5,4.82,5.29),blur);
 boxes+=soft30(R,vec3(.14,4.1,1.85),X,vec2(2.74,.236),vec3(6.7,6.24,5.66),blur);
 boxes+=soft30(R,vec3(.4,-4.5,2.1),X,vec2(2.96,.22),vec3(5.3,4.53,3.75),blur);
 boxes+=soft30(R,vec3(-.96,.18,5.2),Y,vec2(2.88,.86),vec3(2.12,2.31,2.48),blur);
 // 灯带下方留出黑旗区，立面才有高低明度的层次。
 float floorBand=smoothstep(-.32,.08,R.z);
 vec3 overhead=vec3(.12,.15,.198)*smoothstep(.22,.93,R.z);
 return mix(vec3(.025,.028,.035),room+overhead+boxes*exp(-blur*.42),floorBand);
}
// 赛道反射探针为显示颜色。先还原亮度范围，保留车边出现的看台、龙门架和建筑轮廓。
vec3 circuitLight101(vec3 R,float blur,float coverage){
 vec3 image=sampleRoad(R,blur);
 vec3 broad=sampleRoad(R,min(5.8,blur+1.9));
 vec3 c=clamp(image+(image-broad)*(.38/(1.+blur)),.0,1.);
 vec3 radiance=c*c*(.83+.66*c+2.96*smoothstep(vec3(.86),vec3(1.),c));
 float angle=smoothstep(-.09,.32,R.z);
 float shade=climate==3?.84:cloudId==0?1.:.86;
 vec3 lamp=showGlow*.53+flameLight*.45;
 float side=1.-smoothstep(.02,.44,abs(R.z));
 if(climate==3||p.z<-.9){
  // 两侧的灯色由反射方向与探针亮度共同决定，避免在车顶整片涂上紫红。
  radiance+=side*side*mix(vec3(.026,.21,.42),vec3(.36,.032,.084),smoothstep(-.51,.49,R.x))*(.22+dot(c,vec3(.4)));
 }
 radiance+=vec3(.1,.145,.21)*angle*(climate==3?.31:1.)*coverage;
 return radiance*shade+lamp*(.12+.6*side);
}
// 法线在像素内的角方差决定最低粗糙度，缩小的铝轮辐和窗框不会变成白色亮点。
float sunGlint101(vec3 R,float rough,float variance){
 float a2=max(.0018,rough*rough+variance);
 float h2=.5+.5*clamp(dot(R,light),-1.,1.);
 float d=1.+h2*(a2-1.);
 return min(55.,.092*a2/(d*d));
}
vec3 endurance101(vec3 dye){
 vec3 q=localVertex;
 float y=q.y+q.z*.26,seam=abs(q.x)+.87*q.z;
 vec2 pattern=vec2(y+seam,y-seam)*.668+vec2(.19,.68);
 float border=.5-max(abs(fract(pattern.x)-.5),abs(fract(pattern.y)-.5));
 float fade=clamp(fwidth(border),.001,.026);
 float part=mod(dot(floor(pattern),vec2(1.)),2.);
 float chromeLine=1.-smoothstep(.006-fade,.009+fade,border);
 float dashEdge=.5-max(abs(fract(pattern.x+.026)-.5),abs(fract(pattern.y-.026)-.5));
 float dash=(1.-smoothstep(.004,.009+fade,dashEdge))*step(.37,fract(18.*(pattern.x+pattern.y)));
 dye=mix(dye,vec3(.012,.473,.258),part);
 return mix(dye,vec3(.98,.958,.836),max(chromeLine,dash*.85));
}
vec4 surface30(vec3 ray,float dst){
 if(italia30==3){
  vec2 uv=gl_FragCoord.xy/screen.xy;
  vec2 u=p.xy;
  float g=texture(grain,u*.49).g-.5,grain2=texture(grain,u*.052).g-.5;
  float edge=length(u*vec2(.84,.69));
  float shade=1.-tireOcclusion101(u,shape101,axles101[0],axles101[1],0.);
  float blur=clamp(1.35+1.3*max(edge-1.59,0.)+1.1*grain2,.76,5.1);
  vec3 image=textureLod(reflection30,vec2(uv.x,1.-uv.y)+vec2(.0018*g,.0039*grain2),blur).rgb;
  vec3 wall=vec3(.046,.056,.074)+vec3(.121,.147,.175)*(1.-smoothstep(4.,19.,edge));
  vec3 lightPool=vec3(.13,.145,.158)+vec3(.091,.105,.119)*exp(-.045*dot(u-vec2(-1.1,1.32),u-vec2(-1.1,1.32)));
  float floorF=.082+.19*pow(1.-abs(ray.z),4.);
  vec3 floor30=lightPool*(.91+.22*grain2+.12*g)*shade+image*floorF*(.25+.75*shade);
  return vec4(mix(floor30,wall,smoothstep(4.,13.,edge)),1.);
 }
 int tag=int(255.*tint.a+.5);
 bool rally=italia30==6||italia30==7;
 bool vintage=italia30==4||italia30==5,studio=italia30==2||italia30==4||italia30==6;
 int printTag=!vintage&&!rally&&(tag==31||(tag>=36&&tag<=39))?tag:0;
 if(printTag!=0)tag=1;
 int rallyTag=rally?tag:0;
 if(rally){
  tag=tag==11?1:tag==12?(localVertex.z<.23&&abs(localVertex.x)<.30?4:12):tag==13?12:
      tag==16?2:tag==71?5:tag==72?19:tag==73?20:tag==70?8:tag==15?6:7;
 }
 bool oldWheel=vintage&&carShell==0;
 if(vintage){
  // 老车库的材质编号既有轮圈又有五金件。灯罩、红色光导和橡胶各自处理。
  tag=tag==16?1:tag==11?2:tag==12?(oldWheel?4:5):tag==13?21:tag==17?18:tag==18?19:
       oldWheel&&tint.r<.214?6:oldWheel&&tint.r>.64?4:7;
 }
 bool glass=tag==2||tag==3;
 vec3 M=n*inversesqrt(max(dot(n,n),.0000001));
 if(dot(M,ray)>0.)M=-M;
 float cosV=clamp(dot(-ray,M),0.,1.);
 float fr=pow(1.-cosV,5.);
 float occlusion=clamp(wallUV.x/32767.,0.,1.);
 if(rally)occlusion=mix(.54,.97,smoothstep(.013,.72,p.z-center101.z))*(.89+.11*M.z);
 if(vintage)occlusion=oldWheel?.87:clamp(1.-.87*carShade20.x,.08,1.);
 float ao=.072+.928*occlusion;
 float height=p.z-center101.z;
 float scaleZ=height/max(shape101.z,.2);
 vec3 R=reflect(ray,M);
#ifdef INTERIOR32
 if(tag>=32&&tag<=35){
  vec2 uv=tint.rg;
  if(tag==35){
   if(!studio&&cockpit32){
    vec2 delta=(uv-navCenter32.xy)*vec2(2.,1.);
    float marker=1.-smoothstep(.035,.047,length(delta));
    vec3 nav=texture(navImage32,uv).rgb;
    if(navGhost32.z>.5){
     float gap=length((uv-navGhost32.xy)*vec2(2.,1.));
     nav=mix(nav,vec3(.013,.076,.113),1.-smoothstep(.079,.094,gap));
     nav=mix(nav,vec3(.18,.88,1.),1.-smoothstep(.058,.076,gap));
    }
    nav=mix(nav,vec3(.025,.081,.123),marker);
    nav=mix(nav,vec3(1.,.45,.14),1.-smoothstep(.016,.031,length(delta)));
    return vec4(nav+vec3(.02,.03,.04)*fr,1.);
   }
   vec3 grid=vec3(.036,.088,.11);
   float bar=abs(uv.y-.44-.114*sin(uv.x*7.));
   return vec4(mix(grid,vec3(.21,.74,.62),1.-smoothstep(.01,.05,bar)),1.);
  }
  if(studio||!cockpit32){
   return vec4(studio?display30(labLight30(R,.95)*.38):sampleRoad(R,.86)*.77,1.);
  }
  // 物理坐标 +X 向右，后向视锥在屏幕上水平翻转一次。侧镜向各自外侧取景。
  vec2 st=vec2(tag==32?.5:tag==33?.764:.236,.484)+
   vec2(.5-uv.x,uv.y-.5)*(tag==32?vec2(.536,.695):vec2(.341,.727));
  vec3 behind=texture(rearImage32,st).rgb;
  float vignette=1.-.22*dot(uv-.5,uv-.5);
  return vec4(behind*vec3(.87,.95,.99)*vignette+vec3(.016,.023,.027),1.);
 }
#endif
 float sunlit=studio?1.:projShadow(p+M*.04,.053);
 if(vintage&&!studio)sunlit*=1.-.68*carShade20.y;
 bool night=!studio&&climate==3;
 bool damp=!studio&&wetSky();
 bool cabin=localVertex.y<.81&&localVertex.y>-.69&&abs(localVertex.x)<.825&&localVertex.z<1.13;
 bool softTrim=!vintage&&(tag==16||(cabin&&(tag==12||tag==7||tag==14||tag==15||tag==17)));
 vec2 q=vec2(localVertex.x+localVertex.z*.73,localVertex.y+localVertex.z*.39+localVertex.x*.11);
 float footprint=length(fwidth(q));
 float micro=1.-smoothstep(.002,.014,footprint);
 vec3 grainValue=texture(grain,q*.69).rgb-.5;
 float nv=clamp(.47*(dot(dFdx(M),dFdx(M))+dot(dFdy(M),dFdy(M))),.0,.19);
 float fall=smoothstep(.052,.76,scaleZ);
 float up=smoothstep(-.65,.94,M.z);
 float key=studio?1.:night?.095:climate==2?.54:cloudId==0?1.:cloudId==3?.46:.62;
 float directSun=studio?0.:sunlit*(night?.018:climate==2?.59:cloudId==0?1.:cloudId==1?.55:.19);
 vec3 sunshine=hourId==1||hourId==3?vec3(1.,.695,.41):vec3(1.,.898,.77);
 vec3 irradiance=mix(vec3(.084,.078,.082),vec3(.434,.538,.714),up);
 if(studio){
  irradiance*=.55;
  irradiance+=vec3(.67,.657,.642)*max(dot(M,normalize(vec3(2.1,1.55,4.))),0.);
  irradiance+=vec3(.16,.21,.299)*max(dot(M,normalize(vec3(-3.,-.6,1.))),0.);
  irradiance+=vec3(.32,.27,.257)*max(dot(M,normalize(vec3(.5,-2.,1.5))),0.);
 }else{
  irradiance=irradiance*key+sunshine*max(dot(M,light),0.)*directSun;
  irradiance+=vec3(.061,.076,.132)*float(night)+.06*showGlow;
  if(climate==2)irradiance+=vec3(.14,.044,.016)*max(0.,M.z);
 }
 // 同护栏灯共用世界坐标。沿钣金移动的条状高光不随镜头转向翻色。
 vec3 lightPath=vec3(0.);
 if(night&&dst<65.){
  float nearVehicle=1.-smoothstep(32.,65.,dst);
  for(int j=0;j<24;j++){
   vec3 lamp=lamps[j]-p;
   float d2=dot(lamp,lamp);
   if(d2>=235.)continue;
   vec3 l=lamp*inversesqrt(max(.04,d2));
   vec3 hue=j%2==0?vec3(.118,.59,1.):vec3(1.,.097,.264);
   float fade=nearVehicle*(1.-d2/235.);
   float attenuation=fade*fade*27./(17.+d2);
   float side=max(dot(M,l),0.);
   irradiance+=hue*attenuation*(.095+.63*side);
   float hit=max(dot(R,l),0.);
   float lobe=pow(hit,clamp(118./(1.+65.*nv),16.,118.));
   lightPath+=hue*attenuation*(.114*pow(hit,9.)+lobe*1.86)*(.32+.68*side);
  }
  // 夜幕中以环境的冷色托住车顶和翼子板。
  irradiance+=vec3(.047,.067,.099)*(.4+.6*up)*nearVehicle;
 }
 bool metal=tag==4||tag==5||tag==8||tag==10||tag==11;
 float gloss=tag==5?.82:metal?2.47:tag==6||tag==7||tag==15?4.13:.48;
 if(softTrim)gloss=tag==12?2.61:5.1;
 if(glass)gloss=.27;
 // 高光扰动跟随钣金局部坐标，减轻远景闪烁。清漆反射与金属底漆反射有不同的模糊范围。
 if(tag==1){
  gloss=(damp?.18:.48)+.36*grainValue.g;
  R=normalize(R+grainValue*.012*micro);
 }
 gloss+=min(2.,nv*23.);
 vec3 sky30=studio?labLight30(R,gloss):circuitLight101(R,gloss,sunlit);
 sky30+=lightPath*(1.17/(.74+gloss*.71));
 vec3 dye=tag==1?coat:tint.rgb;
 if(printTag==31)dye=worksDye102(reflection30,vec3(.05),31,tint.rgb);
 else if(printTag!=0&&(worksStock102!=0||(printTag==39&&abs(localVertex.x)<.26)))dye=worksDye102(reflection30,dye,printTag,localVertex);
 else if(tag==1&&prototype21==1)dye=endurance101(dye);
 // 号码、车窗贴与原拉力赛共用图集，色带跟随板件坐标，改色只改变底漆。
 vec4 rallyWindow=vec4(0.);
 if(rally){
  vec3 a=localVertex;
  if(rallyTag==11){
   float u=a.x+a.z*.83,aa=clamp(fwidth(u),.001,.098);
   dye=mix(vec3(.048,.086,.134),dye,smoothstep(-.57-aa,-.57+aa,u));
   float stripe=min(abs(u+.555)-.135,abs(u-.445)-.075);
   dye=mix(dye,vec3(.986,.212,.055),1.-smoothstep(-aa,aa,stripe));
   dye=mix(dye,vec3(.978,.583,.124),1.-smoothstep(.030-aa,.030+aa,abs(u+.358)));
   if(abs(a.y)>.79&&abs(a.x)<.76&&a.z>.44&&a.z<.807){
    vec4 logo=texture(reflection30,vec2((-a.x*sign(a.y)+.76)/1.52,(.807-a.z)*1.35));
    dye=mix(mix(dye,vec3(.046,.075,.098),.92),logo.rgb,logo.a);
   }
  }
  if(rallyTag==74&&a.x< -2.093){
   vec4 plate=texture(reflection30,vec2((.262-a.y)/.524,.5+(.705-a.z)*3.74));
   dye=mix(dye,plate.rgb,plate.a);
  }
  if(rallyTag==16&&a.x< -1.48&&abs(a.y)<.564&&a.z>1.114&&a.z<1.407)
   rallyWindow=texture(reflection30,vec2((.565-a.y)/1.13,.5+(1.407-a.z)*1.68));
 }
 if(tag==1&&trophyPaint==1&&!rally){
  float line=abs(localVertex.x+.267);
  float aa=clamp(fwidth(line),.001,.088);
  float stripe=1.-smoothstep(.084-aa,.084+aa,line);
  stripe+=1.-smoothstep(.017-aa,.017+aa,abs(line-.129));
  dye=mix(dye,vec3(.063,.081,.13),clamp(stripe,0.,1.)*smoothstep(.2,.45,localVertex.z));
 }
 vec3 albedo=pow(max(dye,vec3(.001)),vec3(2.2));
 vec3 diffuse=albedo*irradiance*ao;
 float alpha=1.;
 vec3 result;
 if(tag==1){
  float rough=.054+.058*(1.-occlusion)+grainValue.r*.014*micro;
  float dielectric=.042+.958*fr;
  float visible=mix(.15,1.,occlusion)*(.51+.49*fall);
  float edge=pow(1.-cosV,2.);
  vec3 base=diffuse*mix(.41,.685,fall)*(.855+.145*up);
  float pearl=clamp(.25+.71*(1.-max(dye.r,max(dye.g,dye.b)))+.07*grainValue.g,.11,.83);
  vec3 lobe=studio?labLight30(R,3.16):circuitLight101(R,3.16,sunlit);
  vec3 flake=albedo*(.034+.18*pearl)*(.64+.36*edge)*lobe*visible;
  vec3 sunlight=sunshine*sunGlint101(R,rough,nv)*directSun;
  // 看向车侧时，反射逐渐取代底色。暗色漆仍可读出环境，亮色漆避免整片漂白。
  vec3 spec=sky30*dielectric+sunlight*(dielectric+.13*albedo);
  if(!studio){
   float pearlMask=clamp(max(dye.r,max(dye.g,dye.b))-min(dye.r,min(dye.g,dye.b)),0.,1.);
   vec3 undercoat=mix(vec3(1.),vec3(.53)+.47*dye,pearlMask);
   spec*=mix(undercoat,vec3(1.),max(smoothstep(.21,.65,fr),.74*smoothstep(.12,1.,max(spec.r,max(spec.g,spec.b)))));
  }
  float baseFilm=(1.-dielectric)*(1.-.42*dielectric);
  result=(base+flake)*baseFilm*(1.+.062*grainValue.g*micro)+spec*visible;
  if(!studio){
   result+=albedo*(.012+.026*fall)*ao*key;
   result+=flameLight*(.024+.18*fr)*exp(-max(0.,height)*3.);
   if(damp){
    result*=.93;
    result+=sky30*.022*up*visible;
   }
  }
 }else if(tag==29||tag==30){
  result=albedo*2.12+sky30*.027;
 }else if(glass){
  float glassF=.046+.93*fr;
  float tintBlue=tag==3?.86:1.;
  vec3 coating=sky30*vec3(.68,.86,.93)*(.16+.77*glassF);
  result=coating+vec3(.003,.009,.012)*tintBlue;
  alpha=vintage?.68+.28*fr:(tag==3?.19:.27)+.44*fr;
#ifdef INTERIOR32
  if(!studio&&cockpit32)alpha=(tag==3?.11:.12)+.34*fr;
#endif
  result+=sunshine*sunGlint101(R,.057,nv)*directSun*.097;
 }else if(metal){
  float polished=tag==5?1.:tag==4?.49:tag==8?.36:.18;
  vec3 envSpec=albedo*(.27+.49*polished)+fr*.31;
  vec3 edgeLight=vec3(.022,.027,.035)*(.5+.5*up);
  result=(diffuse*(.37-.29*polished)+ao*envSpec*(sky30+edgeLight));
  result+=envSpec*sunshine*sunGlint101(R,.206-.139*polished,nv)*directSun*ao;
  if(studio&&tag==5&&((localVertex.y<-.74&&localVertex.z>.78&&abs(localVertex.x)<.34)||(localVertex.z>.46&&abs(localVertex.x)<.084&&abs(localVertex.y)>1.85)))result+=albedo*.24;
 }else if(tag==18||tag==19){
  float hot=tag==19?1.:.0;
  float stop=studio?0.:brake;
  float glow=studio?.061:night?.32:.113;
  vec3 ruby=vec3(.71,.0048,.001);
  result=vec3(.022,.0007,.0005)*ao+albedo*irradiance*.29;
  result+=ruby*(glow+.97*stop)*(.25+1.37*hot);
  result+=sky30*(.043+.41*fr)*(.35+.65*ao);
 }else if(tag==20||tag==21){
  float lamp=studio?.18:night?2.47:.38;
  result=albedo*lamp+sky30*(.101+.43*fr);
 }else if(tag==6){
  // 胎面吸光，胎肩在掠射角有一层柔和的橡胶光，近地端逐渐失去环境光。
  float rough=texture(grain,q*1.44).g-.5;
  float edge=pow(1.-cosV,2.46);
  float self=smoothstep(.0,.28,height);
  result=(diffuse*.51+vec3(.0038,.0042,.005)*(1.+up))*ao;
  result+=min(sky30,vec3(1.42))*(.011+.053*edge)*ao;
  result*=mix(.22,1.,self)*(.96+.24*rough);
 }else{
  float sheen=tag==12||tag==9?.08:.032;
  result=diffuse*.715+sky30*(sheen+.11*fr)*ao*(tag==7||tag==14?.26:.57);
  if(studio&&tag!=14)result+=vec3(.003,.0036,.0045)*ao;
 }
 if(softTrim){
  vec2 uv30=vec2(localVertex.x+localVertex.y*.73,localVertex.z+localVertex.y*.44);
  float nap=texture(grain,uv30*3.72).r-.5;
  float shine=tag==12?.53:tag==16?.008:tag==14?.31:.17;
  if(tag==12){
   vec2 grid=uv30*385.;
   float weave=sin(3.14159*(grid.x+grid.y))*cos(3.14159*(grid.x-grid.y));
   nap+=.73*weave*(1.-smoothstep(.2,.72,length(fwidth(grid))));
  }
  result=(diffuse*.91+min(sky30,vec3(.78))*(.047+.13*fr)*ao*shine)*(1.+.136*nap);
  result*=mix(.20,1.,smoothstep(.3,.695,localVertex.z));
 }
 if(rallyTag==16){
  alpha=mix(.49+.41*fr,1.,rallyWindow.a);
  result*=.72;
  result=mix(result,pow(rallyWindow.rgb,vec3(2.2))*(.22+.65*irradiance),rallyWindow.a);
 }
 vec3 outputColor=display30(result);
 if(!studio)outputColor=mix(outputColor,mist(),1.-exp(-dst*foggy()));
 if(ghostAlpha>0.)return ghostSurface(outputColor,cosV);
 return vec4(outputColor,alpha);
}
)gl"
