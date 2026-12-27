"""用本地 Python 生成截面数据，再在 Blender 中组装和烘焙。"""
from works_body import *
import sys

def build(i):
    from works_rally import evo,subaru,audi,lancia
    car=CARS[i];b=WorksBuild(car);s=WorksSkin(b)
    s.body()
    glass_trim(s)
    cabin(s)
    if i in (29,30,31,32,18,15):
        {29:evo,30:subaru,31:audi,32:lancia,18:subaru,15:audi}[i](s)
    elif i in (16,9):
        from works_hero import mazda,mclaren
        (mazda if i==16 else mclaren)(s)
    else:
        from works_road import build_road
        build_road(s)
    wheels(b)
    b.design=i
    b.write()

if __name__=='__main__':
    geom.TEMP=ROOT/'.stage33'
    for i in (list(map(int,sys.argv[1:])) or CARS):
        build(i)
