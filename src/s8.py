"""南湖 S8。与飞鸿共用中置平台，独立轴距、轮胎、双翼和漆面。
先用普通 Python 放样，再用 Blender 运行同一脚本烘焙。
"""
from pathlib import Path
import sys

root=Path(__file__).resolve().parents[1]
stage=root/'.stage33'/'s8'

def build():
    from dataclasses import replace
    import numpy as np
    import fleet31_geom as geom
    from fleet31_geom import MODELS, Build, V, X, Y, Z
    from fleet31_body import Skin
    from fleet31_wheels import wheels
    import fleet31_fascia, fleet31_rear, fleet31_trim, fleet31_cabin

    spec=replace(MODELS[3], title='南湖',grade='S8',length=4.528,width=1.938,
                 wb=2.65,front=1.28,tire=.3575,rim=.27,tw=.238,rw=.30,
                 color='cb241d',sill=.113)
    b=Build(spec)
    s=Skin(b)
    s.body()
    wheels(b)
    fleet31_fascia.front(s)
    fleet31_rear.rear(s)
    fleet31_trim.trim(s)
    fleet31_cabin.interior(s)

    b.section('南湖赛道套件 / 翼面与桥架')
    # 倒置翼型，尾缘上挑。翼面按横向分段，中央避开后舱检修盖。
    for j in range(2):
        span=.896
        profile=[]
        for x in np.linspace(-span,span,25):
            a=x/span
            chord=.207 if not j else .076
            t=np.linspace(0,1,18)
            thick=.11*chord*np.sqrt(t)*(1-t)
            z0=1.125+.042*j+.039*a*a
            y0=-1.90-.212*j-.073*a*a
            y=y0-t*chord
            z=z0+.042*t*t-.012*t
            profile.append(np.array([(x,m,n) for m,n in zip(np.r_[y,y[-2:0:-1]],np.r_[z+thick,(z-thick)[-2:0:-1]])]))
        b.grid('碳纤',np.stack(profile),Z,loop=True)
    for k in (-1,1):
        x=.903*k
        b.prism('车漆',[V(x,y,z) for y,z in [(-1.939,1.14),(-1.998,1.23),(-2.279,1.252),(-2.26,1.098),(-2.15,1.06),(-1.968,1.094)]],k*X,.015,.003)
        x=.418*k
        h=float(s.deck(x/s.edge(-1.74),-1.74))
        b.prism('碳纤',[V(x,y,z) for y,z in [(-1.642,h-.09),(-1.858,h-.09),(-2.042,1.108),(-1.951,1.126)]],k*X,.03,.005)
        b.box('钛灰',V(x,-1.983,1.111),(.071,.154,.026),.009)
        b.box('碳纤',V(k*.938,-.085,.126),(.085,1.62,.023),.008)
        # 黑色中央灯罩、拉丝银收边沿发动机盖曲面铺设。
        for material,u,v in [('黑钢琴',.012,.091),('拉丝银',.102,.117)]:
            x,y=np.meshgrid(k*np.linspace(u,v,6),np.linspace(.91,s.yb-.009,44))
            b.grid(material,np.stack((x,y,s.deck(x/s.edge(y),y)+.0026),-1),Z)
    b.section('南湖赛道套件 / 前分流器')
    b.box('碳纤',V(0,2.143,.103),(1.67,.257,.022),.009)
    geom.TEMP=stage
    stage.mkdir(parents=True,exist_ok=True)
    b.write()

def bake():
    sys.path.insert(0,str(root/'src'))
    import fleet31_studio as studio
    studio.tmp=stage
    packet=studio.read(3)
    studio.export(3,packet,48,stage)
    (stage/'gt31-3.bin').replace(stage/'s8.bin')

if __name__=='__main__':
    if 'bpy' in sys.modules or '--blender' in sys.argv:bake()
    else:build()
