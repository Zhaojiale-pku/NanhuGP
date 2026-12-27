"""车灯、导流口、中网、后扩散器及排气系。端面坐标采用左右各一单位及上下零至一。"""
from fleet31_geom import *

def refine(points,maxstep):
    p=A(points);segments=np.roll(p,-1,0)-p
    lengths=np.ceil(norm(segments).ravel()/maxstep).astype(int).clip(1,128)
    return np.vstack([a+d*np.arange(n)[:,None]/n for a,d,n in zip(p,segments,lengths)])
def apply(P,fn,rise=0):
    return fn(P[...,0],P[...,1],rise)
def within(x,y,p):
    out=np.zeros(np.broadcast_arrays(x,y)[0].shape,dtype=bool)
    for (a,b),(c,d) in zip(p,np.roll(p,1,axis=0)):
        if d==b:continue
        out^=((b>y)!=(d>y)) & (x<(c-a)*(y-b)/(d-b)+a)
    return out

class Panels:
    """沿用户指定的局部坐标域包覆到弯曲车身，使用多道倒角形成真实高差。"""
    def __init__(self,b,fn,normal,Xscale=1,Zscale=.625):
        self.b=b;self.fn=fn;self.axis=normal
        self.m=np.array([Xscale,Zscale])
    def ribbon(self,m,path,r,h=.008,n=6,curve_n=0):
        p=curve(path,curve_n) if curve_n else refine_path(path)
        self.b.tube(m,apply(p,self.fn,h),r,n=n,ref=self.axis)
    def outline(self,m,path,r,h=.008,n=5):
        self.b.tube(m,apply(refine(path,.036),self.fn,h),r,n=n,ref=self.axis,loop=True)
    def skin(self,m,P,h=.005,cp=None,res=.059):
        P=refine(P,res)
        cp=P.mean(0) if cp is None else A(cp)
        count=max(2,int(np.max(norm(P-cp))/res))
        t=steps(count)[1:,None,None]
        grid=apply(cp+(P[None]-cp)*t,self.fn,h)
        self.b.grid(m,grid,self.axis,loop=True)
        self.b.disk(m,grid[0],self.axis)
    def moulding(self,m,P,h0,h1,f=1):
        P=refine(P,.033)
        q=P.mean(0)
        self.b.grid(m,[apply(P,self.fn,h0),apply(q+(P-q)*f,self.fn,h1)],self.axis,loop=True)
    def inset(self,path,fill='孔洞',rim='钛灰',h=.003,bevel=.006,thick=.010,r=.038,res=.054):
        P=roundpoly(path,r,3) if r>0 else A(path)
        p=refine(P,.032)
        cp=p.mean(0)
        # 内侧栅面、端面扬唇和阴影带分开，避免明暗翻转
        d=p-cp
        c=np.maximum((p.max(0)-p.min(0))*.5*self.m,.035)
        def rimloop(q,z):return apply(cp+d*(1-q/c),self.fn,z)
        rings=A([rimloop(0,-.002),rimloop(.002,h+bevel*.85),
                 rimloop(.004,h+bevel),rimloop(thick,h+bevel*.77),rimloop(thick+.009,h-.0008)])
        self.b.grid(rim,rings[:4],self.axis,loop=True)
        self.b.grid('消光',rings[3:],self.axis,loop=True)
        self.skin(fill,cp+(P-cp)*(1-thick*.84/c),h,cp,res)
        return P
    def hex(self,P,xstep=.045,h=.008,color='蜂窝',exclude=None):
        # 蜂窝截面设有独立开孔边缘。裁剪前先检查六角形所有顶点。
        xr=xstep*.552;yr=xr*self.m[0]/self.m[1]
        x,y=P.min(axis=0);xx,yy=P.max(axis=0)
        u,v=np.meshgrid(np.arange(x,xx,xstep),np.arange(y,yy,1.56*yr))
        u[1::2]+=.5*xstep
        du=cos(arc(6)+pi/6)*xr;dv=sin(arc(6)+pi/6)*yr
        good=within(u[...,None]+du*1.62,v[...,None]+dv*1.62,P).all(axis=-1)
        if exclude is not None:good &= ~exclude(u,v)
        if not np.any(good):return
        u=u[good,None];v=v[good,None]
        p=np.stack([self.fn(u+du*l,v+dv*l,h+z) for l,z in [(1,-.0008),(.83,.0004),(.78,-.0028)]],axis=1)
        base=np.arange(len(u))[:,None,None]*18
        ids=np.arange(6)[None,None,:];row=np.arange(2)[None,:,None]*6
        a=base+row+ids;d=base+row+(ids+1)%6
        F=np.stack([a,d,d+6,a+6],axis=-1).reshape(-1,4)
        if np.sum(np.cross(p[:,0,1]-p[:,0,0],p[:,1,0]-p[:,0,0])*self.axis)<0:F=F[:,::-1]
        self.b.mesh(color,p,F)
    def stripe(self,m,line,w,h=.01,closed=False):
        p=refine_path(line,.026)
        d=periodic_diff(p*self.m,loop=closed);n=unit(np.stack([-d[:,1],d[:,0]],axis=1))
        self.b.grid(m,[apply(p+n*(t*w/self.m),self.fn,h)for t in [-.5,.5]],self.axis,loop=closed)
