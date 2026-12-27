"""逐沙 17 / AWD。独立设计的短尾两厢越野赛车，正 X 向前，正 Y 向左，单位米。
沿用本项目 fleet31_geom 的基础几何运算。无需实车网格、照片、字体或外部文件。
"""
import struct
import numpy as np
from math import pi
from scipy.interpolate import PchipInterpolator

from fleet31_geom import A, V, X, Y, Z, Build, rect, unit, sat, arc, curve, smooth

# 游戏材质编号与 ridge_shader25.h 共用，透光、发光及制动响应分开。
M = {
    'paint': (11, 'e8e9e1'), 'blue': (12,'16304a'), 'side': (12,'35485d'),
    'trim': (14,'121920'), 'rubber': (15,'191716'), 'grip': (15,'242427'),
    'black': (14,'05090e'), 'carbon': (15,'212934'), 'titanium': (12,'4f5a65'),
    'silver': (71,'b6bec5'), 'edge': (71,'ebe8e1'), 'bronze': (12,'936c38'),
    'alloy': (12,'e3d9c2'), 'orange': (13,'fb5124'), 'red':(12,'69050c'),
    'glass':(16,'263844'), 'stop':(72,'e8110a'), 'head':(73,'f1fcff'),
    'amber':(73,'ff9b11'), 'gold':(12,'ffbe2c'), 'badge':(74,'0a1218'),
    'screen': (73,'65cac4'), 'suede':(14,'272626'),
}
WHEELS = (-1.29,1.27)
# 纵向控制截面。肩线宽、肩线高度、舱顶高、顶侧宽，单调 Hermite 插值。
SECTIONS = A([
    (-2.008,.699,.802,.946,.520),(-1.992,.770,.848,.978,.592),
    (-1.937,.840,.901,1.029,.665),(-1.801,.865,.934,1.104,.693),
    (-1.683,.880,.945,1.233,.669),(-1.442,.889,.939,1.397,.636),
    (-1.223,.886,.925,1.443,.622),(-.793,.851,.901,1.471,.610),
    (-.375,.848,.889,1.483,.606),(-.141,.856,.881,1.457,.607),
    (.158,.864,.879,1.380,.620),(.404,.871,.876,1.260,.647),
    (.785,.882,.865,1.030,.712),(1.010,.882,.853,.949,.741),
    (1.373,.875,.837,.878,.706),(1.718,.859,.791,.812,.634),
    (1.933,.826,.741,.750,.582),(2.002,.737,.704,.710,.539),
    (2.016,.657,.685,.701,.442),
])
SHAPE = PchipInterpolator(SECTIONS[:,0],SECTIONS[:,1:])
AXIS = np.unique(np.r_[np.linspace(-2.008,2.016,178),SECTIONS[:,0],
                       [-1.772,-1.61,-1.566,-1.370,-.629,-.568,.149,.815,.884],
                       [o+v for o in WHEELS for v in [-.418,-.412,-.404,.404,.412,.418]]])


def chassis(x, side=1):
    x = np.atleast_1d(x)
    w,belt,roof,top = SHAPE(x).T
    arch = np.minimum(np.abs(x-WHEELS[0]),np.abs(x-WHEELS[1]))
    cut = .202 + smooth((.418-arch)/.017)*(.128 + np.sqrt(np.maximum(0,.409**2-arch**2)))
    flare = .089 * sat(1-(arch/.632)**2)**.45
    sections = [
        (w-.022+flare,cut), (w+.002+flare,cut+.014),
        (w+.005+flare,cut*.91+belt*.09),
        (w+.006+flare,.58*cut+.42*belt), (w+.009+flare,.29*cut+.71*belt),
        (w+.006+.88*flare,.18*cut+.82*belt), (w-.001+.55*flare,belt-.021),
        (w-.006+.23*flare,belt-.006), (w-.008,belt),
        (w-.022,belt+.016*(roof-belt)), (w-.026,belt+.037*(roof-belt)),
        (w-.028,belt+.07*(roof-belt)), (.79*w+.21*top-.025,belt+.42*(roof-belt)),
        (.36*w+.64*top-.006,belt+.77*(roof-belt)), (top+.019,belt+.931*(roof-belt)),
        (top,belt+.964*(roof-belt)), (.91*top,roof-.008),
        (.67*top,roof+.005),(.42*top,roof+.015),(.18*top,roof+.019),
        (0*top,roof+.020),
    ]
    return np.stack([V(x,side*y,z) for y,z in sections],axis=0)


