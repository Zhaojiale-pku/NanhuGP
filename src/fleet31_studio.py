"""以 Blender 5.3 打开六车网格，烘焙顶点遮蔽、独立导出 458S 布局、渲染并保存总装。
只接受 fleet31.py 在本机生成的无 pickle 数组。标头沿用游戏的二进制格式。
"""
from pathlib import Path
import bpy, numpy as np, sys, argparse, json, os, math, struct, time
from mathutils import Vector
from mathutils.bvhtree import BVHTree
root=Path(__file__).resolve().parent.parent
tmp=root/'src/test-fleet31'
eyes=np.array([(-.336,-.377,1.057),(-.357,-.383,1.147),(-.336,-.307,1.180),
               (-.333,-.220,.959),(-.358,-.296,1.352),(0,-.218,.874)])

def arguments():
    p=argparse.ArgumentParser()
    p.add_argument('--models',default='0')
    p.add_argument('--views',default='')
    p.add_argument('--samples',default=12,type=int)
    p.add_argument('--width',default=1152,type=int)
    p.add_argument('--prefix',default='screen')
    p.add_argument('--ao',default=0,type=int)
    p.add_argument('--save',action='store_true')
    p.add_argument('--export',action='store_true')
    p.add_argument('--quick',action='store_true')
    return p.parse_args(sys.argv[sys.argv.index('--')+1:])

def read(i):
    with np.load(tmp/f'model{i}.npz',allow_pickle=False) as packet:
        return packet['v'],packet['n'],packet['f'],packet['centers'],json.loads(str(packet['meta'])),str(packet['title'])

def batches(pack):
    v,n,f,_,meta,_=pack
    va=fa=0
    for batch,name,key,mat,vc,fc in meta:
        yield batch,name,key,mat,v[va:va+vc],n[va:va+vc],f[fa:fa+fc]-va
        va+=vc;fa+=fc
    assert va==len(v) and fa==len(f)

def environment():
    pref=bpy.context.preferences.addons['cycles'].preferences
    for typ in ['OPTIX','CUDA']:
        try:
            pref.compute_device_type=typ;pref.get_devices()
            for d in pref.devices:d.use=d.type==typ
            if any(d.use for d in pref.devices):
                print('DEVICE',typ,flush=True);return True
        except Exception as e:print('device',e)
    return False

def rgb(c):
    return tuple((((i/255.+.055)/1.055)**2.4 if i>10 else i/3294.6) for i in bytes.fromhex(c))+(1.,)