def refine_path(points,maxstep=.026):
    p=A(points);segments=p[1:]-p[:-1]
    lengths=np.ceil(norm(segments).ravel()/maxstep).astype(int).clip(1,192)
    return np.vstack([*[a+d*np.arange(n)[:,None]/n for a,d,n in zip(p,segments,lengths)],p[-1:]])

def badge(b,fn,normal,center,size=.056,dy=.015):
    # 方向标为三段山形折线，只有几何构形。
    cx,cz=center
    for s in (-1,1):
        for j in (0,1):
            u= (.92 if j==0 else .52)
            x,z=A([(0,.57),(.98,-.335),(.78,-.335),(0,.27)]).T*u
            shift=.30*j
            outline=fn(cx+x*size*s,cz+(z-shift)*size/.58,dy)
            b.prism('镜铬',outline,normal,.0028,.0005)
def optic(b,point,axis,r,m='灯芯',smooth=1.):
    basis=unit(axis);px=unit(np.cross(basis,Z));pz=unit(np.cross(px,basis))
    b.cyl('孔洞',point,basis,r,.008,20)
    b.torus('钛灰',point+basis*.002,basis,r*.99,.0024,22,5)
    b.torus('镜铬',point+basis*.003,basis,r*.734,.002,22,5)
    b.cyl(m,point+basis*.0037,basis,r*.61,.003,20)
    b.oval('光学面罩',point+basis*.006,(r*.69,r*.69,r*.33),18,7,(px,pz,basis))
    b.cyl('日行',point+basis*(.005+.26*r),basis,r*.22,.0014,12)
