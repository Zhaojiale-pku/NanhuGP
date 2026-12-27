// 图形设备与无窗口净空测试共用同一建模入口，测试阶段不会换成简化几何。
#include "venues32_mesh.h"
#include "venues32_track.h"
#include "venues32_land.h"
#include "venues32_reef.h"
#include "venues32_city.h"
#include "venues32_lantern.h"
int clearStart=0;
template<class Checkpoint>
void geometry(int routeID,Checkpoint mark){
 if(routeID!=course||N<60)throw runtime_error("venue route is not loaded");
 id=routeID;palette=colours(id);survey.map();scanAquarium();glows.clear();blocks.clear();lamps.clear();
 mesh.start=0;mesh.blocks.clear();mesh.data.clear();mesh.data.reserve(1100000);
 circuit();mark("deck");
 ground.form();mark("ground");flora();mark("trees");
 if(palette.world==Aquarium)aquarium();
 mark("habitat");
 metropolis();mark("cities");
 lanternCity();mark("lantern");
 mesh.end();clearStart=int(mesh.data.size());seaGlass();mark("glass");scatter();beams();mark("glow");
 if(mesh.data.empty()||mesh.data.size()>4800000)throw runtime_error("venue vertex budget "+to_string(mesh.data.size()));
}
