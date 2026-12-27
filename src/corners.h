// 用赛道弧长标记发卡弯。时机提示只反映输入，弯心轨迹由轮胎力和入弯速度决定。
struct Corner{
 const Hairpin *turn=nullptr;
 float toStart=0,untilExit=0;
 int side=0;
 bool hairpin=false;
 explicit Corner(float s,int dir=1){
  for(auto &h:roadTurns){
   float to=remainderf(dir*((dir>0?h.start:h.end)-s),float(N));
   float end=to+h.end-h.start;
   if(to<=(course==14?240:68)&&end>=-4&&(!turn||to<toStart)){
    turn=&h;toStart=to;untilExit=end;side=h.side*dir;
   }
  }
  if(turn)for(auto&h:hairpins)if(h.start==turn->start)hairpin=true;
 }
 float target(float grip)const{
  float surface=activeSky()==4?.86f:activeSky()==5?.89f:rainy()?.944f:1.f;
  return turn?sqrtf(1.56f*grip*surface/turn->curvature):0;
 }
 // 给直道末端的重刹留出反应时间，按当前速度推算提示点。
 float braking(float v,float goal)const{
  return max(0.f,(v*v-goal*goal)/96.f)+v*.18f+8.f;
 }
};
struct CornerCoach{
 int id=-1,walls=0;
 float held=0,started=-999,apexV=0;
 bool bumped=false;
 void observe(const Corner &b,bool slide,float steer,float speed){
  if(!b.turn){id=-1;return;}
  if(id!=b.turn->start){
   id=b.turn->start;started=-999;held=0;apexV=0;bumped=false;
  }
  if(slide&&b.side*steer>.28f){
   if(held==0)started=b.toStart;
   held+=dt;
  }
  if(b.toStart<=0&&apexV==0)apexV=speed;
 }
} coach;
