// 电脑车只读赛道路形和附近车辆，不根据玩家名次、里程差或个人纪录改写速度。
float surfaceGrip29(int sky){return sky==4?.86f:sky==5?.89f:sky==2?.944f:1.f;}

// 先找性能在同一级别的车，再按固定阵容分配给不同风格的车手。
// 原车在原场地沿用 v31 对手池。山海巡回限定 GT，跨车队自由选车仍然开放。
array<int,6> field29(){
 static_assert(playable31>=6&&playable31<=models);
 int choice=clamp(pick,0,playable31-1);
 // 让两边的 S8 参加同一场比赛，新增车位不改变原有车辆的对手阵容。
 int seed=choice==nanhuS8?ferrari458:choice;
 array<int,6> ids={choice};
 if(style!=0||chapter||sortie){
  for(int i=1;i<6;i++)ids[i]=(seed+i)%rallyEnd102;
  return ids;
 }
 array<int,rallyEnd102> pool{};
 for(int i=0;i<rallyEnd102;i++)pool[i]=i;
 auto score=[&](int m){
  auto c=cars[m];float delta=c.top-cars[choice].top;
  float relative=abs(delta)*(speedLimit?1.f:.71f)+abs(c.grip-cars[choice].grip)*.83f+abs(c.accel-cars[choice].accel);
  float variation=sinf(2.7f*(isGT(m)?m-classicCount:m)+(championship?0:course))*.84f;
  return (difficulty==3?(.30f*c.top+c.accel+.66f*c.grip):-relative)+variation;
 };
 stable_sort(pool.begin(),pool.end(),[&](int a,int b){return score(a)>score(b);});
 int count=1;
 bool oldGrid=!inTour32&&seed<classicCount&&(!newVenue(routeId)||championship);
 for(int m:pool)if(m!=seed&&(seed>=worksBase102||m<worksBase102)&&(isRallyRoad(choice)||!isRallyRoad(m))&&(!inTour32||isGT(m))&&(!oldGrid||!isGT(m))){
  ids[count++]=m;
  if(count==6)break;
 }
 return ids;
}
struct Tune29 {float power=1,jet=1,charge=1,brake=0,stock=1;};
struct Rival29 {
 Tune29 tune;
 float clearThrottle=1,clearBrake=0,paceGas=1;
 bool tail=false;
 vector<float> plan;
 struct Lip {int s;float speed,lane;};
 vector<Lip> launches;
 // 没有固定桥面的跳坡使用实际下落轨迹。在起跳前估算腾空侧移和落地反打所需宽度。
 void planJump(int s){
  Lip launch{s,30.f,0};
  for(float speed=31;speed<=112;speed+=1){
   float x=0,vx=0,lo=0,hi=0;
   for(int d=1;d<=420;d++){
    auto &r=route[wrap(s+d)];float t=d/speed;
    vx-=.61f*speed*r.curve+.76f*vx/speed;
    x+=vx/speed;
    hi=max(hi,x);lo=min(lo,x);
    if(route[s].p.z+.185f*d-10.9f*t*t<=r.p.z)break;
   }
   x+=vx*abs(vx)/76.f;hi=max(hi,x);lo=min(lo,x);
   if(hi-lo>4.7f)break;
   launch={s,speed,-.5f*(hi+lo)};
  }
  launches.push_back(launch);
 }
 int sky=-1,level=-1,model=-1;
 bool capped=false;
 float jumpFlow=0,linkedGaps=0;
 float laneInput=0,reserve=1,flame=0,cool=0,passFor=0,passLane=0,stream=0;
 int jets=0;
 void reset(int slot){
  auto &band=bands31[clamp(difficulty,0,3)];
  auto &driver=styles31[slot];
  tune={band.power,band.jet,band.charge,band.brake,difficulty==3&&slot<=2?2.f:1.f};
  paceGas=driver.force*band.gas;
  sky=level=model=-1;reserve=tune.stock;flame=cool=passFor=passLane=stream=0;jets=0;
  laneInput=0;clearThrottle=1;clearBrake=0;tail=false;
 }
 // 从弯心逆推每米可以保留的动能。跨过起终点再倒推一圈，接上最后一条直路。
 // 空中不能用轮胎制动，断桥的长度不能算进弯前刹车距离。
 void planLap(int idx,const Driver& a,Spec car,int weatherId){
  sky=weatherId;level=clamp(difficulty,0,3);capped=speedLimit;model=a.id;
  plan.resize(N);launches.clear();
  if(gaps.empty())for(int j:jumps)planJump(j);
  vector<unsigned char> airMap(N);
  for(auto& g:gaps)fill_n(airMap.begin()+g.start,g.length,1);
  // 连跳赛道的空中里程和起跳密度必须同时满足条件。普通路段、标准难度与巡回沿用原节奏。
  float fraction=float(count(airMap.begin(),airMap.end(),1))/N;
  float perKm=1000.f*gaps.size()/N;
  jumpFlow=level>=2&&!inTour32?eased((fraction-.20f)/.17f)*eased((perKm-3.2f)/1.45f):0.f;
  linkedGaps=jumpFlow*eased((perKm-4.8f)/.85f);
  const auto& band=bands31[level];const auto& pilot=styles31[idx];
  Spec own=courseSpec31(grid[0].id);
  float grip=car.grip*surfaceGrip29(sky);
  float talent=(capped?band.corner:band.openCorner)*pilot.skill;
  // 连续光环与地面加速带让玩家可以频繁续喷，预留更快的连跳过弯线。
  // 取决于开赛时的路线密度，与玩家实时车速、名次和剩余氮气无关。
  float supply=sat(((float(zones.size())+.6f*gaps.size())*1100.f/N-7.f)/3.f);
  if(level==1)talent*=capped?1.f+.43f*supply:1.07f+1.18f*supply;
  if(level==2)talent*=capped?.94f+.16f*supply:1.05f+.55f*supply;
  if(level==3&&!capped)talent*=1.23f+.34f*supply;
  // 连续飞跃可以带着落地加速过缓弯，急弯的横向负荷仍在下方单独收紧。
  talent*=1.f+jumpFlow*(level==2?(capped?.80f:3.84f):(capped?.53f:2.28f));
  // 慢车也能靠走线争名次。按报名车型所在组别设定发车前的建议巡航速度。
  const float classTop=level==3?car.top:min(car.top,own.top+(level==0?.5f:level==1?3.f:6.f));
  float paceSpeed=capped?classTop+(level==0?-4.f:level==1?3.f:10.f):classTop*band.openPace;
  if(level==1&&!capped)paceSpeed*=1+.24f*supply;
  paceSpeed*=.63f+.37f*pilot.skill;
  // 这个值只用于判断何时收油。速度仍由真实驱动力、坡度、氮气、风阻和碰撞逐帧积分。
  paceSpeed*=1.f+jumpFlow*(level==2?(capped?.48f:1.12f):(capped?.64f:.96f));
  float cd=drag31(car,a.id,capped);
  float energy=1.e7f;
  for(int lapNo=0;lapNo<2;lapNo++)for(int i=N-1;i>=0;i--){
   float curve=abs(route[i].curve);
   // 连续急弯保留轮胎余量，普通弯与玩家一样可用手刹带速滑过。
   float tight=eased((curve-.041f)/.016f);
   float load=mix(talent,min(talent,5.6f),tight);
   // 仅当相邻断桥间距也很短时，才在极缓的连接弯保留更多出弯速度。
   if(!capped&&linkedGaps>0)load*=1.f+linkedGaps*(1-eased((curve-.009f)/.017f))*(level==3?.70f:.64f);
   float corner=grip*load/max(.00001f,curve);
   // 玩家在八弯竞速会因横滑和制动损失车速，对手也须在弯前减速。
   if(course==14&&curve>.014f)corner=min(corner,(level==3?2.78f:level==2?1.78f:level==1?1.08f:.80f)*grip/curve);
   if(!airMap[i]){
    float brake=17.8f+2.05f*level+.72f*tune.brake+clamp(9.81f*route[i].slope,-3.f,3.f);
    float coast=jumpFlow>0&&capped?jumpFlow*speedResistance34(sqrtf(min(energy,65000.f)),car.top):0.f;
    energy+=2*(brake+cd*min(energy,65000.f)+coast);
    energy=min(energy,corner);
   }
   for(auto &lip:launches)if(i==lip.s)energy=min(energy,lip.speed*lip.speed);
   if(lapNo)plan[i]=min(paceSpeed,sqrtf(energy));
  }
 }
 void earn(float amount){reserve=min(5.f,reserve+tune.charge*amount);}
 float pace(int i)const{return plan[wrap(i)];}
 float chooseLane(int idx,Driver& a,float target,float approach,float landing){
  // 预估最早相遇点。并排时禁止横切对方路线，前方空间不够时先收油再制动。
  passFor=max(0.f,passFor-dt);
  const auto& pilot=styles31[idx];
  const float caution=pilot.spacing*(level==0?1.23f:level==1?1.12f:1.f);
  constexpr float lanes[]={-3.95f,-2.30f,0.f,2.30f,3.95f};
  float cost[5]={},draft=0;
  bool passing=false,alongside=false;
  float pressure=0,left=-4.61f,right=4.61f;
  for(int k=0;k<5;k++){
   float x=lanes[k];
   cost[k]=.37f*abs(x-target)+.23f*abs(x-a.x)+.33f*abs(x-passLane)*sat(passFor*2);
  }
  for(int j=0;j<num;j++)if(j!=idx&&!grid[j].finished){
   const auto& b=grid[j];
   const float gap=remainderf(b.s-a.s,N),closing=a.v-b.v;
   if(gap< -max(20.f,-closing*.62f+8)||gap>clamp(closing*1.46f+21.f,32.f,225.f))continue;
   float dz=abs(a.level()+a.lift-b.level()-b.lift);
   if(dz>1.26f&&abs(gap)<5)continue;
   const float side=abs(a.x-b.x);
   if(gap>5&&gap<23&&side<2.7f&&a.v>18&&dz<1.26f)
    draft=max(draft,sat((23-gap)/12)*sat((2.7f-side)/1.4f));
   float t=abs(closing)>.4f?clamp(gap/closing,0.f,1.29f):0;
   float distance=abs(gap-closing*t);
   if(distance>22&&gap<0)continue;
   float x=clamp(b.x+clamp(b.vx*min(.36f,t),-1.3f,1.3f),-5.78f,5.78f);
   // 保持当前左右次序，给并行车辆留出侧向空间。相邻车不能相互堵死。
   bool beside=abs(gap)<8.2f;
   if(beside&&side>1.25f){
    alongside=true;
    float minGap=2.18f+.17f*caution+.67f*min(1.f,abs(a.bodyYaw)+abs(b.bodyYaw));
    if(a.x>b.x)left=max(left,min(4.5f,b.x+minGap));
    else right=min(right,max(-4.5f,b.x-minGap));
   }
   if(distance<22){
    float penalty=16*sat((22-distance)/15);
    for(int k=0;k<5;k++){
     float lane=lanes[k];
     cost[k]+=penalty*sat((3.76f-abs(lane-x))/1.78f);
     if(beside&&(a.x-b.x)*(lane-b.x)<0)cost[k]+=80;
    }
   }
   if(gap<=0)continue;
   float reachable=max(0.f,gap-5.15f);
   float possible=clamp(closing,0.f,180.f);
   float time=possible>.1f?reachable/possible:1.8f;
   float intercept=abs(a.x+clamp(a.vx*min(.36f,time),-1.3f,1.3f)-x);
   if(reachable<21.f+1.35f*possible&&min(intercept,abs(target-x))<2.86f){
    if(time<1.25f||reachable<10.f)passing=true;
    if(intercept<2.8f&&(reachable<14.f+1.23f*possible||time<1.3f))tail=true;
    float room=reachable-.16f*possible;
    float need=possible*possible/40.f+possible*.28f+2.1f*caution;
    float blocked=sat((2.62f-intercept)*1.65f);
    // 前车已经拉开距离时允许跟进，不能因侧前方的车刚好并排而在上坡相互刹停。
    float closingRisk=sat((closing+sat((6.1f-gap)*.88f)*1.1f)/3.8f);
    float danger=sat((need-room)/max(2.f,need*.7f))*blocked*closingRisk;
    if(time>.76f&&possible>8)danger*=.33f;
    pressure=max(pressure,danger);
   }
  }
  stream=draft;
  if(passing||alongside){
   float dest=lanes[min_element(cost,cost+5)-cost];
   if(passFor<=0||(passFor<.51f&&abs(dest-passLane)>.57f)){
    passLane=dest;
    passFor=.95f;
   }
   passFor=max(passFor,.46f);
  }
  clearThrottle=1-sat(pressure*2.2f);
  clearBrake=sat((pressure-.24f)*1.36f)*sat((a.v-1.8f)*.34f);
  float line=mix(target,passLane,sat(passFor*2.4f));
  // 自由跳坡预留两条约三米宽的并排发车线，不能为了抢内线把落点选到外护栏。
  if(approach)line=mix(line,clamp(line,landing-1.47f,landing+1.47f),approach);
  return left<=right?clamp(line,left,right):clamp(a.x,-4.3f,4.3f);
 }
 float drive(int idx,Driver& a,Spec car,Section r,float& steer,float& throttle,float& brk,bool& drift){
  int weatherId=activeSky();
  auto &pilot=styles31[idx];
  auto &band=bands31[clamp(difficulty,0,3)];
  if(level!=clamp(difficulty,0,3)||capped!=speedLimit||sky!=weatherId||model!=a.id||int(plan.size())!=N)planLap(idx,a,car,weatherId);
  int pos=int(localS(a.s));
  float v=max(0.f,a.v);
  int lead=clamp(int(3+v*.075f),3,20);
  float limit=min(pace(pos),pace(pos+lead));
  float entryCurve=road(a.s+clamp(.16f*v,5.f,25.f)).curve,nextCurve=road(a.s+clamp(.58f*v,18.f,82.f)).curve;
  float clip=clamp(entryCurve*132.f-nextCurve*46.f,-3.f,3.f);
  float line=clamp(pilot.aim*clip+pilot.line+.31f*sinf(a.s*.011f+idx*2.27f),-3.7f,3.7f);
  float reach=clamp(v*.81f,32.f,128.f);
  float aim=reach;
  for(auto& z:zones){
   float d=upcoming(a.s,z.s);
   if(d<aim){aim=d;line=mix(clip,z.x,sat((reach-d)/(.52f*reach)));}
  }
  for(auto& g:gaps){
   float d=upcoming(a.s,g.start);
   if(d<min(aim,reach*.65f))line*=1-.76f*sat(1-d/(reach*.65f));
  }
  // 发车后先守住自己的车道。交错排位未拉开之前不往道路正中并线。
  line=mix(idx%2?2.36f:-2.36f,line,eased((elapsed-1.84f)*.71f));
  bool jumping=gaps.empty()&&a.lift>.02f;
  float approach=0,landing=0;
  for(auto &lip:launches){
   float d=upcoming(a.s,lip.s);
   if(d<max(68.f,v*1.45f)){
    jumping=true;
    approach=sat((max(68.f,v*1.45f)-d)/36.f);
    landing=lip.lane;
    line=mix(line,landing,approach);
    limit=min(limit,sqrtf(lip.speed*lip.speed+2*18.f*max(0.f,d-lead)));
   }
  }
  // 跳坡也须给同车道和落地点的对手让出空间。
  tail=false;line=chooseLane(idx,a,line,approach,landing);
  float predict=a.x+.24f*a.vx;
  float edge=sat((abs(predict)-4.15f)/1.42f);
  line=mix(line,0.f,edge);
  float demand=(line-a.x)*(passFor>0?.68f:.42f)-a.vx*.096f;
  laneInput=steer=clamp(demand,-1.f,1.f);
  drift=v>16&&a.lift<.04f&&abs(r.curve)*v*v>car.grip*1.03f;
  if(drift)steer=clamp(steer*.51f+clamp(r.curve*55.f,-.88f,.88f),-1.f,1.f);
  float margin=limit-v;
  throttle=sat(margin*.29f+.61f)*paceGas;
  brk=sat((-margin-.25f)*.48f);
  if(edge>.42f&&a.x*a.vx>0){throttle*=1-edge;brk=max(brk,edge*.55f);}
  throttle*=clearThrottle*eased((elapsed-band.delay*pilot.timing)*6.5f);
  brk=max(brk,clearBrake);
  // 每车各自存包、点火。出弯、超车、连续飞跃后使用，制动区不再浪费一整轮喷射。
  cool=max(0.f,cool-dt);flame=max(0.f,flame-dt);
  if(v>7)earn(dt*(.039f+.155f*stream+(a.lift>.1f?.088f:drift?.72f*abs(steer):0.f)));
  float room=margin;
  for(float t:{.36f,.72f,1.08f})room=min(room,pace(pos+int(v*t+12*t*t))-v);
  // 只按前方路线的安全速度决定喷射时机，软限速由共用的阻力模型处理。
  if(gaps.empty())for(auto &lip:launches)if(upcoming(a.s,lip.s)<max(140.f,(v+55)*1.85f))jumping=true;
  if(!tail&&elapsed>band.firstBoost*pilot.timing&&!jumping&&!flame&&!cool&&reserve>=1&&v>7&&throttle>.73f&&room>8&&edge<.15f){
   int count=clamp(int((room+11)/(34*tune.jet)),1,level==0?1:level==1?3:5);
   // 无上限时，预判后面还有加速空间才连喷。密集短跳可在空中提前点火。
   if(!capped&&jumpFlow>0&&room>24&&(a.s-a.lastLaunch<max(24.f,v*.24f)||(linkedGaps>.5f&&a.lift>.2f))){
    int extra=int(jumpFlow*min(room/36.f,3.f)+.5f);
    count=min(count+extra,level==2?3:5);
   }
   int choice=min(count,int(reserve));
   if((level>0||v>38)&&(v<38||stream>.15f||room>19||reserve>=3||passFor>0)){
    // 自由抛物线跳坡前须为制动留出路面，不能让多包氮气一直烧到坡顶。
    if(!launches.empty())choice=min(choice,2);
    jets=choice;reserve-=jets;flame=Nitrous::duration;
    cool=flame+(level==0?7.f:level==1?1.66f:level==2?.54f:.16f)*pilot.timing;
   }
  }
  a.nitro=flame>0;a.jetLevel=a.nitro?jets:0;
  float age=Nitrous::duration-flame;
  float impact=jets==5?3.4f*sat((.31f-age)/.235f):0.f;
  return tune.jet*(1.96f*Nitrous::factor[a.jetLevel]+.67f*sat((.26f-age)*5.5f)+impact)*sat(flame*7);
 }
} rivals29[6];
