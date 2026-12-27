// 将图集分段铺在曲面上，跟随每米路面和横坡，弯道不会割穿护栏。
GLuint signs;
void signUV(int k,float u,float v,V p){
 glTexCoord2f(((k%4)+.003f+.994f*u)/4.f,((k/4)+.022f+.956f*v)/23.f);vertex(p);
}
void railLogo(int k,int start,int side){
 bool day=!chapter&&activeHour()>=1&&activeHour()<=3&&raceWeather()!=3;
 for(int i=0;i<8;i++){
  Section r=road(start+i),q=road(start+i+1);
  float u=side<0?i*.125f:1-i*.125f,v=u-side*.125f;
  float x=7.005f*side;
  if(day){
   V axis=r.right()*float(-side);
   float spec=powf(max(.0f,axis.x*.68f-axis.y*.495f),4);
   float alpha=.91f+.09f*spec;
   glColor4f(.91f+.09f*spec,.95f,.99f,alpha);
  }
  signUV(k,u,0,r.pos(x,.819));signUV(k,v,0,q.pos(x,.819));
  if(day)glColor4f(.546f,.614f,.689f,.975f);
  signUV(k,v,1,q.pos(x,.039));signUV(k,u,1,r.pos(x,.039));
 }
 if(day)color(white);
}
void roadPaint(int k,int start,float size,float wide,float center=0){
 int count=int(ceilf(size));
 for(int j=0;j<count;j++){
  float v=j/float(count),w=(j+1)/float(count);
  auto a=road(start+size*v),b=road(start+size*w);
  signUV(k,0,1-v,a.pos(center-wide,.032));signUV(k,1,1-v,a.pos(center+wide,.032));
  signUV(k,1,1-w,b.pos(center+wide,.032));signUV(k,0,1-w,b.pos(center-wide,.032));
 }
}
void decorate(){
 glActiveTexture(GL_TEXTURE0);glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,signs);
 int paper=raceWeather()==3?0xc4ccdc:white;
 static GLuint stuntSigns=0;
 if(course>=19){
  if(!stuntSigns)stuntSigns=tex(0,1024,512,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,readFile<char>("stunt-signs.bin").data(),true);
  glBindTexture(GL_TEXTURE_2D,stuntSigns);
 }
 glBegin(GL_QUADS);color(paper);
 for(int i=0;i<5;i++){
  if(phase!=Menu&&(!i||course==26))continue;
  if((course==22&&inTunnel(arches[i]))||(road(arches[i]).p-eye).len()>215)continue;
  for(int j=0;j<2;j++){
   auto r=road(arches[i]+(j?3.088f:-.088f));float sign=j?-1:1;
   if(course>=19){
    auto corner=[&](float x,float y){glTexCoord2f(x,(course-19+.02f+y*.96f)/4);vertex(r.pos((x*15-7.5f)*sign,6.926f-y*1.691f));};
    corner(0,0);corner(1,0);corner(1,1);corner(0,1);continue;
   }
   signUV(course>=15?(course==15?90:course==16?91:course==17?35:49):course>=9?72+course-9:course>=2?57+course:(flying?54:36)+i,0,0,r.pos(-7.5f*sign,6.926));signUV(course>=15?(course==15?90:course==16?91:course==17?35:49):course>=9?72+course-9:course>=2?57+course:(flying?54:36)+i,1,0,r.pos(7.5f*sign,6.926));
   signUV(course>=15?(course==15?90:course==16?91:course==17?35:49):course>=9?72+course-9:course>=2?57+course:(flying?54:36)+i,1,1,r.pos(7.5f*sign,5.235));signUV(course>=15?(course==15?90:course==16?91:course==17?35:49):course>=9?72+course-9:course>=2?57+course:(flying?54:36)+i,0,1,r.pos(-7.5f*sign,5.235));
  }
 }
 if(course>=19){glEnd();glBindTexture(GL_TEXTURE_2D,signs);glBegin(GL_QUADS);}
 for(int j=0;j<N-8;j+=12){
  if((road(j+4).p-eye).len()>117||(course>=19&&inTunnel(j,10)))continue;
  int z=j<240?0:j<730?1:j<1360?2:j<2120?3:4;
  int family[][4]={{12,4,5,6},{13,14,13,14},{15,7,15,16},{16,11,18,3},{3,10,9,8}};
  for(int s:{-1,1}){
   if(inGap(j)||inGap(j+8))continue;
   int i=j/12;int k=(i%4==0?0:i%4==1?(s==-1?1:2):i%4==2?family[z][(i/4+(s>0))%4]:19);
   if(j<120&&i%3==2)k=s>0?7-i/3:8+i/3;
   if(j>2600&&i%2==0)k=12;
   if(course>=9&&i%3==1){
    auto p=road(j).p;
    k=p.x>338?14:p.x>202?(p.y<-125?15:13):p.y>60?18:p.x>86&&p.y>25?18:p.y<-140?16:abs(p.x)<62?(p.y>0?4:12):19;
    for(int b=0;b<int(hallSigns.size());b++)if(j>=panes[2*b]-39&&j<panes[2*b+1])k=hallSigns[b];
   }
   for(int t=0;t<int(jumps.size());t++)if(abs(j-jumps[t])<33)k=t%4+20;
   if(flying)k=(i%2)?(j<105?5:j<150?6:j<300?7:j<526?8:j<570?9:10):s<0?1:2;
   railLogo(k,j,s);
  }
 }
 // 立在护栏外、斜对来车的校名旗，避免遮挡弯道导向牌
 for(int i=6;i<N-2;i+=48){
  if(inTunnel(i,53)||(!panes.empty()&&roofed(i))||inGap(i)||(flying&&((i>77&&i<193)||(i>503&&i<619))))continue;
  auto r=road(i);if((r.p-eye).len()>128||abs(r.curve)>.022)continue;
  for(int side:{-1,1}){
   float x=side*7.58f;int id=50+(i==6?0:((i/48)+(side>0))%4);
   V low=r.pos(x,1.36f),v=r.right()*(.78f*side)+r.forward()*.32f;
   color(0x191f2b);
   glTexCoord2f(.04f,.018f);
   auto pole=[&](int n,float h){vertex(low+r.right()*(n*.048f)+Z*h);};
   pole(-1,-.68);pole(1,-.68);pole(1,4.49);pole(-1,4.49);
   color(paper);
   V a=low+(side>0?V{}:v),b=low+(side>0?v:V{});
   signUV(id,0,1,a+Z*4.46);signUV(id,0,0,b+Z*4.46);
   signUV(id,1,0,b);signUV(id,1,1,a);
  }
 }
 color(paper,.94);
 if(!panes.empty()&&course!=20){
  for(int t=0;t<int(panes.size());t++){
   Section r=road(panes[t]-.29f);int name=hallSigns.empty()?5+t/2%6:hallSigns[t/2];
   float top=(course==11||course>=13)?7.24f:course>=9?6.44f:5.9f;
   if(course>=9)r=road(panes[t]-.91f);
   signUV(name,0,0,r.pos(-6.96f,top));signUV(name,1,0,r.pos(6.96f,top));
   signUV(name,1,1,r.pos(6.96f,top-.87f));signUV(name,0,1,r.pos(-6.96f,top-.87f));
  }
 }
 if(course>=2){
  int lastEnd=-1;
  for(auto &bend:roadTurns){
   if(bend.start-lastEnd>50)roadPaint(78,bend.start-42,4.4f,4.2f);
   lastEnd=bend.end;
   roadPaint(79,bend.start-11,4.1f,3.63f);
  }
  roadPaint(24,15,6,5.6);roadPaint(25,38,4.8,5.28);
  for(int j=0;j<int(jumps.size());j++)roadPaint(31+j%4,jumps[j]-12,4.7,4.8);
 }else if(flying){
  roadPaint(24,15,6,5.6);roadPaint(28,49,5,5);roadPaint(27,468,5,5);
  for(int i=0;i<4;i++)roadPaint(31+i,jumps[i]-11,4,5);
 }else{
 roadPaint(24,15,6.3,5.6);roadPaint(25,38,4.8,5.28);roadPaint(28,127,5,5.2);roadPaint(27,2488,5,5.5);
 roadPaint(30,1809,4.8,5.5);roadPaint(26,1256,5,5.5);roadPaint(29,2659,4.4,4.66);
 for(int j=0;j<4;j++){roadPaint(j+45,jumps[j]-50,4.6,5.6);roadPaint(31+j,jumps[j]+50,4.9,4.6);}
 }
 glEnd();glDisable(GL_TEXTURE_2D);
}
// 两层断续光环标出落点前的空中奖励，避免半透明平面挡住弯道。
void flightTargets(){
 if(course<2)return;
 for(auto&g:gaps){
  float mid=g.start+.5f*g.length;
  auto r=road(mid);
  int selected=localS(me.s)<218?floorAt(me.v):me.deck;
  V p=r.pos(0,g.height+.94f+floorHeight(mid,selected));float distance=(p-eye).len();
  if(distance>200||distance<1.4f)continue;
  float visible=sat((200-distance)/48)*sat((distance-1.4f)/5);
  auto arc=[&](float begin,float end,float inner,float outer,int tint,float alpha,int pieces){
   glBegin(GL_QUAD_STRIP);
   for(int i=0;i<=pieces;i++){
    float a=mix(begin,end,float(i)/pieces);
    V d=r.right()*cosf(a)+Z*sinf(a);
    color(tint,alpha*visible);vertex(p+d*inner);vertex(p+d*outer);
   }
   glEnd();
  };
  arc(0,2*PI,3.3f,3.83f,0xff900e,.22,64);
  arc(0,2*PI,3.43f,3.65f,0xffb519,.96,64);
  arc(0,2*PI,3.40f,3.48f,0xfff8cd,1,64);
  for(int k=0;k<12;k++){
   float a=k*PI/6+clockT*.51f;
   arc(a,a+.30f,3.83f,3.96f,0xffe180,.94f,5);
  }
 }
}
void plates(){
 glUseProgram(0);glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,signs);glEnable(GL_BLEND);
 for(int i=0;i<num;i++){
  auto &d=grid[i];if(d.id==0||d.id>=ferrari458||Works102::has(d.id))continue;if(i&&d.finished)continue;if((d.pos()-eye).len()>42||(i==0&&(archivePlay?angle:cam)==2&&phase!=Menu))continue;
  if(i&&phase!=Menu&&(d.pos()-eye).len()<3.2f)continue;
  Section r=road(d.s);V a=d.pos();glPushMatrix();glTranslatef(a.x,a.y,a.z);
  glRotatef(atan2f(-r.tx,r.ty)/D-d.yaw/D,0,0,1);glRotatef(d.pitch/D,1,0,0);glRotatef(-d.lean/D,0,1,0);
  glTranslatef(0,0,d.compression*.52f);glRotatef(d.tilt/D,1,0,0);
  color(white);glBegin(GL_QUADS);
  // 余下的旧车牌贴在支架外侧。新车的专用牌照已经装在网格上。
  constexpr float dz[]={.379,.379,.379,.379,.344,.434,.543,.407,.383,.376};
  constexpr float back[]={.096,.096,.096,.096,.018,.104,.121,.101,.119,.121};
  float y=-fleet[d.id].L-(d.id>=10?.105f:back[d.id])-.02f;
  for(int j=0;j<4;j++){int u=j==1||j==2,v=j>1;signUV(d.id>=10?70+d.id:d.id<4?41+d.id:62+d.id,u,v,{u?.226f:-.226f,y,(d.id>=10?.365f:dz[d.id])+(v?-.052f:.052f)});}
  glEnd();glPopMatrix();
 }
 glDisable(GL_TEXTURE_2D);glDisable(GL_BLEND);
}
