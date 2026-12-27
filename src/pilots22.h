// 仅用于验收，用同一组油门、刹车和转向按键闭环驾驶。无直接改写速度、位置或判定。
void pilot22(){
 auto &g=tale;float x=0,d=g.target()-me.s,z=0,s=me.s,v=me.v;
 bool go=true,slow=false,push=false;
 if(ride==0){
  if(g.segment<3&&d<144)x=g.side(g.segment);
  push=g.fuel>.54f;
 }else if(ride==1){
  for(int i=0;i<10;i++)if(s<104+i*113&&s>49+i*113)x=-g.side(i);
 }else if(ride==2){
  push=g.fuel<.64f;
  if(!g.done&&d<g.braking()+3){slow=true;go=false;}
 }else if(train21()){
  bool whistle=ride==3&&g.segment<2;
  if(whistle&&d<122)push=true;
  else if(!whistle&&d<g.braking()+6){go=false;slow=true;}
 }else if(ride==6){
  z=g.done?min(64.f,max(0.f,(d-12)*.21f)):clamp(.23f*(d-54)+17,17.f,66.f);
  x=g.done?0:-6;
  if(altitude<4&&!g.done&&s<6)go=false;
  if(d<g.braking()+9){go=false;slow=true;}
 }else{
  z=s<4900?257:g.descent();
  if(s<1800&&v<69)z=0;
  float target=s<6800?111:s<9500?82:73;
  go=v<target;slow=v>target+3;
  if(g.launched&&altitude<.16f){go=false;slow=true;}
 }
 keys['W']=go;keys['S']=slow;keys[VK_SPACE]=push;
 float e=x-me.x-me.vx*(ride>=6?.89f:.44f);keys['A']=e<-.34f;keys['D']=e>.34f;
 keys['E']=z>altitude+climb*.45f+.2f;keys['Q']=z<altitude+climb*.45f-.13f||(z==0&&altitude>0&&g.launched)||(ride==6&&g.done&&d<16&&altitude>0);
}
#ifndef CHIJING_RETAIL
void trips22(){
 for(int i=0;i<8;i++){
  auto hit=[](int k){fill_n(pressed,256,false);pressed[k]=true;controls();fill_n(pressed,256,false);};
  if(i)hit(VK_RIGHT);
  auto shot=[&](string tag){
   draw();grab("route22-"+to_string(i)+tag);int e=glGetError();
   if(e)throw runtime_error("era GL "+to_string(e));
  };
  shot("menu");hit(VK_RETURN);if(ride!=i||phase!=Drive)throw runtime_error("selection");
  hit('P');rideStep();if(phase!=Pause||elapsed)throw runtime_error("pause");hit('P');hit('R');
  int take=0;
  for(int k=0;k<70000&&phase==Drive;k++){
   pilot22();rideStep();clockT+=dt;
   if(me.s>=tale.len()*(take==0?.067f:take==1?.485f:.833f)&&take<3)shot("drive"+to_string(take++));
   if(k%2400==0)report<<ride<<" at "<<me.s<<" speed "<<me.v<<" x "<<me.x<<" z "<<altitude<<" target "<<tale.target()<<" fuel "<<tale.meter<<endl;
  }
  report<<"chapter "<<i<<" "<<(phase==Finish&&!failed?"PASS":"FAIL")<<" "<<tale.fault<<" s "<<me.s<<" peak "<<speedKmh(me.peak)<<" time "<<elapsed<<" meter "<<tale.meter<<" touchdown "<<tale.landing<<endl;
  shot("end");fill_n(keys,256,false);hit(VK_ESCAPE);
 }
}
#endif
