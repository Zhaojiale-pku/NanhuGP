#include "core.h"
#include "race.h"
#include <cassert>
// 使用真实的按键路径，分别测量只踩油门、跟弯、按住氮气和基准影车。
int main(){
 test=true;assist=true;style=1;
 for(int c=0;c<circuits;c++){
  readRoute(c);
  for(int mode=0;mode<=5;mode++){
   resetGrid();phase=Drive;keys['W']=true;float peak=0;int strikes=0,index=0;
   for(int n=0;n<30000&&phase==Drive;n++){
    float curve=road(me.s+6).curve;
    keys['D']=mode&&curve>.009f&&me.x<1;keys['A']=mode&&curve<-.009f&&me.x>-1;
    keys[VK_SHIFT]=mode==2||mode==5;
    if(mode>=4){
     keys[VK_SPACE]=abs(curve)>.014f;
     keys['D']=curve>.010f;keys['A']=curve<-.010f;
    }
    float before=wall;step(mode==3);
    if(wall>0&&before<0)strikes++;
    peak=max(peak,me.v);
    if(index<4&&me.s>=gates[index]){printf("%.1f ",elapsed);index++;}
   }
   fill_n(keys,256,false);assert(phase==Finish);
   printf("course %d input %d sec %.1f peak %.0f strikes %d rings %d pads %d\n",c,mode,elapsed,peak*3.6f,strikes,rings,padHits);
  }
  if(c<2)continue;
  for(auto g:gaps){
   resetGrid();phase=Drive;boost=0;
   me.s=g.start-.005f;me.v=1;keys['W']=true;
   for(int i=0;i<900&&me.s<g.start+g.length+1;i++)step();
   assert(me.s>g.start+g.length&&me.lift==0);
   keys['W']=false;
  }
  for(auto z:zones){
   resetGrid();phase=Drive;boost=0;me.v=29;me.s=z.s-.02;me.x=z.x;step();
   assert(padHits==1&&boost<.001f&&me.turbo>0);
   me.s=z.s-.02;step();assert(padHits==1);
   resetGrid();phase=Drive;me.v=29;me.s=z.s-.02;me.x=z.x>0?-4:4;step();assert(!padHits);
  }
 }
}
