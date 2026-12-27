"""在 Blender 中建立封闭赛道、分离式轨道、列车及车站。保存工程后按引擎顶点布局导出。"""
import bpy,math,random,struct,os
from mathutils import Vector
from math import pi,sin,cos
from pathlib import Path
root=Path(__file__).resolve().parents[1]
data=root/'data'
rng=random.Random(612)
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.context.preferences.filepaths.save_version=0
scene=bpy.context.scene
scene.unit_settings.system='METRIC'
materials={}
def mat(rgb,kind):
 key=(rgb,kind)
 if key not in materials:
  m=bpy.data.materials.new('%06x / %d'%key)
  m.diffuse_color=tuple(((rgb>>j)&255)/255 for j in (16,8,0))+(1.,)
  m['rgb']=rgb;m['surface']=kind
  if kind==42:
   m.use_nodes=True;bs=m.node_tree.nodes.get('Principled BSDF')
   if bs:
    bs.inputs['Emission Color'].default_value=m.diffuse_color
    bs.inputs['Emission Strength'].default_value=2
  materials[key]=m
 return materials[key]
class Geo:
 def __init__(self):
  self.v=[];self.f=[];self.c=[]
 def face(self,vs,c,k=40):
  i=len(self.v);self.v.extend(vs);self.f.append(tuple(range(i,i+len(vs))));self.c.append((c,k))
 def box(self,x,y,z,w,l,h,c,k=40):
  vs=[(x+a*w/2,y+b*l/2,z+d*h/2) for a,b,d in [(-1,-1,-1),(1,-1,-1),(1,1,-1),(-1,1,-1),(-1,-1,1),(1,-1,1),(1,1,1),(-1,1,1)]]
  for ix in [(3,2,1,0),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)]:self.face([vs[i] for i in ix],c,k)
 def finish(self,name):
  me=bpy.data.meshes.new(name);me.from_pydata(self.v,[],self.f);me.update()
  keys=list(dict.fromkeys(self.c))
  for a in keys:me.materials.append(mat(*a))
  lut={k:i for i,k in enumerate(keys)}
  me.polygons.foreach_set('material_index',[lut[a] for a in self.c])
  obj=bpy.data.objects.new(name,me);scene.collection.objects.link(obj)
  return obj
def export(objs,name,moving=False):
 with (data/name).open('wb') as f:
  for obj in objs:
   m=obj.data;m.calc_loop_triangles()
   if not m.loop_triangles:continue
   P=[v.co.copy() if moving else obj.matrix_world@v.co for v in m.vertices]
   low=[min(v[j] for v in P) for j in range(3)];high=[max(v[j] for v in P) for j in range(3)]
   f.write(struct.pack('<i6f',len(m.loop_triangles)*3,*low,*high))
   for t in m.loop_triangles:
    material=m.materials[t.material_index];c=material['rgb'];k=material['surface']
    n=t.normal if moving else obj.matrix_world.to_3x3()@t.normal;n=n.normalized()
    tail=struct.pack('<bbbxBBBB',*[round(v*127) for v in n],c>>16,(c>>8)&255,c&255,k)
    for v in t.vertices:f.write(struct.pack('<fff',*P[v])+tail)
font=bpy.data.fonts.load(str(root/'art/fonts31/NotoSansCJKsc-Bold.otf'))
def text3d(s,x,y,z,w):
 cu=bpy.data.curves.new(s,'FONT');cu.font=font;cu.body=s;cu.size=1;cu.align_x='CENTER';cu.align_y='CENTER';cu.extrude=.009;cu.resolution_u=4
 o=bpy.data.objects.new(s,cu);scene.collection.objects.link(o);o.location=(x,y,z);o.rotation_euler=(pi/2,0,0)
 bpy.context.view_layer.update();o.scale*=min(w/max(.01,o.dimensions.x),2.04)
 cu.materials.append(mat(0xffe8aa,42));bpy.context.view_layer.objects.active=o;o.select_set(True);bpy.ops.object.convert(target='MESH');o.select_set(False)
