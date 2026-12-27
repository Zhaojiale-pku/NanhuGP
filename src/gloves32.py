"""方向盘手套的原始曲面、线迹、外缝、掌垫与袖管。设计尺寸用毫米，导出单位为米。
普通 Python 运行 python -X utf8 src/gloves32.py --save ，会调用 Blender 5.3 生成可编辑总装。
不带 --save 时只写入 src/test-gloves32 预览缓存，不覆盖烘焙过的游戏模型。
中立手坐标系 X 指向外侧，Y 指向车头，Z 指向拇指；从单只右手镜像左右握姿。
"""
from fleet31_geom import *
import argparse,struct,os,subprocess,sys
WORK=ROOT/'src/test-gloves32'
# 名称、标记色种类、材质、色彩、金属、粗糙、清漆、发光
CLOTH={
 '手套底布':(0,16,'434853',.0,.679,.0,0),
 '碳黑皮':(0,15,'292d34',.0,.53,.042,0),
 '防滑层':(0,16,'464a52',.0,.582,.005,0),
 '掌心磨砂':(0,16,'666a6e',.0,.728,.0,0),
 '棱条':(0,15,'878992',.0,.472,.02,0),
 '骨节拼布':(0,16,'555b65',.0,.707,.0,0),
 '黑色滚边':(0,16,'16191e',.0,.655,.0,0),
 '切口':(0,16,'0e0f13',.0,.756,.0,0),
 '白色缝线':(0,17,'dbd9cd',.0,.555,.0,0),
 '灰色缝线':(0,16,'939593',.0,.625,.0,0),
 '主体色':(1,16,'da4037',.0,.629,.016,0),
 '底衬色':(2,16,'7f2420',.0,.624,.002,0),
 '装饰线':(3,17,'ef9874',.0,.622,.0,0),
 '袖管':(0,16,'2e323b',.0,.725,.0,0),
 '袖管织带':(0,16,'434957',.0,.583,.0,0),
 '侧边织带':(0,16,'51565e',.0,.591,.0,0),
 '魔术贴':(0,16,'121519',.0,.89,.0,0),
 '银线':(0,17,'e6e7dd',.0,.377,.025,0),
}
def lid(b,m,grid):
    b.grid(m,grid,loop=True)
    b.disk(m,grid[-1],grid[-1].mean(0)-grid[-2].mean(0))
    b.disk(m,grid[0],grid[0].mean(0)-grid[1].mean(0))

def interpolant(values):
    t=A(values)
    return PchipInterpolator(t[:,0],t[:,1:])

def stitches(b,m,points,offset=.16,r=.31,period=4.6):
    p=A(points)
    length=np.r_[0,norm(np.diff(p,axis=0)).ravel().cumsum()]
    if np.any(np.diff(length)<1.e-5):return
    fn=CubicSpline(length,p,bc_type='natural')
    n=int(length[-1]/period)
    if n<1:return
    t=(length[-1]/n)*(np.arange(n)+.5)
    for s,d in zip(fn(t-period*.305),fn(t+period*.305)):
        b.tube(m,[s,d],r,n=4,ref=Z,caps=False)

