from open_fonts import font_path
"""高级细节件。轮胎印字是贴合胎壁曲率的矢量网格，轮胎滚动时保持相对位置。"""
from functools import lru_cache
from works_body import *

@lru_cache(maxsize=64)
def imprint(letters):
    from matplotlib.textpath import TextPath
    from matplotlib.font_manager import FontProperties
    # 在每个轮廓的横坐标断点分列。外边和字腔沿竖直扫描线成对求交，
    # 避免按三角形重心剔除时削去 N、A、R 等字母的窄斜笔画。
    prop=FontProperties(fname=font_path('arialbd.ttf'))
    shapes=TextPath((0,0),letters,prop=prop,size=16).to_polygons()
    edges=np.vstack([np.stack([p[:-1],p[1:]],axis=1) for p in shapes])
    xmin,ymin=edges.min(axis=(0,1));xmax,ymax=edges.max(axis=(0,1))
    edges=(edges-[xmin,ymin])/[xmax-xmin,ymax-ymin]-.5
    xx=np.unique(edges[...,0]);v=[];f=[]
    a,b=edges[:,0],edges[:,1]
    for left,right in zip(xx[:-1],xx[1:]):
        mid=(left+right)*.5
        take=(a[:,0]<mid)!=(b[:,0]<mid)
        if not take.any():continue
        p,q=a[take],b[take]
        slope=(q[:,1]-p[:,1])/(q[:,0]-p[:,0])
        def at(x):return p[:,1]+(x-p[:,0])*slope
        assert len(p)%2==0
        order=np.argsort(at(mid))
        y0=at(left)[order].reshape(-1,2)
        y1=at(right)[order].reshape(-1,2)
        for low,high in zip(y0,y1):
            steps=max(1,int(math.ceil((right-left)*18)))
            depth=max(1,int(math.ceil(max(np.ptp(low),np.ptp(high))*4)))
            for t in range(steps+1):
                alpha=t/steps
                x=left+(right-left)*alpha
                y=low+(high-low)*alpha
                for j,z in enumerate(np.linspace(*y,depth+1)):
                    k=len(v);v.append((x,z))
                    if t and j:
                        f.extend([(k-depth-2,k-1,k),(k-depth-2,k,k-depth-1)])
    v=np.array(v);f=np.array(f)
    p,q,r=v[f].transpose(1,0,2)
    area=(q[:,0]-p[:,0])*(r[:,1]-p[:,1])-(r[:,0]-p[:,0])*(q[:,1]-p[:,1])
    # 字腔与印刷边界正反向相抵。校验实际填充面积，不允许遗漏或跨字连片。
    target=abs((a[:,0]*b[:,1]-a[:,1]*b[:,0]).sum())
    assert abs(area.sum()-target)<1.e-7,(letters,area.sum(),target)
    return v,f[area>1.e-10]

def tire_mark(b,j,k,ctr,h,r,rim,i):
    b.section('07 · 胎壁规格、方向、平衡点',2+2*j)
    outer=V(k,0,0)
    xx=[rim+.007,rim+.022,r-(r-rim)*.48,r-.022]
    half=[h*.946,h*.99,h,h*.98]
    radius=(rim+r)/2-.003
    def ring(a,d):
        x=np.interp(d,xx,half)+.00132
        return ctr+V(k*x,d*cos(a),d*sin(a))
    def text(letters,at,width,height,finish):
        v,f=imprint(letters)
        d=radius+height*v[:,1]
        a=at-k*(v[:,0]*width+v[:,1]*height*.169)/radius
        p=ring(a,d)
        b.mesh(finish,p,f if k>0 else f[:,::-1],np.broadcast_to(outer,p.shape))
    rally=i in(29,30,31,32);race=i==16
    if rally or race:
        ink='胎印黄' if i in(16,30)else '胎印白'
        text('DUNLOP' if race else 'NANHU',pi/2,.221 if race else .186,.030,ink)
        text('RACING' if race else 'RALLY',-pi/2,.194 if race else .151,.027,ink)
        for x in (0,pi):
            for z in range(8):
                alpha=x-.141+z*.033
                pts=ring(A([alpha,alpha+.019,alpha+.057,alpha+.039]),radius+A([-.013,-.013,.013,.013]))
                b.mesh(ink if z<3 else '胎印灰',pts,[(0,1,2,3)],np.tile(outer,(4,1)))
        for z in (-1,1):
            text('ROTATION',z*.644,.123,.012,'胎印灰')
    else:
        text('NANHU',pi/2,.166,.019,'胎印灰')
        text('RADIAL',-pi/2,.118,.013,'胎印灰')
        text('TUBELESS',-pi/5,.122,.012,'胎印灰')
    b.cyl('烽火',ring(.955,radius-.014),outer,.0037,.001,14)
    b.cyl('冠军黄',ring(-.931,radius-.012),outer,.0032,.001,14)
    if rally:
        # 交错胎块和沟底分开。只在胎肩外沿凸出 1.2 mm，保留原物理半径。
        for a in arc(48):
            for side in (-1,1):
                w=.052;rad=r-.001
                points=ctr+V(side*h*A([.45,.824,.855,.56]),rad*cos(a+A([-.031,-.008,w,.033])),rad*sin(a+A([-.031,-.008,w,.033])))
                b.prism('胎肩',points,V(0,cos(a),sin(a)),.004,.0007)