# 四车道沿江封闭高速，桥轨分层，跑完主线后留出熄火滑行距离。
finish=12800
line=[(0.,float(i),0.,0.,1.,0.,0.,0.) for i in range(finish+1700)]
gates=[2560,5120,7680,10240]
(data/'rail-layout.txt').write_text(' '.join(map(str,[finish,*gates]))+'\n')
me=bpy.data.meshes.new('一米一采样');me.from_pydata([p[:3] for p in line],[(j,j+1) for j in range(len(line)-1)],[])
guide=bpy.data.objects.new('碰撞中心线 · 米',me);scene.collection.objects.link(guide)
with (data/'rail-route.bin').open('wb') as f:
 for v,p in zip(guide.data.vertices,line):f.write(struct.pack('<8f',*v.co,*p[3:]))
def beam(g,a,b,w,h,c,k=40):
 a,b=Vector(a),Vector(b);d=(b-a).normalized()
 r=d.cross(Vector((0,0,1)) if abs(d.z)<.96 else Vector((0,1,0))).normalized()*w*.5;u=d.cross(r).normalized()*h*.5
 rings=[[p+r*q+u*t for q,t in [(1,1),(1,-1),(-1,-1),(-1,1)]] for p in [a,b]]
 for j in range(4):g.face([rings[0][j-1],rings[0][j],rings[1][j],rings[1][j-1]],c,k)
def ribbon(g,points,w,h,c,k=40):
 for a,b in zip(points,points[1:]):beam(g,a,b,w,h,c,k)
for i in range(-2,115):
 Y=i*128.;g=Geo();b=g.box
 # 跨江主梁与施工接缝
 b(-3,Y,-1,22,128,1.99,0x253041)
 g.face([(-7.32,Y-64,0),(7.32,Y-64,0),(7.32,Y+64,0),(-7.32,Y+64,0)],0x464e5c,41)
 b(4,Y,-11,1300,128,.5,0x1c4261,44)
 for s in [-1,1]:
  b(s*7.12,Y,.017,.16,127.96,.018,0xffc759 if s==-1 else 0xf8fcff)
  b(s*7.44,Y,.39,.31,127.97,.77,0x747a85)
  for z in [.83,1.11]:b(s*7.46,Y,z,.21,127.98,.093,0x8397a6)
  b(s*7.33,Y,.71,.05,127.97,.04,0xff9e4d if s<0 else 0x7beaff,42)
  for t in range(-64,64,4):
   b(s*7.42,Y+t,.94,.12,.16,.43,0x586570)
   b(s*7.27,Y+t,.46,.076,.22,.16,0xffc865,42)
 for t in range(-64,64,16):
  for x in [-3.5,0,3.5]:b(x,Y+t+4,.015,.14,6,.02,0xe3e9ec)
  b(16,Y+t,4.14,2.6,.22,.18,0x364350)
 for t in [-48,-16,16,48]:
  y=Y+t
  b(-7.81,y,5.4,.19,.19,11,0x637283)
  beam(g,(-7.81,y,10.3),(-4.2,y,11.3),.14,.14,0x8f979f)
  b(-4.36,y,11.26,1.78,.52,.15,0xffe7be,42)
  # 先简支后连续的箱梁、承台、桥墩、排水管、检修步道和接触网
  b(16,y,-4,3.45,1.96,14.2,0x939bab)
  for hand in [-1,1]:
   beam(g,(16+hand*1.41,y,.46),(16+hand*3.17,y,2.79),1.92,.78,0xa2adba)
   b(16+hand*2.38,y,2.92,.98,1.67,.38,0x343743)
  b(16,y,2.56,6.9,2.4,.62,0xa4a9b0)
  b(16,y,3.46,6.65,31.95,.8,0x9cabbc)
  b(16,y,3.96,8.24,31.97,.52,0xc6c6ca)
  b(12.27,y,3.47,.12,31.92,.13,0xffc583,42)
  b(11.94,y,4.27,.1,31.92,.15,0xe2e3e1)
  b(19.07,y,7.57,.14,.17,7.08,0x9fafba)
  beam(g,(19.1,y,10.78),(15.71,y,10.01),.09,.09,0x9caccd)
  b(16,y,10,.043,32,.065,0x74808c)
  for dx in [-.75,.75]:b(16+dx,y,4.29,.13,32,.16,0xd1e2df)
  for side in [-1,1]:
   b(16+side*4,y,4.77,.053,32,.07,0x8596ac)
   for a in range(-16,16,4):b(16+side*4,y+a,4.48,.053,.053,.57,0x94a0b0)
 if i%19 in (6,7,8,9):
  for t in [-64,0]:
   for x in [-9.3,9.3]:
    b(x,Y+t,13,.89,1,28,0xcc6435)
    b(x,Y+t,26,.83,1.48,.48,0xfc5532,42)
    for w in [-1,1]:
     for j in range(1,5):beam(g,(x,Y+t,25-j*1.8),(x,Y+t+w*7.6*j,.1),.081,.081,0xdec592)
   b(0,Y+t,22.6,19.4,.71,1.0,0xac6040)
 if i%4==1 and i<100:
  b(-8.4,Y,4.2,.33,.33,8.4,0x849aa3);b(-4.8,Y,7.2,8,.31,1.78,0x104b4b)
  b(-4.8,Y-.164,6.37,7.95,.08,.057,0x61dad1,42)
  text3d('南湖东   ↑    %.1f km'%((finish-Y)/1000),-4.8,Y-.205,7.22,6.97)
 g.finish('南湖沿江线 · %03d'%i)
 g=Geo();b=g.box
 for side in [-1,1]:
  for a in range(5):
   X=side*rng.uniform(68,224);yy=Y-58+a*25;h=rng.uniform(20,124) if i%26<17 else rng.uniform(12,43)
   b(X,yy,h/2-9,29,22,h,0x2c3755)
   b(X,yy,h-9.35,29.15,22.14,.26,rng.choice([0x6579d7,0xff9040,0x51b2dd]),42)
   for z in range(2,int(h-10),5):
    for k in [-9,-3,3,9]:
     if rng.random()<.58:b(X+k,yy-11.04,z,3.28,.14,1.52,rng.choice([0x4e719e,0xde995a,0x546795,0x5899b9]),42)
     if rng.random()<.43:b(X-side*14.54,yy+k,z,.14,3,1.36,0x7c8b9f,42)
 g.finish('江岸 · %03d'%i)
