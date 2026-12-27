"""只在 Blender 中调用。从中立母版烘焙遮蔽，同时装入游戏中同一求解器的三个双手姿态。"""
import bpy,numpy as np,json,math,sys
from pathlib import Path
from mathutils import Vector
from mathutils.bvhtree import BVHTree
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'src'))
from fleet31_studio import shader,environment
temp=root/'src/test-gloves32'
poses=root/'.stage32/gloves-work'
materials={}
GFX=np.dtype([('p','<f4',3),('n','<f4',3),('ao','<i2'),('pad','<i2'),('rgba','u1',4)])

def shade(v,n,f):
    # 在手套几何上烘焙 40 射线的局部遮蔽，另加入仅用于接触计算的握把。
    tris=np.concatenate([f[:,(0,1,2)],f[f[:,2]!=f[:,3]][:,(0,2,3)]])
    verts=v.tolist();idx=tris.tolist()
    offset=len(verts)
    for j in range(13):
        a=(j-6)*.086
        for k in range(16):
            phi=k*math.tau/16
            r=.165+.0195*math.cos(phi)
            verts.append((r*math.cos(a)-.165,.0195*math.sin(phi),r*math.sin(a)))
            if j:
                u=offset+(j-1)*16+k;w=offset+(j-1)*16+(k+1)%16
                idx.extend([(u,w,w+16),(u,w+16,u+16)])
    tree=BVHTree.FromPolygons(verts,idx,all_triangles=True)
    directions=[]
    for j in range(40):
        z=1-2*(j+.5)/40;r=math.sqrt(1-z*z)
        directions.append(Vector((r*math.cos(j*2.3999632),r*math.sin(j*2.3999632),z)))
    out=[]
    for p,m in zip(v.tolist(),n.tolist()):
        N=Vector(m).normalized();p=Vector(p)+N*.00031
        w=0;D=0
        for r in directions:
            d=N.dot(r)
            if d<=.04:continue
            w+=d
            q=tree.ray_cast(p,r,.044)[3]
            if q is not None:D+=d*(1-q/.044)**1.7
        out.append(1.-.72*min(1,D/max(.001,w)))
    result=np.array(out,'f')
    print('AO',len(result),np.round(np.quantile(result,[.05,.5,.95]),4),flush=True)
    np.save(temp/'ao.npy',result)
    return result

def mat(name,data):
    if name in materials:return materials[name]
    m=bpy.data.materials.new(name)
    shader(m,name,data)
    # 织物凸起比车身织物更细，手套与驾驶员视点相距约半米。
    for node in m.node_tree.nodes:
        if node.type=='TEX_NOISE':
            node.inputs['Scale'].default_value=1592.
            node.inputs['Detail'].default_value=4.
        if node.type=='BUMP':
            node.inputs['Strength'].default_value=.28
            node.inputs['Distance'].default_value=.000165
    materials[name]=m
    return m

def part(group,name,p,n,f,material,ao=None,axis=0):
    mesh=bpy.data.meshes.new(name);obj=bpy.data.objects.new(name,mesh)
    group.objects.link(obj)
    mesh.vertices.add(len(p));mesh.vertices.foreach_set('co',np.ascontiguousarray(p,'f').ravel())
    tri=f[:,2]==f[:,3]
    corner=np.ones(f.shape,bool);corner[:,3]=~tri
    loops=f[corner].astype('i4')
    start=np.r_[0,np.cumsum(4-tri)[:-1]].astype('i4')
    mesh.loops.add(len(loops));mesh.loops.foreach_set('vertex_index',loops)
    mesh.polygons.add(len(f));mesh.polygons.foreach_set('loop_start',start)
    mesh.polygons.foreach_set('use_smooth',np.ones(len(f),bool))
    mesh.update(calc_edges=True,calc_edges_loose=False)
    mesh.normals_split_custom_set_from_vertices(np.ascontiguousarray(n).tolist())
    mesh.materials.append(material)
    if ao is not None:
        data=mesh.attributes.new('occlusion','FLOAT','POINT')
        data.data.foreach_set('value',np.ascontiguousarray(ao,'f').ravel())
        obj['armature_source']='前臂' if axis else '刚性握姿'
    return obj

