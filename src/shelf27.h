// SS04 横断面。side 为临空侧。路肩、岩壁、救援判定、摄像机共享同一条渐变线。
struct Cut27{
 float start,end;int side;float high,depth;int tint;
};
constexpr Cut27 cuts27[]={
 {3650,4500,1,17,56,0x96654b},    // 红砂峡
 {7500,8580,1,34,165,0x766557},   // 冰湖上坡
 {9850,11000,-1,44,212,0x62616a}, // 分水岭
 {12220,13300,1,27,175,0x786353}, // 碎石垭口
 {15400,16320,-1,30,147,0x756965},// 阴坡
 {16480,17080,1,22,129,0x946f56}, // 出谷
 {19330,20400,1,16,60,0x8e735e},  // 水库
 {22400,23900,1,25,92,0x796858}   // 金岸
};
struct Shelf27{
 float w=0;int side=0,index=-1;
};
Shelf27 shelf27(float s){
 if(ss!=3)return {};
 int j=0;
 for(auto &k:cuts27){
  if(s<=k.start)break;
  if(s<k.end)return {ease(min(s-k.start,k.end-s)/86.f),k.side,j};
  ++j;
 }
 return {};
}
// 岩侧给碎石槽留宽，崖侧在路缘外有一米多的碎石路肩。
float lip27(float s,int side,Shelf27 c){
 return mix(half(s)*11/4.32f,half(s)+(c.side==side?1.18f:1.46f),c.w);
}
bool barrier27(float s,Shelf27 c){
 if(c.w<.86f)return false;
 return (c.index==6||c.index==0||c.index==4)
    &&sample(s).k*c.side<-.004f;
}

// 分段练习和长途成绩分开。每段留 45 m 起步区。终点在山口出口。
int practice27=-1;
bool practice(){return ss==3&&practice27>=0;}
float start27(){return practice()?cuts27[practice27].start-45:0;}
float goal27(){return practice()?cuts27[practice27].end:float(length);}
constexpr int focus27[][3]={{3896,4132,4342},{7721,8054,8272},{10071,10349,10614},{12416,12972,13176},
 {15710,15883,16138},{16645,16710,16906},{19614,19909,20165},{22612,23280,23468}};