export([o for o in scene.objects if o.type=='MESH' and o!=guide],'rail-campus.bin')
# 双端流线头型、司机室弧形风挡、车灯、车钩护罩、轮对与受电弓。
def shell(g,rings,color,kind=43):
 for n,(a,b) in enumerate(zip(rings,rings[1:])):
  for j in range(len(a)):
   col,k=(color(n,j) if callable(color) else (color,kind))
   g.face([a[j-1],a[j],b[j],b[j-1]],col,k)
def solid(g,center,r,c,k=40,num=16):
 x,y,z=center;u,v,w=r
 rings=[]
 for i in range(9):
  t=(i-4)*pi*.12499
  rings.append([(x+u*cos(t)*sin(2*pi*j/num),y+v*cos(t)*cos(2*pi*j/num),z+w*sin(t)) for j in range(num)])
 shell(g,rings,c,k)
g=Geo();b=g.box
for car in range(12):
 rev=car==11
 def Y(t):return -car*26.2-(25.95-t if rev else t)
 lead=car==0 or rev
 pairs=[(0,.075,.105,1.18),(.36,.7,.49,1.18),(1.2,1.09,.73,1.22),(2.6,1.32,1.08,1.32),(4.3,1.48,1.32,1.44),(5.6,1.56,1.57,1.55),(6.7,1.61,1.72,1.69),(7.9,1.65,1.82,1.82),(9.3,1.68,1.86,1.89),(11.1,1.69,1.89,1.94),(13,1.69,1.89,1.94)] if lead else [(0,1.54,1.73,1.92),(.7,1.69,1.89,1.94)]
 pairs+=[(25.4,1.69,1.89,1.94),(25.95,1.58,1.77,1.94)]
 def sp(t):return math.copysign(abs(t)**.55,t)
 rings=[[(w*sp(sin(j*pi/16)),Y(t),4.75+z+h*sp(cos(j*pi/16))) for j in range(32)] for t,w,h,z in pairs]
 def liver(n,j):
  q=min(j-1,32-j) if j>0 else 0
  if lead and n in (4,5,6,7) and (q<2 or n==6 and q<4):return 0x0b1727,40
  if 6<=q<=7 and (not lead or n>=7):return 0x102034,40
  if q==9 and (not lead or n>=3):return 0xc32227,43
  return (0xf1f6fc if q<11 else 0x808ba5),43
 shell(g,rings,liver)
 for ring in (rings[0],rings[-1]):g.face(ring,0x929ba6,43)
 for s in [-1,1]:
  if lead:
   solid(g,(s*1.13,Y(2.64),6.67),(.14,.82,.18),0x17263a)
   solid(g,(s*1.19,Y(2.67),6.71),(.12,.59,.078),0xff3b18 if rev else 0xcdfaff,42)
   ribbon(g,[(s*1.06,Y(1.22),6.12),(s*1.45,Y(4.2),6.59),(s*1.63,Y(7.95),6.96),(s*1.7,Y(11.04),7.11)],.135,.08,0xc52021,43)
  b(s*1.687,Y(18.6 if lead else 13),6.35,.06,13.2 if lead else 24.3,.11,0xf83a22,43)
  for j in range(4 if lead else 9):
   m=(14.32 if lead else 3.2)+2.3*j
   b(s*1.705,Y(m),7.13,.056,2.26,.96,0x152336)
   b(s*1.74,Y(m),7.16,.02,1.73,.59,0xffe3ab if (j+car)%5 else 0xbadaf6,42)
   b(s*1.76,Y(m),7.16,.03,.049,.63,0x384561)
  for j in (23.64,):
   b(s*1.699,Y(j),6.47,.041,1.17,2.35,0x798599)
   b(s*1.729,Y(j),6.47,.036,1.1,2.28,0xc2d5de)
   b(s*1.759,Y(j),7,.038,.64,.86,0x172130)
  for j in [5,6.9,20.5,22.4]:
   solid(g,(.86*s,Y(j),4.783),(.158,.443,.443),0x171e2d,num=12)
   solid(g,(.985*s,Y(j),4.783),(.096,.226,.226),0x444c53,num=10)
  for j in [5.95,21.45]:
   b(s*1.015,Y(j),4.819,.162,3.32,.178,0x46545f)
  b(1.157*s,Y(14),4.814,.36,10,.438,0x343d51)
  for j in range(8):b(s*1.349,Y(13+j*.104),4.825,.024,.051,.225,0x111924)
  if lead:
   # 驾驶室曲面窗、前照灯与车钩罩的接缝
   ribbon(g,[(s*.19,Y(.052),5.89),(s*.751,Y(.474),5.864),(s*.94,Y(.812),5.852),(s*1.122,Y(1.393),5.826)],.026,.039,0x3d4d66,43)
   for i in range(4):
    solid(g,(s*(1.167+.039*i),Y(2.33+.216*i),6.637+.045*i),(.106,.171,.061),0xff3921 if rev else 0xd9ecff,42,num=10)
   b(.232*s,Y(.213),6.156,.219,.12,.055,0x242e3a)
   beam(g,(s*.618,Y(5.12),7.686),(s*1.146,Y(6.6),8.025),.069,.069,0x171b2a)
   b(s*1.691,Y(10.13),7.364,.04,1.555,.804,0x142033)
   b(s*1.714,Y(10.13),7.355,.022,1.381,.675,0x243649,43)
 b(0,-car*26.2-26.08,6.5,2.93,.33,3.28,0x243041)
 if car%4==2:
  ribbon(g,[(0,Y(9),8.66),(0,Y(12),9.36),(0,Y(10),9.97)],.089,.11,0x899caf)
  b(0,Y(10),9.94,2.36,.09,.086,0x65788b)
