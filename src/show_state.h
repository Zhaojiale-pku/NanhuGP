// 路灯与烟花都使用比赛时钟。每个计时点只响应真实穿越，停车和复位不会重复燃放。
bool showLights=true;
// 燃放与音轨共用时间轴，每次真正过线只产生一个编号。
constexpr float burstAt[]={.48f,.72f,1.01f,1.36f};
struct Salute{
 float at,gate,velocity;
 int number,dir,serial;
 int take()const{return (number+course*3+(dir<0?1:0))%4;}
};
struct PanelPulse{
 float time=-99,spread=.12f;int dir=1;float marker=-1e7f;
 float phase(float t,float u=.5f)const{return t-time-spread*(dir>0?u:1-u);}
 float glow(float t)const{
  float x=phase(t);return sat(x*26)*sat((.94f-x)*1.52f);
 }
};
vector<PanelPulse> ledPulse;
vector<Salute> skyShows;
vector<float> triggered;
int salvoSerial=0;
float lastMovement=-100;
int showCount(){
 int n=0;for(float t:triggered)if(t>-1)n++;
 return n;
}
void resetShow(){
 ledPulse.assign((N+11)/12,{});lastMovement=-100;
 skyShows.clear();triggered.assign(fireworks.size(),-100.f);
}
void passShow(float from,float to,float time,bool player,float delta=dt){
 // 对手和影车不触发任何装饰，停车和持续停在感应区也不会再次起亮。
 if(!player||!showLights||abs(to-from)>.5f*N||abs(to-from)<.0001f||ledPulse.empty())return;
 float travel=to-from;
 int dir=travel>0?1:-1;
 auto crosses=[&](float m){return floorf((from-m)/N)!=floorf((to-m)/N);};
 auto when=[&](float m){return time-delta*sat(remainderf(to-m,float(N))/travel);};
 float speed=clamp(abs(travel)/max(.0001f,delta),1.f,300.f);
 lastMovement=time;
 // 提前量随车速延长，极速时也能看见扫亮的前沿。每一圈的同一块屏只触发一次。
 int n=int(ledPulse.size()),m=int(localS(to)/12);
 for(int j=-2;j<=7;j++){
  int k=(m+j*dir+n)%n;
  float start=12.f*k+(dir<0?12:0);
  float reach=min(76.f,14.f+.382f*speed);
  float ahead=dir*remainderf(start-to,float(N));
  if(ahead>reach||ahead < -abs(travel))continue;
  float marker=to+dir*ahead;
  auto &p=ledPulse[k];
  if(p.dir==dir&&abs(marker-p.marker)<1.f)continue;
  p={when(start-dir*reach),clamp(8.f/speed,.032f,.19f),dir,marker};
 }
 for(int i=0;i<int(fireworks.size());i++){
  float gate=fireworks[i];
  if(!crosses(gate)||time-triggered[i]<4.2f)continue;
  if(to<0&&from<=0)continue;
  float t=when(gate);
  triggered[i]=t;++salvoSerial;
  skyShows.push_back({t,gate,clamp(speed,8.f,295.f),i,dir,salvoSerial});
  if(skyShows.size()>5)skyShows.erase(skyShows.begin());
 }
}
