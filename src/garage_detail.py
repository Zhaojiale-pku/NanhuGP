"""Blender 5.3 米制总装。原始网格只读，改造件在独立对象上操作，渲染修改器求值结果导回引擎。"""
from pathlib import Path
import bpy, numpy as np, struct, math, random, os, lzma, sys
from math import sin,cos,pi
from mathutils import Vector,Matrix,Euler
os.chdir(Path(__file__).resolve().parents[1])
random.seed(503)
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.context.preferences.filepaths.save_version=0
scene=bpy.context.scene
scene.unit_settings.system='METRIC'
art=Path('art');art.mkdir(exist_ok=True)
def group(name):
 global coll
 coll=bpy.data.collections.new(name);scene.collection.children.link(coll)
def obj(name,me):
 ob=bpy.data.objects.new(name,me);coll.objects.link(ob);return ob
def mesh(name,v,f):
 m=bpy.data.meshes.new(name);m.from_pydata(v,[],f);m.update();return obj(name,m)
def mat(c,tag=70):
 s=c+'-'+str(tag)
 if s in bpy.data.materials:return bpy.data.materials[s]
 a=bpy.data.materials.new(s);a.use_nodes=True
 a.diffuse_color=[*(pow(i/255,2.2) for i in bytes.fromhex(c)),1]
 b=a.node_tree.nodes.get('Principled BSDF');b.inputs['Base Color'].default_value=a.diffuse_color
 b.inputs['Metallic'].default_value=.82 if tag in (12,71,16) else .08
 b.inputs['Roughness'].default_value=.18 if tag in (11,16,71) else .51
 if tag in (13,72):
  b.inputs['Emission Color'].default_value=a.diffuse_color;b.inputs['Emission Strength'].default_value=2.3
 return a
def read(f):
 n,=struct.unpack('I',f.read(4));return np.fromfile(f,dtype='u1',count=n*20).reshape(-1,4,20)
def src(name,b,pos):
 # 分立的角法线和涂色，避免把挡风玻璃和车漆焊起来。
 p=b[:,:,:12].copy().view('f4').reshape(-1,3);col=b[:,0,16:]
 ix=np.ones(len(b),bool)
 me=bpy.data.meshes.new(name)
 me.vertices.add(len(p));me.vertices.foreach_set('co',p.flatten())
 me.loops.add(len(p));me.loops.foreach_set('vertex_index',np.arange(len(p),dtype='i4'))
 me.polygons.add(len(b));me.polygons.foreach_set('loop_start',np.arange(0,len(p),4,dtype='i4'))
 cc,indices=np.unique(col,axis=0,return_inverse=True)
 for r,g,h,t in cc:
  me.materials.append(mat('475f7b' if t==16 else bytes([r,g,h]).hex(),int(t)))
 me.polygons.foreach_set('material_index',np.array(indices,'i4').flatten());me.update(calc_edges=True)
 ob=obj(name,me);ob.location=pos;return ob
def write(f,b):
 f.write(struct.pack('I',4*len(b)));f.write(b.tobytes())
def export(o):
 bpy.context.view_layer.update()
 e=o.evaluated_get(bpy.context.evaluated_depsgraph_get())
 m=e.to_mesh();n=len(m.polygons)
 coords=np.empty((len(m.vertices),3),'f4');m.vertices.foreach_get('co',coords.reshape(-1))
 normals=np.empty((len(m.loops),3),'f4');m.corner_normals.foreach_get('vector',normals.reshape(-1))
 ix=np.empty(len(m.loops),'i4');m.loops.foreach_get('vertex_index',ix)
 a=np.empty(n,'i4');m.polygons.foreach_get('loop_start',a);sizes=np.diff(np.r_[a,len(ix)])
 pick=np.empty(n,'i4');m.polygons.foreach_get('material_index',pick)
 colors=np.array([[*bytes.fromhex(x.name[:6]),int(x.name.split('-')[-1])] for x in m.materials],'u1')
 parts=[]
 for j in range(1,int(sizes.max()),2):
  ok=sizes>j+1
  if not ok.any():break
  r=a[ok,None]+np.minimum(np.array([0,j,j+1,j+2]),sizes[ok,None]-1)
  data=np.zeros((len(r),4,20),'u1')
  data[:,:,:12]=coords[ix[r]].copy().view('u1').reshape(-1,4,12)
  data[:,:,12:15]=np.rint(normals[r]*127).astype('i1').view('u1')
  data[:,:,16:]=colors[pick[ok],None]
  parts.append(data)
 e.to_mesh_clear();return np.concatenate(parts)