def palm(b):
    b.section('01 · 掌骨与大鱼际')
    # 腕端到四个掌指关节。截面向食指侧倾，内侧掌弓给盘缘留出空间。
    loft=interpolant([
        (-98,24,-35,31,33,-.20),(-85,24,-32,32,34,-.19),(-72,24,-26,31,35,-.17),
        (-59,22,-19,30,40,-.15),(-45,21,-12,31,45,-.136),(-37,21,-7,31,46,-.112),
        (-27,25,-3,29,47,-.073),(-21,29,-1,25,47,-.067),(-14,33,1,19,46,-.073),
        (-6,36,2,15,46,-.089),(1,36,3,12,45,-.010),(9,36,4,8,42,.029),(12,36,4,3,38,.041)])
    def pos(y,a,h=0):
        x,z,w,t,tilt=np.moveaxis(loft(y),-1,0)
        # 掌根收褶，皮面在骨节前隆起。
        folds=(sin((y+58)*.51+cos(a)*1.3)*.66+.47*sin(.28*y+sin(a)*3.2))*exp(-((y+65)/19)**2)
        bone=1.9*exp(-((y+12)/9)**2)*(.4+.6*cos(9.5*sin(a)))
        l=h+folds+bone
        v=np.sign(sin(a))*ab(sin(a))**.87
        c=np.sign(cos(a))*ab(cos(a))**.87
        xx=x+(w+l)*c+tilt*t*v
        zz=z+(t+l)*v
        return V(xx,y,zz)
    a=arc(36)
    yy=np.linspace(-98,12,36)[:,None]
    p=pos(yy,a)
    b.grid('手套底布',p,p-V(loft(yy)[...,0],yy,loft(yy)[...,1]),loop=True)
    b.disk('手套底布',p[-1],Y)
    b.disk('手套底布',p[0],-Y)
    # 手背纵向加强，指根伸缩区用深色皮层和阴影窄条分开。
    b.section('02 · 手背的分区拼接')
    def band(m,y0,y1,a1,a2,h=.77,bow=0):
        w,t=uv(10,max(5,int(abs(y1-y0)/3)))
        cy=mix(y0,y1,t)-bow*sin(pi*w)
        aa=mix(a1,a2,w)-t*.041
        grid=pos(cy,aa,h)
        b.grid(m,grid,grid-V(loft(cy)[...,0],cy,loft(cy)[...,1]))
        return grid
    patch=band('骨节拼布',-69,-16,-.78,1.13,.72,4.5)
    for q in (patch[:,0],patch[:,-1]):
        b.tube('黑色滚边',q,.87,n=5,ref=Z)
        stitches(b,'灰色缝线',q+X*.5,r=.27,period=4.2)
    patch=band('碳黑皮',-63,-12,1.12,1.639,.88,5.8)
    b.tube('主体色',patch[:,0],1.34,n=6,ref=Z)
    b.tube('黑色滚边',patch[:,-1],.95,n=6,ref=Z)
    stitches(b,'灰色缝线',patch[:,-2]+Z*.12)
    patch=band('防滑层',-60,-24,1.65,3.91,.64,3.6)
    b.tube('黑色滚边',patch[0],.85,n=6,ref=Y)
    for y in [-36,-31,-26,-21,-16]:
        a=np.linspace(-1,.958,16)
        b.tube('黑色滚边',pos(y+sin(a*1.8),a,.92),.72,n=5,ref=Y)
    # 三段箭头仅用于区别左右握面，不取品牌或认证图样。
    for j in range(2):
        a=np.linspace(-.54,.912,16)
        y=-54+j*6.1+7*sin(a*2.1+.74)
        b.grid('白色缝线' if j==0 else '主体色',[pos(y,a,1.32),pos(y+3.73,a,1.32)],X)
    for a in [1.76,4.13]:
        yy=np.linspace(-72,-15,23)
        q=pos(yy,a+.055*sin(yy*.129),1.)
        b.tube('灰色缝线',q,.63,n=5,ref=X)
    # 厚的拇指根部在虎口下连接掌弓。
    b.oval('碳黑皮',(2.1,-40.5,8.0),(17.8,18.5,22.8),n=18,h=11)

