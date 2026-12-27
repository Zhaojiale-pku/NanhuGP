"""可见钣金边界、外后视镜、导流侧板、装饰与功能件。"""
from fleet31_geom import *
from fleet31_fascia import apply,Panels,refine,refine_path,within,badge
from fleet31_rear import monogram

def mirrors(s,k):
    b=s.b;i=s.i;c=s.c
    b.section('20 · 电动外后视镜' if i!=5 else '20 · 碳纤长臂后视镜')
    length=[.220,.229,.204,.225,.243,.216][i]
    height=[.111,.104,.139,.091,.135,.087][i]
    yc=[.344,.474,.561,.495,.559,.962][i]
    z=s.belt(yc)+[.089,.094,.095,.094,.105,.096][i]
    if i==5:z=.831
    x=c.W+[.039,.053,.048,.052,.061,.008][i]
    center=V(k*x,yc,z)
    start=s.sideuv(k,yc+.043,.952)
    q=V(k*(x-.066),yc+.034,z-.030)
    if i==5:
        start=s.hood(1,k*.713,.962)
        q=V(k*(x-.029),yc+.045,z-.011)
    box='黑塑' if i in(2,4) else '碳纤' if i in(3,5) else '黑钢琴'
    b.oval(box,start,(.024,.063,.033),n=13,h=8)
    if i!=5:
        yz=roundpoly([(-.066,.012),(-.015,.058),(.026,.078),(.054,.054),(.056,-.013),(-.011,-.030)],.018,3)
        b.prism(box,start+V(k*.020,yz[:,0],yz[:,1]),X*k,.033,.004)
    b.tube(box,curve([start,mix(start,q,.54)+k*X*.011+Y*.020,q,center-X*k*.034-Z*.016],10),.023 if i!=2 else .028,n=10,ref=Y)
    if i in(1,3,5):
        b.tube('钛灰',curve([start-Y*.03,start+Z*.019-Y*.034,q-Y*.033,center-X*k*.036-Z*.023],9),.008,n=7,ref=Y)
    b.oval(box,q,(.035,.029,.023),n=12,h=7)
    # 逐渐上挑的上壳和后缩的下壳等比例连续，会聚在转向灯末端。
    seam=[(-.486,-.406),(-.515,.055),(-.384,.417),(.025,.509),(.406,.418),(.529,.117),(.464,-.366),(.135,-.449)]
    if i in (2,4):
        seam=[(-.51,-.411),(-.51,.418),(-.174,.492),(.422,.450),(.520,.302),(.496,-.384),(.336,-.478),(-.419,-.451)]
    if i in (3,5):
        seam=[(-.494,-.278),(-.438,.208),(-.188,.403),(.184,.513),(.525,.410),(.418,-.112),(.089,-.499),(-.374,-.420)]
    p=roundpoly(seam,.142,3)
    u,v=p.T;xx=u*length;zz=v*height
    def edge(w,y,art=.0):
        return center+V(k*(xx*w+art),y+xx*.238*w+.01*zz,zz*w+.028*w*xx)
    q=[edge(w,d,t)for w,d,t in [(.826,-.045,0),(.98,-.041,0),(1,-.035,0),(.996,-.023,0),
            (.943,.008,0),(.804,.045,-.004),(.568,.066,-.009),(.341,.076,-.014),(.099,.081,-.019)]]
    b.grid(box,q[:4],V(k*xx,0,zz),loop=True)
    shell='车漆' if i not in(2,5) else '黑塑' if i==2 else '碳纤'
    b.grid(shell,q[3:],Y,loop=True)
    b.disk(shell,q[-1],Y)
    b.grid('胶条',[q[0],edge(.819,-.034)],-Y,loop=True)
    b.tube('钛灰',q[0],.0024,n=5,ref=Y,loop=True)
    mirror='右后视' if k>0 else '左后视'
    b.grid(mirror,[edge(w,-.039-.005*(1-w*w)) for w in (.088,.577,.849)],-Y,loop=True)
    b.disk(mirror,edge(.088,-.044),-Y)
    if i not in(2,5):
        line=curve([V(-.239,.072,-.048),V(.073,.080,-.068),V(.318,.057,-.072),V(.472,.010,-.046),V(.46,-.01,-.09)],14)
        m,n,t=line.T
        pts=center+V(k*m*length,n+m*length*.229,t*height+.002)
        b.tube('消光',pts,.007,n=7,ref=Z)
        b.tube('灯芯',pts+V(k*.002,.005,0),.0036,n=6,ref=Z)
        b.tube('琥珀',pts[9:]+V(k*.004,.004,0),.0037,n=5,ref=Z)

