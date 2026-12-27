void threadHUD24(){
 auto &a=thread24;int k=mission.part;
 int tint=k==3?0x6de5f4:0xffc572;
 if(phase!=Drive)return;
 if(k==1&&me.s>597&&me.s<882)return;
 rect(55,167,241,62,ink,.76f,5);
 label(id("prefix",k),72,181,19,white);
 int maxN=k==3?1:3;
 for(int j=0;j<maxN;j++){
  int x=76+j*68;rect(x,214,61,4,0x46505a);
  rect(x,214,61,4,(a.marks&(1<<j))?tint:(a.handled&(1<<j))?0xa55140:0x52606b);
 }
 if(k==2&&a.backup)digits("+1",235,181,20,tint);
 string instruction;
 if(a.active>=0){
  float dist=a.pos(a.active)-me.s;
  if(k==1)instruction=a.notice>0?"empty24":a.lane(a.active)<0?"signalL":"signalR";
  if(k==2)instruction=a.notice>0?"shock24":dist>=146?"ready24":"cap24";
  if(k==3)instruction=a.braced?"lifeline24":dist<55&&abs(me.v)<8?"hold24":"save24";
  rect(476,672,648,82,ink,.83f,6);
  label(instruction,760,694,23,white,.5);
  if(!a.braced){digits(to_string(max(0,int(ceilf(dist)))),1067,691,25,tint,1);label("meters",1075,698,16,tint);}
  rect(504,738,586,5,0x495062);
  float pct=k==1?sat((115-dist)/115):sat(a.progress);
  rect(504,738,586*pct,5,tint);
 }
 string caption;
 if(a.toast>0)caption=a.line;
 else if(mission.cue()<0){
  float t=elapsed;
  if(k==1)caption=t<4.9f?"cueA1":t<7.32f?"cueA2":"";
  if(k==2)caption=t<4.15f&&a.backup?"inherit24":me.s>790&&me.s<967?"cueB1":me.s>1022&&me.s<1216?"cueB2":"";
  if(k==3)caption=t<4.32f?"cueC1":me.s>1000&&me.s<1197?"cueC2":a.good()&&me.s>1761&&me.s<1923?"boat24":"";
 }
 if(!caption.empty()&&mission.cue()<0){
  rect(323,571,954,60,ink,.74f,5);label(caption,800,588,24,white,.5);
 }
}