def wheel(sc,theta):
    # 用三辐实尺度轮圈验收接触点。此夹具仅留在 Blender 工作区。
    group=bpy.data.collections.new('03 · 方向盘接触夹具');sc.collection.children.link(group)
    origin=np.array([-.336,.092,.716])
    x=np.array([1.,0,0]);u=np.array([0,.213,1.]);u/=np.linalg.norm(u)
    axis=np.cross(x,u)
    q=np.arange(88)*math.tau/88
    t=np.arange(14)*math.tau/14
    phi=theta+q
    radial=x*np.cos(phi[:,None])+u*np.sin(phi[:,None])
    normals=np.cos(t[:,None])*radial[:,None,:]+axis*np.sin(t[:,None])
    center=origin+radial*.165
    vertices=center[:,None,:]+normals*.0207
    faces=[]
    for i in range(len(q)):
        a=i*14;b=(i+1)%len(q)*14
        for j in range(14):faces.append((a+j,b+j,b+(j+1)%14,a+(j+1)%14))
    rubber=mat('轮圈 · 麂皮',(15,'17181b',.01,.56,0,0))
    part(group,'330 mm 方向盘',vertices.reshape((-1,3)),normals.reshape((-1,3)),np.array(faces),rubber)
    def tube(a,b,r,finish):
        d=b-a;D=Vector(d)
        center=(a+b)*.5
        bpy.ops.mesh.primitive_cylinder_add(vertices=18,radius=r,depth=D.length,location=tuple(center))
        obj=bpy.context.object;obj.name='转向夹具'
        obj.rotation_euler=D.to_track_quat('Z','Y').to_euler()
        for source in list(obj.users_collection):source.objects.unlink(obj)
        group.objects.link(obj);obj.data.materials.append(finish)
    blue=mat('定心标',(17,'c63527',.01,.59,0,0))
    for a in (0,math.pi,math.pi*1.5):
        d=x*math.cos(a+theta)+u*math.sin(a+theta)
        tube(origin-axis*.011,origin+d*.158,.014,rubber)
    tube(origin-axis*.052,origin+axis*.009,.046,rubber)
    tube(center[21],center[23],.0213,blue)

def optics(sc,n,device,first):
    sc.render.engine='CYCLES'
    sc.cycles.device=device;sc.cycles.samples=80;sc.cycles.use_denoising=True
    sc.render.resolution_x=2304;sc.render.resolution_y=1296;sc.render.resolution_percentage=100
    sc.view_settings.view_transform='AgX';sc.view_settings.look='AgX - Medium High Contrast'
    sc.view_settings.exposure=-.44
    sc.render.filepath=f'//../shots/Gloves32-{n}-'
    world=bpy.data.worlds.new('软光箱');sc.world=world;world.use_nodes=True
    bg=world.node_tree.nodes['Background']
    bg.inputs[0].default_value=(.12,.16,.21,1)
    bg.inputs[1].default_value=.25
    group=bpy.data.collections.new('04 · 摄影棚');sc.collection.children.link(group)
    def add(name,data,p,a):
        o=bpy.data.objects.new(name,data);group.objects.link(o)
        o.location=tuple(p)
        v=Vector(a)-Vector(p)
        o.rotation_euler=v.to_track_quat('-Z','Y').to_euler()
        return o
    at=np.array([.013,-.119,-.021]) if first else np.array([-.336,.092,.712])
    focus=at+([0,.003,.0] if first else [0,0,-.012])
    p=at+([.428,.218,.476]if first else [0,-.498,.335])
    def area(name,offset,energy,hue,w,h):
        d=bpy.data.lights.new(name,'AREA')
        d.energy=energy;d.shape='RECTANGLE';d.color=hue
        d.size=w;d.size_y=h
        add(name,d,at+offset,at)
    area('大柔光',(.218,-.05,.695),14,(.86,.905,1.),.69,.34)
    area('轮廓光',(-.423,.29,.395),15,(.88,.94,1.),.46,.16)
    area('暖补光',(-.266,-.426,.103),7,(1.,.82,.55),.411,.19)
    camera=bpy.data.cameras.new('检查机位');camera.clip_start=.004;camera.lens=25.8 if not first else 43
    sc.camera=add('主镜位',camera,p,focus)
    sc.unit_settings.system='METRIC'
    sc.unit_settings.length_unit='MILLIMETERS'

