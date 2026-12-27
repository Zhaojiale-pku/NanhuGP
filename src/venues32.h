#pragma once
// 独立竞速场景，按当前载入路线在本地生成。
namespace Venues32 {
float odometer=0;
void progress(float s){odometer=s;}
struct Frame {
 int count=0,climate=0,hour=2,sky=0,season=1;
 V body[12]={},size[6]={},axles[12]={};
} lightFrame;
void frame(int count,const V* shadows,const V* dims,int climate,int hour,int sky,int seasonId){
 auto& l=lightFrame;
 l.count=clamp(count,0,6);l.climate=climate;l.hour=hour;l.sky=sky;l.season=seasonId;
 copy_n(shadows,l.count*2,l.body);copy_n(dims,l.count,l.size);
}
#include "venues32_scene.h"
#include "venues32_material.h"
#include "venues32_draw.h"
}