def finger(b,index):
    # 依次为食指、中指、无名指、小指。绕盘截面约 150°，末节略内收。
    z=[35.2,12.9,-9.4,-30.4][index]
    r=[11.2,11.8,11.3,9.8][index]
    shift=-z*z/333.
    length=[1.,1.018,.971,.835][index]
    pts=A([(37,-17,z-2),(37,-6,z-.4),(34,6,z+.6),
           (28,18,z+.3),(17,28,z-.1),(3,33,z-1.1),
           (-11,31,z-1.1),(-22,24,z-.7),(-29,15,z+1),(-31,7,z+3.3)])
    # 靠近横辐的两根手指在辐条后侧留空，避免穿入拨片和按钮。
    if index in (1,2):
        pts[-2:,1]+=(4,9);pts[-2:,0]-=(2,2)
    if index==3:
        pts[-2:,0]+=(7,8);pts[-2:,1]+=(3,7)
    pts[:,0]=pts[:,0]*length+shift+2*(1.-length)
    b.section(f'0{3+index} · '+['食指','中指','无名指','小指'][index])
    path=curve(pts,29)
    v=unit(np.gradient(path,axis=0))
    radial=unit(np.cross(v,Z))
    up=unit(np.cross(radial,v))
    t=steps(29)
    wid=r*np.interp(t,[0,.126,.21,.323,.435,.535,.657,.738,.829,.923,.966,1],
        [1.09,1.118,1.128,1.01,.982,1.036,.939,.963,.917,.868,.65,.17])
    # 不同指节间的弯折缝用独立细褶形成，在窄小的图像上仍留出缝隙。
    def tube(a,h=0):
        s=np.sin(a)[:,None];c=np.cos(a)[:,None]
        d=wid[:,None]+A(h).reshape(-1,1)
        return path[:,None,:]+d[:,:,None]*(radial[:,None,:]*c[None]+up[:,None,:]*s[None]*.913)
    a=arc(14)
    p=tube(a)
    b.grid('手套底布',p,p-path[:,None],loop=True)
    b.disk('手套底布',p[-1],v[-1])
    b.disk('手套底布',p[0],-v[0])
    for left,right,m in [(-1.12,1.12,'骨节拼布'),(1.26,1.79,'底衬色'),(1.90,4.40,'掌心磨砂'),(4.51,5.04,'底衬色')]:
        q=tube(np.linspace(left,right,7),.45)
        use=slice(4,28) if m!='掌心磨砂' else slice(10,28)
        b.grid(m,q[use],q[use]-path[use,None])
    for a in [-1.12,1.15]:
        q=tube(A([a]),.78)[:,0]
        b.tube('黑色滚边',q[3:-1],.94,n=5,ref=Z)
        stitches(b,'灰色缝线',q[4:-2]+up[4:-2]*np.sign(a)*.48,r=.24,period=4.15)
    # 指关节外缝与横向伸缩褶
    for j in [8,10,14,16,21,23]:
        p=tube(np.linspace(-1.01,.99,9),.73)[j]
        b.tube('黑色滚边',p,.58,n=5,ref=v[j])
    q=tube(np.linspace(-.93,.96,8),1.012)
    b.grid('主体色' if index<2 else '防滑层',q[11:14],q[11:14]-path[11:14,None])
    if index==0:
        p=tube(np.linspace(-.92,1.183,8),.975)[17:21]
        b.grid('白色缝线',p,p-path[17:21,None])
    b.oval('手套底布',path[-2],(r*.60,r*.60,r*.68),n=11,h=6)
    b.oval('骨节拼布',pts[1]+V(5.4,0,1.),(8.5,14.3,r*.939),n=11,h=7)

def thumb(b):
    b.section('07 · 拇指与虎口')
    guide=A([(7,-53,-7),(4,-46,4),(-1,-39,15),(-6,-36,24),(-14,-31,31),
             (-22,-24,36),(-28,-16,38),(-32,-7,38),(-34,3,37),(-34,9,35.5)])
    p=curve(guide,27)
    t=steps(27)
    v=unit(np.gradient(p,axis=0));x=unit(np.cross(v,Z));up=unit(np.cross(x,v))
    width=np.interp(t,[0,.163,.29,.421,.564,.698,.78,.878,.959,1],[17,17.3,16.8,14.4,13.1,13.,12.4,11.2,7.8,2.3])
    def curve_s(a,h):
        n=(x[:,None]*cos(a)[None,:,None]+up[:,None]*sin(a)[None,:,None]*.931)
        return p[:,None]+n*(width[:,None,None]+h)
    q=curve_s(arc(20),0)
    b.grid('手套底布',q,q-p[:,None],loop=True);b.disk('手套底布',q[-1],v[-1])
    for a,d,m in [(2.46,4.617,'掌心磨砂'),(.161,2.34,'碳黑皮'),(-1.45,.075,'防滑层')]:
        q=curve_s(np.linspace(a,d,12),.529)
        b.grid(m,q[3:-1],q[3:-1]-p[3:-1,None])
        b.tube('黑色滚边',q[3:-1,0],.93,n=6,ref=X)
        stitches(b,'灰色缝线',q[4:-2,1]+unit(q[4:-2,1]-p[4:-2])*.34,r=.32)
    q=curve_s(np.linspace(1.27,2.96,10),.93)
    b.grid('主体色',q[12:16],q[12:16]-p[12:16,None])
    b.grid('白色缝线',q[16:17+1],q[16:17+1]-p[16:17+1,None])
    for j in (8,10,18,20):
        b.tube('黑色滚边',curve_s(np.linspace(1.01,3.44,10),1.23)[j],.62,n=5,ref=v[j])

