"""南湖飞车。使用国际单位、独立截面、轮心和装配点生成经典车车身。
车头为 +Y。编号对应旧存档，形状参数只影响图形，不改在用车型的驾驶设置。
"""
from fleet31_geom import *
from fleet31_fascia import Panels, optic
from fleet31_body import Skin
from fleet31_wheels import wheels
import fleet31_geom as geom

@dataclass(frozen=True)
class Shell(Spec):
    number:int
    track:float
    def center(self,i):
        k=(1,-1,-1,1)[i]
        half=min(self.W-(self.rw if i<2 else self.tw)*.5-.012,self.track*.5+(.008 if i<2 else 0))
        return V(k*half,self.front if i>=2 else self.rear,self.tire)

# 形体分组、车型、总长、总宽、顶高、轴距、前桥位置、胎半径、轮圈半径、胎宽、原色、侧裙、排气口。
CARS={
29:Shell(1,'Mitsubishi','Lancer Evolution VI',4.350,1.770,1.415,2.510,1.275,.325,.203,.214,.214,'e42625',.169,.545,.222,29,1.514),
30:Shell(0,'Subaru','Impreza WRC97',4.340,1.770,1.405,2.520,1.284,.323,.211,.214,.214,'1244bc',.156,.547,.208,30,1.506),
31:Shell(2,'Audi','Sport quattro S1 E2',4.240,1.860,1.344,2.224,1.073,.325,.195,.244,.248,'f9f8ee',.153,.607,.202,31,1.55),
32:Shell(2,'Lancia','Delta HF Integrale',3.900,1.770,1.360,2.480,1.166,.314,.202,.215,.215,'f3f4f1',.151,.523,.211,32,1.568),
16:Shell(5,'Mazda','787B No.55',4.782,1.994,1.003,2.662,1.255,.338,.226,.309,.350,'ff6114',.087,.175,.222,16,1.640),
9:Shell(3,'McLaren','F1',4.287,1.820,1.140,2.718,1.286,.323,.216,.235,.315,'b9c7d6',.118,.153,.211,9,1.572),
15:Shell(2,'Audi','Sport quattro',4.164,1.803,1.345,2.224,1.065,.315,.192,.225,.225,'e9e8da',.164,.535,.201,15,1.514),
7:Shell(0,'Porsche','911 Turbo 930',4.291,1.775,1.310,2.272,1.258,.314,.203,.215,.254,'e99343',.133,.504,.203,7,1.448),
2:Shell(2,'Toyota','Sprinter Trueno AE86',4.205,1.625,1.335,2.400,1.260,.294,.178,.192,.196,'eee9df',.153,.479,.201,2,1.361),
1:Shell(1,'Nissan','Skyline GT-R BNR34',4.600,1.785,1.360,2.665,1.360,.329,.228,.243,.245,'1250bf',.132,.530,.218,1,1.482),
3:Shell(0,'Toyota','Supra JZA80',4.520,1.810,1.275,2.550,1.342,.323,.217,.235,.267,'fbb41d',.134,.548,.219,3,1.511),
18:Shell(0,'Subaru','Impreza 22B',4.365,1.770,1.390,2.520,1.286,.322,.216,.235,.235,'1040b5',.144,.547,.209,18,1.492)
}
# 前后端深度、座舱四个纵向站位、窗线半宽、顶边半宽、玻璃弧度、顶冠落差、轮眉外扩量
CAB={
29:(.163,.156,-1.509,.811,-.929,.142,.724,.614,.121,.104,.057,.061),
30:(.192,.144,-1.506,.788,-.908,.132,.732,.598,.140,.111,.067,.060),
31:(.118,.103,-1.749,.668,-1.018,.258,.715,.631,.081,.065,.044,.107),
32:(.123,.097,-1.716,.663,-1.372,.081,.728,.596,.091,.063,.054,.094),
16:(.175,.561,-1.063,1.108,-.443,.286,.515,.362,.209,.162,.071,.014),
9:(.262,.158,-1.590,1.011,-.611,.214,.720,.544,.175,.128,.058,.038),
7:(.203,.168,-1.651,.722,-.604,.146,.668,.518,.094,.117,.080,.082),
2:(.117,.114,-1.735,.778,-.905,.176,.698,.587,.084,.042,.053,.025),
1:(.184,.145,-1.597,.767,-.844,.119,.740,.612,.132,.111,.060,.055),
3:(.283,.213,-1.575,.671,-.642,.112,.733,.582,.167,.138,.082,.039)}
CAB[15]=(.115,.111,*CAB[31][2:-1],.083)
CAB[18]=(*CAB[30][:-1],.05)
# 单独定义车身肩线、盖板中线和俯视外形，截面自后向前，以各自前后桥定位。
LINES={
29:([.918,.939,.945,.932,.912,.874,.854,.846,.799,.737,.699],
    [.926,.953,.953,.929,.908,.891,.874,.826,.772,.731,.698],
    [.886,.918,.949,.936,.924,.929,.930,.947,.931,.905,.859]),
30:([.857,.898,.906,.902,.871,.852,.816,.793,.749,.704,.668],
    [.877,.911,.935,.898,.898,.868,.825,.758,.712,.673,.642],
    [.890,.923,.942,.926,.925,.929,.934,.943,.923,.898,.854]),
31:([.856,.879,.908,.889,.869,.845,.833,.827,.796,.778,.755],
    [.919,.954,.940,.917,.904,.875,.852,.803,.782,.772,.747],
    [.859,.877,.886,.882,.870,.876,.875,.885,.871,.861,.824]),
32:([.835,.851,.855,.862,.847,.829,.804,.766,.742,.714,.679],
    [.867,.874,.882,.871,.856,.851,.824,.801,.761,.723,.681],
    [.873,.887,.899,.902,.894,.895,.899,.902,.897,.888,.856]),
16:([.558,.694,.765,.725,.638,.604,.681,.737,.618,.477,.363],
    [.549,.629,.668,.626,.597,.564,.489,.381,.288,.211,.170],
    [.986,.994,.999,.993,.978,.975,.978,.999,.994,.984,.954]),
9:([.690,.742,.821,.777,.713,.681,.731,.771,.688,.565,.481],
   [.709,.739,.761,.735,.713,.680,.606,.535,.464,.408,.356],
   [.857,.964,.996,.939,.902,.903,.933,.980,.939,.881,.796]),
7:([.638,.752,.778,.773,.772,.768,.754,.756,.733,.708,.673],
   [.686,.757,.799,.783,.758,.749,.704,.621,.540,.487,.458],
   [.802,.896,.926,.857,.825,.825,.866,.916,.906,.888,.850]),
2:([.823,.839,.856,.830,.809,.793,.786,.757,.710,.670,.623],
   [.843,.869,.888,.866,.850,.834,.798,.759,.705,.655,.603],
   [.892,.942,.980,.960,.956,.951,.965,.983,.942,.917,.891]),
1:([.880,.919,.939,.925,.899,.866,.834,.810,.771,.726,.691],
   [.907,.932,.948,.901,.873,.859,.824,.794,.750,.712,.672],
   [.872,.934,.944,.925,.920,.933,.941,.952,.933,.911,.857]),
3:([.812,.871,.916,.875,.806,.756,.785,.805,.764,.668,.591],
   [.808,.865,.890,.847,.821,.803,.783,.727,.665,.589,.526],
   [.854,.932,.959,.932,.913,.896,.924,.958,.937,.884,.775])}
