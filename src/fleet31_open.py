"""在保存后独立重开 Blender 总装并与当前游戏网格逐一比对。

& blender --background art/Grid-31.blend --python-exit-code 1 --python src/fleet31_open.py
可选 -- --preview cabin 单独渲染六车的指定镜位至本地检查目录。
"""
from pathlib import Path
import bpy,sys,numpy as np,struct
from mathutils import Vector

base=Path(__file__).resolve().parents[1]
header=struct.Struct('<4sII12f11I')
args=sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else []

def check():
    assert len(bpy.data.scenes)==6
    assert any(t.name.startswith('00 ·')for t in bpy.data.texts)
    assert any(im.packed_file for im in bpy.data.images if im.source=='FILE')
    if '--preview' in args:
        sys.path.insert(0,str(base/'src'))
        from fleet31_studio import environment
        device='GPU' if environment() else 'CPU'
    for scene in sorted(bpy.data.scenes,key=lambda s:s['fleet_index']):
        i=scene['fleet_index']
        bpy.context.window.scene=scene
        bpy.context.view_layer.update()
        raw=(base/f'data/gt31-{i}.bin').read_bytes()
        magic,nv,ni,*values=header.unpack_from(raw)
        assert magic==b'458S'
        points=np.ndarray((nv,3),'<f4',raw,header.size,strides=(24,4))
        tags=np.ndarray((nv,),'u1',raw,header.size+23,strides=(24,))
        assert len([o for o in scene.objects if o.type=='EMPTY'])==7
        assert len([o for o in scene.objects if o.type=='CAMERA'])>=11
        assert len(scene.collection.children)==12
        occupants=next(g for g in scene.collection.children if g.name.startswith('11 '))
        assert occupants.hide_render and occupants.hide_viewport
        occupants.hide_viewport=False
        bpy.context.view_layer.update()
        v0=0;uv=0;mt=0;max_d=0
        parts=[o for o in scene.objects if 'runtime_batch' in o]
        for o in sorted(parts,key=lambda o:(o['runtime_batch'],o['runtime_part'],o['runtime_finish'])):
            mesh=o.data
            assert o.type=='MESH'
            assert len(mesh.materials)==1
            tag=mesh.materials[0]['runtime_tag']
            if o['runtime_part']=='33 · 多功能方向盘':tag+=40
            local=np.empty((len(mesh.vertices),3),dtype='f')
            mesh.vertices.foreach_get('co',local.ravel())
            mat=np.array(o.matrix_world)
            world=local@mat[:3,:3].T+mat[:3,3]
            d=np.abs(world-points[v0:v0+len(local)]).max()
            assert d<.000025,(scene.name,o.name,d)
            assert np.all(tags[v0:v0+len(local)]==tag),(o.name,tag)
            v0+=len(local);mt+=1;max_d=max(max_d,float(d))
            if tag in (32,33,34,35):
                assert len(mesh.uv_layers)==1;uv+=1
        assert nv==v0 and uv==4
        occupants.hide_viewport=True
        print('ASSEMBLY',i,scene.name,mt,nv,ni//3,round(max_d,8),flush=True)
        if '--preview' in args:
            name=args[args.index('--preview')+1]
            camera=next(o for o in scene.objects if o.type=='CAMERA' and o.name.endswith(' · '+name))
            scene.camera=camera
            scene.cycles.device=device
            scene.render.resolution_x=1008;scene.render.resolution_y=567
            scene.cycles.samples=12
            scene.cycles.max_bounces=4;scene.cycles.glossy_bounces=2
            if name=='pilot':occupants.hide_render=False;occupants.hide_viewport=False
            scene.render.filepath=str(base/f'src/test-fleet31/open{i}-{name}.png')
            bpy.ops.render.render(write_still=True,scene=scene.name)
if __name__=='__main__':check()
