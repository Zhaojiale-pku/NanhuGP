// 真实测绘场景按单图缓存。用分块包围球做视锥裁减，切图后销毁旧网格。
struct Relief22{
 int key=-1;GLuint vbo=0;
 struct Chunk{V p;float r;int a,n;};
 vector<Chunk> mesh;
 void load(int i){
  if(key==i)return;
  auto data=readFile<char>("survey22-"+to_string(i)+".bin");
  mesh.clear();size_t pos=0,offset=0;
  while(pos<data.size()){
   int n;V a,b;
   if(pos+28>data.size())throw runtime_error("relief bounds");
   memcpy(&n,data.data()+pos,4);memcpy(&a,data.data()+pos+4,12);memcpy(&b,data.data()+pos+16,12);pos+=28;
   if(n<4||n%4||pos+n*20ull>data.size())throw runtime_error("relief mesh");
   mesh.push_back({(a+b)*.5f,.5f*(b-a).len(),int(offset/20),n});
   memmove(data.data()+offset,data.data()+pos,n*20);pos+=n*20;offset+=n*20;
  }
  key=i;if(!vbo)glGenBuffers(1,&vbo);
  glBindBuffer(GL_ARRAY_BUFFER,vbo);glBufferData(GL_ARRAY_BUFFER,offset,data.data(),GL_STATIC_DRAW);glBindBuffer(GL_ARRAY_BUFFER,0);
  report<<"relief "<<i<<" quads "<<offset/80<<" chunks "<<mesh.size()<<endl;
 }
 void draw(V r,V u,float w,float h){
  if(!fieldMap()&&!eraPage)return;
  load(may22?11:eraPage?ride:course-15);
  glBindBuffer(GL_ARRAY_BUFFER,vbo);glVertexPointer(3,GL_FLOAT,20,0);glNormalPointer(GL_BYTE,20,(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,20,(void*)16);
  glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
  for(auto &b:mesh){
   V d=b.p-eye;float z=d.dot(view);
   if(z< -b.r||z-b.r>(may22?11800:1850)||abs(d.dot(r))>max(z,0.f)*w+2.75f*b.r||abs(d.dot(u))>max(0.f,z)*h+1.8f*b.r)continue;
   glDrawArrays(GL_QUADS,b.a,b.n);
  }
  glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glBindBuffer(GL_ARRAY_BUFFER,0);
 }
} relief22;
