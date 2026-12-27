// 港城与山水灯城。街区基座先查询邻近车道，另设码头、吊机和系泊区。
void sideWall(V a,V b,float h,int c,Material mat,float seed,float base=0){
 V rise=Z*h;float w=(b-a).len();
 mesh.quad(a,b,b+rise,a+rise,c,mat,{0,base,seed,.71f},{w,base,seed,.71f},{w,base+h,seed,1},{0,base+h,seed,1});
}
void walls(V base,V x,V y,float height,int colour,Material m,float seed){
 V a=base-x-y,b=base+x-y,c=base+x+y,d=base-x+y;
 sideWall(a,b,height,colour,m,seed);
 sideWall(b,c,height,colour,m,seed+5);
 sideWall(c,d,height,colour,m,seed+13);
 sideWall(d,a,height,colour,m,seed+26);
 mesh.quad(a+Z*height,b+Z*height,c+Z*height,d+Z*height,palette.metal,Concrete);
}
// 市区与码头共用地块。记录实际建筑物高度，低处水面用它查询远处天际线，
// 不把驾驶舱高度的道路反射硬套到低十几米的水面上。
struct Parcel {V p;float x,y,top;int tint;};
vector<Parcel> blocks;
void place(V p,float x,float y,float top,int tint){blocks.push_back({p,x,y,top,tint});}
bool vacant(V p,float x,float y){
 for(const auto& b:blocks)if(abs(p.x-b.p.x)<x+b.x&&abs(p.y-b.p.y)<y+b.y)return false;
 return true;
}
void highrise(V p,float x,float y,float h,int c){
 Gen g{unsigned(abs(p.x*1024+p.y*77))};
 int n=h>85?16:10;
 int levels=g.index(3)+1;
 for(int u=0;u<levels;u++){
  float rise=h/levels;
  for(int k=0;k<n;k++){
   float a=2*PI*k/n,b=a+2*PI/n;
   V v=p+V{x*cosf(a),y*sinf(a),0},w=p+V{x*cosf(b),y*sinf(b),0};
   sideWall(v,w,rise,c,Facade,float(k)+p.x*.022f);
   mesh.beam(v,v+Z*rise,.138f,shade(c,1.18f));
   mesh.tri(v+Z*rise,w+Z*rise,p+Z*rise,0x5d7482,Concrete);
   mesh.beam(v+Z*rise,w+Z*rise,.19f,u?palette.secondary:0xc5dbdc,Line);
   if(u==levels-1&&k%4==0)mesh.beam(v+Z*(rise*.39f),v+Z*rise,.161f,palette.accent,Line);
  }
  p.z+=rise;x*=.86f;y*=.83f;
 }
 mesh.tube(p,p+Z*2.6f,x*.48f,x*.41f,0x495865,Steel,10);
 mesh.box(p+Z*3.21f,x*.27f,y*.22f,.79f,0x798186);
}
void waterfront(V p,float w,float d,float h,Gen& g){
 int tint=g.f()<.6f?0x597985:0x635c59;
 float z=6.42f;
 walls(p,east*w,north*d,z,tint,Facade,p.x*.085f);
 mesh.box(p+Z*z,w+.36f,d+.38f,.29f,0xc5c5b7,Concrete);
 mesh.box(p+Z*4.64f,w+.64f,d+.72f,.135f,shade(tint,1.19f));
 for(int sign:{-1,1}){
  V o=p+north*(d+.145f)*sign;
  for(int k=-3;k<=3;k++)
   mesh.box(o+east*(k*(w*.323f))+Z*2.26f,.29f,.26f,2.27f,0x989c9b,Concrete);
  mesh.box(o+Z*4.33f,w-.31f,.192f,.09f,0xffdc91,Line);
 }
}
void facadeFrame(V p,V x,V y,float rise){
 for(int sign:{-1,1}){
  V base=p+y*sign;
  float step=rise/max(2,int(rise/19));
  for(float z=0;z<rise-step*.6f;z+=step){
   V start=base+Z*z;
   if(int(z/step+.5f)%2==0)mesh.beam(start-x,start+Z*step+x,.17f,0xa8b5bc);
   else mesh.beam(start+x,start+Z*step-x,.17f,0xb8c9cd);
  }
 }
}
void tower(Gen& g,V base,float r,float height,bool slim){
 int tones[]={0x526879,0x697787,0x647d86,0x526b80,0x597c8b,0x647182,0x588392,0x695958};
 int colour=tones[g.index(8)],edge=shade(colour,1.31f);
 float w=r*g.range(.71f,.98f),depth=r*g.range(.54f,.89f);
 int floors=clamp(int(height/3.47f),3,71);
 float h=floors*3.47f;
 V x=east*w,y=north*depth;
 float form=value(int(base.x),int(base.y),4829);
 place(base,w,depth,base.z+h,colour);
 if(h>52&&form<.27f&&!slim){
  waterfront(base,w*1.12f,depth*1.18f,h,g);
  highrise(base+Z*6.72f,w*.916f,depth,h-6.72f,colour);return;
 }
 mesh.block(base-Z*1.76f,x*1.11f,y*1.15f,Z*2.19f,0x575e64,Concrete);
 int steps=floors>23&&g.f()>.52f?3:1;
 bool residential=g.f()<.34f;
 if(!slim&&form>.65f){
  waterfront(base,w*1.17f,depth*1.2f,h,g);
  base.z+=6.73f;
 }

 for(int p=0;p<steps;p++){
  float nominal=floorf(float(floors)/steps);
  float rise=3.47f*(p==steps-1?floors-(steps-1)*nominal:nominal);
  walls(base,x,y,rise,colour,residential?District:Facade,g.f()*76);
  if(!slim){
   if(!residential&&form<.57f&&rise>28)facadeFrame(base,x,y,rise);
   if(residential)for(float z=3.5f;z<rise-1.5f;z+=6.41f){
    for(int sign:{-1,1}){
     mesh.block(base+Z*z+y*sign,x*.85f,north*1.36f,Z*.119f,0xaab3b5,Concrete);
     mesh.block(base+Z*(z+.53f)+y*sign+north*(1.19f*sign),x*.85f,north*.064f,Z*.429f,0x526b78);
    }
   }
   for(int i:{-1,1})for(int j:{-1,1}){
    V corner=base+x*i+y*j;
    mesh.block(corner+Z*rise*.5f,east*.34f,north*.34f,Z*(rise*.5f+.45f),edge,Concrete);
    if(height>79&&j>0)mesh.block(corner+Z*rise*.5f,east*.365f,north*.362f,Z*(rise*.483f),i>0?palette.accent:0xffdb9a,Line);
   }
   if(!p)for(float a=10.4f;a<rise-.38f;a+=13.88f)
    mesh.block(base+Z*a,x*1.03f,y*1.034f,Z*.16f,edge,Steel);
  }
  base=base+Z*rise;
  mesh.block(base+Z*.15f,x*1.024f,y*1.02f,Z*.21f,p>0?0xffe1b7:edge,p==steps-1&&floors>19?Line:Concrete);
  x=x*.83f;y=y*.81f;
 }
 mesh.block(base+Z*1.12f,x*.73f,y*.62f,Z*1.17f,palette.metal,Steel);
 if(h>105&&g.f()>.42f){
  float pole=g.range(7.4f,24.f);
  mesh.tube(base+Z*2,base+Z*pole,.51f,.145f,palette.metal,Steel);
  mesh.box(base+Z*pole,.26f,.26f,.38f,0xff301e,Beacon);
 }
}
void skyline(){
 Gen g{unsigned(id*6019+88)};
 bool harbour=palette.world==Harbour;
 float pitch=harbour?48.f:67.f;
 for(float y=-632;y<616;y+=pitch){
  int district=0;
  for(float x=-612;x<786;x+=pitch){
   V p{x+g.range(-4,4),y+g.range(-5,5),0};
   float distance=survey.nearest(p.x,p.y,196.f);
   float r=g.range(9.1f,15.8f);
   if(distance<r*1.56f+(harbour?12.f:25.f)||!vacant(p,r*1.41f,r*1.41f))continue;
   if(abs(p.x-68)<53&&abs(p.y-427)<53)continue;
   if(!harbour&&(distance<108||p.y<162||g.f()>.39f))continue;
   float noiseCity=noise(p.x*.0052f,p.y*.0052f,11);
   bool core=abs(p.x-20)<134&&p.y>234;
   if(!core&&g.f()>(harbour?.66f:.4f)*smooth(noiseCity*1.63f))continue;
   p.z=max(palette.water,ground.height(p.x,p.y));
   if(p.z>palette.water+22||p.z>34)continue;
   float density=sat(.62f*noiseCity+.32f*smooth((distance-58.f)/97.f)+(core?.38f:0));
   float height=g.range(.415f,1.28f)*(31.f+112*density);
   if(distance<54)height=min(height,55.f);
   if(!harbour)height*=.63f;
   float size=min(pitch*.501f,distance-10.4f);
   mesh.box(p-Z*6,size,size,7.62f,0x878686,Concrete);
   if(distance<88.f){
    mesh.box(p+Z*1.682f,size-.13f,size-.13f,.084f,0x454c51,Steel);
    mesh.box(p+Z*1.765f,size*.70f,size*.7f,.079f,0x919795,Concrete);
    for(int side:{-1,1}){
     V x=p+north*(size-1.74f)*side;
     mesh.box(x+Z*1.767f,size-.45f,.107f,.014f,0xd2c691,Line);
    }
   }
   tower(g,p+Z*1.62f,r,height,distance>152.f);
   if(++district%4==0)mesh.end(1050);
  }
  mesh.end(1050);
 }
 // 港心地标。收分的玻璃塔身与塔冠构成单独的城市天际轮廓。
 V center{68,427,palette.water};
 if(!harbour||!survey.clear(center,64))return;
 center.z=max(center.z,ground.height(center.x,center.y));
 place(center,23,22,center.z+219,0x447186);
 mesh.box(center-Z*1.56f,39,41,4.1f,0x596270,Concrete);
 constexpr int rings=9,sides=12;
 for(int k=0;k<rings;k++){
  float t=float(k)/rings;
  float radius=24.2f-9.5f*t+3.6f*sinf(t*PI*2);
  V p=center+Z*(2.47f+k*23.8f);
  for(int j=0;j<sides;j++){
   float theta=j*PI*2/sides+t*.91f,theta2=theta+PI*2/sides;
   V a=p+V{cosf(theta)*radius,sinf(theta)*radius,0};
   V b=p+V{cosf(theta2)*radius,sinf(theta2)*radius,0};
   sideWall(a,b,23.8f,(k+j)%3?0x447186:0x638690,Facade,53.3f+j);
   mesh.beam(a,b,.21f,k%3==0?palette.secondary:0x739ca8,k%3==0?Line:Steel);
   mesh.beam(a,a+Z*23.8f,.25f,0x89a1a8);
   mesh.tri(a+Z*23.83f,b+Z*23.83f,p+Z*23.83f,0x657582,Steel);
  }
 }
 mesh.tube(center+Z*215,center+Z*256,3.9f,.42f,0x678394,Steel,12);
 mesh.box(center+Z*256,.6f,.6f,.82f,0xff3612,Beacon);
 mesh.end();
}
void crane(V p,int orientation){
 V x=east*orientation,y=north;
 int red=0xcc542c,metal=0x374a58;
 for(int sign:{-1,1}){
  V top=p+y*(sign*5.35f)+Z*27.4f;
  for(int j:{-1,1}){
   V base=p+x*(j*8.9f)+y*(sign*6.7f);
   mesh.beam(base,top+x*(j*4.7f),.72f,red);
   mesh.block(base+Z*.81f,x*2.9f,y*1.13f,Z*1.08f,metal);
  }
  V hook=top+Z*22.f-x*6.f;
  mesh.beam(top-x*6.f,hook,.56f,red);
  mesh.beam(top+x*6.f,hook,.4f,red);
  mesh.beam(top-x*27.f,top+x*47.f,.59f,red);
  mesh.beam(top-x*27.f+Z*3.1f,top+x*47.f+Z*3.1f,.34f,red);
  for(int a=-26;a<46;a+=4){
   mesh.beam(top+x*a+Z*((a+26)%8?2.82f:.3f),top+x*(a+4)+Z*((a+26)%8?.3f:2.82f),.15f,red);
  }
  for(int a:{-26,19,42})mesh.beam(hook,top+x*a+Z*3.11f,.077f,metal);
  glow(hook,0xff6546,3.21f,.76f);
  mesh.box(hook,.26f,.26f,.37f,0xff5731,Light);
 }
 mesh.block(p+Z*27.4f,x*27,y*6,Z*.81f,red);
 mesh.block(p-x*21+Z*30.57f,x*4.71f,y*4.8f,Z*2.34f,0xeee4d1);
 mesh.block(p+x*24+Z*24.13f,x*2.34f,y*3.01f,Z*2.42f,0xf2d29f);
 mesh.block(p+x*24+Z*23.63f,x*2.39f,y*3.05f,Z*1.13f,0x2e5462,Glass);
 for(int sign:{-1,1}){
  mesh.beam(p+x*24+y*(sign*1.42f)+Z*22,p+x*24+y*(sign*1.42f)+Z*12,.06f,metal);
 }
 mesh.block(p+x*24+Z*11.8f,x*2.83f,y*1.66f,Z*.39f,0xebb832);
}
void freightDocks(){
 Gen g{unsigned(id+787)};
 int colours[]={0x355c68,0x85453a,0xc4b69b,0x457a78,0xae6938,0x9b493a,0x294c61};
 for(int i=0;i<N;i+=65){
  auto a=route[i];V p=a.pos((i/65)%2?54.f:-54.f);p.z=palette.water;
  if(!survey.clear(p,48.f)||inTunnel(i,75)||!vacant(p,41,28)||g.f()<.32f)continue;
  place(p,47.f,29.f,p.z+16.f,0xb85d38);
  mesh.box(p-Z*.24f,32.f,27.f,2.16f,0x626b71,Concrete);p.z+=1.92f;
  int sign=a.right().x>0?-1:1;
  if(survey.clear(p+east*39*sign,21.f))crane(p,sign);
  for(int k=0;k<3;k++)for(int j=0;j<6;j++){
   int levels=1+g.index(4);
   V base=p+V{11.87f*k-21.f,j*2.86f+7.95f,0.f};
   for(int level=0;level<levels;level++){
    int c=colours[g.index(7)];
    V center=base+Z*(1.32f+level*2.68f);
    mesh.box(center,5.82f,1.36f,1.29f,c,Steel);
    for(int side:{-1,1})mesh.box(center+east*(side*5.78f),.079f,1.38f,1.31f,shade(c,.72f));
   }
  }
  mesh.end(620);
 }
}
void viaduct(int index){
 if(inTunnel(index,50.f))return;
 Section a=road(index);V span=a.right()+Z*a.bank,f=a.forward();
 V mid=a.p+Z*(26.3f+survey.launch(index));
 if(!survey.clear(a.p,24.f,index,42))return;
 int steel=palette.world==Harbour?(id==7?0xc4482e:0xd6d0bf):0xc5bca4;
 for(int sign:{-1,1}){
  V foot=a.p+span*(10.48f*sign);foot.z=palette.water-2;
  V top=mid+span*(6.83f*sign);
  V shoulder=a.p+span*(10.48f*sign)+Z*(6.5f+survey.launch(index));
  mesh.block(foot+Z*2.65f,a.right()*2.36f,f*2.46f,Z*1.4f,palette.metal,Concrete);
  mesh.beam(foot+Z*3,shoulder,1.41f,steel,Steel,1.14f);
  mesh.beam(shoulder,top,.99f,steel,Steel,1.42f);
  mesh.beam(shoulder+f*1.39f,top+f*1.39f,.104f,palette.accent,Line);
  mesh.beam(shoulder-f*1.39f,top-f*1.39f,.104f,palette.accent,Line);
  glow(top+Z*4.91f,palette.accent,3.55f,.85f);
  mesh.beam(top,top+Z*4.67f,.88f,steel,Steel,1.21f);
  mesh.beam(top+f*1.24f,top+f*1.24f+Z*4.84f,.19f,palette.accent,Light);
  for(int k:{-1,1})for(int j=0;j<5;j++){
   int m=wrap(index+k*(17+8*j));
   if(abs(route[m].curve)>.014f||survey.launch(m)>0||a.forward().dot(route[m].forward())<.94f)continue;
   V end=route[m].pos(sign*7.8f,.26f);
   V start=top+Z*(j*1.33f-6.7f)+span*(.34f*sign);
   // 仅搭设在直线外侧，跳车段和转弯内侧避免交缆。
   bool clear=true;
   for(int u=0;u<12;u++){
    float t=float(u)/12;
    auto roadSide=road(index+(m-index)*t);
    V beam=lerp(start,end,t)-roadSide.p;
    if(beam.z<survey.launch(int(index+(m-index)*t))+6.2f&&sign*beam.dot(roadSide.right())<7.52f)clear=false;
   }
   if(clear)mesh.beam(start,end,.061f,0xb3b5b4);
  }
 }
 mesh.block(mid,span*7.81f,f*1.03f,Z*.84f,steel);
 mesh.block(mid-Z*.7f,span*5.42f,f*1.04f,Z*.158f,palette.accent,Line);
 mesh.end(810);
}
void flyovers(){
 if(id==7)for(int station:{67,768,1276,2050,2548})viaduct(station);
 if(id==3)for(int station:{176,647,1375,1640,2340})viaduct(station);
 if(id==15)for(int station:{134,965,2112})viaduct(station);
 if(id==16)for(int station:{89,1103,1938,2380})viaduct(station);
}
void offshore(){
 Gen g{unsigned(7021+id)};
 // 潮汐能源站。净空外的涡轮和海面信标为远处弯道提供尺度参照。
 for(int i=0;i<14;i++){
  float t=2*PI*i/14;
  V p{64+485*cosf(t),-34+405*sinf(t),palette.water-3};
  if(ground.height(p.x,p.y)>palette.water+1.7f||!survey.clear(p,65))continue;
  float h=g.range(52,94);
  mesh.tube(p,p+Z*h,2.27f,.98f,0xbfc7c7,Steel,9);
  mesh.tube(p+Z*2,p+Z*8,2.34f,2.23f,0xd19339,Steel);
  V hub=p+Z*h;
  mesh.box(hub,1.63f,3.15f,1.58f,0xa7b9bc);
  for(int k=0;k<3;k++){
   float theta=t+2*PI*k/3;
   V f=east*cosf(theta)+Z*sinf(theta),l=f.cross(north);
   V o=hub-north*3.21f;
   auto tag=[&](V polar){return Tex{polar.x,polar.z,t,1};};
   mesh.tri(o,o,o,0xcad3d5,Rotor,tag(l*(-.65f)),tag(l*.71f),tag(f*30.2f));
   mesh.tri(o,o,o,0xb6c4c6,Rotor,tag(l*(-.68f)),tag(f*7.4f-l*1.39f),tag(f*30.2f));
  }
  mesh.box(hub+Z*1.73f,.17f,.17f,.22f,0xff6840,Light);
  mesh.end(1100);mesh.blocks.back().radius+=32;
 }
 for(int i=0;i<N;i+=66){
  auto &r=route[i];
  V p=r.pos(g.f()<.5f?-31.f:31.f);p.z=palette.water;
  if(!survey.clear(p,26.f))continue;
  mesh.tube(p-Z,p+Z*1.26f,2.13f,1.f,0xc1522d,Steel,9);
  mesh.tube(p+Z*1.23f,p+Z*3.26f,.31f,.20f,0xdbc59d,Steel,6);
  glow(p+Z*3.35f,0xffbb67,2.34f,.85f);
  mesh.box(p+Z*3.35f,.18f,.18f,.21f,0xffbc61,Light);
  mesh.end(300);
 }
}
void tunnelHalls(){
 if(palette.world==Aquarium)return;
 // 车道随起伏变化，洞室内缘与飞跃的实际高度一起抬升。
 for(auto [first,last]:tunnels){
  int middle=palette.world==Lantern?0x663934:0x596875;
  auto point=[&](int s,float theta){
   auto r=road(s);
   return r.p+r.right()*(10.03f*sinf(theta))+Z*(2.54f+(6.37f+ceiling[wrap(s)])*cosf(theta));
  };
  for(int s=first;s<last;s+=2){
   int t=min(s+2,last);
   for(int k=0;k<18;k++){
    float a=(k-9)*.226f,b=(k-8)*.226f;
    int colour=k<4||k>13?0xb8bfc5:middle;
    bool lit=k==4||k==13||k==8;
    auto p=point(s,a),q=point(s,b),r=point(t,a),w=point(t,b);
    mesh.quad(p,r,w,q,colour,Concrete);
    if(lit){
     float phi=.5f*(a+b);
     V inset=Z*.088f+route[s].right()*(.07f*sinf(phi));
     int strip=k==8||s%32<12?palette.accent:0xe2e5df;
     if((s-first)%18==0&&k!=8)glow(point(s,phi)-inset*1.7f,strip,2.68f,.66f);
     mesh.quad(point(s,phi-.024f)-inset,point(t,phi-.024f)-inset,point(t,phi+.024f)-inset,point(s,phi+.024f)-inset,strip,k==8?Line:Light);
    }
    if(s==first||t==last||(s-first)%18==0){
     bool gate=s==first||t==last;
     int track=t==last?last:s;V start=point(track,a),end=point(track,b);
     mesh.beam(start,end,gate?.52f:.156f,palette.metal);
     if(gate){
      V x=route[track].forward()*(t==last?.55f:-.55f);
      mesh.beam(start+x,end+x,.074f,palette.accent,Light);
     }
    }
   }
   if((s-first)%52==50)mesh.end(410);
  }
  mesh.end(510);
 }
}
// 蓝鲸航道的四座灯塔分别对应四个实际计时门。海港直道的灯塔仍作常明航标。
void lightTower(int station,int side,float key){
 auto r=road(station);
 // 过门后再往前布置塔身，让灯亮起的瞬间仍处在跟车镜头中。
 V lamp=r.p+r.forward()*(id==6?45.f:24.f)+r.right()*(side*(id==6?27.f:29.f))+Z*(10.6f+survey.launch(station));
 V base{lamp.x,lamp.y,palette.water};
 if(!survey.clear(base,19.f)){
  lamp=lamp-r.right()*(side*59.f);base={lamp.x,lamp.y,palette.water};
 }
 if(!survey.clear(base,15.f))throw runtime_error("beacon clearance at "+to_string(station));
 place(base,8,8,lamp.z+4,0xfbcd88);
 mesh.tube(base-Z*3,base+Z*1.2f,9.2f,8.3f,0x646667,Concrete,16);
 mesh.tube(base+Z,base+Z*2.2f,8.38f,8.18f,0xc2bfb2,Concrete,16);
 mesh.box(base+east*4+Z*3.6f,2.12f,2.56f,1.6f,0xc4573a,Steel);
 V low=base+Z*1.94f,high=lamp-Z*2.13f;
 for(int band=0;band<7;band++){
  float a=band/7.f,b=(band+1)/7.f;
  V start=lerp(low,high,a),end=lerp(low,high,b);
  mesh.tube(start,end,mix(4.2f,2.31f,a),mix(4.2f,2.31f,b),band%2?0xece6cf:0xb74532,Concrete,16);
  if(band==2||band==4){
   for(int k=0;k<6;k++){
    float theta=k*2*PI/6;
    V axis{cosf(theta),sinf(theta),0};
    mesh.block(lerp(start,end,.5f)+axis*mix(4.2f,2.31f,(a+b)*.5f),axis*.14f,axis.cross(Z)*.29f,Z*.56f,0xffd170,Line);
   }
  }
 }
 mesh.tube(high,high+Z*.89f,2.31f,3.61f,0x363f44,Steel,16);
 mesh.tube(high+Z*.87f,high+Z*1.11f,3.62f,3.62f,0xcc7643,Bronze,16);
 mesh.tube(lamp+Z*1.46f,lamp+Z*3.64f,3.36f,.31f,0x9e4234,Steel,16);
 mesh.tube(lamp+Z*3.61f,lamp+Z*5.23f,.12f,.061f,palette.metal,Steel,6);
 for(int k=0;k<16;k++){
  float a=2*PI*k/16,b=2*PI*(k+1)/16;
  V x{cosf(a),sinf(a),0},y{cosf(b),sinf(b),0};
  V u=lamp+x*2.19f,v=lamp+y*2.19f;
  mesh.beam(u-Z*1.14f,u+Z*1.61f,.089f,palette.metal);
  mesh.quad(u-Z*1.12f,v-Z*1.12f,v+Z*1.51f,u+Z*1.51f,0xffd37a,BeaconGlass,{a,0,key},{b,0,key},{b,1,key},{a,1,key});
  mesh.beam(lamp+x*3.42f,lamp+y*3.42f,.052f,palette.metal);
  mesh.beam(lamp+x*3.42f,lamp+x*3.42f-Z*1.11f,.061f,palette.metal);
 }
 lamps.push_back({lamp,key});
 mesh.end(995);
}
void beacons(){
 if(id==6){
  for(int i=0;i<4;i++)lightTower(gates[i],i==1?-1:1,float(gates[i]));
 }
 if(id==15){
  lightTower(166,1,0);
  lightTower(908,-1,0);
  lightTower(2151,1,0);
 }
 if(id==7){
  // 仅在五个落地后马上起漂的落点，沿外弯另加短航标。避免整条公路同样抢眼。
  for(int s:{540,1170,1765,1893,2470}){
   float sign=road(s+5).curve>0?-1.f:1.f;
   for(int met:{2,7,12}){
    auto r=road(s+met);V x=r.right(),y=r.forward(),p=r.pos(7.4f*sign);
    float h=met==2?2.62f:met==7?2.12f:1.65f;
    mesh.block(p+Z*(h*.5f),x*.097f,y*.114f,Z*(h*.5f),0x264659);
    mesh.block(p+Z*(h-.286f),x*.113f,y*.132f,Z*.206f,0x36e0df,Light);
    glow(p+Z*(h-.288f),0x4fdadd,met==2?1.43f:1.03f,.77f);
   }
   mesh.end(230);
  }
 }
}
void beams(){
 for(auto &l:lamps){
  V p=l.first;float key=l.second;
  mesh.quad(p,p,p,p,0xffcf85,BeaconHalo,{-1,-1,11,key},{1,-1,11,key},{1,1,11,key},{-1,1,11,key});
  for(int k=0;k<10;k++){
   float u=2*PI*k/10,v=2*PI*(k+1)/10;
   mesh.quad(p,p,p,p,0xffda92,Sweep,{0,u,key},{0,v,key},{1,v,key},{1,u,key});
  }
  mesh.end(465);
  mesh.blocks.back().radius=103.f;
 }
}
// 泊船按水线展开。艉楼、泊位、支承舷侧和货柜使用与街区相同的遮蔽与水面反射。
void hull(V p,V f,V x,float length,float width,float rise,int colour,int line){
 const float station[]={-1,-.95f,-.82f,-.58f,-.25f,.36f,.61f,.77f,.89f,.957f,1};
 const float breadth[]={.63f,.87f,.99f,1,1,1,.96f,.83f,.57f,.28f,.009f};
 const float height[]={.115f,.081f,.024f,0,0,0,.041f,.125f,.249f,.361f,.463f};
 for(int side:{-1,1}){
  V prior[5]={};
  for(int k=0;k<11;k++){
   float z=rise*(1+height[k]);
   V deck=p+f*(length*station[k])+Z*z,beam=x*(width*breadth[k]*side);
   V row[]={deck-Z*(z+rise*.39f)+beam*.72f,deck-Z*(z-rise*.226f)+beam*.88f,deck+beam,deck+beam+Z*(rise*.061f),deck+Z*(rise*.061f)};
   if(k==0&&side==1){
    mesh.quad(row[0],row[0]-beam*1.44f,row[1]-beam*1.76f,row[1],0x992f21);
    mesh.quad(row[1],row[1]-beam*1.76f,row[3]-beam*2,row[3],colour);
   }
   if(k){
    mesh.quad(prior[0],row[0],row[1],prior[1],0x822c1e);
    mesh.quad(prior[1],row[1],row[2],prior[2],colour);
    mesh.quad(prior[2],row[2],row[3],prior[3],line);
    mesh.quad(prior[3],row[3],row[4],prior[4],shade(colour,1.44f));
   }
   copy_n(row,5,prior);
  }
 }
}
void coaster(int station,int sign,float offset,int colours){
 Section r=road(station);V f=r.forward(),x=r.right();
 V p=r.p+x*(offset*sign);p.z=palette.water;
 // 预留装卸与掉头作业的水域，不能和桥墩、岛岸、灯塔共用地块。
 for(int k=-7;k<=7;k++){
  V center=p+f*(k*8);
  if(!survey.clear(center,22)||!vacant(center,14,14))return;
  for(int side:{-1,1}){
   V edge=center+x*(side*9.6f);
   if(ground.height(edge.x,edge.y)>palette.water-1.2f)return;
  }
 }
 int steel=0x313943,paint=colours?0x224f66:0x303438,ivory=0xc7c9ba;
 hull(p,f,x,57.1f,9.86f,4.7f,paint,0xccad6c);
 V deck=p+Z*4.96f,stern=deck-f*37.61f;
 // 艉机舱上叠三层生活区，驾驶台两翼探出，灯点按舷侧着色。
 mesh.block(stern+Z*2.53f,f*7.25f,x*8.52f,Z*2.53f,ivory);
 for(int j=0;j<3;j++){
  V level=stern+Z*(6.43f+2.75f*j)+f*(.6f*j);
  mesh.block(level,f*6.05f,x*6.29f,Z*1.396f,ivory);
  mesh.block(level+Z*1.345f,f*6.44f,x*6.67f,Z*.13f,0x6c806e);
  for(int d:{-1,1}){
   for(int k=-2;k<=2;k++){
    V q=level+x*(d*6.32f)+f*(k*2.28f)+Z*.31f;
    mesh.block(q,x*.057f,f*.539f,Z*.41f,k==1||!j?0xffc27b:0x284c61,k==1||!j?Line:Glass);
   }
   V step=level-f*6.83f+x*(d*6.3f);
   mesh.beam(step-Z*1.32f,step+Z*1.43f+f*2,.42f,ivory);
  }
 }
 V bridge=stern+f*2.36f+Z*15.01f;
 mesh.block(bridge,f*4.71f,x*8.25f,Z*1.69f,ivory);
 mesh.block(bridge+Z*.29f,f*4.81f,x*8.31f,Z*.742f,0x354957,Glass);
 for(int k=-4;k<=4;k++)mesh.block(bridge+Z*.29f+f*4.84f+x*(k*1.69f),f*.067f,x*.084f,Z*.83f,ivory);
 mesh.block(bridge+Z*1.72f,f*4.92f,x*8.55f,Z*.136f,0x35464a);
 for(int side:{-1,1}){
  int tone=side>0?0x35f8b6:0xff4321;
  V q=bridge+x*(side*8.49f)+Z*.91f;
  mesh.box(q,.176f,.181f,.225f,tone,Light);
  glow(q,tone,2.64f,.66f);
 }
 V radar=bridge+Z*9.37f;
 mesh.tube(bridge,radar,.274f,.123f,ivory,Steel,7);
 mesh.beam(radar-Z*1.65f-x*3.31f,radar-Z*1.65f+x*3.31f,.16f,ivory);
 mesh.beam(radar-Z*3.66f-x*2.18f,radar-Z*3.66f+x*2.18f,.137f,ivory);
 mesh.box(radar,.148f,.148f,.19f,0xfef6c0,Light);glow(radar,0xffe084,2.7f,.93f);
 for(int side:{-1,1}){
  V stack=stern-f*8.18f+x*(side*2.67f);
  mesh.block(stack+Z*6.6f,f*1.85f,x*1.5f,Z*6.7f,0x95472a);
  mesh.block(stack+Z*13.7f,f*1.92f,x*1.53f,Z*.78f,steel);
  mesh.block(stack+Z*10.84f,f*1.92f,x*1.53f,Z*.61f,ivory);
 }
 // 标准箱列，舷侧压筋、角柱和舱口围板保留在近景。
 int boxes[]={0x3c6c78,0x8d3c28,0xd6d0bb,0x497773,0xb7833b,0xb14f29,0x204161};
 Gen g{unsigned(station+1602)};
 for(int bay=0;bay<5;bay++){
  V q=deck+f*(bay*12.59f-21.86f);
  int top=2+g.index(3);
  mesh.block(q+Z*.22f,f*6.11f,x*8.75f,Z*.26f,steel);
  for(int lane=0;lane<6;lane++){
   int count=top-int(g.f()<.27f);
   for(int k=0;k<count;k++){
    int c=boxes[g.index(7)];V box=q+x*(2.535f*(lane-2.5f))+Z*(1.78f+2.61f*k);
    mesh.block(box,f*6.05f,x*1.22f,Z*1.29f,c);
    for(int d:{-1,1})mesh.block(box+f*(6.03f*d),f*.081f,x*1.23f,Z*1.31f,shade(c,.71f));
    if(lane==0||lane==5)for(int rib=-6;rib<=6;rib++)
     mesh.block(box+f*(rib*.84f)+x*(lane==0?-1.23f:1.23f),f*.075f,x*.057f,Z*1.16f,shade(c,.83f));
   }
  }
  place(q,8,8,q.z+top*2.61f,boxes[bay]);
 }
 V bow=deck+f*47.55f+Z*.93f;
 mesh.block(bow+Z*.59f,f*4.59f,x*4.65f,Z*.91f,paint);
 mesh.tube(bow,bow+Z*8.24f,.236f,.117f,ivory,Steel);
 for(int d:{-1,1})mesh.beam(bow+Z*6.55f,bow+x*(d*3.23f),.056f,steel);
 glow(bow+Z*8.27f,0xffe4b9,2.67f,.79f);
 mesh.box(bow+Z*8.27f,.15f,.15f,.18f,0xffe4b9,Light);
 place(stern,10,10,bridge.z+2,ivory);
 for(int k=-6;k<=6;k++)place(p+f*(k*9),12,12,p.z+5.f,paint);
 mesh.end(850);
}
void seaFreight(){
 if(id==3){
  coaster(120,1,37,1);coaster(351,-1,34,0);coaster(580,1,40,1);coaster(1520,-1,42,0);
 }
 if(id==16){
  coaster(112,1,34,1);coaster(940,1,42,0);coaster(1870,1,36,1);coaster(2380,-1,38,0);
 }
}
void metropolis(){
 beacons();seaFreight();
 if(palette.world==Harbour){freightDocks();flyovers();}
 if(palette.world==Harbour||palette.world==Aquarium)skyline();
 if(palette.world==Aquarium)offshore();
 tunnelHalls();
}
