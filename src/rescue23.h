// 场内坐标跟随落点，正向始终指向开阔地，边缘落地也有完整搜救空间。
V site(V q){return g.base+g.axis*q.x+Z.cross(g.axis)*q.y+Z*q.z;}
V goal(int k){return k==6?V{15,0}:k==7?V{17,0}:k==8?V{39,-12}:V{6,18};}
V facing(int k){return k==9?V{-.74f,.673f}:k==8?V{.858f,-.514f}:V{1,0};}
V beacon(int k){
 auto p=g.walk;
 if(k==8&&p.x<19&&p.y>-6.3f)return {16,-8.31f};
 if(k==8&&p.x<19)return {21,-8.8f};
 if(k==9&&p.x>27.6f&&p.y<6.4f)return {28.61f,7.22f};
 if(k==9&&p.x<17&&p.y>10&&p.x>6.83f)return {5.17f,13.32f};
 return goal(k);
}
float distanceTo(int k){return (g.walk-goal(k)).len();}
float damping(float x,float target,float hz,float h){return mix(x,target,1-expf(-hz*h));} // three.js MathUtils.damp, MIT
bool clearPath(V a){
 float w=jumpStage22==9?.63f:.26f;
 auto box=[&](float x,float y,float X,float Y){return a.x>x-w&&a.y>y-w&&a.x<X+w&&a.y<Y+w;};
 return a.x>-5&&a.x<43&&a.y>-22&&a.y<25&&!box(18,-4.7,26.5,4.7)&&!box(42,-23,58,4)&&!box(8,15.5,16,20.5)&&!box(23,-18.5,29,-10.8)&&!box(29,8,38,16)&&!box(-5,5,4,13);
}
void groundStep(int k,float a,float b){
 V f=facing(k),r=Z.cross(f);
 V dir=f*b+r*a;
 float t=g.local;bool shake=k==8&&t>2.4f&&t<4.6f;
 float reach=distanceTo(k);bool act=keys[k==7?'E':'F']||pad.held(XINPUT_GAMEPAD_A);
 bool edge=(act&&!g.fDown)||g.fEdge;g.fDown=act;g.fEdge=false;
 g.stumble-=dt;g.hand=max(0.f,g.hand-dt);
 if(k==9){
  float lateral=(g.v.unit()-dir.unit()).len();
  float strain=dir.len()>.1f&&g.walkSpeed>1.25f?lateral*.89f:0;
  g.sway=sat(g.sway+dt*(strain*5.7f-(dir.len()<.01f?1.45f:.32f)));
  if(g.sway>.91f){g.stumble=.82f;g.sway=.57f;}
 }
 float cap=k==9?(g.stumble>0?.69f:2.23f):shake?1.78f:keys[VK_SHIFT]||pad.gas>.63f?5.45f:3.01f;
 V goalV=dir*(cap/max(1.f,dir.len()));
 if((act&&reach<2.15f)||g.link>=1)goalV={};
 g.v.x=damping(g.v.x,goalV.x,10,dt);g.v.y=damping(g.v.y,goalV.y,10,dt);
 V prev=g.walk;
 if(clearPath(prev+V{g.v.x*dt,0}))g.walk.x+=g.v.x*dt;
 if(clearPath(g.walk+V{0,g.v.y*dt}))g.walk.y+=g.v.y*dt;
 if(k==8&&act&&reach<2.2f&&g.cue==23){
  g.walk=g.walk+(V{39.59f,-12,0}-g.walk)*(1-expf(-dt*5.3f));
  g.head+=remainderf(-g.head,2*PI)*(1-expf(-dt*6.4f));
 }
 g.walkSpeed=(g.walk-prev).len()/dt;g.stride+=g.walkSpeed*dt*(k==9?7.63f:4.97f);
 if(g.v.len()>.5f)g.head+=remainderf(atan2f(g.v.y,g.v.x)-g.head,2*PI)*(1-expf(-dt*8));
 g.p=site(g.walk)+Z*.939f;
 float wait=k==6?1.3f:k==7?4.64f:k==8?4.1f:4.27f;
 float dur=k==7?3.22f:k==8?3.85f:2.33f;
 if(k==6&&reach<3.5f&&g.cue==18&&g.finishedLine())g.say(19);

 if(k==8&&reach<3.1f&&g.cue<22&&g.finishedLine())g.say(22);
 if(k==8&&g.cue==22&&g.finishedLine())g.say(23);
 if(k==9)g.once(25,4.68f);
 chuteSound22=shake?-1:k==6?.35f+.64f*sat(1-reach/22):0;
 bool ready=reach<2.2f&&t>wait;
 if(k==8)ready=ready&&g.cue==23;

 if(k==6){
  if(ready&&g.cue==19){
   g.beat+=dt;
   knock24=g.beat<.36f?-2:int((g.beat-.36f)/.84f);
   if(edge&&g.knocks<3){
    if(g.onBeat()){g.knocks++;g.lastBeat=g.pulseIndex();g.hand=.29f;g.stumble=0;}
    else g.stumble=.56f;
   }
  }
  g.link=g.knocks/3.f;
 }else if(k==7){
  if(ready&&act){
   float v=abs(sinf(t*3.69f));g.link=sat(g.link+dt*(v<.4f?1.15f:-.074f));
  }
 }else if(g.link<1)g.link=sat(g.link+dt*(act&&ready?1.f/dur:-.31f));
 // 按满即可松手，音乐下的最后一句话讲完再转场。
 if(g.link>=1){
  if(g.finishedLine()&&(k!=6||g.cue==19)&&(k!=9||g.cue==25))enterStage(k==9?5:k+1);
 }
}
void reliefLook(int k){
 V f=facing(k);V u=g.axis*f.x+Z.cross(g.axis)*f.y,v=Z.cross(u);
 float t=g.local,q=k==8?sat((t-2.4f)*8)*sat((4.6f-t)*1.42f):0;
 float dist=g.cam?8.3f:k==9?5.89f:4.31f;
  if(!g.cam)for(float s=.62f;s<dist;s+=.14f)if(!clearPath(g.walk-f*s+Z.cross(f)*.76f)){dist=max(1.42f,s-.3f);break;}
 eye=g.p-u*dist+v*(g.cam?0:.76f)+Z*((g.cam?7.2f:1.95f)+.04f*sinf(g.stride*2)+q*.134f*sinf(t*41));
 aim=g.p+u*2.54f+Z*.12f;
 if(k==9&&!g.cam){
  // 担架转过山脚时将视线从滑坡一侧升起，避开断梁和露出的钢筋。
  float a=eased((g.walk.x-24.f)/7.f);
  V safe=site(g.walk+V{.13f,-5.19f,5.14f});
  eye=eye*(1-a)+safe*a;aim=aim*(1-a)+(g.p+u*1.21f)*a;
 }
 if(k==8&&!g.cam&&distanceTo(k)<4){
  float a=eased((4-distanceTo(k))/2);
  float b=eased((g.link-.46f)/.48f);
  eye=eye*(1-a)+site({39.14f+.57f*b,-14.53f+.97f*b,1.39f-.30f*b})*a;
  aim=aim*(1-a)+site({39.85f+.11f*b,-12,1.18f-.262f*b})*a;
 }
 if(k==7&&g.link>.01f&&!g.cam){
  float b=eased(g.link*3);eye=eye*(1-b)+site({15.74f,-3.14f,1.49f})*b;
  aim=aim*(1-b)+site({17.43f,.01f,.876f})*b;
 }
 look(56,0,q*sinf(t*23)+(k==9?g.sway*1.48f*sinf(g.stride*.5f):0));
}