train=g.finish('南湖号 · 十二节双端动车组');train.location=(16,34,0)
export([train],'rail-train.bin',True)

# 剧情专车。独立车轮和车身，流线钣金、折线腰线、嵌入式灯条和五边形格栅。
white=0xe6ebef;dark=0x141927;metal=0xa0afc7;glass=0x132434
def body(police=False):
 g=Geo();b=g.box
 stations=[(-2.36,.789,.84),(-2.29,.881,.95),(-2.13,.92,.99),(-1.76,.934,1.01),(-1.45,.946,1.008),(-1.13,.919,1),(-.7,.91,.977),(.1,.91,.944),(.95,.909,.904),(1.4,.933,.89),(1.84,.935,.839),(2.17,.874,.791),(2.34,.788,.748)]
 rings=[]
 for y,w,h in stations:
  p=[(0,h),(.61*w,h-.012),(.91*w,h-.046),(.99*w,h-.117),(w,h-.19),(.979*w,h-.235),(.966*w,.425),(.984*w,.305),(.964*w,.18),(0,.154)]
  rings.append([(x,y,z) for x,z in p]+[(-x,y,z) for x,z in p[-2:0:-1]])
 shell(g,rings,lambda n,j:(0x18365a if police and j in (6,13) else white,45))
 for j in [0,-1]:g.face(rings[j],white,45)
 # A/B/C 柱与车顶截面
 panels=[(-1.83,.775,.978),(-1.62,.76,1.066),(-1.11,.726,1.37),(-.856,.708,1.431),(-.46,.704,1.452),(.201,.717,1.43),(.407,.735,1.36),(.99,.788,.977),(1.05,.8,.914)]
 for i,((y,w,h),(t,v,k)) in enumerate(zip(panels,panels[1:])):
  def roof(x,y,w,h):return (x*w,y,h-.048*x*x)
  for j in range(16):
   a=-1+j/8;z=a+.125
   window=i in (1,2,5,6) and 0<j<15
   g.face([roof(a,y,w,h),roof(z,y,w,h),roof(z,t,v,k),roof(a,t,v,k)],glass if window else white,46 if window else 45)
  for s in [-1,1]:
   g.face([(s*w,y,h-.048),(s*v,t,k-.048),(s*.854,t,.917-.033*t),(s*.854,y,.917-.033*y)],glass if 1<=i<=6 else white,46 if 1<=i<=6 else 45)
 for s in [-1,1]:
  ribbon(g,[(s*.835,-1.5,1.015),(s*.746,-.944,1.36),(s*.74,.26,1.351),(s*.84,.968,.916),(s*.864,-1.5,.988)],.028,.026,metal,43)
  for y in [-.308,-1.25,.86]:
   ribbon(g,[(s*.915,y,.21),(s*.922,y,.71),(s*.866,y,.918-.033*y)],.011,.013,0x4f5662)
  beam(g,(s*.86,-.303,.922),(s*.714,-.328,1.4),.069,.096,dark)
  for y in [-1.13,-.15]:b(s*.917,y,.803-.024*y,.034,.189,.028,metal,43)
  solid(g,(s*.999,.728,.978),(.138,.111,.059),white,45)
  b(s*1.021,.656,.96,.198,.035,.017,0xffd889,42)
  beam(g,(s*.91,-1.13,.245),(s*.91,1.16,.245),.06,.031,metal,43)
  for y in [-1.43,1.43]:
   # 轮眉、轮拱暗衬
   arc=[(s*.941,y+.373*cos(a*pi/24),.328+.371*sin(a*pi/24)) for a in range(25)]
   ribbon(g,arc,.034,.033,0x898e99)
   for j in range(24):g.face([(s*.942,y,.285),arc[j],arc[j+1]],0x070811)
  # 钻石切割尾灯、分段竖向导光管、倒车灯
  for side in [-1,1]:
   tip=side*2.321
   lamp=[(s*.748,tip,.337),(s*.739,tip,.541),(s*.717,tip,.741),(s*.69,tip,.918 if side<0 else .785)]
   # 灯罩顺着翼子板折回，外缘由前后端面逐渐收尖
   wrap=[(s*.747,tip,.631),(s*.717,tip,.741),(s*.69,tip,.873 if side<0 else .778)]
   for idx,(a,bp) in enumerate(zip(wrap,wrap[1:])):
    def inner(p):return (p[0]-s*.094,side*2.369,p[2])
    def edge(p):return (s*.881,side*2.294,p[2]-.022)
    def corner(p):return (s*.922,side*2.173,p[2]-.019)
    def tip2(p):return (s*.94,side*1.969,.756+(p[2]-.775)*.091)
    for first,last in [(inner,edge),(edge,corner),(corner,tip2)]:
     g.face([first(a),first(bp),last(bp),last(a)],0x750d1b if side<0 else 0x112033,43)
   beam(g,(s*.871,side*2.323,.713),(s*.951,side*1.968,.768),.027,.035,0xe23b33 if side<0 else 0xd9eaff,42)
   ribbon(g,lamp,.118,.082,dark)
   ribbon(g,[(x,y+side*.06,z) for x,y,z in lamp],.089,.059,0xe11a28 if side<0 else 0xe5fbff,42)
   ribbon(g,[(x-s*.053,y+side*.061,z) for x,y,z in lamp],.029,.034,0xff6550 if side<0 else 0xbbdfff,42)
   if side<0:
    for z in range(6):b(s*(.751-.009*z),-2.415,.535+z*.048,.084,.016,.009,0xff4a31,42)
   else:
    beam(g,(s*.742,2.332,.698),(s*.504,2.345,.621),.079,.12,dark)
    beam(g,(s*.731,2.374,.68),(s*.538,2.384,.635),.036,.046,0xeeffff,42)
  b(s*.619,-2.345,.313,.302,.06,.039,0xe62d31,42)
  b(s*.619,-2.358,.202,.272,.082,.104,metal,43);b(s*.619,-2.406,.204,.23,.028,.078,0x060710)
  beam(g,(s*.63,1.08,.924),(s*.429,2.25,.762),.017,.024,0x9ea9bd)
  for y in [-.89,.02]:solid(g,(s*.37,y,1.12),(.167,.11,.131),0x22252b)
  # 保险杠进气口与细部，尾门接缝和反光片
  wedge=[(s*.504,2.363,.378),(s*.638,2.366,.401),(s*.674,2.368,.237),(s*.487,2.363,.224)]
  g.face(wedge,0x0b111b);ribbon(g,wedge+[wedge[0]],.011,.012,metal,43)
  beam(g,(s*.485,2.38,.222),(s*.732,2.36,.247),.018,.018,metal,43)
  ribbon(g,[(s*.61,-2.364,.836),(s*.541,-2.376,.646),(s*.517,-2.369,.367),(s*.045,-2.369,.364)],.012,.012,0x364258)
  beam(g,(s*.699,-2.365,.84),(s*.825,-2.255,.88),.024,.023,metal,43)
  beam(g,(s*.762,-2.325,.192),(s*.883,-2.134,.204),.03,.035,0x212a35)
  b(s*.411,-2.382,.718,.127,.014,.021,metal,43)
 g.face([(-.417,2.363,.245),(.417,2.363,.245),(.443,2.361,.346),(-.443,2.361,.346)],0x0d1826)
 for z in (.264,.294,.321):b(0,2.374,z,.835,.012,.008,0x7b818b,43)
 b(0,2.349,.179,1.49,.068,.033,0x151725)
 b(0,-2.351,.22,.98,.093,.094,0x18222c)
 for j in range(-3,4):b(j*.12,-2.357,.2,.019,.134,.102,0x303747,43)
 # 格栅镀铬包边与车标
 grille=[(-.47,2.356,.734),(.47,2.356,.734),(.396,2.356,.433),(0,2.356,.35),(-.396,2.356,.433)]
 g.face(grille,0x0b101b);ribbon(g,grille+[grille[0]],.037,.027,metal,43)
 for i in range(7):b(0,2.381,.448+.041*i,.79+.018*i,.018,.01,metal,43)
 b(0,-2.366,.64,1.36,.033,.036,metal,43)
 b(0,-2.37,.857,.872,.032,.032,0xf72829,42)
 b(0,-2.378,.489,.517,.04,.168,0x0d1524)
 b(0,-2.404,.492,.464,.015,.141,0x244fb9)
 for i,n in enumerate([4,7,3,1,5,0,8]):
  for j in range(3):b(-.177+.06*i+j*.01,-2.416,.48+.014*((j+n)%3),.009,.006,.042+.009*((j+n)%4),0xdaeaff,42)
 for d,z in [(-1,.744),(1,.58)]:
  a=d*2.415;b(0,a,z,.173,.02,.095,metal,43)
  for j,c in enumerate([0xdb3830,0xffb42c,0x203558,0xdddde0]):b(0,a+.016*d,z+.032-j*.022,.146-.017*j,.017,.018,c,42)
 if police:
  b(0,-.12,1.493,1.222,.327,.077,dark)
  for j in [-1,1]:b(j*.312,-.12,1.58,.587,.305,.127,0xff2530 if j==1 else 0x204fff,42)
  for s in [-1,1]:
   for j in range(3):beam(g,(s*.93,-.94+j*.19,.45),(s*.93,-.74+j*.19,.74),.06,.098,0x2e62bd,43)
 return g.finish('巡逻车' if police else '白夜 · ATS-L 长轴轿车')
