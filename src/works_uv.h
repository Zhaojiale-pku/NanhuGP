R"gl(
// 两个独立门面、俯视面和前后端，坐标取造型局部米制位置。
// 纹理在上传前预乘覆盖率，跨级滤波时白色车号不会渗黑边。
vec3 worksDye102(sampler2D decal, vec3 dye, int tag, vec3 v){
 vec2 uv;
 if(tag==31)uv=vec2(36.+952.*v.x,1668.+57.*(1.-v.y))/2048.;
 else if(tag==36)uv=vec2(.5+sign(v.x)*v.y*.2,((v.x>0.?0.:448.)+448.*clamp(1.-v.z/1.12,.005,.995))/2048.);
 else if(tag==37)uv=vec2(.5+v.y*.2,(896.+768.*(.5+v.x/2.2))/2048.);
 else uv=vec2((tag==38?.5-v.x/2.3:1.5+v.x/2.3)*.5,(1664.+384.*clamp(1.-v.z/1.12,.005,.995))/2048.);
 vec4 layer=texture(decal,uv);
 return dye*(1.-layer.a)+layer.rgb;
}
)gl"
