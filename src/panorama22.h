V ridePoint(){return point22(me.s).at(me.x,altitude+(ride==7?1.97f:train21()?.17f:.055f));}
void rideLook(){
 auto a=point22(me.s);
 V p=ridePoint(),f=a.f(),r=a.r();
 float span[]={1.11f,1.62f,1.8f,4.52f,4.67f,5.1f,3.46f,11.68f};
 float scale=span[ride];
 float t=clockT*.173f;
 V target=p+Z*(ride==7?3.6f:ride<2?1.3f:2.03f);
 if(ride==5)target=target-f*11;
 if(ride==1)target=target+f*1.39f;
 if(!trial||phase==Finish){
  int sign=ride==6?-1:1;
  eye=target+f*scale*(3.79f+1.58f*sinf(t))+r*(scale*(ride==1?3.63f:5.33f)*sign)+Z*(scale*(1.38f+.62f*cosf(t)));
  aim=target;look(36,-.338f);return;
 }
 int c=rideCam;if(c!=2&&train21())c=1-c;
 if(ride==3&&me.s>1760&&me.s<2210)c=0;
 if(c==0){
  eye=target-f*(scale*(ride==7?6.15f:5.82f))+r*(.42f*scale)+Z*(scale*(ride==6?2.4f:1.75f));
  aim=target+f*(scale*2.62f)-Z*(ride==6?scale*.76f:0);
 }else if(c==1){
  eye=target+f*(scale*3.78f)+r*(scale*5.14f)+Z*(scale*1.58f);aim=target;
 }else{
  eye=target-f*scale*2+r*scale*.47f+Z*scale*5.72f;aim=target+f*scale*1.19f;
 }
 if(ride==3&&me.s>1760&&me.s<2210){eye=target-f*10.f+Z*3.6f;aim=target+f*9;}
 look(53+min(8.f,me.v*.093f),0,ride>=6?7*tale.bank:0);
}
void backdrop22(){
 using namespace Field;
 auto &g=tale;auto &city=landmarks22;
 int range=ride<3?431:ride<5?684:ride==5?1096:1470;
 int width=ride<3?6:ride<6?12:24;
 int anchor=int(me.s)/width*width;
 float L=g.len();
 auto lane=[&](float s,float t,float lo,float hi,float z,int color,int m=74){
  auto a=point22(s),b=point22(t);
  Stunt::quad(a.at(lo,z),a.at(hi,z),b.at(hi,z),b.at(lo,z),color,m);
 };
 auto flow=[&](int j){return ride==1&&(j>726&&j<873||j>1140)||ride==4&&j>3550&&j<4780||ride==5&&j>5150&&j<12200||ride==6;};
 for(int j=anchor-range/width*width;j<anchor+range;j+=width){
  int b=j+width;auto a=point22(j),next=point22(b);
  if((a.p-eye).dot(view)<-236&&ride<6)continue;
  bool river=flow(j),air=ride==7;
  float base=ride==0?7:ride==1?6.2f:ride==2?6:ride>=6?32.f:3.74f;
  int earth=ride==0?0xba8247:ride==7?0x787569:ride==2?0x695542:0x485838;
  float depth=river?ride==5?-19:ride==4?-12:-3.7f:-.34f;
  bool runway=ride==7&&(j<2710||j>L-2616);
  int ground=ride==0?0xba905b:ride==1?0x7c766e:ride==2?0x604c39:train21()?0x635c52:0x555961;
  if(ride<6||runway)lane(j,b,-base,base,0,ground,ride==1?81:runway?82:74);
  if(ride==1)for(int i=0;i<6;i++)lane(j+i,j+i+.041f,-6.1f,6.1f,.017,0x40403c);
  if(ride==6){
   for(int d:{1,-1}){
    auto bank=[&](float x,float w){
     float v=cosf(x*.021f+d*.7f);
     return point22(x).at(d*(82+12*v+w*24),-4.3f+min(1.f,w)*6.39f+min(1.f,w*.47f)*v*2.3f);
    };
    for(int i=0;i<4;i++)Stunt::quad(bank(j,i),bank(b,i),bank(b,i+1),bank(j,i+1),i==0?0x756650:0x44532e,74);
   }
  }
  if(ride==0||ride==2)for(int d:{-1,1})lane(j,b,.753f*d,1.026f*d,.021,0x886642);
  if(ride==6&&!runway)lane(j,b,-base,base,depth,river?0x286476:earth,river?77:74);
  if(runway&&j%48==0)lane(j,j+16,-.44,.44,.036,0xf7f0d8);
  if(train21()&&abs(j-me.s)<277)for(int i=0;i<width;i++)lane(j+i,j+i+.29,-1.41,1.41,.041,0x422c1d,70);
  for(int d:{-1,1}){
   if(train21()){
    lane(j,b,d*.705f,d*.805f,.157f,0xabac9f,70);
    Stunt::quad(a.at(d*.752f,.039f),a.at(d*.752f,.154f),next.at(d*.752f,.154f),next.at(d*.752f,.039f),0x675e54,70);
    if(ride==5){
     lane(j,b,d*3.21f,d*3.73f,.7f,0xbcbeb5,70);
     Stunt::quad(a.at(d*3.71f,.7f),next.at(d*3.71f,.7f),next.at(d*3.71f,-2),a.at(d*3.71f,-2),0x969995,70);
     if(d<0)lane(j,b,-.012f,.012f,6.6f,0x272726,70);
    }
   }
   if(runway){
    lane(j,b,d*29.3f,d*29.61f,.042,0xffeae2);
    lane(j,j+1,d*30,d*30.79f,.19,0x84d6fd,72);
    if(j>9750&&j<10011)lane(j,j+16,d*11,d*17,.064,0xf6f5e7);
   }
   float foot=ride>=6?183.f:ride==0?28:ride==1?22.f:55.f;
   if(!air||runway)lane(j,b,d*(base-.26f),d*foot,depth,river?0x22586b:earth,river?77:74);
  }
 }
 if(ride==7){
  for(float s:{0.f,L-2421})for(int j=0;j<3;j++)lane(s+6*j,s+6*j+3,-27,27,.068,0xf8f7e7);
 }
 if(ride==6)for(float s:{0.f,1660.f,L}){
  float z=s==1660?8:.025f;
  float offset=s==1660?-6:0;
  lane(s-27,s+27,offset-26,offset+26,z,0x5c625f);
  for(int d:{-1,1})lane(s-7,s+7,offset+5*d,offset+7*d,z+.04f,0xffe493,72);
  lane(s-1,s+1,offset-5,offset+5,z+.04f,0xffe493,72);
 }
 auto put=[&](Kit &v,int k,float s,float x,float z=0,float sc=1,float angle=0){
  if(abs(s-me.s)>range+320)return;
  auto a=point22(s);v.at(k,a.at(x,z),a.h/D+angle,{sc,sc,sc});
 };
 city.begin();
 for(int j=int(me.s)/20*20-range/20*20;j<me.s+range;j+=20){
  float q=.5f+.5f*sinf(j*75.37f);
  if(ride==0&&j%180==0)put(city,0,j,j%360?22:-24,-.3,.76f+q*.42f);
  if(ride==1){
   if(!flow(j)&&j>0&&j<1120)for(int d:{-1,1}){
    put(city,1,j,d*11,-.33f,.94f+.19f*q,d>0?180:0);
    if(q>.52f)put(city,1,j+10,d*11.85f,-.43f,.91f,d>0?180:0);
   }else if(flow(j)&&j%60==0)put(city,12,j,14,-3.52);
  }
  if(ride==2&&j%40==0)put(city,2,j,(j%80==0?1:-1)*(16+4*q),-.4f,1,j%80==0?180:0);
  if(ride==3&&j%120==0)put(city,2,j,-38,-1,.67f);
  if((ride==4||ride==6)&&!flow(j)&&j%60==0)put(city,7,j,-21,-.16f,.9+q*.49);
  if((ride==4||ride==5)&&flow(j)&&j%200==0){put(city,5,j,0,-.41f,ride==5?1.04f:.72f);put(city,12,j+84,-32,ride==5?-18.71f:-11.7f);}
  if(ride==5&&!flow(j))for(int d:{1,-1})put(city,6,j,d*(42+q*32),-2,.36f+.78f*q);
  if(ride==5&&j%60==0)put(city,13,j,-3.6f);
  if(ride==6){
   if(j%240==0)put(city,12,j,43+q*29,-3.64f,.84f+q*.46f,j%480==0?0:155);
   for(int d:{-1,1}){
    if(j%40==0)put(city,14,j,d*(105+q*37),1,1.21f);
    if(j%120==0){put(city,7,j,d*(98+q*33),1.9f,1.44f,d>0?180:0);put(city,15,j,78*d,-3.08f,1,90);}
   }
  }
  if(ride==7&&j%100==0&&j>2550&&j<9620){put(city,14,j,123,-1,2.3f);put(city,14,j+88,-134,-1,2.22f);}
  if(ride==7&&j%180==0&&(j<2100||j>10100))put(city,8,j,-161,0,.41f+q*.35f);
  if(ride==1&&(j<0||j>1100)&&j%40==0)put(city,12,j,-13,-2.93f);
  if((ride==3||ride==4)&&!flow(j)&&j%60==0)put(city,14,j,-45,-2);
  if(ride==2&&j%100==0)put(city,3,j+17,17,-1);
  if(ride==4&&j%120==0&&!flow(j))put(city,1,j,-28,-2,.91f);
  if(train21()&&j%280==0)put(city,11,j,-2.5f);
 }
 if(ride==0)for(int j=0;j<3;j++)for(int d:{1,-1})put(city,10,312+536*j,g.side(j)+2.15f*d);
 if(ride==2){put(city,3,407,-10);put(city,3,L,10);}
 if(ride==3){for(int i=0;i<24;i++)put(city,9,1820+i*13,0);for(int d:{-1,1})for(int p:{1370,3050})put(city,11,p,3*d);}
 if(ride==4)put(city,4,2780,-6.63f);
 if(train21())for(float s:{0.f,L})put(city,4,s,-6.66f);
 if(ride==6)for(int j=-2;j<=2;j++){put(city,7,1660+j*9,-6,.14f,.93f);put(city,7,L+j*10,-38,-.49f,1);}
 if(ride==7){put(city,8,166,94);put(city,8,L-1804,-122);}
 city.end();kit.begin();
 if(ride==1)for(int j=0;j<10;j++){
  auto a=point22(100+113*j);
  kit.at(5,a.at(g.side(j)*.76f,-.054f),a.h/D,{.92,1.56,.294});
 }
 if(ride==6){
  for(float s:{0.f,1660.f,L}){auto a=point22(s);kit.at(14,a.at(s==1660?-6:0,-3.99f),a.h/D,{24.4f,24.f,s==1660?2.92f:.97f});}
 }
 for(int j=int(me.s)/10*10-370;j<me.s+424;j+=10){
  float q=.5f+.5f*cosf(j*25.39f);
  if(ride==0&&j%30==0)put(kit,6,j,j%60==0?12:-16,-.68f,1+3*q);
  if((ride==1||ride==3||ride==4)&&!flow(j)&&abs(j-me.s)<242){
   for(int d:{-1,1})if((ride!=1||q<.52f)&&(!train21()||d<0||j%40==0))put(kit,ride==3?9:17,j+6,d*(ride==1?8.4f:14+18*q),-.82f,.66f+.83f*q,j*3);
  }
  if(ride==7&&(j<2150||j>10330)&&j%100==0)put(kit,12,j,147,-.7,1.16f);
 }
 if(ride==4&&abs(me.s-2780)<168){
  auto a=point22(me.s-17);
  float u=g.done?1:eased(g.dwell/2.9f);
  auto h=point22(2771);V dest=a.at(-1.64f,1.12f);
  if(u<.99f){
   kit.at(15,h.at(-5.4f,.95f),h.h/D-68);
   V p=h.at(-4,.94f)+(dest-h.at(-4,.94f))*u+Z*(.04f*abs(sinf(13*elapsed)));
   kit.at(16,p,h.h/D-71,{.83f,.83f,.79f});
  }
 }
 if(ride==6&&abs(me.s-1660)<313){
  V roof=point22(1660).at(-6,8.12f),winch=ridePoint()+point22(me.s).r()*1.65f;
  float u=g.done?1:eased((g.dwell-1.24f)/1.71f);
  if(u<.99f){
   kit.at(15,roof+(winch-roof)*u,42,{.8f,.81f,.78f});
   kit.at(16,roof+V{1.71f,1.88f,0},164);
  }
 }
 if(ride==2&&abs(me.s-407)<80)kit.at(16,point22(407).at(-5.1f),-78);
 kit.end();
 if(ride==6&&g.dwell>0&&!g.done){
  V hook=point22(1660).at(-6,9.35f),end=ridePoint()+point22(me.s).r()*1.63f+Z*1.62f;
  V start=end+(hook-end)*(eased(g.dwell/1.26f)*(1-eased((g.dwell-1.24f)/1.71f)));
  Stunt::quad(end,end+V{.047f,.047f,0},start+V{.047f,.047f,0},start,0xf6bf53,70);
 }
 if(ride==2&&g.dwell>0){
  V tap=point22(407).at(-7,4.51f),fill=ridePoint()+Z*1.91f;
  for(int i=0;i<15;i++){
   float u=i/15.f,v=(i+1)/15.f;
   auto hose=[&](float f){return tap+(fill-tap)*f-Z*(3*f*(1-f));};
   Stunt::quad(hose(u),hose(u)+Z*.129f,hose(v)+Z*.129f,hose(v),0x22211c,70);
  }
 }
 eras.begin();
 if(ride<=1)for(float s:{44.f,L-15})put(eras,13,s,0,0,.83f);
 eras.end();
}
