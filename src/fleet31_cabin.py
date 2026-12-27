"""全尺寸座舱。座椅、仪表、方向盘和车手统一以第一人称双眼中点标定。"""
from fleet31_geom import *
from fleet31_rear import monogram
from fleet31_fascia import badge

EYE=A([(-.336,-.377,1.057),(-.357,-.383,1.147),(-.336,-.307,1.180),
       (-.333,-.220,.959),(-.358,-.296,1.352),(0,-.218,.874)])
TRIM=['深红','皮革','麂皮','缝线','皮革','电蓝']
SEAM=['缝线','缝线','象牙白','鎏金','缝线','象牙白']
LIGHTS=['仪表','白金仪表','琥珀仪表','白金仪表','白金仪表','仪表']

def seats(s):
    b=s.b;i=s.i
    x,y,z=EYE[i];seat_z=max(s.bb+.117,z-.698)
    race=i in (0,3,5)
    for x in ([0] if i==5 else [x,-x]):
        b.section('31 · 车手桶椅' if x<=0 else '31 · 副驾驶桶椅')
        # 座垫中央下凹、大腿略微上抬，硬壳托起两侧。
        a=V(x,y+.149,seat_z)
        b.box('消光',a-Z*.078,(.412,.474,.081),.069)
        for k in(-1,1):
            b.box('钛灰',a+V(k*.165,-.027,-.090),(.034,.532,.026),.008)
        u=np.linspace(-1,1,17)
        v=steps(15)[:,None]
        cushion=V(x+(.219+.012*sin(pi*v))*u,
          y-.104+v*(.507-.053*u*u),
          seat_z+.032*v-.024*cos((v-.268)*pi*1.12)+.063*u**4)
        b.grid('座椅',cushion,Z)
        b.grid('座椅',[cushion[-1],cushion[-1]+Y*.016-Z*.042,cushion[-1]-Z*.093],Y)
        for k in(-1,1):
            side=cushion[:,0 if k<0 else -1]
            b.grid('麂皮',[side,side+X*k*.022-Z*.023,side+X*k*.014-Z*.108],k*X)
            b.tube(SEAM[i],cushion[:,2 if k<0 else -3],.0018,n=5,ref=X)
        for row in cushion[4:13:3]:
            b.tube('麂皮',row[3:-3],.003,n=5,ref=Y)
        # 分离式颈托和圆角赛车壳。头部朝向保持在第一人称视点后方。
        hi=z-(.114 if not race else .044)
        cross=np.linspace(-1,1,19)
        f=steps(17)[:,None]
        end=x+cross*(.235-.067*f**5+.020*sin(pi*f))
        dz=mix(seat_z-.069,hi,f)
        shoulder=.080 if race else .047
        depth=y-.058-.149*f-.034*f*f+.027*sin(pi*f*1.88)
        guide=depth+(shoulder+.032*sin(f*pi))*cross**4
        back=V(end,guide,dz)
        b.grid('座椅',back,Y)
        shell=back-Y*.062
        b.grid('碳纤' if race else '黑塑',shell,-Y)
        for k in(-1,1):
            key=0 if k<0 else -1
            edge=back[:,key]
            hood=shell[:,key]
            b.grid(TRIM[i],[edge,edge+k*X*.015-Y*.016,hood+k*X*.011+Y*.015,hood],X*k)
            b.tube(SEAM[i],back[:,3 if k<0 else -4]+Y*.002,.0019,n=5,ref=X)
            b.tube('胶条',edge,.0041,n=6,ref=X)
            if race:
                q=V(x+k*.104,y-.156,z-.154)
                b.oval('钛灰',q,(.056,.019,.023),n=12,h=5)
                b.oval('胶条',q+Y*.003,(.048,.019,.017),n=12,h=5)
        b.grid('麂皮',[back[-1],shell[-1]],Z)
        for row in back[4:14:3]:b.tube('麂皮',row[4:-4],.0036,n=5,ref=Y)
        crest=V(x,y-.218,z-.026)
        if race:
            b.oval('座椅',crest-Y*.032,(.163,.069,.145),n=20,h=12)
            p=rect(-.097,-.078,.097,.067,.045)
            b.tube(SEAM[i],crest+V(p[:,0],.026,p[:,1]),.002,n=6,ref=Y,loop=True)
            monogram(b,crest+Y*.039,X,Z,.033,s.c.grade,'钢灰')
        else:
            for k in(-1,1):b.cyl('拉丝银',crest+V(k*.068,-.023,-.114),Z,.007,.122,10)
            b.oval('座椅',crest,(.154,.063,.101),n=20,h=12)
    if i in(1,2,4):
        b.section('31 · 后排与头枕')
        q=V(0,max(s.a+.115,-1.217),seat_z+.018)
        b.box('座椅',q,(1.193,.402,.135),.084)
        b.box('麂皮',q+V(0,-.137,.249),(1.206,.115,.508),.053)
        for k in (-1,1):
            b.oval('座椅',q+V(k*.343,-.119,.520),(.132,.078,.110),n=16,h=8)
    # 地毯和通道，中央尾灯后灯罩。
    b.section('32 · 通道与脚舱')
    width=s.w*1.86
    b.box('地毯',(0,s.center,s.bb+.021),(width,s.d-s.a+.068,.039),.030)
    dash=EYE[i]+V(0,.671,-.312)
    for k in(-1,1):
        p=V(k*(s.w-.057),y+.104,dash[2]-.179)
        b.box('座椅',p,(.073,.998,.233),.024)
        b.box(TRIM[i],p-X*k*.024-Z*.011,(.071,.585,.067),.022)
        b.tube('钛灰',[p+V(-.038*k,.084,.047),p+V(-.055*k,.184,.102),p+V(-.041*k,.326,.091)],.014,n=8,ref=X)
        b.tube(SEAM[i],[p+V(-.039*k,-.455,.047),p+V(-.041*k,-.04,.047),p+V(-.038*k,.084,.047)],.0018,n=6,ref=X)
    if i!=5:
        q=V(0,y+.155,seat_z+.025)
        b.box('黑塑',q,(.221,.957,.182),.048)
        b.box('麂皮',q+V(0,-.243,.099),(.219,.413,.067),.037)
        b.box('黑钢琴',q+V(0,.104,.101),(.202,.308,.024),.032)
        a=q+V(-.036,.173,.111)
        if i in (0,2):
            b.lathe('麂皮',a,Z,[(0,.064),(.019,.052),(.014,.047),(.029,.042),(.046,.018),(.050,.014)],16)
            b.cyl('拉丝银',a+Z*.078,Z,.011,.107,13)
            b.oval('座椅',a+Z*.134,(.031,.035,.037),n=14,h=8)
        else:
            b.box('钛灰',a+Z*.013,(.069,.120,.028),.024)
            b.box('黑钢琴',a+Z*.017,(.046,.095,.031),.020)
            b.box('拉丝银',a+V(0,.017,.044),(.056,.044,.029),.016)
        a=q+V(.056,.015,.123)
        b.cyl('拉丝银',a,Z,.027,.026,19)
        b.cyl('黑钢琴',a+Z*.013,Z,.023,.003,19)