def body(g):
    for sign in (-1,1):
        surf = chassis(AXIS,sign)
        g.section('分段冲压外板')
        for j in range(len(surf)-1):
            # 玻璃和钢板共用曲面边界与切向，减少腰线折痕。
            mask = np.full(len(AXIS)-1, 'paint',dtype='<U12')
            x = .5*(AXIS[:-1]+AXIS[1:])
            if j == 0:
                mask[:] = 'trim'
            elif j in (9,10):
                mask[(x>-1.661)&(x<.927)] = 'black'
            elif 11 <= j <= 14:
                mask[(x>-1.61)&(x<.884)] = 'trim'
                mask[((x>-1.566)&(x<-.629))|((x>-.568)&(x<.815))] = 'glass'
            elif j >= 15:
                if j == 15:
                    mask[((x>-1.801)&(x<-1.37))|((x>.149)&(x<.884))] = 'black'
                else:
                    mask[((x>-1.772)&(x<-1.37))|((x>.149)&(x<.884))] = 'glass'
            t = np.gradient(surf,axis=1)
            u = np.gradient(surf,axis=0)
            normals = -sign*unit(np.cross(t,u))
            split = np.r_[0,np.nonzero(mask[1:] != mask[:-1])[0]+1,len(mask)]
            for l,r in zip(split,split[1:]):
                g.grid(mask[l],surf[j:j+2,l:r+1],N=normals[j:j+2,l:r+1])
        for at,normal in [(0,-X),(-1,X)]:
            edge = surf[:,at].copy()
            edge[-1,1] = sign*.002
            mid = edge.copy()
            mid[:,1] = 0
            g.grid('blue',[edge[:9],mid[:9]],normal)
            g.grid('paint',[edge[8:],mid[8:]],normal)
        for door in (-.617,.738):
            line = chassis([door],sign)[:10,0]
            g.tube('trim',line+Y*sign*.003,.0037,n=5)
        g.tube('trim',surf[9]+sign*.002*Y,.004,n=5)
        g.box('trim',(-.452,sign*.862,.796),(.155,.026,.034),.014)
        g.box('silver',(-.455,sign*.877,.806),(.132,.006,.011),.004)
        g.box('carbon',(0,sign*.877,.202),(1.75,.104,.092),.032)
        g.box('orange',(0,sign*.931,.182),(1.741,.015,.023),.006)
        for i in range(8):
            g.cyl('titanium',(-.738+i*.211,sign*.932,.227),Y,.008,.01,6)
        g.section('轮拱 · 护板 · 外露紧固件')
        for o in WHEELS:
            xs = np.linspace(o-.414,o+.414,57)
            path = chassis(xs,sign)[1]
            g.tube('trim',path+sign*Y*.004,.016,n=8)
            g.tube('side',path+sign*Y*.013+Z*.009,.007,n=6)
            inner = path.copy()
            inner[:,1] = sign*.603
            g.grid('black',[path,inner])
            g.disk('black',np.vstack([inner,[o+.412,sign*.603,.201],[o-.412,sign*.603,.201]]),sign*Y)
            for p in path[::7]:
                g.cyl('titanium',p+sign*Y*.015,Y,.009,.013,8)
            # 行程受车身约束，绷簧、半轴和导向臂留出转向间隙。
            g.tube('titanium',[(o,sign*.663,.332),(o-.038,sign*.635,.743)],.041,n=12)
            t=np.linspace(0,4.5*2*pi,76)
            g.tube('orange',V(o-.02+.056*np.cos(t),sign*(.651+.056*np.sin(t)),.388+.0114*t),.007,n=5)
            g.tube('silver',[(o-.13,sign*.437,.24),(o,sign*.78,.316)],.022)
            g.box('rubber',(o-.421,sign*.842,.218),(.018,.234,.300),.005)
            g.box('orange',(o-.435,sign*.842,.098),(.011,.226,.041),.003)
        g.section('外后视镜 · 导流片')
        g.tube('trim',[(.598,sign*.825,.957),(.506,sign*1.011,1.044)],.021,n=10)
        g.oval('blue',(.488,sign*1.011,1.059),(.087,.104,.055),24,12)
        g.oval('silver',(.437,sign*1.01,1.061),(.042,.087,.044),20,10)
        g.tube('amber',[(.548,sign*.968,1.061),(.531,sign*1.10,1.061)],.004)
    g.box('carbon',(0,0,.243),(3.86,1.337,.128),.036)
    # 前盖棱线和固定卡扣，按实际上表面高度放置。
    for sign in (-1,1):
        path = chassis(np.linspace(.827,2.009,59),sign)[16]
        g.tube('trim',path+.004*Z,.0036,n=6)
        for k in range(7):
            x = 1.103 + k*.051
            h = float(SHAPE(x)[2])
            g.box('trim',(x,sign*.381,h+.018),(.030,.219,.023),.009)
            g.box('titanium',(x-.012,sign*.381,h+.030),(.005,.201,.003))
        g.oval('silver',(1.757,sign*.47,.813),(.041,.023,.013))
        g.tube('black',[(.941,sign*.594,.977),(.81,-sign*.046,1.071)],.009,n=6)
    g.box('paint',(-.255,0,1.525),(.479,.487,.096),.068)
    g.box('black',(-.012,0,1.523),(.022,.398,.073),.009)
    g.cyl('trim',(-1.01,0,1.488),Z,.037,.047)
    g.tube('trim',[(-1.01,0,1.49),(-1.156,0,1.876)],[.009,.003],n=8)