LINES[18]=LINES[30];LINES[15]=LINES[31]

class WorksBuild(Build):
    """给四个投影面各留一个材质号，色带跨车门和轮眉时保持连续。"""
    def __init__(self,car):
        super().__init__(car)
        self.idx=car.number
        self.badged=True
        self.mats['遮阳贴']=(31,'ffffff',.05,.285,.41,0)
        for j,k in enumerate(['侧贴','顶贴','前贴','尾贴']):
            self.mats[k]=(36+j,*self.mats['车漆'][1:])
        for name,kind,color in [('胎印白',23,'c6c7c1'),('胎印黄',23,'ebbd41'),('胎印灰',7,'424347'),('奶白',23,'ebeae3'),('赛车金',4,'dfb15a'),('烽火',24,'e52b26'),('车身黑',14,'16181e'),
             ('鎏橙',22,'ff6011'),('荧黄',23,'e2f634'),('冠军黄',23,'ffd32b'),('森林绿',25,'008a62'),('白轮',23,'f3f1e4'),('老银',4,'afb4bb'),
             ('透明红',18,'d20711'),('灯罩黑',14,'151621'),('黄铜',4,'b8874e'),('排气钛',10,'565363')]:
            self.mats[name]=(kind,color,.62 if kind in (4,10) else .15,.24,.58,0)
    def grid(self,m,P,aim=None,**kwargs):
        if m=='黑钢琴' and self.idx in (9,16) and self.group[:2]=='06':m='车漆'
        if m=='车漆' and self.badged:
            if self.group[:2] in ('01','02','03'):m='侧贴'
            if self.group[:2]=='04' and aim is not None:
                m='顶贴' if aim[2]>.5 else '前贴' if aim[1]>0 else '尾贴'
            if self.group[:2]=='06':m='顶贴'
        return super().grid(m,P,aim,**kwargs)

