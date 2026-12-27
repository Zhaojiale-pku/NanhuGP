#pragma once
// 原有车型及场景在存档中的编号固定不变。菜单展示顺序可与存档分开调整。
constexpr const char* carName[]={
 "RX-7","Skyline GT-R","Sprinter Trueno",
 "Supra","Model T","Beetle",
 "Mini Cooper S","911 Turbo","F40",
 "McLaren F1","300 SL","E-Type",
 "Mustang GT","Miura","Countach",
 "Sport quattro","787B","NSX",
 "Impreza 22B","Veyron 16.4",
#ifdef NANHU_COMMUNITY
 "南湖 S8",
#else
 "458 Spider",
#endif
 "星火 S2","玄霆 GT","追影 R",
 "飞鸿 RS","青峦 X","逐日 9",
 "Polo R5","逐沙 17",
 "Lancer EVO VI","Impreza WRC97","quattro S1 E2","Delta HF",
#ifndef NANHU_COMMUNITY
 "南湖 S8",
#endif
};
constexpr const char* carKind[]={
 "Mazda   /   FD3S","Nissan   /   R34","Toyota   /   AE86",
 "Toyota   /   A80","Ford   /   1908","Volkswagen   /   Type 1",
 "Morris   /   1963","Porsche   /   930","Ferrari   /   1987",
 "McLaren   /   1992","Mercedes-Benz   /   1954","Jaguar   /   1961",
 "Ford   /   1967","Lamborghini   /   1966","Lamborghini   /   1985",
 "Audi   /   1984","Mazda   /   1991","Honda   /   1990",
 "Subaru   /   1998","Bugatti   /   2005",
#ifdef NANHU_COMMUNITY
 "Nanhu   /   2026",
#else
 "Ferrari   /   2011",
#endif
 "轻量双门","长途运动轿跑","短轴掀背",
 "中置超跑","高性能跨界","耐力原型车",
 "Volkswagen   /   拉力","高原拉力   /   17 号",
 "三菱   /   1999","斯巴鲁   /   1997","奥迪   /   1985","蓝旗亚   /   1992",
#ifndef NANHU_COMMUNITY
 "Nanhu   /   2026",
#endif
};
constexpr const char* carTip[]={
 "双转子双涡轮，弯心过后再给油。","直列六缸，四驱出弯。","自然吸气，短轴距，适合连续转向。",
 "直列六缸，留出直线加速空间。","从流水线上走向千家万户。","后置风冷，水平对置。",
 "横置前驱，小车也能跑拉力。","后置六缸，涡轮增压。","双涡轮 V8，轻量化车身。",
 "自然吸气 V12，中置驾驶席。","鸥翼双门，汽油直喷。","修长车头，四轮独立悬架。",
 "美式快背，三段式尾灯。","横置 V12，百叶式后机盖。","楔形车身，纵置 V12。",
 "短轴四驱，直列五缸。","四转子，以耐力见长。","中置 V6，铝合金单体壳。",
 "水平对置涡轮，宽体四驱。","四涡轮 W16，适合长直道。",
#ifdef NANHU_COMMUNITY
 "中置 V8，双座赛道版。",
#else
 "中置 V8，敞篷双座。",
#endif
 "转向轻快，适合熟悉赛道。","直线起步有力，弯前提早制动。","回正迅速，擅长连续变向。",
 "高速稳定，留出充足的刹车距离。","起伏路面抓地可靠，落地稳。","高速重心低，适合精确走线。",
 "短轴四驱，轻点手刹切入连续弯。","宽体掀背，稳住车尾再开氮气。",
 "双层尾翼，四驱抓地，适合重刹切弯。","水平对置，连续换向时更稳。","短轴五缸，直线爆发强，提早反打。",
 "短尾四驱，在连续窄弯中快速收线。",
#ifndef NANHU_COMMUNITY
 "中置 V8，双座赛道版。",
#endif
};
static_assert(size(carName)==models&&size(carKind)==models&&size(carTip)==models);
constexpr Event localRoads[]={
 {0,0,0,0,0,0,0,0,0,0,"南湖环线","南湖环线","SOUTH LAKE","从校门出发，沿人工湖绕回西楼高架。","经典环线"},
 {1,0,0,0,0,0,0,0,0,0,"飞越六楼","飞越六楼","THROUGH SIX","穿过两列教学楼，连续撞碎 12 面玻璃。","楼间穿梭"},
 {2,0,0,0,0,0,0,0,0,0,"南湖狂飙","南湖狂飙","HIGH FLYER","选线压过箭头加速，空中穿过金环补充氮气。","连续飞跃"},
 {3,0,0,0,0,0,0,0,0,0,"凌空快线","凌空快线","JETSTREAM","跨上双层高架，挑战 143 米的长距离飞跃。","高速双层"},
 {4,0,0,0,0,0,0,0,0,0,"九曲回廊","九曲回廊","SWITCHBACK","沿湖连续换向，发卡弯漂移可快速补充氮气。","技术漂移"},
 {5,0,0,0,0,0,0,0,0,0,"双廊追光","双廊追光","CHASE LIGHT","四次穿越教学区，撞碎 24 面玻璃，飞上北侧高架。","穿楼夜赛"},
 {6,0,0,0,0,0,0,0,0,0,"破风长廊","破风长廊","SLIPSTREAM","开场连踩六块加速带，后段挑战 216 米长跳。","极速直线"},
 {7,0,0,0,0,0,0,0,0,0,"连跳天梯","连跳天梯","STAIRWAY","长直道接折返弯，连续对准 19 座断桥的金环。","连续飞跃"},
 {8,0,0,0,0,0,0,0,0,0,"凌云交叉","凌云交叉","SKY CROSSING","在双层高架之间俯冲，冲上 176 米的斜跨长桥。","立体交叉"},
 {9,0,0,0,0,0,0,0,0,0,"凝晖破晓","凝晖破晓","DAWNBREAK","从凝晖楼前转入东区三栋教学楼，沿人工湖加速，直冲食堂南路。","广场起跑"},
 {10,0,0,0,0,0,0,0,0,0,"西楼归途","西楼归途","WESTBOUND","从南门长直道冲入佑铭楼，连跳两次，绕宿舍区回到田径场。","西区穿楼"},
 {11,0,0,0,0,0,0,0,0,0,"凌空课间","凌空课间","RECESS","冲破四段长廊，飞越中心广场，折返再跳 113 米。","长廊飞跃"},
 {12,0,0,0,0,0,0,0,0,0,"双翼接力","双翼接力","RELAY","南侧直道蓄速飞跃 182 米，连续击穿东西六栋楼。","六楼连跳"},
 {13,0,0,0,0,0,0,0,0,0,"逐日彗星","逐日彗星","SOLAR COMET","从临湘楼飞入崇德楼，飞越 216 米断桥后俯冲回校。","三层交叉"},
 {14,0,0,0,0,0,0,0,0,0,"八弯竞速","八弯竞速","HAIRPIN EIGHT","橙线刹车，青线起漂。五个场内折返接西区三连弯。","发卡连弯"},
 {15,0,0,0,0,0,0,0,0,0,"南湖潜流","南湖潜流","LAKE DIVE","沿南门直道飞跃，潜入湖底，再从教学区下方冲回地面。","湖底加速"},
 {16,0,0,0,0,0,0,0,0,0,"双环追光","双环追光","DOUBLE HALO","两条斜线从不同深度交叉，出洞接七段飞跃和北环大弯。","双层交叉"},
 {17,0,0,0,0,0,0,0,0,0,"星火回廊","星火回廊","SKYLIGHT","迎着凝晖楼下潜，从北区冲向湖边，越过六处断桥。","广场穿行"},
 {18,0,0,0,0,0,0,0,0,0,"穿星长廊","穿星长廊","STAR TUNNEL","隧道里连续加速，出洞起飞。北侧长直道飞越 168 米。","连续增压"},
 {19,0,0,0,0,0,0,0,0,0,"南湖水镜","南湖水镜","WATER MIRROR","潜入湖底 24 米，在鱼群下穿过弧形玻璃管，出水后飞过北区。","玻璃潜航"},
 {20,0,0,0,0,0,0,0,0,0,"天台破窗","天台破窗","ROOFTOP","起跳时速达到 160 进二层，达到 245 进三层。对准发光窗框。","分层着陆"},
 {21,0,0,0,0,0,0,0,0,0,"云端空运","云端空运","AIRLIFT","从尾舱驶入运输机，越过南门，从机鼻冲向第二段断桥。","空中接驳"},
 {22,0,0,0,0,0,0,0,0,0,"鲸落深蓝","鲸落深蓝","DEEP BLUE","下潜 43 米，穿越 2.64 公里玻璃长廊。出海后飞过教学区。","深海远征"},
 {23,0,0,0,0,0,0,0,0,0,"空降先导","空降先导","PATHFINDER","追上运载机，飞出尾舱，在泥地上接住一次长达 169 米的飞跃。","荒原空运"},
 {24,0,0,0,0,0,0,0,0,0,"风暴走廊","风暴走廊","MONSOON","在峡谷中连续切弯，沿着机场灯带冲上补给线。","雨夜补给"},
 {25,0,0,0,0,0,0,0,0,0,"云岭逆流","云岭逆流","UPSTREAM","沿山洪向上爬升 152 米，越过十处塌方，冲下山脊。","盘山救援"},
 {26,0,0,0,0,0,0,0,0,0,"星火艺夜","星火艺夜","ART NIGHT","穿过光幕与星弧，从体育场飞越凝晖楼前的舞台。","科技文化艺术节"},
};
static_assert(size(localRoads)==originalRoutes);
constexpr auto events=[](){
 array<Event,size(itinerary)> result{};
 for(int i=0;i<int(result.size());i++){
  result[i]=itinerary[i];result[i].route=originalRoutes+i;result[i].car=gt(itinerary[i].car);
 }
 return result;
}();
constexpr bool consistent(){
 for(int i=0;i<int(size(events));i++)
  if(baseCircuit(events[i].route)!=itinerary[i].route||!isGT(events[i].car))return false;
 return size(events)==size(series32);
}
static_assert(consistent());
const Event& map33(int id){return newVenue(id)?events[id-originalRoutes]:localRoads[clamp(id,0,originalRoutes-1)];}
constexpr int groups33[][9]={{0,1,2,3,4,5,6,7,8},{9,10,11,12,13,14},{15,16,17,18,26},{19,20,21,22,23,24,25},
 {27,28,29,30,31,32,33,34},{35,36,37,38,39,40,41,42}};
constexpr int amount33[]={9,6,5,7,8,8};
constexpr const char* zoneName33[]={"南湖经典","六楼穿行","灯火隧道","特技远征","潮生港湾","越岭归灯"};
constexpr int zoneColour33[]={0x61eee0,0xffac65,0xffcf60,0x82c3fc,0x71eaba,0xf3a2c0};
constexpr int group33(int id){
 for(int z=0;z<6;z++)for(int j=0;j<amount33[z];j++)if(groups33[z][j]==id)return z;
 return -1;
}
constexpr int position33(int id){
 int z=group33(id);if(z<0)return 0;
 for(int j=0;j<amount33[z];j++)if(groups33[z][j]==id)return j;
 return 0;
}
constexpr bool allVisible33(){
 int count=0;
 for(int q:amount33)count+=q;
 for(int i=0;i<trackCount;i++)if(group33(i)<0)return false;
 return count==trackCount;
}
static_assert(allVisible33());