def handles(s,k,y,t):
    b=s.b;i=s.i
    fx=lambda u,z,h:s.sideuv(k,u,z,h)
    a=fx(y,t,.004)
    p=Panels(b,fx,X*k,1,s.belt(y)-s.bb)
    b.section('21 · 门把与锁孔')
    if i in(1,3,5):
        q=rect(y-.084,t-.025,y+.084,t+.025,.021)
        p.inset(q,'胶条','钛灰',.001,.002,.002,.0,res=.034)
        p.skin('车漆' if i!=5 else '消光',rect(y-.078,t-.019,y+.078,t+.019,.017),.005)
        p.stripe('拉丝银',[(y-.064,t+.013),(y+.068,t+.013)],.0021,.006)
        if i!=5:
            p.stripe('消光',[(y+.043,t-.012),(y+.043,t+.008)],.0021,.006)
        return
    if i==2:
        b.box('黑塑',a,(.172,.052,.021),.010,(Y,Z,X*k))
        b.box('孔洞',a+X*k*.011,(.126,.034,.004),.009,(Y,Z,X*k))
        b.box('钛灰',a+X*k*.020+Z*.003,(.143,.022,.015),.008,(Y,Z,X*k))
        b.cyl('镜铬',a+V(k*.012,-.071,0),X*k,.009,.007,12)
        b.box('胶条',a+V(k*.017,-.071,0),(.004,.002,.010))
    else:
        q=rect(y-.065,t-.038,y+.058,t+.04,.032)
        p.skin('轮辐暗',q,.001)
        n=steps(12)
        pts=fx(y+.16*(n-.5),t+.005*sin(pi*n),.005+.023*sin(pi*n)**.70)
        b.tube('车漆' if i==0 else '拉丝银',pts,.011,n=8,ref=X)
        b.tube('镜铬',pts+k*X*.010+Z*.003,.0027,n=5,ref=X)
        b.cyl('胶条',fx(y-.059,t,.028),X*k,.006,.004,12)