def wheel_geometry(i):
    r=[.165,.171,.184,.152,.178,.143][i]
    center=EYE[i]+V(0,[.469,.492,.485,.482,.499,.483][i],[-.341,-.345,-.366,-.322,-.352,-.312][i])
    top=unit(Z+Y*(.287 if i in(2,4)else .213))
    axis=np.cross(X,top)
    return center,r,top,axis

def steering(s):
    b=s.b;i=s.i
    o,r,U,N=wheel_geometry(i)
    b.section('33 · 固定转向柱')
    def P(x,z,h=0):
        return o+A(x)[...,None]*X+A(z)[...,None]*U+A(h)[...,None]*N
    # 两侧握区局部变粗，运动版平底，原型车独立蝶形把手。
    b.cyl('黑塑',o-N*.109,N,.049,.243,24)
    b.section('33 · 多功能方向盘')
    b.lathe('钛灰',o,N,[(-.105,.058),(-.087,.061),(-.073,.048),(-.065,.047),(-.055,.058),(-.043,.058)],24)
    t=arc(64)
    xx=r*cos(t);zz=r*sin(t)
    if i!=2:
        zz=np.maximum(zz,-r*(.726 if i in(3,5) else .865))
    rr=.017+.004*cos(t)**6+.003*(cos(t)**4)*sin(t*1.5)**2
    if i!=5:
        pts=P(xx,zz,0)
        b.tube('麂皮' if i in(0,3) else '座椅',pts,rr,n=11,ref=N,loop=True)
        # 刻度回正带和止滑走线。
        if i in(0,1,3):
            b.tube('鎏金' if i==3 else '深红',P(xx[15:18],zz[15:18],0),rr[15:18]+.0009,n=11,ref=N)
        b.tube(SEAM[i],P(.931*xx,.931*zz,.012),.0015,n=4,ref=N,loop=True)
    else:
        for k in(-1,1):
            path=curve([(k*.081,.082),(k*.124,.099),(k*.147,.071),(k*.139,.016),(k*.152,-.074),(k*.117,-.114),(k*.053,-.091)],24)
            b.tube('麂皮',P(path[:,0],path[:,1]),.020,n=9,ref=N)
        b.box('碳纤',o,(.226,.161,.038),.043,(X,U,N))
    for k in(-1,1):
        def plate(m,points,h,thick=.007):
            p=roundpoly(points,.011,3)
            b.prism(m,P(p[:,0]*k,p[:,1],h),N,thick,.0017)
        if i!=5:
            plate('黑塑',[(.024,.026),(.141,.042),(r,.022),(r,-.023),(.069,-.053),(.024,-.032)],.005,.022)
            plate('钛灰' if i!=2 else '钢灰',[(.041,.022),(.142,.036),(.139,.028),(.06,.008)],.010)
            if i!=2:
                plate('碳纤',[(.012,-.041),(.058,-.041),(.071,-r*.758),(.052,-r*.846),(.026,-.086)],.004,.017)
                plate('拉丝银',[(.032,-.054),(.049,-.056),(.059,-r*.75),(.048,-r*.77)],.009,.005)
        if i!=2:
            plate('钢灰',[(r-.048,.071),(r-.029,.063),(r-.037,-.037),(r-.066,-.048),(r-.057,.055)],-.043,.008)
            b.box('消光',P(k*(r-.046),.032,-.040),(.015,.0026,.0011),0,(X,U,N))
            if k>0:b.box('消光',P(k*(r-.046),.032,-.040),(.0026,.015,.0011),0,(X,U,N))
            for row in range(2):
                for col in range(2):
                    pos=P(k*(.082+.021*col),(.012-.022*row if i!=5 else .022-.049*row),.012 if i!=5 else .024)
                    b.cyl('钛灰',pos,N,.009,.008,10)
                    face='黑钢琴' if i!=5 else ['深红','象牙白','鎏金','电蓝'][row*2+col]
                    b.cyl(face,pos+N*.004,N,.007,.003,10)
                    b.box('象牙白',pos+N*.006,(.005+.001*col,.0014,.0016),0,(X,U,N))
        if i in (3,5):
            p=P(k*.090,-.041,.021 if i==3 else .028)
            b.cyl('深红' if k>0 else '鎏金',p,N,.014,.016,13)
            b.cyl('消光',p+N*.009,N,.011,.003,12)
            b.box('象牙白',p+N*.011,(.003,.012,.0012),0,(X,U,N))
    if i!=5:
        b.oval('座椅',o+N*.011,(.079,.062,.024),n=21,h=11,basis=(X,U,N))
        b.torus('钛灰',o+N*.034,N,.028,.0021,23,6)
        badge(b,P,N,(0,0),.017,.037)
        if i==2:
            gear=roundpoly([(-.037,-.030),(-.019,-r*.977),(.019,-r*.977),(.037,-.030)],.009,3)
            b.prism('钢灰',P(gear[:,0],gear[:,1],.008),N,.012,.001)
            for k in(-1,1):
                for j in range(3):
                    pos=P((.086+j*.020)*k,.0,.011)
                    b.cyl('消光',pos,N,.008-j*.001,.003,11)
            for j in range(3):
                b.cyl('消光',P(0,-.077-.022*j,.011),N,.009-j*.001,.003,12)
            for t in arc(6):
                b.cyl('香槟金',P(.042*sin(t),.042*cos(t),.031),N,.003,.004,6)
        if i==4:
            for k in(-1,1):
                q=np.linspace(.537,2.57,20)
                b.tube('皮革',P(k*r*sin(q),np.maximum(cos(q)*r,-.865*r)),.022,n=12,ref=N)
                b.tube('橄榄缝线',P(k*r*sin(q),np.maximum(cos(q)*r,-.865*r),.022),.0013,n=5,ref=N)
    else:
        b.box('黑钢琴',P(0,.008,.023),(.139,.084,.015),.011,(X,U,N))
        monogram(b,P(0,.008,.031),X,U,.034,'09','仪表')
        for j in range(11):
            b.cyl('仪表' if j<=5 else '琥珀' if j<9 else '尾灯深',P(.013*(j-5),.063,.025),N,.0032,.006,9)