hero=body();hero.location=(1.75,2,0)
cop=body(True);cop.location=(-2,-12,0)
export([hero],'ats-body.bin',True);export([cop],'patrol.bin',True)
g=Geo()
def wheel(a,r,x):return (x,r*cos(a),r*sin(a))
shell(g,[[wheel(j*pi/32,r,x) for j in range(64)] for x,r in [(-.138,.228),(-.135,.311),(-.106,.35),(.105,.35),(.133,.308),(.139,.247),(.146,.234)]],0x11111a,40)
shell(g,[[wheel(j*pi/32,r,x) for j in range(64)] for x,r in [(.15,.245),(.15,.216),(.125,.213),(.066,.216),(.065,.003)]],lambda i,j:(0xa4a6ab if i<2 else 0x343d4a,43))
for i in range(10):
 a=i*pi/5
 beam(g,wheel(a,.028,.155),wheel(a+.08,.231,.152),.021,.023,0xb5c2ce,43)
 beam(g,wheel(a,.1,.155),wheel(a-.129,.229,.152),.013,.018,0x9aa7bc,43)
 if i%2==0:solid(g,wheel(a,.04,.175),(.009,.009,.009),0x1d2630,num=8)
for i in range(48):
 a=i*pi/24
 for h in [-1,1]:beam(g,wheel(a,.35,h*.089),wheel(a+.054,.35,h*.008),.008,.005,0x05060b)
