"""南湖飞车 RX-7 车身曲面。运行本文件生成工作网格，再由 rotary_blender.py 烘焙并导出。"""
from fleet31_geom import *
import fleet31_geom as geom
from fleet31_body import Skin
from fleet31_fascia import Panels, optic
from fleet31_rear import plate, monogram
from fleet31_cabin import interior
from fleet31_wheels import wheels
from fleet31_trim import doors

# 驾驶参数、轴心、原色与旧存档使用同一编号。
car=Spec(0,'Mazda RX-7','RX7',4.285,1.760,1.23,2.425,1.2125,.319,.216,.235,.235,'e42319',.137,.566,.188)

class Rotary(Skin):
    def __init__(self,b):
        super().__init__(b)
        self.nose=.301; self.tail=.234
        self.ya=self.tail-car.L;self.yb=car.L-self.nose
        self.a=-1.416;self.d=.656;self.ar=-.579;self.dr=.029
        self.w=.711;self.wr=.541;self.rf=.195;self.rr=.281;self.crown=.075
        self.center=(self.a+self.d)*.5
        ys=[self.ya,-1.72,-1.54,car.rear,-.922,-.61,-.06,.42,.71,1.01,car.front,1.486,1.69,self.yb]
        self.width=CubicSpline(ys,[.823,.862,.875,.88,.867,.839,.824,.838,.852,.872,.88,.869,.834,.769],bc_type='natural')
        self.belt=CubicSpline(ys,[.788,.828,.85,.874,.852,.797,.75,.739,.756,.798,.823,.781,.705,.62],bc_type='natural')
        self.mid=CubicSpline(ys,[.808,.852,.876,.88,.832,.821,.814,.785,.774,.738,.693,.651,.599,.569],bc_type='natural')
        self.rad=.351;self.lip=.0145
        self.side_d=.042
        self.delta=PchipInterpolator([0,.039,.119,.268,.487,.68,.789,.847,.922,.965,.987,1.],
                                       [.065,.061,.047,.031,.017,.006,.002,.002,.005,.012,.021,.035])
    def deck(self,q,y):
        v=np.clip(y,self.ya,self.yb);u=sat(ab(q))
        d=self.mid(v);edge=self.belt(v)
        # 中心低鼻与轮拱高点连成两个圆润的翼子板。
        bow=smooth((u-.25)/.66)
        bump=(.014+.025*exp(-((v-1.31)/.48)**2))*sin(pi*u**1.7)**2
        return mix(d,edge,bow)+bump-.014*exp(-((u-.487)/.127)**2)*smooth((v-.68)/.55)
    def bumper(self,k,u,t,lift=0):
        p=super().bumper(k,u,t,lift)
        # 下唇内收、面罩上缘包住翼子板。车牌处留一块平整的安装面。
        q=sat(ab(u))
        offset=(-.057*(1.-t)**4-.028*t**6)*smooth(1.02-q)
        if k==-1:offset-=.043*exp(-(q/.37)**8-((t-.359)/.159)**8)
        return p+V(0,k*offset,0)

