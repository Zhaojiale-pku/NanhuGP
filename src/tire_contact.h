R"gl(
// 轴心为模型本地米制坐标。接触核比底盘软影收得快，腾空时不能跟车漂在高架上。
uniform vec3 axles101[12];
float tireOcclusion101(vec2 xy,vec3 shape,vec3 rear,vec3 front,float separation){
 if(separation>2.8||abs(xy.y)>shape.y+2.3||abs(xy.x)>shape.x+1.75)return 0.;
 float gap=max(separation-.018,0.);
 vec2 edge=max(abs(xy)-shape.xy*vec2(.78,.81),vec2(0.));
 float d2=dot(edge,edge);
 float penumbra=exp(-d2/(.45+.35*gap))*.34;
 float body=exp(-d2/(.091+.14*gap))*.48;
 vec3 axle=xy.y>0.?front:rear;
 vec2 q=vec2(abs(xy.x)-axle.x,xy.y-axle.y);
 vec2 rim=q/vec2(.15+axle.z*.39,.295);
 vec2 patchEdge=max(abs(q)-vec2(.39*axle.z,.051),vec2(0.));
 float tire=.45*exp(-dot(rim,rim))+.55*exp(-dot(patchEdge,patchEdge)/.0053);
 float under=(penumbra+body)*exp(-1.54*gap);
 return min(.979,under+(1.-under*.73)*tire*exp(-10.*gap));
}
)gl"
