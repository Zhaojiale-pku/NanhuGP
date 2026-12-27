void regularResult(){
 panelBase(rankNow==1?"winRace":"classify","resultSub");
 label(id("track",course),168,227,27,lime);
 label(id("diff",difficulty),447,232,22,white);
 array<int,6> list={0,1,2,3,4,5};
 stable_sort(list.begin(),list.end(),[](int a,int b){
  auto& x=grid[a];auto& y=grid[b];
  if(x.finished&&y.finished)return x.finished<y.finished;
  if(x.finished||y.finished)return x.finished>0;
  return x.s>y.s;
 });
 label("field",250,290,18,muted);label("team",462,290,18,muted);label("colPeak",750,290,18,muted,1);label("timesHead",942,290,18,muted,1);
 for(int j=0;j<6;j++){
  auto i=list[j];auto &d=grid[i];int y=335+61*j,c=i?white:lime;
  rect(165,y,811,55,i?slate:0x293e3a,.9);
  digits(to_string(j+1),194,y+11,29,j>2?muted:medal[j]);
  label(id("pilot",i),250,y+16,21,c);
  rect(404,y+20,27,14,d.color,1,4);
  label(id("name",d.id),462,y+18,19,c);
  digits(to_string(speedKmh(d.peak)),750,y+15,23,c,1);
  if(d.finished)digits(timer(d.finished),938,y+15,23,c,1);
  else{digits(to_string(int(laps*N-d.s)),907,y+15,23,muted,1);label("meters",918,y+23,15,muted);}
 }
 rect(1022,217,409,478,slate,.9);
 label("myLaps",1061,256,28);int count=clamp(laps,1,3);
 float fastest=*min_element(lapLog,lapLog+count);
 for(int q=0;q<count;q++){
  digits("0"+to_string(q+1),1063,321+50*q,21,muted);
  digits(timer(lapLog[q]),1393,316+50*q,27,lapLog[q]==fastest?lime:white,1);
 }
 rect(1059,466,332,1,muted,.28);
 label("allBest",1060,496,21,muted);if(best[pick]>0)digits(timer(best[pick]),1393,491,25,lime,1);else label("dash",1393,501,10,muted,1);
 peakStat(me.peak,1060,553,1393,32);
 if(newBest)label("t34",1060,605,20,lime);
 if(course>=2){label("mapAir",1060,649,19,gold);digits(to_string(rings)+"/"+to_string(laps*gaps.size()),1393,645,24,gold,1);}
 label("backToHub",165,761,22,muted);if(mixed29)label("ryMixed29",779,760,22,gold,.5);
 keyButton(championship?"ryCupBack29":"raceAgain",1106,742,321,true);
}
void neighbours(){
 float x=1e8,y=1e8;int a=-1,b=-1;
 for(int j=1;j<num;j++){
  float d=grid[j].s-me.s;
  if(d>0&&d<x){x=d;a=j;}
  if(d<=0&&-d<y){y=-d;b=j;}
 }
 for(int h=0;h<2;h++){
  int i=h?b:a;float gap=h?y:x;if(i<0||gap>95||grid[i].finished)continue;
  int p=(championship?204:151)+h*41+(course>=9?99:course>=2?52:0);
  plate(44,p,226,36);rect(55,p+9,6,18,grid[i].color);label(h?"carBehind":"carAhead",73,p+11,15,muted);
  label(id("pilot",i),127,p+9,17,white);digits(to_string(int(gap)),229,p+8,19,h?white:lime,1);label("meters",236,p+12,13,muted);
 }
}
