# 场景按 48 米网格分块，光照用的深度与遮蔽图单独烘焙
from track import *
from math import pi,cos,sin,sqrt
import random,struct
rng=random.Random(42);U=rng.uniform
triangles=[];inks=[]
def rgb(color,tag=0):
 if isinstance(color,str):return (*bytes.fromhex(color),tag)
 return color
def face(a,b,c,d,col):
 triangles.extend([(a,b,c),(a,c,d)]);inks.extend([rgb(col)]*2)
def box(p,dx,dy,dz,col):
 x,y,z=p; a=dx/2;b=dy/2;h=z+dz
 A=(x-a,y-b,z);B=(x+a,y-b,z);C=(x+a,y+b,z);D=(x-a,y+b,z)
 E=(*A[:2],h);F=(*B[:2],h);G=(*C[:2],h);H=(*D[:2],h)
 for t in [(A,B,F,E),(B,C,G,F),(C,D,H,G),(D,A,E,H),(E,F,G,H)]:face(*t,col)
def P(i,r=0,z=0):
 i%=N
 x,y,h=xyz[i]
 return (x+r*right[i,0],y+r*right[i,1],h+bank[i]*r+z)
def strip(i,a,b,z,col,zz=None):
 if zz is None:zz=z
 face(P(i,a,z),P(i,b,zz),P(i+1,b,zz),P(i+1,a,z),col)
def marker(i,r,v,h,c):
 face(P(i,r-.078,v),P(i,r+.078,v),P(i,r+.078,h),P(i,r-.078,h),c)
def gap(i):return any(q<=i<q+b for q,b,c in spans) if level>=2 else fly and any(q<=i<q+29 for q in jumps)
def hall(i):return (level==26 and 1020<i<1120) or (19<=level<23 and special20.regions[level-19][0]-40<i<special20.regions[level-19][1]+10) or (15<=level<19 and any(a-18<i<b+18 for a,b,z in underpass.bores[level-15])) or (level>=9 and any(a-6<=i<=b+6 for a,b in zip(panes[::2],panes[1::2]))) or (fly and (81<=i<=191 or 505<=i<=615)) or (level==5 and any(a-6<=i<=a+108 for a in panes[::6]))
navy='1c2835';lime=rgb('cefa3e',5);red='e0372f';white='f6f6ea';silver='8895a1';black='152132'
if level>=2:
 lime=rgb(['38f9cb','54cfff','ff942a','4afffd','ffe43d','4affad','c684ff','ffd369','7df9d3','8ee8ff','ff7456','90ff42','ffad42','30eaff','f875d8','ffb940','5cffe4'][(level-2)%17],13)
 red=['d83538','1957a4','e26221','dc296c','dd3030','089d89','903abb','bf2936','1d876c','256daa','b02816','037567','ad3153','1078aa','c74098','d5522d','018896'][(level-2)%17]
 navy=['112133','161939','301b24','171534','24202a','0c2833','211742','2c222a','142e31','142a43','211831','0f213a','202139','0c2342','281f40','2c1f29','0b2441'][(level-2)%17]
