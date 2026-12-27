// 片单的每幅画由本作的赛道、角色和镜头离线渲染。只在首次选中时分配纹理。
int menuCard22(){return choice==5?12:choice==1?0:choice==2?1+fieldSlot22:choice==3?3:4+ride;}
void menuBackdrop22(int n=-1){
 bool coverOnly=n>=0;
 if(n<0){if(choice==6||!choice)return;n=menuCard22();}
 if(n>12)return;
 static GLuint images[13]={};
 glActiveTexture(GL_TEXTURE0);
 if(!images[n]){
  auto rgb=readFile<char>("card22-"+to_string(n)+".bin");
  if(rgb.size()!=1600*900*3)throw runtime_error("cover");
  images[n]=tex(0,1600,900,GL_RGB,GL_UNSIGNED_BYTE,GL_RGB8,rgb.data(),true);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 }
 glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,images[n]);color(white);
 float hx=max(800.f,450.f*W/H),hy=max(450.f,800.f*H/W);
 glBegin(GL_QUADS);
 for(int i:{0,1,2,3}){float a=i==1||i==2?1:0,b=i>1?1:0;glTexCoord2f(a,1-b);glVertex2f(800+(2*a-1)*hx,450+(2*b-1)*hy);}
 glEnd();glDisable(GL_TEXTURE_2D);
 if(coverOnly)return;
 fade(-100,-100,1150,1100,0x041222,.45f,0);
 fade(-100,446,1950,490,0x050c11,.0,.84,true);
 fade(440,0,1300,180,0x041221,.71,0,true);
}
void menuJournal22(){
 if(choice==6){
  label("ryOver",1505,567,20,0xffcb86,1);
  label("ryName",1509,605,80,white,1,1,5);
  label("rySub",1505,715,22,0xffefcf,1);return;
 }
 if(!choice)return;
 int c=menuCard22(),accent=c==3?0x74e8f9:0xffc881;
 if(choice==5){
  label("mayTag",1504,462,21,accent,1);label("launch5",1504,527,63,white,1);
  label("maySub",1504,628,24,white,1);label("mayPlace",1504,702,20,accent,1);return;
 }
 float time=c>=4?tale.best[c-4]:stage22.best[c];
 string headers[]={"nightMenu22","tankCard22","rainMenu22","waterMenu22"};
 label(c>=4?id("tale",c-4):headers[c],1504,534,46,white,1);
 label(c>=4?id("itinerary",c-4):id("coverLine",c),1504,613,22,white,1);
 if(time>0){
  label("slot22",1320,117,17,accent,1);
  digits(timer(time),1505,110,26,white,1);
 }
 if(choice==2||choice==4){
  int count=choice==2?2:8,where=choice==2?fieldSlot22:ride;
  label(choice==2?"switchCard22":"show22",1504,680,18,accent,1);
  for(int i=0;i<count;i++){
   float w=355.f/count,x=1150+i*w;
   bool clear=choice==2?(stage22.best[i+1]>0||(keepsake24.passed&(1<<i))):tale.best[i]>0;
   rect(x,722,w-6,4,clear?0x70dfcf:0x566172);
   if(i==where)rect(x,718,w-6,8,accent);
  }
  digits("0"+to_string(where+1)+"/0"+to_string(count),1123,707,22,white,1);
 }else label(id("coverGoal",c),1504,696,20,accent,1);
}