def forearm(b):
    b.section('08 · 弹力腕口',batch=10)
    # 下臂沿 -Y 展平。导出时按纵向投影自动分段并保留截面残差。
    shape=interpolant([(-15,33,34),(-9,35,36),(-5,36,36.6),(0,34,35),(4,34.5,34),
      (9,34.6,34.5),(18,37.1,35.5),(35,39.8,37.1),(50,42.3,38.4),(65,44,40.5),
      (76,45.2,41.1),(85,45.6,42.2),(90,45.9,43.6),(112,46.5,42.1),(142,48.5,45.4),
      (175,52.7,49.6),(213,55.6,50.6),(248,56.8,52.8),(268,55.9,51.3),(289,50.4,44.6),(300,41.,35.)])
    def surface(d,a,h=0):
        x,z=np.moveaxis(shape(d),-1,0)
        fx=.68*exp(-((d-3)/11)**2)*cos(8*a+d*.509)
        gauss=exp(-((d-98)/18)**2)
        pleat=(2.6*sin(.43*d+1.74*sin(2.21*a))+2.7*sin(.304*d+cos(3*a)))*gauss
        sleeve=smooth((d-84)/18)*(1.69*sin(3*a+.123*d)+.98*sin(4*a+.076*d)+.882*cos(.32*d+2*a))
        ox=1.48*sin(2*a+.136*d)*exp(-((d-32)/23)**2)
        l=h+fx+pleat+sleeve+ox
        sf=1-.077*smooth((d+11)/54)
        return V(24+cos(a)*(x*sf+l),-84-d,-32+sin(a)*(z*sf+l))
    def band(m,d0,d1,a0=0,a1=tau,h=0,n=12,bow=0,width=28):
        closed=a1-a0>=tau-.001
        span=np.linspace(a0,a1,width if closed else max(3,int(width*(a1-a0)/tau)),endpoint=not closed)[None,:]
        d=mix(d0,d1,steps(n)[:,None])+bow*sin(span*1.8)
        q=surface(d,span,h)
        center=V(24,-84-d,-32)
        b.grid(m,q,q-center,loop=closed)
        return q
    cuff=band('碳黑皮',-15,7,n=7)
    b.tube('黑色滚边',cuff[0],1.43,n=6,ref=Y,loop=True)
    b.tube('灰色缝线',cuff[2],.73,n=5,ref=Y,loop=True)
    b.tube('黑色滚边',cuff[-1],1.21,n=6,ref=Y,loop=True)
    band('手套底布',7,86,n=17)
    band('底衬色',8,83,-.42,1.186,.85,n=16)
    strip=band('主体色',8,84,1.178,1.42,1.33,n=16,width=100)
    b.tube('黑色滚边',strip[:,0],1.03,n=6,ref=X)
    stitches(b,'白色缝线',strip[:,-1]+Z*.34,period=4.81)
    facing=band('骨节拼布',8,83,1.43,3.245,.91,n=16)
    b.tube('黑色滚边',facing[:,-1],.87,n=5,ref=Y)
    for a in (.03,.118,2.858):
        q=surface(np.linspace(8.,83.,19),a,1.43)
        stitches(b,'灰色缝线',q,period=4.92)
    # 弹力锁带，带尾包覆封缝；倾斜识别带避开手腕活动处。
    band('魔术贴',5,23,-1.,3.76,1.79,n=5,bow=1.,width=39)
    strap=band('防滑层',7,21,.038,3.44,2.47,n=5,bow=1.,width=41)
    for edge in (strap[0],strap[-1]):
        b.tube('黑色滚边',edge,.81,n=5,ref=Y)
    for edge in (strap[1],strap[-2]):
        stitches(b,'灰色缝线',edge+unit(edge-V(24,-.0+edge[:,1],-32))*.46,r=.37,period=4.9)
    for j in range(3):
        dd=39+j*8.0
        a=np.linspace(1.56,2.812,15)
        z=dd-9.77*cos(3.05*(a-2.19))
        m='主体色' if j==0 else '银线' if j==1 else '灰色缝线'
        q=A([surface(z+i,a,1.52) for i in [0,4.3]])
        b.grid(m,q,Z-X)
    # 外腕收纳锁带上增加三段微凸格纹与安全线。
    for j in range(3):
        angle=np.linspace(.275,1.08,12)
        d=34+j*7.5+sin(angle*2.3+.29)*6.
        b.grid('侧边织带' if j!=1 else '白色缝线',
            [surface(d,angle,1.66),surface(d+3.22,angle,1.66)],X+Z)
    tab=band('黑色滚边',9,20,1.264,2.335,3.51,n=4,bow=1.,width=48)
    for edge in [tab[1],tab[-2]]:
        b.tube('棱条',edge,.33,n=4,ref=Y)
    for a in np.linspace(1.57,2.056,5):
        b.tube('主体色',surface(np.linspace(11.8,16.8,3),a,4.),.63,n=5,ref=X)
    for j in [0,1]:
        dd=65.+j*8
        band('主体色' if j==0 else '银线',dd,dd+3.8,-.91,3.64,1.61,n=3,bow=11.,width=42)
    band('黑色滚边',80.,88.,h=1.23,n=4)
    b.tube('防滑层',surface(86.,arc(34),.98),1.57,n=6,loop=True,ref=Y)
    b.section('09 · 赛服与肘褶',batch=10)
    sleeve=band('袖管',84.,300.,n=50,width=28)
    b.disk('袖管',sleeve[-1],-Y)
    trim=band('袖管织带',89.,282.,.67,2.93,1.54,n=47,width=35)
    edge=trim[:,0]
    b.tube('黑色滚边',edge,.81,n=6,ref=Z)
    for a in [.763,2.87]:
        q=surface(np.linspace(94,266,43),a,2.05)
        stitches(b,'灰色缝线',q,r=.33,period=5.38)
    band('底衬色',96,265,.06,.65,1.28,n=38,width=48)
    band('主体色',96,265,.511,.661,1.83,n=38,width=95)