def lenses(s):
    b=s.b;i=s.i;car=s.c
    # 端面内嵌日行与投射光学系统
    for sign in (-1,1):
        b.section('09 · 前大灯与远光')
        fn=lambda u,t,r:s.bumper(1,sign*u,t,r)
        panel=Panels(b,fn,Y,s.edge(s.yb),s.mid(s.yb)-car.sill)
        paths=[
           [( .404,.762),(.578,.738),(.849,.731),(.964,.787),(.937,.971),(.684,.889)],
           [( .276,.825),(.456,.724),(.856,.699),(.968,.772),(.948,.952),(.711,.851)],
           [( .292,.594),(.925,.591),(.925,.886),(.288,.891)],
           [( .443,.567),(.891,.622),(.982,.721),(.967,.981),(.846,.926),(.574,.720)],
           [( .490,.622),(.824,.608),(.949,.649),(.949,.869),(.487,.831)],
           [( .588,.323),(.891,.505),(.975,.739),(.932,.969),(.764,.927),(.645,.611)]]
        if i==0:
            # 短前悬的跑车仅保留细长光眉；主灯位于翼子板斜切面。
            paths[0]=[(.468,.704),(.559,.700),(.853,.715),(.934,.773),(.932,.848),(.83,.787)]
        if i==3:
            paths[3]=[(.705,.622),(.852,.538),(.928,.537),(.974,.637),(.977,.946),(.921,.962),(.812,.891)]
        if i==5:
            paths[5]=[(.442,.134),(.589,.532),(.912,.733),(.967,.547),(.943,.282),(.755,.123)]
        P=panel.inset(paths[i],'消光','黑钢琴',.004,.006,.008,.026)
        if i==0:
            dl=[(.535,.725),(.819,.756),(.913,.813),(.919,.785),(.888,.745)]
            panel.ribbon('日行',dl,.0048,.014,7)
            panel.ribbon('琥珀',[(.872,.746),(.926,.783)],.003,.018)
        if i in(1,3):
            if i==1:
                dl=[(.350,.792),(.604,.799),(.779,.827),(.903,.899),(.925,.811)]
                at=[(.590,.753),(.744,.760),(.854,.780)]
            elif i==3:
                dl=[(.763,.638),(.858,.866),(.926,.917),(.938,.831),(.947,.625),(.918,.583)]
                at=[(.876,.644),(.884,.745),(.898,.816)]
            panel.ribbon('日行',dl,.0062,.015,8)
            if i==1:panel.ribbon('拉丝银',[(x,y-.037) for x,y in dl[:3]],.0021,.0145)
            radius=.025 if i==1 else .018
            for j,(x,z) in enumerate(at):
                pos=fn(x,z,.013)
                optic(b,pos,Y+sign*X*(x-.27)*.71,radius*(.89+(.12 if j%2 else 0)))
            panel.ribbon('琥珀',[(.949,.796),(.944,.87)],.003,.015)
        elif i==5:
            panel.hex(P,.043,.008)
            panel.stripe('日行',[(.627,.525),(.911,.686),(.93,.611)],.011,.012)
            for j in range(3):
                panel.stripe('钛灰',[(.579,.235+j*.065),(.872,.271+j*.095)],.013,.016)
        elif i==2:
            for x in [.458,.715]:
                optic(b,fn(x,.735,.016),Y+.09*sign*X,.061)
            panel.stripe('琥珀',[(.85,.632),(.85,.86)],.047,.012)
            for k in range(6):
                panel.stripe('尾灯深',[(.818,.635+k*.035),(.883,.635+k*.035)],.002,.014)
            panel.stripe('镜铬',[(.338,.858),(.897,.858)],.004,.013)
        elif i==4:
            for j,x in enumerate([.633,.768,.874]):
                optic(b,fn(x,.726,.013),Y+X*sign*(.14 if j==1 else .24),.035 if j<2 else .026)
            panel.ribbon('日行',[(.535,.789),(.844,.829),(.911,.805),(.911,.662),(.826,.651)],.006,.016)
            panel.stripe('日行',[(.541,.663),(.578,.663)],.014,.013)
        if i!=5:panel.skin('光学面罩',P,.024,res=.029)
        if i in (0,5):
            # 翼子板上的黑色透镜板和渐细灯眉。
            b.section('09 · 翼子板光导')
            fn=lambda x,y,h:s.hood(1,x*sign,y,h)
            panel=Panels(b,fn,Z,s.edge(s.yb),s.yb-s.d)
            path=[
                [(.626,.011),(.895,.012),(.931,.092),(.868,.18),(.758,.154)],
                [(.684,.012),(.926,.014),(.958,.121),(.834,.154)],
                [],
                [(.764,.013),(.946,.013),(.943,.174),(.807,.323),(.772,.145)],
                [],
                [(.649,.014),(.919,.016),(.925,.207),(.772,.333),(.637,.204)]
            ][i]
            P=panel.inset(path,'黑钢琴','胶条',.003,.004,.005,.024)
            if i==0:
                panel.ribbon('日行',[(.678,.026),(.78,.131),(.857,.153),(.901,.083),(.872,.024)],.0066,.013)
                for j in range(2):
                    u=.758+j*.083;v=.058+j*.009
                    optic(b,fn(u,v,.012),Y+Z*.70+sign*X*.34,.024)
            else:
                for j in range(3):
                    u=.710+j*.069;v=.087+.019*j
                    optic(b,fn(u,v,.012),Y+Z*.64+sign*X*.4,.027)
                panel.ribbon('日行',[(.671,.068),(.679,.183),(.766,.274),(.893,.193),(.905,.042)],.0081,.017)
                for j in range(4):
                    u=.686+j*.057
                    panel.stripe('灯芯',[(u,.031),(u+.039,.036)],.015,.016)
            panel.skin('光学面罩',P,.022,res=.033)

