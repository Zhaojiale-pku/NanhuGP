#pragma once
// 影车只用真实录像的位置，不为追赶效果改变进度。公路与拉力使用同一个识别标记。
namespace Ghost32 {
constexpr int cyan=0x5ee8ff;
bool recorded(){return ghostTime>0&&ghost.size()>1;}
bool racing(){return !archivePlay&&!chapter&&!sortie&&practiceTurn<0&&(phase==Drive||phase==Start);}
bool shown(){return racing()&&ghostOn&&recorded();}
bool crossed(){return refClock()>=ghostTime;}
string range(float delta,float lateral){
 if(fabsf(delta)<1.0f)return fabsf(lateral)<1.7f?"重合":"并排";
 return string(delta>0?"前方  ":"后方  ")+to_string(int(fabsf(delta)+.5f))+" M";
}
// 保留同一帧的场景深度，禁止把影车画穿墙体。车体两遍只给最外层着色。
template<class Draw> void shell(Draw draw){
 glPushAttrib(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 glEnable(GL_DEPTH_TEST);glDepthFunc(GL_LEQUAL);
 glDisable(GL_BLEND);glDepthMask(true);glColorMask(false,false,false,false);
 draw();
 glColorMask(true,true,true,true);glDepthMask(false);
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glEnable(GL_BLEND);
 draw();
 glPopAttrib();
}
// 车顶定位符与地面短线保持深度测试。完全同位时能看见定位符及两侧的光轨，驾驶视野不叠第二个车厢。
// 拉力渲染先减去相机原点，公路在投影矩阵中处理平移。
void beacon(V pos,V front,V side,bool relative,GLuint restore,float opacity=1.f){
 V line=pos-eye;float d=line.len();
 if(line.dot(view)<.8f||d>500||opacity<=0)return;
 const float fade=opacity*sat((500.f-d)/110.f);
 V right=view.cross(Z).unit(),up=right.cross(view).unit();
 V base=relative?line:pos;
 glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_CURRENT_BIT);
 glUseProgram(0);glDisable(GL_TEXTURE_2D);glDisable(GL_CULL_FACE);
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glEnable(GL_DEPTH_TEST);glDepthMask(false);glDepthFunc(GL_LEQUAL);
 glBegin(GL_QUADS);
 if(d>2.7f){
  float w=clamp(d*.021f,.185f,4.6f);
  V tip=base+Z*2.04f+up*(w*.34f);
  auto chevron=[&](float span,float y,float h,int c,float a){
   color(c,a*fade);
   for(float sign:{-1.f,1.f}){
    V p=tip+up*(w*y),q=p+right*(sign*w*span)+up*(w*span*.54f);
    vertex(p);vertex(q);vertex(q+up*(w*h));vertex(p+up*(w*h));
   }
  };
  chevron(1.1f,-.14f,.68f,0x021422,.95f);
  chevron(.96f,0,.40f,cyan,1.f);
  chevron(.89f,.27f,.105f,0xe6ffff,.97f);
 }
 if(d>2.5f&&d<64){
  const float a=fade*sat((64-d)*.05f);
  for(int k:{-1,1}){
   V edge=base+side*(k*1.18f)+Z*.102f;
   // 光轨只贴着车身，两端渐隐，不暗示未跑过的路线。
   for(float r:{.119f,.044f}){
    V strip=side*r;
    for(int j:{-1,1}){
     V v=edge+front*(1.63f*j),tail=edge+front*(2.47f*j);
     color(cyan,a*(r>.1f?.24f:.93f));
     vertex(edge-strip);vertex(edge+strip);vertex(v+strip);vertex(v-strip);
     vertex(v-strip);vertex(v+strip);color(cyan,0);vertex(tail+strip);vertex(tail-strip);
    }
   }
  }
 }
 glEnd();glUseProgram(restore);glPopAttrib();
}
void circuit(){
 if(!shown())return;
 const float fade=sat((ghostTime+.65f-refClock())/.65f);
 if(fade<=0)return;
 Driver g=replay();V spot=g.pos(),line=spot-eye;
 float d=line.len();
 if(d>=500.f||line.dot(view)<-2.9f)return;
 // 只在相机贴入车体时淡出，距离按相机算，不能用玩家两车间距剔除。
 float separation=(spot-me.pos()).len();
 float alpha=fade*sat((d-1.9f)/1.45f)*sat((465.f-d)/100.f);
 // 同位时保留可辨认的车身轮廓和定位符，车漆以自己的车为主。
 alpha*=.43f+.57f*sat(separation/3.6f);
 if(alpha>.01f){
  glUseProgram(program);
  glUniform1f(uni("ghostAlpha"),.72f*alpha);
  shell([&](){car(g);});
  glUniform1f(uni("ghostAlpha"),0);
 }
 Section r=road(g.s);float c=cosf(g.yaw),s=sinf(g.yaw);
 beacon(spot,r.forward()*c+r.right()*s+Z*tanf(clamp(g.pitch,-.8f,.8f)),r.right()*c-r.forward()*s+Z*tanf(clamp(g.lean,-.8f,.8f)),false,program,fade);
}
#ifdef CHIJING_RETAIL
// 所有显示状态共用一张左侧信息卡。还没有轨迹时依然明确显示开关和生成条件。
void card(float x,float y,float w,bool enabled,const string& model,const string& best,
          const string& status,const string& split="",int splitTone=Ink31::quiet){
 using namespace Ink31;
 bool valid=enabled&&!best.empty();
 int tone=!enabled?quiet:valid?cyan:paper;
 box(x,y,w,71,dark,.84f,8);box(x,y,4,71,tone,.98f,8);
 say("影车",x+18,y+11,18,tone,bold);
 say(!enabled?"已关闭":valid?model:"暂无轨迹",x+66,y+11,18,cloud,bold,0,1,0,w-181);
 if(valid)say(best,x+w-15,y+9,21,cyan,number,1,1,.35f,92);
 else say(speedLimit?"有上限":"无上限",x+w-15,y+13,16,quiet,text,1);
 say(!enabled?"按 G 开启影车":status,x+16,y+41,17,enabled?cloud:quiet,text,0,1,0,w-(valid?111:27));
 if(valid){
  if(!split.empty())say(split,x+w-17,y+39,19,splitTone,number,1,1,0,92);
  else say("G  隐藏",x+w-17,y+41,16,quiet,text,1);
 }
}
string missing(){
 return Storage31::block==Storage31::Block::Busy?"存档正被另一个窗口使用":
        Storage31::readOnly()?"目录不可写，本局无法保存":
        saveIssue?"存档异常，请检查保存提示":
        mixed29?"已换极速档，下场重新记录":
        routeRecords[routeId].fastest>0?"只有成绩，重跑一圈生成影车":"本图本档跑完一圈即可生成";
}
void circuitCard(float x,float y,const string& model){
 if(!racing())return;
 string status,split;
 if(!recorded())status=missing();
 else if(crossed())status=lap<laps||style==2?"已冲线，下一圈同步":"影车已冲线";
 else if(style==0&&lastLine==0)status="在计时线等候";
 else if(phase==Start)status="个人最快圈";
 else if(ghostOn){
  Driver g=replay();
  status=range(g.s-(me.s-(lap-1)*N),g.x-me.x);
  if(checkpointTTL>.08f)split=(advantage>0?"+":"")+Ink31::fmt(advantage,2)+" S";
 }
 card(x,y,305,ghostOn,model,recorded()?timer(ghostTime):"",status,split,advantage>0?Ink31::rose:Ink31::mint);
}
void pin(V p){
 const float r=13.f;
 glBegin(GL_TRIANGLE_STRIP);
 for(int k=0;k<=28;k++){
  float t=k*2*PI/28;
  V a{cosf(t),sinf(t),0};color(0x042231);
  vertex(p+a*(r-3.2f));vertex(p+a*(r+2.4f));
 }
 glEnd();glBegin(GL_TRIANGLE_STRIP);
 for(int k=0;k<=28;k++){
  float t=k*2*PI/28;
  V a{cosf(t),sinf(t),0};color(cyan);
  vertex(p+a*(r-1.9f));vertex(p+a*(r+.9f));
 }
 glEnd();
 Ink31::disk(p.x,p.y,5.9f,Ink31::dark);
 Ink31::disk(p.x,p.y,4.5f,cyan);
}
#endif
}
