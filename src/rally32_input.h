// 菜单、回放、退赛和续段只沿一个状态机转换。手动重跑与途中救援分开。
int eventIndex32(){return series?0:slot-1;}
void choose32(int page){
 tutorial32=false;slot=(page+6)%6;series=slot==0||iron32();practice27=-1;
 clean32();loadStage(eventIndex32());scene=Card;reset();
}
void retry32(){
 // 耐力赛重跑必须回到第一段。普通联赛可重发当前段，累计时间在冲线时重新求和。
 if(iron32()||series&&(!validMode29||!stampValid32||speedLimit!=carryLimit32)){
  clean32();loadStage(0);
 }else if(series){
  tour=0;for(int i=0;i<ss;i++)tour=official32(tour+times[i]);
  times[ss]=0;
 }
 start();
}
void chooseCar102(int which){
 preview102=-1;
 if(which==machine102)return;
 machine102=which;saveOptions();boardMode29=-1;clean32();records();reset();
}
void control(){
 bool ok=tap(VK_RETURN),esc=tap(VK_ESCAPE),back=tap('Q')&&pad.held(XINPUT_GAMEPAD_B);
 if(tap('M'))music=!music;
 if(tap('V'))mute=!mute;
 if(tap('Q')&&!back){leave();return;}
 if((scene==Count||scene==Hold||scene==Live)&&speedLimit!=runLimit29){
  validMode29=false;ghost.clear();if(series)stampValid32=false;
 }
 if(scene==Card){
  if(preview102>=0){
   if(esc||back||tap(VK_F2)){preview102=-1;return;}
   const int count=int(size(garage102));
   int d=(tap(VK_RIGHT)||tap('D')||tap('I')||tap('O'))-(tap(VK_LEFT)||tap('A')||tap('L'));
   preview102=(preview102+d+count)%count;
   for(int k=0;k<count;k++)if(tap('1'+k)||tap(VK_NUMPAD1+k)||tap(VK_F13+k))preview102=k;
   view102=(view102+3+(tap(VK_DOWN)||tap('S')||tap('C'))-(tap(VK_UP)||tap('W')))%3;
   if(ok)chooseCar102(preview102);
   return;
  }
  if(tutorial32){
   if(ok||esc||back||tap(VK_TAB)||tap('C'))tutorial32=false;
   return;
  }
  if(tap(VK_F2)||(tap(VK_TAB)&&pad.held(XINPUT_GAMEPAD_BACK))){preview102=machine102;view102=0;return;}
  if(tap(VK_TAB)||tap('C')){tutorial32=true;return;}
  if(esc||back){leave();return;}
  if(boardMode29!=int(speedLimit)){clean32();reset();}
  if(tap('I')||(tap('T')&&pad.held(XINPUT_GAMEPAD_LEFT_THUMB))){
   chooseCar102((machine102+1)%int(size(garage102)));return;
  }
  int d=(tap(VK_RIGHT)||tap('D'))-(tap(VK_LEFT)||tap('A'));
  if(d){choose32(slot+d);return;}
  // 点击页签与按键走同一事件选择逻辑。
  for(int i=0;i<6;i++)if(tap(VK_F13+i)){choose32(i);return;}
  if(ss==3){
   int dy=(tap(VK_DOWN)||tap('S'))-(tap(VK_UP)||tap('W'));
   if(dy){practice27=(practice27+1+dy+9)%9-1;reset();}
   for(int n=0;n<=8;n++)if(tap('0'+n)||tap(VK_NUMPAD0+n)){practice27=n-1;reset();break;}
  }
  if(tap('N')||tap('O')){allNitro=!allNitro;savePreferences();}
  if(tap('R')&&passport32.opened()>1){
   passport32.finishPaint=(passport32.finishPaint+1)%passport32.opened();
   passport32.save();
  }
  if(tap('T')||tap('X')){tyre^=1;saveOptions();}
  if((tap('G')||tap('L'))&&!iron32()&&!practice()){showGhost=!showGhost;saveOptions();}
  if(ok){clean32();start();}
  return;
 }
 if(scene==Hold){
  if(tap('R'))retry32();
  else if(tap('I')||back)choose32(slot);
  else if(esc||ok||tap('P'))scene=priorScene;
  return;
 }
 if(scene==Replay){if(ok||esc||back||tap('F')||tap('X'))endReplay();return;}
 if(scene==Results){
  if((tap('F')||tap('X'))&&run.size()>2){scene=Replay;finalCar=a;cin=0;seek25();return;}
  if(tap('R')){retry32();return;}
  if(ok&&series&&ss<2&&stampValid32&&validMode29&&carryLimit32==speedLimit){
   loadStage(ss+1);start();return;
  }
  if(esc||back||ok){
   if(practice()){scene=Card;reset();}
   else choose32(slot);
  }
  return;
 }
 if(scene==Cross){if(ok||tap(VK_SPACE)||esc||back)scene=Results;return;}
 if(esc||back||tap('P')||(!focus&&!test)){priorScene=scene;scene=Hold;return;}
 if(tap('C')){camera=(camera+1)%3;saveOptions();}
 if(tap('G')&&!iron32()&&!practice()){showGhost=!showGhost;saveOptions();}
 if(scene==Count&&(ok||tap(VK_SPACE))&&cin<3.15f)cin=3.15f;
 if(scene!=Live)return;
 if(wreck28.active){
  if(tap('R')||(ok&&wreck28.rest))retry32();
  return;
 }
 int count=jetEdges?jetEdges:int(tap(VK_SHIFT))+int(tap(VK_CONTROL));
 if(pad.held(XINPUT_GAMEPAD_RIGHT_SHOULDER)&&tap('O'))count++;
 bottles28.queue=min(5,bottles28.queue+count);
}