solid(g,(.15,0,0),(.021,.057,.057),0x7c8791);solid(g,(.171,0,0),(.009,.027,.027),0x353748)
rim=g.finish('十辐轮圈');rim.location=(2.57,3.43,.35);export([rim],'ats-rim.bin',True)
# 故事尾声的两位虚构人物。右臂单独由游戏骨架控制。
for uniform in [False,True]:
 g=Geo();coat=0x294068 if uniform else 0x534f53;skin=0xe1a37a
 def tailor(x,rows,c,k=40):
  shell(g,[[(x+w*sin(j*pi/12),y+d*cos(j*pi/12),z) for j in range(24)] for z,w,d,y in rows],c,k)
 for s in [-1,1]:
  tailor(s*.114,[(.08,.064,.068,-.02),(.166,.084,.079,-.022),(.224,.072,.071,-.02),(.397,.086,.092,-.006),(.446,.084,.102,.018),(.496,.083,.091,.018),(.684,.105,.119,.004),(.85,.112,.124,0),(.94,.092,.1,0)],0x233047 if uniform else 0x242934)
  solid(g,(s*.114,.048,.068),(.088,.154,.067),0x121721)
  solid(g,(s*.114,.048,.028),(.091,.157,.028),0x1e2833)
 tailor(0,[(.79,.182,.14,0),(.81,.226,.152,0),(.908,.221,.156,.002),(.976,.199,.142,0),(1.129,.216,.145,.006),(1.274,.235,.141,.012),(1.363,.237,.125,.006),(1.431,.093,.094,0)],coat)
 tailor(0,[(.907,.224,.157,.002),(.957,.221,.157,.002)],0x151825)
 solid(g,(0,.006,1.437),(.072,.076,.126),skin)
 solid(g,(0,.017,1.592),(.114,.115,.152),skin,num=24)
 solid(g,(0,.041,1.547),(.099,.094,.101),skin)
 solid(g,(0,.137,1.549),(.021,.023,.029),skin)
 solid(g,(0,-.036,1.628),(.122,.115,.144),0x121927)
 solid(g,(0,.028,1.697),(.124,.127,.084),0x121927)
 for s in [-1,1]:
  solid(g,(s*.111,.011,1.557),(.021,.019,.04),skin)
  solid(g,(s*.047,.127,1.58),(.016,.006,.005),0x201b19)
  beam(g,(s*.024,.128,1.604),(s*.074,.115,1.608),.007,.008,0x261d17)
  beam(g,(s*.073,.076,1.418),(s*.108,.126,1.348),.033,.022,0x9aa3ac if uniform else coat)
 beam(g,(-.028,.129,1.507),(.028,.129,1.507),.006,.003,0x894d40)
 if uniform:
  solid(g,(0,.142,1.692),(.14,.117,.017),0x101526)
  tailor(0,[(1.652,.13,.142,.002),(1.702,.131,.148,0),(1.743,.158,.166,.004),(1.77,.146,.16,0),(1.794,.003,.004,.008)],0x243556)
  tailor(0,[(1.678,.131,.149,0),(1.696,.133,.151,0)],0xa5acbc,43)
  for z in (1.149,1.239):tailor(0,[(z,.243,.162,.008),(z+.043,.241,.16,.008)],0xb1c845,42)
  for s in [-1,1]:
   ribbon(g,[(s*.14,.141,1.21),(s*.121,.115,1.397),(s*.121,-.087,1.397),(s*.14,-.13,1.21)],.046,.018,0x9ca93b,42)
   g.box(s*.189,0,.918,.133,.247,.138,0x191f30)
  g.box(0,.151,1.736,.047,.023,.049,0xe4bd45,42)
 for s in [-1,1]:
  if uniform and s>0:continue
  shoulder=(s*.215,0,1.338);elbow=(s*.285,.023,1.107);wrist=(s*.273,.112,.929)
  for a,bp,d in [(shoulder,elbow,.144),(elbow,wrist,.116)]:
   solid(g,a,(d*.5,d*.5,d*.53),coat)
   beam(g,a,bp,d*.89,d*.83,coat)
  solid(g,wrist,(.047,.048,.078),skin)
 actor=g.finish('交警' if uniform else '驾驶员');actor.location=(4 if uniform else 3,-13,0)
 export([actor],'officer.bin' if uniform else 'driver.bin',True)
