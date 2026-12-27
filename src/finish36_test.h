#pragma once
// 同一赛道、同一天气、同一位置检查三套模型。只覆盖诊断程序的临时状态。
void finishTest36(string cmd){
 const bool audit=cmd=="--finish-fleet";
 string prefix=cmd=="--finish-ref"?"ref36-":audit?"fleet102-":"now36-";
 lobby=false;choice=0;style=1;ghostOn=false;cleanInput();cam=1;
 auto shot=[&](string label){snap(prefix+label);check(!Ink31::missing,"glyphs "+label);};
 auto prepare=[&](int id,int hour,int weather,int color){
  pick=id;paint=color;applyClimate(hour,weather,1);garageEnter();
  check(me.id==id,"model selection");
 };
 auto studio=[&](int id,string label,float yaw,float height,float distance,int camera=0,int color=0){
  prepare(id,label=="lamps"?5:2,0,color);auto& model=studio33(id);
  model.shot=camera;model.clean=true;model.accum=0;panel=Showroom;
  orbitYaw=yaw;orbitHeight=height;orbitRadius=distance;
  int settle=audit?(Works102::has(id)||!id?12:3):9;
  for(int n=1;n<settle;n++)draw();
  shot(label);model.clean=false;panel=Home;
 };
 auto chase=[&](int id,string label,int hour,int weather,float slip,float s,int color=0){
  prepare(id,hour,weather,color);go();parade23.left=0;phase=Drive;elapsed=6.6f;clockT=4.77f;
  me.s=s;me.x=0;me.v=32;me.spin=.42f;me.pitch=atanf(road(s).slope);me.lean=road(s).bank;
  me.yaw=me.bodyYaw=slip;me.followYaw=slip*.44f;me.drift=slip;me.steer=.4f*slip;me.brake=abs(slip)>.1f?1:0;
  me.power=.85;rev=.63f;num=1;cam=1;
  draw();shot(label);
 };
 auto timing=[&](string label){
  for(int i=0;i<5;i++)draw();
  glFinish();double best=9999;
  for(int run=0;run<3;run++){
   auto t=chrono::steady_clock::now();
   for(int n=0;n<18;n++){me.spin+=.12f;draw();}
   glFinish();best=min(best,chrono::duration<double,milli>(chrono::steady_clock::now()-t).count()/18);
  }
  report<<"frames36 "<<label<<" / "<<W<<"x"<<H<<" / ms "<<best<<" GL "<<glGetError()<<endl;
 };
 report<<"paint test36 mode "<<cmd<<" / world "<<routeId<<endl;
 if(audit){
  for(int id=0;id<models;id++){
   studio(id,"studio"+to_string(id),-.67f,1.28f,6.14f,1);
   chase(id,"road"+to_string(id),2,0,.42f,32.f);
   if(Works102::has(id)){
    studio(id,"front"+to_string(id),2.39f,1.25f,6.14f);
    studio(id,"side"+to_string(id),1.56f,1.04f,6.39f);
    if(id>=worksBase102||id==16||id==7||id==3){
     studio(id,"tail"+to_string(id),-.4f,1.34f,7.34f,3);
     studio(id,"wheel"+to_string(id),1.87f,.511f,5.71f,2);
     studio(id,"top"+to_string(id),1.33f,1.41f,6.14f,4);
     chase(id,"night"+to_string(id),5,0,.29f,32.f);
     timing(to_string(id));
     me.bottleForce=1;me.padForce=.47f;shot("jets"+to_string(id));
    }
   }
  }
 }else{
  for(int id:{0,16,20,21,rallyBase101,rallyBase101+1}){
   string name=to_string(id);
   studio(id,"rear"+name,-.67f,1.26f,6.14f,1);
   studio(id,"front"+name,2.39f,1.14f,6.14f);
   chase(id,"road"+name,2,0,0,32.f);
   if(id==0||id==20)timing(name);
   chase(id,"turn"+name,2,0,.66f,32.f);
   chase(id,"night"+name,5,0,.21f,32.f);
  }
  studio(0,"lamps",2.79f,.83f,5.92f);
  studio(20,"rim",1.87f,.51f,5.7f,2);
  studio(0,"rimrx",1.87f,.51f,5.7f,2);
  studio(22,"silver",2.32f,1.15f,6.18f,0,2);
  chase(20,"rain",2,2,.34f,32.f);
  chase(21,"fog",1,3,.44f,32.f);
  cam=3;shot("cabin");
  cam=1;style=0;prepare(20,2,0,0);go();parade23.left=0;phase=Drive;elapsed=1;clockT=5;
  check(num==6,"race grid");shot("grid");timing("grid");
  changeTrack(27);style=1;
  chase(21,"coast",2,0,.35f,38.f);
 }
 check(!glGetError(),"paint errors");
 report<<"paint verification OK "<<prefix<<endl;
}