class Parts:
 def __init__(self):self.v=[];self.f=[];self.c=[]
 def add(self,v,f,c):
  k=len(self.v);self.v.extend(v);self.f.extend([tuple(k+j for j in face) for face in f]);self.c.extend([c]*len(f))
 def box(self,p,d,c,ang=(0,0,0)):
  M=Euler(ang).to_matrix()
  self.add([Vector(p)+M@Vector((i*d[0]/2,j*d[1]/2,h*d[2]/2)) for h in (-1,1)for i,j in ((-1,-1),(1,-1),(1,1),(-1,1))],[(3,2,1,0),(4,5,6,7)]+[(i,(i+1)%4,(i+1)%4+4,i+4)for i in range(4)],c)
 def tube(self,p,q,r,c,n=10,t=None):
  z=(Vector(q)-Vector(p)).normalized();u=z.orthogonal().normalized();w=z.cross(u)
  self.add([Vector(o)+(u*cos(i*2*pi/n)+w*sin(i*2*pi/n))*h for o,h in [(p,r),(q,t or r)]for i in range(n)],[(i,(i+1)%n,(i+1)%n+n,i+n)for i in range(n)]+[tuple(reversed(range(n))),tuple(range(n,n+n))],c)
 def ball(self,p,d,c,n=12,r=8):
  self.add([(p[0]+d[0]*cos(t)*cos(a),p[1]+d[1]*cos(t)*sin(a),p[2]+d[2]*sin(t)) for t in np.linspace(-1.568,1.568,r+1)for a in np.arange(n)*2*pi/n],[(j*n+i,j*n+(i+1)%n,(j+1)*n+(i+1)%n,(j+1)*n+i) for i in range(n)for j in range(r)],c)
 def finish(self,name,loc=(0,0,0),bevel=0,smooth=False):
  o=mesh(name,self.v,self.f);o.location=loc
  cs=list(dict.fromkeys(self.c))
  for c in cs:o.data.materials.append(mat(*c) if isinstance(c,tuple) else mat(c))
  o.data.polygons.foreach_set('material_index',np.array([cs.index(c) for c in self.c],'i4'))
  if smooth:o.data.polygons.foreach_set('use_smooth',np.ones(len(self.f),bool))
  if bevel:
   m=o.modifiers.new('磨圆外沿','BEVEL');m.width=bevel;m.segments=2;m.angle_limit=.78;m.use_clamp_overlap=True
   m=o.modifiers.new('硬表面加权法线','WEIGHTED_NORMAL');m.keep_sharp=True
  return export(o)
def combine(*args):
 b=np.concatenate(args);idx=b[:,0,19]==11
 return np.concatenate((b[~idx],b[idx])) if idx.any() else b
def duplicate(o,pos,mirror=1):
 i=o.copy();coll.objects.link(i);i.location=pos;i.scale.x=mirror;return i
