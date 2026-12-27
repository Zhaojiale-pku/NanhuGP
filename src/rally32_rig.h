// 发行候选的车身、四轮、透明车窗和制动钳。无旧剧情网格及公共汽车着色器依赖。
struct RallyRig32{
 GLuint buf=0;
 array<pair<int,int>,4> part{};
 void init(string name){
  if(buf)return;
  auto mesh=readFile<unsigned char>(name);
  size_t cursor=0,used=0;
  for(auto& [begin,count]:part){
   if(cursor+4>mesh.size())Guard31::invalid(name,"拉力车部件表被截断");
   memcpy(&count,mesh.data()+cursor,4);cursor+=4;
   if(count<4||count%4||count>2000000||count>(mesh.size()-cursor)/20)Guard31::invalid(name,"拉力车部件长度无效");
   for(int i=0;i<count;i++){
    V p;memcpy(&p,mesh.data()+cursor+i*20,12);
    if(!isfinite(p.x)||!isfinite(p.y)||!isfinite(p.z)||max({abs(p.x),abs(p.y),abs(p.z)})>2.6f)
     Guard31::invalid(name,"拉力车顶点越界");
   }
   begin=int(used/20);
   memmove(mesh.data()+used,mesh.data()+cursor,20ull*count);
   cursor+=20ull*count;used+=20ull*count;
  }
  if(cursor!=mesh.size())Guard31::invalid(name,"拉力车与程序版本不符");
  glGenBuffers(1,&buf);glBindBuffer(GL_ARRAY_BUFFER,buf);
  glBufferData(GL_ARRAY_BUFFER,used,mesh.data(),GL_STATIC_DRAW);glBindBuffer(GL_ARRAY_BUFFER,0);
  Guard31::glCheck("拉力车模型");
 }
 void begin(){
  glBindBuffer(GL_ARRAY_BUFFER,buf);
  glVertexPointer(3,GL_FLOAT,20,0);glNormalPointer(GL_BYTE,20,(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,20,(void*)16);
  glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
 }
 void at(int id,V){
  auto [first,n]=part.at(id);glDrawArrays(GL_QUADS,first,n);
  if(!id){
   // 透明窗在座舱与笼架之后绘制，车窗不改写深度，保留原有影车透明度。
   glPushAttrib(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
   glEnable(GL_BLEND);glDepthMask(false);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
   glDrawArrays(GL_QUADS,part[2].first,part[2].second);
   glPopAttrib();
  }
 }
 void wheel(float spin,int side){
  glScalef(1,side,1);
  at(3,{});glRotatef(spin/D,0,1,0);at(1,{});
 }
 void end(){
  glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glDisableClientState(GL_COLOR_ARRAY);
  glBindBuffer(GL_ARRAY_BUFFER,0);
 }
} polo;