def shader(mat,key,code):
    tag,col,metal,rough,coat,emission=code
    mat.diffuse_color=rgb(col);mat.metallic=metal;mat.roughness=rough
    mat['runtime_tag']=tag;mat['srgb']=col
    mat.use_nodes=True;tree=mat.node_tree;nodes=tree.nodes
    bs=nodes.get('Principled BSDF')
    for name,val in [('Base Color',rgb(col)),('Metallic',metal),('Roughness',rough),('Coat Weight',coat),('Coat Roughness',.073 if tag==1 else .119),
                     ('Emission Color',rgb(col)),('Emission Strength',emission)]:
        bs.inputs[name].default_value=val
    if tag in (1,6,7,8,12,15,16,24,29):
        tc=nodes.new('ShaderNodeTexCoord');tc.location=(-900,100)
        tex=nodes.new('ShaderNodeTexNoise');tex.location=(-675,100)
        bump=nodes.new('ShaderNodeBump');bump.location=(-336,43)
        tex.inputs['Scale'].default_value={1:420,6:890,7:615,12:790,16:486,29:265}.get(tag,735)
        tex.inputs['Detail'].default_value=3.
        bump.inputs['Strength'].default_value={1:.16,6:.39,29:.32}.get(tag,.32)
        bump.inputs['Distance'].default_value={1:.000046,8:.000072,29:.00042}.get(tag,.00026)
        tree.links.new(tc.outputs['Object'],tex.inputs['Vector'])
        tree.links.new(tex.outputs['Fac'],bump.inputs['Height'])
        tree.links.new(bump.outputs[0],bs.inputs['Normal'])
        if tag==1:tree.links.new(bump.outputs[0],bs.inputs['Coat Normal'])
    if tag in (2,3):
        tr=nodes.new('ShaderNodeBsdfTransparent');tr.location=(-220,-540)
        tr.inputs[0].default_value=rgb('b7c7d2' if tag==2 else 'eff8fd')
        F=nodes.new('ShaderNodeFresnel');F.location=(-260,365)
        F.inputs['IOR'].default_value=1.535 if tag==2 else 1.30
        bs.inputs['Base Color'].default_value=rgb('eceffd')
        bs.inputs['Metallic'].default_value=1
        m=nodes.new('ShaderNodeMixShader');m.location=(280,100)
        out=nodes.get('Material Output');out.location=(525,100)
        geo=nodes.new('ShaderNodeNewGeometry');geo.location=(-510,440)
        back=nodes.new('ShaderNodeMath');back.operation='MULTIPLY_ADD';back.location=(-213,536)
        back.inputs[1].default_value=-.974;back.inputs[2].default_value=1.
        tree.links.new(geo.outputs['Backfacing'],back.inputs[0])
        Fres=nodes.new('ShaderNodeMath');Fres.operation='MULTIPLY';Fres.location=(32,413)
        tree.links.new(back.outputs[0],Fres.inputs[0]);tree.links.new(F.outputs[0],Fres.inputs[1])
        tree.links.new(Fres.outputs[0],m.inputs[0])
        tree.links.new(tr.outputs[0],m.inputs[1])
        tree.links.new(bs.outputs[0],m.inputs[2])
        tree.links.new(m.outputs[0],out.inputs['Surface'])