def carparts(w,l,wb,h,r,hub,tw,i,b,loc):
 # 根据实际灯面、车宽与轮毂反算安装点。小车、老爷车不装赛车扩散器。
 P=Parts();d=tw/2;black=('13161b',14);alloy=('adac9e',12);gold=('b9964f',12)
 for j in range(36):
  a=pi*j/18
  y,z=cos(a),sin(a)
  P.box((d+.002,(r-.027)*y,(r-.027)*z),(.002,.009,.0022),('383839',14),(a,0,0))
  if j%3==0:
   P.tube((d-.002,hub*.93*y,hub*.93*z),(d+.007,hub*.93*y,hub*.93*z),.0031,gold,7)
 for j in range(5):
  a=2*pi*j/5;y=.036*sin(a);z=.036*cos(a)
  P.tube((d+.021,y,z),(d+.031,y,z),.006,alloy,6);P.tube((d+.031,y,z),(d+.032,y,z),.003,black,6)
 P.tube((d-.007,0,hub-.017),(d+.018,0,hub-.028),.004,black)
 P.tube((d+.018,0,hub-.028),(d+.023,0,hub-.03),.004,gold)
 W=P.finish('胎肩 · 锻造铆钉 · 气门嘴',tuple(Vector(loc)+Vector((w-tw/2,wb*.5,r))))
 P=Parts()
 if i not in (4,5,6,10,11):
  # undertray follows rear overhang
  for j in range(-3,4):
   P.box((w*.153*j,-l+.222,.152+.023*abs(j)),(.017,.417,.087),black,(-.132,0,0))
  P.box((0,-l+.232,.209),(w*1.13,.419,.025),('26292e',14),(-.134,0,0))
  for j in range(-8,9):P.tube((.054*j,-l+.023,.201),(.054*j,-l+.018,.201),.005,alloy,6)
 # 灯内透镜和车身光导阵列，根据已有发光多边形的分布裁剪。
 for sign,tag in ((1,13),(-1,17)):
  pts=b[np.isin(b[:,0,19],[tag,18 if sign<0 else tag]),:,:12].copy().view('f').reshape(-1,3)
  pts=pts[pts[:,1]*sign>l*.75]
  if len(pts)<2:continue
  for x in np.arange(-w*.96,w*.97,.023):
   q=pts[abs(pts[:,0]-x)<.044]
   if not len(q):continue
   a=q[np.argmax(sign*q[:,1])]
   if abs(a[0]-x)>.026:continue
   P.box((x,a[1]+sign*.004,a[2]),(.004,.009,.015),black)
   P.box((x+.007,a[1]+sign*.006,a[2]),(.009,.006,.009),('fff5cd',13) if sign==1 else ('fa3217',17))
 if len(P.f)==0:P.box((0,0,.22),(.24,.24,.04),black)
 return P.finish('灯组透镜 · 底板 · 紧固件',loc,.0014),W
# Blender 仅用于编辑，正式构建只需将已烘焙附件无损装回基础车身。
# 先运行 python src/coachwork.py，再用 Blender 后台执行本脚本。
group('01   公路车库   /   二十款')
stage=Path('.stage33')
stage.mkdir(exist_ok=True)
target=Path('assets/garage/details.bin.xz')
target.parent.mkdir(parents=True,exist_ok=True)
base=Path('data/garage.bin')
cache=stage/'garage-details.bin'
with base.open('rb') as f,cache.open('wb') as out:
 out.write(b'NGP1')
 for i in range(20):
  head=f.read(28)
  out.write(head)
  dims=struct.unpack('<7f',head)
  w,l,wb,h,r,hub,tw=dims
  loc=(i%5*3.78-7.56,13+i//5*6.8,0)
  b=read(f)
  a=read(f)
  src('公路车 %02d'%(i+1),b,loc)
  o=src('轮毂与制动盘',a,tuple(Vector(loc)+Vector((w-tw/2,wb*.5,r))))
  for s,t in [(-1,1),(-1,-1),(1,-1)]:
   duplicate(o,tuple(Vector(loc)+Vector(((w-tw/2)*s,t*wb*.5,r))),s)
  bod,tire=carparts(*dims,i,b,loc)
  write(out,bod)
  write(out,tire)
  print('DETAIL',i,len(bod),len(tire),flush=True)
 if f.read():raise ValueError('底盘文件尾部有额外数据')
packed=lzma.compress(cache.read_bytes(),preset=3)
tmp=stage/'garage-details.xz'
tmp.write_bytes(packed)
tmp.replace(target)
print('车辆附加件',target,len(packed),flush=True)
if '--blend' in sys.argv:
 bpy.ops.wm.save_as_mainfile(filepath=str((art/'Garage-details.blend').resolve()))