def front(s):
    b=s.b;car=s.c;i=s.i
    lenses(s)
    b.section('10 · 主进气与冷却风道')
    fn=lambda x,t,h:s.bumper(1,x,t,h)
    f=Panels(b,fn,Y,s.edge(s.yb),s.mid(s.yb)-car.sill)
    mouth=[
      [(-.596,.118),(-.463,.484),(-.316,.516),(.316,.516),(.463,.484),(.596,.118),(.436,.073),(-.436,.073)],
      [(-.570,.204),(-.448,.659),(0,.636),(.448,.659),(.570,.204),(.344,.096),(-.344,.096)],
      [(-.717,.194),(-.685,.451),(.685,.451),(.717,.194)],
      [(-.505,.132),(-.329,.552),(.329,.552),(.505,.132),(.267,.082),(-.267,.082)],
      [(-.509,.184),(-.474,.713),(.474,.713),(.509,.184),(.422,.121),(-.422,.121)],
      [(-.493,.102),(-.296,.537),(.296,.537),(.493,.102)]
    ]
    P=f.inset(mouth[i],'孔洞',('钛灰' if i in(1,2,4) else '碳纤'),.004,.012,.017,.052)
    if i in (0,2,3,5):
        f.hex(P,.039 if i!=5 else .046,.009)
        if i==2:
            pg=f.inset([(-.34,.582),(-.34,.907),(.34,.907),(.34,.582)],'孔洞','轮辐暗',.004,.006,.012,.027)
            for v in np.linspace(.636,.86,5):f.stripe('钢灰',[(-.32,v),(.32,v)],.009,.016)
            for v in np.linspace(.254,.367,3):f.stripe('蜂窝',[(-.625,v),(.625,v)],.012,.011)
    elif i==1:
        for x in np.linspace(-.478,.478,29):
            t=np.linspace(.153+.13*ab(x)**2,.576-.028*x**2,13)
            u=x*(1.072-.338*t)
            b.grid('钢灰' if int(abs(x)*100)%4==0 else '蜂窝',[fn(u+j,t,.017)for j in [-.008,.008]],Y)
            b.grid('黑钢琴',[fn(u-.009,t,.006),fn(u-.008,t,.017)],Y)
    else:
        for x in np.linspace(-.412,.412,15):
            f.stripe('拉丝银',[(x,.633),(x*.976,.546),(x*.996,.315)],.012,.018)
            f.stripe('钢灰',[(x,.258),(x,.192)],.014,.016)
        f.stripe('消光',[(-.467,.502),(.467,.502)],.053,.019)
        f.stripe('钛灰',[(-.468,.535),(.468,.535)],.008,.023)
    # 前唇、侧向刹车进气口、前翼端部风刀
    for sign in (-1,1):
        p=lambda u,t,h:fn(sign*u,t,h)
        guard=Panels(b,p,Y,s.edge(s.yb),s.mid(s.yb)-car.sill)
        shapes=[
            [(.624,.126),(.533,.451),(.601,.563),(.905,.632),(.927,.261),(.841,.116)],
            [(.603,.155),(.538,.466),(.726,.558),(.922,.638),(.922,.242),(.805,.122)],
            [(.746,.208),(.741,.448),(.917,.448),(.917,.208)],
            [(.476,.102),(.387,.485),(.690,.659),(.823,.510),(.953,.506),(.892,.205),(.683,.089)],
            [(.561,.206),(.546,.471),(.897,.505),(.909,.264),(.796,.167)],
            [(.474,.144),(.563,.414),(.705,.442),(.932,.478),(.903,.200),(.89,.094)]]
        if i==5:continue
        Q=guard.inset(shapes[i],'孔洞','黑钢琴',.004,.011,.014,.046)
        if i==2:optic(b,p(.822,.334,.016),Y+X*.18*sign,.043)
        else:
            guard.hex(Q,.042,.007)
            if i==4:
                optic(b,p(.817,.369,.018),Y+X*.21*sign,.045)
                guard.stripe('日行',[(.604,.411),(.734,.411)],.010,.014)
            elif i!=5:
                for j in range(3 if i!=3 else 2):
                    t=.223+.085*j
                    guard.ribbon('钢灰' if i==0 else '钛灰',[(.625-.017*j,t-.012),(.870,t+.026)],.0067,.016,n=5)
            else:
                for j in range(2):
                    guard.stripe('碳纤',[(.511,.127+j*.098),(.951,.211+j*.098)],.009,.023)
        if i in(3,5):
            for j in range(2):
                t=.016+j*.089
                guard.ribbon('碳纤',[(.569,t+.037),(.823,t+.069),(.965,t+.156)],.0089,.028,n=5)
        if i==4:
            guard.stripe('拉丝银',[(.135,.048),(.719,.048),(.851,.114)],.029,.024)
    if i!=5:badge(b,fn,Y,(0,[.724,.728,.747,.767,.520,.706][i]),.052,.024)
    else:
        badge(b,lambda x,t,h:s.hood(1,x,t,h),Z,(0,.130),.034,.008)
    # 罩缝和风道盖
    b.section('11 · 机盖')
    panel=Panels(b,lambda x,t,h:s.hood(1,x,t,h),Z)
    for sign in (-1,1):
        p=[(.473,0),(.574,.137),(.583,.54),(.682,.945),(.724,1)]
        if i==5:p=[(.335,0),(.383,.117),(.429,.39),(.473,.766),(.541,1)]
        elif i in(2,4):p=[(.711,0),(.741,.246),(.760,.727),(.811,1)]
        panel.ribbon('胶条',[(sign*x,v)for x,v in p],.0021,.0003,n=5,curve_n=46)
        if i in(1,3,5):
            fx=lambda u,t,h:s.hood(1,sign*u,t,h)
            zone=Panels(b,fx,Z)
            if i==1:
                slot=[(.369,.29),(.534,.281),(.533,.516),(.396,.571)]
            elif i==3:
                slot=[(.155,.251),(.432,.18),(.513,.354),(.364,.432)]
            else:
                slot=[(.104,.255),(.335,.221),(.352,.545),(.197,.587)]
            mask=zone.inset(slot,'孔洞','碳纤',.002,.003,.009,.021,res=.029)
            for j in range(3):
                v=.283+.048*j
                a=np.linspace(.051,.55,55)
                keep=within(a,v,mask)
                q=a[keep][2:-2]
                if len(q)>1:b.grid('钛灰',[fx(q,v+d,h) for d,h in [(-.008,.004),(.009,.018)]],Z)
    panel.ribbon('胶条',[(q,.978)for q in np.linspace(-.79,.79,48)],.0027,.001,n=5)