def nose(s):
    b=s.b
    b.section('10 · 前围和分流器')
    front=Panels(b,lambda u,t,h:s.bumper(1,u,t,h),Y,.755,.45)
    air=[(-.523,.133),(-.565,.408),(-.488,.501),(-.252,.523),(.252,.523),(.488,.501),(.565,.408),(.523,.133),(.38,.118),(-.38,.118)]
    front.inset(air,'孔洞','车漆',.007,.012,.018,.062)
    front.hex(roundpoly(air,.055),.029,.012)
    for t in np.linspace(.196,.418,5):front.ribbon('钢灰',[(-.481,t),(.481,t)],.0017,.012)
    for k in (-1,1):
        mirror=lambda path: [(k*u,t)for u,t in path]
        front.inset(mirror([(.61,.18),(.65,.39),(.936,.473),(.915,.187)]),'孔洞','黑钢琴',.005,.009,.012,.049)
        for t in (.239,.282,.325):
            front.ribbon('钢灰',mirror([(.686,t),(.875,t+.041)]),.0028,.011)
        visor=mirror([(.433,.652),(.49,.758),(.793,.821),(.966,.736),(.932,.63),(.755,.615),(.524,.595)])
        front.inset(visor,'黑钢琴','胶条',.005,.005,.009,.05)
        for j in range(23):
            u=.514+j*.017
            front.ribbon('拉丝银' if j<16 else '琥珀',[(k*u,.643+.042*(u-.6)),(k*u,.721+.062*(u-.53))],.004,.013,5)
        front.skin('光学面罩',roundpoly(visor,.053),.022,res=.018)
        # 正常行驶时翻灯盖与引擎盖共面，夜间以车灯后缘为枢轴翻出。
        hood=Panels(b,lambda u,t,h:s.hood(1,k*u,t,h),Z,.77,1.)
        outline=roundpoly([(.459,.159),(.469,.414),(.809,.448),(.865,.176),(.751,.148)],.032,5)
        hood.outline('胶条',outline,.003,.002,6)
        b.section('08H · 翻灯总成')
        hood.skin('车漆',outline,.0043,res=.015)
        hood.moulding('车漆',outline,.0005,.0044,.986)
        lid=s.hood(1,k*.655,.157)
        # 同车身坐标系下的下垂灯碗，转轴处不挤入翼子板。
        p=lid+V(0,-.034,-.062)
        b.box('黑塑',p,(.27,.112,.106),.026,(X,Z,-Y))
        for j in (-1,1):optic(b,p+V(j*.062,.055,-.006),unit(Y-Z*.37),.049)
        b.section('11 · 舱盖特征线')
        hood.ribbon('胶条',[(.441,.078),(.444,.182),(.452,.362),(.474,.652),(.663,.995)],.0021,.0013,6,40)
        hood.ribbon('胶条',[(.01,.084),(.441,.078)],.002,.0015)
        u=steps(52)
        p=s.side(k,.681+.063*u,.272+.355*u,.005)
        b.grid('黑钢琴',[p,s.side(k,.724+.069*u,.274+.354*u,.005),s.side(k,.76+.047*u,.298+.309*u,.003)],X*k)
        b.tube('车漆',p,.006,n=8)
    c=s.bumper(1,0,.783,.008)
    b.torus('镜铬',c,Y,.022,.0025,36)
    b.tube('镜铬',c+A([[-.018,.001,.005],[-.008,.001,.003],[0,.001,-.007],[.008,.001,.003],[.018,.001,.005]]),.0021,ref=Y)

