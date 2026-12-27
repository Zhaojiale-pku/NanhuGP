#pragma once
// 录像和回归测试按车流选相邻空道，实际只操作 W、方向、空格和 Shift。
void pilot19(){
 keys['W']=true;keys['S']=false;keys['A']=keys['D']=keys[VK_SPACE]=false;
 float nearest=1e8f;int mask=0;
 for(auto &a:station.vehicles){
  float d=a.pos(elapsed)-me.s;if(a.hit||d< -6||a.seen)continue;
  nearest=min(nearest,d);
 }
 for(auto &a:station.vehicles){
  float d=a.pos(elapsed)-me.s;
  if(!a.hit&&!a.seen&&d>=-6&&d<=nearest+45)mask|=1<<a.lane;
 }
 if(nearest<(me.v-29)*1.13f+21&&(mask&(1<<station.lane))){
  int best=-1;
  for(int i=0;i<4;i++)if(!(mask&(1<<i))&&(best<0||abs(i-station.lane)<abs(best-station.lane)))best=i;
  if(best>=0){keys[best>station.lane?'D':'A']=keys[VK_SPACE]=true;}
 }
 keys[VK_SHIFT]=gasKit.count()>=3&&!gasKit.links&&me.v<151;
}