def dial_number(b,m,c,U,N,txt,h):
    """直接用窄带几何做刻度读数，不添加外部字体。"""
    points=A([[(.07,1),(.63,1)],[(.69,.93),(.69,.56)],[(.69,.44),(.69,.07)],
              [(.63,0),(.07,0)],[(0,.07),(0,.44)],[(0,.56),(0,.93)],[(.07,.50),(.63,.50)]])
    masks=('012345','12','01643','01623','5612','05623','054326','012','0123456','015623')
    for j,d in enumerate(txt):
        for q in masks[int(d)]:
            m1,m2=points[int(q)]
            dx=m2[0]-m1[0];dy=m2[1]-m1[1]
            v=unit(X*dx+U*dy)
            off=(m2+m1)*.5
            mid=c+(X*(off[0]-.35+(j-(len(txt)-1)*.5)*1.083)+U*(off[1]-.5))*h
            x=v*h*(np.hypot(dx,dy)*.5+.035)
            y=np.cross(N,v)*h*.064
            b.grid(m,[[mid-x-y,mid+x-y],[mid-x+y,mid+x+y]],N)

def dials(b,center,U,N,r,mode,kind):
    # 实体表圈、蚀刻分度与指针，不在模型里绘制游戏中的实时速度读数。
    b.cyl('消光',center,N,r,.015,31)
    b.torus('钛灰',center+N*.009,N,r*.962,r*.043,34,6)
    b.torus('拉丝银' if mode!=1 else '深红',center+N*.009,N,r*.882,r*.017,34,5)
    ticks=36 if kind!='余量' else 18
    for j,t in enumerate(np.linspace(-.75*pi,.75*pi,ticks+1)):
        a=X*sin(t)+U*cos(t)
        p=center+a*r*(.769 if j%4 else .736)+N*.009
        m='红色仪表' if j>ticks*.804 and kind=='转速针' else LIGHTS[mode]
        b.box(m,p,(r*.024,r*(.065 if j%4 else .144),.0008),0,(np.cross(a,N),a,N))
        if kind!='余量' and j%4==0:
            number=str(j*10 if kind=='速度针' else j//4)
            dial_number(b,m,center+a*r*.545+N*.010,U,N,number,r*(.075 if kind=='速度针' else .114))
    a=unit(-X-U if kind!='余量' else X+.77*U)
    tip=center+a*r*.792+N*.012
    b.tube('缝线' if kind=='余量' else kind,[center+N*.012-a*.011,tip],(.0017,.0008),n=6,ref=N)
    b.cyl('拉丝银',center+N*.012,N,.006,.005,12)
    b.cyl('黑钢琴',center+N*.014,N,.0046,.003,12)
    b.cyl('光学面罩',center+N*.016,N,r*.927,.0006,26)

def dash(s):
    b=s.b;c=s.c;i=s.i;eye=EYE[i]
    b.section('34 · 软包仪表台')
    x,y,z=eye
    face=y+.683;top=z-.271
    span=s.w-.041
    # 软包上表面沿前风挡渐落，下方收进足舱。
    x1=np.linspace(-1,1,81 if i==5 else 45)
    a=s.glass(1,x1*.936,.019)
    a[:,2]-=.027
    b0=V(span*x1,face+.121+.044*x1*x1,top-.019-.029*x1**2)
    c0=V(span*x1,face+.032+.037*x1*x1,top-.015-.027*x1**2)
    d0=V(span*x1,face-.006+.037*x1*x1,top-.046-.021*x1**2)
    e=V(span*x1,face-.024+.035*x1*x1,top-.179-.014*x1**2)
    g=V(span*x1,face+.039+.028*x1*x1,top-.247)
    f=V(span*x1,a[:,1]-.012,top-.303)
    arcs=[a,b0,c0,d0,e,g,f]
    b.grid('座椅',arcs[:4],Z-Y)
    b.grid(['座椅','皮革','黑塑','碳纤','釉灰饰面','麂皮'][i],[d0,e],-Y)
    b.grid('麂皮',[e,g,f],-Y-Z)
    for ix,k in [(0,-1),(-1,1)]:b.disk('黑塑',A(arcs)[:,ix],X*k)
    b.tube(SEAM[i],c0+Z*.001,.0015,n=5,ref=Y)
    bar=mix(d0,e,.681)
    b.tube('钛灰' if i!=2 else '钢灰',bar,.008,n=6,ref=Y)
    if i not in(2,5):
        b.tube('红色仪表' if i==3 else '白金仪表' if i==4 else '仪表',bar-Y*.007+Z*.003,.0016,n=5,ref=Y)
    if i in(1,2,4):
        wood=bar+V(0,-.003,.031)
        b.grid('胡桃饰面' if i==2 else '钢青' if i==1 else '皮革',
            [wood+Z*.023,wood-Z*.022],-Y)
        b.tube('拉丝银' if i!=2 else '香槟金',wood+Z*.023,.0028,n=6,ref=Y)
        b.tube('缝线' if i!=4 else '橄榄缝线',wood-Z*.018,.0013,n=5,ref=Y)
    # 使用独立偏角的中控与驾驶员组合仪表。
    U=unit(Z+Y*.185);N=np.cross(X,U)
    def panel(m,c,w,h,d,r=.011):b.box(m,c,(w,h,d),min(r,.46*min(w,h)),(X,U,N))
    def navigator(c,w,h,corner):
        uv=rect(-w*.5,-h*.5,w*.5,h*.5,corner,n=4)
        b.disk('路书',c+uv[:,0,None]*X+uv[:,1,None]*U,N)
    b.section('35 · 仪表组合')
    a=V(x,face-.028,top-.034)
    if i in (0,2,3):
        span1=.196 if i!=2 else .212
        # 顶棚罩在仪表上方形成遮光边。
        curve_x=np.linspace(-1,1,30)
        profile=V(span1*curve_x,0,.104-.043*curve_x**4)
        b.grid('麂皮',[a+profile+Y*.104-Z*.053,a+profile+Y*.022,a+profile-Y*.052,a+profile-Y*.070-Z*.013],Z)
        b.tube('胶条',a+profile-Y*.070-Z*.013,.006,n=6,ref=Y)
        panel('消光',a,span1*2,.150,.062,.041)
        panel('黑塑',a+N*.029,span1*1.93,.142,.018,.032)
        a=a+N*.042
        if i==2:
            for j in [-1,1]:
                dials(b,a+X*j*.093,U,N,.063,i,'速度针' if j<0 else '转速针')
                for d in range(3):
                    panel('深红' if d else '电蓝',a+X*j*.018+U*(d*.019-.022)+N*.011,.011,.007,.002,.001)
        else:
            for j in [-1,0,1]:
                dials(b,a+X*j*.115,U,N,.067 if j==0 else .043,i,['余量','速度针','转速针'][j+1])
    elif i!=5:
        a+=N*.014
        panel('消光',a,.436,.138,.042,.028)
        panel('钛灰',a+N*.023,.428,.129,.014,.023)
        panel('黑钢琴',a+N*.032,.421,.119,.008,.021)
        for k in(-1,1):
            dials(b,a+k*X*.132+N*.041,U,N,.054,i,'速度针' if k<0 else '转速针')
            for j in range(7):
                # 左右独立液位表，精简版保留高低标线。
                m='仪表' if i==1 else '深红' if j==0 else '白金仪表'
                panel(m if j<(6 if k<0 else 4) else '钛灰',
                      a+N*.044+U*(j*.009-.028)+X*k*.062,.012 if j<6 else .017,.005,.001,.001)
        if i==1:
            monogram(b,a+N*.042+U*.009,X,U,.024,c.grade,'钢灰')
        else:
            # 高地起伏图标与旅行车型相呼应。
            line=curve([(-.044,-.017),(-.029,.010),(-.013,.001),(.005,.026),(.021,.008),(.029,.011),(.042,-.018)],20)
            b.tube('白金仪表',a+N*.044+line[:,0,None]*X+line[:,1,None]*U,.001,n=4,ref=N)
        panel('光学面罩',a+N*.062,.414,.114,.001,.016)
    else:
        # 原型车从方向盘上方读取仪表。高出的台面在背后用碳纤维遮光罩封口。
        a+=Z*.083
        panel('碳纤',a+Y*.042-Z*.050,.435,.242,.091,.044)
        panel('碳纤',a,.422,.171,.048,.029)
        for k in(-1,1):
            dials(b,a+k*X*.143+N*.026,U,N,.046,i,'速度针' if k<0 else '转速针')
        a+=N*.032
        panel('黑钢琴',a,.147,.081,.022,.011)
        # 转动蝶形方向盘时中心区域会被遮住，路书独立放在右侧开关板上沿。
        # 两块仪表的轴心保持一致，中间是独立的分段报警灯。
        for k in (-1,1):
            for j in range(5):
                alert=a+N*.013+X*k*(.019+j*.010)+U*.009
                panel('仪表' if j<3 else '琥珀' if j==3 else '深红',alert,.007,.013,.001,.001)
            panel('钛灰',a+N*.013+X*k*.035-U*.011,.049,.003,.001,0)
        nav=V(.334,face-.037,top+.040)
        b.box('消光',nav+V(0,.026,-.057),(.125,.058,.063),.006)
        panel('碳纤',nav,.211,.122,.037,.012)
        panel('黑钢琴',nav+N*.020,.197,.113,.009,.010)
        navigator(nav+N*.026,.188,.104,.007)
    b.section('36 · 通风与中央控制')
    if i!=5:
        # 路书由实时赛道渲染。复古掀背保留卡带机和可拆卸式导航。
        a=V(.018 if i==1 else .013 if i==4 else 0,face-.047,top-[.074,.064,.100,.080,.068][i])
        w=[.215,.289,.181,.204,.254][i]
        h=[.128,.117,.089,.118,.144][i]
        panel('钛灰',a,w,h,.032,.014)
        panel('黑钢琴',a+N*.018,w-.007,h-.008,.016,.011)
        if i!=2:
            nav_width=min(w-.016,(h-.012)*1.92)
            navigator(a+N*.0275,nav_width,h-.014,.008)
            if i==1:
                for k in (-1,1):
                    for j in range(4):
                        p=a+N*.028+X*k*.119+U*(.033-j*.022)
                        panel('钢灰',p,.022,.017,.003,.003)
                        panel('白金仪表',p+N*.002,.009,.002,.001,0)
        else:
            panel('消光',a+N*.028,.166,.025,.007,.005)
            panel('胶条',a+N*.032,.131,.008,.003,.002)
            for j in range(5):panel('钢灰',a+N*.031-U*.028+X*(j-2)*.023,.016,.009,.005,.001)
            desk=V(.229,face-.070,top-.056)
            b.tube('胶条',[desk+V(0,.107,-.036),desk+V(0,.014,-.020)],.021,n=10,ref=X)
            panel('黑塑',desk,.209,.127,.034,.019)
            panel('黑钢琴',desk+N*.019,.198,.116,.009,.015)
            navigator(desk+N*.025,.185,.105,.008)
        p=V(0,face-.054,top-.198)
        panel('碳纤' if i==3 else '黑塑',p,.235,.080,.042,.016)
        if i in(0,2,4):
            for k in(-1,0,1):
                t=p+N*.024+X*k*.066
                b.cyl('拉丝银',t,N,.024,.019,16)
                b.cyl('黑钢琴',t+N*.010,N,.020,.005,16)
                b.torus('钢灰',t+N*.012,N,.021,.0013,16,5)
                panel(LIGHTS[i],t+N*.013+U*.013,.002,.006,.001,.0)
        else:
            for j in range(7):
                t=p+N*.024+X*(j-3)*.029
                if i==1:
                    panel('钢青' if j!=3 else '深红',t,.025,.028,.007,.004)
                    panel('白金仪表',t+N*.004,.011,.002,.001,.0)
                else:
                    b.cyl('拉丝银',t,N,.009,.007,9)
                    b.tube('钢灰',[t,t+N*.024+U*.009],.004,n=6,ref=X)
                    b.oval('红色仪表' if j==3 else '钢灰',t+N*.025+U*.011,(.005,.006,.009),n=8,h=5)
                    panel('白金仪表',t+U*.022,.013,.002,.002,.0)
        if i in(1,4):
            badge(b,lambda u,v,h:V(.401+u,face-.004-h,top-.097+v),-Y,(0,0),.038,.016)
            monogram(b,V(.486,face-.018,top-.097),X,Z,.021,c.grade,'拉丝银')
    for k in (-1,1):
        # 外侧出风格栅。
        a=V(k*(span-.082),face-.028,top-.089)
        if i in(0,3):
            b.cyl('消光',a,N,.052,.033,19)
            b.torus('钢灰' if i!=3 else '鎏金',a+N*.018,N,.046,.003,23,6)
            for j in range(6):
                t=j*pi/3
                p=X*sin(t)+U*cos(t)
                panel_axis=unit(np.cross(p,N))
                b.box('钛灰',a+p*.026+N*.019,(.037,.008,.009),0,(p,panel_axis,N))
            b.cyl('拉丝银',a+N*.02,N,.011,.011,14)
        elif i!=5:
            panel('钛灰',a,.122,.068,.039,.018)
            panel('消光',a+N*.020,.111,.059,.009,.013)
            for j in range(4):
                panel('钢灰',a+N*.023+U*(j-1.5)*.012,.096,.003,.007,.0009)
            panel('拉丝银',a+N*.029,.026,.006,.012,.002)
        else:
            panel('碳纤',a,.139,.087,.043,.013)
            for j in range(3):
                t=a+N*.024+X*.038*(j-1)
                b.cyl('钛灰',t,N,.015,.022,12)
                b.cyl(['深红','鎏金','电蓝'][j],t+N*.011,N,.012,.007,12)
                panel('仪表',t+U*.024,.011,.002,.001,.0)
    b.section('37 · 内后视镜与框架')
    # 风挡上沿相机和镜面，原型车将电子后视器布置在视线右上方。
    if i!=5:
        a=s.glass(1,0,.805)
        d=a-Y*.102-Z*.057
        b.oval('黑塑',a-Y*.021-Z*.021,(.055,.041,.033),n=15,h=7)
        b.tube('消光',[a-Y*.040-Z*.020,d],.011,n=7,ref=X)
        b.box('消光',d,(.243,.074,.034),.022,(X,Z,-Y))
        b.box('中后视',d-Y*.017,(.226,.065,.007),.014,(X,Z,-Y))
    else:
        a=s.glass(1,.548,.870)
        d=a+V(-.009,-.044,-.062)
        b.tube('黑塑',[a+V(-.078,-.015,-.011),d+V(-.071,.006,0)],.013,n=7,ref=X)
        b.box('碳纤',d,(.206,.069,.031),.012,(X,Z,-Y))
        b.box('中后视',d-Y*.016,(.194,.058,.006),.010,(X,Z,-Y))
    for k in(-1,1):
        q=s.glass(1,k*.986,steps(18))
        # 几何内柱使驾驶视角能看到压条和内衬。
        b.tube('麂皮',q+V(-k*.007,-.011,-.015),.015,n=12,ref=X)
        q=s.window(k,np.linspace(.019,.937,22),.976)
        b.tube('麂皮',q+V(-k*.012,0,-.015),.018,n=12,ref=X)

def interior(s):
    seats(s);dash(s);steering(s);pilot(s)

def pilot(s):
    """可选的封闭式车手。游戏第一人称和展台静车可以独立隐藏整个批次。"""
    b=s.b;i=s.i;o=EYE[i]
    hub,r,U,N=wheel_geometry(i)
    b.section('40 · 车手 / 防火连体服',batch=10)
    suit=['蓝色防火布','麂皮','麂皮','红色防火布','灰色防火布','蓝色防火布'][i]
    tape=['肩带','蓝色防火布','缝线','缝线','肩带','肩带'][i]
    def rings(sequence,n=24,offset=o):
        # 按肩宽和胸围放样，截面依次为 z、y、x 半宽和 y 半深。
        z,y,w,d=A(sequence).T[:,:,None]
        t=arc(n)
        return offset+V(w*cos(t),y+d*sin(t),z)
    body=rings([(-.608,.071,.169,.083),(-.539,.061,.165,.115),(-.409,.031,.156,.109),
                (-.319,.007,.176,.121),(-.258,-.014,.209,.125),(-.223,-.031,.221,.102),
                (-.195,-.039,.204,.087),(-.174,-.045,.165,.079),(-.153,-.055,.094,.064),
                (-.133,-.059,.080,.052)])
    b.grid('麂皮',body[:5],loop=True)
    b.grid('麂皮',body[7:],loop=True)
    b.disk('麂皮',body[-1],Z);b.disk('麂皮',body[0],-Z)
    b.grid(suit,body[4:8],loop=True)
    b.tube('象牙白',body[6],.0021,n=5,loop=True,ref=Z)
    b.tube('缝线',body[:,6],.0032,n=5,ref=X)
    b.cyl('胶条',o+V(0,-.059,-.147),Z,.069,.083,16)
    strap_o=o+V(0,.177,-.512)
    for k in(-1,1):
        t=V(k*.115,.416,-.490)
        hip=o+V(k*.094,.066,-.600)
        knee=o+t
        heel=o+V(k*.119,.694,-.789)
        heel[2]=max(s.bb+.094,heel[2])
        b.tube('麂皮',curve([hip,(hip+knee)*.5+Z*.018,knee,knee+Y*.052-Z*.070,heel],13),np.linspace(.087,.042,14),n=10,ref=X)
        b.oval('消光',heel+Y*.050,(.061,.112,.061),n=12,h=7)
        b.tube('缝线',[hip+X*k*.069,knee+X*k*.060,heel+X*k*.031],.003,n=5,ref=X)
        # 肩、肘、腕三点由轮辋实际位置决定。
        hand=hub+X*k*(r-.010)+U*(.031 if i!=5 else .006)
        shoulder=o+V(k*.195,-.011,-.221)
        elbow=o+V(k*.225,.188,-.439)
        wrist=hand-Y*.071-Z*.025
        sleeve=curve([shoulder,shoulder*.47+elbow*.53+V(k*.014,-.021,.0),elbow,
                      elbow*.72+wrist*.28+V(k*.005,-.004,.002),wrist],20)
        sections=[(0,5,suit),(5,6,'象牙白'),(6,15,'麂皮'),(15,16,'灰色防火布'),(16,20,suit)]
        b.tube(sections,sleeve,np.interp(steps(20),[0,.11,.30,.47,.52,.63,.92,1],
            [.068,.074,.064,.059,.055,.062,.046,.037]),n=16,ref=X)
        b.oval(suit,shoulder,(.073,.076,.079),n=18,h=11)
        b.section('41 · 车手 / 手套和安全带',10)
        palm=hand+N*.019+X*k*.006
        b.oval('座椅',palm,(.041,.031,.055),n=14,h=8,basis=(X,-N,U))
        b.tube('麂皮',[wrist,palm-Y*.007],.036,n=10,ref=X)
        for j in range(4):
            knuckle=hand+U*(.030-j*.018)
            up=knuckle+V(k*.028,-.011,.005)
            tip=knuckle-X*k*.017-N*.021
            path=curve([up,knuckle+X*k*.025-N*.009,knuckle+X*k*.011-N*.026,tip],6)
            b.tube('座椅',path,.010,n=8,ref=U)
            b.tube('钢灰',path[1:3],.0105,n=7,ref=U)
        b.tube('座椅',curve([palm-Z*.005,palm-X*k*.029+Z*.008,hand+U*.019-X*k*.028],7),.014,n=9,ref=Y)
        b.tube(SEAM[i],[palm+N*.032-X*k*.02,palm+N*.034+Z*.017,palm+N*.030+X*k*.016],.003,n=5,ref=Y)
        # 肩带从座椅高位孔绕至胸前，腰扣位于中央。
        anchors=A([(k*.102,-.157,-.145),(k*.102,-.047,-.158),
                   (k*.112,.068,-.209),(k*.101,.119,-.259),
                   (k*.083,.144,-.369),(k*.041,.167,-.484),(k*.020,.170,-.503)])
        strap=curve(o+anchors,22)
        b.grid(tape,[strap-X*.027,strap+X*.027],Y)
        for side in(-1,1):
            b.tube('象牙白',strap+X*side*.022,.0012,n=4,ref=X)
        b.box('钛灰',strap[14],(.068,.018,.046),.006)
        b.box(tape,strap[14]+Y*.009,(.049,.009,.021),.002)
        b.tube(tape,[o+V(.164*k,.083,-.498),strap_o],.021,n=8,ref=Z)
        b.section('40 · 车手 / 防火连体服',10)
    b.cyl('钛灰',strap_o,Y,.043,.022,16);b.cyl('深红',strap_o+Y*.015,Y,.031,.012,13)
    b.section('42 · 车手 / 复合头盔',10)
    # 椭圆断面的全盔、铰链、三段折射镜带和下巴通风口。
    shell=rings([(-.144,-.021,.102,.117),(-.122,-.023,.115,.142),(-.105,-.026,.121,.157),
                  (-.079,-.035,.124,.156),(-.044,-.047,.130,.157),(.011,-.048,.131,.153),
                  (.058,-.053,.121,.145),(.099,-.056,.090,.113),(.121,-.061,.065,.081),
                  (.134,-.061,.028,.031)],52)
    b.grid('象牙白',shell,loop=True)
    b.disk('象牙白',shell[-1],Z)
    b.disk('黑塑',shell[0],-Z)
    b.tube('胶条',shell[0],.006,n=6,ref=Z,loop=True)
    for row in [1,6]:b.tube(suit,shell[row],.006,n=6,ref=Z,loop=True)
    v=np.linspace(-1.389,1.389,27)
    h=steps(6)[:,None]
    visor=o+V((.131+.004*sin(h*pi))*sin(v),-.046+(.169-.018*h+.004*sin(h*pi))*cos(v),
               -.061+.109*h+.012*sin(v)**2)
    b.grid('钢青',visor,Y)
    b.tube('胶条',visor[0],.0055,n=6,ref=Z)
    b.tube('胶条',visor[-1],.006,n=6,ref=Z)
    b.tube('鎏金',visor[-2],.0019,n=6,ref=Z)
    for k in(-1,1):
        b.cyl('钛灰',o+V(.131*k,-.018,.008),X*k,.019,.014,16)
        b.cyl('钢灰',o+V(.138*k,-.018,.008),X*k,.009,.008,10)
        b.torus('拉丝银',o+V(.138*k,-.018,.008),X*k,.016,.0016,15,5)
        b.cyl('消光',o+V(.143*k,-.018,.008),X*k,.004,.003,6)
        # 盔壳侧面的三色弧线沿材质法线向外偏移，避开面罩。
        side=-1 if k<0 else 1
        for off,m in [(.020,suit),(.005,'深红')]:
            a=A([[.121,-.069,.060],[.100,-.092,.036],[.069,-.150,-.006],[.027,-.196,-.034]])
            q=curve(a,16)
            q[:,0]*=side
            zz=q[:,2]+off
            centers=A([(-.044,-.047,.130,.157),(.011,-.048,.131,.153),(.058,-.053,.121,.145),(.099,-.056,.090,.113)])
            cy=np.interp(zz,centers[:,0],centers[:,1]);rx=np.interp(zz,centers[:,0],centers[:,2]);ry=np.interp(zz,centers[:,0],centers[:,3])
            angle=np.arctan2((q[:,1]-cy)/ry,q[:,0]/rx)
            curve_pts=o+V(cos(angle)*(rx+.0009),cy+sin(angle)*(ry+.0009),zz)
            b.tube(m,curve_pts,.0042,n=6,ref=Z)
    b.oval('消光',o+V(0,.128,-.098),(.061,.011,.018),n=15,h=6)
    for x in np.linspace(-.044,.044,6):
        b.box('钢灰',o+V(x,.138,-.097),(.004,.004,.017))
    b.section('车身')