def fascias(g):
    g.section('前脸 · 短楔式光导 · 发卡式雾灯')
    g.box('trim',(1.982,0,.44),(.146,1.56,.414),.068)
    g.box('black',(2.045,0,.43),(.071,1.218,.325),.026)
    for i in range(-15,16):
        g.box('titanium',(2.082,i*.037,.42),(.021,.004,.274))
    for k in range(8):
        g.box('carbon',(2.09,0,.307+k*.034),(.013,1.132,.007))
    g.box('carbon',(2.021,0,.205),(.20,1.70,.069),.025)
    g.box('orange',(2.118,0,.199),(.018,1.656,.014),.006)
    g.box('black',(2.035,0,.663),(.081,1.127,.113),.027)
    for d in (-1,1):
        g.box('blue',(2.044,d*.669,.431),(.118,.223,.416),.043)
        g.box('black',(2.093,d*.666,.433),(.043,.176,.288),.018)
        for z in range(4):
            g.box('side',(2.118,d*.661,.344+.054*z),(.034,.154,.017),.007)
        # 围绕车体前端弧度弯折的连续面，分列式投射透镜。
        r = np.linspace(0,1,29)
        x = 2.062-.147*r**3
        y = d*(.318+.47*r)
        z = .652+.084*r
        g.grid('trim',[V(x,y,z-.073),V(x,y,z+.055)],X)
        g.tube('head',V(x+.011,y,z+.031),.010,n=8)
        g.tube('amber',V(x[-8:]+.005,y[-8:],z[-8:]-.043),.008,n=6)
        for i in (6,12,18):
            p = A([x[i]+.005,y[i],z[i]-.017])
            g.cyl('titanium',p,X,.036,.025,22)
            g.torus('silver',p+X*.016,X,.028,.004,20)
            g.oval('head',p+X*.013,(.013,.021,.021),16,6)
        g.tube('blue',[(2.085,d*.572,.277),(2.078,d*.507,.587)],.027,n=6)
    g.torus('orange',(2.136,-.315,.396),X,.042,.009,32)
    g.cyl('orange',(2.101,-.315,.443),X,.015,.081,10)
    g.section('尾门 · 分离导流板 · 三段式尾灯')
    g.box('trim',(-1.991,0,.491),(.115,1.531,.552),.053)
    g.box('blue',(-2.021,0,.589),(.087,1.566,.245),.038)
    g.box('black',(-2.022,0,.826),(.078,1.540,.173),.026)
    g.box('blue',(-2.009,0,.938),(.066,1.294,.087),.027)
    g.box('red',(-2.064,0,.865),(.013,1.289,.023),.006)
    g.box('stop',(-2.071,0,.867),(.012,1.196,.010))
    g.box('trim',(-2.061,0,.639),(.046,.599,.171),.017)
    g.box('badge',(-2.089,0,.639),(.014,.524,.132),.005)
    for d in (-1,1):
        for y in (.162,.286,.657,.744):
            g.box('carbon',(-2.003,d*y,.209),(.245,.019,.133),.008)
        g.box('red',(-2.061,d*.648,.821),(.035,.246,.139),.014)
        for i in range(3):
            x,y,z = -2.088,d*(.548+i*.075),.774+.005*i
            g.tube('stop',[(x,y,z),(x,y+d*.029,z+.073),(x,y+d*.001,z+.092)],.010,n=6)
            g.box('silver',(x,d*(.445+i*.022),.789),(.009,.013,.021))
        g.box('orange',(-2.069,d*.681,.507),(.016,.143,.024),.006)
        g.box('carbon',(-2.062,d*.648,.381),(.046,.212,.114),.016)
        for k in range(5):
            g.box('titanium',(-2.091,d*(.575+.035*k),.383),(.012,.008,.088))
        g.box('trim',(-1.538,d*.524,1.434),(.236,.038,.218),.018)
        g.tube('carbon',[(-1.551,d*.531,1.424),(-1.823,d*.531,1.552)],.033,n=8)
        g.box('carbon',(-1.809,d*.806,1.532),(.412,.021,.196),.010)
        g.box('orange',(-1.809,d*.821,1.591),(.316,.010,.048))
        for x in (-1.706,-1.894):
            g.cyl('silver',(x,d*.821,1.534),Y,.007,.012,8)
        for y in (.234,.404):
            g.cyl('silver',(-2.086,d*y,.721),X,.007,.011,8)
        g.box('trim',(-1.562,d*.572,1.294),(.093,.061,.096),.026)
    g.box('carbon',(-1.803,0,1.547),(.383,1.624,.042),.029)
    g.box('orange',(-1.991,0,1.571),(.041,1.613,.048),.018)
    g.box('carbon',(-1.697,0,1.424),(.203,1.498,.035),.016)
    g.box('stop',(-1.806,0,1.422),(.022,.405,.016))
    # 后保险杠下方的排气口接入原有氮气火焰的局部坐标。
    g.cyl('titanium',(-1.928,-.47,.306),X,.075,.365)
    g.cyl('black',(-2.111,-.47,.306),X,.066,.008)
    g.torus('silver',(-2.113,-.47,.306),X,.071,.004,36)
    g.torus('orange',(-2.111,.356,.336),X,.045,.008,28)
    g.cyl('orange',(-2.081,.356,.379),X,.015,.074,12)


