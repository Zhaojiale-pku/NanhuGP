#pragma once
// 山海来信。赛道编号复用物理曲线，所有显示名称都对应新版独立场地。
namespace Tour32 {
struct Event {
 int route,car,kind,level,hour,sky,season;
 float gold,silver,bronze;
 const char *name,*place,*map,*story,*letter;
};
constexpr Event itinerary[]={
 {8,0,0,0,2,0,1,1,3,6,"第一棒","听潮湾","TIDEWAY","旧车队解散那年，父亲把接力棒留给我。一截铝管，里面塞着四张路书。","听潮湾的风还咸得发苦。出弯时，让半个车位给身边的人。"},
 {2,2,1,0,3,1,1,42,54,82,"潮水退去","潜流","UNDERTOW","潜流桥只在退潮时看得见桥墩。沿旧路书的蓝线，找一圈最稳的节奏。","我年轻时总抢第一脚油门。后来才懂，最后那一脚更难。"},
 {6,1,4,0,4,0,2,47,59,0,"逆光航标","蓝鲸航道","BLUE WHALE","海面上的四座灯塔依次熄灭。时间归零前穿过龙门，点亮下一段路。","天黑的时候，不记得路就看灯。队友在灯下等你。"},
 {18,3,0,1,5,0,1,1,3,6,"海的尽头","不眠海","NOCTURNE","最远的环线从海床折返。跑完三圈，把第一张路书交给当年的领航员。","她笑我跟父亲一样，一出车就把保温杯忘在维修区。"},
 {3,1,1,0,1,0,0,35,46,67,"开港","东岸货场","EAST DOCK","第二张地图上全是轮胎印。港口的师傅说，那是父亲练出弯时留下的。","码头还没醒。用低挡的力气，带车绕过第一座塔吊。"},
 {7,2,3,0,3,0,2,6300,4000,1950,"弯心的粉笔线","潮汐立交","CROSSCURRENT","学徒们曾在这里用粉笔标出起漂点。别碰外墙，松手后等分数入账。","收油、转向，别跟车较劲。车和人一样，需要一点余地。"},
 {16,0,4,0,4,2,1,34,44,0,"雨停之前","雨幕港","RAIN PORT","最后一船零件就要离岸。湿路制动要早，四道门各能多争取几秒。","这场雨跟那年一样大。船上装的是全队凑钱买的第一台发动机。"},
 {15,5,0,1,5,0,2,1,3,5,"码头夜班","灯塔直道","BEACON","修车铺的卷帘门又开了。跑一场夜赛，替我们把街坊们当年的欢呼带回来。","我把接力棒放在旧柜台上。老师傅拿出锉刀，替它磨平最后一道毛刺。"},
 {0,4,1,0,2,1,0,48,64,98,"雪线来风","雪松垭口","FIR PASS","第三张路书有一道很深的折痕。它在山口被风卷走过，后来被一个牧人捡回。","山口的风，能把高高扬起的车头按下来。飞跃前记得回正。"},
 {4,2,3,0,3,0,1,53000,23800,6900,"山口长弧","双崖","TWIN CLIFFS","山谷里听得见回声。两次起漂之间别隔太久，顺着回声把弧线接起来。","第一次跑通这段路，父亲没有庆祝。他回头把每一块落石都标在图上。"},
 {13,4,4,0,2,4,3,43,52,0,"薄雾散开","雾脊","MIST RIDGE","天气窗口只有一会儿。透过玻璃看准下一座桥，别在落地时猛打方向。","落地后你看到的第一双眼睛，是在山上站了一整晚的志愿者。"},
 {14,0,3,0,4,0,2,24300,7900,2600,"折返八弯","八道拐","EIGHT BENDS","连续折返是这张路书最难的地方。弯前收油，弯中带住侧滑，出弯再喷射。","第八个弯出来，车队电台里有人叫了我的小名。是父亲。"},
 {5,2,1,0,3,0,1,30,39,60,"破晓之前","水上回廊","COLONNADE","最后一张路书的终点没有名字，只有一个铅笔画的家。熟悉的廊桥已在眼前。","小时候走这一段，我总会在桥中间停下来，数河上的船。"},
 {12,1,4,0,5,0,0,25,36,0,"玻璃星群","穿堂风","CROSSWIND","灯火隔着一排排玻璃闪烁。穿过廊桥，替队友把这条夜路照亮。","接力棒的另一头比我想的沉。那是有人等你回来的分量。"},
 {17,3,3,0,4,2,1,15400,9200,3700,"灯下留影","九街","NINE LANES","旧照片上，六台车摆在街边。趁天色还没暗，用轮胎在路上签下自己的名字。","当年一起修车的人都来了。连那位捡回路书的牧人也在。"},
 {26,5,0,2,5,0,2,1,3,6,"山海来信","长明灯会","LANTERN RUN","最后三圈。灯火铺满河岸，六辆车回到同一条线上。把这段路交给下一个人。","父亲接过接力棒，转身递给护栏边踮脚的孩子。地图的背面，还有一大片空白。"}
};
constexpr const char *volumes[]={"潮生","港湾","越岭","归灯"};
constexpr const char *labels[]={"THE TIDE","LAST FREIGHT","HIGH PASS","HOMECOMING"};
#include "catalog33.h"
constexpr const char *eventName[]={"竞速赛","计时赛","自由练习","漂移挑战","限时突围"};
constexpr const char *levelName[]={"入门","标准","专家","极限"};
constexpr const char *styleHint[]={"六车同场，三圈决胜。","跑一圈，刷新自己的最佳用时。","自由跑圈。暂停后可随时返回。","青色标线处转向并点手刹。连续过弯可叠加分数。","穿过四座龙门补时，在倒计时归零前冲线。"};
constexpr const char *colours[]={"原厂","珠白","墨蓝","湖青","朱红","鸢尾","流金","海盐","铜辉","松石","暮樱"};
constexpr int need[]={0,4,10,16};
constexpr int paintGates[]={0,0,0,0,0,0,4,10,16,28,42};
constexpr int hues[]={0x5be8e6,0xffaa5c,0xc3d596,0xf196ad};
int index(int route){
 for(int i=0;i<16;i++)if(events[i].route==route)return i;
 return 0;
}
struct Card {
 int stars=0,wins=0,attempts=0;
 float record=0;
};
struct Log {
 Card card[16]={};
 int last=0,cap=-1;
 int total()const{int t=0;for(auto& a:card)t+=a.stars;return t;}
 int finished()const{int n=0;for(auto& a:card)n+=a.stars>0;return n;}
 bool ready(int i)const{return i>=0&&i<16&&total()>=need[i/4];}
 int coloursOpen()const{int k=0;while(k<11&&total()>=paintGates[k])k++;return k;}
 string file()const{return recordPath29("journey32.txt");}
 void store(){
  ostringstream out;out.precision(9);out<<"T32 "<<int(speedLimit)<<" "<<last<<"\n";
  for(auto &a:card)out<<a.stars<<" "<<a.wins<<" "<<a.attempts<<" "<<a.record<<"\n";
  if(!writeAtomic(file(),out.str()))saveIssue=true;
 }
 void load(bool force=false){
  if(!force&&cap==int(speedLimit))return;
  Log next;next.cap=int(speedLimit);
  ifstream f(Storage31::readPath(file()));string tag;int mode;
  auto read=[&](){
   if(!(f>>tag>>mode>>next.last)||tag!="T32"||mode!=next.cap||next.last<0||next.last>15)return false;
   for(auto&c:next.card)if(!(f>>c.stars>>c.wins>>c.attempts>>c.record)||c.stars<0||c.stars>3||c.wins<0||c.wins>c.attempts||c.attempts>10000000||!isfinite(c.record)||c.record<0||c.record>1e10f)return false;
   return true;
  };
  bool ok=read();if(!ok){next=Log{};next.cap=int(speedLimit);}
  *this=next;
 }
} progress;
int selecting=0,entered=-1,won=0,before=0,priorPaints=0;
int crest(int place){return place==0?0:place<=1?3:place<=3?2:1;}
struct Setup{int route,car,livery,kind,level,hour,sky,season;} prior{};
Event targetFor(const Event& base){
 if(speedLimit||!(base.kind==1||base.kind==4))return base;
 Event e=base;
 // 无上限档单独设定用时目标。保留首次通关窗口，两档各自评定星级。
 switch(baseCircuit(e.route)){
  case 2:e.gold=35;e.silver=46;break;
  case 6:e.gold=33;e.silver=46;break;
  case 3:e.gold=29;e.silver=38;break;
  case 16:e.gold=25;e.silver=35;break;
  case 0:e.gold=44;e.silver=58;break;
  case 13:e.gold=33;e.silver=43;break;
  case 5:e.gold=22;e.silver=32;break;
  case 12:e.gold=18;e.silver=26;break;
 }
 return e;
}
int valueFor(const Event& base,float score){
 auto e=targetFor(base);
 if(e.kind==3)return score>=e.gold?3:score>=e.silver?2:score>=e.bronze?1:0;
 return score<=e.gold?3:score<=e.silver?2:e.bronze==0||score<=e.bronze?1:0;
}
int next(){
 for(int i=1;i<=16;i++){int ix=(selecting+i)%16;if(progress.ready(ix)&&!progress.card[ix].stars)return ix;}
 return (selecting+1)%16;
}
bool active(){return entered>=0;}
void preserve(){
 if(active())return;
 prior={routeId,pick,paint,style,difficulty,clockSlot,skyType,season};
 if(!test)savePreferences();
}
void start(int id){
 if(!progress.ready(id))return;
 preserve();
 inTour32=true;entered=selecting=id;const Event&e=events[id];progress.last=id;
 lobby=false;panel=Home;changeTrack(e.route);
 pick=e.car;paint=0;style=e.kind;difficulty=e.level;
 applyClimate(e.hour,e.sky,e.season);won=0;before=progress.total();priorPaints=progress.coloursOpen();
 go();
}
void reset(){
 if(!active())return;
 inTour32=false;entered=-1;
 changeTrack(prior.route);pick=prior.car;paint=prior.livery;style=prior.kind;difficulty=prior.level;
 applyClimate(prior.hour,prior.sky,prior.season);
 garageEnter();
}
void settle(){
 if(!active())return;
 won=0;if(mixed29)return;
 progress.load();auto &c=progress.card[entered];const Event&e=events[entered];
 float score=e.kind==3?floorf(driftPoints):e.kind==0?float(rankNow):elapsed;
 won=failed?0:valueFor(e,score);
 if(!failed&&(!c.record||(e.kind==3?score>c.record:score<c.record)))c.record=score;
 c.stars=max(c.stars,won);c.wins+=won>0;c.attempts++;progress.last=won?next():entered;
 progress.store();
}
string goal(int id,int stars){
 auto e=targetFor(events[id]);float v=stars==3?e.gold:stars==2?e.silver:e.bronze;
 if(e.kind==3)return to_string(int(v))+" 分";
 if(e.kind==0)return v==6?"完成比赛":v==1?"夺冠":"前 "+to_string(int(v))+" 名";
 if(e.kind==4&&!v)return "按时抵达";
 return "不超过 "+to_string(int(v))+" 秒";
}
}