for i in range(N):
 if gap(i) or (19<=level<23 and special20.hidden(level,i)):continue
 jump=min((q-i for q in jumps),key=abs)
 strip(i,-7.2,7.2,0,rgb('444950',7))
 strip(i,7.6,-7.6,-.73,'596575')
 for s in [-1,1]:
  strip(i,7.2*s,7.58*s,0,navy)
  strip(i,7.46*s,7.46*s,-.74,'818892',.07)
  strip(i,6.01*s,6.175*s,.012,white)
  strip(i,6.21*s,6.96*s,.014,red if (i//3)%2 else white,.076)
  strip(i,6.96*s,7.09*s,.072,navy,.005)
  k=navy if i%24<18 else 'e3e8e1'
  strip(i,7.12*s,7.12*s,0,k,.84)
  strip(i,7.48*s,7.48*s,0,k,.84)
  strip(i,7.12*s,7.48*s,.84,'c6cbd1')
  strip(i,7.105*s,7.105*s,.56,lime if i%24<18 else navy,.67)
  if i%4==0:marker(i,7.04*s,.12,.85,silver)
  if i%10==0:strip(i,5.72*s,5.94*s,.019,lime if 0<jump<42 else white)
  if i%6==0 and curve[i]*s<-.013 and not(level>=15 and hall(i)):
   # 斜向赛道的连续发光弯道提示
   def sign(x,z,depth=0):
    val=np.array(P(i,s*(7.76-x*.61-depth),z))
    val[:2]+=t[i]*(x*.79-depth)
    return val
   face(sign(-1.8,.88),sign(1.8,.88),sign(1.8,2.66),sign(-1.8,2.66),navy)
   for m in (-.65,.75):
    for l in [-1,1]:
     def ch(x,z):return sign(-x,z,.055)
     face(ch(m-.79,1.76),ch(m-.21,1.76),ch(m+.49,1.76+l*.68),ch(m-.09,1.76+l*.68),lime)
   marker(i,7.45*s,.7,1.23,silver)

  if level<2 and s==1 and 2<jump<34 and i%6<2:
   for r in [0,3.42]:
    face(P(i,r-1.38,.025),P(i+1,r-1.38,.025),P(i+3,r,.025),P(i+2,r,.025),lime)
    face(P(i,r+1.38,.025),P(i+1,r+1.38,.025),P(i+3,r,.025),P(i+2,r,.025),lime)

 if 0<i<4:
  for k in range(-12,12):strip(i,k*.5,k*.5+.5,.024,white if (k+i)%2 else '171c24')
 if i>N-43 and (N-i)%7==0:
  r=2.48*(-1 if (N-i)%14 else 1)
  strip(i,r-1.38,r+1.38,.018,white)
 if level>=9 and xyz[i,2]<2.2 and i%12 in (0,1,2):
  strip(i,-.062,.062,.019,'ead9b2')
 if not hall(i) and i%21==0 and xyz[i,2]>1.6:
  x,y,h=xyz[i]
  low=tree.query_ball_point([x,y],15)
  if not any(xyz[j,2]<h-4 for j in low):
   box((x,y,-.45),2.34,2.34,h-.4,'a8acac')
   box((x,y,h-1.84),3.56,3.56,1.13,'73818c')
# 凌空快线的两座桥塔分立在最长断口两侧，斜拉索跟随曲线，空出飞行走廊。
if level==3:
 def beam(p,q,r,c):
  p=np.array(p);q=np.array(q);v=q-p;v=v/np.linalg.norm(v)
  x=np.cross(v,[0,1,0]);x*=r/np.linalg.norm(x);y=np.cross(v,x)
  for a,b in zip([x,y,-x,-y],[y,-x,-y,x]):
   face(p+a,p+b,q+b,q+a,c)
 for end,sense in [(1596,-1),(1743,1)]:
  for side in (-1,1):
   foot=P(end,side*8,-1.8);apex=P(end,side*11.3,28)
   beam(foot,apex,1.35,'d1d6d6')
   beam(P(end+1,side*8.12,.5),P(end+1,side*11.65,27.8),.27,lime)
   for j in range(8):
    beam(P(end,side*11,27-j*.48),P(end+sense*(6+j*5),side*7.62,.36),.112,'c2ccd4')
   for j in range(4):beam(P(end,side*11,25-j*.53),P(end-sense*(9+19*j),side*9.6,-1.1),.102,'97b6c7')
   for j in range(143):beam(P(1598+j,side*9.6,-1.1),P(1599+j,side*9.6,-1.1),.29,navy)
# 起跑龙门和分段计时架
if level<2:arches=[5,214,404,667,861] if fly else [5,534,1024,1662,2270]
else:
 # 起跳端补钢梁断面、灯带、导向标、减速距离线。交叉处避开上层桥面。
 for start,distance,h in spans:
  for k in [start,start+distance]:
   face(P(k,-7.48,-.73),P(k,7.48,-.73),P(k,7.48,0),P(k,-7.48,0),navy)
   for t0 in range(-7,7,2):
    face(P(k,t0,-.68),P(k,t0+.77,-.68),P(k,t0+1.35,-.06),P(k,t0+.58,-.06),lime)
  for k in [start-3,start-1,start+distance,start+distance+2]:
   strip(k,-7.05,7.05,.026,lime if k%2 else white)
  for side in [-1,1]:
   for j in range(6):
    i=start-3-3*j
    marker(i,side*7.15,.82,1.46+.39*(5-j),lime)
  for k in range(start+distance,start+distance+16,2):
   for side in [-1,1]:strip(k,side*4.9,side*5.52,.022,lime)
 # 高空赛道增加门式桁架，连续弯加入交错暖光顶棚。
 for first,last,every in {2:[(1803,1865,11)],3:[(20,117,13),(804+54,890,10),(1772,1849,11),(2312,2400,13)],4:[(238,320,7),(458,535,9),(883,983,7),(1770,1898,8)],5:[(209,255,8),(885,918,8),(1125,1145,7),(1714,1789,12)],6:[(45,340,24),(1660,1713,14),(3530,3595,9)],7:[(31,76,7),(606,669,7),(1780,1818,6)],8:[(55,98,7),(494,516,7),(2130,2148,6)]}.get(level,[]):
  for i in range(first,last,every):
   if gap(i) or gap(i+1):continue
   for side in [-1,1]:
    for l,w,z in [(7.43,.43,0),(7.18,.07,.23)]:
     face(P(i,l*side,.82),P(i,(l+w)*side,.82),P(i,(l+w)*side,7.3-z),P(i,l*side,7.3-z),navy if z==0 else lime)
    face(P(i,side*7.42,4.55),P(i,side*5,7.12),P(i,side*4.63,7.12),P(i,side*7.42,4.13),navy)
    strip(i,side*7.34,side*7.34,.88,navy,7.34)
   strip(i,-7.86,7.86,7.32,navy)
   face(P(i,-7.81,7.26),P(i,7.81,7.26),P(i,7.81,7.85),P(i,-7.81,7.85),navy)
   strip(i,-5.62,5.62,7.258,lime)
   if level==4:
    for t0 in range(i,i+every):
     for side in [-1,1]:strip(t0,side*7.62,side*5.86,7.45,navy)
 for i,x in pads:
  for k in range(i-6,i+5):
   strip(k,x-2.32,x+2.32,.025,navy)
   for side in [-1,1]:strip(k,x+2.23*side,x+2.32*side,.033,lime)
  for k in range(i-6,i+4,2):
   for side in [-1,1]:
    face(P(k,x+2.1*side,.042),P(k+1,x+2.1*side,.042),P(k+2,x,.042),P(k+1,x,.042),lime)
if level==26:pass
elif level>=19:special20.build(level,xyz,P,strip,face,rgb,box)
elif level>=15:underpass.build(level,xyz,P,strip,face,rgb)
if level==14:
 # 弯前制动标记、起漂区和弯心红白路肩。窗口以连续高曲率段的起点为基准。
 from scipy.ndimage import label
 ids,n=label(np.abs(curve)>.034)
 for q in range(1,n+1):
  group=np.flatnonzero(ids==q)
  if abs(curve[group].sum())<2.5:continue
  a=group[0];sgn=int(np.sign(curve[a]))
  for i in (a-59,a-45,a-34):
   for side in [-1,1]:strip(i,side*4.08,side*5.94,.027,rgb('ff7028',13))
  for i in range(a-12,a-3):
   for side in [-1,1]:
    strip(i,side*5.56,side*5.99,.034,rgb('37f1ec',13))
    if i%2:strip(i,side*4.85,side*5.47,.036,rgb('37f1ec',13))
  for i in group[8:-8]:
   strip(i,sgn*5.63,sgn*6.02,.026,white if (i//2)%2 else red)
for i in arches:
 if level==22 and hall(i):continue
 for s in [-1,1]:
  for a,b in [(6.83,7.3),(7.3,7.72)]:
   face(P(i,s*a,.03),P(i,s*b,.03),P(i,s*b,6.55),P(i,s*a,6.55),black if a<7 else lime)
  strip(i,7.15*s,7.15*s,.1,black,6.5)
 for m in range(3):strip(i+m,-7.72,7.72,5.2,navy)
 for j in (i,i+3):
  face(P(j,-7.8,5.19),P(j,7.8,5.19),P(j,7.8,6.94),P(j,-7.8,6.94),navy)
  face(P(j,-7.8,6.94),P(j,7.8,6.94),P(j,7.8,7.07),P(j,-7.8,7.07),lime)
# 绿化按原有树位抽取，简化叶簇；排除与路面、桥梁冲突的树木
from grove import grow
for a,b,z,c,d,h,cedar in np.loadtxt('src/plants.txt'):
 x=(a+c)/2;y=(b+d)/2;r=(c-a)*.364
 if h-z<2.2 or r>8 or (338<x<414 and -141<y<22):continue
 if any(xyz[j,2]<h+r*.56+1.7 for j in tree.query_ball_point([x,y],8.5+r*1.4)):continue
 grow(face,rng,x,y,z,r,h,cedar)
if 9<=level<15:
 from teaching import furnish
 furnish(box,rgb,level)
if fly or level==5:
 from portals import halls
 halls(box,rgb,pulse.lanes if level==5 else (110,-117))
# 广场花灌木和绿篱，沿用原工程的树池坐标。叶簇与胸高处枝叶分别着色。
small=random.Random(11)
def shrub(x,y,r,h,red=False):
 if any(xyz[j,2]<h+1.3 for j in tree.query_ball_point([x,y],8+r)):return
 for j in range(26):
  a=j*2.4;u=small.uniform(.06,.74);dx=cos(a);dy=sin(a)
  height=h*(1.12-.44*u)*small.uniform(.8,1.24)
  def corner(w,v):
   return x+r*((u+.31*v)*dx+w*dy),y+r*((u+.31*v)*dy-w*dx),.05+height*v
  c=small.uniform(.71,1.07)
  leaf=(206,65,80) if red else (115,137,111)
  face(corner(-.65,0),corner(.65,0),corner(.65,1),corner(-.65,1),tuple(int(c*b) for b in leaf)+(22+j%2,))
for a,b,z,c,d,h,cedar in np.loadtxt('src/plants.txt'):
 if .5<h<1.1:shrub((a+c)/2,(b+d)/2,(c-a)*.51,h)
for side in (-1,1):
 for j in range(40):
  x=side*(15.9+j*.99);y=6.8-max(0,j-7)*.38
  if tree.query((x,y))[0]>9.6:
   box((x,y,-.04),1.02,3.26,.19,rgb('547543',2))
   shrub(x,y,1.1,1.86,j%6<=2)
   shrub(x,y-1.06,.52,.8,j%6>2)
# 东侧水面按旧平面图推算。保留既有道路，将其东段处理成临水赛道。
shore=[(341,21),(363,29),(390,23),(406,9),(412,-21),(415,-68),(413,-114),(399,-132),(376,-145),(345,-147),(338,-129),(340,-88),(335,-40)]
shoreStart=len(triangles)
water=(373,-65,.108)
for a,b in zip(shore,shore[1:]+shore[:1]):
 face(water,(*a,.108),(*b,.108),water,rgb('3f8899',15))
 for j in range(12):
  q=j/12;u=(j+1)/12
  def coast(f,v=0,z=.09):
   x=a[0]+(b[0]-a[0])*f;y=a[1]+(b[1]-a[1])*f
   return x+(x-373)*v,y+(y+65)*v,z
  face(coast(q),coast(u),coast(u,.043,.28),coast(q,.043,.28),'afa993')
  face(coast(q,.043,.28),coast(u,.043,.28),coast(u,.071,-.05),coast(q,.071,-.05),'829352')
  if j%4==0:
   x,y,z=coast(q,.117,0)
   if tree.query([x,y])[0]>12:
    grow(face,rng,x,y,0,2.8,7.9,False)
if level==18:
 # 湖岸和水面是在原校园外另外生成的，穿星长廊东侧出口也需切掉伸入路面的岸石。
 wet=np.asarray(triangles[shoreStart:],'f');inks0=np.asarray(inks[shoreStart:],'u1')
 # 保持树叶的两片三角形顺序。
 dry=inks0[:,3]>=22
 vv,cc=underpass.cutground(wet[~dry],inks0[~dry],xyz)
 triangles[shoreStart:]=list(vv)+list(wet[dry]);inks[shoreStart:]=list(cc)+list(inks0[dry])
# 赛道立柱、引导灯、钢制护栏
for i in range(N):
 if gap(i) or (19<=level<23 and special20.hidden(level,i)):continue
 for sign in (-1,1):
  if i%12==0:
   marker(i,6.992*sign,.39,.53,lime)
  if xyz[i,2]>4 or 180<i<700:
   strip(i,sign*7.36,sign*7.36,1.16,silver,1.22)
   if i%4==0:marker(i,7.35*sign,.83,1.23,silver)
  if not hall(i) and i%48==12 and ((i//48)%2==0)==(sign==1) and not any(-28<i-q<112 for q in jumps):
   x,y,z=P(i,sign*7.92)
   box((x,y,z-.67),.15,.15,6.76,navy)
   face(P(i,sign*7.92,5.96),P(i,sign*6.08,6.44),P(i,sign*6.08,6.57),P(i,sign*7.92,6.09),navy)
   xx,yy,zz=P(i,sign*6.31,6.42)
   box((xx,yy,zz),1.12,.49,.14,navy)
   box((xx,yy,zz-.038),.91,.43,.036,rgb('fffcce',5))
# 校外远景轮廓，作为城市背景
for j in range(380):
 a=j*2.4;v=U(445,790);x=68+v*cos(a);y=v*.84*sin(a)
 h=U(9,61);dx=U(12,36);dy=U(13,24)
 if level>=6 and tree.query([x,y])[0]<40:continue
 box((x,y,-3),dx,dy,h,rgb(rng.choice(['c3c2bc','a7b3b4','c1bcb1','bbc4c8']),8))
 box((x,y,h-3),dx*.6,dy*.6,2.26,'989da4')
 for j in range(4,int(h-3),10):
  box((x,y,j),dx+.38,dy+.38,.54,'d2cdc2')
for j in range(160):
 a=j*pi/80
 def hill(i,t):
  b=i*pi/80
  return (60+(680+120*t)*cos(b), (610+120*t)*sin(b),-6+t*(89+27*cos(b*13)+21*sin(7*b)+14*sin(32*b)))
 face(hill(j,0),hill(j+1,0),hill(j+1,1),hill(j,1),'455a61')
# 从赛道高点可见的校外街区，仅作为远景。
if level>=2:
 for axis in range(2):
  for offset in ([-340,-282,268,339] if axis else [-363,-285,454,538]):
   def lane(x,y,h):return (x,offset+y,h) if axis else (offset+y,x,h)
   for x in range(-410,492,11):
    face(lane(x,-7,.092),lane(x+11,-7,.092),lane(x+11,7,.092),lane(x,7,.092),rgb('50535a',7))
    face(lane(x,-.16,.111),lane(x+5,-.16,.111),lane(x+5,.16,.111),lane(x,.16,.111),'e3dcc1')
    if x%3!=0:
     for side in (-1,1):
      if abs(x)<238 or axis:
       treeX,treeY,_=lane(x,side*10,0)
       if -310<treeX<425 and -350<treeY<364 and (level<12 or tree.query([treeX,treeY])[0]>12):
        grow(face,rng,treeX,treeY,0,2.16,6.4,False)
A=np.fromfile('src/campus.raw','f').reshape(-1,10)
verts=A[:,:9].reshape(-1,3,3)
colors=A[:,9:].view('u1').reshape(-1,4)
if fly or level==5:
 from portals import carve
 verts,colors=carve(verts,colors,pulse.lanes if level==5 else (110,-117))
if 9<=level<15:
 from teaching import cut
 verts,colors=cut(verts,colors,level)
# 剔除赛道内的柱子、草台和遮挡物
ctr=verts.mean(axis=1);keep=np.ones(len(ctr),bool)
for start in range(0,len(ctr),100000):
 v=ctr[start:start+100000]
 dis,idx=tree.query(v[:,:2],workers=4)
 dz=v[:,2]-xyz[idx,2]
 erase=(dis<8.32)&(dz> -1.2)&(dz<10.9)&(v[:,2]>.18)
 # 从近处同时检查顶点，避免细长物体只有一端进入行车空间
 select=np.where((dis<16)&(v[:,2]>.12))[0]
 for j in range(3):
  u=verts[start+select,j];dd,ii=tree.query(u[:,:2],workers=4)
  diffz=u[:,2]-xyz[ii,2]
  erase[select]|=(dd<7.72)&(diffz>-1)&(diffz<10.4)&(u[:,2]>.2)
 if level<9:erase|=(abs(v[:,1]+136)<3.1)&(abs(v[:,0])<13)&(v[:,2]>.1)
 if level==5:
  for x in pulse.lanes:
   erase[(v[:,1]<-16)&(v[:,1]>-132)&(abs(v[:,0]-x)<14)]=False
 if fly:
  erase[(v[:,1]<-16)&(v[:,1]>-132)&(np.minimum(abs(v[:,0]-110),abs(v[:,0]+117))<14)]=False
 if 9<=level<15:
  for axis,c,a,b,tag in campus_run.sections[level-9]:
   j=int(axis=='y')
   erase[(v[:,j]>min(a,b)-3.25)&(v[:,j]<max(a,b)+3.25)&(abs(v[:,1-j]-c)<13)]=False
 if level>=15:erase&=v[:,2]>.49
 if level in (19,22):erase|=(dis<9.2)&(dz<12)&(dz>-.82)&(v[:,2]>.45)
 if level==20:erase|=(v[:,0]>75)&(v[:,0]<198)&(abs(v[:,1]+69)<26)&(v[:,2]>1)
 keep[start:start+len(v)]=~erase
cutV,cutC=underpass.cutground(verts[keep],colors[keep],xyz,11.8,8.85) if level in (19,22) else underpass.cutground(verts[keep],colors[keep],xyz) if level in (15,16,17,18,19) else (verts[keep],colors[keep])
geom=np.concatenate([cutV,np.asarray(triangles,'f')])
col=np.concatenate([cutC,np.asarray(inks,'u1')])
# 对游戏中难以辨认的亚厘米细部做裁减
m=np.cross(geom[:,1]-geom[:,0],geom[:,2]-geom[:,0]);ar=np.linalg.norm(m,axis=1)
valid=(ar>.00089)|((col[:,3]==5)&(ar>.000006))
corners=np.cumsum((col[:,3]>=22)&(col[:,3]<26))%2
corners=corners[valid]
geom=geom[valid];col=col[valid];m=m[valid]/ar[valid,None]
key=np.floor(geom.mean(axis=1)[:,:2]/48).astype('i')
key=key[:,0]*128+key[:,1]
ix=np.argsort(key,kind='stable');at=np.r_[0,np.where(np.diff(key[ix]))[0]+1,len(ix)]
with open('data/'+prefix+'campus.bin','wb') as file:
 for i,j in zip(at,at[1:]):
  rows=ix[i:j];p=geom[rows]
  file.write(struct.pack('I6f',len(rows)*3,*p.min(axis=(0,1)),*p.max(axis=(0,1))))
  buf=np.empty((len(rows),3,5),'f');buf[:,:,:3]=p
  buf[:,:,3:4].view('i1')[:,:,:3]=np.round(m[rows,None,:]*126)
  buf[:,:,3:4].view('i1')[:,:,3]=0
  buf[:,:,4:5].view('u1')[:]=col[rows,None,:]
  mask=(col[rows,3]>=22)&(col[rows,3]<26)
  # 法线的前两个分量存枝梢局部坐标
  uv=np.array([[[-127,-127],[127,127],[-127,127]],[[-127,-127],[127,-127],[127,127]]],'i1')
  buf[:,:,3:4].view('i1')[mask,:,:2]=uv[corners[rows[mask]]]
  buf.tofile(file)
print('三角形',len(geom),'分块',len(at)-1,'避让',sum(~keep))