def cab(g):
    g.section('舱内 · 六点安全带 · 防滚架 · 车手与领航员')
    for d in (-1,1):
        g.tube('alloy',[(-1.438,d*.569,.421),(-.58,d*.619,1.368),
                        (.102,d*.592,1.302),(.741,d*.746,.928),(.712,d*.740,.334)],.026,n=10)
        g.tube('alloy',[(-.58,d*.623,1.365),(-.649,d*.701,.339)],.029,n=10)
        g.tube('alloy',[(-.621,d*.672,.45),(-.621,-d*.608,1.338)],.025,n=10)
        g.tube('alloy',[(.512,d*.694,.465),(-.573,d*.675,.861)],.024)
        g.box('black',(-.209,d*.384,.564),(.481,.443,.236),.073)
        g.box('suede',(-.363,d*.384,.855),(.147,.404,.569),.059)
        g.oval('blue',(-.154,d*.384,.849),(.153,.196,.251))
        for t in (-1,1):
            g.tube('orange',[(-.299,d*.384+t*.115,1.05),(-.024,d*.384+t*.091,.987),
                             (.011,d*.384+t*.073,.784)],.021,n=8)
        g.oval('alloy',(-.136,d*.384,1.160),(.154,.144,.159),22,10)
        g.oval('trim',(-.067,d*.384,1.171),(.112,.150,.074),22,9)
        g.oval('titanium',(-.039,d*.384,1.161),(.089,.144,.056),21,9)
        for j in (-1,1):
            g.tube('blue',[(-.119,d*.384+j*.166,.973),(.008,d*.384+j*.219,.813),
                           (.182,d*.384+j*.124,.925)],.049,n=8)
            g.oval('orange',(.181,d*.384+j*.123,.927),(.052,.06,.045),14,6)
    g.box('suede',(.59,0,.814),(.332,1.427,.194),.088)
    g.box('trim',(.386,.372,.919),(.045,.346,.141),.015)
    g.box('screen',(.362,.372,.919),(.009,.309,.093),.003)
    g.torus('trim',(.202,.38,.924),X,.139,.019)
    for a in arc(3):
        g.tube('titanium',[(.202,.38,.924),(.202,.38+.132*np.cos(a),.924+.132*np.sin(a))],.011)
    g.tube('silver',[(.24,.061,.449),(.202,.061,.867)],.012)
    g.oval('trim',(.201,.061,.862),(.04,.041,.054))
    g.box('trim',(.154,0,1.319),(.043,.276,.082),.012)
    g.box('titanium',(.13,0,1.319),(.006,.26,.065))


