#pragma once
void storyLine(const string& s,float x,float y,float width,float size,int k,int face){
 string line;
 for(size_t j=0;j<s.size();){
  int n=(unsigned char)s[j]<128?1:(unsigned char)s[j]<224?2:3;
  string c=s.substr(j,n);j+=n;
  if(!line.empty()&&measure(line+c,size,face)>width-14&&string("。，、？！」").find(c)==string::npos){
   say(line,x,y,size,k,face);y+=size*1.63f;line.clear();
  }
  line+=c;
 }
 say(line,x,y,size,k,face);
}
void wallpaper(){
 wash(0x09121c,1);
 grad(800-rangeX,450-rangeY,rangeX*2,rangeY*2,0x24455a,.33f,0,true);
 grad(517,450-rangeY,rangeX+283,rangeY*2,0x080c11,0,.62f);
}
void vignette(){
 float x=800-rangeX,y=450-rangeY;
 grad(x,y,953-x,rangeY*2,0x060a0f,1,0);
 grad(x,y,741-x,rangeY*2,0x0a1623,.96f,0);
 grad(x,476,rangeX*2,450+rangeY-476,0x03090f,0,.97f,true);
 grad(x,y,rangeX*2,253-y,0x07101c,.76f,0,true);
}
void flashInfo(){
 if(clockT>=tipUntil)return;
 box(319,791,851,77,night,.99f,5);say(info,737,819,21,sun,text,.5f,1,0,801);
}
void actButton(float x,float y,float w,string textLabel,bool selected=true,int tint=hot,string input=""){
 int k=selected?dark:cloud;
 bool hov=over(x-7,y-8,w+16,84);
 box(x,y,w,63,selected?(hov?sun:tint):(hov?0x475762:0x263342),1,9);
 string keyName=input.empty()?(Bind31::padLast?"A":"ENTER"):input;
 if(keyName!="-"){
  say(keyName,x+24,y+22,16,k,number);say(textLabel,x+w-23,y+19,23,k,text,1,1,.35f,w-88);
 }else say(textLabel,x+w/2,y+20,22,k,text,.5f,1,.2f,w-30);
}
void pageTop(string title,string en){
 brand(75,72,31);say(title,536,53,53,cloud,bold,0,1,1,0,.08);
 say(en,1524,80,18,quiet,bold,1,1,2.3f);
 box(75,134,1445,1.34f,quiet,.42);
}
void footer(string textLabel,string hints,bool ready=true){
 box(75,773,1445,1.3f,quiet,.4);
 Front31::optionKey(79,818,207,Bind31::padLast?"B":"ESC","返回");
 say(hints,352,821,18,quiet,text,0,1,.2f,790);
 actButton(1200,801,318,textLabel,ready);
 flashInfo();
}
void stars(int n,float x,float y,float h=20,int tone=sun){
 for(int j=0;j<3;j++){
  color(j<n?tone:0x50606d);glBegin(GL_TRIANGLE_FAN);glVertex2f(x,y);
  for(int t=0;t<11;t++){float theta=(t-2.5f)*PI*.2f;float r=h*(t%2?.253f:.56f);glVertex2f(x+cosf(theta)*r,y+sinf(theta)*r);}
  glEnd();x+=h*1.32f;
 }
}
string modeCap(){return speedLimit?"有上限":"无上限";}
string score(int type,float value){
 if(value<=0)return "—";
 if(type==0)return "第 "+to_string(int(value))+" 名";
 if(type==3)return to_string(int(value))+" 分";
 return timer(value);
}
// 首页只选择模式。署名与版本仅显示在这里，不叠到车辆或比赛镜头上。
void titleMenu(){
 vignette();
 float left=800-rangeX,top=450-rangeY;
 grad(left,top,825-left,rangeY*2,0x07101a,.54f,0);
 grad(left,561,rangeX*2,450+rangeY-561,0x030a11,0,.95f,true);
 brand(79,75,39);
 const int accents[]={hot,0xffc161,mint};
 int selected=choice==6?2:choice==2?1:0,tint=accents[selected];
 if(previousChoice!=choice){previousChoice=choice;changed=clockT;}
 float amount=Bind31::cfg.reduced?0:1-eased((clockT-changed)/.23f);
 // 三行共用命中框。切换时只有文字轻轻滑入，按钮、鼠标位置和镜头保持稳定。
 box(76,185,456,1,cloud,.25f);
 say("选择模式",78,151,18,paper,text,0,.96f,1.6f);
 say("SELECT MODE",528,152,16,quiet,number,1,.94f,2.8f);
 for(int i=0;i<mainRows;i++){
  bool on=i==selected;float y=homeLine(i);
  bool hover=over(70,y,468,homeHeight);
  int ink=on?dark:cloud;
  float pad=on?9*(1-amount):0;
  if(on){
   box(60,y,8,homeHeight,tint,1,14);
   box(77,y,450,homeHeight,cloud,1,14);
   // 右端三道与标志同角度的掠影。
   for(int j=0;j<3;++j)box(386+j*27,y,12,homeHeight,tint,.085f+.07f*j,14);
  }else{
   box(77,y,450,homeHeight,hover?edge:0x152331,hover?.92f:.72f,14);
   box(77,y+homeHeight-1,450,1,cloud,.15f);
  }
  int muted=on?0x46515c:quiet;
  say(two(i+1),103,y+43,27,muted,fast,0,.96f,0,50,.06f);
  box(160,y+31,1,56,ink,.19f);
  say(homeName[i],188+pad,y+21,44,ink,bold,0,1,1.6f,200,.09f);
  say(homeCode[i],190+pad,y+80,16,muted,number,0,1,2.1f);
  stepArrow(484,y+58,1,on?21:15,on?dark:quiet,hover||on?1:.58f);
 }
 say("开发者",78,714,17,quiet);
 say(NANHU_DEVELOPER,146,712,20,paper,regular);
 say("V " NANHU_VERSION,524,715,17,quiet,number,1,1,1.8f);
 string line,head,subtitle,call;
 if(choice==0){
  line=string("CIRCUIT    /    ")+modeCap();head=map33(routeId).place;
  subtitle=string(carName[pick])+"     /     "+to_string(trackCount)+" 个场地     "+to_string(models)+" 辆赛车";
  call="进入车库";
 }else if(choice==2){
  line="STORY    /    "+string(shelfNames[storyShelf]);
  head=storyShelf==2?events[selecting].name:storyShelf==1?rideTitle33[ride]:storyTitle33[story33];
  subtitle="5 个故事      8 段行迹      16 站巡回";
  call="选择篇章";
 }else{
  line="RALLY    /    高原砂石";head="千岭纵贯";
  subtitle="4 个赛段      6 辆拉力车      三段联赛";
  call="选择赛段";
 }
 float x=647+21*amount;
 box(x,616,29,4,tint,1,2);
 say(line,x+46,606,20,paper,text,0,1,.8f,804);
 say(head,x-3,644,60,cloud,bold,0,1,1.3f,861,.1f);
 say(subtitle,x,725,22,cloud,regular,0,.96f,.4f,843);
 box(75,773,1445,1,cloud,.29f);
 Front31::optionKey(78,819,135,Bind31::padLast?"BACK":"H","指南");
 Front31::optionKey(247,819,135,Bind31::padLast?"RB":"O","设置");
 Front31::optionKey(414,819,164,Bind31::padLast?"B":"ESC","退出");
 say("虚拟赛道，请勿在现实中模仿危险驾驶。",647,799,22,cloud,text,0,1,.2f,515);
 say(Bind31::padLast?"摇杆或十字键    切换模式":"方向键或滚轮    切换模式",647,837,17,quiet);
 actButton(1190,799,329,call,true,tint);
 Front31::status();if(Front31::question)Front31::leave();
}
// 三种故事共用一个顶栏，保留各自的选择和进度。
void storyTop(){
 box(800-rangeX,450-rangeY,rangeX*2,rangeY-312,0x08121d,.87f);
 mark(78,70,34);say("剧情",180,56,53,cloud,bold,0,1,1,0,.10f);
 say("STORY",312,78,19,quiet,number,0,1,2);
 box(75,133,1446,1,quiet,.5f);
 for(int j=0;j<3;++j){
  int tone=storyShelf==j?cloud:quiet;
  float x=storyTabX(j);
  bool hover=over(x,storyTabY,storyTabW,storyTabH);
  if(hover||storyShelf==j)box(x,storyTabY,storyTabW,storyTabH,cloud,hover?.16f:.065f,7);
  say(shelfNames[j],x+27,74,27,tone,bold);
  say(two(j==0?5:j==1?8:16),x+222,77,23,storyShelf==j?sun:quiet,number,1,1,.8);
  if(storyShelf==j)box(x,129,storyTabW,5,sun,1,2);
 }
 if(panel==CupPage){
  say(to_string(progress.total())+" / 48 星",1514,64,19,sun,text,1);
  say(modeCap(),1514,96,16,quiet,text,1);
 }else say(Bind31::padLast?"LB   /   RB":"左右切换",1514,78,19,quiet,text,1);
}
void garageMenu(){
 vignette();Front31::optionKey(76,78,246,Bind31::padLast?"B":"ESC","返回首页");
 Front31::optionKey(1142,78,167,"H","指南");
 const bool hasTarget=Ghost32::recorded();
 const bool hover=over(550,57,519,66);
 box(550,57,519,66,hover?edge:night,hover?.8f:.92f,8);
 box(550,57,4,66,ghostOn?Ghost32::cyan:quiet,1,8);
 box(572,75,32,30,cloud,1,3);say("G",588,79,20,dark,bold,.5f);
 say(ghostOn?"影车开启":"影车关闭",625,78,20,ghostOn?Ghost32::cyan:quiet,bold);
 if(ghostOn&&hasTarget){
  say(carName[ghostCar],749,79,19,cloud,text,0,1,0,175);
  say(timer(ghostTime),1044,77,22,Ghost32::cyan,number,1);
 }else say(ghostOn?Ghost32::missing():"点击或按 G 开启",1044,79,18,paper,text,1,1,0,307);
 Front31::optionKey(1367,78,152,Bind31::padLast?"RB":"O","设置");
 say("自由竞速",77,148,43,cloud,bold,0,1,.4,0,.08f);
 const auto& e=map33(routeId);
 const char* names[]={"","赛车","路线","赛制","对手","气候","车漆","纪录","联赛"};
 string values[]={ "",carName[pick],e.place,eventName[style],style==0?levelName[difficulty]:ghostOn?"显示":"隐藏",
  string(hours[clockSlot])+" / "+skies[skyType],colours[paint],"个人纪录",cup.running?"继续三站联赛":"三站联赛"};
 for(int i=1;i<=garageLast;i++){
  bool sel=i==row,hov=over(71,setupLine(i),443,garageHeight);
  float y=setupLine(i);int tone=sel?dark:cloud;
  if(sel||hov)box(72,y,441,garageHeight,sel?cloud:quiet,sel?1:.2,8);
  else box(79,y+60,433,1,edge,.71f);
  say(i==4&&style!=0?"影车":names[i],123,y+18,21,sel?0x475363:quiet);
  say(values[i],452,y+17,23,tone,text,1,1,.6f,254);
  if(i<7&&i!=5)stepArrow(94,y+29,-1,14,tone);
  stepArrow(487,y+29,1,14,tone);
 }
 int hue=hot;
 say("GARAGE    "+two(pick+1)+" / "+to_string(models),649,628,20,sun,number,0,1,1.4f);
 say(carName[pick],646,666,53,cloud,bold,0,1,.5f,322,.11f);
 say(carKind[pick],650,738,19,quiet,text,0,1,0,338);
 Front31::optionKey(394,155,221,"F2","全部赛车");
 int top=int(cars[pick].top*3.6f+.5f);
 for(int k=0;k<3;k++){
  float t=k==0?(cars[pick].accel-10)/6:k==1?(cars[pick].grip-13.0f)/8.f:(cars[pick].top-38)/49;
  say(k==0?"加速":k==1?"抓地":"极速",1020,637+43*k,18,quiet);
  box(1080,641+43*k,241,11,edge,.65f,4);box(1080,641+43*k,241*sat(t),11,k==2?sun:cloud,1,4);
 }
 say(modeCap(),1519,638,20,mint,text,1);
 say(to_string(top),1437,702,50,cloud,fast,1);say("KM/H",1522,732,19,quiet,number,1);
 say("基础极速",1522,693,15,quiet,text,1);
 box(74,770,1447,1.35f,edge,.9);
 string hint=row==0?styleHint[style]:row==1?(Bind31::padLast?"按 A 打开车库目录，按 X 查看实车。":"确认打开车库目录，按 I 查看实车。"):row==2?"左右快速切换，确认打开全部赛道。":row==3?"左右更改赛制，空格直接出发。":row==4?style==0?"极限对手有额外的性能加成。":"影车使用本图当前极速档的最快完整单圈。":row==5?"在环境面板分别选择时段、天气与季节。":row==6?"剧情里的山海来信可解锁更多车漆。":row==7?"按车辆与赛制查阅个人成绩。":"三站累计积分，夺冠解锁流金车漆。";
 say(hint,77,822,19,quiet,regular,0,1,0,470);
 Front31::optionKey(600,819,175,Bind31::padLast?"BACK":"T","选图");
 Front31::optionKey(833,819,122,"E","气候");
 Front31::optionKey(1009,819,154,"X","换色");
 actButton(1216,800,303,"出发",!row||over(1212,769,320,92),hot,row?"SPACE":"");
 if(!row)say(Bind31::padLast?"十字键 选项     左右 换车":"上下 选项      左右 换车     I  展厅",1518,162,19,quiet,text,1);
 Front31::status();flashInfo();
}
void studioMenu(){
 grad(800-rangeX,450-rangeY,rangeX*2,703-rangeY+110,0x0a0f19,.74f,0,true);
 grad(800-rangeX,637,rangeX*2,rangeY-187,0x060b11,0,.92f,true);
 say(carName[pick],75,59,39,cloud,bold,0,1,.7,0,.1);
 say("STUDIO      /      "+two(pick+1)+"    OF    "+to_string(models),77,120,15,quiet,number,0,1,1.7);
 Front31::optionKey(1347,61,179,Bind31::padLast?"B":"ESC","返回");
 string angles[]={"车头","车尾","轮组","尾灯",(pick>0&&pick<ferrari458)||isRallyRoad(pick)?"俯视":"座舱"};
 int pos=studio33(pick).shot;
 say(Bind31::padLast?"摇杆环绕     十字键换车     A  切换机位":"拖动旋转     滚轮缩放     N  灯光     左右换车",74,731,18,quiet);
 Front31::optionKey(65,817,197,"<","上一辆");
 Front31::optionKey(263,817,179,">","下一辆");
 for(int i=0;i<5;i++){
  bool sel=pos==i;int x=473+i*146;
  box(x,799,135,61,sel?cloud:over(x,790,144,79)?edge:night,1,9);
  say(to_string(i+1)+"  "+angles[i],x+72,819,20,sel?dark:cloud,text,.5);
 }
 Front31::optionKey(1241,817,135,"X","换漆");
 Front31::optionKey(1378,817,158,Bind31::padLast?"BACK":"SPACE","隐藏");
}
void switchVolume(int active,bool career){
 for(int z=0;z<4;z++){
  int x=74+z*367;bool sel=z==active,locked=career&&!progress.ready(z*4);
  box(x,168,340,60,sel?cloud:over(x,166,353,63)?edge:0x1f2d3a,1,8);
  say(two(z+1),x+24,188,19,sel?dark:quiet,number);say(volumes[z],x+77,185,24,sel?dark:cloud);
  if(!career)say(labels[z],x+318,190,16,sel?0x344452:quiet,number,1,1,1.3f);
  else{
   int sum=0;for(int i=0;i<4;i++)sum+=progress.card[z*4+i].stars;
   say(locked?to_string(need[z])+" 星开启":to_string(sum)+" / 12",x+318,188,19,sel?dark:locked?quiet:sun,text,1);
  }
 }
}
void routeArt(int id,float x,float y,float w,float h,bool running=false){
 auto&t=preview[id];t.prepare(baseCircuit(id),true);
 float scale=min(w/max(1.f,t.xmax-t.xmin),h/max(1.f,t.ymax-t.ymin));
 auto xy=[&](const V& q){return V{x+w*.5f+(q.x-(t.xmax+t.xmin)*.5f)*scale,y+h*.5f-(q.y-(t.ymax+t.ymin)*.5f)*scale};};
 int n=int(t.line.size()),step=running?9:4;
 auto line=[&](float thick,int tone,float alpha,bool overlay){
  glBegin(GL_QUADS);
  for(int i=0;i<n;i+=step){
   int b=min(n,i+step);V p=xy(t.line[i].p),q=xy(t.line[b==n?0:b].p);
   V r=V{p.y-q.y,q.x-p.x,0}.unit()*thick*.5f;
   V d=(q-p).unit()*(running?.61f:1.37f);
   int code=tone;
   if(overlay){
    for(auto&g:t.halls)if(i>=g.first&&i<=g.second){code=0x7dbbfe;break;}
   }
   color(code,alpha);
   vertex(p+r-d);vertex(p-r-d);vertex(q-r+d);vertex(q+r+d);
  }
  glEnd();
 };
 line(running?8:14,dark,.84f,false);line(running?3.7f:7.8f,running?cloud:zoneColour33[group33(id)],1,true);
 V start=xy(t.line[0].p);
 if(!running){
  for(int s:t.takeoff){V p=xy(t.line[s].p);disk(p.x,p.y,4.25f,dark);disk(p.x,p.y,2.7f,sun);}
  disk(start.x,start.y,11,dark);disk(start.x,start.y,7,hot);disk(start.x,start.y,3,cloud);
 }else{
  disk(start.x,start.y,4,quiet);
  if(Ghost32::shown())Ghost32::pin(xy(replay().pos()));
  for(int i=num-1;i>=0;i--){
   auto& d=grid[i];if(i&&d.finished)continue;
   V p=xy(road(d.s).pos(d.x));disk(p.x,p.y,i?5:10,dark);disk(p.x,p.y,i?3.7f:7,i?sun:hot);
   if(!i){V f=road(d.s).forward();V dx{f.x,-f.y,0};V side{dx.y,-dx.x,0};if(cosf(d.yaw)<0)dx=dx*(-1.f);
    color(cloud);glBegin(GL_TRIANGLES);vertex(p+dx*14);vertex(p+side*4);vertex(p-side*4);glEnd();
   }
  }
 }
}
void tourMenu(){
 int i=selecting/4;const auto&e=events[selecting];
 storyTop();
 switchVolume(i,true);
 for(int j=0;j<4;j++){
  int ix=4*i+j;float y=eventLine(j);bool sel=ix==selecting;
  auto& q=events[ix];
  if(sel||over(70,y,654,113))box(75,y,619,110,sel?cloud:edge,sel?1:.38,9);
  else box(80,y+112,609,1,edge,.58);
  say(two(ix+1),104,y+35,34,sel?0xb63c18:hues[i],fast);
  say(q.name,188,y+22,28,sel?dark:cloud);
  say(string(q.place)+"    /    "+eventName[q.kind],189,y+67,19,sel?0x42525e:quiet);
  stars(progress.card[ix].stars,577,y+54,23,sel?0xe45b19:sun);
 }
 box(759,268,1,461,edge,.7);
 say("第 "+two(selecting+1)+" 站   /   "+e.map,822,266,18,hues[i],number,0,1,1.7f);
 say(e.name,819,310,48,cloud,bold,0,1,.8f,488,.08);
 say(carName[e.car],1518,332,24,paper,text,1);
 storyLine(e.story,822,388,691,22,quiet,regular);
 say(string(eventName[e.kind])+"     /     "+(e.kind==0?string(levelName[e.level])+"对手":string(hours[e.hour]))+"     /     "+skies[e.sky],822,488,20,cloud);
 box(821,531,697,1,edge);
 for(int j=0;j<3;j++){
  int y=555+j*45;stars(3-j,841,y+11,17);say(goal(selecting,3-j),943,y,21,cloud);
  int obtained=progress.card[selecting].stars;
  say(obtained>=3-j?"已达成":"",1508,y+2,18,mint,text,1);
 }
 say("本站最佳",822,705,19,quiet);say(score(e.kind,progress.card[selecting].record),1515,695,31,paper,number,1);
 footer(progress.ready(selecting)?"开始本站":to_string(need[i])+" 星开启",Bind31::padLast?"左右    切换篇章          上下    选择赛站":"左右    切换篇章          上下    选站          PgUp / PgDn    换章",progress.ready(selecting));
}
void routeMenu(){
 int z=group33(cursorTrack),tint=zoneColour33[z];
 pageTop("选择赛道","ROUTES    /    43     /    "+modeCap());
 for(int c=0;c<6;c++){
  int x=74+244*c;bool sel=z==c,hover=over(x,153,238,74);
  box(x,162,225,60,sel?cloud:hover?edge:night,1,8);
  say(zoneName33[c],x+23,180,23,sel?dark:cloud);
  say(two(amount33[c]),x+197,184,18,sel?edge:zoneColour33[c],number,1);
 }
 for(int i=0;i<amount33[z];i++){
  int id=groups33[z][i];bool sel=id==cursorTrack;
  float y=listLine(i);
  if(sel||over(70,y,589,54))box(74,y,574,51,sel?cloud:edge,sel?1:.47f,8);
  else box(80,y+53,561,1,edge,.52f);
  say(two(id+1),102,y+15,21,sel?0xc4401a:quiet,fast);
  say(map33(id).place,169,y+13,23,sel?dark:cloud);
  if(id==routeId)disk(454,y+26,4,sel?hot:mint);
  say(fmt(lengths[baseCircuit(id)]/1000.f,3)+" KM",609,y+16,18,sel?dark:tint,number,1);
 }
 auto&t=preview[cursorTrack];t.prepare(baseCircuit(cursorTrack),true);
 const auto& m=map33(cursorTrack);
 say(m.place,720,248,31,cloud,bold,0,1,.3);
 say(m.map,896,259,16,tint,number,0,1,1.3f,389);
 say(newVenue(cursorTrack)?m.story:m.letter,721,302,17,quiet,text,0,1,0,582);
 int peak=routeRecords[cursorTrack].peak;float pb=routeRecords[cursorTrack].fastest;
 float avg=routeRecords[cursorTrack].average(cursorTrack);
 auto stat=[&](string a,string b,float x,int k){
  say(a,x,650,18,quiet);say(b,x,684,30,k,number,0,1,.5f,242);
 };
 stat("历史极速",peak?to_string(peak)+" KM/H":"—",727,sun);
 stat("最快单圈",pb?timer(pb):"—",996,cloud);
 stat("该圈平均时速",pb?fmt(avg,1)+" KM/H":"—",1266,mint);
 box(718,604,801,1,edge);
 say(to_string(t.takeoff.size())+" 处飞跃",1516,271,19,sun,text,1);
 say("落差 "+to_string(int(t.top-*min_element(t.height.begin(),t.height.end())+.5f))+" M",1516,308,17,quiet,text,1);
 routeArt(cursorTrack,757,346,687,185);
 float low=*min_element(t.height.begin(),t.height.end()),range=max(t.top-low,1.f);int n=int(t.height.size());
 for(int i=0;i<300;i++){float v=(t.height[i*n/300]-low)/range;box(722+i*2.65f,588-37*v,2.72f,37*v+1,tint,.45f+.51f*v);}
 footer(fromBook?"查看本图纪录":"确认赛道","左右    切换地区          上下    选择赛道          橙点    起点          金点    起跳");
}
void legacyButton104(bool old){
 if(Legacy34::rows.empty())return;
 box(806,53,294,66,over(806,53,294,66)?edge:night,1,9);
 key("V",828,70,42,31);say(old?"返回分档":"旧版纪录",890,74,21,mint);
}
void archive104(){
 namespace L=Legacy34;
 pageTop("旧版纪录","");legacyButton104(true);
 int n=int(L::rows.size()),first=L::first();
 say("未标注极速档位，单独保留。回放不会改写当前成绩。",95,158,20,quiet);
 say(to_string(L::playable)+" 条影车",1496,158,20,mint,text,1);
 say("赛道",95,214,19,quiet);say("车辆",474,214,19,quiet);say("赛制",908,214,19,quiet);
 say("个人纪录",1216,214,19,quiet,text,1);say("影车用时",1484,214,19,quiet,text,1);
 for(int i=first;i<min(n,first+7);i++){
  const auto& r=L::rows[i];int y=249+66*(i-first);
  bool sel=i==L::selected;
  int color=sel?dark:cloud;
  if(sel||over(76,y,1440,62))box(76,y,1440,62,sel?cloud:edge,sel?1:.49f,7);
  say(string(map33(r.track).place)+(r.ground?"  ·  旧地面版":""),95,y+18,22,color,text,0,1,0,350);
  say(r.model>=0?carName[r.model]:"—",474,y+18,22,color,text,0,1,0,416);
  say(r.kind>=0?eventName[r.kind]:"赛道最快",908,y+19,20,color);
  say(r.score>0?r.kind==3?to_string(int(r.score)):timer(r.score):"—",1216,y+18,22,color,number,1);
  say(r.seconds>0?timer(r.seconds):"—",1484,y+18,22,sel?dark:mint,number,1);
 }
 stepArrow(106,737,-1,16,mint);stepArrow(270,737,1,16,mint);
 say(to_string(1+first/7)+" / "+to_string((n+6)/7),188,726,19,cloud,number,.5f);
 footer("播放影车","上下    选择纪录          PgUp / PgDn    翻页          V    返回分档",L::rows[L::selected].seconds>0);
}
void recordMenu(){
 if(Legacy34::opened){archive104();return;}
 pageTop("个人纪录","");legacyButton104(false);int first=historyFirst33();
 box(1126,53,386,66,over(1118,48,415,84)?edge:night,1,9);
 key(Bind31::padLast?"X":"T",1152,70,42,31);say("换图",1210,74,21);
 say(map33(routeId).place,1485,73,22,mint,text,1);
 say("车辆",94,207,21,quiet);
 stepArrow(239,218,-1,16,mint);stepArrow(378,218,1,16,mint);
 say(to_string(1+first/6)+" / "+to_string((models+5)/6),306,207,19,cloud,number,.5f);
 for(int j=0;j<4;j++)say(eventName[category[j]],566+j*273,205,22,j==historyColumn?mint:quiet,text,.5f);
 for(int i=first;i<min(models,first+6);i++){
  int y=277+73*(i-first);box(76,y+70,1441,1,edge,.55f);
  say(carName[i],98,y+20,25,i==historyRow?cloud:quiet,text,0,1,0,325);
  for(int j=0;j<4;j++){
   auto &f=book[i];float v=f.pb[j];
   bool sel=i==historyRow&&j==historyColumn;
   int x=440+273*j;
   if(sel||over(x,y,265,69))box(x,y,256,66,sel?cloud:edge,sel?1:.49f,7);
   say(v>0?j==2?to_string(int(v)):timer(v):"—",x+129,y+21,23,sel?dark:cloud,number,.5);
   if(f.trace[j]>0)disk(x+229,y+33,4,sel?0x068470:mint);
  }
 }
 say("当前档位    "+modeCap()+"        青点代表可以播放的个人影车",93,732,18,quiet);
 if(Storage31::active){
  auto drive=Storage31::base.root_name().u8string();
  bool ok=!saveIssue&&!Storage31::readOnly();
  say(ok?"存档可写"+(drive.size()==2?"    /    "+drive.substr(0,1)+" 盘":string{}):"保存异常，请查看首页提示",
      1495,732,18,ok?mint:sun,text,1);
 }
 footer("播放影车","上下    选车          左右    切换赛制          PgUp / PgDn    翻页",book[historyRow].trace[historyColumn]>0);
}
void conditionsMenu(){
 vignette();pageTop("赛场环境","CONDITIONS");
 const char* tags[]={"时段","天气","季节","校园"};
 const char* values[]={hours[clockSlot],skies[skyType],seasons[season],redCampus?"红墙新貌":"白墙旧貌"};
 box(64,210,579,522,dark,.9f,10);
 for(int i=0;i<4;i++){
  bool sel=i==climateRow;float y=238+i*86;int k=sel?dark:cloud;
  if(sel||over(77,y,526,78))box(95,y,495,76,sel?cloud:edge,sel?1:.35,7);
  say(tags[i],132,y+26,22,k);stepArrow(263,y+39,-1,16,k);say(values[i],406,y+24,25,k,text,.5);stepArrow(548,y+39,1,16,k);
 }
 say(skyNote[skyType],120,594,19,paper,text,0,1,0,466);
 say(map33(routeId).place,121,642,21,mint);
 say(onStage33()||fieldMap()?"墙色会在下次进入校园时生效。":course==26?"科技文化艺术节固定夜景。":"U    快速切换校园年代",121,686,17,quiet);
 footer("应用设置","上下    选择          左右    调整          返回    撤销更改");
}
