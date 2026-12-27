"""将手工编辑过的 Blender 总装重新导出到本地检查目录。

& blender --background art/Grid-31.blend --python-exit-code 1 --python src/fleet31_repack.py -- --models 0,1,2,3,4,5 --ao 48
python -X utf8 src/fleet31_check.py --data src/test-fleet31/repack

每件保留一份已有材质；复制零件时保留 runtime_batch、runtime_part、runtime_finish。
以当前求值后的几何与法线为准，支持变换、现有零件的编辑和常规网格修改器。
固定四轮中心和游戏仪表锚点，不要直接改轴。导出到 src/test-fleet31/repack，
不会覆盖 data 中的游戏文件。修改了镜面、路书轮廓后会按新范围重建 UV。
"""
import argparse,sys
from pathlib import Path
import bpy
import numpy as np

here=Path(__file__).resolve().parent
sys.path.insert(0,str(here))
from fleet31_studio import export

def build(scene,index):
    bpy.context.window.scene=scene
    for group in scene.collection.children:
        if group.name.startswith('11 '):group.hide_viewport=False
    bpy.context.view_layer.update()
    dg=bpy.context.evaluated_depsgraph_get()
    verts=[];normals=[];polys=[];meta=[];size=0
    objects=[o for o in scene.objects if 'runtime_batch' in o]
    objects.sort(key=lambda o:(o['runtime_batch'],o['runtime_part'],o['runtime_finish'],o.name))
    collection_tags=set()
    wheels={}
    for original in objects:
        batch=original['runtime_batch'];name=original['runtime_part'];key=original['runtime_finish']
        if not (0<=batch<=10):raise ValueError(f'{original.name} 批次无效')
        if batch in (2,4,6,8) and original.parent is not None:
            wheels[batch]=np.array(original.parent.matrix_world.translation)
        evaluated=original.evaluated_get(dg)
        if evaluated.type!='MESH':raise ValueError(f'{original.name} 只接受网格')
        me=evaluated.to_mesh()
        try:
            if len(me.materials)!=1:raise ValueError(f'{original.name} 需要拆分成单一材质的零件')
            mat=me.materials[0]
            tag=int(mat['runtime_tag']);rgb=str(mat['srgb'])
            if tag in (32,33,34,35):
                if tag in collection_tags:raise ValueError(f'实时纹理 {tag} 应合并为同一个零件')
                collection_tags.add(tag)
            if not me.polygons:continue
            # 按顶点和环法线组合重建硬边，后者可能来自法线编辑修改器。
            vs=np.empty((len(me.vertices),3),'f');me.vertices.foreach_get('co',vs.ravel())
            tri=np.empty((len(me.loop_triangles),3),'i4')
            me.loop_triangles.foreach_get('loops',tri.ravel())
            ids=np.empty(len(me.loops),'i4');me.loops.foreach_get('vertex_index',ids)
            ns=np.empty((len(me.loops),3),'f');me.corner_normals.foreach_get('vector',ns.ravel())
            matrix=np.array(evaluated.matrix_world)
            basis=matrix[:3,:3]
            if np.linalg.det(basis)<0:tri=tri[:,::-1]
            ns=ns@np.linalg.inv(basis)
            ns/=np.maximum(np.linalg.norm(ns,axis=1,keepdims=True),1.e-8)
            keys=np.column_stack((ids,np.rint(ns*8192).astype('i4')))
            _,first,inverse=np.unique(keys,axis=0,return_index=True,return_inverse=True)
            vs=vs[ids[first]]@basis.T+matrix[:3,3]
            ns=ns[first]
            f=inverse.ravel()[tri].astype('i4')
            f=np.column_stack((f,f[:,2]))+size
            verts.append(vs.astype('f'));normals.append(ns.astype('f'));polys.append(f)
            meta.append((batch,name,key,(tag,rgb),len(vs),len(f)))
            size+=len(vs)
        finally:
            evaluated.to_mesh_clear()
    if len(wheels)!=4:raise ValueError('缺失四轮参考点')
    if not scene.get('external_works',False) and collection_tags!={32,33,34,35}:raise ValueError('后视镜或路书缺失')
    centers=np.stack([wheels[k]for k in (2,4,6,8)])
    return np.vstack(verts),np.vstack(normals),np.vstack(polys),centers,meta,scene.name

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--models',default='0,1,2,3,4,5')
    p.add_argument('--ao',default=48,type=int)
    args=p.parse_args(sys.argv[sys.argv.index('--')+1:] if '--' in sys.argv else [])
    target=here/'test-fleet31'/'repack'
    target.mkdir(parents=True,exist_ok=True)
    scenes={sc['fleet_index']:sc for sc in bpy.data.scenes if 'fleet_index' in sc}
    if args.ao<0:raise ValueError('采样数不能为负')
    for i in map(int,args.models.split(',')):
        if i not in scenes:raise ValueError(f'指定场景不存在 {i}')
        export(i,build(scenes[i],i),args.ao,target)
if __name__=='__main__':main()
