"""南湖地面组。平面线形和下穿段分开定义，距离单位为米。"""
import numpy as np
from scipy.ndimage import gaussian_filter1d
from scipy.spatial import cKDTree

paths=[
# 南门出发，沿人工湖底折回，穿过食堂前的直道，再从广场下方返回外环。
[(-172,-156),(-76,-156),(22,-156),(123,-156),(223,-156),(321,-155),(383,-120),(391,-34),(366,15),(310,37),(232,41),(140,48),(47,56),(-46,56),(-142,48),(-197,17),(-188,-47),(-124,-69),(-36,-69),(56,-69),(150,-69),(236,-77),(279,-128),(264,-213),(189,-258),(92,-261),(-8,-261),(-106,-260),(-203,-249),(-254,-213),(-242,-171),(-172,-156)],
# 双对角线立体交叉。南湖路、东北宿舍区外环、两条对角隧道和西侧地面弧线。
[(-202,-194),(-116,-155),(-28,-113),(60,-71),(148,-29),(236,13),(323,55),(423,106),(411,180),(352,230),(259,240),(163,240),(68,240),(-20,240),(-93,224),(-127,172),(-106,112),(-29,60),(58,11),(145,-38),(232,-87),(319,-136),(380,-189),(378,-245),(309,-279),(217,-281),(118,-280),(21,-280),(-77,-280),(-172,-279),(-237,-259),(-242,-215),(-202,-194)],
# 凝晖楼正前方起步，穿越北区后环湖，经田径场和教学区地底，从西侧绕回广场。
[(0,-114),(0,-57),(0,4),(0,75),(0,149),(21,218),(95,244),(192,243),(285,242),(381,218),(420,159),(423,72),(418,-18),(415,-111),(385,-163),(303,-165),(240,-116),(183,-73),(100,-61),(15,-61),(-72,-61),(-151,-61),(-213,-83),(-248,-150),(-240,-223),(-180,-250),(-88,-250),(-20,-228),(0,-181),(0,-114)],
# 长廊型高速赛道，南北两端大直线接内层斜穿，连续增压带经长隧道直达起跳台。
[(-235,-263),(-121,-263),(-10,-263),(99,-263),(207,-263),(317,-263),(401,-244),(451,-176),(459,-77),(457,28),(455,134),(420,228),(338,271),(233,275),(122,275),(16,275),(-89,275),(-185,261),(-227,195),(-194,119),(-103,74),(-6,35),(92,-4),(191,-43),(279,-71),(336,-110),(318,-150),(230,-151),(121,-156),(12,-168),(-93,-168),(-184,-157),(-225,-102),(-213,-25),(-131,22),(-40,54),(50,88),(144,124),(224,154),(334,135),(352,76),(307,39),(226,41),(121,48),(14,53),(-95,55),(-199,54),(-280,23),(-319,-54),(-319,-150),(-304,-230),(-235,-263)]
]
def path(level):return np.array([(*pt,1.1) for pt in paths[level-15]])
def inspect(level):
 from scipy.interpolate import CubicSpline
 ps=path(level)
 d=np.r_[0,np.cumsum(np.linalg.norm(np.diff(ps[:,:2],axis=0),axis=1))]
 f=CubicSpline(d,ps,bc_type='periodic')
 q=np.linspace(0,d[-1],40001);a=f(q)
 s=np.r_[0,np.cumsum(np.linalg.norm(np.diff(a[:,:2],axis=0),axis=1))]
 n=round(s[-1]);v=f(np.interp(np.arange(n),s,q))[:,:2];tree=cKDTree(v)
 print(level,n,list(np.interp(d,q,s).round().astype(int).tolist()))
 print('交叉',[(i,j) for i,p in enumerate(v) for j in tree.query_ball_point(p,.85) if 30<j-i<n-30][:8])
 print('最小半径',1/max(np.linalg.norm(np.diff(v,n=2,axis=0),axis=1)))
if __name__=='__main__':
 for i in range(15,19):inspect(i)

