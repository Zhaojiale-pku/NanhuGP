"""南湖飞车 · 总装到游戏网格。常规生成与编辑后重导出共用一个导出器。
blender -b --factory-startup --python-exit-code 1 -P src/works_blender.py -- --save --ao 36
blender -b art/Works.blend --python-exit-code 1 -P src/works_blender.py -- --edited --models 31 --ao 36
"""
import sys, os, argparse
from pathlib import Path
import bpy,numpy as np

here=Path(__file__).resolve().parent
sys.path.insert(0,str(here))
import fleet31_studio as studio
from fleet31_repack import build
stage=here.parent/'.stage33'
studio.tmp=stage
all_cars={29:1,30:0,31:2,32:2,16:5,9:3,15:2,7:0,2:2,1:1,3:0,18:0}

def apply_art(sc,i):
    # 车漆上的四个投影面与游戏顶点坐标保持一致，两侧字样能独立排版。
    image=bpy.data.images.load(str(stage/f'works-{i}.png'))
    image.name=f'{i+1:02} · 车身水贴印刷层'
    image.pack()
    mats=set()
    for obj in sc.objects:
        if 'runtime_batch' not in obj:continue
        mesh=obj.data;mat=mesh.materials[0]
        tag=mat['runtime_tag']
        if tag!=31 and not 36<=tag<=39:continue
        v=np.empty((len(mesh.vertices),3),'f')
        mesh.vertices.foreach_get('co',v.ravel())
        x,y,z=(v+np.array(obj.location)).T
        if tag==31:
            a,b=studio.racing_uv(v).T;u=(36+952*a)/2048;t=(1668+57*(1-b))/2048
        elif tag==36:
            side=1 if x.mean()>0 else -1
            u=.5+side*y/5
            t=((0 if side>0 else 448)+448*(1-z/1.12))/2048
        elif tag==37:u=.5+y/5;t=(896+768*(.5+x/2.2))/2048
        else:u=(.5-x/2.3 if tag==38 else 1.5+x/2.3)*.5;t=(1664+384*(1-z/1.12))/2048
        uv=np.column_stack((u,1-t)).astype('f')
        indices=np.empty(len(mesh.loops),'i4');mesh.loops.foreach_get('vertex_index',indices)
        layer=mesh.uv_layers.new(name='分色与车号')
        layer.uv.foreach_set('vector',uv[indices].ravel())
        if mat in mats:continue
        tree=mat.node_tree
        bs=next(n for n in tree.nodes if n.type=='BSDF_PRINCIPLED')
        tex=tree.nodes.new('ShaderNodeTexImage');tex.image=image;tex.location=(-940,612)
        mix=tree.nodes.new('ShaderNodeMixRGB');mix.location=(-416,671)
        mix.inputs[1].default_value=bs.inputs['Base Color'].default_value
        tree.links.new(tex.outputs[1],mix.inputs[0]);tree.links.new(tex.outputs[0],mix.inputs[2])
        tree.links.new(mix.outputs[0],bs.inputs['Base Color'])
        mats.add(mat)
    if not mats:raise ValueError(f'车号 {i} 无可用印刷面')

def audit(ids):
    """从磁盘重新打开的工程里重新求值，校验轮心和可编辑批次，不写出资源。"""
    import struct
    all_scenes={sc.get('works_car',-1):sc for sc in bpy.data.scenes}
    for i in ids:
        sc=all_scenes[i]
        images=[im for im in bpy.data.images if im.name==f'{i+1:02} · 车身水贴印刷层']
        if len(images)!=1 or not images[0].packed_file:raise ValueError(f'{i} 缺内嵌印刷层')
        p,n,faces,axles,meta,name=build(sc,i)
        batches={row[0] for row in meta}
        if batches!=set(range(11)) or not np.isfinite(p).all() or not np.isfinite(n).all():
            raise ValueError(f'{i} 批次缺失或求值失败')
        with (here.parent/'data'/f'works-{i}.bin').open('rb')as fh:
            magic,_,indices,*pts=struct.unpack('<4sII12f',fh.read(60))
        if not np.allclose(axles,np.array(pts).reshape(4,3),atol=1.e-5):
            raise ValueError(f'{i} 轮心位置偏差')
        if abs(len(faces)*3-indices)>indices*.01:raise ValueError(f'{i} 与游戏网格面数有明显差异')
        print('ASSEMBLY',i,len(faces),len(batches),images[0].size[0],flush=True)
    print('ASSEMBLY OK',len(ids),flush=True)

