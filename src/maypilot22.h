// 仅供回归与实机录像，按每帧仪表值决定按键。
template<class K>void flyMay22(K key){
 auto &m=May::g;auto p=m.p;auto v=m.v;
 fill_n(keys,256,false);
 if(jumpStage22==0){
  float a=p.y+v.y*3.68f;
  keys['A']=a<-24;keys['D']=a>24;keys['E']=p.z+v.z*.92f<3419;keys['Q']=p.z+v.z*.92f>3426;
  if(m.gate()&&p.x> -429)key(VK_SPACE);
 }else if(jumpStage22==1&&m.local>12.15f)key(VK_SPACE);
 else if(jumpStage22==2||jumpStage22==3){
  float q=jumpStage22==2?2.6f:.904f;
  float x=p.x+v.x*q,y=p.y+v.y*q;
  if(m.air>4){
   keys['W']=x<-29;keys['S']=x>29;keys['A']=y<-29;keys['D']=y>29;
  }
  if(jumpStage22==2&&m.agl()<416)key(VK_SPACE);
 }else if(jumpStage22==4)keys['F']=true;
 else if(jumpStage22>=6){
  int k=jumpStage22;V aim=May::beacon(k);
  V d=aim-m.walk-m.v*.12f,f=May::facing(k);float x=d.dot(f),y=d.dot(Z.cross(f));
  keys['W']=x>.29f;keys['S']=x<-.29f;keys['A']=y>.29f;keys['D']=y<-.29f;
  keys['F']=keys['E']=May::distanceTo(k)<1.4f;keys[VK_SHIFT]=true;
  if(k==6)keys['F']=keys['F']&&m.cue==19&&m.onBeat()&&m.pulse()<.084f;
  if(k==7)keys['E']=keys['E']&&abs(sinf(m.local*3.69f))<.39f;
 }
}
