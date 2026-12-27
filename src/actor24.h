// 各段网格的局部 -Z 轴指向远端。解析求解关节，肘部向后屈，膝盖向前屈。
V hinge24(V a,V b,V pole,float u,float v){
 V dir=(b-a).unit();float distance=clamp((b-a).len(),abs(u-v)+.002f,u+v-.0001f);
 V normal=(pole-dir*pole.dot(dir)).unit();
 float r=(u*u-v*v+distance*distance)/(.00001f+2*distance);
 return a+dir*r+normal*sqrtf(max(0.f,u*u-r*r));
}
void bone24(Kit& kit,int id,V a,V b,float nominal,int mirror){
 V v=b-a;float d=v.len();
 // 最短弧对齐，避免过竖直轴时口袋和徽章翻转。
 V axis={v.y,-v.x,0};push(a);
 if(axis.len()>.000001f)glRotatef(acosf(clamp(-v.z/max(.0001f,d),-1.f,1.f))/D,axis.x,axis.y,0);
 glScalef(1,mirror,d/nominal);kit.at(id,{});pop();
}
enum Pose24 {Idle,Carry,Beam,Seated,Briefing,Child,Patient,Help,PassHelmet};
void actor24(Kit& kit,V p,float yaw,int kind,Pose24 pose,float stride=0,float speed=0,float work=0,float scale=1,float seed=0){
 if(jumpStage22!=1&&(p-eye).dot(view)<-2.6f)return;
 float t=clockT+seed,w=sat(speed/2.1f),run=sat((speed-3.f)*.45f);
 float lift=pose==Beam?1.f-eased((work-.18f)/.81f):pose==Help?.59f:0.f;
 bool passing=pose==PassHelmet;
 float liftHat=eased((work-.24f)/.20f),giveHat=eased((work-.40f)/.431f);
 if(passing)lift=.19f*liftHat+.81f*giveHat;
 float crouch=pose==Carry?.21f*work:lift*.32f;
 float march=sinf(stride),breath=.008f*sinf(t*2.43f);
 bool sit=pose==Seated||pose==Child,lying=pose==Patient;
 float down=sit||lying?0.f:-crouch-.034f*w+.025f*w*cosf(2*stride)-.025f*run;
 bool soldier=kind<2;
 float bend=(sit?.19f:lying?0:lift*.53f+w*.118f+run*.18f+(pose==Carry?.104f:0))+.008f*cosf(t*2.2f);
 float pelvis=.024f*w* sinf(stride+.4f);
 push(p,yaw,0,lying?-90:0);
 glScalef(scale,scale,scale);
 V center{-.128f*lift,pelvis,down};
 push(center,0,1.1f*sinf(t*1.62f),bend/D);
 kit.at(soldier?31:kind+30,{0,0,breath*.4f},0,{1,1,1+breath*.56f});
 float ask=pose==Briefing?1.f:0.f;
 float glance=(1-w)*sinf(.84f*t)*8+ask*6*sinf(1.8f*t);
 float nod=ask*(3.8f*sinf(t*4)+1.65f*sinf(10*t))+(pose==Carry?11.f:0)+lift*8+(pose==Child?-12.f+10.f*work:passing?14.f*giveHat:0.f);
 push({0,0,.569f+breath*.46f},glance,2.17f*sinf(t*.96f),nod-bend*31);
 float blink=1-eased(abs(remainderf(t+1.87f,3.72f))/.116f);
 glUniform3f(uni("face24"),blink,.85f*sinf(t*1.43f),ask);
 kit.at(20+kind,{0,0,-.603f});
 if(kind==4&&(pose==Patient||(pose==Child&&work>=.837f)))
  kit.at(48,{0,0,.17f},0,{1.253f,1.253f,1.253f},0,2);
 glUniform3f(uni("face24"),0,0,0);
 pop();pop();
 V hat={.024f+.55f*giveHat,0,.732f+.224f*liftHat-.947f*giveHat+.083f*sinf(giveHat*PI)};
 float hatSize=1-.103f*giveHat;
 if(passing&&work<.837f)kit.at(48,hat,180*giveHat,{hatSize,hatSize,hatSize},0,-7*sinf(giveHat*PI));
 for(int d:{-1,1}){
  float q=stride/(PI*2)+(d<0?.5f:0);q-=floorf(q);
  float support=.606f-.206f*run;
  float swing=sat((q-support)/(1.f-support));
  float f=q<support?1-2*q/support:-1+2*eased(swing);
  float h=sin(PI*swing);
  V hip=center+V{0,d*.104f,-.011f};
  V ankle{w*f*(pose==Carry?.196f:.306f+.049f*run),d*(.122f-.012f*w),-.838f+w*h*(.129f+.181f*run)};
  if(sit)ankle={.57f,.169f*d,-.324f+.066f*d};
  if(lying)ankle={-.02f,.099f*d,-.828f};
  V knee=hinge24(hip,ankle,{1,d*.063f,0},.425,.413);
  int ix=soldier?25:36+(kind-2)*4;
  bone24(kit,ix+2,hip,knee,.433f,d);
  bone24(kit,ix+3,knee,ankle,.43f,d);
  kit.at(30,ankle,d*4,{1,1,1},0,sit?-15.f:lying?-12.f:w*(21*h-7*f));
  V shoulder=center+V{.465f*sinf(bend),d*.198f,.465f*cosf(bend)};
  V wrist=center+V{.078f-.257f*march*w*d+.033f*sinf(t*1.71f+d),.226f*d,-.083f+.119f*w+run*.137f};
  if(passing){
   float reach=eased(work/.239f)*(1-eased((work-.845f)/.155f));
   V grip=hat+V{.017f,.136f*d*hatSize,.031f};
   wrist=wrist*(1-reach)+grip*reach;
  }
  if(pose==Carry)wrist={-.013f,.328f*d,-.11f-.251f*work};
  if(pose==Briefing)wrist=d>0?V{.181f,.077f,.473f+.012f*sinf(4*t)}:V{.285f,-.265f,.206f+.09f*sinf(3.17f*t)};
  if(pose==Help)wrist={.365f+d*.094f,d*.023f,.055f+.068f*work};
  if(pose==Beam)wrist={.38f,d*.184f,-.273f+work*.535f};
  if(sit)wrist={.333f,.131f*d,.092f+.089f*d};
  if(lying)wrist={.176f,.078f*d,.133f};
  V pole={-1,.44f*d,-.41f};
  V elbow=hinge24(shoulder,wrist,pole,.30f,.275f);
  bone24(kit,ix,shoulder,elbow,.30f,d);
  bone24(kit,ix+1,elbow,wrist,.275f,d);
  kit.at(29,wrist,0,{1,float(-d),1},0,passing?-33:pose==Briefing&&d>0?154:pose==Beam?-72:0);
  if(pose==Briefing&&d>0)kit.at(35,wrist+V{.015f,-.018f,.055f},0,{.73f,.73f,.83f},0,-9);
 }
 pop();
}
