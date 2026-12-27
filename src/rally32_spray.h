// 雨泥的抛物线、细雾与双轮车辙都从轨迹读，回放和实况使用同一批历史接地点。
void marks32(int idx,float now){
 V rear=wheelContact101(spec102().garage,0);
 glUniform1i(un("group25"),4);
 glEnable(GL_POLYGON_OFFSET_FILL);glPolygonOffset(-1.5f,-1.5f);
 glBegin(GL_QUADS);
 for(int side:{-1,1}){
  bool joined=false;V oldLeft,oldRight;
  for(int i=max(0,idx-267);i<=idx;i++){
   auto& t=run[i];auto& v=takes[i];float age=now-t.time;
   if(age<0||age>13||t.h>.058f||v.v<3||bridge(t.s)>.09f||ford(t.s)>.47f){
    joined=false;continue;
   }
   float mud=mud32(t.s,t.x);
   float load=ease((abs(v.side-spec102().rear*v.rate)-.41f)/2.3f);
   float alpha=max(mud*.53f,(.21f*load+.27f*v.brake+.29f*v.hand))*(1-ease((age-5.0f)/8.0f));
   if(alpha<.011f){joined=false;continue;}
   float station=t.s+rear.y*cosf(t.yaw)-side*rear.x*sinf(t.yaw);
   float lane=t.x+rear.y*sinf(t.yaw)+side*rear.x*cosf(t.yaw);
   float radius=rear.z*.397f+.042f*load+.026f*mud;
   auto q=sample(station);
   auto foot=[&](float d){auto p=q.at(d);p.z=zAt(station,d)+.012f;return p;};
   V left=foot(lane-radius),right=foot(lane+radius);
   if(joined&&(left-oldLeft).len()<4.95f){
    color(mud>.14f?0x291e17:0x3b3028,alpha);
    vertex(oldLeft);vertex(left);vertex(right);vertex(oldRight);
   }
   oldLeft=left;oldRight=right;joined=true;
  }
 }
 glEnd();glDisable(GL_POLYGON_OFFSET_FILL);
}
void spray32(){
 if(run.size()<3||scene==Card||scene==Results||scene==Count)return;
 int idx=scene==Replay?max(1,frame25):int(run.size())-1;
 float now=scene==Replay?filmTime:elapsed+penalty+(scene==Cross?cin:0);
 V right=view.cross(Z).unit(),up=right.cross(view);
 bool chase=scene!=Cross&&scene!=Replay&&!lookingBack26();
 glUseProgram(program25);glPushAttrib(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_POLYGON_BIT);
 glDepthMask(false);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 marks32(idx,now);
 V rear=wheelContact101(spec102().garage,0);
 auto mist=[&](V p,V u,V v,float seed){
  glNormal3f(-1,-1,seed);vertex(p-u-v);glNormal3f(1,-1,seed);vertex(p+u-v);
  glNormal3f(1,1,seed);vertex(p+u+v);glNormal3f(-1,1,seed);vertex(p-u+v);
 };
 for(int layer:{0,1}){
  glUniform1i(un("group25"),layer?4:5);glBegin(GL_QUADS);
  for(int j=max(0,idx-28);j<=idx;j++){
   auto& t=run[j];auto& car=takes[j];
   float age=now-t.time,wet=mud32(t.s,t.x),speed=sat((car.v-4.5f)/23.f);
   if(age<0||age>1.37f||t.h>.078f||wet<.05f||speed<.002f)continue;
   auto q=sample(t.s);V r=q.r(),f=q.f();
   float ca=cosf(t.yaw),sa=sinf(t.yaw),slide=clamp((car.side-spec102().rear*car.rate)*.26f,-1.f,1.f);
   V across=r*ca-f*sa,along=f*ca+r*sa;
   for(int d:{-1,1}){
    V p=q.at(t.x)+across*(d*rear.x)+along*rear.y;
    p.z=zAt(t.s+rear.y*ca-d*rear.x*sa,t.x+d*rear.x*ca+rear.y*sa)+.091f;
    float outer=sat(slide*d),power=(.37f+.73f*speed+.79f*outer)*wet;
    if(!layer){
     if(age>.85f)continue;
     for(int n=0;n<4;n++){
      float seed=hash25(j*2+d,350+n),u=age+float(n)*.011f;
      float spread=(3.8f+seed*3.7f+outer*3.37f)*u;
      float height=u*((1.61f+3.15f*seed+outer)*(.67f+.44f*speed)-4.905f*u);
      if(height<-.082f)continue;
      V core=p+across*(d*spread)-along*(car.v*u*(.10f+seed*.196f))+Z*height;
      float depth=(core-eye).dot(view);
      if(depth<.36f)continue;
      float radius=(.15f+u*(1.79f+seed*.68f))*(.77f+.47f*wet);
      float a=power*(1-ease(u/.77f))*sat((depth-.36f)*.69f)*.42f;
      if(chase)a*=ease((abs((core-eye).dot(right))-.37f)/(.39f+radius*.72f));
      if(a<.006f)continue;
      float sunlight=.64f*ease(height*1.37f);
      glColor4f(.341f+.29f*sunlight,.246f+.34f*sunlight,.138f+.39f*sunlight,min(.84f,a));
      V x=right*radius,v=up*(radius*(.53f+.21f*speed))+right*(d*radius*.24f);
      mist(core,x,v,seed+u*.066f);
     }
     continue;
    }
    int grains=24+int(33*speed+28*outer);
    for(int i=0;i<grains;i++){
     int id=104*(d+1)+i;
     float jitter=hash25(j,1080+id),life=age-jitter*.047f;
     if(life<=0)continue;
     float k=hash25(j,2432+id),q0=hash25(j,734+id),q1=hash25(j,120+id),q2=hash25(j,1905+id);
     float vx=d*(1.27f+6.91f*k+outer*3.73f),vy=(.024f+q1*.51f)*car.v;
     float vz=(1.36f+q0*5.55f+outer*2.38f)*(.46f+.55f*speed);
     float z=life*(vz-4.905f*life);
     if(z<-.093f)continue;
     float drag=(1-expf(-1.44f*life))*.6944f;
     V c=p+across*(vx*drag)-along*(vy*drag-.047f*jitter*car.v)+Z*z;
     V vel=(across*vx-along*vy)*expf(-1.44f*life)+Z*(vz-9.81f*life);
     float depth=(c-eye).dot(view);
     if(depth<.55f)continue;
     float alpha=power*sat((depth-.55f)*.81f)*(1-ease((life-.38f)/.93f));
     if(chase)alpha*=ease((abs((c-eye).dot(right))-.39f)/.96f);
     if(alpha<.025f)continue;
     float size=(.004f+.016f*q2*q2)*(.63f+.52f*wet);
     V dvel=vel-view*view.dot(vel);float l=dvel.len();
     V x=right*size,y=up*size;
     if(l>.14f){x=dvel.cross(view)*(size/l);y=dvel*((size+min(.045f,l*.0027f))/l);}
     color(q2<.16f?0xccbaa4:q2<.52f?0x845b37:0x372419,min(.96f,alpha));
     vertex(c-x);vertex(c+y);vertex(c+x);vertex(c-y*.76f);
    }
   }
  }
  glEnd();
 }
 glPopAttrib();
}
