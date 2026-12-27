#pragma once
// 两个入口使用同一模拟时钟、手柄热插拔和物理插值，菜单和驾驶状态都以实际焦点为准。
#ifdef CHIJING_RETAIL
#include "haptic32.h"
namespace Game32 {void tick();}
#endif
void nativeLoop32(){
  int total=0;array<Driver,6> prior;copy_n(grid,6,prior.begin());
  MSG msg;using timer=chrono::steady_clock;auto prev=timer::now();double accumulator=0;
  while(!quit){
   auto frameStart=timer::now();
   Bind31::racing=(!chapter&&!sortie&&!eraPage&&!archivePlay&&!overview&&!lobby&&panel==Home&&((!Rally::active&&(phase==Drive||phase==Start))||(Rally::active&&(Rally::scene==Rally::Live||Rally::scene==Rally::Count))));
   Bind31::padNav=!Bind31::racing&&!sortie&&!trial&&!archivePlay&&panel!=Showroom&&!(Pit31::show()&&Pit31::tab==3&&option==1);
   jetEdges=0;fill_n(pressed,256,false);
   while(PeekMessageW(&msg,0,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessageW(&msg);}
   auto now=timer::now();float delta=min(.1,chrono::duration<double>(now-prev).count());prev=now;
   pad.update();
   if(Bind31::padWaiting){if(Bind31::racing)pressed[VK_ESCAPE]=true;Bind31::padWaiting=false;}
   pointerControl();
   if(panel==Showroom){
    orbitYaw+=delta*((int(keys['E'])-int(keys['B']))*1.44f+pad.turn*1.91f);
    orbitHeight=clamp(orbitHeight+delta*1.4f*(int(keys['T'])-int(keys['G'])),.52f,4.18f);
   }
   auto phaseWas=phase;controls();sendSound();
#ifdef CHIJING_RETAIL
   Haptic32::update(delta);
#endif
   if(phaseWas!=phase||tap('R')||tap('Z')||tap('X'))copy_n(grid,6,prior.begin());
   if(!focus||IsIconic(hwnd)){Sleep(45);continue;}
   accumulator+=delta*mission.rate();clockT+=delta;noteTime-=delta;
   if(archivePlay){if(!pauseClip)seekClip(elapsed+delta*pace[paceIndex]);accumulator=0;}
   while(accumulator>=dt){if(!overview){copy_n(grid,6,prior.begin());if(Rally::active)Rally::step(Rally::readControls());else if(may22)mayStep22();else if(eraPage)rideStep();else {
#ifdef CHIJING_RETAIL
     Game32::tick();
#else
     raceStep23();
#endif
    }}accumulator-=dt;}
   // 只对两次物理状态之间的画面插值，比赛计时与碰撞固定在 120 Hz。
   if(phase==Drive&&!overview&&!archivePlay){
    array<Driver,6> current;copy_n(grid,6,current.begin());
    for(int i=0;i<num;i++){
     auto &p=prior[i],&a=grid[i];if(abs(a.s-p.s)>3)continue;
     for(auto f:{&Driver::x,&Driver::s,&Driver::pitch,&Driver::lean,&Driver::yaw,&Driver::bodyYaw,&Driver::followYaw,&Driver::drift,&Driver::lift,&Driver::compression,&Driver::steer,&Driver::burst,&Driver::tilt,&Driver::jetZoom})
      a.*f=mix(p.*f,a.*f,float(accumulator/dt));
     a.spin=p.spin+remainderf(a.spin-p.spin,2*PI)*float(accumulator/dt);
    }
    draw();copy_n(current.begin(),6,grid);
   }else draw();
   SwapBuffers(dc);Bind31::pace(frameStart,lobby||(!Rally::active&&!sortie&&!eraPage&&(phase==Menu||phase==Pause)));
   if(++total==20)report<<"menu presented MSAA, GL "<<glGetError()<<endl;
  }
}