class WorksSkin(Skin):
    def __init__(self,b):
        super().__init__(b)
        c=b.car;self.key=i=c.number
        self.nose,self.tail,self.a,self.d,self.ar,self.dr,self.w,self.wr,self.rf,self.rr,self.crown,self.flare=CAB[i]
        self.ya=self.tail-c.L;self.yb=c.L-self.nose;self.center=(self.a+self.d)*.5
        self.square=i in(15,31,1,2,29,32)
        self.window_posts={29:[.553],30:[.368],18:[.368],31:[.412],32:[.598],15:[.412],7:[.382],1:[.418],3:[.332],2:[.451],9:[],16:[]}[i]
        f,r=c.front,c.rear
        ys=[self.ya,.53*self.ya+.47*r,r,r+.363,-.59,.09,f-.48,f,.54*f+.46*self.yb,.27*f+.73*self.yb,self.yb]
        A0,B,W=LINES[i]
        self.belt=CubicSpline(ys,A0,bc_type='natural')
        self.mid=CubicSpline(ys,B,bc_type='natural')
        self.width=CubicSpline(ys,c.W*A(W),bc_type='natural')
        self.side_d=.010 if self.square else .025
        self.rad=c.tire+(.061 if i in(29,30,31,32) else .028 if i==16 else .037)
        self.lip=.012 if i==16 else .018
        self.sd=np.unique(np.r_[self.sd,.570,.583,.611,.632,.966,.984])
    def x_at(self,y,t):
        c=self.c;i=self.key
        v=sat(t);q=self.width(y)-self.delta(v)-self.side_d*exp(-((v-.318)/.204)**2)
        if i in(1,29,30,31,32,18,15,7,2,3):
            for a in (c.rear,c.front):
                spacing=ab(y-a)
                if i in (31,15,29,32):
                    flat=(.51 if i in(31,15,32) else .351)
                    base=1-smooth((spacing-flat)/(.205 if i!=31 else .142))
                    top=(.873-.022*(a>0)) if i!=29 else .86
                    f=base*(.95+.05*v)*(1-smooth((v-top)/(.08 if i!=29 else .104)))
                else:
                    base=exp(-(spacing/(.504 if a<0 else .452))**4)
                    f=base*(.83+.17*v)*(1-smooth((v-.73)/.27))
                if i==7 and a>0:f*=.60
                q+=self.flare*f
        if i in (9,16):
            q-=.046*exp(-((y+.17)/.621)**2)*exp(-((v-.48)/.22)**2)
        return q
    def deck(self,q,y):
        i=self.key;u=sat(ab(q));t=np.clip(y,self.ya,self.yb)
        a=self.mid(t);d=self.belt(t)
        if i==16:
            return mix(a,d,smooth((u-.31)/.506))+.025*sin(pi*u)**2-.009*smooth((u-.89)/.095)
        if i==7:
            u0=smooth((u-.498)/.322)
            ridge=.027+.044*smooth((t-1.44)/.51)
            return mix(a,d,u0)+ridge*exp(-((u-.771)/.151)**2)*smooth((t-.456)/.72)
        z=mix(a,d,smooth((u-.23)/.745))
        if self.square:z+=.009*exp(-((u-.786)/.047)**2)-.004*u**2
        else:z+=.017*exp(-((u-.801)/.14)**2)
        return z+.009*exp(-((u-.576-.047*t)/.046)**2)*smooth(t-.15)
    def bumper(self,k,u,t,lift=0):
        v=self.yb if k>0 else self.ya
        w=self.x_at(v,t)
        shape=self.nose if k>0 else self.tail
        curve=np.maximum(0,1-ab(u)**(4.45 if self.square else 2.82))**.525
        recess=.011+.019*exp(-((t-.046)/.14)**2)+.022*t**4-.014*exp(-((t-.49)/.21)**2)
        if k<0 and self.key==16:
            # C 组赛车尾部中间敞开，留出传动箱和承力杆件的空间。
            shape=.054+.353*smooth((ab(u)-.49)/.26)
        dx=u*w
        dz=mix(self.bb,self.deck(u,v),t)
        dy=v+k*((shape-recess)*curve)
        if k>0 and self.key==7:
            # 以镜圈的平面为基准压出灯碗。上缘顺接翼子板，下缘在转向灯上方收住。
            x=ab(dx)-.554
            h=dz-.614
            d=np.sqrt(x*x+1.122*h*h)
            socket=2.066-.352*h-.03*x
            influence=(1-smooth((d-.119)/.119))*(1-smooth((ab(u)-.893)/.107))
            dy=mix(dy,socket,influence)
        return V(dx,dy+k*lift,dz)
    def glass(self,k,u,t):
        p=super().glass(k,u,t)
        if self.key==7 and k<0:
            q=sat(A(t))
            p=p+Z*(.024*sin(pi*q))[...,None]
        return p
    def greenhouse(self):
        if self.key==16:
            from works_hero import canopy
            canopy(self)
        else:super().greenhouse()
    def end(self,k,sign=1):
        return Panels(self.b,lambda u,t,h:self.bumper(k,sign*u,t,h),k*Y,self.c.W,.635)
    def sidepanel(self,k):
        return Panels(self.b,lambda y,z,h:self.side(k,y,z,h),k*X,1,1)
    def lid(self,k=1,sgn=1):
        return Panels(self.b,lambda u,t,h:self.hood(k,sgn*u,t,h),Z,self.c.W,1)