# 展厅水缸，水面与上升的气泡由实时渲染器叠加。
g=Geo()
for j in [-1,1]:
 g.box(j*2.11,0,1.68,.065,7.6,3.8,0x3b5c64)
 for x in [-2.15,2.15]:g.box(x,3.8*j,1.98,.11,.11,4.01,0x567688)
 g.box(0,0,3.85*j if j>0 else -.21,4.36,7.86,.15,0x1b384c)
 g.box(j*1.54,0,3.76,.15,7.2,.038,0x73eafa,42)
g.box(0,0,-.076,4.28,7.6,.12,0x546c70)
for i in range(124):
 solid(g,(rng.uniform(-2,2),rng.uniform(-3.7,3.7),.01),(.136,.124,rng.uniform(.041,.166)),0x6c7373,num=7)
tank=g.finish('失恋博物馆 · 展柜');tank.location=(40,0,0);export([tank],'tank.bin',True)
scene.world=bpy.data.worlds.new('夜航');scene.world.color=(.01,.02,.06)
bpy.ops.object.light_add(type='SUN',location=(0,0,32));bpy.context.object.data.energy=1.4
bpy.ops.object.camera_add(location=(-3,-6,2.36));scene.camera=bpy.context.object;scene.camera.data.lens=28
scene.camera.rotation_euler=(Vector((6,9,2.82))-scene.camera.location).to_track_quat('-Z','Y').to_euler()
bpy.ops.wm.save_as_mainfile(filepath=str(root/'art/Parallel.blend'))
print('EXPORT19',len(scene.objects),len(line),len(hero.data.polygons),len(train.data.polygons),flush=True)
