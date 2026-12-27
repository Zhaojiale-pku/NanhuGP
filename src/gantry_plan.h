// 龙门架只放在有完整路基、上方净空充足的直线段，不改变原有比赛触发线。
struct Gantry {int meter;bool salute;};
vector<Gantry> gantries;
bool clearGantry(int m){
 auto &r=route[m];
 if(m<30||m>N-31||abs(r.curve)>.024f||abs(r.slope)>.135f||inTunnel(m,14))return false;
 for(int a:arches)if(abs(a-m)<27)return false;
 for(auto &g:gaps)if(m>g.start-14&&m<g.start+g.length+26)return false;

 if(!course)for(int x:jumps)if(m>x-10&&m<x+98)return false;
 for(int i=0;i+1<int(panes.size());i+=2)if(m>panes[i]-17&&m<panes[i+1]+14)return false;
 for(int i=0;i<N;i+=4){
  int d=abs(m-i);
  if(min(d,N-d)<32)continue;
  V q=route[i].p-r.p;
  if(q.z>1.5f&&q.z<11.4f&&q.x*q.x+q.y*q.y<340)return false;
 }
 return true;
}
void placeGantries(){
 gantries.clear();
 auto fits=[](int m,int gap){
  for(auto &a:gantries)if(abs(remainderf(m-a.meter,float(N)))<gap)return false;
  return m>=0&&m<N&&clearGantry(m);
 };
 // 烟花段优先使用同一条触发线。随后在长直道补齐方向和速度信息。
 for(int marker:fireworks){
  for(int s=0;s<=32;s++){
   int m=marker-(s%2?(s+1)/2:-s/2);
   if(fits(m,146)){gantries.push_back({m,true});break;}
  }
 }
 for(int k=78;k<N-30;k+=202){
  int best=-1;float cost=1e4;
  for(int m=max(30,k-85);m<min(N-30,k+98);m+=3){
   if(!fits(m,159))continue;
   float rank=abs(k-m)+abs(route[m].curve)*1200+abs(route[m].slope)*92;
   if(rank<cost){cost=rank;best=m;}
  }
  if(best>=0)gantries.push_back({best,false});
 }
 sort(gantries.begin(),gantries.end(),[](auto a,auto b){return a.meter<b.meter;});
}
