// 烟花为离线制作的实录。和游戏时钟对齐，四段都可重叠播放。
constexpr int saluteFrames=44100*4;
vector<short> saluteSamples,signalMusic;
#ifdef CHIJING_RETAIL
#include "playlist32.h"
#endif
vector<unsigned char> lipOpen,lipEnd;

void loadSalutes(){
 // 台词由字幕时轴驱动。仅加载非语音音频和过场表情曲线。
 {lipOpen=readFile<unsigned char>("platform-mouth.bin");lipEnd=readFile<unsigned char>("museum-mouth.bin");}

 signalMusic=readFile<short>("signal.pcm");
 if(signalMusic.size()!=128*17640*2)throw runtime_error("signal.pcm");
#ifdef CHIJING_RETAIL
 Playlist32::load();
#endif
 saluteSamples=readFile<short>("salute.pcm");
 if(saluteSamples.size()!=saluteFrames*2*4)throw runtime_error("salute.pcm");
}
struct Voice {int serial=0,take=0,frame=0;float gain=1;};
struct Sound{int impact;float rpm=0,load=0,v=0,slide=0,hit=0;int car=0,tone=0;bool music=true,mute=false,run=false,nos=false;float bgm=1,fx=1,rain=0;int chime=0;float flight=0;int reward=0;bool tunnel=false,freeze=false,postRace=false;array<Voice,5> shots{};int jetLevel=0,pushes=0;bool pursuit=false;float prologue=-1,finale=-1,rail=0,passL=0,passR=0,reef=0,carrier=0;int roadCue=-1;float gearTime=0,whistle=0,relief=0;int driveKind=-1,cue=-1,reel=0,rig=-1;float clip=0,soil=0,hitAt=10;int beat24=-1;
 int song=0;
 float road25=0,gear25=0;bool stage25=false;
 int fire28=0;float boost28=0,blast28=0;bool live28=false;
};
Sound sound;
#include <mutex>
mutex audioLock;
atomic<bool> playing{true};
void sendSound(){
 lock_guard<mutex>lock(audioLock);
 sound={impacts,rev*cars[pick].rpm,me.gas,abs(me.v),abs(me.drift),max(0.f,max(wall,off)),pick,phase==Start?int(countdown)+1:phase==Drive&&elapsed<.35?5:0,music,mute||!focus||phase==Pause||overview||(archivePlay&&pauseClip),phase==Drive,me.nitro||me.turbo>0||me.carry>.16f,musicGain,effectGain,rainy()?(roofed(me.s)?.24f:activeSky()==5?1.48f:1.f):0.f,phase==Finish&&!failed?2:phase==Drive&&perfectStart&&elapsed<.6f?1:0,sat(me.lift*.78f),phase==Drive&&!archivePlay&&bonusTime>0?(ringBonus?2:1):0,inTunnel(me.s)};
 if(Rally::active){
  auto &a=Rally::a;auto p=Rally::scene;
  sound={};sound.impact=impacts;sound.stage25=true;sound.run=p==Rally::Count||p==Rally::Cross||p==Rally::Replay||p==Rally::Live;
  sound.music=music;sound.mute=mute||!focus||p==Rally::Hold;sound.freeze=p==Rally::Hold;
  sound.rpm=a.rpm;sound.load=a.gas;sound.v=a.v;sound.slide=sat(abs(a.side)*.14f);sound.bgm=musicGain*(retail31?.78f:.32f);
  if(retail31)sound.song=Bind31::cfg.playlist?Bind31::cfg.playlist-1:(sound.run||p==Rally::Hold?2:0);
  sound.fx=effectGain;sound.road25=sound.run&&a.height<.04f?sat(a.v*.035f)*(.6f+.38f*a.shake):0;
  sound.live28=p==Rally::Live;sound.fire28=Rally::fire28;
  if(sound.live28||p==Rally::Replay){sound.boost28=sat(a.burst*.2f);sound.blast28=sat(a.blast);}
  sound.gear25=a.shift;sound.flight=sat(a.height);sound.hit=sound.live28?min(.6f,Rally::impact):0;return;
 }
 sound.jetLevel=archivePlay?0:me.jetLevel;sound.pushes=gasKit.hits;
 if(retail31)sound.song=Bind31::cfg.playlist?Bind31::cfg.playlist-1:phase==Menu?0:1;
 sound.postRace=phase==Finish;
 if(!chapter&&phase==Drive){
  float s=localS(me.s);
  if(course==22)sound.reef=eased((s-237)/105)*eased((2880-s)/116);
  if(course==19)sound.reef=eased((s-315)/96)*eased((957-s)/102);
  if(course==23)sound.carrier=eased((s-40)/110)*eased((875-s)/200);
  if(course==21)sound.carrier=eased((s-54)/150)*eased((651-s)/120);
  if(course==20||course==21)sound.tunnel=roofed(me.s);
 }
 if(eraPage){sound.roadCue=tale.voice;sound.gearTime=tale.voiceT;sound.whistle=tale.horn;sound.relief=tale.alarm;sound.driveKind=ride;sound.rpm=420+1380*rev;sound.tunnel=false;sound.reef=0;sound.carrier=ride==7?.7f:0;}
 if(may22){sound.driveKind=jumpStage22<2?7:jumpStage22>=4?9:8;sound.carrier=jumpStage22<2?.58f:0;sound.relief=chuteSound22;sound.beat24=jumpStage22==6?knock24:-1;sound.run=trial;sound.rpm=1710;sound.tunnel=jumpStage22==1;sound.reef=0;sound.rain=0;sound.bgm*=.19f;sound.postRace=false;sound.chime=0;}
 if(sortie){
  sound.cue=mission.cue();sound.reel=mission.reel;sound.clip=mission.film;
  sound.rig=mission.vehicle();sound.soil=me.lift<.04f?mission.soil:0;sound.hitAt=elapsed-mission.land;
  if(mission.theatre()){sound.run=false;sound.postRace=false;sound.chime=0;sound.v=0;sound.nos=false;}
  sound.car=mission.vehicle()==0?4:1;sound.rpm=670+1840*rev;sound.tunnel=roofed(me.s);
  sound.hit=max(sound.hit,max(0.f,mission.flash));sound.rain+=1.86f*sat(1.f-abs(elapsed-mission.land)*1.75f);
 }
 if(chapter){
  sound.pursuit=true;sound.chime=0;sound.car=16;
  sound.rpm=1450+min(5280.f,me.v*37.5f+390.f*me.gas);
  sound.finale=station.ending?station.tail:-1.f;sound.prologue=station.intro?station.sceneTime:-1.f;
  sound.rail=(phase==Start?.65f:phase==Drive?1.f:0.f)*sat((336.f-station.lead)/65.f);
  if(phase==Drive)for(auto &b:station.vehicles){
   float d=b.pos(elapsed)-me.s;if(abs(d)>38)continue;
   float x=b.x()-me.x,v=sat((me.v-b.speed)/85.f)/(1+.012f*d*d+.069f*x*x);
   (x<0?sound.passL:sound.passR)+=v;
  }
 }
 sound.freeze=phase==Pause||overview||(archivePlay&&pauseClip);
 if(showLights&&(phase==Drive||phase==Pause||phase==Finish)){
  int k=0;
  for(auto &ev:skyShows){
   float age=elapsed-ev.at;
   if(age<0||age>=4)continue;
   // 取最接近当前时间的弹体位置，远离发射点后平滑减弱声压。
   int j=age<.60f?0:age<.865f?1:age<1.185f?2:3;
   auto q=road(ev.gate+ev.dir*ev.velocity*(burstAt[j]+.11f));
   V source=q.pos((j%2?1:-1)*ev.dir*(j==3?6:j==2?16:25),21+j*3.1f)+q.forward()*(ev.dir*(83+6*j));
   float meters=(source-me.pos()).len();
   float gain=1.f/sqrtf(1.f+meters*meters/(125.f*125));
   sound.shots[k++]={ev.serial,ev.take(),int(age*44100),gain};
  }
 }
}
void engine(){
 const int hz=44100,n=735;
 WAVEFORMATEX fmt={WAVE_FORMAT_PCM,2,hz,hz*4,4,16,0};
 HWAVEOUT h;if(waveOutOpen(&h,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL)!=MMSYSERR_NOERROR)return;
 short data[5][n*2];WAVEHDR head[5]={};
 for(int i=0;i<5;i++){auto&buf=head[i];buf.lpData=(LPSTR)data[i];buf.dwBufferLength=n*4;waveOutPrepareHeader(h,&buf,sizeof(buf));}
 int i=0;double cycle=0,phase=0;size_t songSample=0;
#ifdef CHIJING_RETAIL
 Playlist32::Fade crossfade;
#endif
 double storyClock=-1,alarmPhase=0;int lineSample=-1,lastScene=-1;
 float railBass=0,runL=0,runR=0,trainLevel=0;
 float smoothV=0,throttle=0,last=0,noise=0,vol=0;unsigned seed=33091;
 int reward=0;float toneT=1;
 int lastPush=0;float igniteAge=2,jetPower=0,rumble=0,blastPhase=0;
 float hoof=0,trailNoise=0,turbine=0,sea=0,whine=0,lowAir=0,pulseTime=0;
 int echoIndex=0;float echo[3801]={};
 array<Voice,5> playingShows{};float duck=0;
 int prev=0,glass=0,lastChime=0;float melody=0;float age=4,high=0;
 auto freq=[](float key){return 55.f*exp2f(key/12);};
 int vRoad=-1,jRoad=0;float hornAge=100;
 int speech22=-1,read22=0,seq22=0;float cloth22=0,hum22=0,hit22=10,duck22=0;double time22=0;
 int beat24=-1;float tap24=2.f;
 int seen28=0;float ignite28=1,load28=0,flow28=0,whine28=0;
 while(playing){
  if((head[i].dwFlags&WHDR_INQUEUE)){Sleep(2);continue;}
  Sound a;{lock_guard<mutex>lock(audioLock);a=sound;}
  if(a.roadCue>=0&&(a.roadCue!=vRoad||abs(jRoad-a.gearTime*hz)>.14f*hz))jRoad=max(0,int(a.gearTime*hz));
  if(a.whistle>.84f&&hornAge>.44f)hornAge=0;
  vRoad=a.roadCue;
  // 只让实况中的新按键点火。暂停、翻车、退回菜单时清掉包络，回放仅跟随车身推力。
  if(!a.stage25||a.freeze||a.mute||(a.boost28<=0&&a.blast28<=0)){
   ignite28=1;flow28=0;
  }else if(!a.live28)ignite28=1;
  else if(a.fire28>seen28){
   ignite28=0;load28=.42f+.58f*sat((a.fire28-seen28)*.2f);
  }
  if(a.stage25){seen28=a.fire28;jetPower=0;igniteAge=2;}
  if(a.beat24!=beat24){beat24=a.beat24;tap24=beat24>=0?0:2.f;}
  if(a.cue>=0){
   int ideal=int((a.clip-lines22[a.cue].start)*hz);
   if(speech22!=a.cue||abs(ideal-read22)>hz*.13f)read22=max(0,ideal);
  }
  if(a.reel!=seq22||abs(a.clip-time22)>.14)time22=a.clip;
  speech22=a.cue;seq22=a.reel;
  if(a.rig==0&&a.hitAt>=0&&a.hitAt<.12f&&hit22>2.7f)hit22=0;
  if(a.rig!=0||a.hitAt>4.f)hit22=10;
  if(a.pushes!=lastPush){lastPush=a.pushes;if(a.pushes&&a.jetLevel)igniteAge=0;}
  if(a.finale<0||storyClock<0||abs(a.finale-storyClock)>.21)storyClock=a.finale;
  int movie=a.prologue>=0?0:a.finale>=0?1:-1;
  int frame=roundf((movie==0?a.prologue:a.finale)*hz);
  if(movie!=lastScene||abs(frame-lineSample)>hz/8)lineSample=frame;
  lastScene=movie;
  if(a.impact!=glass){glass=a.impact;age=0;}
  int activeShots=0;
  for(auto &v:a.shots){
   if(!v.serial)continue;
   auto &p=playingShows[v.serial%5];
   if(p.serial!=v.serial||(!a.postRace&&abs(p.frame-v.frame)>5200))p=v;
   p.gain=mix(p.gain,v.gain,.24f);v=p;
   if(!a.freeze)p.frame=min(saluteFrames,p.frame+n);
   if(v.frame<92000)activeShots++;
  }
  if(reward!=a.reward){reward=a.reward;toneT=0;}
  if(a.chime!=lastChime){lastChime=a.chime;melody=0;}
  if(a.tone!=prev){cycle=0;prev=a.tone;}
  for(int j=0;j<n;j++){
   cycle+=1./hz;vol=mix(vol,a.mute?0:1,.006);
   seed=1664525*seed+1013904223;float rand=(seed>>8)*1.1920929e-7f-1;
   noise=mix(noise,rand,.107f);
   smoothV=mix(smoothV,max(910.f,a.rpm),.00135);throttle=mix(throttle,a.load,.0009);
   phase+=2*PI*(smoothV/60.)/hz;phase=fmod(phase,4*PI);
   float motor=0;
   if(a.run){
    bool spider=roadV8(a.car)&&a.driveKind<0;
    float t=phase*(a.car==8||spider?4:a.car==9?6:(a.car==1||a.car==3||a.car==7)?3:2),gain=.069+.058*throttle;
    if(spider){
     // 平面曲轴 V8 每转四次点火，高转带出排气谐波。
     float bright=sat((smoothV-3650.f)/5000.f)*throttle;
     motor=gain*(sin(t)+.28f*sinf(phase*2)+(.39f+.18f*bright)*sinf(t*2)+
                 (.18f+.17f*bright)*sinf(t*3)+.14f*bright*sinf(t*5));
    }else motor=(sin(t)+.46*sin(t*2+.37*sin(phase))+.28*sin(t*3)+.28*sin(phase)+.17*sin(phase*1.5))*gain;
    if(!a.car)motor+=.042*sin(phase*6+.7*sin(phase*2))+.031*sin(phase*4);
    jetPower=mix(jetPower,float(a.jetLevel)*.2f,.0019f);
    float wind=.0016f*abs(a.v)+.032f*throttle+(a.nos?.18f:0)+a.slide*.21f+a.flight*.27f;
    motor+=noise*(wind+a.hit*1.38f)+a.slide*.05f*sin(phase*8+noise);
    motor+=a.hit*.27f*sinf(2*PI*(.4f-a.hit)*(39+52*a.hit));
    if(a.driveKind>=0){
     int k=a.driveKind;float v=abs(a.v);
     float freq=k==9?.357f:k<2?v*.26f:k<4?v*.149f:k<6?v*.071f:6.3f+.048f*v;
     hoof=fmodf(hoof+freq/hz,1.f);
     trailNoise=mix(trailNoise,rand,.081f);
     float air=trailNoise*(.021f+.0031f*v);
     if(k<2){
      motor=air;
      for(float beat:{0.f,.164f,.437f,.664f}){
       float d=hoof-beat;if(d<0)continue;
       motor+=sat(v*.65f)*expf(-32*d)*(.32f*sinf(119*d)+.43f*trailNoise+.019f*rand);
      }
      if(k==1)motor+=.058f*trailNoise*sat(v*.4f);
     }else if(k<6){
      float h=fmodf(hoof,.5f);
      motor=air+sat(v*.5f)*(.22f*trailNoise*expf(-h*(k<4?8:34))+.043f*sinf(phase*.43f));
      if(k>=4)motor+=.014f*sinf(phase*2.1f);
     }else if(k==6)motor=air+.122f*sinf(4*PI*hoof)*(.64f+.36f*cosf(2*PI*hoof))+.23f*trailNoise*expf(-8*fmodf(hoof,.5f));
     else if(k==9){
       float strikes=fmodf(hoof,1.f)*2.8f;
       motor=.034f*trailNoise;
       if(a.relief>0&&a.beat24>=0&&tap24<.28f){
        float u=tap24;tap24+=1.f/hz;
        motor+=a.relief*(expf(-u*31)*(.43f*sinf(1198*u)+.23f*trailNoise)+expf(-u*58)*(.21f*rand+.115f*sinf(4311*u)));
       }
       if(a.relief>0&&a.beat24==-1)for(float q:{.16f,.448f,.742f})if(strikes>=q){float u=strikes-q;motor+=a.relief*expf(-u*31)*(.31f*sinf(920*u)+.18f*trailNoise);}
       if(a.relief<0)motor+=.42f*trailNoise+.079f*sinf(phase*.123f);
       motor+=sat(v*.53f)*expf(-fmodf(strikes,.365f)*22)*(.21f*trailNoise+.025f*rand);
      }else if(k==8){
       motor=trailNoise*(.12f+.0094f*v)+rand*(.002f+.00044f*v);
       if(a.relief>0)motor+=a.relief*a.relief*(.47f*trailNoise+.105f*sinf(phase*.19f));
      }else motor=air+.029f*sinf(phase*4);
    }
    // 分层的气流与点火脉冲。第五档用短促的低频冲击，不复用沿途烟花的爆破声。
    rumble=mix(rumble,noise,.034f);
    motor+=jetPower*(.63f*rumble+.071f*(rand-noise));
    if(igniteAge<.68f&&a.jetLevel>0){
     float t=igniteAge;igniteAge+=1.f/hz;
     float load=a.jetLevel==5?1.f:.18f+.075f*a.jetLevel;
     float attack=sat(t*380.f);
     blastPhase+=2*PI*(48+116*expf(-t*19.f))/hz;
     motor+=load*attack*((.52f*noise+.14f*rand)*expf(-t*13)+(.34f*sinf(blastPhase)+.63f*rumble)*expf(-t*7.8f));
    }
   }
   float boomL=0,boomR=0;
   for(auto &v:a.shots)if(v.serial&&v.frame+j<saluteFrames){
    int base=2*(v.take*saluteFrames+v.frame+j);
    boomL+=saluteSamples[base]*(v.gain/32768);boomR+=saluteSamples[base+1]*(v.gain/32768);
   }
   float target=min(1.f,max(abs(boomL),abs(boomR))*5.1f);
   duck=mix(duck,target,target>duck?.027f:.00026f);
   float delayed=echo[echoIndex];
   echo[echoIndex]=a.tunnel&&a.run?motor+.42f*delayed:0;echoIndex=(echoIndex+1)%3801;
   motor+=.34f*delayed;
   if(a.tone)motor+=.15*sin(2*PI*cycle*(a.tone==5?1046:698))*exp(-cycle*12);
   if(age<1.f){
    age+=1.f/hz;
    float hiss=rand-high;high=rand;
    float shard=sinf(age*14677+2*sinf(age*118))+sinf(age*20813)+sinf(age*32541);
    motor+=hiss*(.39f*expf(-age*21)+.094f*expf(-age*4))+.09f*shard*expf(-age*6)*(.6f+.4f*sinf(age*80));
   }
   if(reward&&toneT<.52f){
    float t=toneT;toneT+=1.f/hz;
    if(reward==1)motor+=.085f*sinf(2*PI*t*(105+530*t))*expf(-10*t);
    else{
     motor+=.084f*sinf(2*PI*783.99f*t)*expf(-12*t);
     t-=.073f;if(t>0)motor+=.085f*sinf(2*PI*1174.66f*t)*expf(-10*t);
    }
   }
   float leftMusic=0,rightMusic=0;
#ifdef CHIJING_RETAIL
   crossfade.sample(a.song,a.music,a.freeze,leftMusic,rightMusic);
#else
   if(a.music&&!signalMusic.empty()){
    leftMusic=signalMusic[songSample]/32768.f;rightMusic=signalMusic[songSample+1]/32768.f;
    if(!a.freeze)songSample=(songSample+2)%signalMusic.size();
   }
#endif
   if(a.chime){
    int step=int(melody/.145f);float chord[]={523.25,659.25,784,1046.5,1318.5};
    if(step<(a.chime==1?2:5)){
     float t=melody-step*.145f;
     motor+=.11f*expf(-10*t)*sinf(6.283185f*chord[step]*t);
    }
    melody+=1.f/hz;
   }
   float drizzle=a.rain*(.019f*rand+.124f*noise+rand*.024f*sat(abs(a.v)/40));
   float dry=(motor+drizzle)*a.fx;
   float musicLevel=a.bgm*(a.run?.40f:.5f)*(1-.51f*duck)*(a.tone||a.chime||toneT<.3f?.59f:1.f);
   float notice=a.tone||a.chime||toneT<.29f?.54f:1.f;
   float fx=a.fx*notice*(a.tunnel?.44f:1.f)*(activeShots>=2?.48f:.67f);
   // 车流风压左右独立。发动机失火后保留惯性风声，展柜只留水声和钢琴。
   float stereoL=0,stereoR=0,keys19=0;
   if(a.carrier>0||a.reef>0||sea>.0001f||turbine>.0001f){
    sea=mix(sea,a.reef,.001f);turbine=mix(turbine,a.carrier,.0008f);
    lowAir=mix(lowAir,noise,.024f);
    whine=fmodf(whine+2*PI*(74.f+31*turbine+.28f*min(a.v,130.f))/hz,2*PI);
    pulseTime=fmodf(pulseTime+1.f/hz,7.f);
    float air=turbine*(.32f*lowAir+.052f*noise+.027f*sinf(whine)+.014f*sinf(whine*6));
    float b=fmodf(pulseTime,.35f),c=fmodf(pulseTime,.5f);
    float bed=air+sea*(.37f*lowAir+.019f*expf(-34*b)*sinf(6.283f*b*(352+789*b)));
    stereoL+=a.fx*bed;stereoR+=a.fx*(.88f*bed+.015f*sea*expf(-26*c)*sinf(6.283f*c*(244+1241*c)));
   }
   if(a.pursuit){
    railBass=mix(railBass,noise,.019f);
    runL=mix(runL,a.passL,.002f);runR=mix(runR,a.passR,.002f);trainLevel=mix(trainLevel,a.rail,.0011f);
    float wake=.65f*railBass+.35f*noise;
    stereoL=a.fx*(runL*wake+.09f*trainLevel*railBass);
    stereoR=a.fx*(runR*wake+trainLevel*(.43f*railBass+.058f*noise));
    if(a.finale>=0){
     float t=float(storyClock);if(!a.freeze)storyClock+=1./hz;
     musicLevel*=sat(1-t*1.25f)*.72f;
     float fx19=railBass*.19f*sat((16-t)*.5f);
     if(t<4.4f){
      float q=sat(1-t/1.6f),rev=2*PI*(169*t-45*t*t);
      float sputter=.3f+.7f*sat(2*sinf(47*t+1.6f*sinf(t*31)));
      fx19+=q*sputter*(.12f*sinf(rev)+.055f*sinf(rev*2.3f)+noise*.27f)+noise*sat(1-t/4.4f)*.23f;
      for(float at:{.11f,.24f,.58f,.91f,1.16f}){
       float z=t-at;if(z>=0&&z<.42f)fx19+=expf(-16*z)*(.23f*noise+.154f*sinf(z*(680-1380*z)));
      }
     }
     if(t>4.1f&&t<9.3f){
      float f=635+191*sinf(5.14f*t+.32f*sinf(2*t))-19*(t-5);
      alarmPhase+=2*PI*f/hz;
      fx19+=.042f*sat((t-4.1f)*.49f)*sat((9.3f-t)*.71f)*(sinf(alarmPhase)+.14f*sinf(2*alarmPhase));
     }
     if(t>9.9f&&t<12.7f)for(float at:{10.21f,10.81f,11.42f}){
      float z=t-at;if(z>=0)fx19+=.35f*railBass*expf(-25*z);
     }
     if(t>28.76f){
      float u=t-28.76f,water=sat(u*1.7f);
      float b=fmodf(u,.517f),c=fmodf(u,.887f);
      fx19+=water*(.26f*railBass+.016f*expf(-29*b)*sinf(6.283f*b*(422+801*b))+.018f*expf(-25*c)*sinf(6.283f*c*(273+421*c)));
     }
     if(a.music&&t>2.27f){
      const int notes[]={12,28,31,35,38,35,28,31,8,23,31,35,38,31,26,23,5,24,28,31,36,35,31,28,7,26,31,33,38,35,28,26,12,19,28,31,35,38,31,28,5,24,28,31,36,38,35,31,7,26,31,38,35,31,28,26,12,19,24,28,31,36,40,43};
      float beat=(t-2.27f)/.464f;int next=min(63,int(beat));
      for(int m=next;m>=max(0,next-7);m--){
       float z=(beat-m)*.464f,w=2*PI*freq(notes[m])*z;
       keys19+=sat(z*130)*expf(-1.55f*z)*(.064f*(m%8?.88f:1.46f))*(sinf(w)+.29f*sinf(w*2.003f)+.122f*sinf(w*3.011f)+.17f*sinf(w*.996f));
      }
      keys19*=a.bgm;
     }
     dry+=fx19*a.fx;
    }
   }
   if(movie!=-1){

    float u=lineSample/float(hz);
    if(!movie){
     musicLevel=0;
     float rail=sat((u-29)*.61f)*sat((35.66f-u)*.89f);
     float air=.063f*noise+.143f*railBass+.011f*sinf(2*PI*93*u);
     float warn=0;
     if(u>=26.3f&&u<=28.91f){float z=fmodf(u-26.3f,.582f);warn=.048f*sinf(2*PI*1036*z)*expf(-6.2f*z)*sat(z*114);}
     float footsteps=0;
     if(u>=26.17f&&u<29.11f){float z=fmodf(u-26.17f,.446f);footsteps=expf(-23*z)*(.45f*railBass+.071f*sinf(2*PI*124*z));}
     float doors=u>=28.72f&&u<=29.37f?.207f*noise*sinf((u-28.72f)*4.83f):0;
     float whoosh=rail*(.39f*railBass+.125f*noise+.024f*sinf(2*PI*(57+1.4f*u)*u));
     dry+=a.fx*(air*sat((35.7f-u)*2)+warn+footsteps+doors);
     stereoL+=a.fx*whoosh*sat((35-u)*.48f);stereoR+=a.fx*whoosh*sat((u-30)*.41f);
    }else{keys19*=.59f;if(u>8.25f&&u<28.95f)dry+=a.fx*(.074f*railBass+.026f*noise);}
    // 同一组音在站台未解决，博物馆重新落回主音。停顿处保留现场声。
    if(a.music&&(!movie||u>28.6f)){
     float v=movie?u-28.6f:u;
     constexpr float phrase[]={0,3.72f,7.36f,11.67f,15.84f,20.87f,26.12f,30.02f};
     constexpr int root[]={12,8,5,7,12,8,5,7};
     for(int i=0;i<8;i++){
      float z=v-phrase[i];if(z<0||z>6)continue;
      int key=movie&&i==4?12:root[i];
      float f=freq(key)*2*PI,vel=movie?.054f:.043f;
      float tail=sat(((movie?18.03f:35.38f)-v)*.63f);
      float held=.58f*sat(z*1.62f)*expf(-.53f*z)*(sinf(f*z)+.58f*sinf(f*1.502f*z)+.33f*sinf(f*2.002f*z));
      float bell=0;
      for(int j=0;j<3;j++){
       float delay=z-(j==0?.08f:j==1?.531f:1.56f);
       if(delay<0)continue;
       float w=delay*f*(j==0?2.f:j==1?2.996f:movie&&i==4?4.f:3.559f);
       bell+=sat(140*delay)*expf(-1.61f*delay)*(.94f*sinf(w)+.233f*sinf(w*2.003f)+.097f*sinf(w*2.99f));
      }
      keys19+=tail*(bell+held)*vel*a.bgm;
     }
    }
    if(movie&&u>22.6f&&u<28.78f){
     float z=fmodf(u-22.6f,.519f);
     dry+=a.fx*sat((28.7f-u)*.35f)*expf(-21*z)*(.29f*railBass+.064f*sinf(z*530));
    }
    // 第一章也保留环境声与音乐，停用对白通道。
    if(!a.freeze&&!a.mute)lineSample++;
    else if(a.mute)lineSample=frame;
   }
   if(a.driveKind>=0){
    if(vRoad>=0&&!a.freeze)jRoad++;
    if(a.relief>0)dry+=a.fx*(.07f*rand+.15f*noise)*sat(a.relief);
    if(hornAge<1.16f){
     float b=hornAge;hornAge+=1.f/hz;
     float u=b*(a.driveKind==3?2297:1766);
     dry+=a.fx*sat(b*14)*sat((1.16f-b)*3)*(.093f*sinf(u)+.052f*sinf(u*1.51f)+.032f*sinf(u*2.024f));
    }
   }
   if(a.rig>=0){
    bool movie=seq22>0&&seq22<=8;
    float u=float(time22);time22+=1./hz;
    duck22=0;
    float env22=movie?sat(u*3)*sat((lengths22[seq22]-u)*2.8f):1;
    musicLevel*=movie?0:1-.74f*duck22;
    dry*=movie?.24f:1-.52f*duck22;
    if(speech22>=0)read22++;
    cloth22=mix(cloth22,rand,.016f);
    float hz22=(a.rig==0?27:41)+a.v*(a.rig==0?.93f:.86f);
    hum22=fmodf(hum22+2*PI*hz22/hz,2*PI);
    float bed=0;
    if(movie){
     if(a.music){
      float clock=u*.28f;
      float seq[]={73.416f,87.307f,65.406f,54.999f,73.416f,97.999f,65.406f,73.416f};
      float p=seq[int(clock)%8]*2*PI*u;
      float env=sinf(PI*(clock-floorf(clock)));
      keys19+=env22*a.bgm*(.045f*sinf(345.575f*u)+env*(.056f*sinf(p)+.033f*sinf(1.5f*p)+.012f*sinf(3.005f*p)));
     }
     bed=cloth22*.28f+.024f*sinf(265.7f*u);
     if(seq22==7){
      bed+=.061f*sinf(u*533)+.36f*cloth22;
      for(float at:{.28f,.63f,4.31f,6.95f})if(u>at){
       float d=u-at;bed+=expf(-12*d)*(.2f*sinf(396*d)+.11f*sinf(2720*d)+noise*.47f);
      }
     }
     if(seq22==5)for(float at:{8.13f,9.79f,11.65f}){
      float d=u-at;if(d>0&&d<.146f)bed+=.109f*sinf(d*5519)*sinf(PI*d/.146f);
     }
     bed*=env22;
    }else if(a.run){
     bed+=a.soil*sat(a.v/22)*(.16f*noise+.039f*rand+.47f*cloth22)*(.67f+.43f*sinf(hum22*.999f));
     bed+=sat(a.v/15)*(.045f*sinf(hum22)+.022f*sinf(2*hum22));
     if(a.rig==0)bed+=.09f*sat(a.v/9)*expf(-hum22)*(.6f+rand);
     if(hit22<2.7f&&a.rig==0&&!a.freeze){
      float b=hit22;
      float thud=expf(-6.5f*b)*sinf(241*b+10.5f*(1-expf(-33*b)));
      float punch=.31f*expf(-17*b)*sinf(704*b)+.61f*thud;
      float wave=(.82f*noise+1.47f*cloth22)*sat(b*12)*expf(-1.79f*b);
      float chain=0;
      for(float delay:{.018f,.101f,.223f,.281f,.419f,.685f}){
       float q=b-delay;if(q>0)chain+=.147f*expf(-21*q)*(sinf(1640*q)+.36f*sinf(4732*q)+rand);
      }
      bed+=wave+punch+chain;
      float rain=expf(-1.52f*b)*sat((b-.183f)*5)*.17f;
      stereoL+=a.fx*rain*(rand+.43f*sinf(39*b)*noise);
      stereoR+=a.fx*rain*(noise-.41f*sinf(32*b)*rand);
      hit22+=1.f/hz;
     }
    }
    dry+=a.fx*bed;
   }
   if(a.stage25&&!a.freeze){
    dry+=a.fx*(a.road25*(noise*.22f+rand*.027f)+sat(a.gear25*9)*(.105f*noise+.04f*sinf(cycle*457)));
    if(!a.mute&&(a.boost28>0||a.blast28>0)){
     // 阀门开启先给一个低频下扫和短气脉冲，之后随实际推力抬升涡轮声，叠包不叠音轨。
     flow28=mix(flow28,sqrtf(a.boost28),.0022f);
     whine28=fmodf(whine28+2*PI*(377.f+291.f*flow28+3.6f*min(a.v,92.f))/hz,2*PI);
     float air=flow28*(.51f*rumble+.18f*noise+.031f*(rand-noise)+.024f*sinf(whine28));
     if(ignite28<.56f){
      float t=ignite28;ignite28+=1.f/hz;
      float pulse=sinf(2*PI*(52*t+5.3f*(1-expf(-26*t))));
      float load=max(load28,.43f+.57f*flow28);
      air+=load*sat(340*t)*((.28f*pulse+.43f*rumble)*expf(-9*t)+(.43f*noise+.092f*rand)*expf(-22*t));
     }
     dry+=a.fx*air*(.95f+.15f*a.blast28);
    }
   }
   float l=tanhf(dry+stereoL+keys19+leftMusic*musicLevel+boomL*fx)*vol,r=tanhf(dry+stereoR+keys19+rightMusic*musicLevel+boomR*fx)*vol;
   data[i][2*j]=short(l*26600);data[i][2*j+1]=short((r*.93f+last*.07f)*26600);last=r;
  }
  waveOutWrite(h,&head[i],sizeof(WAVEHDR));i=(i+1)%5;
 }
 waveOutReset(h);for(auto&b:head)waveOutUnprepareHeader(h,&b,sizeof(b));waveOutClose(h);
}