def rear(s):
    b=s.b
    b.section('12 · 乌黑透镜与贯穿尾板')
    at=lambda u,t,h:s.bumper(-1,u,t,h)
    trim=Panels(b,at,-Y,.812,.65)
    span=[(-.964,.84),(-.91,.912),(-.71,.969),(0,.962),(.71,.969),(.91,.912),(.964,.84),(.938,.648),(.803,.616),(.34,.614),(0,.643),(-.34,.614),(-.803,.616),(-.938,.648)]
    outline=roundpoly(span,.064,6)
    trim.skin('黑钢琴',outline,.009,res=.022)
    trim.outline('胶条',outline,.004,.006,6)
    for k in (-1,1):
        for j in (0,1):
            u=k*(.532+.229*j)
            c=at(u,.784,.013)
            axis=unit(np.cross(at(u+.002,.784,.013)-c,at(u,.786,.013)-c))
            if axis[1]>0:axis=-axis
            r=.079 if j==0 else .072
            b.cyl('消光',c,axis,r+.009,.025,52)
            b.torus('钛灰',c+axis*.012,axis,r+.002,.0024,48)
            b.lathe('尾灯深',c,axis,[(.012,r),(.017,.954*r),(.021,.81*r),(.023,.03*r)],64)
            for f in (.46,.68,.88):b.torus('尾灯',c+axis*.023,axis,r*f,.002,56,5)
            b.lathe('制动灯',c,axis,[(.023,.61*r),(.025,.64*r),(.025,.788*r),(.022,.813*r)],64)
            b.cyl('尾灯',c+axis*.022,axis,r*.29,.006,30)
            for a in arc(18):
                offset=unit(np.cross(Z,axis))*cos(a)+Z*sin(a)
                b.tube('尾灯深',[c+axis*.024+offset*r*.3,c+axis*.024+offset*r*.54],.00104,n=4)
        lens=roundpoly([(k*.841,.877),(k*.954,.858),(k*.95,.658),(k*.886,.663)],.032)
        trim.skin('琥珀',lens,.023)
        for j in range(7):
            t=.684+j*.024
            trim.ribbon('尾灯深',[(k*.884,t),(k*.941,t+.005)],.0024,.026)
        rr=rect(.607,.242,.83,.304,.022)
        trim.skin('尾灯深',rr*[k,1],.008)
        trim.outline('胶条',rr*[k,1],.003,.007)
    # 后杠安装点与牌照灯向内收，压线沿圆角过渡。
    shell=rect(-.357,.213,.357,.497,.068,6)
    trim.inset(shell,'消光','车漆',.002,.009,.009,0)
    plate(s,(0,-2.148,.376),.410,.114)
    monogram(b,at(0,.791,.027),X,Z,.041,'RX7','拉丝银')
    trim.ribbon('制动灯',[(-.217,.893),(.217,.893)],.004,.019)
    trim.ribbon('胶条',[(-.972,.576),(-.59,.559),(0,.555),(.59,.559),(.972,.576)],.0029,.0042,7,69)
    b.section('13 · 排气尾段与消声器')
    center=V(-car.tip,-2.228,car.tz)
    b.cyl('孔洞',center+Y*.045,-Y,.065,.017,52)
    b.lathe('钢青',center,-Y,[(-.271,.048),(-.197,.064),(-.175,.074),(-.017,.074),(0,.073)],72)
    b.lathe('镜铬',center,-Y,[(-.026,.074),(-.003,.075),(.003,.074),(.005,.071),(.004,.069),(-.004,.068)],72)
    b.lathe('消光',center,-Y,[(-.005,.068),(-.051,.066)],64)
    b.cyl('钢灰',center+Y*.32,Y,.082,.31,42)
    for t in (-.175,-.102,-.035,.036,.109,.182):
        b.prism('碳纤',V(t*2.2,A([-2.122,-2.138,-1.807,-1.76]),A([.137,.085,.072,.145])),X,.009,.002)
    b.section('14 · 原色双支座弧形尾翼')
    for k in (-1,1):
        foot=V(k*.574,-1.949,.805)
        t=steps(23)[:,None]
        a=arc(30)
        x=k*(.574+.083*t+.018*sin(t*pi))+(.031+.032*(1-t)**3+.021*t**3)*cos(a)
        y=-1.924-.083*t+(.146-.052*sin(pi*t))*sin(a)
        z=.756+.269*t+.025*t*sin(a)
        b.grid('车漆',V(x,y,z),loop=True)
        b.oval('胶条',foot,(.068,.15,.012),32,8)
        b.oval('车漆',foot+Z*.013,(.071,.153,.026),32,9)
    u=np.linspace(-1,1,95)[:,None];v=arc(42)
    wing=V(.772*u,-1.994+.075*u**2+.122*cos(v),.994+.033*u**2+.023*sin(v)-.019*cos(v))
    b.grid('车漆',wing,loop=True)
    for edge,k in [(wing[0],-1),(wing[-1],1)]:
        b.disk('车漆',edge,k*X)
        b.oval('车漆',(.77*k,-1.919,1.027),(.019,.133,.042),36,15)
        for j in (-1,1):b.cyl('钢灰',(.787*k,-1.919+j*.042,1.028),X*k,.004,.005,10)

