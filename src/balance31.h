// 车辆的赛道适配。玩家、对手和对手预判共用这些值，速度均以 m/s 计。
Spec courseSpec31(int id){
 auto spec=cars[id];
 if(course>=15){spec.top+=19;spec.accel+=5.6f;spec.grip*=1.24f;}
 else if(course>=9){spec.accel+=4.7f;spec.top+=11;spec.grip*=1.29f;}
 else if(course>=6){spec.top+=19;spec.accel+=5.6f;spec.grip*=1.24f;}
 if(course==2){spec.top+=6;spec.accel+=3.05f;spec.grip*=1.38f;}
 if(course==3){spec.top+=12;spec.accel+=3.9f;spec.grip*=1.19f;}
 if(course==4)spec.grip*=1.1f;
 if(course==5){spec.accel+=2.6f;spec.grip*=1.22f;}
#ifdef CHIJING_RETAIL
 if(id==gt(4)&&(activeSky()==4||rainy()))spec.grip*=1.105f;
#endif
 return spec;
}
float drag31(const Spec& spec,int id,bool limited){
 if(!limited)return spec.accel*.75f/(spec.top*spec.top*2.1f);
 // v31 原车按原风阻行驶，只有中置 V8 组和追加的 GT 用各自标定值。
 if((isGT(id)||roadV8(id))&&!chapter&&!sortie)return spec.accel*.75f/(spec.top*spec.top);
 return .0019f;
}
// v34 软限速只产生阻力，不写速度。刚过标定速度时阻力和斜率都从零开始。
// 自由竞速、联赛与山海巡回共用。无上限按 v31 只留基础风阻，跳跃中靠惯性前进。
float speedResistance34(float forward,float top){
 if(!speedLimit)return 0.f;
 float excess=max(0.f,forward-top);
 return excess*excess*(.64f/(12.f+excess)+.0045f);
}

// 开赛时选定的车手能力范围。弯速由建议横向负荷和曲率决定，刹车点用纵向动能反推。
// 入门、标准和专家没有额外轮上扭矩。极限刻意允许动力、制动与氮气改装。
// 不读取个人成绩，也不根据与玩家的距离或名次在比赛中加速。
struct Band31 {
 float corner,openCorner,power,jet,charge,brake,gas,openPace;
 float launch,delay,firstBoost;
};
constexpr Band31 bands31[]={
 // 横向负荷(有/无上限)  驱动力 喷射 回充 制动  油门 无上限巡航  发车 响应 首喷
 {.765f,.79f, 1.f,.79f,.65f,0.f,.84f, .94f, 0.f,.24f,5.8f},
 {1.81f,2.15f,1.f,.94f,.92f,0.f,.966f,1.32f, .29f,.14f,2.7f},
 {3.15f,4.36f,1.f,1.f,1.f,0.f,1.f,1.84f, .78f,.06f,1.8f},
 {5.15f,9.4f,1.26f,1.18f,1.36f,6.f,1.f,2.40f, .86f,.04f,1.15f}
};
struct Style31 {
 float skill,force,line,spacing,aim,timing;
};
constexpr Style31 styles31[]={
 {1,1,0,1,1,1},
 // 凌风抢弯心，星野制动更晚，竹影重走线，白帆外侧游走，长川起步快。
 {1.f,   .99f,   .29f,.93f,1.14f,1.01f},
 {.973f,1.f,   -.47f,.98f,.96f,.86f},
 {.937f,.954f,  .14f,1.02f,.80f,1.20f},
 {.889f,.978f,  -.83f,1.10f,.94f,1.10f},
 {.846f,.941f,   .92f,1.16f,.78f,.65f}
};