def geometry(sc,pack,i):
    groups={}
    cache={}
    pivots={}
    sc['fleet_index']=i
    sc['驾驶眼位']=tuple(eyes[i])
    sc.unit_settings.system='METRIC';sc.unit_settings.scale_length=1.
    labels=['01 外壳、内饰、灯组','02 透明部件','03 右后轮','04 右后卡钳','05 左后轮','06 左后卡钳','07 左前轮','08 左前卡钳','09 右前轮','10 右前卡钳','11 车手']
    for tag,name in [(2,'右后轮'),(4,'左后轮'),(6,'左前轮'),(8,'右前轮'),(101,'方向盘'),(29,'时速'),(30,'转速')]:
        batch=tag if tag<10 else 0
        if batch not in groups:
            groups[batch]=bpy.data.collections.new(labels[batch]);sc.collection.children.link(groups[batch])
        empty=bpy.data.objects.new(f'{i+1:02} · {name}轴心',None)
        empty.empty_display_type='PLAIN_AXES';empty.empty_display_size=.05
        groups[batch].objects.link(empty)
        if tag<10:
            center=pack[3][(tag-2)//2]
            axis=(1,0,0)
        elif tag==101:
            center=eyes[i]+(0,[.469,.492,.485,.482,.499,.483][i],[-.341,-.345,-.366,-.322,-.352,-.312][i])
            axis=(0,-1,.287 if i in(2,4) else .213)
        else:
            shift=[(0,.115),(-.132,.132),(-.093,.093),(0,.115),(-.132,.132),(-.143,.143)][i][tag-29]
            axis=(0,-1,.185)
            center=eyes[i]+(shift,.655,-.222 if i==5 else -.305)
            center+=np.array(Vector(axis).normalized())*(.054 if i in(0,2,3)else .067 if i in(1,4)else .038)
        empty.location=tuple(center)
        empty.rotation_mode='AXIS_ANGLE'
        empty.rotation_axis_angle=(0.,*Vector(axis).normalized())
        empty['姿态说明']='沿轴旋转。恢复中立时角度设为 0。'
        pivots[tag]=empty
    for group,name,key,mat,v,n,f in batches(pack):
        if group not in groups:
            groups[group]=bpy.data.collections.new(labels[group]);sc.collection.children.link(groups[group])
        if key not in cache:
            m=bpy.data.materials.new(f'{pack[-1]} / {key}')
            shader(m,key,mat);cache[key]=m
        long=f'{name} · {key}'
        mesh=bpy.data.meshes.new(long);o=bpy.data.objects.new(long,mesh)
        groups[group].objects.link(o)
        # 保留曲面四边形，轮辋与夹钳对象原点直接放在其对应的轮心。
        pivot=101 if name=='33 · 多功能方向盘' else mat[0] if mat[0] in (29,30) else group
        if pivot in pivots:
            o.parent=pivots[pivot];center=np.array(o.parent.location)
        else:
            center=pack[3][(group-2)//2] if 2<=group<10 else np.zeros(3)
            o.location=tuple(center)
        mesh.vertices.add(len(v));mesh.vertices.foreach_set('co',np.ascontiguousarray(v-center,'f').ravel())
        tri=f[:,2]==f[:,3]
        corner=np.ones(f.shape,dtype=bool);corner[:,3]=~tri
        loops=np.array(f[corner],dtype='i4');first=np.r_[0,np.cumsum(4-tri)[:-1]].astype('i4')
        mesh.loops.add(len(loops));mesh.loops.foreach_set('vertex_index',loops)
        mesh.polygons.add(len(f));mesh.polygons.foreach_set('loop_start',first)
        mesh.polygons.foreach_set('use_smooth',np.ones(len(f),dtype=bool))
        mesh.update(calc_edges=True,calc_edges_loose=False)
        mesh.normals_split_custom_set_from_vertices(n.tolist())
        mesh.materials.append(cache[key]);o['runtime_batch']=group
        o['runtime_part']=name;o['runtime_finish']=key
        if 32<=mat[0]<=35:
            q=v[:,(0,2)];uv=(q-q.min(0))/np.maximum(np.ptp(q,axis=0),1.e-6)
            layer=mesh.uv_layers.new(name='实时画面')
            layer.uv.foreach_set('vector',np.ascontiguousarray(uv[loops],'f').ravel())
    groups[10].hide_render=True;groups[10].hide_viewport=True
    return groups

def studio(sc,pack,i,gpu):
    sc.render.engine='CYCLES'; sc.cycles.device='GPU' if gpu else 'CPU'
    sc.cycles.samples=112;sc.cycles.use_denoising=True
    sc.cycles.max_bounces=8;sc.cycles.glossy_bounces=4
    sc.cycles.diffuse_bounces=3;sc.cycles.transparent_max_bounces=14
    sc.cycles.sample_clamp_indirect=6.5;sc.cycles.adaptive_threshold=.012
    sc.render.resolution_x=3200;sc.render.resolution_y=1800;sc.render.resolution_percentage=100
    sc.render.image_settings.file_format='PNG';sc.render.image_settings.color_mode='RGB'
    sc.render.filepath=f'//../shots/GT31-{i}-'
    sc.view_settings.view_transform='AgX';sc.view_settings.look='AgX - Medium High Contrast'
    sc.view_settings.exposure=-.64
    world=bpy.data.worlds.new('灰棚与天井');sc.world=world;world.use_nodes=True
    t=world.node_tree;bg=t.nodes['Background'];bg.inputs[1].default_value=.215
    # 独立光棚，额外的包围光仅取 Poly Haven Studio Small 09（CC0）。
    source=root/'art/source30/studio_small_09-30.hdr'
    if source.exists():
        env=t.nodes.new('ShaderNodeTexEnvironment');env.location=(-360,180)
        env.image=bpy.data.images.load(str(source),check_existing=True)
        if not env.image.packed_file:env.image.pack()
        t.links.new(env.outputs[0],bg.inputs[0])
    crew=bpy.data.collections.new('12 摄影棚与镜位');sc.collection.children.link(crew)
    def add(name,asset,p):
        o=bpy.data.objects.new(name,asset);crew.objects.link(o);o.location=p;return o
    def box(name,d,p,mat):
        xx,yy,zz=np.array(d)*.5
        pts=[(x*xx,y*yy,z*zz)for z in(-1,1)for y in(-1,1)for x in(-1,1)]
        faces=[(0,2,3,1),(4,5,7,6),(0,1,5,4),(3,2,6,7),(2,0,4,6),(1,3,7,5)]
        me=bpy.data.meshes.new(name);me.from_pydata(pts,[],faces);me.update()
        o=add(name,me,p);me.materials.append(mat)
    def light(name,p,target,w,h,e,c,spin=0):
        d=bpy.data.lights.new(name,'AREA');d.shape='RECTANGLE'
        d.size=w;d.size_y=h;d.energy=e;d.color=c
        o=add(name,d,p);o.rotation_euler=(Vector(target)-Vector(p)).to_track_quat('-Z','Y').to_euler()
        o.rotation_euler.rotate_axis('Z',spin)
        if name in ('顶灯柔光','仪表补光'):
            o.visible_glossy=False;o.visible_transmission=False
    mat=bpy.data.materials.new('水磨石')
    shader(mat,'水磨石',(29,'303137',.17,.248,.17,0))
    box('水磨石',(90,90,.124),(0,0,-.065),mat)
    mat=bpy.data.materials.new('灰幕');shader(mat,'灰幕',(14,'18191e',0,.595,0,0))
    for k in (-1,1):
        box('灰幕',(25,.24,8),(0,k*10,3.85),mat)
        box('灰幕',(.24,25,8),(k*12,0,3.85),mat)
    light('天窗',(-1.4,.72,5.64),(0,0,.2),6.82,1.34,640,(.79,.871,1),1.44)
    light('主柔光布',(3.83,3.28,5.6),(0,0,.2),6.34,2.16,810,(1,.93,.864),.56)
    light('右侧立面',(5.37,-.53,2.0),(0,0,.3),7.16,.384,420,(.8,.88,1))
    light('左侧立面',(-4.25,-1.14,3.02),(0,0,.4),7.88,.524,690,(.63,.762,1),.05)
    light('尾缘',(.82,-4.46,2.94),(0,0,.36),5.58,.918,531,(1,.875,.717))
    light('前缘',(-.44,5.11,2.56),(0,.32,.425),3.83,1.03,255,(.885,.95,1))
    scale=[.953,1.058,.934,1.01,1.083,1.086][i]
    up=[.628,.669,.679,.570,.771,.502][i]
    rear=pack[3][0];front=pack[3][3]
    eye=eyes[i]
    light('顶灯柔光',eye+(.18,-.08,.096),eye+(0,.47,-.295),.284,.131,4.17,(.913,.946,1.0))
    light('仪表补光',eye+(.06,-.02,-.098),eye+(0,.47,-.295),.314,.201,1.63,(1.0,.921,.825))
    poses={
        'cabin':(eye,eye+(.057,1,-.326),14,8.0),
        'pilot':(eye+(.710,.295,.008),eye+(.02,0,-.113),28,6.8),
        'dash':(eye+(.064,.031,-.037),eye+(.055,.492,-.287),25,9.4),
        'front':((5.7*scale,7.36*scale,1.37*scale),(0,.17,up),66,7.1),
        'rear':((-5.86*scale,-7.3*scale,1.51*scale),(0,-.19,up),68,7.1),
        'side':((8.53*scale,-.349,1.054),(0,0,up),55,7.1),
        'high':((5.4*scale,5.86*scale,4.73*scale),(0,0,up),61,8.4),
        'tail':((2.05*scale,-7.45*scale,1.044),(0,-1.58,up*.96),85,6.3),
        'wheel':((3.56,front[1]+1.22,.588),(.921,front[1],front[2]),91,6.3),
        'light':((2.52*scale,4.59*scale,1.19),(.49,2.037*scale,up*.78),89,5.6),
        'roof':((.001,.01,8.64*scale),(0,.001,.0),57,8.8)}
    cameras={}
    for name,(p,tgt,lens,stop) in poses.items():
        d=bpy.data.cameras.new(name);camera=add(f'{i+1:02} · {name}',d,p)
        v=Vector(tgt)-Vector(p);camera.rotation_euler=v.to_track_quat('-Z','Y').to_euler()
        d.lens=lens;d.clip_start=.012;d.dof.use_dof=True
        d.dof.focus_distance=v.length-(.91 if name in ('front','rear')else .028 if name=='dash' else .35 if name=='cabin' else .15)
        d.dof.aperture_fstop=stop;d.dof.aperture_blades=9
        cameras[name]=camera
    sc.camera=cameras['front']
    return cameras

def racing_uv(p):
    # 遮阳带沿弯曲玻璃展开，保留 73 x 10 的原始网格时按弧段编号取样。
    if len(p)==730:
        return np.column_stack((np.tile(np.linspace(1,0,73),10),np.repeat(np.linspace(0,1,10),73)))
    q=p[:,(0,2)].copy();q[:,0]*=-1
    return (q-q.min(0))/np.maximum(1.e-6,np.ptp(q,axis=0))

def export(i,pack,samples,destination=None):
    start=time.time()
    dtype=np.dtype([('p','<f4',3),('n','<i2',3),('ao','<i2'),('c','u1',4)])
    counts=np.zeros(11,dtype='i4')
    parts=[];indices=[];offset=0
    for batch,name,key,code,p,n,f in batches(pack):
        verts=np.empty(len(p),dtype=dtype)
        verts['p']=p
        verts['n']=np.rint(np.clip(n,-1,1)*32767).astype('<i2')
        verts['ao']=32767
        # 游戏指针按 29、30 运动。转动的方向盘额外加 40，保留底层材质可逆标签。
        tag=code[0]+(40 if name=='33 · 多功能方向盘' else 0)
        verts['c'][:]=[*bytes.fromhex(code[1]),tag]
        if tag==31:
            verts['c'][:,:2]=np.rint(racing_uv(p)*255).astype('u1')
        if 32<=tag<=35:
            # 镜面和导航独占各自一张几何片。只在游戏网格中复用 RG 存 0..1 UV。
            # 原点为驾驶舱看去的左下方，纹理本身不在导出器里翻转。
            q=p[:,(0,2)]
            uv=(q-q.min(0))/np.maximum(1.e-6,np.ptp(q,axis=0))
            verts['c'][:,:2]=np.rint(uv*255).astype('u1')
        tr=np.concatenate([f[:,(0,1,2)],f[f[:,2]!=f[:,3]][:,(0,2,3)]])
        # 删除任何零面积的面，保持稳定索引。
        xyz=p[tr]
        area=np.sum(np.cross(xyz[:,1]-xyz[:,0],xyz[:,2]-xyz[:,0])**2,axis=1)
        tr=tr[area>1e-19]
        parts.append(verts);indices.append(tr+offset);offset+=len(p);counts[batch]+=tr.size
    v=np.concatenate(parts);idx=np.vstack(indices).astype('<u4')
    assert idx.size==counts.sum() and idx.max()<len(v) and counts[:10].min()>0
    assert np.all(np.isfinite(v['p'])) and np.max(np.abs(v['p']))<2.5
    if samples:
        a,b=counts[0]//3,(counts[0]+counts[1])//3
        c=(counts[:10].sum())//3
        tree=BVHTree.FromPolygons(v['p'].tolist(),np.vstack([idx[:a],idx[b:c]]).tolist(),all_triangles=True)
        mask=np.flatnonzero(~np.isin(v['c'][:,3],[2,3,18,19,20,21,29,30,32,33,34,35]))
        rays=[]
        for l in range(samples):
            z=1-2*(l+.5)/samples;r=(1-z*z)**.5;s=2.399963*l
            rays.append(Vector((math.cos(s)*r,math.sin(s)*r,z)))
        def cast(p,n):
            normal=Vector(n).normalized();point=Vector(p)+normal*.00115
            w=t=0.
            for r in rays:
                d=normal.dot(r)
                if d<.075:continue
                hit=tree.ray_cast(point,r,.35)[3]
                if hit is not None:t+=d*(1-hit/.35)**1.82
                w+=d
            return max(0,min(32767,round(32767*(1-t/max(w,.01)))))
        v['ao'][mask]=[cast(p,n)for p,n in zip(v['p'][mask].tolist(),v['n'][mask].tolist())]
    file=(Path(destination) if destination else root/'data')/f'gt31-{i}.bin'
    with file.with_suffix('.bin.tmp').open('wb') as stream:
        stream.write(struct.pack('<4sII12f11I',b'458S',len(v),idx.size,*pack[3].ravel(),*counts))
        stream.write(v.tobytes());stream.write(idx.tobytes())
    os.replace(file.with_suffix('.bin.tmp'),file)
    print('PACK',i,len(v),len(idx),samples,round(time.time()-start,2),counts,flush=True)

def main():
    a=arguments()
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.context.preferences.filepaths.save_version=0
    models=list(map(int,a.models.split(',')))
    if a.save and models!=list(range(6)):raise ValueError('总装须包含完整六车')
    gpu=environment() if a.views or a.save else False
    scenes=[]
    for j,i in enumerate(models):
        source=read(i)
        print('BUILD',i,source[-1],flush=True)
        if a.export:export(i,source,a.ao)
        if not (a.views or a.save):continue
        sc=bpy.context.scene if j==0 else bpy.data.scenes.new(f'赛道车库 {j}')
        sc.name=f'{i+1:02} · '+source[-1]
        bpy.context.window.scene=sc
        groups=geometry(sc,source,i)
        cameras=studio(sc,source,i,gpu)
        if a.views:
            sc.render.resolution_x=a.width;sc.render.resolution_y=round(a.width*.5625)
            sc.cycles.samples=a.samples
            if a.quick:sc.cycles.max_bounces=3;sc.cycles.glossy_bounces=2
            for name in a.views.split(','):
                sc.camera=cameras[name]
                if name=='pilot':
                    groups[10].hide_render=False;groups[10].hide_viewport=False
                sc.render.filepath=str(tmp/(a.prefix+str(i)+'-'+name+'.png'))
                bpy.ops.render.render(write_still=True,scene=sc.name)
                if name=='pilot':
                    groups[10].hide_render=True;groups[10].hide_viewport=True
                print('SHOT',i,name,flush=True)
        sc.camera=cameras['front'];sc.render.resolution_x=3200;sc.render.resolution_y=1800
        sc.cycles.max_bounces=8;sc.cycles.glossy_bounces=4
        sc.cycles.samples=112;sc.render.filepath=f'//../shots/GT31-{i}-'
        scenes.append(sc)
    if a.save:
        bpy.context.window.scene=scenes[0]
        notes=bpy.data.texts.new('00 · 六车总装使用说明.txt')
        notes.write("""驰境 · 原创车队 31

切换顶部场景选择器可查看六台独立完整车辆。+Y 向前，+Z 向上，单位为米。
每车分为外壳内饰、透明件、四轮、四卡钳、车手、摄影棚与镜位。
默认隐藏车手。需要展示时同时启用集合 11 的屏幕和相机按钮。
轮胎、方向盘和双表针各有独立空物体。以「轴角」第一项改变角度。
实车镜面与导航 UV 已写入网格，实时画面来自游戏，离线摄影棚不模拟游戏赛道。
按 F12 生成 3200×1800 静帧，摄影棚环境光采用 Poly Haven 的 Studio Small 09 (CC0)。
https://polyhaven.com/a/studio_small_09

源文件由 src/fleet31.py 生成。直接编辑后请另存为，避免程序重建时覆盖。
编辑后回写局部几何需要保留零件自定义属性。命令和支持范围详见 src/fleet31_repack.py。
编辑器的轴心控制不含人物骨骼。在编辑器里转动方向盘时，车手手臂不会跟随。
""")
        for area in bpy.context.screen.areas:
            if area.type=='VIEW_3D':
                area.spaces.active.region_3d.view_perspective='CAMERA'
                area.spaces.active.overlay.show_overlays=False
                area.spaces.active.clip_start=.015
        bpy.ops.wm.save_as_mainfile(filepath=str(root/'art/Grid-31.blend'),compress=True)
        print('SAVED',len(scenes),flush=True)
if __name__=='__main__':main()