def helmet(b,head,scale,paint,crew):
    b.oval('奶白',head,(.133*scale,.148*scale,.144*scale),40,22)
    b.oval('麂皮',head+V(0,.007,-.106)*scale,(.104*scale,.115*scale,.036*scale),32,10)
    # 玻璃两侧延长至锁扣，前缘覆盖下巴，留出呼吸孔。
    u=np.linspace(-1.36,1.36,42)[None,:]
    def band(a,d,material,lift):
        t=np.linspace(a,d,9)[:,None]
        front=1-.095*ab(u)**3
        z=.018+t*front
        w=np.maximum(.008,1-(z/.145)**2)**.5
        p=head+V((.135+lift)*w*sin(u),(.151+lift)*w*cos(u),z)*scale
        b.grid(material,p,Y)
    band(-.061,.056,'胶条',.001)
    band(-.053,.048,'黑钢琴',.003)
    band(.025,.039,'钢青',.0037)
    band(.062,.085,paint,.001)
    band(-.096,-.077,paint,.002)
    chin=head+V(0,.094,-.068)*scale
    b.oval('奶白',chin,(.116*scale,.064*scale,.046*scale),27,11)
    for k in (-1,1):
        b.cyl('钛灰',head+V(.131*k,.021,.023)*scale,X*k,.024,.012,19)
        b.cyl('拉丝银',head+V(.138*k,.021,.023)*scale,X*k,.012,.008,19)
        b.cyl('黑塑',head+V(.144*k,.021,.023)*scale,X*k,.005,.004,12)
        for j in (1,2,3):
            q=chin+V(k*(.028+j*.013),.063-.0026*j,-.003)*scale
            b.tube('消光',[q+V(.004*k,-.003,-.011),q+V(-.004*k,0,.009)],.003,n=6,ref=Y)
        b.tube('肩带',head+V(k*.105,A([-.094,.051,.125]),A([-.102,-.129,-.229]))*scale,.013,n=7,ref=X)
        b.box('老银',head+V(k*.108,.127,-.203)*scale,(.046,.013,.046),.004)
    if crew:
        b.tube('胶条',head+V(A([.13,.152,.135,.144]),A([.019,.043,.087,.108]),A([-.022,-.104,-.183,-.305])),.005,n=7,ref=X)

def lens_on_skin(p,u,v,r,mode='red',base=.0):
    """让各层反射圈随保险杠的局部曲面弯曲，避免悬空圆筒。"""
    b=p.b
    mx=abs(float((p.fn(u+.001,v,0)-p.fn(u-.001,v,0))[0]))/.002
    my=abs(float((p.fn(u,v+.001,0)-p.fn(u,v-.001,0))[2]))/.002
    angle=arc(52)
    def point(a,f,h):
        return p.fn(u+r*f*cos(a)/mx,v+r*f*sin(a)/my,base+h)
    def ring(material,profile):
        m=A(profile)
        b.grid(material,point(angle,m[:,0,None],m[:,1,None]),-Y,loop=True)
    body,glow={'red':('尾灯深','制动灯'),'white':('拉丝银','象牙白'),'orange':('琥珀','琥珀')}[mode]
    ring('胶条',[(1.053,.001),(1.041,.006),(.973,.008),(.941,.007)])
    ring(body,[(.96,.006),(.919,.011),(.779,.012),(.532,.009),(.02,.011)])
    ring(glow,[(.904,.012),(.869,.015),(.714,.015),(.683,.013)])
    ring('尾灯' if mode=='red' else body,[(.582,.012),(.555,.013),(.534,.012)])
    ring(glow,[(.435,.013),(.406,.015),(.05,.016)])
    ring('光学面罩',[(.96,.012),(.9,.018),(.703,.02),(.487,.021),(.002,.022)])
    for t in arc(27):
        b.tube(body,[point(t,d,.0162) for d in (.654,.875)],.00076,n=4,ref=Y,caps=False)

def whale(s):
    b=s.b
    # 鲸尾由后机盖流出。圆角梯形底座包覆引擎舱，单独的橡胶上沿收住叶片。
    u=np.linspace(-1.,1.,64)[None,:];t=steps(24)[:,None]
    def wing(x,a):
        width=.605+.049*sin(pi*a)-.027*a
        y=-2.126+.52*a+.042*ab(x)**5*(1-2*a)
        z=.907-.065*a+.023*a*a-.013*ab(x)**7+.014*(1-a)**4
        return V(width*x,y,z)
    cap=wing(u,t)
    b.grid('车漆',cap,Z)
    for k in (-1,1):
        outline=wing(k,t[:,0])
        b.grid('车漆',[outline-Z*.012,outline-Z*.041-X*k*.009,outline-Z*.059-X*k*.044,outline-Z*.083-X*k*.108,outline-Z*.184-X*k*.138],X*k)
        b.grid('车身黑',[outline-X*k*.033+Z*.009,outline+Z*.012,outline+X*k*.013,outline+X*k*.011-Z*.031,outline-Z*.043,outline-X*k*.021-Z*.035],X*k)
    edge=wing(u[0],0);front=wing(u[0],1)
    b.grid('车漆',[edge,edge+Y*.021-Z*.048,edge+Y*.109-Z*.11,edge+Y*.204-Z*.204],-Y)
    b.grid('车漆',[front,front+Y*.055-Z*.068,front+Y*.061-Z*.108],Y)
    b.grid('车身黑',[edge+Z*.011+Y*.061,edge+V(0,.008,.015),edge+V(0,-.006,.005),edge+V(0,-.003,-.028),edge+V(0,.022,-.043)],-Y)
    b.grid('车身黑',wing(.83*u,.835*t+.122)+Z*.004,Z)
    for a in np.linspace(.141,.939,23):
        q=wing(.817*u[0],a)
        b.grid('钛灰',[q+V(0,-.005,.007),q+V(0,-.005,.013),q+V(0,.007,.011),q+V(0,.007,.006)],Z)
    for x in (-.737,-.379,0,.379,.737):
        b.tube('车身黑',wing(x,t[:,0]*.842+.118)+Z*.016,.006,n=7)