// 与车型匹配的水平有向包围盒。半宽、半长、高度均为米。首发车读取与造型脚本相同的标定尺寸。
// 个人版沿用 garage.bin 的实际车身尺寸，带玻璃盖的敞篷车单独给定。
namespace Contact31 {
struct Shell {float halfWidth,halfLength,height;};
constexpr Shell body[]={
 {.88f,2.142f,1.23f},{.89f,2.30f,1.36f},{.812f,2.102f,1.335f},
 {.905f,2.26f,1.275f},{.84f,1.74f,1.86f},{.775f,2.04f,1.49f},
 {.705f,1.527f,1.35f},{.887f,2.145f,1.31f},{.985f,2.179f,1.124f},
 {.91f,2.144f,1.14f},{.895f,2.26f,1.303f},{.829f,2.228f,1.22f},
 {.914f,2.332f,1.303f},{.88f,2.18f,1.05f},{.999f,2.07f,1.07f},
 {.902f,2.082f,1.344f},{.997f,2.391f,1.003f},{.905f,2.215f,1.17f},
 {.885f,2.182f,1.39f},{1.f,2.231f,1.16f},{.969f,2.264f,1.236f},
 {.91f,2.08f,1.270f},{.99f,2.39f,1.365f},{.89f,2.03f,1.395f},
 {1.f,2.26f,1.165f},{.99f,2.43f,1.585f},{1.02f,2.39f,1.080f},
 {.965f,2.127f,1.61f},{.987f,2.144f,1.57f},
 {.885f,2.175f,1.415f},{.885f,2.170f,1.405f},{.930f,2.304f,1.344f},{.885f,1.950f,1.360f},
#ifndef NANHU_COMMUNITY
 {.969f,2.264f,1.236f},
#endif
};
static_assert(size(body)==playable31);
struct Box {
 Section r;
 Shell shell;
 V p,f,x;
 Box(const Driver& car):r(road(car.s)),shell(body[clamp(car.id,0,playable31-1)]){
  p=r.pos(car.x,car.lift+car.level());
  f=(r.forward()*cosf(car.bodyYaw)+r.right()*sinf(car.bodyYaw)).unit();
  x={f.y,-f.x,0};
 }
 float support(V axis)const{
  return shell.halfLength*abs(f.dot(axis))+shell.halfWidth*abs(x.dot(axis));
 }
};
struct Hit {V normal;float depth=0;};
Hit intersect(const Driver& a,const Driver& b){
 // 总里程按圈长求余。立交上不同层的车不能因为平面投影相交就互撞。
 if(abs(remainderf(a.s-b.s,N))>7.4f||abs(a.x-b.x)>5.6f)return {};
 Box x(a),y(b);V delta=x.p-y.p;
 if(delta.z>y.shell.height-.04f||-delta.z>x.shell.height-.04f)return {};
 Hit hit{{},1.e5f};
 for(V axis:{x.f,x.x,y.f,y.x}){
  float distance=delta.dot(axis);
  float depth=x.support(axis)+y.support(axis)-abs(distance);
  if(depth<=0)return {};
  if(depth<hit.depth)hit={distance<0?axis*(-1):axis,depth};
 }
 return hit;
}
#ifdef CHIJING_CONTACT_AUDIT
// 仅供无窗口验证记录接触。游戏不创建逐帧日志。
struct Event {bool touching=false;float speed=0;};
Event events[6][6];
#endif
void solve(){
#ifdef CHIJING_CONTACT_AUDIT
 for(auto& row:events)for(auto& e:row)e={};
#endif
 if(num<2)return;
 bool touched[6]={};
 for(int pass=0;pass<5;pass++){
  bool moved=false;
  for(int i=0;i<num;i++)for(int j=i+1;j<num;j++){
   auto &a=grid[i],&b=grid[j];
   if(a.finished||b.finished)continue;
   Hit h=intersect(a,b);if(h.depth<=.0005f)continue;
   moved=touched[i]=touched[j]=true;
   auto ra=road(a.s),rb=road(b.s);
   const float gap=remainderf(a.s-b.s,N);
   float ax=h.normal.dot(ra.right()),bx=h.normal.dot(rb.right());
   float af=h.normal.dot(ra.forward()),bf=h.normal.dot(rb.forward());
   // 接触深度沿路面法线求出。纵向碰撞只校正后车里程，避免把前车挤过计时线。
   float depth=h.depth+.005f;
   bool inlineHit=abs(af+bf)>1.33f&&abs(gap)>1.8f;
   if(inlineHit){
    bool ahead=gap>0;
    auto&rear=ahead?b:a;
    float coeff=abs(ahead?bf:af)*clamp(1-(ahead?rb.curve:ra.curve)*rear.x,.77f,1.25f);
    rear.s-=depth/max(.47f,coeff);
   }else{
    // 门对门时各退一半。若外侧车辆被护栏限制，未释放的空间由内侧车辆补足。
    if(abs(ax)+abs(bx)<.35f)ax=bx=a.x<b.x?-1.f:1.f;
    float scale=depth/max(.12f,ax*ax+bx*bx);
    float oldA=a.x,oldB=b.x;
    a.x=clamp(a.x+scale*ax,-5.91f,5.91f);b.x=clamp(b.x-scale*bx,-5.91f,5.91f);
    float remain=depth-(a.x-oldA)*ax+(b.x-oldB)*bx;
    if(remain>.001f){
     if(abs(a.x)>5.909f&&abs(bx)>.36f)b.x=clamp(b.x-remain/bx,-5.91f,5.91f);
     else if(abs(ax)>.36f)a.x=clamp(a.x+remain/ax,-5.91f,5.91f);
    }
   }
   // 求解相对法向速度。车辆沿同一弧线并行时，切线自然旋转不应被当成追尾。
   float fore=.5f*(af+bf),side=.5f*(ax+bx);
   float closing=(b.v-a.v)*fore+(b.vx-a.vx)*side;
#ifdef CHIJING_CONTACT_AUDIT
   auto& e=events[j][i];e.touching=true;e.speed=max(e.speed,closing);
#endif
   if(closing<=0)continue;
   float along=.55f*closing*fore;
   float sideKick=clamp(.55f*closing*side,-5.3f,5.3f);
   if(inlineHit){
    a.v+=along*(gap>0?.67f:1.33f);b.v-=along*(gap>0?1.33f:.67f);
   }else{
    // 擦边不把整段速度传给隔壁车。
    a.v+=clamp(along,-3.f,3.f);b.v-=clamp(along,-3.f,3.f);
   }
   a.vx=clamp(a.vx+sideKick,-13.f,13.f);b.vx=clamp(b.vx-sideKick,-13.f,13.f);
  }
  if(!moved)break;
 }
 for(int i=0;i<num;i++)if(touched[i]){
  auto& d=grid[i];
  if(i)d.v=max(0.f,d.v);
  // 碰撞只交换动量。下一物理步按真实车速计算阻力，避免接触时截断氮气速度。
 }
}
}