def wheel(g):
    g.section('独立轮组 · 深槽块纹 · 轮辋 · 盘式制动',1)
    g.lathe('rubber',[0,0,0],Y,[(-.09,.194),(-.11,.251),(-.104,.292),
                                 (-.088,.315),(.087,.315),(.102,.296),(.107,.256),
                                 (.105,.215),(.087,.194),(-.09,.194)],n=88)
    for a in arc(52):
        radial = V(np.cos(a),0,np.sin(a))
        tangent = V(-np.sin(a),0,np.cos(a))
        for i in (-1,0,1):
            bias=.216*i
            axes=[radial,tangent*np.sin(bias)+Y*np.cos(bias),tangent*np.cos(bias)-Y*np.sin(bias)]
            g.box('grip',.319*radial+i*.062*Y+.006*abs(i)*tangent,(.013,.054,.026),basis=axes)
        g.box('grip',.275*radial+.107*Y,(.033,.005,.011),basis=[radial,Y,tangent])
    g.torus('rubber',(0,.108,0),Y,.266,.003,n=80,d=4)
    g.torus('grip',(0,.107,0),Y,.212,.005,n=80,d=4)
    g.lathe('alloy',[0,0,0],Y,[(-.088,.194),(.11,.195),(.112,.177),(.089,.172),(-.088,.185)],n=72)
    g.lathe('titanium',[0,0,0],Y,[(.009,.05),(.009,.157),(.023,.157),(.023,.052)],n=72)
    for a in arc(24):
        g.cyl('black',(.138*np.cos(a),.025,.138*np.sin(a)),Y,.004,.003,6)
    for a in arc(10):
        u = V(np.cos(a),0,np.sin(a))
        v = V(-np.sin(a),0,np.cos(a))
        pts = [u*r+Y*h+v*w for r,h,w in
               [(.043,.086,-.017),(.164,.104,-.010),(.18,.103,.007),(.172,.105,.021),(.048,.086,.014)]]
        g.prism('alloy',pts,Y,.036,.003)
    g.cyl('alloy',(0,.085,0),Y,.058,.041,36)
    g.cyl('carbon',(0,.108,0),Y,.029,.015,20)
    for a in arc(5):
        g.cyl('bronze',(.045*np.cos(a),.112,.045*np.sin(a)),Y,.009,.016,6,flat=True)
    g.section('转向不跟随轮速的制动钳',3)
    g.box('orange',(-.114,.031,0),(.061,.049,.125),.017)
    g.box('silver',(-.118,.058,0),(.032,.009,.079),.003)


def build():
    g = Build(type('Chassis',(),{'id':17,'color':'e8e9e1'})())
    g.mats.update(M)
    body(g)
    fascias(g)
    cab(g)
    wheel(g)
    parts = [[],[],[],[]]
    # Field::Kit 的结构为 20 字节顶点。法线使用 GL_BYTE，材质 id 存于 Alpha。
    dtype = [('xyz','<f4',3),('normal','i1',4),('rgba','u1',4)]
    for (part,section,mat),meshes in sorted(g.surfaces.items()):
        if mat == 'glass':
            part = 2
        code,color=M[mat]
        for pos,normal,faces in meshes:
            xyz = pos[faces].reshape(-1,3)
            ns = normal[faces].reshape(-1,3)
            if not np.isfinite(ns).all():
                raise ValueError((section,mat))
            v = np.zeros(len(xyz),dtype=dtype)
            v['xyz']=xyz
            v['normal'][:,:3]=np.clip(np.rint(ns*127),-127,127).astype('i1')
            v['rgba']=[*bytes.fromhex(color),code]
            parts[part].append(v)
    return b''.join(struct.pack('<I',len(data))+data.tobytes()
                    for data in (np.concatenate(group) for group in parts))
