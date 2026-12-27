// 仅对第一章生效，不改校园各项逻辑。
void resumeChase(){
 auto& st=station;
 float s=st.passed?gates[st.passed-1]:0;
 me=Driver{};me.s=s;me.id=16;me.color=0xe8edef;
 st.lane=st.savedLane;me.x=(st.lane-1.5f)*3.5f;me.v=st.savedSpeed;me.power=1;gear=6;
 elapsed=st.savedTime;st.lead=st.savedLead;st.hits=st.savedHits;st.overtakes=st.savedCars;st.close=st.savedClose;
 st.vRail=max(350.f/3.6f,me.v+.14f);railTime=me.s;
 st.flick=st.hold=st.flash=0;st.cool=1;st.button=0;
 for(auto &a:st.vehicles){a.hit=false;a.seen=a.pos(elapsed)<me.s+5;}
 wall=off=0;boost=st.savedBoost;gasKit={};maneuver={};tracks.clear();
}
void chaseStep(){
 auto &r=station;
 r.cool=max(0.f,r.cool-dt);r.flash=max(0.f,r.flash-dt);
 for(auto &a:r.vehicles){
  float d=a.pos(elapsed)-me.s;if(a.seen||abs(d)>17)continue;
  float side=a.x()-me.x,spacing=abs(side);
  if(!a.hit&&r.cool<=0&&abs(d)<4.58f&&spacing<1.77f+.35f*abs(sinf(me.bodyYaw))){
   a.hit=true;r.hits++;r.cool=1.1f;
   me.v*=.73f;me.vx=side>0?-4.7f:4.7f;me.carry=me.padForce=me.turbo=0;
   wall=.395f;me.kick=-1.42f;me.arc={};coach.walls++;
   int beside=a.lane+(side>0?-1:1);
   r.lane=beside<0?1:beside>3?2:beside;r.hold=.14f;
  }
  if(d< -5.f){
   a.seen=true;
   if(!a.hit){
    r.overtakes++;
    if(spacing<3.96f){r.close++;r.flash=.65f;gasKit.earn(.32f);}
    else gasKit.earn(.089f);
   }
  }
 }
 // 最低时速 350。并跑时略快于车头，速度差积分为沿线距离差。
 r.vRail=max(350.f/3.6f,me.v+.14f);
 r.lead+=dt*max(.14f,r.vRail-me.v);railTime=me.s;
 while(r.passed<5&&me.s>=gates[r.passed]){
  r.passed++;checkpointTTL=1.5f;
  r.savedTime=elapsed;r.savedLead=r.lead;r.savedHits=r.hits;r.savedCars=r.overtakes;
  r.savedClose=r.close;r.savedBoost=boost;r.savedSpeed=me.v;r.savedLane=r.lane;
 }
 if(r.passed==5||r.lead>372.f||r.hits>=5){
  failed=r.passed<5||r.hits>=5;phase=Finish;r.ending=!failed;
  r.endSpeed=me.v;r.tail=0;me.nitro=false;me.jetLevel=0;me.bottleForce=0;gasKit.cancel();
  if(!failed&&!mixed29&&!test){
   stage22.read();
   if(!stage22.best[0]||elapsed<stage22.best[0]){
    stage22.best[0]=elapsed;
    writeAtomic(recordPath29("chapter1.txt"),"PARALLEL "+to_string(elapsed)+" "+to_string(r.overtakes)+"\n");
   }
  }
 }
}
void rollCredits(){
 auto &r=station;if(!r.ending)return;
 r.tail=min(closingTime,r.tail+dt);
 float q=sat(r.tail/4.35f);
 me.v=r.endSpeed*(1-q)*(1-q);
 me.s=min(float(N-25),me.s+me.v*dt);me.spin+=me.v*dt/.35f;
 r.lead+=dt*(max(350.f/3.6f,me.v+.5f)-me.v);railTime=me.s;
 me.x=mix(me.x,4.61f,1-expf(-dt*2.18f));me.yaw=me.bodyYaw*=.962f;me.lean*=.967f;me.brake=1;
}