def rotary_finish(s):
    b=s.b
    b.section('17 · 后风挡除雾丝、接点和掀背胶边')
    u=np.linspace(-.879,.879,57)
    for t in np.linspace(.172,.823,12):
        p=s.glass(-1,u,t)+V(0,.0012,-.0011)
        b.tube('黄铜线',p,.00079,n=4,ref=Z,caps=False)
    for k in (-1,1):
        t=np.linspace(.144,.856,37)
        base=s.glass(-1,k*.884,t)
        b.tube('黄铜线',base+Y*.001,.00148,n=5,ref=X)
        b.tube('胶条',s.glass(-1,k*.961,t),.0043,n=8,ref=X)
        b.oval('钛灰',s.glass(-1,k*.884,.255),(.009,.021,.008),14,6)
    # 罩面贴合尾板，保留反光碗和灯芯的纵深。
    b.section('18 · 四枚尾灯罩、牌照照明与倒车灯')
    for k in (-1,1):
        for j in (0,1):
            u=k*(.532+.229*j)
            r=.079 if j==0 else .072
            c=s.bumper(-1,u,.784,.013)
            axis=unit(np.cross(s.bumper(-1,u+.002,.784,.013)-c,s.bumper(-1,u,.786,.013)-c))
            if axis[1]>0:axis=-axis
            b.lathe('光学面罩',c,axis,[(.013,r+.003),(.023,r+.002),(.029,r-.004),(.032,r*.671),(.033,.0008)],48)
            b.torus('黑塑',c+axis*.021,axis,r+.003,.0018,53,6)
        pos=V(k*.137,-2.15,.449)
        b.box('黑塑',pos,(.085,.031,.019),.006)
        b.box('灯芯',pos-Z*.011,(.066,.018,.005),.002)
        p=Panels(b,lambda x,t,h:s.bumper(-1,k*x,t,h),-Y,.812,.65)
        p.skin('灯芯',rect(.625,.251,.807,.29,.009),.012,res=.014)
        for a in np.linspace(.64,.794,17):p.ribbon('拉丝银',[(a,.254),(a,.289)],.0009,.015,n=4)
        p.skin('光学面罩',rect(.615,.247,.817,.295,.013),.019,res=.016)
    b.section('19 · 拉丝尾管、热变色圈、双层隔热板')
    pos=V(-car.tip,-2.228,car.tz)
    for i,m in enumerate(('钢青','钛灰','钢青','热钛','钢青','钢灰','香槟金','拉丝银')):
        x=-.028-.004*i
        b.lathe(m,pos,-Y,[(x-.004,.07428),(x,.07436)],64)
    for a in arc(32):
        v=X*math.cos(a)+Z*math.sin(a)
        b.tube('钛灰',[pos+v*.0744+Y*d for d in (.061,.101)],.00061,n=4,ref=Z,caps=False)
    for j in range(3):
        b.torus('钢灰',pos+Y*(.128+j*.008),Y,.074,.0015,50,6)
    for q in (-1,1):
        b.tube('钢灰',[pos+V(.083*q,.204,.012),pos+V(.104*q,.176,.081),pos+V(.117*q,.134,.102)],.007,n=9)
    b.section('20 · 前风挡排水口和清洗喷口')
    for k in (-1,1):
        pt=s.hood(1,k*.339,.879,.007)
        b.oval('胶条',pt,(.014,.018,.006),20,6)
        b.cyl('钛灰',pt+V(.001,-.014,.003),-Y,.002,.003,8)

def build():
    geom.TEMP=ROOT/'.stage33'
    b=Build(car);s=Rotary(b)
    b.mats['黄铜线']=(10,'795239',.57,.33,.06,0)
    b.mats['热钛']=(10,'514880',.81,.24,.37,0)
    # body 已装配风挡和车窗，重复提交会使半透明玻璃二次着色。
    s.body()
    for k in (-1,1):doors(s,k)
    nose(s);rear(s);rotary_finish(s)
    wheels(b);interior(s)
    b.write()

if __name__=='__main__':build()