def blade(b,material,w,y,z,chord,depth,sweep=.03,camber=.01,roll=.0):
    u=np.linspace(-1,1,70)[:,None];a=arc(36)
    xy=V(u*w,y+sweep*u*u+chord*.5*cos(a),z+roll*u*u+depth*.5*sin(a)*(1+.35*cos(a))-camber*cos(a)+.008*sin(a)**2)
    b.grid(material,xy,loop=True)
    for p,k in [(xy[0],-1),(xy[-1],1)]:b.disk(material,p,k*X)

def pipe(s,x,z,rad=.05,reach=.084):
    c=s.c;b=s.b
    tip=V(x,-c.L-reach,z);b.section('36 · 薄壁排气与消声段')
    if c.number not in (9,16):
        # 后围弧面上的隔热座。逐点求出外壳对应的纵向坐标，避免侧面露出大段消声鼓。
        def collar(radii,lifts):
            a=arc(60);r=A(radii)[:,None]*rad
            xx=x+r*cos(a);zz=z+r*sin(a)
            u=xx/s.width(s.ya)
            for _ in range(6):
                t=(zz-s.bb)/(s.deck(u,s.ya)-s.bb)
                u=xx/s.x_at(s.ya,t)
            return s.bumper(-1,u,t,A(lifts)[:,None])
        b.grid('孔洞',collar([.96,1.11,1.28],[.006,.006,.006]),-Y,loop=True)
        b.grid('钛灰',collar([1.225,1.254,1.31,1.34],[.006,.009,.009,.005]),-Y,loop=True)
        b.grid('胶条',collar([1.312,1.39],[.006,.002]),-Y,loop=True)
        b.torus('排气钛',tip+Y*.014,-Y,rad+.001,.0014,50,7)
    b.lathe('排气钛',tip,-Y,[(-.33,rad*.83),(-.204,rad*1.08),(-.163,rad),(-.021,rad),(0,rad)],42)
    b.lathe('镜铬',tip,-Y,[(-.022,rad),(-.009,rad+.001),(.001,rad),(.004,rad-.002),(.002,rad-.005),(-.027,rad-.006)],48)
    b.cyl('孔洞',tip+Y*.026,-Y,rad-.006,.002,38)
    b.lathe('黑塑',tip,-Y,[(-.002,rad-.005),(-.032,rad-.006)],39)
    b.cyl('钢灰',tip+Y*.365,Y,rad*1.42,.36,32)

def panel3(b,m,outline,k=1,w=.022):
    p=roundpoly(outline,.008,3)
    b.prism(m,p,X*k,w,min(.003,w*.27))

