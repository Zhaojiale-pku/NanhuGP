#pragma once
// 仅供独立平衡性工具和验收版使用。
// 0 录影车手，1 新手键盘，2 辅助加手刹，3 无辅助带速滑行，4 只按油门，5 静止观察，6 间歇手刹与氮气，7 仅用氮气。
void drive(int profile,int tick){
 if(profile==0||profile==5)return;
 if(phase==Start){keys['W']=profile>=2&&profile!=4?countdown<.27f:true;return;}
 keys['W']=true;
 if(profile==4)return;
 if((profile==1||profile>=6)&&tick%18)return;
 if(profile==2&&tick%12)return;
 if(profile==3&&tick%8)return;
 float v=max(0.f,me.v),x=me.x+.23f*me.vx;
 float next=road(me.s+min(23.f,5.f+v*.11f)).curve;
 float curve=road(me.s).curve;
 float steer=0;
 bool slide=false,brake=false,gas=false;
 Corner c(me.s);
 if(profile==1||profile>=6){
  // 6.7 次 / 秒看一次车头和道路，只有油门、左、右。
  float need=clamp(next*v*v*.016f,-.93f,.93f)-.29f*x;
  keys['D']=need>.51f;keys['A']=need<-.51f;
  if(profile>=6){
   keys[VK_SPACE]=profile==6&&abs(curve*v*v)>18&&(keys['D']||keys['A']);
   keys[VK_SHIFT]=tick%(18*47)==0&&gasKit.count()&&me.v>12;
  }
  return;
 }
 float sense=abs(curve)>abs(next)*.66f?curve:next;
 float side=sense>=0?1.f:-1.f;
 float load=sense*v*v;
 slide=abs(load)>14&&v>12;
 float target=clamp(sense*92.f,-2.25f,2.25f);
 if(profile>=3){
  float closest=max(17.f,v*.62f);
  for(auto& p:zones){float d=upcoming(me.s,p.s);if(d<closest&&abs(load)<40){target=p.x;closest=d;}}
 }
 steer=(target-x)*.34f+clamp(load*(profile==2?.018f:.036f),-.84f,.84f);
 if(slide&&side*x<2.8f)steer=side*clamp(.61f-.12f*side*x,.34f,1.f);
 if(course==14&&c.turn){
  slide=c.toStart<9.f&&c.untilExit>7.f;
  brake=!slide&&c.toStart<38.f&&c.toStart>9&&v>42;
  steer=slide?.82f*c.side:-.21f*x;
 }
 if(profile>=3&&course==0)for(int j:jumps)if(upcoming(me.s,j)<v*.42f+18&&v>67)brake=true;
 if(!brake&&gasKit.count()&&me.s>0&&wall<=0){
  if(profile==2)gas=!slide&&abs(load)<12&&v>25;
  else gas=abs(me.x)<4&&v>16&&(!speedLimit||v<cars[pick].top+2)&&
        (course!=14||!c.turn||c.toStart>160);
 }
 pad.turn=clamp(steer,-1.f,1.f);
 pad.down=slide&&!brake?XINPUT_GAMEPAD_A:0;
 keys['S']=brake;keys['W']=!brake;
 keys[VK_SHIFT]=gas&&!keys[VK_SHIFT];
}
