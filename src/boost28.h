// 拉力的库存和车库独立，只有一键/分次设置及叠加曲线共用。
int fire28=0;
struct Bottles28{
 static constexpr int capacity=Nitrous::capacity;
 static constexpr float life=1.84f;
 float stock=capacity,active[capacity]={},landing=0,credit=0,dry=0;
 int links=0,queue=0;
 int count()const{return min(capacity,int(stock));}
 void gain(float units){
  int old=count();stock=min(float(capacity),stock+units);
  if(count()>old)credit=.48f;
 }
 void burn(){
  int next=0;
  for(int j=0;j<links;j++)if((active[j]-=dt)>0)active[next++]=active[j];
  links=next;
  dry=max(0.f,dry-dt);credit=max(0.f,credit-dt);
  a.blast=max(0.f,a.blast-dt*2.43f);
  if(queue>0){
   int take=min({count(),capacity-links,allNitro?capacity:queue});
   if(take){
    stock-=take;fire28+=take;dry=0;
    for(int j=0;j<take;j++)active[links++]=life;
    a.blast=1;
    if(links==capacity)for(int j=0;j<links;j++)active[j]=max(active[j],.97f+.13f*j);
   }else if(!count()&&!links)dry=.38f;
   queue=0;
  }
  float target=0;
  for(int j=0;j<links;j++)target+=ease(active[j]/.169f);
  a.burst=smooth25(a.burst,target,links==capacity?19:14);
  if(a.burst<.001f&&!links)a.burst=0;
 }
 float thrust(float grip){
  float level=clamp(a.burst,0.f,5.f);
  int lo=min(4,int(level));
  float force=mix(Nitrous::factor[lo],Nitrous::factor[lo+1],level-lo);
  float peak=ease((level-3.8f)/1.12f)*a.blast;
  float control=(1-ease(a.brake*2.4f))*(1-.86f*a.hand)*(.55f+.45f*sat(grip));
  if(speedLimit)control*=ease((51.3f-a.v)/3.5f);
  return (3.67f*force+7.65f*peak+1.35f*min(1.f,level)*a.blast)*control;
 }
 void reward(float ds,float shoulder,float wet){
  landing=max(landing,a.height);
  if(a.height>.01f)return;
  float clean=(1-shoulder)*sat(1.f-wet*.56f);
  // 距离、后轴真实横滑与落地回收，原地拉手刹不能刷库存。
  float slide=ease((abs(a.side-1.51f*a.rate)-.45f)/1.48f)*ease((a.v-4)/7);
  float gain28=ds/247.f+slide*dt*.94f;
  if(landing>.21f)gain28+=.33f+.49f*sat(landing/1.74f);
  landing=0;gain(clean*gain28);
 }
} bottles28;