def make():
    b=Build(MODELS[0])
    b.mats={k:tuple(v[1:])for k,v in CLOTH.items()}
    palm(b)
    for j in range(4):finger(b,j)
    thumb(b);forearm(b)
    v=[];n=[];fc=[];meta=[];i=0
    for (batch,key,m),patches in sorted(b.surfaces.items()):
        dv=df=0
        for vs,ns,ff in patches:
            v.append(vs*.001);n.append(ns);fc.append(ff+i)
            dv+=len(vs);df+=len(ff);i+=len(vs)
        meta.append((batch,key,m,b.mats[m],dv,df))
    p=np.vstack(v);n=np.vstack(n);f=np.vstack(fc)
    assert np.all(np.isfinite(p)) and np.all(np.isfinite(n))
    assert np.all(np.linalg.norm(n,axis=1)>.99)
    print('GLOVE SOURCE',len(p),len(f),np.round(p.min(0),4),np.round(p.max(0),4))
    np.savez(WORK/'glove.npz',v=p,n=n,f=f,meta=np.array(json.dumps(meta,ensure_ascii=False)))
    return p,n,f,meta

def pack(p,n,f,meta,ao=None,dst=None):
    data=np.empty(len(p),np.dtype([('p','<f4',3),('n','<f4',3),('ao','<i2'),('j','u1'),('u','u1'),('c','u1',4)]))
    data['p']=p;data['n']=n;data['j']=0
    data['ao']=np.rint(32767*np.clip(ao,0,1)) if ao is not None else 30555
    i=0
    for batch,key,m,mat,dv,df in meta:
        tag,col=mat[:2]
        section=slice(i,i+dv);i+=dv
        data['c'][section]=[*bytes.fromhex(col),tag]
        data['u'][section]=CLOTH[m][0]
        if batch==10:
            q=p[section]
            j=np.rint((-q[:,1]-.084)/.265*96.+7).clip(1,121).astype('i4')
            data['p'][section]-=V(.024,-.084-(j-7)*.265/96.,-.032)
            data['j'][section]=j
    assert data.dtype.itemsize==32 and np.max(ab(data['p']))<.155
    tris=np.concatenate([f[:,(0,1,2)],f[f[:,2]!=f[:,3]][:,(0,2,3)]])
    xyz=p[tris];area=np.sum(np.cross(xyz[:,1]-xyz[:,0],xyz[:,2]-xyz[:,0])**2,axis=1)
    ix=tris[area>1.e-20].astype('<u4')
    assert np.max(ix)<len(data)
    print('GL32',len(data),'vertices',len(ix),'triangles per arm, AO',ao is not None)
    if dst is None:dst=ROOT/'data/gloves32.bin'
    tmp=dst.with_suffix('.bin.tmp')
    with tmp.open('wb')as file:
        file.write(struct.pack('<4sIII',b'GL32',len(data),ix.size,1))
        file.write(data.tobytes());file.write(ix.tobytes())
    os.replace(tmp,dst)
if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--blender',default='blender')
    parser.add_argument('--save',action='store_true')
    args=parser.parse_args()
    WORK.mkdir(parents=True,exist_ok=True)
    packet=make()
    preview=WORK/'mesh.bin'
    pack(*packet,dst=preview)
    if args.save:
        subprocess.run([sys.executable,'-X','utf8',str(ROOT/'src/gloves32_test.py'),
                       '--geometry','--fixture',str(preview)],cwd=ROOT,check=True)
        command=[args.blender,'--background','--factory-startup','--python-exit-code','1','--python',str(ROOT/'src/gloves32_studio.py')]
        subprocess.run(command,cwd=ROOT,check=True)
        pack(*packet,ao=np.load(WORK/'ao.npy',allow_pickle=False))
