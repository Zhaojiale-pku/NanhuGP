// 从履带外缘展开水片。每点有自己的发射时刻、初速及落水时刻，跟随物理时钟。
if(sortie&&((course==23&&s>=736&&s<=949)||(course==25&&me.lift<.05f&&me.v>3))){
 bool river=course==25;float u=river?1.f:sat((939-s)/67);
 float h=river?(s>1301&&s<1631?1.08f:.72f):hit>=0&&hit<2?1.23f*expf(-hit*1.86f)+.83f:1;
 auto lobe=[&](int hand,float j,float t){
  float k=j/80.f;
  float a=.5f+.5f*sinf(j*.22f+hand*2.6f),b=.5f+.5f*cosf(j*.78f+6.4f*elapsed);
  float flow=sat(me.v/24);float v=(.49f+.42f*a+.32f*b)*h*(river?4.42f:6.24f)*flow;
  V base=me.pos()+roadNow.right()*(hand*(river?1.09f:1.68f))+roadNow.forward()*((.42f-k)*(river?4.57f:7.66f));
  return base+roadNow.right()*(hand*(2+3*a)*t*flow)-roadNow.forward()*(t*min(32.f,me.v)*(.63f+.21f*k))+Z*(.057f+v*t-7.7f*t*t);
 };
 if(river||s>=809){
  for(int side:{-1,1}){
   for(int i=0;i<80;i++)for(int z=0;z<5;z++){
    float life=river?.31f:.49f,t=z*life*.2f;
    for(int ix:{0,1,2,2,3,0}){
     float q=t+((ix>=2)?life*.2f:0);
     color(river?(z<2?0xb88b58:0xe7d2ae):(z<2?0x896f50:0xd6c2a2),(.164f-.028f*z)*u);
     vertex(lobe(side,i+(ix==1||ix==2),q));
    }
   }
   for(int i=0;i<840;i++){
    float tau=fmodf(elapsed*1.67f+i*.618034f,1.f),a=sin(i*34.67f),b=cosf(i*2.741f);
    V o=lobe(side,i%80,tau*.55f)+V{a*.46f,b*.61f,.12f+tau*(.6f+1.47f*a)*h};
    if(o.z<me.pos().z-.1f)continue;
    if(i%7==0)plume(o,.17f+tau*.36f,river?0xd2b495:0xaf9873,.126f*(1-tau)*u);
    else{
     float r=(.008f+.019f*(1+b))*(1-tau*.41f);
     V stretch=(roadNow.right()*side-roadNow.forward()*1.5f+Z*(2.7f-6*tau))*r;
     color(river?0xeed8b7:0xe3f4fc,.68f*sat(2-2*tau)*u);vertex(o-ax*r);vertex(o+ax*r);vertex(o+stretch);
    }
   }
  }
 }
 if(!river&&s<848){
  V b=carrier22(s);
  for(int d:{-1,1})for(int i=0;i<180;i++){
   float a=fmodf(elapsed*1.3f+i*.618f,1.f),x=b.x-a*83.f;
   plume({x,d*(9.f+a*18.f+3.4f*sinf(i)),.44f+a*2.9f},1.29f+3.68f*a,0xb8ccdc,.14f*(1-a)*eased((s-736)/36),.71f);
  }
 }
 if(!river&&hit>0&&hit<1.5f)for(int j=0;j<900;j++){
  float t=hit-.17f*(j%17)/16;if(t<=0)continue;
  float a=sinf(16.11f*j),b=cosf(43.731f*j);float hand=j%2?1:-1;
  V q=mud22.touchdown+V{a*3+t*(7+7*b),hand*(1.38f+(4+5*abs(a))*t),.19f+t*(5+6*abs(b)-9.8f*t)};
  if(q.z<0)continue;
  float r=.009f+.023f*abs(a*b);
  color(j%3?0x3c2c21:0x6e5640,.81f*sat((1.3f-t)*2));vertex(q-ax*r);vertex(q+ax*r);vertex(q+ay*r*2);
  if(j%11==0)plume(q,.16f+.32f*t,0xd5e5e6,.31f*sat(1-t));
 }
}
if(sortie&&course==23&&s>169&&s<788){
 V ref=carrier22(s);
 for(int j=0;j<92;j++){
  float k=j*2.4142f,t=fmodf(.32f*clockT+j*.314159f,1.f);
  V spot=ref+V{7-18*t,2.27f*sinf(k),1.7f+1.22f*cosf(7*k)};
  plume(spot,.8f+.72f*t,s>602?0xe64726:0x68acce,.028f*sinf(t*PI));
 }
}
