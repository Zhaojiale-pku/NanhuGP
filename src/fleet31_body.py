"""腰线、肩部、轮洞、蒙皮及座舱。所有部位共用实际车身边缘函数。"""
from fleet31_geom import *

# 两个端面起点、玻璃舱底和顶的后/前位置，底宽、顶宽，前后玻璃弧矢，车顶曲率。
# 轻型、长轴、复古、低中置、高旅行、原型的座舱比例单独控制。
DATA=[
 # nose,tail  B0, B1    T0, T1   W0,W1   RF,RR   crown
 (.214,.186, -1.222,.581, -.785,-.036,.722,.576, .136,.152,.084),
 (.237,.189, -1.603,.771, -.803,.115,.795,.654, .163,.158,.085),
 (.117,.086, -1.527,.891,-1.320,.362,.745,.615, .090,.054,.050),
 (.352,.239, -1.263,1.004, -.461,.126,.719,.543, .177,.141,.064),
 (.154,.116, -1.865,.921,-1.566,.324,.828,.667, .106,.062,.061),
 (.351,.196, -1.140,1.056, -.518,.216,.552,.384, .195,.175,.075),
]
# 将轴心和中央车门作为控制点。尾至头依次是外板腰线、引擎盖中线与总半宽系数。
BELTS=[
 [ .721,.769,.820,.803,.742,.718,.721,.735,.700,.647,.588 ],
 [ .816,.870,.925,.906,.871,.841,.828,.829,.793,.700,.649 ],
 [ .823,.856,.868,.863,.832,.808,.789,.781,.763,.711,.672 ],
 [ .713,.766,.829,.812,.749,.719,.758,.768,.719,.582,.493 ],
 [ .916,.939,.982,.960,.948,.926,.921,.912,.887,.804,.764 ],
 [ .656,.749,.831,.786,.661,.636,.752,.806,.729,.533,.446 ],
]
CENTERS=[
 [ .718,.762,.796,.774,.728,.707,.686,.674,.627,.598,.550 ],
 [ .829,.875,.884,.873,.868,.828,.818,.786,.747,.677,.622 ],
 [ .840,.861,.868,.856,.834,.807,.794,.775,.748,.712,.672 ],
 [ .706,.737,.753,.729,.692,.674,.621,.542,.493,.424,.391 ],
 [ .921,.958,.976,.960,.948,.927,.912,.898,.866,.818,.783 ],
 [ .572,.630,.672,.639,.573,.543,.475,.398,.341,.274,.216 ],
]
WIDTHS=[
 [ .816,.948,.998,.968,.914,.912,.955,.991,.948,.853,.806 ],
 [ .885,.959,.998,.981,.925,.923,.956,.983,.952,.893,.805 ],
 [ .943,.968,.999,.982,.947,.938,.966,.998,.980,.921,.881 ],
 [ .834,.962,.999,.971,.846,.863,.955,.986,.972,.889,.836 ],
 [ .938,.975,.998,.976,.946,.946,.969,.989,.986,.938,.879 ],
 [ .882,.970,.997,.974,.898,.875,.967,.997,.993,.857,.803 ],
]
class Skin:
    def __init__(self,b):
        self.b=b;self.c=b.car;self.i=i=b.design;car=b.car
        self.nose,self.tail,self.a,self.d,self.ar,self.dr,self.w,self.wr,self.rf,self.rr,self.crown=DATA[i]
        self.ya=self.tail-car.L;self.yb=car.L-self.nose
        self.bb=car.sill;self.center=(self.a+self.d)*.5
        # 截面站位以四个轮心为基准。
        y=np.r_[self.ya,.53*self.ya+.47*car.rear,car.rear,car.rear+.385,-.59,.09,car.front-.48,car.front,
                 .54*car.front+.46*self.yb,.27*car.front+.73*self.yb,self.yb]
        self.belt=CubicSpline(y,BELTS[i],bc_type='natural')
        self.mid=CubicSpline(y,CENTERS[i],bc_type='natural')
        self.width=CubicSpline(y,np.minimum(1,WIDTHS[i])*np.full(11,car.W),bc_type='natural')
        self.side_d=.050 if i in (1,3) else .028 if i in(2,4) else .034
        self.rad=car.tire+[.043,.044,.052,.04,.070,.042][i]
        self.lip=[.019,.020,.024,.019,.052,.022][i]
        # 外板在上腰线有小半径特征切线，肩部压圆。
        self.delta=PchipInterpolator(
            [0,.033,.105,.161,.275,.44,.56,.642,.681,.731,.786,.834,.897,.932,.965,.985,1],
            [.056,.048,.043,.036,.024,.015,.010,.009,.0098,.008,.005,.001,0,.001,.006,.014,.035])
        self.sd=np.unique(np.r_[steps(17),.035,.161,.681,.692,.78,.92,.946,.964,.977,.985,.990,.995])
    def edge(self,y):
        return self.width(y)-.035
    def deck(self,q,y):
        # 小半径折肩与进气舱内的脊线在舱盖两端收束。
        y=np.clip(y,self.ya,self.yb)
        u=sat(ab(q));h=self.belt(y);d=self.mid(y)
        ridge=(.033 if self.i in (0,1,3,5) else .019)
        muscle=ridge*u**6*(1-u)*17.65
        blend=smooth((u-.05)/.95)
        if self.i==5:
            blend=smooth((u-.226)/.428)
            muscle+=.024*sin(u*pi*1.5)**2*u*(1-u)
        if self.i==3:
            blend=mix(blend,smooth((u-.08)/.68),smooth((y-.23)/.56))
        hood=.011*exp(-((u-.583-.04*y)/.052)**2)*smooth(y*.73)
        return mix(d,h,blend)+muscle+hood
    def x_at(self,y,t):
        d=self.delta(sat(t))
        # 侧片中部沿车门下缘洼入，保留轮眉的刚度。
        anchor=exp(-((y-self.c.rear)/.61)**2)+exp(-((y-self.c.front)/.60)**2)
        s=sin(pi*sat(t))**2
        taper=self.side_d*s*exp(-((t-.35-.09*y)/.275)**2)*(1-sat(anchor))
        return self.width(y)-d-taper
    def side(self,k,y,z,h=0):
        t=(z-self.bb)/(self.belt(y)-self.bb)
        return V(k*(self.x_at(y,t)+h),y,z)
    def sideuv(self,k,y,t,h=0):
        return V(k*(self.x_at(y,t)+h),y,mix(self.bb,self.belt(y),t))
    def bumper(self,k,u,t,lift=0):
        base=self.yb if k>0 else self.ya
        depth=self.nose if k>0 else self.tail
        width=self.x_at(base,t)
        # 端面边缘以椭圆弧导向前翼子板，面罩和压线投射到同一面。
        curve=np.maximum(0,1-ab(u)**(2.55 if self.i in(2,4)else 2.2))**.56
        recess=(.011+.029*exp(-((t-.085)/.157)**2)+.036*t**4 - .016*sin(t*3.75)**2)
        offset=(depth-recess)*curve
        z=mix(self.bb,self.deck(u,base),t)
        return V(u*width,base+k*(offset+lift),z)
    def hood(self,k,u,s,h=0):
        # 从舱盖前缘到车窗脚部。u 等宽采样，s 为纵向参数。
        ydeck=self.yb if k>0 else self.ya
        boundary=self.d if k>0 else self.a
        bridge=self.rf if k>0 else self.rr
        q=A(u);w=self.w/self.edge(boundary)
        x=sat(ab(q)/w)
        # 收敛到同一个截面边界，让玻璃脚部和翼子板在角部相接。
        y1=boundary+k*bridge*(1-x*x)
        y=mix(ydeck,y1,s)
        yy=y+(self.bumper(k,q,1)[...,1]-ydeck)*(1-s)**2
        xx=self.edge(y)*q+(self.edge(boundary)-self.edge(y1))*q*s
        z=self.deck(xx/self.edge(y),y)
        return V(xx,yy,z+h)
    def base(self,k,u):
        boundary=self.d if k>0 else self.a
        return self.hood(k,u*self.w/self.edge(boundary),1)
    def roof(self,x,t):
        y=mix(self.ar,self.dr,t)
        width=self.wr+.019*sin(pi*t)
        edge=.027 if self.i==2 else .044
        height=self.c.h-(.022 if self.i!=4 else .047)
        z=height+self.crown*(-.51*x**2-.49*x**8)+.022*sin(pi*t)
        return V(x*width,y+(1-x*x)*edge*(t*2-1),z)
    def glass(self,k,u,t):
        a=self.base(k,u);d=self.roof(u,1 if k>0 else 0)
        t=A(t);u=A(u);s=sin(pi*t)
        lifted=A(a)+(d-a)*t[...,None]
        dz=d[...,2]-a[...,2]
        tcap=.911 if self.i not in(2,4) or k>0 else .567
        # 车顶玻璃沿 A、C 柱逐渐放平，避免顶棚切线突然跳变。
        lift=dz*tcap*t*(.27+.73*t)*(1-t)
        return lifted+V(u*s*.010,k*s*.016,lift)
    def window(self,k,w,t):
        a=self.glass(-1,k,t);d=self.glass(1,k,t)
        u=A(w);t=A(t)
        y=mix(self.a,self.d,u);x=self.w/self.edge(y)
        h0=self.deck(x,y)
        z=h0-mix(self.base(-1,k)[2],self.base(1,k)[2],u)
        return a+(d-a)*u[...,None]+V(k*.019*sin(pi*u)*t,0,z*(1-t)+.022*sin(pi*u)*t)
    def body(self):
        b=self.b;car=self.c
        b.section('01 · 侧围')
        # 轮洞每道独立折边。用同样的弧长采样带构建内衬和包边。
        zones=[]
        y0=self.ya
        for ax in (car.rear,car.front):
            r=self.rad
            yline=np.linspace(y0,ax-r,26 if y0<car.rear else 62)
            zones.append((yline,np.full_like(yline,self.bb)))
            q=np.linspace(-pi/2,pi/2,43)
            y=ax+r*sin(q);z=car.tire+r*cos(q)
            zones.append((y,z))
            for k in (-1,1):
                b.section('02 · 轮罩')
                def arch(R,H):
                    return np.concatenate((
                      self.side(k,ax-R,self.bb,H)[None],
                      self.side(k,ax+R*sin(q),car.tire+R*cos(q),H),
                      self.side(k,ax+R,self.bb,H)[None]),axis=0)
                edge=arch(r,0)
                # 实体轮拱厚度由外至内递增，内衬下口保持轮胎可见。
                m='黑塑' if self.i in(2,4) else '车漆' if self.i!=5 else '碳纤'
                arc_xyz=[arch(r,-.009),arch(r,.002),arch(r+self.lip*.26,.006),
                         arch(r+self.lip*.83,.004),arch(r+self.lip,.0006)]
                b.grid(m,arc_xyz,k*X)
                inner=edge.copy()
                inner[:,0]=k*(car.W-(car.rw if ax<0 else car.tw)-.110)
                wall=mix(edge[None,:,:],inner[None,:,:],steps(6)[:,None,None])
                top=self.deck(wall[...,0]/self.edge(wall[...,1]),wall[...,1])-.010
                wall[...,2]=np.minimum(wall[...,2],top)
                inner=wall[-1]
                b.grid('消光',wall,Z*-1)
                b.disk('孔洞',inner,k*X)
            y0=ax+r
        yline=np.linspace(y0,self.yb,26)
        zones.append((yline,np.full_like(yline,self.bb)))
        b.section('01 · 侧围')
        for k in (-1,1):
            for y,bot in zones:
                t=(bot-self.bb)/(self.belt(y)-self.bb)
                T=t[None,:]+self.sd[:,None]*(1-t)
                b.grid('车漆',self.sideuv(k,y,T),k*X)
            # 车门下缘与中央连续折线。
            s=steps(40);y=mix(self.a,self.d,s)
            q=steps(12)[:,None];x=mix(k*self.w,k*self.edge(y),q)
            b.grid('车漆',V(x,y,self.deck(x/self.edge(y),y)),Z)
            b.section('03 · 侧裙与地板')
            y=np.linspace(car.rear+self.rad+.004,car.front-self.rad-.004,52)
            side=self.sideuv(k,y,0)
            band=[[0,-.002],[.015,.044],[.043,.041],[.057,.009],[.052,-.015],[-.013,-.031],[-.245,-.030]]
            def ribbon(dx,dz):
                return side+V(k*(dx+.009*cos(y*3)),0,dz)
            R=A([ribbon(*p)for p in band])
            b.grid('碳纤' if self.i!=4 else '黑塑',R,k*X)
            b.grid('车漆' if self.i not in(4,5) else '拉丝银',R[1:4]+V(k*.001,0,.0008),k*X)
            b.disk('黑塑',R[:,0,:],-Y)
            b.disk('黑塑',R[:,-1,:],Y)
            b.section('01 · 侧围')
        b.section('03 · 侧裙与地板')
        b.box('消光',(0,0,self.bb-.018),(1.092,car.length-.367,.034),.12)
        for k in (-1,1):
            name='前' if k>0 else '后'
            b.section('04 · '+name+'围')
            a=A(np.linspace(-1,1,83));u=np.sign(a)*(1.0-(1.0-ab(a))**1.52)
            T=np.unique(np.r_[self.sd,steps(24)])[:,None]
            b.grid('车漆',self.bumper(k,u,T),Y*k)
            if k>0:edge=self.w/self.edge(self.d)
            else:edge=self.w/self.edge(self.a)
            q=np.unique(np.r_[u,-edge,edge,np.linspace(-edge,edge,51)])
            s=steps(32)[:,None]
            b.grid('车漆',self.hood(k,q,s),Z)
            b.section('05 · '+name+'底板')
            xy=self.bumper(k,u,0)
            inner=xy.copy();inner[:,1]-=k*.395
            b.grid('消光',[xy,inner],-Z)
            # 最外端保留圆润压边，底部前唇向两侧上翻。
            t=ab(u)
            contour=xy+V(u*.045,k*.033,.014*t**6)
            splitter=[xy+Z*.015,contour+Z*.008,contour+V(.009*u,k*.008,-.009),
                    contour+V(.005*u,-k*.006,-.031),inner-Z*.033]
            b.grid('碳纤',splitter,k*Y)
            for sign in (-1,1):
                a=self.sideuv(sign,xy[0,1],0)
                ix=0 if sign<0 else -1
                end=car.front+self.rad if k>0 else car.rear-self.rad
                yc=np.linspace(xy[0,1],end,12)
                lower=self.sideuv(sign,yc,0)
                b.grid('黑塑',[lower,lower+V(sign*.009,0,-.022),lower+V(-sign*.18,0,-.029)],sign*X)
                b.disk('碳纤',A(splitter)[:,ix,:],sign*X)
        self.greenhouse()

    def greenhouse(self):
        b=self.b
        def band(m,fn,u,v,w):
            b.grid(m,fn(u[None],v[:,None]),w)
        b.section('06 · 车顶')
        roofmat='黑钢琴' if self.i in(3,5) else '车漆'
        band(roofmat,self.roof,np.linspace(-1,1,55),steps(29),Z)
        for k in (-1,1):
            b.section('07 · '+('风挡' if k>0 else '后风窗'))
            F=lambda u,v:self.glass(k,u,v)
            G=lambda u,v:self.window(k,u,v)
            # 玻璃、压住玻璃的黑色丝印和车顶包边相接。
            wide=.939 if self.i!=5 else .875
            A0=np.linspace(-wide,wide,47);span=np.linspace(-1,1,53)
            band('隔热玻璃',F,A0,np.linspace(.065,.917,26),Z)
            band('黑钢琴',F,span,np.linspace(0,.065,4),Z)
            band('胶条',F,span,np.linspace(.917,.957,3),Z)
            band(roofmat,F,span,np.linspace(.957,1,4),Z)
            for sign in (-1,1):
                band('胶条',F,sign*np.linspace(wide,wide+.024,3),np.linspace(.065,.918,24),Z)
                band(roofmat,F,sign*np.linspace(wide+.024,1,6),np.linspace(.065,.918,24),Z)
                b.tube('胶条',F(sign*(wide+.012),steps(24)),.0048,n=7,ref=X)
            border=A0
            b.tube('胶条',F(border,.017),.0055,n=7,ref=Y)
            if k>0:
                for a,d in [(-.84,-.03),(-.1,.85)]:
                    b.tube('黑塑',F(np.linspace(a,d,19),np.linspace(.113,.154,19))+Z*.005,.005,n=6,ref=Y)
                    b.tube('钛灰',[F(a+.37,.028)+Z*.005,F(a+.08,.085)+Z*.016,F(a+.356,.13)+Z*.013],.005,n=6,ref=Y)
            b.section('08 · 门窗与立柱')
            # 在侧窗两端预留涂漆 A/C 柱，较长旅行车增加一根中柱。
            back=[.159,.130,.097,.248,.114,.194][self.i]
            front=[.93,.948,.947,.951,.948,.915][self.i]
            aa=steps(28);wa=steps(50)
            # 几何边框独立于侧窗玻璃。上缘用切线圆角连接柱体，后缘按座舱类型上扬。
            def contour(t):
                cr=np.maximum(0,t-.669)/.331
                foot=np.maximum(0,.195-t)/.195
                shift=[.060,.095,.028,.155,.018,.005][self.i]
                bb=back+cr**4*.069+foot**3*.042+shift*t
                ff=front-cr**4*.062-foot**3*.035
                return bb,ff
            def window(q,t):
                r,a=contour(t)
                w=mix(r,a,q)
                return G(w,t)
            def frame(q,t):
                r,a=contour(t)
                return G(q*(r-.016),t)
            def front_pillar(q,t):
                r,a=contour(t)
                return G(mix(a+.016,1,q),t)
            band(roofmat,frame,steps(11),aa,k*X)
            band(roofmat,front_pillar,steps(7),aa,k*X)
            band('黑钢琴',lambda q,t:G(contour(t)[0]-.016*q,t),steps(2),aa,k*X)
            band('黑钢琴',lambda q,t:G(contour(t)[1]+.016*q,t),steps(2),aa,k*X)
            thick=.072 if self.i in(3,5) else .045
            end=.879 if self.i in(3,5) else .919
            band('隔热玻璃',window,wa,np.linspace(thick,end,23),k*X)
            band('胶条',window,wa,np.linspace(.014,thick,3),k*X)
            band('车漆',window,wa,np.linspace(0,.014,2),k*X)
            band('黑钢琴',window,wa,np.linspace(end,end+.029,3),k*X)
            band(roofmat,window,wa,np.linspace(end+.029,1,6),k*X)
            top=G(wa,1)
            b.tube(roofmat,top,.010,n=9,ref=X)
            b.tube('黑钢琴',window(wa,end+.009),.006,n=7,ref=X)
            trim='镜铬' if self.i in(1,2,4) else '胶条'
            b.tube(trim,window(wa,thick),.004,n=8,ref=X)
            for edge in (0,1):
                b.tube('胶条',window(edge,np.linspace(thick,end,24)),.0047,n=7,ref=X)
            if self.i in(1,4):
                b.tube(trim,window(wa,end+.022),.0038,n=6,ref=X)
                for edge in (0,1):
                    b.tube(trim,window(edge,np.linspace(thick,end+.022,24)),.0039,n=6,ref=X)
            for t in [0,1]:
                b.tube(roofmat,G(t,aa),.007,n=8,ref=X)
            posts=getattr(self,'window_posts',[[.299],[.379],[.405],[.495],[.326,.639],[]][self.i])
            for w in posts:
                q,v=uv(4,16)
                w0=w+(q-.5)*.042-.035*v
                b.grid('黑钢琴',G(w0,.048+.842*v)+k*X*.003,k*X)
                b.tube('胶条',G(w-.027-.035*aa,.048+.842*aa)+k*X*.003,.003,n=6,ref=X)
            # 翼子板侧围内衬。
            B=G(wa,.017)
            lower=B.copy();lower[:,2]=self.bb+.075
            b.grid('黑塑',[B-k*X*.004,lower-k*X*.02],-k*X)
            b.tube('麂皮',B-k*X*.024-Z*.021,.025,n=8,ref=X)
            c=F(span,.01)
            floor=c.copy();floor[:,2]=self.bb+.04
            b.grid('黑塑',[floor,c],-k*Y)
            b.tube('胶条',F(span,.935)-Z*.013,.012,n=8,ref=Y)
        # 夹层顶衬是独立可编辑曲面。
        band('麂皮',lambda u,v:self.roof(u,v)-Z*.021,np.linspace(-1,1,28),steps(16),-Z)
