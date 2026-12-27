from open_fonts import face
"""车队涂装。世界尺寸排版，装配和游戏共用同一坐标系。正反侧各有独立的印刷面。
两列端面，机盖和车顶共用俯视投影。离线抗锯齿后按像素游程存盘。
"""
import sys,math
from pathlib import Path
import numpy as np
from PIL import Image,ImageFont,ImageDraw
from works_body import CARS

root=Path(__file__).resolve().parents[1]
temp=root/'.stage33'

W='#fffef5';B='#10121a';G='#4a525c';Y='#ffd207';R='#e52424';N='#0d2550'
blue='#154faf';gold='#f1ff19';forest='#009064';orange='#ff6210'
K=2
class Plate:
    def __init__(self,canvas,panel,side=1):
        self.side=side
        if panel=='door':
            self.box=(0,0 if side>0 else 448,2048,448)
            self.fn=lambda x,z:(.5+side*x/5,1-z/1.12)
        if panel=='top':
            self.box=(0,896,2048,768)
            self.fn=lambda y,x:(.5+y/5,.5+x/2.2)
        if panel in ('front','rear'):
            a=1 if panel=='rear' else -1
            self.box=(1024 if a>0 else 0,1664,1024,384)
            self.fn=lambda x,z:(.5+a*x/2.3,1-z/1.12)
        self.canvas=canvas
        self.w,self.h=[int(k*K)for k in self.box[2:]]
        self.im=Image.new('RGBA',(self.w,self.h))
        self.draw=ImageDraw.Draw(self.im)
    def xy(self,x,z):
        u,v=self.fn(x,z)
        return round(u*self.w),round(v*self.h)
    def poly(self,col,ps):
        self.draw.polygon([self.xy(x,y) for x,y in ps],fill=col)
    def boxfill(self,col,x,y,w,h):
        self.poly(col,[(x,y),(x+w,y),(x+w,y+h),(x,y+h)])
    def line(self,col,ps,w):
        self.draw.line([self.xy(x,y) for x,y in ps],fill=col,width=max(1,round(w*K*404)),joint='curve')
    def dashed(self,col,a,b,w,seg=.094):
        x,y=a;s,t=b
        n=math.ceil(math.dist(a,b)/seg)
        for i in range(n):
            self.line(col,[(x+(s-x)*q/n,y+(t-y)*q/n) for q in (i+.06,i+.74)],w)
    def dot(self,col,x,y,w,h=None,inner=0):
        h=h or w
        l,t=self.xy(x-w*.5,y-h*.5);r,b=self.xy(x+w*.5,y+h*.5)
        self.draw.ellipse((min(l,r),min(t,b),max(l,r),max(t,b)),outline=col,fill=None if inner else col,width=max(1,round(inner*K*404)))
    def word(self,text,x,y,w,h,col=W,font='arialbd',angle=0,stroke=None,slant=0):
        f=face(font,166)
        d=7 if stroke else 0
        a,b,c,e=f.getbbox(text,stroke_width=d)
        el=Image.new('RGBA',(c-a+4,e-b+4))
        ImageDraw.Draw(el).text((2-a,2-b),text,font=f,fill=col,stroke_width=d,stroke_fill=stroke)
        if slant:
            el=el.transform((int(el.width+el.height*slant),el.height),Image.Transform.AFFINE,
                            (1,slant,-slant*el.height,0,1,0),Image.Resampling.BICUBIC)
        width=max(2,round(w*404*K));height=max(2,round(h*395*K))
        el=el.resize((width,height),Image.Resampling.LANCZOS)
        if angle:el=el.rotate(angle,Image.Resampling.BICUBIC,expand=True)
        px,py=self.xy(x,y)
        self.im.alpha_composite(el,(px-el.width//2,py-el.height//2))
    def end(self):
        self.canvas.paste(self.im,(self.box[0]*K,self.box[1]*K))

def number(p,x,y,w,h,n,caption,sponsor='RALLY'):
    p.boxfill(B,x-w/2-.009,y-h/2-.009,w+.018,h+.018)
    p.boxfill(W,x-w/2,y-h/2,w,h)
    p.boxfill(N,x-w/2,y+h*.31,w,h*.19)
    p.word(caption,x,y+h*.4,w*.85,h*.107,W,'arialbd',slant=.14)
    p.word(n,x,y-.025*h,w*.50,h*.555,B,'impact',slant=.102)
    p.boxfill(R,x-w*.5,y-h*.5,w,h*.155)
    p.word(sponsor,x,y-h*.427,w*.78,h*.087,W,'arialbd')

def diamond(p,x,z,size):
    for a in (0,2*math.pi/3,-2*math.pi/3):
        p.poly(R,[(x+size*(u*math.cos(a)-v*math.sin(a)),z+size*(u*math.sin(a)+v*math.cos(a)))for u,v in ((0,0),(.289,.5),(0,1),(-.289,.5))])

def ralli(p,x,y,w):
    p.word('RALLI',x-.216*w*p.side,y,w*.555,w*.127,W,'impact',stroke=B,slant=.06)
    for a in range(8):
        p.boxfill('#ff3315' if a<4 else '#ff9c1b',x+(.074+.014*a)*w*p.side,y-.063*w,.009*w*p.side,.13*w)
    p.word('ART',x+.353*w*p.side,y,w*.34,w*.127,W,'impact',stroke=B,slant=.06)

def swoop(p,x,y,r,rotate=0):
    def pt(u,v):
        v=v*.91
        return x+r*(u*math.cos(rotate)-v*math.sin(rotate)),y+r*(v*math.cos(rotate)+u*math.sin(rotate))
    for offset in range(3):
        a=np.linspace(-1.28+.197*offset,2.40-.19*offset,91)
        def line(s):
            return [pt(.98*math.cos(t)-.53*math.sin(t)+.05,t*.057+.295*math.sin(t)+.067*offset+s*math.sin((t-a[0])*math.pi/(a[-1]-a[0]))) for t in a]
        p.poly(gold,line(.057)+line(0)[::-1])
    for a,b,r0 in [(-.03,.13,.147),(.29,.173,.064),(.42,.09,.059),(.14,.036,.064),(.037,-.062,.056),(.221,-.109,.061)]:
        p.poly(gold,[pt(a+math.cos(t)*r0*r1*1.64,b+math.sin(t)*r0*r1)for t,r1 in zip(np.arange(8)*math.pi/4,(1,.28,1,.28,1,.28,1,.28))])

def mazda_side(p):
    p.boxfill(orange,-2.44,0,4.88,1.15)
    for x in (-2.28,-.545,1.184):
        p.poly(forest,[(x-.875,.01),(x,.865),(x+.853,.01)])
        p.dashed(W,(x-.869,.025),(x,.868),.016)
        p.dashed(W,(x,.868),(x+.848,.025),.016)
        p.dashed(W,(x+.869,.025),(x,.867),.016)
    p.poly(forest,[(-.545,.863),(.319,.012),(1.183,.863)])
    p.poly(orange,[(-.545,.863),(.319,.012),(.319,.863)])
    p.dashed(W,(-.54,.854),(.311,.024),.017)
    p.dashed(W,(.319,.018),(1.177,.867),.017)
    p.boxfill(W,-.585,.197,.468,.342)
    p.word('55',-.351,.37,.363,.269,B,'impact',slant=.14)
    p.word('RENOWN',.459,.435,.934,.148,N,'impact',stroke=W,slant=.17)
    p.word('CHARGE',.341,.245,.587,.104,W,'arialbd',stroke=N,slant=.21)
    p.word('mazda',-1.335,.708,.495,.08,W,'arialbd',slant=.14)
    p.boxfill(forest,-2.451,.692,.663,.423)
    p.word('787B',-2.208,.891,.278,.086,W,'impact',slant=.14)
    p.word('mazda',-2.252,.789,.207,.045,W,'arialbd',slant=.16)
    p.word('ROTARY',-1.888,.32,.257,.06,W)
    p.word('mazda',1.906,.293,.33,.064,W,'arialbd',slant=.17)
    p.word('787B',.063,.129,.293,.051,B,'arialbd',slant=.14)
    p.line(W,[(-2.223,.118),(-.21,.118)],.012)
    for x in (-1.794,1.849):
        p.boxfill(W,x-.116,.449,.232,.063)
        p.word('NANHU',x,.481,.188,.041,B,slant=.16)

def door(p,i):
    d=p.side
    if i==16:mazda_side(p)
    if i==29:
        p.poly(W,[(-1.511,.153),(-.388,.941),(.85,.988),(2.385,.244),(1.11,.113)])
        p.poly(B,[(-1.078,.108),(.346,.28),(2.23,.621),(1.943,.474),(.94,.269),(.045,.159)])
        p.poly('#ed2227',[(-.913,.134),(1.674,.386),(1.883,.277),(-.493,.107)])
        p.poly(B,[(-2.255,.72),(-1.827,.908),(-1.051,.958),(-1.452,.703)])
        p.word('EVOLUTION',-1.631,.837,.535,.078,W,'impact',slant=.15)
        p.word('VI',-1.75,.728,.186,.068,W,'arialbd',slant=.15)
        number(p,.351,.571,.494,.474,'1','MONTE CARLO','WORLD RALLY')
        diamond(p,-.559,.639,.128)
        p.word('MITSUBISHI',-.532,.489,.529,.075,B,'impact')
        p.word('MOTORS',-.546,.404,.349,.062,B,'arialbd')
        ralli(p,-.387,.291,.653)
        p.word('LANCER',.467,.277,.507,.067,W,'arialbd',stroke=B,slant=.151)
        for x in (1.84,-1.863):
            p.boxfill(B,x-.142,.33,.294,.09)
            p.word('RALLIART',x,.374,.261,.05,W,'impact',slant=.17)
            p.word('NANHU',x,.458,.225,.045,W,'arialbd',stroke=B)
        p.word('4WD',.858,.676,.237,.051,B,slant=.18)
        p.word('EVO VI',.922,.741,.267,.055,W,'impact',stroke=B,slant=.14)
    if i==30:
        p.line(gold,[(-2.204,.197),(.219,.21),(.987,.278)],.019)
        p.line(gold,[(-2.204,.161),(-.4,.178),(.597,.197)],.008)
        p.poly(gold,[(-2.273,.748),(-1.432,.892),(-.973,.914),(-1.894,.706)])
        p.poly(blue,[(-2.201,.726),(-1.304,.892),(-1.146,.897),(-1.765,.764)])
        swoop(p,-.531,.526,.596,.113)
        p.word('SUBARU',-.335,.343,.88,.135,gold,'arialbd',slant=.17)
        p.word('WORLD RALLY TEAM',-.338,.254,.75,.046,W,slant=.07)
        number(p,.466,.543,.421,.46,'3','RALLYE MONTE','WRC  1997')
        p.word('STI',-.965,.776,.206,.073,'#ff4462','impact',slant=.24)
        p.word('IMPREZA',-1.534,.819,.47,.068,W,'arialbd',slant=.13)
        for x in (1.834,-1.835):
            p.boxfill('#e52424',x-.115,.424,.23,.067)
            p.word('STI',x,.455,.128,.041,W,'arialbd',slant=.23)
            p.word('SUBARU',x,.367,.233,.041,W,'arialbd')
            p.word('AWD',x,.524,.205,.047,gold,'impact',slant=.19)
        p.word('NANHU',.543,.255,.304,.05,W,'arialbd',slant=.17)
    if i==31:
        p.boxfill(Y,-2.287,.102,4.647,.167)
        p.boxfill(B,-2.287,.225,4.647,.016)
        p.boxfill(Y,-2.317,.798,4.673,.173)
        for j,col in enumerate((G,B,R)):
            t=-1.757+j*.224
            p.poly(col,[(t,.128),(t+.18,.128),(t+.81,1.001),(t+.63,1.001)])
            t=.577+j*.17
            p.poly(col,[(t,.529),(t+.142,.529),(t+.453,1.03),(t+.311,1.03)])
        number(p,.467,.554,.456,.475,'5','SANREMO','SPORT  1985')
        p.word('quattro',-.097,.523,.547,.112,B,'arialbd',slant=.152)
        p.word('Audi Sport',-.094,.379,.471,.082,R,'arialbd',slant=.12)
        p.word('Audi',-1.692,.642,.302,.078,B,'arialbd')
        p.word('quattro',.03,.196,.609,.047,B,'arialbd',slant=.19)
        for x in (1.746,-1.763):
            p.word('Sport',x,.364,.266,.063,R,'arialbd',slant=.12)
            p.word('AUDI',x,.441,.233,.053,B,'impact')
        p.word('S1',.769,.686,.129,.083,B,'impact',slant=.21)
    if i==32:
        for j,(shade,w) in enumerate(((N,.231),('#3494d2',.176),(N,.111),(R,.074))):
            p.line(shade,[(-2.195,.827),(-1.397,.764),(-.97,.681),(-.526,.437),(-.101,.301),(.645,.253),(1.064,.473),(1.552,.708),(2.001,.748)],w)
        p.boxfill(N,-2.077,.103,4.149,.11)
        p.line(R,[(-1.975,.186),(2.011,.186)],.015)
        number(p,.256,.558,.463,.468,'4','MONTE CARLO','RALLY 1992')
        p.dot(R,-.499,.604,.271,.271)
        p.boxfill(N,-.802,.55,.606,.11)
        p.word('MARTINI',-.499,.603,.532,.081,W,'impact')
        p.word('R A C I N G',-.489,.424,.477,.049,B,'arialbd',stroke=W)
        p.word('LANCIA',-.373,.281,.474,.052,N,'arialbd',stroke=W)
        p.word('HF',-.975,.744,.126,.069,'#ef2423','impact',stroke=W,slant=.18)
        p.word('DELTA',.748,.716,.256,.061,N,'arialbd',stroke=W,slant=.12)
        for x in(-1.791,1.683):
            p.word('NANHU',x,.434,.239,.052,N,'impact',slant=.121)
            p.word('INTEGRALE',x,.307,.232,.037,R,'arialbd',slant=.116)
    if i==2:
        p.boxfill('#191b21',-2.4,-.10,4.8,.554)
        p.line(B,[(-2.2,.483),(2.2,.483)],.008)
        p.word('TWIN CAM 16',-.003,.267,.751,.062,'#c6c6be','arialbd',slant=.147)
        p.word('TRUENO',-1.729,.681,.253,.048,B,'arialbd',slant=.124)
    if i==15:
        p.boxfill('#282a32',-2.3,.105,4.6,.123)
        for j,col in enumerate((G,B,R)):
            t=-1.911+j*.106
            p.poly(col,[(t,.201),(t+.071,.201),(t+.444,.777),(t+.373,.777)])
        p.word('quattro',-.324,.306,.641,.084,B,'arialbd',slant=.126)
    if i==7:
        p.line('#17191e',[(-.743,.226),(.899,.225)],.028)
        p.word('turbo',.081,.32,.414,.083,B,'arialbi',slant=.13)
    if i in (1,18,3):
        p.word({1:'GT-R',18:'STI',3:'Twin Turbo'}[i],.826,.646 if i!=3 else .558,.157,.041,'#f3203b' if i==18 else W,'arialbd',slant=.173)

def top(p,i):
    if i==16:
        p.boxfill(orange,-2.49,-1.12,4.98,2.24)
        for x in (-2.13,-.383,1.364):
            for k in (-1,1):
                if k>0:p.poly(forest,[(x-.864,0),(x,.878),(x+.864,0)])
                else:p.poly(forest,[(x,.0),(x-.873,-.891),(x+.855,-.893)])
                for q in (-1,1):
                    p.dashed(W,(x,.0),(x+.864*q,-.891),.015)
                    p.dashed(W,(x,.888),(x+.864*q,.0),.015)
        p.boxfill(orange,-2.49,-1.12,.469,2.24)
        p.word('mazda',-2.23,0,1.103,.172,W,'arialbd',-90,N,.121)
        p.word('RENOWN',1.804,.001,.82,.166,N,'impact',90,W,.153)
        p.word('CHARGE',1.575,0,.662,.114,W,'arialbd',90,N,.167)
        p.boxfill(W,1.932,-.201,.356,.402)
        p.word('55',2.112,0,.307,.266,B,'impact',90,slant=.164)
        p.word('mazda',-.086,0,.575,.105,W,'arialbd',90,B,.115)
        p.boxfill(W,1.319,-.915,.367,.371)
        p.word('55',1.502,-.729,.257,.231,B,'impact',90,slant=.087)
        p.word('ROTARY',1.117,.78,.309,.06,W,'impact',90,B)
    if i==29:
        p.poly(W,[(2.241,-.971),(2.241,.956),(.926,.241),(.926,-.228)])
        for k in (-1,1):
            p.poly(B,[(1.293,k*.835),(1.153,k*.839),(1.897,k*.588),(2.093,k*.589)])
            p.poly(R,[(1.25,k*.84),(1.18,k*.841),(1.879,k*.606),(2.04,k*.603)])
        p.word('MITSUBISHI',1.847,0,.774,.098,B,'impact',90)
        p.word('MOTORS',1.969,0,.416,.067,B,'arialbd',90)
        p.boxfill(W,-.833,-.496,.899,.992)
        p.word('1',-.369,0,.411,.596,B,'impact',90,slant=.126)
        p.word('LANCER',-1.798,0,.764,.115,W,'impact',-90,slant=.17)
        p.word('EVOLUTION VI',-1.67,0,.694,.064,W,'arialbd',-90)
    if i==30:
        swoop(p,1.627,.011,.573,math.pi*.5)
        p.word('SUBARU',2.024,0,.766,.125,gold,'arialbd',90,slant=.161)
        p.word('IMPREZA',-1.764,0,.775,.134,gold,'arialbd',-90,slant=.176)
        p.boxfill(W,-.824,-.477,.88,.955)
        p.word('3',-.364,0,.466,.62,B,'impact',90,slant=.164)
    if i==31:
        for k in (-1,1):
            p.boxfill(Y,-2.363,.742*k,4.817,.36*k)
            for j,col in enumerate((G,B,R)):
                t=.890+j*.184
                p.poly(col,[(t,k*1.012),(t+.151,k*1.012),(t+.585,k*.373),(t+.43,k*.373)])
                p.poly(col,[(-t,k*1.012),(-t-.151,k*1.012),(-t-.585,k*.373),(-t-.43,k*.373)])
        p.word('quattro',1.816,0,.904,.148,B,'arialbd',90,slant=.175)
        p.word('Audi Sport',1.576,0,.606,.097,R,'arialbd',90)
        p.word('5',-.37,0,.517,.624,B,'impact',90,slant=.13)
        for n in (-1.5,-.5,.5,1.5):p.dot(B,-1.901,n*.133,.164,.17,.011)
    if i==32:
        for sign in (-1,1):
            for shade,w in ((N,.185),('#379adb',.143),(N,.09),(R,.059)):
                p.line(shade,[(-2.062,.744*sign),(-1.092,.648*sign),(-.462,.538*sign),(.51,.522*sign),(1.136,.436*sign),(1.758,.482*sign),(2.022,.668*sign)],w)
        p.word('4',-.567,0,.534,.689,B,'impact',90,slant=.062)
        p.word('LANCIA',-1.552,0,.853,.107,N,'arialbd',-90,slant=.097)
        p.dot(R,1.45,0,.443,.521)
        p.boxfill(N,1.369,-.466,.172,.932)
        p.word('MARTINI',1.447,0,.866,.125,W,'impact',90)
        p.word('R A C I N G',1.757,0,.585,.055,N,'arialbd',90)
    if i==2:p.line(B,[(2.013,-.395),(2.011,.395)],.011)
    if i==7:
        p.poly('#eeae39',[(1.957,.027),(1.929,.033),(1.888,.028),(1.889,-.029),(1.926,-.032),(1.96,-.019),(1.981,0)])
        for n in range(-1,2):p.line(B,[(1.91,n*.012),(1.94,n*.012)],.006)
    if i==9:
        p.word('F1',1.862,0,.097,.048,'#11141b','arialbd',90,slant=.171)
        p.poly(R,[(1.862,-.049),(1.822,-.069),(1.821,-.022)])
    if i==18:p.word('STI',-1.783,-.517,.139,.047,'#e92f59','impact',-90,slant=.21)

def ends(p,i,rear):
    # 端面上方的空白区域同时收纳弯曲的风挡字条。
    if not rear and i in (16,29,30,31,32):
        bg,fg,team,w={16:(Y,B,'mazda',.982),29:(R,W,'MITSUBISHI  MOTORS',1.397),
                    30:('#0e36ad',gold,'S U B A R U',1.21),31:(Y,B,'Audi  Sport',1.221),32:(W,N,'L A N C I A',1.114)}[i]
        p.boxfill(bg,-1.12,.934,2.24,.193)
        p.word(team,0,1.026,w,.096,fg,'arialbd',slant=.151)
        if i==29:
            for k in (-1,1):
                for j in range(7):
                    x=k*(.892+.023*j)
                    p.line('#ffc818' if j<4 else W,[(x,.977),(x-.018,1.073)],.013)
        if i==31:
            for k in (-1,1):
                for j in range(4):p.dot(B,k*(.779+j*.064),1.028,.082,.073,.009)
        if i==30:
            for k in (-1,1):p.word('STI',k*.918,1.028,.184,.084,'#ff4366','impact',slant=.2)
    if i==16:return
    labels={29:'EVO VI',30:'WRC 97',31:'S1 E2',32:'DELTA HF',1:'GT-R',2:'TRUENO',3:'Supra',7:'930',9:'McLaren F1',15:'quattro',18:'22B STI'}
    if rear:
        z={1:.315,2:.614,3:.292,7:.377,9:.512,15:.64,18:.612,29:.672,30:.621,31:.638,32:.587}[i]
        if i==31:p.boxfill(Y,-1.14,.101,2.28,.121)
        if i==32:
            for col,w in ((N,.142),('#369ed7',.097),(N,.067),(R,.038)):
                p.line(col,[(-1.153,.253),(-.717,.269),(-.346,.221),(.346,.221),(.717,.269),(1.153,.253)],w)
            p.word('LANCIA',0,.802,.369,.044,N,'arialbd')
        if i==2:p.boxfill('#16191f',-1.13,.083,2.26,.324)
        w=.428 if i!=7 else .361
        p.boxfill(B,-w*.56,z-.077,1.12*w,.154)
        p.boxfill(Y if i in (30,29,31) else '#e4e8e9',-w*.5,z-.061,w,.122)
        p.word(labels[i],0,z,w*.861,.084,B,'arialbd',slant=.114)
        if i in (29,30,31):
            p.word({29:'MITSUBISHI',30:'S U B A R U',31:'Audi Sport'}[i],0,z+.132,.447,.041,W if i!=31 else R,'arialbd',stroke=B if i!=31 else None)
            p.word({29:'LANCER',30:'IMPREZA',31:'quattro'}[i],-.417,{29:.452,30:.404,31:.369}[i],.242,.041,W if i!=31 else B,'arialbd',slant=.191)
        if i==7:p.word('P O R S C H E',0,.61,.625,.041,B,'arialbd')
        if i==3:p.word('Supra',.384,.46,.199,.041,B,'arialbi',slant=.15)
        if i==1:
            p.word('S K Y L I N E',0,.547,.401,.035,'#d6e2e6','arialbd')
            p.word('GT-R',.199,.632,.112,.042,'#ed2126','impact',stroke=W,slant=.176)
        if i==2:p.word('TOYOTA',-.423,.514,.193,.037,W,'arialbd')
    else:
        if i==29:p.poly(W,[(-.666,.731),(.666,.731),(.245,.157),(-.245,.157)])
        if i==30:p.word('SUBARU',0,.44,.52,.05,gold,'arialbd',slant=.134)
        if i==31:p.boxfill(Y,-1.154,.131,2.308,.159)
        if i==32:
            for col,w in ((N,.103),('#369ed7',.076),(R,.039)):
                p.line(col,[(-1.06,.303),(-.45,.228),(.45,.228),(1.06,.303)],w)
        if i==2:p.boxfill('#191b21',-1.2,.131,2.4,.363)
        if i in (1,3):p.dot('#a8afba',0,.529,.089,.051,.006)

def make(i):
    im=Image.new('RGBA',(2048*K,2048*K))
    for side in (-1,1):
        p=Plate(im,'door',side);door(p,i);p.end()
    p=Plate(im,'top');top(p,i);p.end()
    for rear in (True,False):
        p=Plate(im,'rear' if rear else 'front');ends(p,i,rear);p.end()
    size=2048 if i in(16,29,30,31,32)else 1024
    im=im.resize((size,size),Image.Resampling.LANCZOS)
    im.save(temp/f'works-{i}.png')
    pix=np.array(im)
    # 对极低覆盖率像素归零，直通透明层更容易游程压缩。
    pix[pix[:,:,3]<6]=0
    rgba=pix.view('<u4').ravel()
    off=np.r_[0,np.nonzero(rgba[:-1]!=rgba[1:])[0]+1,len(rgba)]
    runs=np.column_stack([np.diff(off),rgba[off[:-1]]]).astype('<u4')
    with (temp/f'wrap-{i}.bin').open('wb')as f:
        f.write(b'WRP1')
        f.write(int(size).to_bytes(4,'little'))
        runs.tofile(f)
    print('WRAP',i,size,len(runs),flush=True)

if __name__=='__main__':
    for i in (list(map(int,sys.argv[1:])) or CARS):make(i)