# 洞口里程、洞底标高与敞开式引道。中心段可进一步下潜，允许双层下穿。
bores=[
 [(526,732,-12),(1370,1969,-12)],
 [(185,537,-12),(1408,1832,-12)],
 [(93,313,-12),(1280,1715,-17)],
 [(118,425,-12),(1985,2460,-12),(4500,4650,-12)]]
jumps=[
 [(129,83),(847,89),(1119,54),(2109,129),(2344,65)],
 [(73,46),(630,60),(868,122),(1144,61),(1920,48),(2215,148),(2460,82)],
 [(429,125),(645,62),(862,91),(1119,52),(1830,68),(2001,75)],
 [(524,138),(841,90),(1158,103),(1361,168),(1660,70),(2735,143),(2960,64),(3595,73),(4030,74),(4336,62)]]
# 触发线后的一段距离是烟花发射区。允许从反向驶过。
firelines=[[39,784,1024,1997,2287],[33,604,818,1080,1864,2138,2381],[352,587,783,1075,1780,1935],[448,759,1083,1281,1570,2620,2864,3264,3895,4184]]
def design(level,dist,xyz,curve,bank):
 j=level-15;n=len(dist);xyz[:,2]=np.maximum(1.03,.61+7.7*np.abs(bank))
 def ease(t):
  t=np.clip(t,0.,1.);return t*t*(3-2*t)
 for a,b,z in bores[j]:
  m=ease((dist-a+62)/85)*ease((b+62-dist)/85)
  xyz[:,2]=xyz[:,2]*(1-m)+z*m
  bank*=1-.69*m
 if j==1:xyz[:,2]-=13.5*ease((dist-248)/98)*ease((506-dist)/98)
 if j==3:xyz[:,2]+=32*ease((dist-3177)/169)*ease((3977-dist)/137)
 spans=[(a,b,round(b*.093,2)) for a,b in jumps[j]]
 pads=[(a-29,[0,0,2.1,-2.1][k%4]) for k,(a,b,h) in enumerate(spans)]
 extra=[[48,340,522,640,775,1004,1477,1650,1790,2001,2279],
 [139,267,365,453,812,1062,1455,1576,1719,2143,2394],
 [40,137,230,346,575,769,1359,1462,1580,1748,1946],
 [48,111,179,246,321,383,446,756,1014,1294,1591,2024,2114,2205,2312,2407,2626,2892,3275,3434,3521,3950,4224,4554,4641]][j]
 pads=sorted(pads+[(s,0) for s in extra])
 gates=[5]
 for k in range(1,5):
  opts=[i for i in range(int(n*(k*.2-.09)),int(n*(k*.2+.09))) if all(not a-38<i<a+b+19 for a,b,_ in spans) and all(not a-12<i<b+12 for a,b,_ in bores[j]) and all(abs(i-s)>12 for s,_ in pads)]
  if not opts:opts=[i for i in range(50,n-45) if all(not a-38<i<a+b+19 for a,b,_ in spans) and all(not a-18<i<b+18 for a,b,_ in bores[j]) and all(abs(i-s)>12 for s,_ in pads)]
  gates.append(min(opts,key=lambda i:abs(i-k*n/5)+abs(curve[i])*1100))
 assert all(v-u>75 for u,v in zip(gates,gates[1:]))
 return [],[],spans,gates,pads
def save(level,prefix):
 j=level-15
 with open('data/'+prefix+'show.txt','w') as out:
  print(len(bores[j]),len(firelines[j]),file=out)
  for a,b,z in bores[j]:print(a,b,file=out)
  print(*firelines[j],file=out)

