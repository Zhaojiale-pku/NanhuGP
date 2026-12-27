#pragma once
// 高原拉力和竞技共用显存里的两辆整车和号码贴。进入车库不加载整座山。
// 老版变量 polo 指逐沙；veteran33 才是原始 Polo R5。不要在这里切换拉力用户选项。
void loadCars101(){
 if(oldDecal33)return;
 oldDecal33=tex(14,1024,512,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,readFile<char>("livery25.bin").data(),true);
 Guard31::anisotropy(8.f);
 decal=tex(14,1024,512,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,readFile<char>("sea-livery25.bin").data(),true);
 Guard31::anisotropy(8.f);
 polo.init("sea-r5-25.bin");veteran33.init("r5-25.bin");glActiveTexture(GL_TEXTURE0);
 Guard31::glCheck("拉力车进场");
}
void circuit101(const Driver& car,bool studio){
 // 竞技坐标为右、前、上，拉力坐标为前、左、上。先转整车，不把变换烘进车贴。
 const bool first=car.id==rallyBase101;
 GLint prior=0;glActiveTexture(GL_TEXTURE14);glGetIntegerv(GL_TEXTURE_BINDING_2D,&prior);
 glBindTexture(GL_TEXTURE_2D,first?oldDecal33:decal);glActiveTexture(GL_TEXTURE0);
 auto& rig=first?veteran33:polo;rig.begin();
 glUniform1i(uni("italia30"),studio?6:7);glUniform1i(uni("cockpit32"),0);
 auto part=[&](int slot){
  auto range=rig.part[slot];
  glDrawArrays(GL_QUADS,range.first,range.second);
 };
 glPushMatrix();glTranslatef(0,0,car.compression*.52f);glRotatef(car.tilt/D,1,0,0);
 glRotatef(90,0,0,1);part(0);glPopMatrix();
 // 轴心使用和接地投影相同的数据。卡钳跟随转向，轮圈与轮胎再滚动。
 for(int front:{0,1})for(int side:{-1,1}){
  V w=wheelContact101(car.id,front);
  glPushMatrix();glTranslatef(-side*w.x,w.y,fleet[car.id].r);
  if(front)glRotatef(clamp(-car.steer*15.f+sinf(2*car.bodyYaw)*33.f*abs(car.drift),-31.f,31.f),0,0,1);
  glRotatef(90,0,0,1);glScalef(1,side,1);
  part(3);glRotatef(car.spin/D,0,1,0);part(1);glPopMatrix();
 }
 {
  glPushAttrib(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
  glEnable(GL_BLEND);glDepthMask(false);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  glPushMatrix();glTranslatef(0,0,car.compression*.52f);glRotatef(car.tilt/D,1,0,0);
  glRotatef(90,0,0,1);part(2);glPopMatrix();
  glPopAttrib();
 }
 rig.end();
 glUniform1i(uni("italia30"),0);
 // 摄影棚下一步要拷贝倒影，赛道也会复用该纹理单元。
 glActiveTexture(GL_TEXTURE14);glBindTexture(GL_TEXTURE_2D,prior);glActiveTexture(GL_TEXTURE0);
}
