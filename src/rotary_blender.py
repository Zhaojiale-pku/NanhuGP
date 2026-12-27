"""南湖飞车 · 转子跑车总装。Blender 后台生成可编辑工程，从求值后的零件导出游戏几何。"""
from pathlib import Path
import os,sys,json
import bpy,numpy as np
from mathutils import Vector
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'src'))
import fleet31_studio as studio
from fleet31_repack import build
temp=studio.tmp=root/'.stage33'
studio.tmp.mkdir(exist_ok=True)
target=temp/'RX7.blend'
bpy.context.preferences.filepaths.save_version=0
if '--edited' not in sys.argv:
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene=bpy.context.scene
    scene.name='南湖飞车 · RX-7'
    pack=studio.read(0)
    groups=studio.geometry(scene,pack,0)
    scene['说明']='车身以米为单位，前方为 +Y。08H 是可翻起的前灯，轴线沿 X。车轮和卡钳独立。'
    hardware=bpy.data.collections.new('12 · 展厅灯与摄影机')
    scene.collection.children.link(hardware)
    pivot=bpy.data.objects.new('翻灯铰链',None)
    pivot.location=(0,1.537,.688)
    pivot.empty_display_size=.045
    groups[0].objects.link(pivot)
    for o in list(scene.objects):
        if o.get('runtime_part','').startswith('08H'):
            o.parent=pivot;o.location-=pivot.location
    scene.render.engine='CYCLES'
    scene.cycles.samples=72
    scene.cycles.use_denoising=True
    scene.render.resolution_x=1920;scene.render.resolution_y=1080
    scene.world=bpy.data.worlds.new('摄影棚')
    scene.world.color=(.095,.108,.127)
    def aim(o):
        o.rotation_euler=(Vector((0,0,.586))-o.location).to_track_quat('-Z','Y').to_euler()
    d=bpy.data.cameras.new('主摄影机')
    cam=bpy.data.objects.new('主摄影机',d);hardware.objects.link(cam)
    cam.location=(4.73,-6.79,1.86);aim(cam);scene.camera=cam;d.lens=53
    for j,(x,y,z,size,depth,power,rgb) in enumerate([
        (-4,.15,3,5.8,.75,690,(.82,.91,1)),(3.4,1.4,2.91,5,.61,550,(1,.936,.87)),
        (.15,-4,2.48,3.2,.67,290,(1,.84,.72)),(-1.2,.79,5.4,4.8,2.2,775,(.97,.983,1.))]):
        d=bpy.data.lights.new('长条灯',type='AREA');d.shape='RECTANGLE';d.size=size;d.size_y=depth
        d.energy=power;d.color=rgb
        o=bpy.data.objects.new('柔光箱 '+str(j+1),d);hardware.objects.link(o);o.location=(x,y,z);aim(o)
    bpy.ops.mesh.primitive_plane_add(size=100,location=(0,0,-.0004))
    floor=bpy.context.object;floor.name='摄影棚地面'
    for c in list(floor.users_collection):c.objects.unlink(floor)
    hardware.objects.link(floor)
    mat=bpy.data.materials.new('半哑地面');mat.use_nodes=True
    inp=mat.node_tree.nodes.get('Principled BSDF').inputs
    inp['Base Color'].default_value=(.028,.032,.043,1);inp['Roughness'].default_value=.38
    floor.data.materials.append(mat)
    bpy.ops.object.select_all(action='DESELECT')
    for screen in bpy.data.screens:
        for area in screen.areas:
            if area.type=='VIEW_3D':
                v=area.spaces.active
                v.overlay.show_overlays=False;v.shading.color_type='MATERIAL'
                v.region_3d.view_distance=5.75;v.region_3d.view_location=Vector((0,0,.6))
                v.region_3d.view_rotation=cam.rotation_euler.to_quaternion();v.clip_start=.01
    bpy.ops.wm.save_as_mainfile(filepath=str(target),compress=True)
else:
    scene=bpy.context.scene
    if scene.get('fleet_index')!=0 or not scene.objects.get('翻灯铰链'):raise ValueError('请先打开 RX7.blend')
# 重新取求值网格和自定义分裂法线，离线烘焙车身、驾驶舱与底盘遮蔽。
pack=build(scene,0)
for j,(batch,name,key,mat,vc,fc)in enumerate(pack[4]):
    if name.startswith('08H'):
        pack[4][j]=(batch,name,key,(mat[0]+80,mat[1]),vc,fc)
studio.export(0,pack,48,temp)
os.replace(temp/'gt31-0.bin',temp/'rotary.bin')
print('RX7 saved',len(pack[4]),'parts',len(pack[0]),'vertices',flush=True)
