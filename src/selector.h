// 静态路线与高度剖面在预览时单独读取，确认后才更换场景和光照。
struct CircuitPreview{
 vector<Section> line;
 vector<int> takeoff;
 vector<pair<int,int>> halls;
 vector<float> height;
 float low=0;
 float xmin=1000,xmax=-1000,ymin=1000,ymax=-1000,top=0;
 void prepare(int index,bool extra){
  if(!line.empty())return;
  line=readFile<Section>(prefixes[index]+"route.bin");
  if(line.size()!=size_t(lengths[index]))Guard31::invalid(prefixes[index]+"route.bin","预览路线长度错误");
  for(auto&q:line){
   xmin=min(xmin,q.p.x);xmax=max(xmax,q.p.x);
   ymin=min(ymin,q.p.y);ymax=max(ymax,q.p.y);
   height.push_back(q.p.z);
  }
  if(index<2)takeoff=index?vector<int>{99,143,523,567}:vector<int>{284,1090,1741,2397};
  else{
   ifstream in("data/"+prefixes[index]+"layout.txt");
   int t=0,n=0,len=0;in>>len;for(int i=0;i<5;i++)in>>t;
   if(!(in>>n>>t)||len!=int(line.size())||n<1||n>60||t<1||t>60)
    Guard31::invalid(prefixes[index]+"layout.txt","预览文件头不完整或区域数量错误");
   for(int j=0;j<n;j++){
    int a,b;float high;
    if(!(in>>a>>b>>high)||a<0||b<=0||b>=int(height.size())||a>=int(height.size())-b||!(abs(high)<1000))Guard31::invalid(prefixes[index]+"layout.txt","预览飞跃位置无效");
    takeoff.push_back(a);
    for(int k=0;k<b;k++){float u=k/float(b);height[a+k]+=4*high*u*(1-u);}
   }
  }
  if(index>=15){
   ifstream info("data/"+prefixes[index]+"show.txt");int n,m;
   if(!(info>>n>>m)||n<1||n>8||m<1||m>40)Guard31::invalid(prefixes[index]+"show.txt","隧道文件头错误");
   for(int i=0,a,b;i<n;i++){
    if(!(info>>a>>b)||a<1||a>=b||b>=int(line.size()))Guard31::invalid(prefixes[index]+"show.txt","隧道范围无效");
    halls.push_back({a,b});
   }
   low=*min_element(height.begin(),height.end());
  }else if(index>=9){
   ifstream windows("data/"+prefixes[index]+"windows.txt");
   int a,b,id;while(windows>>a>>b>>id)if(a>=0&&a<b&&b<int(line.size()))halls.push_back({a,b});
  }
  top=*max_element(height.begin(),height.end());
 }
} preview[trackCount];
void routePage(){
 panelBase("mapTitle","mapHeader");
 bool extra=cursorTrack>=circuits;
 int k=baseCircuit(cursorTrack),tint=accent[k];
 auto&t=preview[cursorTrack];t.prepare(k,extra);
 for(int j=0;j<2;j++){
  bool active=extra==(j==1);
  int x=164+247*j;
  rect(x,184,237,36,active?tint:slate,.98);
  label(j?"airTab":"baseTab",x+119,193,18,active?ink:muted,.5);
 }
 int first=extra?circuits:0;
 for(int row=first;row<(extra?originalRoutes:circuits);row++){
  int y=228+(row-first)*26,i=baseCircuit(row);bool selected=cursorTrack==row;
  if(extra){
   y=228+(row-first)*56;
   int c=accent[i];
   rect(164,y,485,53,selected?0x183247:slate,.95,5);rect(164,y,selected?7:3,53,c,selected?1:.5);
   label(id("track",i),183,y+6,22,selected?white:muted);
   label(id("stuntInfo",i-circuits),318,y+8,17,selected?c:muted);
   label(id("stat",i),185,y+32,15,c);
   if(routeId==row)label("mapNow",610,y+16,15,c,.5);
   continue;
  }
  rect(164,y,485,24,selected?0x25394c:slate,selected?1:.72);
  rect(164,y,selected?7:3,24,selected?tint:accent[i]);
  digits((row<9?"0":"")+to_string(row+1),180,y+3,18,selected?tint:muted,0,4);
  label(id("track",i),227,y+3,17,selected?tint:white);
  label(id("stat",i),327,y+5,14,selected?white:muted);
  if(routeId==row){rect(575,y+2,63,20,accent[i],.93,4);label("mapNow",606,y+4,14,ink,.5);}
 }
 if(extra)label("airLegend",166,682,18,0x43ffdb);
 rect(677,210,758,490,slate,.79);
 for(int i=0;i<18;i++)rect(702+42*i,228,1,310,muted,.06);
 for(int i=0;i<8;i++)rect(702,230+42*i,715,1,muted,.06);
 float s=min(461.f/(t.xmax-t.xmin),247.f/(t.ymax-t.ymin));
 auto screen=[&](V p){return V{939.f+s*(p.x-.5f*(t.xmax+t.xmin)),384.f-s*(p.y-.5f*(t.ymax+t.ymin)),0};};
 // 将广场两侧楼翼、食堂和运动场按校园坐标铺在路线下方。
 if((k>=9&&k<23)||k==26){
  auto block=[&](float x,float y,float w,float h,int c=0x8095aa){
   V a=screen({x,y,0});rect(a.x-s*w/2,a.y-s*h/2,s*w,s*h,c,.55);
  };
  block(0,23,118,27);block(-64,21,26,39);block(64,21,26,39);
  for(float y:{-29.6f,-73.6f,-117.2f}){
   block(-90,y,61,14);block(99,y,92,14);
  }
  block(-79,-74,10,79);block(72,-74,10,79);
  if(k!=10)block(114,72,49,16);
  else{
   block(114,116,49,81);
   for(float y:{84.f,118.f,154.f,188.f})for(float x:{-75.f,-10.f})block(x,y,57,14);
  }
  block(261,-52,84,118,0x814b48);block(261,-52,55,93,0x356d60);
  if(k==9||k>=15)block(371,-66,62,140,0x256388);
  V plaza=screen({0,-69,0});
  if(k!=11)label("where12",plaza.x,plaza.y-6,13,muted,.5);
  label("where4",plaza.x,screen({0,25,0}).y-6,13,white,.5);
  label(k>=15?"tunnelLegend":"routeLegend",937,222,16,muted,.5);
 }
 int n=t.line.size();
 for(int pass:{0,1}){
  glBegin(GL_QUAD_STRIP);
  for(int i=0;i<=n;i++){
   auto&r=t.line[i%n];V p=screen(r.p),side=V{r.ty,r.tx,0}*(pass?3.3f:6.5f);
   color(pass?tint:ink,pass?.94f:1);vertex(p-side);vertex(p+side);
  }
  glEnd();
 }
 for(auto [a,b]:t.halls){
  glBegin(GL_QUAD_STRIP);color(k>=15?0xa58bff:0xff67a5);
  for(int j=a;j<=b;j++){
   auto&r=t.line[j];V m=screen(r.p),v=V{r.ty,r.tx,0}*4.1f;vertex(m-v);vertex(m+v);
  }glEnd();
 }
 for(int i:t.takeoff){V p=screen(t.line[i].p);disc(p.x,p.y,7,ink);disc(p.x,p.y,4.7,gold);}
 auto start=screen(t.line[0].p);
 disc(start.x,start.y,10,ink);disc(start.x,start.y,7,white);disc(start.x,start.y,4,ink);
 int follow=int(clockT*166)%n;auto runner=screen(t.line[follow].p);
 disc(runner.x,runner.y,9,ink);disc(runner.x,runner.y,6,tint);
 // 个人最高速度与最快圈分别统计，均速严格使用同一条最快圈的时间。
 rect(1199,211,236,328,ink,.96);rect(1199,211,3,328,tint);
 auto &pb=routeRecords[cursorTrack];
 for(int j=0;j<3;j++){
  int y=229+j*103;
  label(j==0?"mapSpeed":j==1?"mapFast":"mapMean",1220,y,18,muted);
  bool ready=j?pb.fastest>0:pb.peak>0;
  if(!ready)label("dash",1222,y+44,13,muted);
  else if(j==1)digits(timer(pb.fastest),1220,y+34,29,white);
  else {
   char val[32];if(j==0)snprintf(val,sizeof(val),"%d",pb.peak);else snprintf(val,sizeof(val),"%.1f",pb.average(k));
   digits(val,1220,y+31,33,tint);
  }
  if(j!=1)label("speed",1416,y+47,13,muted,1);
  if(j!=2)rect(1220,y+81,195,1,muted,.24);
 }
 label("mapHeight",708,554,18,muted);
 glBegin(GL_QUAD_STRIP);
 for(int i=0;i<n;i++){
  float x=814+590.f*i/n; color(tint,.93);glVertex2f(x,626-(t.height[i]-t.low)*71/(t.top-t.low));
  color(tint,.07);glVertex2f(x,627);
 }
 glEnd();if(t.low<0)rect(814,626+t.low*71/(t.top-t.low),590,1,white,.45);
 rect(814,627,590,1,muted,.51);rect(814+590.f*follow/n,553,2,74,white,.82);
 label(id("tip",k),1056,654,21,white,.5);
 rect(164,724,1269,1,muted,.29);
 label(pad.live?"padExit":"mapExit",167,760,22,muted);
 label("mapKeys",454,760,21,muted);
 keyButton(pad.live?"padChoose":"mapPick",1120,742,305,true);
}