# 大地面由少数跨校三角形组成，只在两侧敞开引道和洞口处细分、挖空。
def cutground(verts,colors,xyz,clearance=8.45,width=8.08):
 pts=xyz[(xyz[:,2]<.95)&(xyz[:,2]>-13.7)]
 tree=cKDTree(pts[:,:2])
 ix=np.where(verts[:,:,2].min(axis=1)<.52)[0]
 keep=np.ones(len(verts),bool);keep[ix]=False
 vs=[verts[keep]];cs=[colors[keep]]
 p=verts[ix];c=colors[ix]
 for depth in range(18):
  if not len(p):break
  ctr=p.mean(axis=1)
  rad=np.max(np.linalg.norm(p-ctr[:,None],axis=2),axis=1)
  dist,idx=tree.query(ctr[:,:2],workers=6)
  dz=ctr[:,2]-pts[idx,2]
  outside=(dist>width+rad)|(dz<-.7-1.5*rad)|(dz>clearance+1.5*rad)
  vs.append(p[outside]);cs.append(c[outside])
  inside=(dist+rad<=width)&(dz>-.7+1.5*rad)&(dz<clearance-1.5*rad)
  need=(~outside)&(~inside)&(rad>.42)
  if depth==17:break
  a,b,d=p[need].transpose(1,0,2)
  ab,ad,bd=(a+b)*.5,(a+d)*.5,(b+d)*.5
  p=np.array([[a,ab,ad],[ab,b,bd],[ad,bd,d],[ab,bd,ad]]).transpose(0,2,1,3).reshape(-1,3,3)
  c=np.tile(c[need],(4,1))
 return np.concatenate(vs),np.concatenate(cs)
def build(level,xyz,P,strip,face,rgb):
 # 内衬、拱肋、背槽和两端门楣跟随每米的局部横坡。
 palette=[('10e5ff','2069ef'),('ff4d86','892fee'),('ffb347','ec4c26'),('76ffcc','176ffd')]
 for m,(a,b,_) in enumerate(bores[level-15]):
  ice,blue=palette[(level-15+m)%4]
  hx=rgb(ice,13);edge=rgb(blue,13);white=rgb('fff8e4',13)
  for i in range(a-68,b+68):
   if i<0:continue
   inner=a<=i<b
   for side in (-1,1):
    if not inner:
     za=max(.92,.52-xyz[i,2]);zb=max(.92,.52-xyz[i+1,2])
     face(P(i,side*7.57,-.69),P(i+1,side*7.57,-.69),P(i+1,side*7.57,zb),P(i,side*7.57,za),'475465')
     face(P(i,side*7.57,za),P(i+1,side*7.57,zb),P(i+1,side*9.1,zb),P(i,side*9.1,za),'788390')
     strip(i,7.5*side,7.5*side,.86,edge,1.)
     continue
    bay=(i-a)%12
    pipe='313c56' if bay else '171f2d'
    strip(i,7.68*side,7.68*side,-.73,'4b5967' if bay else pipe,4.4)
    strip(i,7.68*side,6.4*side,4.4,pipe,6.54)
    strip(i,6.4*side,4.1*side,6.54,'485269',7.85)
    strip(i,4.1*side,0,7.85,'26344c' if bay else '141f2b',8.14)
    for x,y,h,w,k in [(7.53,7.53,3.66,3.85,edge),(7.51,7.51,4.03,4.1,white),(5.6,5.14,6.94,7.22,white if bay<9 else pipe),(1.91,1.74,7.93,7.94,hx),(3.7,3.44,7.78,7.81,blue)]:
     strip(i,x*side,y*side,h,k,w)
    if bay==0 or i in (a,b-1):
     strip(i,7.46*side,6.2*side,4.31,hx,6.37)
     strip(i,6.2*side,4.02*side,6.37,hx,7.63)
     strip(i,4.02*side,0,7.63,edge,7.93)
    if (i-a)%48 in (0,1,2,3):strip(i,side*7.59,side*7.59,1.,'ebba40',3.43)
  for i in (a,b):
   # 拱面从车道外侧连到地面，双面均可从反向穿过。
   h=max(8.78,1.14-xyz[i,2])
   for s in [-1,1]:
    for x,y,z,w in [(0,4.1,8.14,7.85),(4.1,6.4,7.85,6.54),(6.4,7.68,6.54,4.4)]:
     face(P(i,s*x,z),P(i,s*y,w),P(i,s*y,h),P(i,s*x,h),'253454')
     face(P(i,s*x,z),P(i,s*y,w),P(i,s*y,w+.24),P(i,s*x,z+.24),hx)
    face(P(i,s*7.68,-.5),P(i,s*10,-.5),P(i,s*10,h),P(i,s*7.68,h),'53657d')
    face(P(i,s*7.72,.7),P(i,s*8.08,.7),P(i,s*8.08,h),P(i,s*7.72,h),hx)
