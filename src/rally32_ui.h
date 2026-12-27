// 发行候选版的选段、路书、计时与完赛界面。安全区 1600×900，标题与数字共用 OFL 字形。
namespace Rally {
namespace Board32{
namespace I=Ink31;
constexpr int dark=0x08121c,paper=0xf1f4f6,muted=0xa9b8c4,warm=0xffbd57,red=0xff643e,mint=0x5ee1bf;
constexpr const char* stage[]={"雾河牧场","风轮垭口","夕照长坡","千岭纵贯"};
constexpr const char* place[]={"MEADOW","WIND PASS","AFTERGLOW","DIVIDE"};
constexpr const char* pages[]={"三段联赛","雾河牧场","风轮垭口","夕照长坡","千岭纵贯","一车到底"};
constexpr const char* strip[]={"CUP   /   12.30 KM","SS 01   /   4.00 KM","SS 02   /   4.00 KM","SS 03   /   4.30 KM","SS 04   /   26.86 KM","ENDURANCE"};
constexpr const char* cuts[]={"红砂峡","冰湖上坡","分水岭","碎石垭口","北坡回转","峡谷出口","水库弯道","金岸长坡"};
constexpr const char* detail[]={"牧场雨后，泥沟与木桥接连出现。","越过碎石带，连续发卡弯考验耐心。","逆光下坡，飞坡落点之后就是弯。","八段临崖山路，越过山口再沿湖冲刺。"};
constexpr const char* task[]={"三处泥沟保持 45 KM/H","通过 3 个回头弯，保持 19 KM/H","两次离地超过 0.28 米","干净通过全部 8 段临崖路"};
constexpr const char* objective[]={"泥沟","回头弯","飞坡","临崖"};
constexpr const char* medals[]={"未完赛","铜牌","银牌","金牌"};
constexpr const char* rank[]={"","第一名","第二名","第三名"};
constexpr int medColors[]={muted,0xdf8955,0xc1d3e0,warm};
int tone(){constexpr int cols[]={0x5ce8be,0x84c9ff,0xff9660,0xffc459};return cols[ss];}
string time32(float v,bool zero=false){
 if(!isfinite(v)||v<0||(!v&&!zero))return "--:--.--";
 int n=int(min(1.e7f,v)*100+.5f);return I::two(n/6000)+":"+I::two(n/100%60)+"."+I::two(n%100);
}
string diff32(float v){if(abs(v)<.005f)v=0;return (v>0?"+":"")+I::fmt(v);}
string mode32(){return speedLimit?"有上限":"无上限";}
string medal32(int n){return medals[clamp(n,0,3)];}
bool pad32(){return pad.live&&Bind31::padLast;}
bool advance(){return series&&ss<2&&stampValid32&&validMode29&&speedLimit==carryLimit32;}
int goldTint(int m){return medColors[clamp(m,0,3)];}
void txt(const string& s,float x,float y,float h,int c=paper,float width=0,float anchor=0,int face=I::text){
 I::say(s,x,y,h,c,face,anchor,1,0,width);
}
void value(const string& v,float x,float y,float h,int c=paper,float anchor=1,float w=0){
 txt(v,x,y,h,c,w,anchor,I::number);
}
void line(float x,float y,float w){I::box(x,y,w,1,paper,.17f);}
void button(int x,int y,int w,int h,string caption,bool primary=false){
 bool over=I::over(x,y,w,h);
 int c=primary?(over?0xffda92:warm):(over?0x384f62:0x182633);
 I::box(x,y,w,h,c,.98f);
 txt(caption,x+w*.5f,y+h*.305f,h*.348f,primary?dark:paper,w-24,.5f,I::bold);
}
void backplate(){
 I::grad(800-I::rangeX,450-I::rangeY,I::rangeX+170,2*I::rangeY,dark,.99f,0);
 I::grad(800-I::rangeX,450-I::rangeY,I::rangeX*2,320,dark,.86f,0,true);
 I::grad(800-I::rangeX,564,I::rangeX*2,I::rangeY-114,dark,0,.99f,true);
}
void route32(int x,int y,int w,int h){
 float l=0,b=-1,t=1,r=0;
 for(int i=0;i<=length;i+=13){auto p=sample(i).p;l=min(l,p.x);r=max(r,p.x);t=max(t,p.y);b=min(b,p.y);}
 float z=min(w/max(1.f,r-l),h/max(1.f,t-b));
 auto point=[&](float s){
  auto p=sample(s).p;return V{x+w*.5f+(p.x-(l+r)*.5f)*z,y+h*.5f-(p.y-(b+t)*.5f)*z,0};
 };
 for(int i=0;i<=8;++i)I::box(x+i*w/8.f,y,1,h,paper,.055f);
 for(int i=0;i<=3;++i)I::box(x,y+i*h/3.f,w,1,paper,.055f);
 float stride=max(5.f,(length*.0018f));
 V last=point(0);
 for(float s=stride;s<length+stride;s+=stride){
  V p=point(min(s,float(length)));
  bool part=!practice()||(s>=start27()&&s<=goal27());
  I::seg(last.x,last.y,p.x,p.y,part?3.3f:2.3f,part?tone():muted,part?1:.53f);last=p;
 }
 for(int j=0;j<5;j++){
  auto p=point(start27()+(goal27()-start27())*j*.25f);
  I::disk(p.x,p.y,j%4?3.4f:6.4f,j<4?paper:warm);
  if(j%4==0)I::disk(p.x,p.y,2.6f,dark);
 }
}
void topLine(){
 I::brand(66,50,23);I::box(361,49,1,26,muted,.5f);
 txt("高原拉力",384,50,21,paper);txt(spec102().name,499,52,17,tone(),0,0,I::bold);
 I::box(1191,44,339,39,dark,.78f);
 txt("极速   "+mode32(),1210,53,17,warm);
 txt("拉力印记",1352,53,17,muted);value(to_string(boardMode29==int(speedLimit)?passport32.points():0)+" / 17",1515,50,21);
}
void passport(){
 auto& m=passport32.stage[ss];
 I::box(1140,132,391,208,dark,.89f);
 I::box(1140,132,5,45,tone());
 txt(iron32()?"ENDURANCE   /   耐力挑战":series?"OVERALL   /   联赛":"MISSION   /   路段目标",1167,148,18,tone(),302,0,I::bold);
 if(series){
  txt(iron32()?"一副轮胎，三段山路":"三段累计时间决定名次",1167,190,26,paper,332);
  txt(iron32()?"车损和剩余氮气带入下一段。":"冲线后可重跑当前赛段。",1167,237,19,muted);
  txt(iron32()?"重跑从第一段开始。":"每段单独记录最佳用时和影车。",1167,269,19,muted);
  txt(iron32()?"独立总榜，全程完赛获印记。":"含罚时，平局先比第一段。",1167,301,17,warm);
 }else if(practice()){
  txt(cuts[practice27],1167,193,34,paper);
  txt("在入口前 45 米起步",1167,243,20,muted);
  txt("自由练习，不计成绩与印记。",1167,289,18,warm);
 }else{
  txt(task[ss],1167,192,23,paper,337);
  txt("目标路段内不压路肩，避免重撞。",1167,237,18,muted);
  line(1167,272,334);txt(m.task?"已获印记":"尚未达成",1167,293,17,m.task?mint:muted);
  txt("用时奖牌   "+medal32(m.medal),1502,290,20,goldTint(m.medal),196,1);
 }
 if(ss==3){
  I::box(1140,355,391,299,dark,.90f);
  txt("临崖练习",1166,376,20);txt(pad32()?"上下  选段":"1 - 8  选段",1505,379,16,muted,180,1);
  for(int i=0;i<8;i++){
   int x=1155+i%2*184,y=415+i/2*46;
   bool on=i==practice27;
   I::box(x,y,177,40,on?tone():paper,on?1:I::over(x,y,177,40)?.19f:.069f);
   value(to_string(i+1),x+12,y+8,18,on?dark:tone(),0);
   txt(cuts[i],x+46,y+9,18,on?dark:paper);
  }
  button(1155,600,361,40,"0    全程挑战",!practice());
 }else if(!series){
  I::box(1140,355,391,111,dark,.85f);
  txt("金牌   零罚时",1167,374,18,warm);value(time32(gold32[ss]),1505,369,25,warm);
  txt("银牌   含罚时",1167,419,18,muted);value(time32(silver32[ss]),1505,413,25,paper);
 }
}
void guide(){
 I::wash(dark,.83f);I::box(224,104,1152,694,0x101d29,.98f);
 I::box(224,104,1152,5,tone());
 txt("第一次跑拉力",272,144,45,paper);txt("FIELD GUIDE    /    01",1326,162,19,tone(),240,1,I::bold);
 line(272,224,1058);
 const char* names[]={"读路书","守住路线","带速出弯","一车到底"};
 const char* first[]={"左 1 为急弯，右 6 为缓弯。","在两条旗杆之间通过计时点。","直线制动，再短按手刹转向。","在三个赛段之间保留车损和氮气。"};
 const char* second[]={"收油后再制动，红色提示时及时重刹。","漏门加罚 3 秒。长时间压路肩另计罚时。","漂移、里程和飞坡落地都能补充氮气。","翻车后没有自动救援，重跑从首段开始。"};
 for(int j=0;j<4;j++){
  int y=252+j*101;
  txt("0"+to_string(j+1),274,y,19,tone(),0,0,I::number);
  txt(names[j],316,y-2,21,paper,171);
  txt(first[j],455,y,19,paper,441);txt(second[j],455,y+35,17,muted,441);
 }
 I::box(931,248,1,375,paper,.13f);
 auto key=[&](int i){return Bind31::caption(Bind31::cfg.map[i]);};
 const string keys32[]={key(0),key(1),key(2)+" / "+key(3),key(4),key(5),key(7),key(6),"ESC"};
 const string padKeys32[]={"RT","LT","左摇杆","X","RB","Y","LB","START"};
 const char* actions[]={"加速","刹车，停稳后按住倒车","转向","手刹","氮气","切换视角","回望","暂停"};
 for(int j=0;j<8;j++){
  int y=255+j*47;
  I::box(974,y,100,32,paper,.12f);
  txt(pad32()?padKeys32[j]:keys32[j],1024,y+6,17,tone(),88,.5);
  txt(actions[j],1095,y+6,17,paper,234);
 }
 line(272,662,1058);
 txt("湿泥建议选开放胎。长赛段可从八个临崖入口练习。",274,717,18,muted,616);
 button(1040,696,286,61,pad32()?"A   返回选段":"ENTER   返回选段",true);
}
void rallyGarage102(){
 const auto& s=garage102[preview102];
 constexpr const char* maker[]={"南湖车队","大众","三菱","斯巴鲁","奥迪","蓝旗亚"};
 constexpr const char* className[]={"17   /   HIGHLAND","R5   /   POLO","1999   /   GROUP A","1997   /   WRC","1985   /   GROUP B","1992   /   GROUP A"};
 constexpr const char* handling[]={"宽体四驱，稳住车尾再开氮气。","车身短小，适合连续发卡弯。","重刹入弯，过弯心后尽早给油。","换向灵敏，松油门就能收紧线路。","短轴五缸，直道爆发强，出弯要早回正。","短尾四驱，适合贴弯心快速收线。"};
 constexpr int accent[]={0xff9141,0xb2dcff,0xff5745,0xf1d544,0xfacd21,0x6fc3ff};
 I::box(800-I::rangeX,450-I::rangeY,2*I::rangeX,I::rangeY-267,dark,.86f);
 I::box(67,51,6,85,accent[preview102]);
 txt(string("RALLY   /   ")+maker[preview102]+"     "+className[preview102],93,48,18,mint,560,0,I::bold);
 txt(s.name,89,83,48,paper,685,0,I::bold);
 txt(string("AWD     /     ")+s.engine+"     /     "+to_string(lroundf((s.front+s.rear)*1000))+" MM",1527,51,21,paper,496,1,I::number);
 txt(handling[preview102],1527,94,22,muted,668,1);
 I::box(800-I::rangeX,684,2*I::rangeX,I::rangeY-234,dark,.935f);
 for(int i=0;i<int(size(garage102));i++){
  int x=68+i*245;bool active=i==preview102;
  I::box(x,707,237,83,active?paper:0x20303e,active?1.f:I::over(x,707,237,83)?.98f:.73f);
  I::box(x,707,237,4,accent[i],active?1:.46f);
  txt(string("0")+to_string(i+1)+"    /    "+maker[i],x+17,721,15,active?0x304354:muted);
  txt(garage102[i].name,x+15,748,21,active?dark:paper,209,0,I::bold);
  if(i==machine102)txt("在用",x+219,722,15,active?0x146451:mint,56,1);
 }
 txt(pad32()?"左右    选车         上下    换镜头         B    返回":"左右或 1 - 6    选车         上下    换镜头         ESC    返回",68,827,19,muted,839);
 button(1032,810,214,53,view102==0?"车头视角":view102==1?"车侧视角":"车尾视角");
 button(1260,810,271,53,pad32()?"A    选用赛车":"ENTER    选用赛车",true);
}
void card(){
 backplate();topLine();
 I::box(67,137,7,24,tone());txt(practice()?"PRACTICE":series?strip[slot]:"SS 0"+to_string(ss+1)+"    /    "+place[ss],91,137,21,tone(),420,0,I::bold);
 txt(pages[slot],62,184,67,paper,520,0,I::bold);
 txt(series?"雾河牧场   /   风轮垭口   /   夕照长坡":detail[ss],68,277,21,paper,496);
 I::box(67,332,435,212,dark,.77f);route32(94,360,381,93);
 txt(series?"首段":"距离",93,486,17,muted);
 value(I::fmt((goal27()-start27())*.001)+" KM",145,481,22,paper,0,127);
 txt("弯道",298,486,17,muted);int bends=0;
 for(auto& b:book)if(b.sign&&b.at>=start27()&&b.at<goal27())bends++;
 value(to_string(bends),474,480,25,tone());
 txt(practice()?"练习":"最佳用时",70,566,18,muted);
 value(practice()?"--:--.--":time32(iron32()?passport32.ironBest:series?bestTour:best[ss]),330,558,31,paper);
 if(!series&&!practice())value(passport32.stage[ss].maximum>0?to_string(int(passport32.stage[ss].maximum+.5f))+" KM/H":"-- KM/H",501,565,22,tone());
 I::box(67,610,435,43,dark,.78f);
 txt(spec102().name,84,621,19,warm,184);
 txt(string("AWD   /   ")+spec102().engine,274,623,15,paper,104);
 txt(pad32()?"LS   换车":"I   换车",478,621,18,I::over(67,610,435,43)?paper:warm,101,1);
 I::box(67,651,435,2,tone(),.76f);
 I::box(67,657,435,32,I::over(67,657,435,32)?0x344858:0x152331,.96f);
 txt(pad32()?"VIEW    拉力车库":"F2    拉力车库",84,664,16,paper,221,0,I::bold);
 for(int j=0;j<int(size(garage102));j++)I::box(342+j*24,671,16,4,j==machine102?tone():muted,j==machine102?1:.42f);
 int n=passport32.opened();
 string paintCaption=string(n==1?"":pad32()?"RS   ":"R   ")+"车漆   "+(machine102>=2&&!passport32.finishPaint?"经典涂装":finishName32[passport32.finishPaint]);
 if(n<4)paintCaption+="       还差 "+to_string(finishAt32[n]-passport32.points())+" 枚解锁"+finishName32[n];
 else paintCaption+="       已全部解锁";
 if(n>1)button(604,610,403,43,paintCaption);
 else{
  I::box(604,610,403,43,dark,.79f);
  txt(paintCaption,806,622,17,paper,374,.5);
 }
 passport();
 I::box(800-I::rangeX,675,I::rangeX*2,I::rangeY-225,dark,.92f);
 for(int j=0;j<6;j++){
  int x=67+198*j;bool sel=j==slot,over=I::over(x,697,191,81);
  I::box(x,697,191,81,sel?0x344858:0x172532,over?1:.83f);
  I::box(x,697,191,sel?4:1,sel?tone():muted,sel?1:.37f);
  txt(strip[j],x+14,712,14,sel?tone():muted,167,0,I::number);
  txt(pages[j],x+14,739,22,sel?paper:0xced6db);
 }
 button(1260,697,271,81,pad32()?"A   发车":"ENTER   发车",true);
 string keyT=pad32()?"X":"T",keyN=pad32()?"RB":"N",keyG=pad32()?"LB":"G";
 txt(keyT+(tyre?"   开放胎 / 湿泥":"   紧密胎 / 硬地"),69,811,19,tyre?mint:paper,218);
 txt(keyN+(allNitro?"   全喷":"   分次"),300,811,19,paper,148);
 if(!iron32()&&!practice())txt(keyG+(showGhost?"   影车开":"   影车关"),467,811,19,showGhost?mint:muted);
 txt(pad32()?"左右  选赛段      B  返回":"左右  选赛段      ESC  返回",1530,811,19,paper,385,1);
 txt("每段奖牌最多 3 枚，另有 4 个路段目标和 1 个耐力目标。",70,850,15,muted,496);
 txt("拉力印记独立于巡回赛星数。4 / 10 / 17 枚解锁车漆，动力不变。",628,850,15,muted,562);
 txt("路书数字越小，弯越急。",1530,850,15,muted,324,1);
 button(739,799,222,47,pad32()?"Y    驾驶指南":"TAB    驾驶指南",Bind31::cfg.tips&&passport32.points()==0);
 if(tutorial32)guide();
}
string note(Pace b){
 if(b.sign)return string(b.sign<0?"左":"右")+(b.level?to_string(b.level):"发卡");
 switch(b.level){case 14:return "飞坡";case 15:return "窄桥";case 16:return "涉水";case 17:return "终点";case 20:return "乱石";}
 return "直行";
}
void pace(){
 auto it=lower_bound(book.begin(),book.end(),a.s,[](const Pace& b,float s){return b.at+max(3,b.len*4/5)<s;});
 if(it==book.end()||(practice()&&it->at>=goal27()))return;
 auto& b=*it;float d=max(0.f,b.at-a.s);
 int c=b.sign?(b.level<2?red:b.level<4?warm:mint):warm;
 I::box(611,48,279,74,dark,.91f,7);
 I::box(611,48,5,74,c,1,7);
 if(b.sign)I::stepArrow(646,84,b.sign,24,c);
 else I::disk(646,85,6,c);
 txt(note(b),667,67,29,c,110);
 if(d>.3f)value(to_string(int(d+.5f))+" M",870,70,23,paper,1,87);
 else txt("当前",867,76,17,muted,68,1);
 I::box(611,120,279*sat(1-d/270),4,c);
 if(++it!=book.end()&&it->at-a.s<365&&it->at<=goal27()){
  I::box(906,60,157,48,dark,.77f,5);txt("接",925,75,16,muted);
  txt(note(*it),963,70,22,paper,92);
 }
 float safe=b.sign?sqrtf(6.23f*b.radius):b.level==15?31.f:b.level==16?28.f:68.f;
 float braking=max(0.f,(a.v*a.v-safe*safe)/13.1f)+max(0.f,a.v-safe)*.49f;
 if(a.v>safe+1&&d<braking+18){
  bool hot=d<braking;
  I::box(675,139,215,39,hot?0xd84824:dark,.91f,6);
  txt(hot?"重刹":"收油",694,147,20,hot?paper:warm);
  value(to_string(int(safe*3.6f))+" KM/H",866,147,20);
 }
}
void objective32(){
 auto& r=challenge32;
 if(practice()||iron32()||(!r.activeGate&&r.awardAge<=0))return;
 int c=r.activeGate?(r.bad?red:warm):r.welldone?mint:red;
 I::box(59,240,343,50,dark,.84f);
 I::box(59,240,5,50,c);
 string hint=string(objective[ss])+"  "+to_string(r.marker)+"   ";
 if(r.activeGate)hint+=r.bad?"已压线":ss==0?"保持 45":ss==1?"保持 19":ss==2?"飞跃":"保持在线内";
 else hint+=r.welldone?"通过":"未达成";
 txt(hint,78,254,19,c,224);
 value(to_string(min(r.count,awardGoal32[ss]))+" / "+to_string(awardGoal32[ss]),384,252,21);
}
void running(){
 I::grad(800-I::rangeX,450-I::rangeY,I::rangeX*2,I::rangeY-208,dark,.91f,0,true);
 I::grad(800-I::rangeX,651,I::rangeX*2,I::rangeY-201,dark,0,.93f,true);
 float progress=sat((a.s-start27())/(goal27()-start27()));
 txt("SS 0"+to_string(ss+1),60,50,24,tone(),0,0,I::bold);
 txt(practice()?cuts[practice27]:stage[ss],160,48,24,paper,242);
 I::box(60,98,347,5,muted,.425f);I::box(60,98,347*progress,5,tone());
 if(!practice())for(int k=1;k<4;k++)I::box(60+347*k*.25f,94,2,13,paper);
 value(I::fmt(max(0.f,goal27()-a.s)/1000)+" KM",60,119,22,paper,0);
 auto c=shelf27(a.s);
 string terrain=c.w>.01f?(c.side==1?"右侧临崖":"左侧临崖"):a.height>.17f?"腾空":
                bridge(a.s)>.1f?"木桥":ford(a.s)>.1f?"涉水":mud32(a.s,a.x)>.31f?"湿泥":
                loose32(a.s)>.25f?"浮石":"砂石";
 txt(terrain,406,122,19,warm,177,1);
 value(time32(elapsed+penalty,true),1540,51,42);
 txt(!validMode29?"混用限速档，成绩无效":practice()?"分段练习":iron32()?"一车到底":series?"三段联赛":mode32(),1536,117,18,validMode29?paper:red,284,1);
 if(penalty>0)value("+"+I::fmt(penalty),1537,147,19,red);
 if(splitAge>.01f&&split>0&&validMode29){
  bool missed=(challenge32.missed&(1<<(split-1)))!=0;
  I::box(1235,187,304,missed?127:87,dark,.86f);
  if(missed)txt("漏过计时门    +3.00 秒",1253,280,18,red,265);
  txt("计时点  "+to_string(split),1253,201,18,tone());value(time32(passed[split-1]),1519,196,22);
  txt(series||best[ss]<=0?"对领跑车":"对个人最佳",1254,240,17,muted);
  value(diff32(gap),1519,232,26,gap>0?red:mint);
 }
 if(!practice()&&!iron32()&&!wreck28.active){
  string status,diff,bestTime;int toneGap=mint;
  if(ghost.empty()){
   status=!validMode29?"已换极速档，下场重新记录":best[ss]>0?"仅有成绩，需刷新本车纪录":"驾驶本车跑完本段即可生成";
  }else if(showGhost){
   bestTime=time32(best[ss]);
   if(elapsed+penalty>=ghost.back().time)status="影车已冲线";
   else if(scene==Count)status="本车赛段最佳";
   else{
    Trace g=ghostPose32();status=Ghost32::range(g.s-a.s,g.x-a.x);
    auto it=lower_bound(firstPass32.begin(),firstPass32.end(),a.s,[](const Trace& t,float s){return t.s<s;});
    if(a.s>25&&it!=firstPass32.begin()&&it!=firstPass32.end()){
     const auto& l=it[-1];const auto& r=*it;
     float delta=elapsed+penalty-mix(l.time,r.time,sat((a.s-l.s)/max(.001f,r.s-l.s)));
     diff=diff32(delta)+" S";toneGap=delta>0?red:mint;
    }
   }
  }
  Ghost32::card(60,157,347,showGhost,spec102().name,bestTime,status,diff,toneGap);
 }
 if(scene==Live&&!wreck28.active){
  if(challenge32.reversing){
   I::box(683,58,234,52,dark,.89f);
   txt("倒车挡",800,72,22,warm,215,.5f);
  }else if(a.v<.78f&&elapsed>4.f&&Bind31::cfg.tips){
   txt(pad32()?"停车后按住 LT 倒车":"停车后按住 "+Bind31::caption(Bind31::cfg.map[1])+" 倒车",800,72,20,warm,410,.5f);
  }else pace();
  objective32();
 }
 if(scene==Live&&!practice()&&!wreck28.active&&!challenge32.reversing&&split<3){
  float gate=length*(split+1)/4.f-a.s;
  if(gate>0&&gate<118){
   I::box(61,302,280,45,dark,.84f);
   txt("穿过计时门  "+to_string(split+1),77,315,17,tone());
   value(to_string(int(gate+.5f))+" M",323,312,19);
  }
 }
 if(offSec>.23f&&!wreck28.active){
  bool fine=challenge32.offBudget>.58f;
  I::box(649,676,302,44,dark,.93f,5);
  txt(fine?"路肩罚时，尽快回线":"路肩，减速回线",800,686,20,fine?red:warm,268,.5f);
 }
 auto& bottles=bottles28;float burst=sat(a.burst*.2f);
 int boostTint=bottles.links==5?warm:bottles.links?0x82eeff:mint;
 if(burst>.02f){
  float glare=Bind31::motion()*burst*(.12f+.13f*a.blast);
  for(int side:{0,1})I::grad(side?1454:0,0,146,900,boostTint,side?0:glare,side?glare:0);
 }
 I::box(58,725,343,117,dark,.76f,7);
 txt("氮气",80,741,18,paper);value(to_string(bottles.count())+" / 5",144,737,22,boostTint,0);
 string mode=pad32()?"RB":Bind31::caption(Bind31::cfg.map[5]);
 txt(bottles.links==5?"五重爆发":bottles.links?"喷射中":bottles.credit>0?"漂移回充":mode+(allNitro?"  全喷":"  分次"),379,740,18,boostTint,158,1);
 for(int j=0;j<5;j++){
  int x=80+60*j;I::box(x,777,54,12,paper,.19f,3);
  I::box(x,777,54*sat(bottles.stock-j),12,bottles.stock-j>=1?boostTint:0x469cc1,1,3);
  if(j<bottles.links)I::box(x,793,54*sat(bottles.active[j]/bottles.life),3,boostTint);
 }
 txt("车况",78,807,16,muted);I::box(132,816,174,5,paper,.22f);
 I::box(132,816,174*(1-damage),5,damage>.4f?red:mint);value(to_string(int((1-damage)*100+.5f))+"%",379,805,17);
 I::box(1236,723,300,120,dark,.57f,8);
 txt(to_string(int(kmh()+.5f)),1425,728,78,paper,188,1,I::fast);
 I::box(1458,738,51,40,tone(),1,5);value(challenge32.reversing?"R":to_string(gear),1485,742,27,dark,.5f);
 txt("KM/H",1511,789,18,paper,83,1,I::bold);
 for(int i=0;i<21;i++)I::box(1253+12.2f*i,821,9.8,6,i<17?paper:red,a.rpm>i*359?1:.22f,1);
 if(wreck28.active){
  I::box(551,699,497,130,dark,.92f,5);
  txt(wreck28.rest||wreck28.wetAt>0?"本段退赛":"失控",800,718,32,red,426,.5f);
  string retry=pad32()?"按下右摇杆":Bind31::caption(Bind31::cfg.map[9]);
  txt(retry+(iron32()?"   重跑三段":"   重新发车")+(pad32()?"    /    START   暂停":"    /    ESC   暂停"),800,778,19,paper,408,.5f);
 }
}
void pause(){
 I::wash(dark,.73f);
 I::box(548,182,504,542,dark,.94f);I::box(548,182,504,4,tone());
 txt("暂停",800,224,45,paper,398,.5f);
 txt(!validMode29?"已混用极速档，重跑后可计成绩":iron32()?"重跑将从第一段开始":"计时与氮气已暂停",800,305,19,validMode29?muted:red,440,.5f);
 button(594,366,412,60,pad32()?"A   继续比赛":"ESC   继续比赛",true);
 button(594,441,412,60,string(pad32()?"按下右摇杆":"R")+(iron32()?"   重跑三段":"   重新发车"));
 button(594,516,412,60,pad32()?"RB   游戏设置":"O   游戏设置");
 button(594,591,412,60,pad32()?"B   返回选段":"I   返回选段");
}
void results(){
 backplate();topLine();
 bool invalid=!challenge32.score&&!practice();
 bool finish=series&&ss==2;
 int hl=invalid?red:goldTint(challenge32.medal);
 string heading=invalid?"成绩无效":practice()?"练习完成":finish?(iron32()?"耐力完赛":"联赛完赛"):"赛段完成";
 txt(heading,64,144,60,paper,522,0,I::bold);
 txt("SS 0"+to_string(ss+1)+"    /    "+(practice()?cuts[practice27]:stage[ss]),69,238,21,tone(),424);
 value(time32(elapsed+penalty),63,284,74,paper,0,494);
 txt(newRecord?"个人新纪录":invalid?"混用极速档，本次不计入排行榜":practice()?"自由练习，不改写纪录":iron32()?"一车到底":medal32(challenge32.medal),
     68,384,23,newRecord?mint:hl,449);
 I::box(66,444,473,240,dark,.75f);
 for(int i=0;i<5;i++){
  int y=464+i*43;
  const string labels[]={"原始用时","罚时","最高时速","平均时速","最大离地"};
  const string values[]={time32(elapsed),"+"+I::fmt(penalty),to_string(int(peak+.5f))+" KM/H",
     I::fmt((goal27()-start27())*3.6f/max(.01f,elapsed),1)+" KM/H",I::fmt(topAir)+" M"};
  txt(labels[i],88,y,19,muted);value(values[i],515,y-4,23,i==1&&penalty>0?red:paper);
 }
 if(challenge32.missed){
  int gates=0;for(int j=0;j<4;j++)gates+=(challenge32.missed>>j)&1;
  txt("含漏门罚时   "+to_string(gates*3)+" 秒",69,702,18,red,452);
 }
 if(!practice()&&!invalid){
  I::box(1110,137,424,412,dark,.90f);
  txt(series?(iron32()?"耐力总榜":"联赛总榜"):"分段用时",1137,165,24,paper);
  txt(series?"累计用时":"较历史最佳",1508,170,17,tone(),146,1);
  line(1138,212,369);
  if(series){
   float cumulative=0;
   for(int j=0;j<3;j++){
    int y=238+j*55;cumulative+=times[j];
    txt(stage[j],1138,y,20,j==ss?tone():muted);
    value(j<=ss?time32(cumulative):"--:--.--",1508,y-5,25);
   }
   line(1138,401,369);
   txt(finish?rank[place32()]:"暂列 "+to_string(place32())+" / 3",1139,421,23,warm);
   value(time32(tour),1508,415,33,warm);
   txt("领跑目标",1138,486,18,muted);value(time32(target32(3)),1508,480,24);
  }else{
   for(int j=0;j<4;j++){
    float s=challenge32.sectionTime[j],pb=challenge32.oldSector[j],g=s-pb;
    int y=236+j*49;
    txt("S"+I::two(j+1),1138,y,18,muted);value(time32(s),1362,y-4,23);
    value(pb?diff32(g):"--",1507,y-4,22,pb?(g>0?red:mint):muted);
   }
   line(1138,435,369);
   txt("历史最佳",1138,459,18,muted);value(time32(best[ss]),1508,451,25,warm);
   txt(challenge32.task?"路段目标已达成":"路段目标",1138,504,18,challenge32.task?mint:muted);
   value(to_string(min(challenge32.count,awardGoal32[ss]))+" / "+to_string(awardGoal32[ss]),1508,495,24);
  }
 }else if(practice()){
  I::box(1114,135,416,180,dark,.9f);txt(cuts[practice27],1140,162,32,paper);
  txt("同一路段继续打磨线路。",1141,226,21,tone());
  txt("返回选段后可切回全程挑战。",1141,269,17,muted);
 }
 if(challenge32.unlocked){
  I::box(1110,648,424,64,dark,.93f);
  txt("解锁新车漆     "+string(finishName32[challenge32.unlocked]),1138,669,21,mint,355);
 }
 if(iron32()&&!invalid){
  I::box(1110,560,424,78,dark,.90f);
  txt(finish?"耐力最佳":"下一段车况",1138,587,19,muted);
  value(finish?time32(passport32.ironBest):to_string(int((1-carryDamage32)*100+.5f))+"%     NOS "+I::fmt(carryStock32,1),1508,582,23,tone());
 }
 I::box(800-I::rangeX,742,2*I::rangeX,I::rangeY-292,dark,.91f);
 button(68,783,282,64,string(pad32()?"A":"ENTER")+(advance()?"  下一段":"  返回选段"),true);
 button(365,783,231,64,pad32()?"X   精彩回放":"F   精彩回放");
 button(611,783,232,64,string(pad32()?"按下右摇杆":"R")+(iron32()?"   重跑三段":"   重跑本段"));
 txt(pad32()?"B    返回选段":"ESC    返回选段       Q    回首页",1529,803,19,paper,442,1);
}
void draw(){
 if(scene==Card){if(preview102>=0)rallyGarage102();else card();return;}
 if(scene==Results){results();return;}
 if(scene==Replay||scene==Cross||(scene==Count&&cin<3.15f)){
  I::box(800-I::rangeX,450-I::rangeY,2*I::rangeX,I::rangeY-369,0);
  I::box(800-I::rangeX,819,2*I::rangeX,I::rangeY-369,0);
  if(scene==Replay){
   txt("精彩回放     /     "+string(stage[ss]),65,28,20,paper);
   txt(pad32()?"A    返回":"ENTER    返回",1530,848,19,paper,250,1);
   for(int k=0;k<3;k++){I::box(68+126*k,852,120,4,paper,.33f);I::box(68+126*k,852,120*sat(cin/5-k),4,tone());}
  }else{
   I::grad(800-I::rangeX,588,2*I::rangeX,231,dark,0,.79f,true);
   txt(scene==Cross?"FINISH   /   RALLY":"NANHU GP   /   RALLY",67,28,19,paper,472,0,I::number);
   txt(spec102().name,1527,28,20,tone(),522,1,I::bold);
   I::box(67,819,1462*sat(cin/(scene==Cross?3.1f:3.15f)),3,tone());
   txt(scene==Cross?"赛段冲线":"高原拉力",67,848,18,paper,305);
   txt("SS 0"+to_string(ss+1)+"      /      "+place[ss],67,676,20,tone(),488,0,I::bold);
   txt(practice()?cuts[practice27]:stage[ss],66,718,54,paper,586,0,I::bold);
   if(scene==Cross)value(time32(elapsed+penalty),1525,720,49,warm);
   else txt(detail[ss],1531,744,21,paper,557,1);
   txt(pad32()?"A    跳过":"ENTER    跳过",1530,848,18,muted,233,1);
  }
  return;
 }
 running();
 if(scene==Count){
  I::box(705,210,190,125,dark,.85f,12);
  txt(to_string(clamp(int(ceilf(5.75f-cin)),1,3)),800,225,77,paper,155,.5,I::fast);
  auto mapped=[](int j){return Bind31::caption(Bind31::cfg.map[j]);};
  if(Bind31::cfg.tips&&passport32.points()==0){
   I::box(60,215,440,89,dark,.84f,7);
   txt(ss==0?"雨后湿泥抓地下降，提前收油。":"路书从 1 到 6，数字越小弯越急。",84,232,20,warm,395);
   txt("从两侧标杆之间穿过计时门，漏门加罚 3 秒。",83,267,16,paper,395);
  }
  I::box(490,790,622,51,dark,.77f,7);
  txt(pad32()?"RT  加速    LT  刹车    X  手刹    RB  氮气":
      mapped(0)+"  加速    "+mapped(1)+"  刹车    "+mapped(4)+"  手刹    "+mapped(5)+"  氮气",800,805,18,paper,592,.5);
 }else if(scene==Hold)pause();
 else if(cin<.79f&&!wreck28.active)txt("出发",800,209,58,warm,239,.5,I::bold);
}
}
void hud25(){
 Ink31::begin();Board32::draw();
 if(saveIssue)Board32::txt(Storage31::statusText(),800,17,16,Board32::red,712,.5);
 Ink31::end();
}
void pointer25(bool fire,float wheel){
 auto hit=[&](int x,int y,int w,int h,int key){
  if(!Ink31::over(x,y,w,h))return;
  hover={x,y,w,h,key};if(fire)pressed[key]=true;
 };
 if(scene==Card){
  if(preview102>=0){
   for(int i=0;i<int(size(garage102));i++)hit(68+i*245,707,237,83,VK_F13+i);
   if(wheel)pressed[wheel>0?VK_LEFT:VK_RIGHT]=true;
   hit(1032,810,214,53,VK_DOWN);hit(1260,810,271,53,VK_RETURN);return;
  }
  if(tutorial32){hit(1040,696,286,61,VK_RETURN);return;}
  hit(67,657,435,32,VK_F2);
  hit(67,610,435,43,'I');hit(739,799,222,47,VK_TAB);
  if(passport32.opened()>1)hit(604,610,403,43,'R');
  if(wheel)pressed[wheel>0?VK_LEFT:VK_RIGHT]=true;
  for(int i=0;i<6;i++)hit(67+198*i,697,191,81,VK_F13+i);
  hit(1260,697,271,81,VK_RETURN);hit(65,794,204,54,'T');hit(289,794,160,54,'N');
  if(!iron32()&&!practice())hit(455,794,155,54,'G');
  if(ss==3){
   for(int i=0;i<8;i++)hit(1155+i%2*184,415+i/2*46,177,40,'1'+i);
   hit(1155,600,361,40,'0');
  }
  hit(1422,792,113,53,VK_ESCAPE);
 }else if(scene==Results){
  hit(68,783,282,64,VK_RETURN);hit(365,783,231,64,'F');hit(611,783,232,64,'R');
  hit(1260,783,151,64,VK_ESCAPE);hit(1425,783,111,64,'Q');
 }else if(scene==Hold){
  hit(594,366,412,60,VK_ESCAPE);hit(594,441,412,60,'R');hit(594,516,412,60,'O');hit(594,591,412,60,'I');
 }else if(scene==Cross||scene==Replay||scene==Count)hit(0,0,1600,900,VK_RETURN);
 else if(scene==Live&&wreck28.active)hit(550,698,500,133,'R');
}
}
