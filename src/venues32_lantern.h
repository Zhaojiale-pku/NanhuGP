// 传统木构街区。屋檐逐段起翘，坡度与屋脊、瓦垄连续。道路外的牌楼由实际净空决定。
void lantern(V center,float r,int c,bool detailed=false){
 glow(center,shade(c,1.23f),r*(detailed?5.2f:4.37f),detailed?.91f:.73f);
 constexpr int count=8;
 constexpr float z[]={-.82f,-.62f,0,.62f,.82f};
 constexpr float scale[]={.49f,.86f,1.0f,.86f,.49f};
 int levels=detailed?4:2;
 auto point=[&](int i,float theta){
  return center+V{cosf(theta)*scale[i],sinf(theta)*scale[i],z[i]}*r;
 };
 for(int i=0;i<count;i++){
  float a=i*PI*2/count,b=(i+1)*PI*2/count;
  for(int j=0;j<4;j+=4/levels){
   int k=j+4/levels;
   mesh.quad(point(j,a),point(j,b),point(k,b),point(k,a),c,Silk,
    {float(i),j*.25f},{float(i+1),j*.25f},{float(i+1),k*.25f},{float(i),k*.25f});
  }
 }
 for(float sign:{-1.f,1.f}){
  V t=center+Z*(r*.82f*sign);
  mesh.tube(t,t+Z*(sign*.17f*r),r*.52f,r*.44f,0xc08731,Bronze,6);
 }
 mesh.tube(center-Z*.96f*r,center-Z*r*1.79f,r*.09f,r*.16f,0xc73620,Silk,4);
}
void roof(V top,float w,float d,float h,int tint,bool rich,Gen& g){
 int tiles=g.f()>.26f?0x30434a:0x474944;
 int gold=palette.world==Lantern?0xc68a38:0x8e7a5e;
 auto point=[&](int edge,float ratio,float rise){
  V outer[4]={{-w,-d,0},{w,-d,0},{w,d,0},{-w,d,0}};
  V crest[4]={{-w*.637f,0,h},{w*.637f,0,h},{w*.637f,0,h},{-w*.637f,0,h}};
  V p=lerp(outer[edge],outer[(edge+1)%4],ratio);
  V q=lerp(crest[edge],crest[(edge+1)%4],ratio);
  float k=abs(2*ratio-1);
  float concave=.36f*k*k*k*k;
  p.z=h*concave;
  q.z+=.061f*h*k*k;
  V result=lerp(p,q,rise);
  result.z-=h*.77f*rise*(1-rise);
  return top+result;
 };
 for(int edge=0;edge<4;edge++){
  int n=rich?(edge%2?7:13):5,levels=rich?4:2;
  for(int i=0;i<n;i++){
   float a=float(i)/n,b=float(i+1)/n;
   V p=point(edge,a,0),q=point(edge,b,0);
   mesh.quad(p,q,q-Z*.29f,p-Z*.29f,tint,Steel);
   mesh.tri(top-Z*.38f,p-Z*.29f,q-Z*.29f,0x5f3426,Steel);
   if(rich){
    V z=Z*.18f;
    mesh.quad(p-z,q-z,q-z*.59f,p-z*.59f,0xf29e43,Line);
   }
   for(int j=0;j<levels;j++){
    float t=float(j)/levels,u=float(j+1)/levels;
    V a0=point(edge,a,t),b0=point(edge,b,t),a1=point(edge,a,u),b1=point(edge,b,u);
    mesh.quad(a0,b0,b1,a1,tiles,Tiles);
    if(!i)mesh.beam(a0+Z*.11f,a1+Z*.11f,rich?.19f:.132f,gold,Bronze);
   }
  }
  V corner=point(edge,0,0);
  V diag={(edge==0||edge==3)?-.59f:.59f,edge<2?-.44f:.44f,.74f};
  mesh.beam(corner,corner+diag,.15f,gold,Bronze);
  if(rich){
   mesh.beam(corner+diag,corner+diag+Z*.46f,.128f,gold,Bronze);
   mesh.tube(corner-Z*.21f,corner-Z*.64f,.038f,.034f,0x75472e,Steel,4);
   lantern(corner-Z*1.02f,.44f,edge%2?0xf75c24:0xf45020);
  }
 }
 mesh.beam(point(0,.0f,1.f),point(0,1.f,1.f),.226f,gold,Bronze);
}
void mansion(Gen& g,V p,float w,float d,int floors,bool rich){
 int paint=g.f()>.4f?0x793127:0x582f21;
 place(p,w,d,p.z+4.28f*floors+2,0xe3934b);
 mesh.box(p-Z*3,w*1.11f,d*1.18f,3.59f,0x9c9b89,Concrete);
 p.z+=.57f;
 for(int k=0;k<floors;k++){
  float f=1-k*.108f,h=k==0?4.86f:4.03f;
  walls(p,east*(w*f*.84f),north*(d*f*.78f),h,paint,Gable,g.f()*123);
  mesh.box(p+Z*(h-.31f),w*f,d*f,.29f,paint);
  for(int i:{-1,1})for(int j:{-1,1}){
   V o=p+V{w*i*.90f,d*j*.924f,0}*f;
   mesh.tube(o,o+Z*h,.26f,.216f,paint,Bark,6);
   if(rich){
    mesh.box(o+Z*.24f,.375f,.373f,.24f,0xb8b097,Concrete);
    mesh.box(o+Z*(h-.54f),.51f,.47f,.13f,0x9f6a36,Bronze);
    mesh.box(o+Z*(h-.39f),.71f,.54f,.12f,0xa05e2b,Bronze);
   }
  }
  if(k<floors-1){
   mesh.box(p+Z*h,w*f*1.021f,d*f*1.052f,.126f,0x38484a,Tiles);
   mesh.box(p+Z*(h-.056f),w*f*1.024f,d*f*1.057f,.064f,0xffb455,Line);
  }
  p.z+=h;
 }
 float f=1.f-(floors-1)*.108f;
 roof(p,w*f*1.201f,d*f*1.27f,w*.35f,paint,rich,g);
}
void pagoda(V base,float radius,int floors){
 Gen g{unsigned(radius*1181)};
 place(base,radius*.84f,radius*.84f,base.z+floors*radius*.46f,0xea833f);
 float h=radius*.50f;
 int roofTint=0x34444c;
 mesh.tube(base-Z*9,base+Z*.07f,radius*1.62f,radius*1.24f,0x95907f,Concrete,8);
 for(int k=0;k<floors;k++){
  float w=radius*(1.f-k*.092f);
  for(int side=0;side<8;side++){
   float a=(side+.5f)*PI*.25f,b=a+PI*.25f;
   V x={cosf(a),sinf(a),0},y={cosf(b),sinf(b),0};
   V p=base+x*w*.63f,q=base+y*w*.63f;
   sideWall(p,q,h,0x682c24,Gable,side*3+k*.27f);
   mesh.tube(p,p+Z*h,.27f,.223f,0x953d2b,Bark,6);
   mesh.beam(p+Z*.44f,q+Z*.44f,.147f,0xc37a3b,Bronze);
   V e=base+x*w+Z*(h+.64f),r=base+y*w+Z*(h+.64f),m=(e+r)*.5f-Z*.82f;
   V t=base+Z*(h+w*.274f);
   mesh.tri(e,m,t,roofTint,Tiles);mesh.tri(m,r,t,roofTint,Tiles);
   mesh.beam(e,m,.171f,0xb38236,Bronze);mesh.beam(m,r,.173f,0xb38236,Bronze);
   mesh.beam(e-Z*.202f,m-Z*.202f,.075f,0xffaa42,Light);
   mesh.beam(m-Z*.202f,r-Z*.202f,.075f,0xffaa42,Light);
   mesh.beam(e,e+x*.83f+Z*.69f,.17f,0xc88e39,Bronze);
   if(k%2==0)lantern(e-Z*.72f,g.range(.32f,.48f),0xff5328);
  }
  base.z+=h+.67f;h*=.916f;
 }
 mesh.tube(base,base+Z*(radius*.73f),radius*.089f,.08f,0xc09135,Bronze,8);
 for(int step=0;step<6;step++){
  V a=base+Z*((.18f+step*.086f)*radius);
  mesh.tube(a,a+Z*.44f,(.144f-.018f*step)*radius,.19f,0xffb74c,Line,8);
 }
 mesh.end(925);
}
void celebrations(){
 Gen g{unsigned(6812+id)};
 int red=0x993d28;
 for(int s=0;s<N;s+=36){
  if(inTunnel(s,19)||survey.pane[s]||survey.launch(s)>0)continue;
  float sign=g.f()<.5f?-1.f:1.f;
  if(id==26&&s%144<108)sign=1.f;
  for(int pass=0;pass<(id==26||id==17?2:1);pass++,sign=-sign){
   V p=route[s].pos(sign*8.44f);
   if(!survey.clear(p,11.6f,s,23))continue;
   V x=route[s].right()*sign,y=route[s].forward(),top=p+Z*4.65f;
   mesh.block(p-x*.45f-Z*.19f,x*.745f,y*.38f,Z*.24f,0x8e8d88,Concrete);
   mesh.tube(p-Z*.1f,top+Z*.42f,.128f,.096f,red,Bark,7);
   mesh.beam(top-x*.9f,top+x*1.54f,.092f,red);
   mesh.tube(p,p+Z*.42f,.32f,.23f,0x9e978a,Concrete);
   mesh.box(top+Z*.5f,.151f,.148f,.13f,0xf5ab42,Light);
   for(int i=0;i<2;i++)lantern(top-x*.62f-Z*(.56f+1.19f*i),.461f,i?0xeb381a:0xfd6328,true);
   // 檐灯沿护栏外侧悬挂，保留飞跃和追尾镜头的中间空间。
   V old=top+x*1.34f;
   for(int k=1;k<=8;k++){
    int i=wrap(s+3*k);
    if(inTunnel(i,1)||survey.pane[i])break;
    V z=route[i].pos(sign*9.78f,4.65f-1.51f*sinf(PI*k/8.f));
    if(!survey.clear(z,10.9f,i,24))break;
    mesh.beam(old,z,.039f,0xf9b054,Line);
    if(k%2==0)lantern(z-Z*.29f,.276f,g.f()<.46f?0xfd8535:0xea3519);
    old=z;
   }
   if((old-top).len()>2.56f){
    mesh.tube(old-Z*5.f,old+Z*.15f,.084f,.054f,red,Bark,5);
    mesh.beam(old-Z*4.87f,old-Z*4.8f-x*2.65f,.164f,palette.metal);
   }
  }
  mesh.end(305);
 }
}
// 灯船静泊在回廊外侧，先确认船头、船尾及两舷都有足够水深。
void festivalBoats(){
 if(id!=5&&id!=26)return;
 Gen g{unsigned(id+3894)};
 for(int s=0;s<N;s+=41){
  if(inTunnel(s,13))continue;
  auto r=road(s);
  int side=g.f()<.5f?1:-1;
  for(int v=0;v<4;v++,side=-side){
   V p=r.pos(side*g.range(18.f,38.f));p.z=palette.water;
   if(!survey.clear(p,17)||!vacant(p,8,8))continue;
   float a=.29f*sinf(s*1.69f);
   V f=r.forward()*cosf(a)+r.right()*sinf(a),x=f.cross(Z);
   bool water=true;
   for(int k:{-1,0,1})for(int j:{-1,1}){
    V q=p+f*(k*5.7f)+x*(j*1.7f);
    if(ground.height(q.x,q.y)>palette.water-.82f)water=false;
   }
   if(!water)continue;
   int wood=g.f()<.51f?0x643331:0x5d402f;
   hull(p,f,x,5.72f,1.49f,.87f,wood,0xfdb550);
   bool canopy=g.f()>.26f;
   V cabin=p-f*.56f+Z*.93f;
   if(canopy){
    for(int side:{-1,1}){
     V base=cabin+x*(side*1.28f);
     for(int k:{-1,0,1}){
      V leg=base+f*(2.33f*k);
      mesh.beam(leg,leg+Z*1.74f,.063f,wood,Bark);
      lantern(leg+Z*1.45f+x*(side*.23f),.26f,k?0xff4c11:0xfdae3d,true);
     }
     mesh.block(base+Z*.27f,f*2.44f,x*.052f,Z*.25f,wood,Bark);
     mesh.beam(base+Z*1.77f-f*2.51f,base+Z*1.77f+f*2.51f,.069f,0xffb451,Line);
    }
    for(int j=-4;j<4;j++){
     auto arc=[&](int k){return cabin+x*(1.63f*sinf(k*.39f))+Z*(1.71f+.739f*cosf(k*.39f));};
     V a=arc(j),b=arc(j+1);
     mesh.quad(a-f*2.76f,b-f*2.76f,b+f*2.76f,a+f*2.76f,0x325454,Tiles);
     for(int e:{-1,1})mesh.beam(a+f*(2.76f*e),b+f*(2.76f*e),.059f,0xbe9237,Bronze);
    }
   }else for(int k=-2;k<=2;k++)mesh.block(cabin+f*1.55f*k+Z*.164f,f*.19f,x*1.18f,Z*.11f,shade(wood,1.41f),Bark);
   V pennant=p+f*3.74f+Z*.981f;
   mesh.beam(pennant,pennant+Z*2.47f,.053f,wood,Bark);
   mesh.beam(pennant+Z*2.44f,pennant+Z*2.44f+f*.79f,.034f,wood,Bark);
   lantern(pennant+Z*2.08f+f*.68f,.42f,0xff5326,true);
   mesh.beam(p-f*4.29f+Z*1.76f,p-f*6.8f+x*2.5f,.085f,0xba8643,Bark);
   place(p,3,3,p.z+3,0xeb652f);mesh.end(396);
   break;
  }
 }
}
void lanternCity(){
 if(palette.world!=Lantern)return;
 Gen g{unsigned(id+348)};
 for(int y=-443;y<412;y+=38)for(int x=-503;x<623;x+=38){
  float u=x+g.range(-3,3),v=y+g.range(-3,3);
  float range=survey.nearest(u,v,146);
  if(range<28||range>139||g.f()>.57f)continue;
  V p{u,v,ground.height(u,v)};
  if(p.z>49||p.z<palette.water-2.6f)continue;
  float spread=abs(ground.height(u+8,v)-ground.height(u-7,v))+abs(ground.height(u,v+6)-ground.height(u,v-6));
  if(spread>11.1f)continue;
  p.z=max(p.z,palette.water);
  if(g.f()<.072f&&range>58)pagoda(p,g.range(9,14),g.index(3)+5);
  else mansion(g,p,g.range(7.6f,12.1f),g.range(4.9f,7.63f),g.index(3)+1,range<69);
  mesh.end(620);
 }
 int towers=0;
 for(int i=0;i<N&&towers<4;i+=32){
  V p=route[i].pos(i%64==0?-45.f:45.f);
  if(!survey.clear(p,35)||!vacant(p,17,17))continue;
  p.z=max(ground.height(p.x,p.y),palette.water);
  pagoda(p,14.8f,7);towers++;i+=N/6;
 }
 celebrations();festivalBoats();
}
