"""原创车队生成入口。普通 Python、NumPy 与 SciPy 负责曲面，Blender 5.3 负责烘焙和总装。

全部重建时执行 python -X utf8 src/fleet31.py --export --save --ao 48
网格验收时执行 python -X utf8 src/fleet31_check.py
编辑源重开核验命令见 src/fleet31_open.py。手工编辑后回写另见 src/fleet31_repack.py。
预览示例 python -X utf8 src/fleet31.py --models 0,3 --views front,cabin --quick
临时数组和渲染预览仅保存在 src/test-fleet31 下。
未显式传入 --export 或 --save 时不修改正式资源。
"""
from fleet31_body import Skin
from fleet31_wheels import wheels
import fleet31_fascia as face
import fleet31_rear
import fleet31_trim
import fleet31_cabin
from fleet31_geom import MODELS,Build,TEMP,ROOT
import argparse,subprocess,sys
def make(i):
    b=Build(MODELS[i])
    car=Skin(b);car.body()
    wheels(b)
    face.front(car)
    fleet31_rear.rear(car)
    fleet31_trim.trim(car)
    fleet31_cabin.interior(car)
    b.write()

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--models',default='0,1,2,3,4,5')
    p.add_argument('--blender',default='blender')
    p.add_argument('--keep',action='store_true',help='复用 src/test-fleet31 下的本地网格')
    p.add_argument('--export',action='store_true',help='导出游戏网格')
    p.add_argument('--save',action='store_true',help='生成六车 Blender 总装')
    p.add_argument('--views',default='',help='front,rear,side,high,tail,wheel,light,roof,cabin,dash,pilot')
    p.add_argument('--ao',type=int,default=48,help='烘焙 AO 射线数，预览可设为 0')
    p.add_argument('--samples',type=int,default=12)
    p.add_argument('--width',type=int,default=1152)
    p.add_argument('--prefix',default='screen')
    p.add_argument('--quick',action='store_true')
    a=p.parse_args()
    if not a.keep:
        for j in map(int,a.models.split(',')):make(j)
    if a.export or a.views or a.save:
        argv=[a.blender,'--background','--factory-startup','--python-exit-code','1','--python',str(ROOT/'src/fleet31_studio.py'),'--',
            '--models',a.models,'--ao',str(a.ao),'--prefix',a.prefix,'--width',str(a.width),'--samples',str(a.samples)]
        if a.views:argv.extend(['--views',a.views])
        if a.export:argv.append('--export')
        if a.save:argv.append('--save')
        if a.quick:argv.append('--quick')
        subprocess.run(argv,cwd=ROOT,check=True)
