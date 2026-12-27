// 与界面共用 1600 × 900 逻辑坐标，鼠标点击走键盘相同的逻辑。
namespace Pit31{bool show();void pointer(bool,float);}
namespace Front31 {void pointHome(bool,float);}
namespace Guide31 {bool paused();bool guide();void point(bool,float);}
#ifdef CHIJING_RETAIL
namespace Game32 {bool point(bool,float);}
#endif
struct Region{int x,y,w,h,key;};
Region hover={};
void pointerControl(){
 hover={};
 bool fire=clicked;clicked=false;float wheel=scrollSteps;scrollSteps=0;
 auto button=[&](int x,int y,int w,int h,int key){
  if(pointerX<x||pointerX>x+w||pointerY<y||pointerY>y+h)return false;
  hover={x,y,w,h,key};if(fire&&key)pressed[key]=true;
  return fire;
 };
 if(Pit31::show()){Pit31::pointer(fire,wheel);return;}
 if(Guide31::paused()||Guide31::guide()){Guide31::point(fire,wheel);return;}
 if(Rally::active){Rally::pointer25(fire,wheel);return;}
#ifdef CHIJING_RETAIL
 if(!chapter&&!sortie&&!eraPage&&!overview&&Game32::point(fire,wheel))return;
#endif
 if(lobby){
#ifndef CHIJING_RETAIL
  Front31::pointHome(fire,wheel);
#endif
  return;
 }
 if(sortie||eraPage){
  if(sortie&&(mission.brief||phase==Finish)){button(75,700,370,86,VK_RETURN);button(450,700,294,86,VK_ESCAPE);}
  if(may22){if(!trial||phase==Finish)button(55,672,1120,168,VK_RETURN);else if(jumpStage22<4)button(440,650,711,210,VK_SPACE);return;}
  if(eraPage&&!trial){button(0,145,300,540,VK_LEFT);button(1301,145,300,540,VK_RIGHT);button(360,688,900,211,VK_RETURN);}
  return;
 }
 if(chapter&&panel==Home&&(station.intro||phase==Finish)){
  if(station.intro){button(1190,0,400,98,VK_RETURN);if(station.sceneTime>=openingTime){button(340,784,920,112,VK_RETURN);button(0,0,355,90,VK_ESCAPE);}return;}
  if(station.ending){if(station.tail<closingTime)button(1200,0,390,90,VK_RETURN);else{button(287,812,387,88,VK_RETURN);button(905,812,387,88,VK_ESCAPE);}return;}
  button(90,652,376,72,VK_RETURN);button(478,652,199,72,VK_ESCAPE);return;
 }
 if(archivePlay){
  if(button(62,767,1476,35,0))seekClip(ghostTime*sat((pointerX-65)/1472),true);
  button(1360,36,209,71,'C');button(42,32,250,80,VK_ESCAPE);
  button(700,707,200,55,VK_UP);button(0,133,1600,515,VK_SPACE);
 }else if(help||overview)button(0,0,1600,900,VK_ESCAPE);
 else if(panel==Showroom){
  orbitRadius=clamp(orbitRadius-wheel*.34f,3.18f,8.f);
  if(button(1321,45,219,60,VK_ESCAPE)||button(43,784,195,77,VK_LEFT)||button(251,784,195,77,VK_RIGHT))return;
  if(fire&&pointerY>114&&pointerY<782){orbitDrag=true;dragX=pointerX;dragY=pointerY;}
  if(!leftDown)orbitDrag=false;
  if(orbitDrag){
   orbitYaw-=(pointerX-dragX)*.0062f;
   orbitHeight=clamp(orbitHeight+(pointerY-dragY)*.009f,.52f,4.18f);
   dragX=pointerX;dragY=pointerY;
  }
 }
 else if(panel==Conditions){
  for(int i=0;i<4;i++){
   if(button(96,294+85*i,95,76,0)){climateRow=i;cycleClimate(-1);}
   if(button(195,294+85*i,394,76,0)){climateRow=i;cycleClimate(1);}
  }
  button(92,691,182,76,VK_ESCAPE);button(280,691,305,76,VK_RETURN);
 }
 else if(panel==Courses){
  if(button(164,184,237,36,0))cursorTrack=mapTab(cursorTrack,false);
  if(button(411,184,238,36,0))cursorTrack=mapTab(cursorTrack,true);
  int first=cursorTrack<circuits?0:circuits;
  for(int i=first;i<(first?originalRoutes:circuits);i++)if(button(164,first?228+(i-first)*56:228+(i-first)*26,485,first?53:25,0)){
   if(i==cursorTrack)pressed[VK_RETURN]=true;
   cursorTrack=i;
  }
  button(140,733,270,81,VK_ESCAPE);button(1088,729,365,83,VK_RETURN);
 }else if(panel==Options){
  for(int i=0;i<13;i++){
   if(button(787,175+i*44,702,43,0)){
    option=i;
    if(i==1||i==2){
     float v=roundf(10*sat((pointerX-1102)/253.f))*.1f;
     if(i==1){musicGain=v;music=v>.001f;}else effectGain=v;
    }else pressed[VK_RIGHT]=true;
   }
  }
  button(759,753,764,74,VK_ESCAPE);button(10,100,699,680,VK_ESCAPE);
 }else if(panel==CupPage){
  button(132,731,238,87,VK_ESCAPE);button(1090,725,353,85,VK_RETURN);
  if(cup.running)button(399,733,562,80,'R');
  else{
   button(1090,201,248,75,VK_RIGHT);button(1344,201,115,75,VK_DOWN);
   button(397,739,176,63,VK_RIGHT);button(589,739,181,63,VK_DOWN);
  }
 }else if(panel==History){
  button(143,202,300,78,'T');button(139,733,242,74,VK_ESCAPE);
  button(1069,728,385,76,VK_RETURN);button(1230,653,217,63,'T');
  if(button(452,206,125,65,0))historyRow=historyRow>=4?historyRow-4:((models-1)/4)*4;
  if(button(643,206,125,65,0))historyRow=(historyRow/4*4+4)%(((models+3)/4)*4);
  int page=historyRow/4*4;
  for(int i=page;i<min(page+4,models);i++)for(int j=0;j<4;j++)
   if(button(464+j*239,349+(i-page)*72,222,65,0)){
    if(i==historyRow&&j==historyColumn)pressed[VK_RETURN]=true;
    historyRow=i;historyColumn=j;
   }
 }else if(phase==Menu){
  button(1193,395,341,97,'B');button(1193,495,341,32,VK_F3);button(1193,530,341,29,VK_F4);button(1350,353,210,42,VK_ESCAPE);
  button(341,159,176,46,VK_F1);
  button(220,348,163,54,'I');button(388,348,165,54,VK_F2);button(43,236,463,84,'T');button(51,346,165,56,VK_RIGHT);
  button(53,413,460,135,VK_RIGHT);button(1174,43,364,123,VK_DOWN);
  if(style==0)button(1187,176,347,54,'Z');
  button(1187,style==0?287:234,347,52,'G');
  button(565,690,245,66,'C');button(827,690,212,66,'L');
  button(1047,690,168,66,'O');button(1224,690,309,66,'E');button(1224,622,309,58,'N');button(1224,560,309,56,'U');
  button(1197,793,349,80,VK_RETURN);
  button(38,795,167,77,VK_RIGHT);button(206,795,144,77,VK_DOWN);button(351,795,125,77,'X');button(479,795,161,77,'T');
  button(665,795,142,77,'H');button(808,795,124,77,VK_TAB);button(934,795,146,77,VK_ESCAPE);
 }else if(phase==Pause){
  button(490,381,546,60,VK_RETURN);button(490,454,546,60,'R');button(490,527,546,60,'Q');
  button(490,600,142,58,'O');button(642,600,223,58,'H');
 }else if(phase==Finish){
  if(style==0){button(1085,722,368,87,VK_RETURN);button(146,733,307,74,'Q');}
  else{button(471,577,334,88,VK_RETURN);button(806,577,327,88,'Q');}
 }
}
void drawHover(){
 if(hover.w&&hover.w<1550)rect(hover.x,hover.y+hover.h-3,hover.w,3,0x9deaff,.94f);
}