def hoop(b,point,axis,r=.064,bright=True,bezel='消光'):
    # 反射面、遮光芯、同心透镜及玻璃棱纹共享实际光轴。
    n=unit(axis);p=A(point);right=unit(np.cross(n,Z));up=unit(np.cross(right,n))
    b.lathe(bezel,p,n,[(-.053,1.025*r),(-.018,1.068*r),(-.003,1.046*r),(.002,r)],46)
    b.lathe('镜铬',p,n,[(-.008,r*1.035),(-.003,r*1.027),(.003,r),(.002,r*.913),(-.007,r*.895)],52)
    b.cyl('钢青',p-n*.003,n,r*.921,.004,40)
    b.lathe('钻石切面',p,n,[(-.001,.893*r),(.001,.817*r),(-.0003,.619*r),(-.0008,.248*r)],48)
    b.cyl('灯芯',p+n*.002,n,r*.709,.004,42)
    b.torus('拉丝银',p+n*.004,n,r*.56,.00197,41,5)
    b.cyl('日行' if bright else '灯芯',p+n*.005,n,r*.261,.002,26)
    for t in np.linspace(-.841,.841,23):
        h=r*math.sqrt(.802-t**2)
        b.tube('钻石切面',[p+n*.007+right*(r*t)+up*(j*h)for j in(-1,1)],.00079,n=4,ref=n,caps=False)
    b.lathe('光学面罩',p,n,[(.004,.936*r),(.011,.862*r),(.017,.642*r),(.021,.346*r),(.022,.0006)],55)
    b.torus('胶条',p-n*.008,n,1.037*r,.0025,52,6)

def taillamp(p,path,red=True):
    curve0=p.inset(path,'深红' if red else '钢灰','胶条',.005,.006,.008,.033,res=.027)
    u0,v0=curve0.min(0);u1,v1=curve0.max(0)
    for j,t in enumerate(np.linspace(v0+.027,v1-.026,8)):
        p.stripe('制动灯' if j in(2,4) else '透明红' if red else '钻石切面',[(u0+.020,t),(u1-.022,t)],.0055,.011)
    p.skin('光学面罩',curve0,.014,res=.024)
    return curve0