def main():
    opt=argparse.ArgumentParser(description=__doc__)
    opt.add_argument('--models',default=','.join(map(str,all_cars)))
    opt.add_argument('--ao',type=int,default=36)
    opt.add_argument('--save',action='store_true')
    opt.add_argument('--rebake',help='在完整总装中只重烘这些内部编号，其他车型需保留此前相同的网格与烘焙数据')
    opt.add_argument('--edited',action='store_true')
    opt.add_argument('--audit',action='store_true',help='只读核对总装与已安装的游戏资源')
    a=opt.parse_args(sys.argv[sys.argv.index('--')+1:])
    ids=list(map(int,a.models.split(',')))
    if a.audit:return audit(ids)
    if a.save and (a.edited or ids!=list(all_cars)):raise ValueError('总装需完整生成')
    emit=set(map(int,a.rebake.split(','))) if a.rebake else set(ids)
    if a.rebake and (not a.save or not emit.issubset(ids)):raise ValueError('增量重烘需要完整总装及有效编号')
    for i in set(ids)-emit:
        old=stage/f'works-{i}.bin'
        if not old.is_file() or old.stat().st_mtime_ns<(stage/f'model{i}.npz').stat().st_mtime_ns:
            raise ValueError(f'车型 {i} 缺数据或网格已更新，请将其列入重烘清单')
    if not a.edited:bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.context.preferences.filepaths.save_version=0
    scenes=[]
    for i in ids:
        if a.edited:
            sc=next(q for q in bpy.data.scenes if q.get('works_car',-1)==i)
            packet=build(sc,i)
        else:
            packet=studio.read(i)
            sc=bpy.context.scene if not scenes else bpy.data.scenes.new('车库')
            sc.name=f'{i+1:02} · '+packet[-1]
            sc['external_works']=True;sc['works_car']=i
            sc['说明']='独立涂层与图案，轮毂和卡钳分开。车头朝局部 +Y。'
            groups=studio.geometry(sc,packet,all_cars[i])
            for obj in list(sc.objects):
                if obj.type=='EMPTY' and not obj.children:bpy.data.objects.remove(obj,do_unlink=True)
            if a.save:
                apply_art(sc,i)
                studio.studio(sc,packet,all_cars[i],False)
                sc.render.filepath=f'//../shots/Works-{i}-'
                sc.use_fake_user=True
        if not a.edited and not a.save:packet=build(sc,i)
        # 首次生成保留原始四边面指定的切分方向；重导出时按编辑后的三角面计算。
        if i in emit:
            studio.export(i,packet,a.ao,stage)
            os.replace(stage/f'gt31-{i}.bin',stage/f'works-{i}.bin')
        scenes.append(sc)
    if a.save:
        bpy.context.window.scene=scenes[0]
        bpy.data.texts.new('00 · 总装与导出说明.txt').write('南湖飞车 · 车队总装\n切换右上角场景选择赛车，+Y 向前，单位米。摄影棚灯光和车手可在集合面板切换。\n零件用 runtime_batch、runtime_part、runtime_finish 和材质 runtime_tag 标识，保留轮心空物体。\n图案已打包。运行时按车身局部位置投影，修改印刷稿请同步运行 works_art.py。\n编辑后重新导出参见 src/works_blender.py。')
        bpy.ops.wm.save_as_mainfile(filepath=str(stage/'Works.blend'),compress=True)

if __name__=='__main__':main()
