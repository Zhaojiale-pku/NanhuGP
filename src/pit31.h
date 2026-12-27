#pragma once
// 选项菜单共用一套行模型，手柄、键盘、鼠标均通过 change 分发。
namespace Pit31 {
using namespace Ink31;
using Bind31::cfg;
int tab=0,pressedRow=-1,dir=0;
float since=0,promptTime=0;
string prompt;
bool show(){return panel==Options;}
bool rallyReturn=false;
Panel previousPanel33=Home;
int size(){return tab==0?13:tab==1?(retail31?11:9):tab==2?12:(retail31?5:4);}
void tell(string s){prompt=s;promptTime=clockT+2.25f;}
void open(){
 previousPanel33=panel==Series33?Series33:Home;
 panel=Options;option=0;tab=0;promptTime=0;
 Bind31::capture=-1;Bind31::caught=0;
 since=clockT;rallyReturn=Rally::active;
}
void close(){
 Bind31::capture=-1;Bind31::caught=0;
 panel=previousPanel33;cupReset=false;noteTime=0;
 if(!test){savePreferences();Bind31::save();}
}
void selectTab(int i){tab=(i+4)%4;option=0;since=clockT;promptTime=0;}
string state(bool v){return v?"开启":"关闭";}
struct Row{string label,value,hint,sub;float pct=-1;};
Row entry(int i){
 static const string camera[]={"远追尾","低追尾","车头","驾驶舱"};
 static const string light[]={"晴朗白天","午后阵雨","蓝调时刻","霓虹黑夜"};
 const bool fixed=championship||chapter||rallyReturn||inTour32;
 auto percent=[](float f){return to_string(int(roundf(f*100)))+" %";};
 if(!tab){
  switch(i){
   case 0:return {"赛场光线",fixed?"跟随赛程":light[clamp(weather,0,3)],"快速切换整套光线和天气。","在车库按 E 可分别调整时段、气候和季节。"};
   case 1:return {"音乐音量",percent(musicGain),"调整背景音乐，保留车声和提示音。",music?"按 M 可临时关闭音乐。":"音乐已暂停，向右调整即可开启。",musicGain};
   case 2:return {"音效音量",percent(effectGain),"调节发动机、轮胎与环境声音。","全局静音优先于单项音量。",effectGain};
   case 3:return {"实时倒影",state(reflections),"在支持的湿滑路面上显示实时倒影。","雨天帧率偏低时，优先尝试关闭。"};
   case 4:return {"影车",state(rallyReturn?Rally::showGhost:ghostOn),rallyReturn?"显示本赛段的个人最佳轨迹。":"跟随本图当前极速档的最快单圈。",rallyReturn?"按 G 显示或隐藏。影车不会碰撞。":"按 G 开关。左上角显示目标，跑完一圈后生成。"};
   case 5:return {"驾驶辅助",state(assist),"在竞速弯道辅助收油并修正走线。","减轻冲向外侧护栏的趋势。仍需自己转向和刹车。"};
   case 6:return {"驾驶视角",camera[clamp(rallyReturn?Rally::camera:cam,0,rallyReturn||!isGT(pick)||chapter?2:3)],!rallyReturn&&isGT(pick)&&!chapter?"选择追尾、车头或驾驶舱视角。":"追尾和车头可选。山海车队另有驾驶舱。","驾驶时也可切换视角。"};
   case 7:return {"全屏显示",state(full),"使用当前显示器的无边框全屏。","按 F11 可快速切换窗口和全屏。"};
   case 8:return {"全局静音",state(mute),"同时静音音乐和游戏音效。","单项音量设定将保留。"};
   case 9:return {"建议走线",state(guideLine),"竞速时在前方标记入弯参考线。","青色为可加速段，黄色提示收油，红色提示刹车。"};
   case 10:return {"电影效果",state(filmFX),"打开竞速画面的调色与镜头效果。","想要更清晰的高速视野可关闭。"};
   case 11:return {"极速上限",speedLimit?"有上限":"无上限","超速后阻力渐增，喷氮仍能加速。","两档分榜。中途换档行驶不入榜。"};
   case 12:return {"氮气释放",allNitro?"一次全喷":"分次叠加","最多存五包，按一次触发喷射。","分次模式每按一次消耗一包，短时间连按能叠加推力。"};
  }
 }else if(tab==1){
  switch(i){
   case 0:return {"垂直同步",state(cfg.sync),"让画面更新与显示器刷新同步。","关闭可能减少输入延迟，也可能出现撕裂。"};
   case 1:return {"帧率限制",cfg.limit?to_string(Bind31::caps[cfg.limit])+" FPS":"不限","控制游玩时的最高渲染帧率。","物理计算保持每秒 120 次，菜单上限为 90 帧。"};
   case 2:return {"抗锯齿",cfg.aa?"MSAA  "+to_string(cfg.aa)+"x":"关闭","调整车身和护栏的边缘平滑度。",cfg.aa!=Bind31::configuredAA?"重新启动游戏后生效。":"当前实际采样为 "+to_string(Bind31::observedAA)+"x，取决于显卡支持。"};
   case 3:return {"视野角度",string(cfg.fov>0?"+":"")+to_string(cfg.fov)+"°","调整竞速和拉力的驾驶镜头。","较大的视角可以看见更多弯道外侧的路面。",(cfg.fov+8)/22.f};
   case 4:return {"减弱镜头运动",state(cfg.reduced),"减弱高速变焦、侧倾与震动。","保留转弯速度和漂移力度。"};
   case 5:return {"赛道灯光演出",state(showLights),"控制竞速沿线的动态灯光与烟花。","对闪光敏感时，建议关闭。"};
   case 6:return {"赛前与冲线动画",state(!cfg.skip),"关闭后直接进入倒计时和结算。","竞技和高原拉力共用此项。空格可单次跳过。"};
   case 7:return {"驾驶提示",state(cfg.tips),"起跑时提示当前玩法的关键操作。","显示氮气和助推带的剩余时间。"};
   case 9:return {"驾驶舱手套",state(cfg.gloves),"驾驶舱内显示车手的握姿与动作。","仅影响竞速的驾驶舱视角。"};
   case 10:{
    const char* picks[]={"随场景","潮汐序章","末班信号","翻越天际"};
    return {"配乐选择",picks[cfg.playlist],"可固定播放一首曲子，或由赛制自动切换。","首页与车库播放潮汐序章，竞速播放末班信号，拉力播放翻越天际。"};
   }
   case 8:return {"性能信息",state(cfg.overlay),"显示当前帧率与平均帧时间。","数值包含垂直同步与帧率限制产生的等待。"};
  }
 }else if(tab==2){
  static const string title[]={"加速","刹车 / 倒车","向左转","向右转","手刹 / 漂移","氮气","回望","切换视角","掉头","赛道复位"};
  if(i<10)return {title[i],Bind31::capture==i?"请按新键":Bind31::caption(cfg.map[i]),"按回车后按下新的键，Esc 取消。","适用于竞速和拉力。拉力翻车后无法复位，需重跑。"};
  if(i==10)return {"恢复驾驶按键","恢复默认","恢复原始驾驶键，其他设置保持不变。","方向键也能驾驶，菜单操作不会随改键变化。"};
  return {"手柄摇杆死区",to_string(cfg.dead)+" %","小幅漂移时可以略微增大死区。","死区过大会损失转向的细微变化。",cfg.dead/35.f};
 }else{
  if(i==0)return {"摇杆灵敏度",to_string(cfg.sense)+" %","调整摇杆转向响应。","方向变化过于突然时，尝试降低灵敏度。",(cfg.sense-50)/100.f};
  if(i==4)return {"震动反馈",to_string(cfg.force)+" %","调整碰撞、落地、漂移和换挡的震动。","调到零可完全关闭。新值会短暂试振。",cfg.force*.01f};
  if(i==1)return {"左摇杆",pad.live?to_string(int(roundf(100*pad.turn)))+" %":"未连接","实时测试死区与灵敏度。","回正后应接近 0，左右转动查看响应。",.5f+.5f*pad.turn};
  if(i==2)return {"油门  RT",percent(pad.gas),"按下右扳机查看油门输入。","方向键或左摇杆可浏览菜单。",pad.gas};
  return {"刹车  LT",percent(pad.brake),"按下左扳机查看刹车输入。","竞速手刹为 A，拉力手刹为 X，按 RB 喷射氮气。",pad.brake};
 }
 return {};
}
void adjust(int i,int d,bool enter){
 if(!tab){
  switch(i){
   case 0:if(!championship&&!chapter&&!rallyReturn&&!inTour32){int w=(weather+d+4)%4;applyClimate(defaultSlot(w),defaultSky(w),season);}break;
   case 1:musicGain=clamp(roundf(musicGain*20+d)/20,0.f,1.f);music=musicGain>.01;break;
   case 2:effectGain=clamp(roundf(effectGain*20+d)/20,0.f,1.f);break;
   case 3:reflections=!reflections;break;
   case 4:if(rallyReturn){Rally::showGhost=!Rally::showGhost;Rally::saveOptions();}else ghostOn=!ghostOn;break;
   case 5:assist=!assist;break;
   case 6:if(rallyReturn){Rally::camera=(Rally::camera+d+3)%3;Rally::saveOptions();}else if(!chapter&&isGT(pick))cam=(cam+d+4)%4;else cam=(min(cam,2)+d+3)%3;break;
   case 7:if(!test)toggleFull();break;
   case 8:mute=!mute;break;
   case 9:guideLine=!guideLine;break;
   case 10:filmFX=!filmFX;break;
   case 11:if(inTour32||(rallyReturn&&Rally::scene!=Rally::Card)){tell("本赛段结束后可在首页切换");break;}switchLimit29();break;
   case 12:allNitro=!allNitro;break;
  }
 }else if(tab==1){
  switch(i){
   case 0:cfg.sync=!cfg.sync;Bind31::applySync();break;
   case 1:cfg.limit=(cfg.limit+d+7)%7;break;
   case 2:cfg.aa=(cfg.aa+2*d+6)%6;break;
   case 3:cfg.fov=clamp(cfg.fov+2*d,-8,14);break;
   case 4:cfg.reduced=!cfg.reduced;break;
   case 5:showLights=!showLights;resetShow();break;
   case 6:cfg.skip=!cfg.skip;break;
   case 7:cfg.tips=!cfg.tips;break;
   case 8:cfg.overlay=!cfg.overlay;break;
   case 9:cfg.gloves=!cfg.gloves;break;
   case 10:cfg.playlist=(cfg.playlist+d+4)%4;break;
  }
 }else if(tab==2){
  if(i<10&&enter){Bind31::capture=i;Bind31::caught=0;}
  if(i==10&&enter){cfg.map=Bind31::defaults;tell("已恢复驾驶按键");}
  if(i==11)cfg.dead=clamp(cfg.dead+d,0,35);
 }else if(!i)cfg.sense=clamp(cfg.sense+d*5,50,150);
 else if(i==4){cfg.force=clamp(cfg.force+d*5,0,100);Bind31::previewEnd=clockT+.2f;}
}
float pos(int j){return 192.f+j*45.4f;}
void pointer(bool click,float wheel){
 if(Bind31::capture>=0)return;
 if(wheel)pressed[wheel>0?VK_UP:VK_DOWN]=true;
 if(!click)return;
 if(over(1272,804,261,65))pressed[VK_ESCAPE]=true;
 for(int i=0;i<4;i++)if(over(66,197+i*73,374,65)){selectTab(i);return;}
 for(int i=0;i<size();i++)if(over(490,pos(i),1035,45)){
  option=i;auto row=entry(i);
  if(row.pct>=0&&over(969,pos(i),300,43)){
   float value=sat((pointerX-969)/300.f);
   if(!tab&&i==1){musicGain=roundf(value*20)/20;music=musicGain>.01f;}
   else if(!tab&&i==2)effectGain=roundf(value*20)/20;
   else if(tab==1)cfg.fov=int(roundf(value*11))*2-8;
   else if(tab==2)cfg.dead=int(roundf(value*35));
   else if(tab==3&&!i)cfg.sense=50+int(roundf(value*20))*5;
   else if(tab==3&&i==4){cfg.force=int(roundf(value*20))*5;Bind31::previewEnd=clockT+.2f;}
  }else adjust(i,pointerX<1000||over(1286,pos(i),48,42)?-1:1,true);
  return;
 }
}
void controls(){
 if(Bind31::capture>=0){
  int c=Bind31::caught;Bind31::caught=0;
  if(c==VK_ESCAPE||tap(VK_ESCAPE)||tap('Q')){Bind31::capture=-1;return;}
  if(!c)return;
  if(!Bind31::enabledKey(c)){tell("请使用字母、数字、空格、Shift 或 Ctrl");return;}
  auto &a=cfg.map;auto it=find(a.begin(),a.end(),c);int row=Bind31::capture;
  if(it!=a.end()&&*it!=a[row]){tell("已与原操作交换按键");swap(a[row],*it);}
  else a[row]=c;
  Bind31::capture=-1;Bind31::clear();return;
 }
 if(tap(VK_ESCAPE)||tap('Q')||tap('O')&&!pad.held(XINPUT_GAMEPAD_RIGHT_SHOULDER)){close();return;}
 if(tap(VK_TAB)||tap('L')||tap('O')){selectTab(tab+(tap('L')?-1:1));return;}
 if(tap(VK_F11)&&!test)toggleFull();
 option=(option+yInput()+size())%size();
 if(!tab&&option==5&&tap('F'))assist=!assist;
 int k=xInput();if(k||tap(VK_RETURN))adjust(option,k?k:1,tap(VK_RETURN));
}
void draw(){
 begin();wash(0x060e16,.965f);grad(800-rangeX,450-rangeY,2*rangeX,rangeY*2,0x244461,.25f,0,true);
 brand(70,69,31);say("设置",482,60,47);say("PREFERENCES",1520,81,17,quiet,bold,1,1,2);
 box(70,147,1456,1.4f,edge,.75);
 constexpr const char* sections[]={"驾驶与声音","画面与体验","键盘改键","手柄测试"};
 for(int i=0;i<4;i++){
  int y=197+73*i;bool active=tab==i;
  if(active||over(66,y,374,65))box(70,y,356,63,active?hot:edge,active?1:.34,9);
  say(two(i+1),93,y+22,19,active?dark:quiet,number);
  say(sections[i],151,y+19,24,active?dark:cloud);
  if(active)stepArrow(398,y+31,1,15,dark);
 }
 auto current=entry(option);
 box(72,543,36,4,hot);
 say(current.label,72,571,25,paper);
 auto lines=[](const string&s,float y){
  string line;int offset=0;
  for(size_t i=0;i<s.size();){
   int n=(unsigned char)s[i]>=0xe0?3:(unsigned char)s[i]>=0xc0?2:1;
   string token=s.substr(i,n);i+=n;
   if(measure(line+token,18,regular)>349&&string("。！？、，）").find(token)==string::npos){say(line,72,y+offset,18,quiet,regular);offset+=30;line.clear();}line+=token;
  }
  say(line,72,y+offset,18,quiet,regular);return y+offset;
 };
 lines(current.sub,lines(current.hint,626)+39);
 for(int j=0;j<size();j++){
  float y=pos(j);bool active=j==option,hov=over(490,y,1035,45);auto row=entry(j);
  if(active||hov)box(488,y,1034,43,active?0xe7f1f8:edge,active?1:.42,5);
  else box(490,y+43,1034,.8,edge,.69);
  int tone=active?dark:cloud;
  say(row.label,516,y+10,21,tone);
  if(row.pct>=0){
   box(969,y+19,300,5,active?edge:quiet,.41f);box(969,y+19,300*row.pct,5,active?0xeb421d:mint);
   box(966+300*row.pct,y+14,6,15,tone);
  }
  if(active){stepArrow(1306,y+21,-1,12,tone);stepArrow(1496,y+21,1,12,tone);}
  say(row.value,1402,y+12,19,active?dark:mint,text,.5,1,0,149);
 }
 if(tab==3){
  say(pad.live?"手柄已连接":"等待连接手柄",510,436,31,pad.live?mint:sun);
  say("RT  加速         LT  刹车         RB  氮气         LB  回望",511,518,22);
  say("A  竞速手刹         X  拉力手刹         Y  视角         START  暂停",511,574,22);
  say("摇杆或十字键选择，A 确认，B 返回。",511,643,21,quiet);
 }
 box(71,799,1453,1.2f,edge);
 if(clockT<promptTime)say(prompt,75,830,21,sun);
 else say(Bind31::padLast?"LB / RB  切换分类      十字键  选择和调整      A  确认":"TAB  切换分类       上下  选择       左右  调整       ENTER  确认",75,830,18,quiet);
 box(1274,812,246,51,over(1272,804,261,65)?sun:cloud,1,8);
 say(Bind31::padLast?"B  保存并返回":"ESC  保存并返回",1398,827,20,dark,text,.5);
 end();
}
}