def glass_trim(s):
    b=s.b;c=s.c;i=c.number
    if i==16:return
    b.section('20 · 门缝、雨槽、后视镜和碰锁')
    for k in (-1,1):
        p=s.sidepanel(k)
        start=c.front-s.rad-.075
        split=s.window_posts[0] if s.window_posts else .495
        post=mix(s.a,s.d,split)
        if i==29:post=-.234
        if i==32:post=-.284
        rear=c.rear+s.rad+.056
        h=s.belt(start)-.029
        low=c.sill+.105
        door=rear if i in(29,32) else max(rear,post-.184)
        p.ribbon('胶条',[(start,h),(start+.012,.562),(start-.026,low+.082),(start-.061,low+.016),(start-.121,low),(door+.083,low),(door+.011,low+.055),(door,.451 if i not in(29,32) else .523)],.0021,.0033)
        if i not in(29,32):p.ribbon('胶条',[(door,.451),(door+.049,.552),(post,.61),(post,s.belt(post)-.011)],.002,.0031)
        if i in (29,32):
            p.ribbon('胶条',[(post,low),(post,.64),(post,s.belt(post)-.01)],.0021,.0029)
            t=steps(27)
            b.tube('胶条',s.window(k,.238+.054*t,.047+.818*t)+k*.002*X,.009,n=8,ref=X)
            p.ribbon('胶条',[(door,.523),(c.rear+.406,.601),(c.rear+.303,.731),(c.rear+.224,.812),(c.rear+.183,.919)],.0022,.003)
        for y in ([post+.095,post-.651] if i in (29,32) else [post+.159]):
            z=s.belt(y)-.101
            if i==9:z-=.008
            p.inset([(y-.083,z-.022),(y+.091,z-.022),(y+.081,z+.026),(y-.082,z+.026)],'胶条','车身黑',.002,.003,.003,.014)
            p.ribbon('车漆' if i not in (7,15,31,32,2) else '钛灰',[(y-.068,z+.004),(y+.068,z+.004)],.009,.013,n=10)
        # 独立玻璃镀层、上壳、镜座和三角板。
        a=s.window(k,.902,.092)
        dst=a+V(k*.184,-.019,.045)
        b.tube('黑塑',[a-k*X*.011-Z*.021,dst-k*X*.115-Z*.033,dst-k*X*.061],.024,n=14)
        if i in (15,31,32,2,1,29):
            b.box('车身黑' if i in(15,2,31,32) else '车漆',dst,(.183,.091,.097),.029,(X,Z,-Y))
            b.box('黑塑',dst-Y*.047,(.174,.081,.011),.018,(X,Z,-Y))
            b.box('镜铬',dst-Y*.052,(.157,.069,.005),.017,(X,Z,-Y))
        else:
            b.oval('车漆',dst,(.111,.086,.057),32,13)
            b.oval('消光',dst-Y*.052,(.103,.033,.054),35,12)
            b.oval('镜铬',dst-Y*.068,(.095,.022,.047),30,12)
        if i in (1,2,15,18):
            ends=[(s.ya+.035,.468),(c.rear-s.rad-.025,.484)],[(rear-.036,.484),(start+.041,.477)],[(c.front+s.rad+.014,.474),(s.yb-.022,.458)]
            for line in ends:p.stripe('胶条',line,.009 if i not in(2,15) else .022,.005)
        if k==1 and i not in (29,30,31,32):
            t=s.side(k,c.rear+.219,s.belt(c.rear+.219)-.066)
            b.cyl('钛灰',t,k*X,.050,.008,38)
            b.cyl('车漆',t+k*X*.004,k*X,.047,.003,38)
    if i in (29,30,31,32):
        windscreen(s)
        b.section('21 · 舱顶风道、天线和快拆锁扣')
        for k in (-1,1):
            y0=s.roof(k*.31,.834)
            if i==30:
                b.box('车身黑',y0,(.175,.27,.051),.018)
                b.box('消光',y0+Y*.138,(.158,.012,.034),.005)
            p=s.hood(1,k*.744,.295)
            b.cyl('钻石切面',p,Z,.025,.008,23)
            b.torus('钢青',p+Z*.01,Z,.016,.002,16)
            b.tube('钢青',[p+Z*.011,p+V(.009,.060,.019)],.0022,n=6)
        b.cyl('胶条',s.roof(0,.36),Z,.025,.032,20)
        b.tube('钛灰',[s.roof(0,.36),s.roof(0,.36)+V(.0,-.088,.321)],.00245,n=7)
        for k in (-1,1):
            for y in (c.rear,c.front):
                point=V(k*(c.track*.5),y-s.rad-.048,.23)
                b.box('胶条',point,(.241,.015,.319),.008)
                for j in (-1,0,1):
                    b.cyl('钻石切面',point+V(j*.075,-.008,.022),-Y,.005,.003,8)
        p=s.bumper(1,-.51,.257,.033)
        b.torus('烽火',p,Y,.031,.007,28)

def windscreen(s):
    b=s.b
    b.section('22 · 前风挡遮阳条与车队字样')
    nose=16==s.key
    w=.877 if nose else .94
    u=np.linspace(-w,w,73)[None,:];t=np.linspace(.777 if nose else .798,.936,10)[:,None]
    edge=s.glass(1,u,t)+V(0,.0032,.0034)
    b.grid('遮阳贴',edge,Z)
    b.tube('胶条',edge[0],.0018,n=6,ref=Y)
    b.tube('消光',edge[-1],.003,n=7,ref=Y)

