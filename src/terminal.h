// 门架文字、侧屏和仪表共享同一套色调。只在环境变化时换色，兼容个人回放。
struct TerminalInk{int main,code,speed,edge;};
int inkMix(int a,int b,float s){
 int out=0;
 for(int shift:{0,8,16})out|=int(roundf(mix((a>>shift)&255,(b>>shift)&255,s)))<<shift;
 return out;
}
TerminalInk terminal(){
 int hour=activeHour(),sky=activeSky(),part=activeSeason();
 const int seasons[]={0x65ff9b,0x12edff,0xff9339,0xaca4ff};
 const int daylight[]={0xbda1ff,0xffaa66,0x68faff,0xb2ff45,0xff70b4,0x24ffae};
 const int speed[]={0x6ff7ff,0x55ffeb,0xf2ff80,0x73eaff,0xffcb63,0x84efff};
 const int contrast[]={0x5ff7e2,0xc3ecff,0xffc65a,0xffbd38,0xff7750,0xffaf47};
 const int detail[]={0x90dfff,0x87ffac,0x6dffff,0x94ffde,0xffe58b,0x67ffcc};
 int hue=inkMix(daylight[hour],seasons[part],.43f);
 int lead=inkMix(hue,contrast[sky],sky>=2?.67f:sky==1?.28f:.06f);
 int aux=inkMix(speed[hour],detail[sky],sky>=2?.82f:.26f);
 int code=inkMix(inkMix(0xdaf9ff,seasons[part],.32f),detail[sky],.28f);
 if(hour==5||hour==0){lead=inkMix(lead,0x101625,.086f);code=inkMix(code,0x101625,.103f);}
 return {lead,code,aux,inkMix(lead,0x04121c,.69f)};
}
