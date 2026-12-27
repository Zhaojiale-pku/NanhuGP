// 用两条履带的着水线发射泥水。每个波瓣的根部跟随接触面，脱离后保留世界速度。
if(sortie&&course==23&&mission.land>=0&&hit>=0&&hit<2.56f){
 V o=mud22.touchdown;
 float t=hit;
 auto hash=[](int n){unsigned h=unsigned(n)*747796405u+2891336453u;h=((h>>((h>>28)+4))^h)*277803737u;return float((h^(h>>22))&65535)/65535.f;};
 for(int side:{-1,1}){
  for(int j=0;j<3;j++){
   // 泥浆从履带外缘、车首和尾板落点依次翻起
   auto crest=[&](int i,float u){
    float a=i/90.f;
    float h=sin(PI*a);
    float spin=a*6.283f+side*2.11f+j*.79f;
    float rip=.69f+.16f*sin(spin*3)+.09f*sin(spin*8.5f)+.06f*hash(i+j*101);
    float start=.078f*(1-a)+.062f*j+.022f*rip;
    float b=max(0.f,t-start);
    float rise=(8.4f+5.62f*rip-1.64f*j)*(.54f+.46f*h);
    float v=b*(.34f+.66f*u);
    float x=-3.22f+6.81f*a+b*(7+9*a)+v*((a-.5f)*9+3*sin(spin*4)*u);
    float y=1.33f+v*(3.12f+j+5.8f*rip)+1.9f*b+.21f*sinf(6*u+spin);
    float z=.086f+(rise*v-4.905f*v*v)*u*(.91f+.09f*sin(spin*3+u*5));
    return o+V{x,y*side,z};
   };
   for(int i=0;i<90;i++){
    if(t<.078f*(1-i/90.f)+.062f*j)continue;
    float opacity=sat(t*17)*sat((1.18f-t)*1.88f)*(.64f+.33f*hash(i+j));
    for(int b=0;b<7;b++){
     if(hash(810*j+9*i+b)<(b>4?.14f*b-.548f:0.f))continue;
     for(int c:{0,1,2,2,3,0}){
      float u=(b+int(c>=2))/7.f;
      int tint=u>.83f?0xe6caaa:u>.57f?0x8c6a47:u>.32f?0x623d28:0x361f13;
      color(tint,opacity*(.69f-.29f*u)*(.92f-.12f*j));
      vertex(crest(i+int(c==1||c==2),u));
     }
    }
   }
  }
  for(int i=0;i<1470;i++){
   float x=hash(i*3),u=hash(i*3+451),a=hash(i*37+60);
   float b=t-.21f*a-.043f*x;if(b<=0)continue;
   float h=(4.4f+u*8.15f)*(.62f+.35f*sin(x*PI));
   V v={-3.1f+10.7f*x+9.41f*a,side*(2.f+u*6+hash(i+822)*4),h};
   V p=o+V{(x-.5f)*6.54f,side*(1.16f+.48f*a),.058f}+v*b-Z*(4.905f*b*b);
   if(p.z<.04f)continue;
   float fade=sat((1.87f-b)*1.41f);
   if(i%13==0)plume(p,.068f+.77f*b,0xd8ab82,.074f*fade);
   else{
    float scale=(.006f+.039f*powf(a,4))*(1-.31f*b);
    V drop=(v-Z*(9.81f*b))*(.008f*sat(2-1.45f*b));
    color(i%4==0?0x3c2619:i%4==1?0x856340:0xf3e9cc,.89f*fade);
    vertex(p-ax*scale);vertex(p+ax*scale);vertex(p+drop+ay*scale);
   }
  }
 }
 // 两圈不同时抵达的泡沫在水面向外扩散，随时间破碎
 for(int j=0;j<3;j++)for(int i=0;i<188;i++){
  float b=t-j*.121f;if(b<0)continue;
  if(hash(i+43*j)<.12f+.25f*b)continue;
  for(int ix:{0,1,2,2,3,0}){
   int l=i+int(ix==1||ix==2);float k=l*PI/94;
   float w=1.62f+7.14f*b+.14f*sinf(k*8)+.25f*hash(l)+int(ix>=2)*(.32f+.4f*hash(i));
   color(j?0xe8d4b5:0x402a19,sat((1.84f-b)*.72f)*.58f);
   vertex(o+V{(w+2.f)*cosf(k)+b*3,w*sinf(k),.103f+.08f*hash(i)});
  }
 }
}