def cabin(s):
    """实体座舱。两名拉力车组人员采用不同腕部姿势，中央驾驶席有两侧后移的乘客座。"""
    b=s.b;c=s.c;i=c.number
    rally=i in(29,30,31,32)
    mid=i in(9,16);scale=.85 if i==16 else .94 if i==9 else 1.
    side=0 if mid else -.319
    zh=c.h-(.192 if i==16 else .227 if i==9 else .256)
    y=.022 if mid else -.238
    b.section('25 · 隔热舱板与磨砂仪表台')
    face=y+.587;top=zh-.182
    b.box('麂皮',(0,face+.072,top-.116),(1.28 if i!=16 else .942,.272,.212),.034)
    b.box('地毯',(0,-.16,c.sill+.050),(1.321,1.92,.11),.024)
    b.box('碳纤' if rally or mid else '黑塑',(0,-.51,c.sill+.197),(.159,.952,.251),.039)
    b.tube('钛灰',[V(.005,-.012,.303),V(.023,.044,top-.112)],.012,n=12)
    b.oval('黑钢琴',(.023,.044,top-.108),(.029,.033,.043))
    for r in range(5):
        a=V(side+.075*(r-2),face-.072,top-.035)
        b.cyl('钛灰',a,-Y,.039,.035,25)
        b.cyl('孔洞',a-Y*.019,-Y,.034,.003,22)
        for j in range(9):
            v=V(cos(j*.54-.4),0,sin(j*.54-.4))
            b.tube('象牙白',[a+v*.026-Y*.022,a+v*.031-Y*.022],.0013,n=4,ref=Y,caps=False)
        b.tube('制动灯',[a-Y*.023,a+V(.012,-.023,.022)],.0016,n=5,ref=Y)
    for z in range(2):
        for j in range(6):b.cyl(('卡钳红','卡钳金','钛灰')[j%3],(.17+j*.031,face-.083,top-.13-z*.032),-Y,.009,.018,9)
    pos=V(side,y+.443,zh-.265)
    b.torus('麂皮',pos,unit(V(0,-1,.193)),.155*scale,.015,54,9)
    for a in (0,pi,-pi*.5):
        b.tube('拉丝银',[pos,pos+V(cos(a)*.149,0,sin(a)*.149)*scale],.018,n=8)
    b.cyl('碳纤',pos,Y,.049,.073,24)
    positions=[(side,y)]
    if i==9:positions.extend([(-.482,y-.277),(.482,y-.277)])
    elif not mid:positions.append((.319,y))
    for j,(x,t) in enumerate(positions):
        b.section('26 · 桶椅、护肩和六点式安全带')
        p=V(x,t-.099,zh-.234)
        b.box('座椅',p,(.408*scale,.093,.523*scale),.041)
        b.box('麂皮',p+V(0,.106,-.301*scale),(.409*scale,.388,.111),.052)
        b.box('麂皮',p+Z*.216*scale,(.252,.121,.193),.036)
        for k in(-1,1):
            b.oval('座椅',p+V(.168*k*scale,.064,-.027),(.051,.103,.243*scale))
            b.tube('肩带',[p+V(k*.106,.035,.173),p+V(k*.098,.161,.003),p+V(k*.071,.158,-.206)],.014,n=8)
        if j and not rally:continue
        paint='蓝色防火布' if i in (30,18,32) else '红色防火布' if i in(29,16) else '灰色防火布'
        b.section('38 · '+('领航' if j else '驾驶')+'员头盔与肩带',10)
        head=V(x,t+.046,zh)
        b.oval(paint,head+V(0,.008,-.269)*scale,(.192*scale,.119*scale,.187*scale))
        for k in (-1,1):
            b.tube('肩带',head+V(k*.095,A([-.049,.060,.124,.114]),A([-.112,-.121,-.241,-.390]))*scale,.017,n=9)
            elbow=head+V(k*.193,.133,-.374)*scale
            fingertip=(pos+V(.143*k*scale,-.012,.030)) if not j else head+V(.104*k,.241,-.289)
            b.tube(paint,[head+V(.165*k,0,-.183)*scale,elbow,fingertip],A([.062,.059,.036]),n=11)
            b.oval('象牙白',fingertip,(.042,.065,.043),18,8)
        from works_detail import helmet
        helmet(b,head,scale,'电蓝' if j and i in (29,31) else paint,rally)
        if j:b.box('象牙白',head+V(0,.214,-.303),(.191,.124,.018),.011)
    if rally:
        b.section('27 · 焊接防滚架与接头')
        for k in (-1,1):
            roof=V(.485*k,s.ar+.055,c.h-.082)
            post=V(.538*k,-.538,c.h-.071)
            b.tube('奶白',[V(.593*k,s.d-.160,.218),V(.607*k,s.d-.083,.814),V(.512*k,s.dr-.048,c.h-.082),post,roof,V(.581*k,-1.358,.626)],.025,n=12)
            b.tube('奶白',[V(.614*k,-.561,.198),post],.026,n=12)
            b.tube('奶白',[post,V(-.491*k,-1.223,.441)],.023,n=12)
            b.tube('奶白',[V(.605*k,.604,.696),V(.618*k,-.557,.234)],.021,n=12)
            b.tube('奶白',[V(.603*k,.576,.214),V(.612*k,-.537,.681)],.022,n=12)
        for q in (.105,.612,.9):
            a=s.roof(.84,q)-Z*.066
            b.tube('奶白',[a,a*V(-1,1,1)],.023,n=12)
    b.section('20 · 附件')
