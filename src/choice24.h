// 三条故事共用一次性触发标记，回检查点不重复领奖。
bool heavy24=false;
struct Keepsake24 {
 int passed=0,lit=0;
 void load(){
  ifstream f(Storage31::readPath(userFile("lantern24.txt")));string tag;int a,b;
  if(f>>tag>>a>>b&&tag=="LAMP24"&&a>=0&&a<8&&b>=0&&b<8){passed=a;lit=b;}
 }
 void finish(int k,bool won){
  int mask=1<<(k-1);passed|=mask;lit=(lit&~mask)|(won?mask:0);
  if(!test)save();
 }
 void save(){
  ostringstream out;out<<"LAMP24 "<<passed<<" "<<lit<<endl;
  writeAtomic(userFile("lantern24.txt"),out.str());
 }
} keepsake24;
struct Thread24{
 int part=0,handled=0,marks=0,active=-1;
 bool backup=false,held=false,braced=false;
 float progress=0,toast=0,notice=0,drain=0,brace=0;
 string line;
 void say(const string &id,float left=2.5f){line=id;toast=left;}
 void start(int k){
  *this=Thread24{};part=k;backup=k==2&&(keepsake24.lit&1);
 }
 void spawn(){active=-1;progress=0;held=false;notice=0;toast=0;drain=0;}
 float pos(int i)const{
  const float place[][3]={{1142,1854,2560},{985,1740,2810},{1485,0,0}};return place[part-1][i];
 }
 int points()const{return (marks&1)+((marks>>1)&1)+((marks>>2)&1)+backup;}
 bool good()const{return points()>=(part==3?1:2);}
 float lane(int i)const{return i==1?1.f:-1.f;}
 void tick(float &health,float &remaining){
  toast-=dt;notice-=dt;
  const float m=me.s;
  bool down=keys['F']||pad.held(XINPUT_GAMEPAD_X),edge=down&&!held;held=down;
  active=-1;drain=0;braced=false;
  int n=part==3?1:3;
  for(int i=0;i<n;i++){
   int bit=1<<i;if(handled&bit)continue;
   float d=pos(i)-m;
   if(d>(part==3?226:part==2?233:168))break;
   active=i;
   if(part==1){
    bool nearby=d<10&&d>=-6&&me.x*lane(i)>1.12f;
    bool remote=d<115&&d>=-6&&edge&&boost>=1;
    if(nearby||remote){
     if(!nearby)boost=max(0.f,boost-1);
     marks|=bit;handled|=bit;say("on24");active=-1;
    }else if(d< -6){handled|=bit;say("off24");active=-1;}
    else if(edge&&d<115&&boost<1)notice=.61f;
   }else if(part==2){
    bool steady=abs(me.drift)<.16f&&wall<=0&&abs(me.vx)<7&&me.lift<.06f&&me.v>8;
    if(d<146&&d>=-12){
     if(down&&steady){
      drain=1;progress+=dt*(.49f+.19f*sat(me.v/38));
      me.v=max(7.8f,me.v-(heavy24?1.67f:11.6f)*dt);
     }else{
      if(down)notice=.16f;
      progress=max(0.f,progress-dt*(wall>0?.98f:.19f));
     }
    }
    if(progress>=1||d< -12){
     if(progress>=1){marks|=bit;say("charged24");health=min(100.f,health+6);}
     else say("void24");
     progress=0;active=-1;handled|=bit;
    }
   }else{
    // 绞索由玩家决定是否接上。未完成可随时松手开走。
    if(d<55&&d>=-23&&down&&abs(me.v)<8){
     me.v=me.vx=0;braced=true;
     progress+=dt*.206f;
    }else progress=max(0.f,progress-dt*.13f);
    if(progress>=1||d< -23){
     if(progress>=1){marks=1;say("lifted24",4);gasKit.earn(1.25f);}
     else say("passed24",3.28f);
     active=-1;handled=1;progress=0;
    }
   }
   break;
  }
 }
} thread24;