def main():
    source=np.load(temp/'glove.npz',allow_pickle=False)
    v=source['v'];n=source['n'];f=source['f'];meta=json.loads(str(source['meta']))
    ao=shade(v,n,f)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.context.preferences.filepaths.save_version=0
    device='GPU' if environment() else 'CPU'
    scenes=[]
    for j,t in enumerate([None,0,-175,175]):
        sc=bpy.context.scene if j==0 else bpy.data.scenes.new('手套试装')
        sc.name=['01 · 右手曲面母版','02 · 中立握姿','03 · 向右打满','04 · 向左打满'][j]
        bpy.context.window.scene=sc
        scenes.append(sc)
        pairs=[('右手',v,n,False)]
        if t is not None:
            motion=np.fromfile(poses/f'motion{t}.dat',dtype=GFX)
            assert len(motion)==2*len(v)
            pairs=[('左手',motion['p'][:len(v)],motion['n'][:len(v)],True),
                   ('右手',motion['p'][len(v):],motion['n'][len(v):],False)]
            wheel(sc,t*.01)
        for label,pos,normal,mirror in pairs:
            g=bpy.data.collections.new(('01 · 'if mirror else '02 · ')+label)
            sc.collection.children.link(g)
            vi=fi=0
            for batch,key,m,coeff,dv,df in meta:
                faces=f[fi:fi+df]-vi;idx=slice(vi,vi+dv)
                if mirror:
                    mask=faces[:,2]==faces[:,3]
                    faces=faces[:,::-1].copy()
                    faces[mask]=faces[mask][:,[0,2,3,3]]
                part(g,label+' / '+key+' / '+m,pos[idx],normal[idx],faces,mat(m,coeff),ao[idx],batch)
                vi+=dv;fi+=df
        optics(sc,j,device,j==0)
    bpy.context.window.scene=scenes[1]
    for area in bpy.context.screen.areas:
        if area.type=='VIEW_3D':
            v3=area.spaces.active;v3.clip_start=.001
            v3.region_3d.view_perspective='CAMERA'
            v3.overlay.show_overlays=False
    note=bpy.data.texts.new('00 · 车手试装.txt')
    note.write("""场景 01 是沿腕肘方向展开的右手原始曲面，坐标米，尺寸显示毫米。
场景 02～04 为游戏实际求解器在星火 S2 的中立、向右和向左极限三个姿态快照。
每一侧手的手指、拼布、线迹与腕口独立可编辑。方向盘是接触检查夹具。
运行时从右手母版按车型选择轮轴、手背底色与线迹，再实时计算手腕、肘点和袖管截面。
场景快照不包含骨骼，动作求解在 src/gloves32.h。各分件保留名为 occlusion 的遮蔽属性。
源生成命令 python -X utf8 src/gloves32.py --save 。手工编辑请另存。
""")
    bpy.ops.wm.save_as_mainfile(filepath=str(root/'art/Gloves32.blend'),compress=True)
    print('SAVED',len(scenes),'SCENES',len(v),'POINTS')
    for i in (0,1,3):
        sc=scenes[i]
        bpy.context.window.scene=sc
        sc.render.resolution_x=1152;sc.render.resolution_y=648;sc.cycles.samples=23
        sc.render.filepath=str(temp/f'assembly{i}.png')
        bpy.ops.render.render(write_still=True,scene=sc.name)
if __name__=='__main__':main()