def doors(s,k):
    b=s.b;i=s.i;c=s.c
    fx=lambda u,t,h:s.sideuv(k,u,t,h)
    p=Panels(b,fx,k*X,1,s.belt(.08)-s.bb)
    b.section('22 · 车门钣金接缝')
    yr=c.rear+s.rad+s.lip+.035
    yf=c.front-s.rad-s.lip-.035
    # 左右车门的下沿保持一致的翻边间距，关合缝在肩部收向车窗角。
    back=[-.607,-.704,-.614,-.403,-.949,-.321][i]
    front=[.544,.716,.737,.678,.825,.734][i]
    if i in (0,2):back=s.a+(s.d-s.a)*([.299,.405][i//2])
    z0=[.123,.106,.147,.154,.164,.24][i]
    points=[
        (back,.999),(max(back-.059,yr),.815),(max(back-.073,yr),.491),
        (max(back+.029,yr),z0+.031),(max(back+.21,yr+.11),z0),(.312,z0),
        (min(front-.056,yf-.08),z0+.024),(min(front+.045,yf),.388),
        (min(front+.025,yf),.719),(front,.999)]
    if i==4:
        points[:4]=[(back,.999),(-.892,.812),(-.850,.554),(-.814,z0+.064)]
    if i==3:
        points=[(back,.999),(-.425,.839),(-.347,.631),(-.218,.351),(-.091,.155),(.307,.152),(.530,.226),(.651,.415),(.712,.809),(.678,.999)]
    if i==5:
        points=[(-.522,.999),(-.479,.829),(-.363,.686),(.049,.451),(.377,.448),(.535,.496),(.617,.827),(.587,.999)]
    seam=curve(points,91)
    b.tube('胶条',apply(seam,fx,.001),.0025,n=6,ref=X)
    for y,u in [[points[0][0],back],[points[-1][0],front]]:
        width=np.linspace(s.edge(y),s.w,12)
        b.tube('胶条',V(k*width,y,s.deck(width/s.edge(y),y)+.001),.0024,n=5,ref=Y)
    if i==4:
        mid=s.a+(s.d-s.a)*.639
        pp=curve([(mid,.999),(mid+.017,.748),(mid+.042,.404),(mid+.053,z0)],38)
        b.tube('胶条',apply(pp,fx,.001),.0026,n=6,ref=X)
        width=np.linspace(s.edge(mid),s.w,12)
        b.tube('胶条',V(k*width,mid,s.deck(width/s.edge(mid),mid)+.001),.0024,n=5,ref=Y)
        handles(s,k,mid+.128,.782)
    handles(s,k,back+(.164 if i==4 else .111),.778 if i!=3 else .81)
    if i in(2,4):
        # 滑雪旅行车和老式掀背的防擦条、迎宾踏板。
        b.section('23 · 侧裙包围')
        t=.446 if i==2 else .141
        width=.057 if i==2 else .068
        m='黑塑'
        for u,w in [(s.ya+.011,c.rear-s.rad-.009),(c.rear+s.rad+.012,c.front-s.rad-.013),
                    (c.front+s.rad+.018,s.yb-.016)]:
            if w<=u:continue
            if i==4 and (w-u)<.57:continue
            p.stripe(m,[(u,t),(w,t)],width,.008)
            p.stripe('拉丝银' if i==4 else '钛灰',[(u,t+.029),(w,t+.029)],.006,.012)
        if i==4:
            lower=np.linspace(yr,yf,31)
            q=s.sideuv(k,lower,.028)
            b.grid('黑塑',[q,q+X*k*.058-Z*.011,q+X*k*.069-Z*.034,q-Z*.048],X*k+Z)
            b.tube('钢灰',q+X*k*.068-Z*.022,.008,n=6,ref=X)
    if k==1 and i not in (3,5):
        b.section('24 · 油箱盖')
        y=c.rear-(s.rad+.16 if (c.rear-s.ya)>(s.rad+.261) else .389)
        t=.743
        if i in(0,2):
            v=arc(31)
            P=V(y+.074*cos(v),t+(.074/(s.belt(y)-s.bb))*sin(v),0)[:,:2]
        else:
            P=rect(y-.083,t-.102,y+.081,t+.102,.041)
        p.outline('胶条',P,.0024,.001)
        p.stripe('钛灰',[(y+.053,t-.052),(y+.053,t+.029)],.003,.002)
    mirrors(s,k)

def sidevents(s,k):
    b=s.b;i=s.i;c=s.c
    side=lambda u,t,h:s.sideuv(k,u,t,h)
    p=Panels(b,side,X*k,1,s.belt(-.389)-s.bb)
    b.section('25 · 导流槽与进气罩')
    if i in(0,1):
        # 前轮后的小导风鳃连接侧窗，底部藏风刀。
        hi=c.front-s.rad-s.lip-.018
        depth=.135 if i==0 else .218
        top=.772 if i==0 else .829
        bot=.499 if i==0 else .422
        pts=[(hi-.04,top),(hi-depth,top-.052),(hi-depth+.018,.631),
             (hi-.067,bot),(hi-.028,bot+.055),(hi,top-.049)]
        P=p.inset(pts,'孔洞','碳纤',.003,.006,.008,.021)
        for j in range(3):
            v=top-.085-j*.053
            u=np.linspace(hi-depth,hi,21)
            a=u[within(u,v,P)][2:-2]
            if len(a)>2:b.grid('钢灰' if i==1 else '钛灰',[side(a,v+.008,.008),side(a,v-.009,.016)],k*X)
        p.stripe('拉丝银' if i==1 else '钛灰',[(hi-.03,top+.011),(hi-depth*.98,top-.038),(hi-depth-.155,top-.034)],.004,.009)
        if i==1:
            p.stripe('碳纤',[(-.883,.087),(-.269,.097),(.812,.124),(.896,.219)],.028,.021)
    if i in(3,5):
        pts=[
          [(-.842,.827),(-.596,.764),(-.322,.476),(-.174,.176),(-.607,.106),(-.820,.202),(-.877,.508)],
          [(-.894,.673),(-.372,.457),(.261,.209),(-.136,.101),(-.743,.107),(-.915,.231)]
        ][int(i==5)]
        P=p.inset(pts,'孔洞','碳纤',.005,.011,.014,.059,res=.035)
        p.hex(P,.037,.008)
        for j in range(3 if i==3 else 2):
            t=.220+.091*j
            q=np.linspace(-.91,-.156,64)
            a=q[within(q,t,P)][2:-2]
            if len(a)>1:b.grid('钛灰',[side(a,t+.016,.013),side(a,t-.013,.033)],k*X)
        # 外唇采用分层曲面展开，靠近进气口最大高差约 76 毫米。
        if i==3:
            rc=[(-.849,.70),(-.767,.784),(-.613,.698),(-.375,.453),(-.103,.207),(.241,.128),(.691,.156)]
            lip=[(-.863,.671),(-.726,.569),(-.612,.371),(-.511,.246),(-.223,.141),(.196,.092),(.687,.108)]
        else:
            rc=[(-.889,.704),(-.727,.661),(-.397,.522),(-.127,.368),(.266,.226),(.522,.161),(.822,.197)]
            lip=[(-.901,.651),(-.699,.581),(-.394,.454),(-.122,.293),(.257,.179),(.521,.11),(.801,.123)]
        a=curve(rc,46);z=curve(lip,46)
        v=steps(46)
        de=.063*(sin(pi*v)**.67)+.013
        edge=apply(a,side,de*.4)
        blade=apply(z,side,de)
        R=[apply(a,side,-.004),edge,apply(mix(a,z,.263),side,de*.883),blade]
        b.grid('车漆' if i==3 else '碳纤',R,X*k)
        b.grid('消光',[blade,apply(z,side,.005)],X*k-Z)
        b.tube('钢灰' if i==3 else '鎏金',blade,.0034,n=6,ref=X)
        if i==3:
            # 后轮拱上端快拆式加注口。
            y=c.rear-.397;t=.724 if k>0 else .732
            a=side(y,t,.008)
            b.cyl('胶条',a,k*X,.066,.016,28)
            b.cyl('钛灰',a+k*X*.007,k*X,.058,.008,28)
            b.torus('拉丝银',a+k*X*.012,k*X,.048,.002,26,6)
            b.box('钢灰',a+k*X*.014,(.009,.056,.017),.004)
            for v in arc(6):
                b.cyl('钢灰',a+V(k*.013,.054*sin(v),.054*cos(v)),k*X,.0033,.004,6)
        else:
            a=side(.178,.741,.006)
            v=arc(30)
            z=.142/(s.belt(.178)-s.bb)
            uv=np.stack([.205+.139*cos(v),.719+z*sin(v)],axis=1)
            p.skin('黑钢琴',uv,.004,res=.029)
            p.outline('象牙白',uv,.0038,.006)
            monogram(b,a+k*X*.012+Y*.027-Z*.013,k*Y,Z,.116,'09','象牙白')
            p.stripe('碳纤',[(-.91,.103),(-.234,.079),(.646,.097),(.887,.274)],.046,.031)
            p.stripe('鎏金',[(-.91,.101),(-.234,.081),(.638,.093),(.88,.28)],.007,.035)
            g=lambda u,t,h:s.hood(1,k*u,t,h)
            wp=Panels(b,g,Z,s.edge(s.yb),s.yb-s.d)
            wp.inset([(.718,.472),(.89,.477),(.924,.799),(.753,.832)],'孔洞','碳纤',.005,.009,.004,.037)
            for j in range(6):
                r=.498+j*.048
                a=np.linspace(.747+j*.005,.874+j*.005,6)
                b.grid('钛灰',[g(a,r,.007),g(a,r+.022,.026)],Z)
            wp.stripe('碳纤',[(.046,.007),(.063,.157),(.087,.611),(.108,.961)],.024,.006)
            wp.stripe('鎏金',[(.077,.007),(.086,.157),(.117,.611),(.138,.961)],.007,.007)

def roof(s):
    i=s.i;c=s.c;b=s.b
    b.section('26 · 车顶组件')
    if i==4:
        for k in (-1,1):
            anchor=np.linspace(.053,.941,20)
            base=s.roof(k*.842,anchor)
            top=base+Z*.054
            b.tube('钛灰',top,.018,n=9,ref=X)
            b.tube('拉丝银',top+Z*.010,.012,n=8,ref=X)
            for j in [0,9,19]:
                b.box('黑塑',base[j]+Z*.018,(.054,.116,.056),.019)
                b.box('钢灰',base[j]+Z*.045,(.044,.108,.011),.010)
        q=np.linspace(-.761,.761,26)
        t=np.linspace(.268,.931,23)[:,None]
        b.grid('黑钢琴',s.roof(q,t)+Z*.003,Z)
        for v in [.268,.546,.931]:
            b.tube('胶条',s.roof(q,v)+Z*.004,.006,n=7,ref=Y)
    if i in(0,1,2,4):
        a=s.roof(0,.108)-Z*.003
        b.oval('黑钢琴',a,(.026,.074,.016),n=14,h=7)
        if i==2:
            b.tube('黑塑',[a,a-Y*.164+Z*.143],.0038,n=6,ref=X)
            b.cyl('钛灰',a,Z,.012,.041,11)
        else:
            shape=roundpoly([(-.065,.009),(-.045,.047),(-.008,.047),(.065,.007),(.042,.001),(-.051,.002)],.009)
            b.prism('黑钢琴',a+V(.011,shape[:,0],shape[:,1]),X,.022,.004)

def trim(s):
    for k in (-1,1):
        doors(s,k);sidevents(s,k)
    roof(s)
