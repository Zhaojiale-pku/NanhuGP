// 事故后离开弧长坐标。质心、车体基向量和轮子一起运动，不再投回赛道。
struct Wreck28{
 bool active=false,rest=false;
 V origin{},offset{},v{},w{},front{},left{},up{},lookFrom{};
 float age=0,quiet=0,shock=0;
 int strikes=0;
 float wetAt=-1,water=-1.e5f,lastDust=-1;
 int furrow=0;
 V splash{};
 struct Cloud{V p;float time=-100,strength=0;};
 Cloud dust[22];
 V center()const{return origin+offset;}
 float groundAt(V p)const{return contact28(p.x,p.y,a.s);}
 V world(V u)const{return front*u.x+left*u.y+up*u.z;}
 V inertia(V torque)const{
  return front*(torque.dot(front)*2.51f)+left*(torque.dot(left)*.663f)+up*(torque.dot(up)*.588f);
 }
 void begin(int side,bool cliff,float lateral,float speed){
  auto q=sample(a.s);active=true;
  float yaw=q.yaw+a.angle;V f{cosf(yaw),-sinf(yaw),0},l=Z.cross(f);
  front=f*cosf(a.pitch)+Z*sinf(a.pitch);
  left=l*cosf(a.lean)+front.cross(l)*sinf(a.lean);
  up=front.cross(left);
  origin=q.at(a.x);origin.z=zAt(a.s,a.x)+a.height+.73f;
  float knock=abs(lateral);
  v=q.f()*(speed*(cliff?.96f:.69f))+q.r()*(cliff?side*max(2.1f,knock):lateral*.38f)
    +Z*(a.vertical+(cliff?.18f:min(4.7f,knock*.25f)));
  w=q.f()*(side*(cliff?1.25f+.115f*knock:3.7f+.153f*knock))
    +q.r()*(.48f-a.pitch*1.35f)-Z*a.rate;
  lookFrom=(q.r()*(side*(cliff?1.f:.37f))-q.f()*.83f).unit();
  if(!cliff)dust[0]={origin-Z*.55f,0,.87f};
  a.burst=a.blast=a.hand=a.brake=a.gas=a.side=0;
  bottles28.queue=0;damage=1;impact=cliff?.16f:.52f;
 }
 void step(){
  age+=dt;
  if(rest)return;
  float h0=0;int seed=0;float line=-1.e5f;
  grid28.height(center().x,center().y,h0,seed,&line);
  if(wetAt<0&&center().z<line+.61f){
   wetAt=age;water=line;splash=center();splash.z=line;shock=.83f;impact=.52f;
  }
  shock=max(0.f,shock-dt*2.63f);
  // 四轮底、保险杠、门槛、车顶边角。沿接触点施加法向冲量和限幅摩擦力矩。
  static const V probes[]={
   {1.27f,.83f,-.72f},{-1.29f,-.83f,-.72f},{1.27f,-.83f,-.72f},{-1.29f,.83f,-.72f},
   {1.97f,.82f,-.52f},{-1.98f,-.82f,-.52f},{1.97f,-.82f,-.52f},{-1.98f,.82f,-.52f},
   {.52f,.687f,.761f},{-1.39f,-.676f,.78f},{.52f,-.687f,.761f},{-1.39f,.676f,.78f},
   {1.5f,.956f,.033f},{-1.6f,-.956f,.087f},{1.5f,-.956f,.033f},{-1.6f,.956f,.087f}};
  bool touch=false;
  constexpr int sub=3;
  float h=dt/sub;
  for(int j=0;j<sub;j++){
   // 浸水时阻力随浸深增加，车身失去浮力后继续下沉至湖床。
   float wet=wetAt<0?0:ease((line+.72f-center().z)/1.31f);
   v=v*expf(-h*wet*2.8f);w=w*expf(-h*wet*2.46f);
   v.z-=9.81f*h*(1-wet*(.33f+.49f*expf(-(age-wetAt)*.6f)));v=v*expf(-h*(.033f+.00088f*v.len()));w=w*expf(-h*.26f);
   offset=offset+v*h;front=(front+w.cross(front)*h).unit();
   left=left+w.cross(left)*h;up=front.cross(left).unit();left=up.cross(front);
   float deepest=0;V push{};
   for(auto local:probes){
    V r=world(local),point=center()+r;
    auto floorZ=[&](V p){return contact28(p.x,p.y,a.s,false);};
    float z=floorZ(point);
    if(point.z>=z+.003f)continue;
    float k=.18f;
    float gx=floorZ(point+V{k,0,0})-floorZ(point-V{k,0,0});
    float gy=floorZ(point+V{0,k,0})-floorZ(point-V{0,k,0});
    V n=V{-gx,-gy,2*k}.unit();
    float penetration=min(.21f,(z-point.z)*n.z);
    if(penetration>deepest){deepest=penetration;push=n;}
    V vel=v+w.cross(r);
    float closing=-vel.dot(n);
    if(closing<0)continue;
    float restitution=closing>3.2f?.21f:.012f;
    float load=closing*(1+restitution)/(1+n.dot(inertia(r.cross(n)).cross(r)));
    V shear=vel+n*closing,t=shear.unit();
    float friction=min(load*.74f,shear.len()/(1+t.dot(inertia(r.cross(t)).cross(r))));
    V impulse=n*load-t*friction;
    v=v+impulse;w=w+inertia(r.cross(impulse));
    if(closing>3.7f&&shock<.24f){
     shock=sat(closing*.081f);impact=.54f*shock;
     if(wetAt<0)dust[strikes%8]={point,age,shock};
     ++strikes;
    }
    touch=true;
   }
   if(deepest>.003f)offset=offset+push*(.68f*(deepest-.003f));
   if(touch){w=w*expf(-h*.68f);v=v*expf(-h*.21f);}
  }
  if(wetAt<0&&touch&&v.len()>1.4f&&age-lastDust>.075f){
   V base=center();base.z=groundAt(base)+.13f;
   dust[8+furrow++%14]={base,age,.26f+.67f*sat(v.len()/20)};lastDust=age;
  }
  a.v=v.len();a.height=max(0.f,center().z-groundAt(center())-.72f);
  a.spin+=dt*a.v/.325f*expf(-age*1.63f);
  a.rpm=smooth25(a.rpm,age<1.6f?970:0,3.2f);
  if(wetAt>0&&center().z<water-2.2f)a.rpm=0;
  quiet=touch&&a.v<.39f&&w.len()<.48f?quiet+dt:0;
  if(quiet>.65f||(wetAt>0&&center().z<water-4.5f)){rest=true;v=w={};a.v=a.rpm=0;shock=0;}
 }
} wreck28;
