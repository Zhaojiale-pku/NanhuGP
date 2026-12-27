"""六辆原创车的曲面工具箱。+Y 向前，+Z 向上，全部长度为米。
几何来自本目录的截面、曲线、机械零件和面片规则，未载入车型资源。
"""
from __future__ import annotations
from dataclasses import dataclass
import numpy as np
import json
import math
from pathlib import Path
from scipy.interpolate import CubicSpline,PchipInterpolator
from math import pi,tau
from numpy import sin, cos, exp, sqrt, abs as ab
ROOT=Path(__file__).resolve().parents[1]
TEMP=ROOT/'src'/'test-fleet31'
X,Y,Z=np.eye(3)
A=lambda v:np.asarray(v,dtype=float)
def V(x,y,z):
    return np.stack(np.broadcast_arrays(x,y,z),axis=-1)
def rotate(v,k,a):
    v,k=A(v),unit(A(k))
    return v*cos(a)+np.cross(k,v)*sin(a)+np.sum(v*k,axis=-1,keepdims=True)*(1-cos(a))*k
def norm(p):
    return np.sqrt(np.sum(p*p,axis=-1,keepdims=True))
def unit(p):
    p=A(p);return p/np.maximum(norm(p),1e-10)
def steps(n=12):
    return np.linspace(0,1,n+1)
def sat(x):
    return np.clip(x,0,1)
def smooth(x):
    u=sat(x)
    return u*u*(3-2*u)
def mix(a,b,f):
    return a+(b-a)*f
def uv(n,m):
    return np.meshgrid(steps(n),steps(m))
def arc(n):
    return np.arange(n)*tau/n
def periodic_diff(p,axis=0,loop=False):
    return np.roll(p,-1,axis)-np.roll(p,1,axis) if loop else np.gradient(p,axis=axis)
def curve(points,n=32,loop=False):
    pts=A(points)
    if loop:pts=np.vstack([pts,pts[:1]])
    u=np.r_[0,np.cumsum(norm(np.diff(pts,axis=0)).ravel())]
    if np.any(np.diff(u)<1e-8):return pts
    return CubicSpline(u,pts,bc_type='periodic' if loop else 'natural')(
        np.linspace(0,u[-1],n+1,endpoint=not loop))
def roundpoly(points,r=.1,n=3):
    """对二维凸形或凹形轮廓的每个拐点应用相邻边长限定的二次圆角。"""
    p=A(points);f=A(r).reshape(-1,1)
    a=np.roll(p,1,0)-p;b=np.roll(p,-1,0)-p
    s=np.minimum(np.minimum(norm(a),norm(b))*.47,f)
    a=p+unit(a)*s;b=p+unit(b)*s
    t=steps(n)[None,:,None]
    q=(1-t)**2*a[:,None]+2*t*(1-t)*p[:,None]+t*t*b[:,None]
    return q.reshape((-1,p.shape[1]))
def subdiv(p,n):
    p=A(p);q=np.roll(p,-1,0)
    t=np.arange(n)[None,:,None]/n
    return (p[:,None]*(1-t)+q[:,None]*t).reshape((-1,p.shape[1]))
def rect(x1,y1,x2,y2,r=.01,n=4):
    return roundpoly([(x1,y1),(x2,y1),(x2,y2),(x1,y2)],r,n)

@dataclass(frozen=True)
class Spec:
    id:int
    title:str
    grade:str
    length:float
    width:float
    h:float
    wb:float
    front:float
    tire:float
    rim:float
    tw:float
    rw:float
    color:str
    sill:float
    tip:float
    tz:float
    @property
    def rear(self):return self.front-self.wb
    @property
    def L(self):return self.length*.5
    @property
    def W(self):return self.width*.5
    def center(self,i):
        sign=[1,-1,-1,1][i]
        tw=self.rw if i<2 else self.tw
        x=self.W-tw*.5-(.034 if i<2 else .051)
        return V(sign*x,self.front if i>=2 else self.rear,self.tire)

MODELS=(
    Spec(0,'星火','S2',4.16,1.82,1.270,2.48,1.260,.323,.229,.222,.242,'e23a23',.125,.521,.254),
    Spec(1,'玄霆','GT',4.78,1.98,1.365,2.82,1.455,.352,.254,.250,.290,'254b87',.139,.627,.290),
    Spec(2,'追影','R',4.06,1.78,1.395,2.50,1.265,.311,.207,.203,.213,'187960',.142,.483,.250),
    Spec(3,'飞鸿','RS',4.52,2.00,1.165,2.70,1.295,.348,.254,.250,.310,'ffaa13',.105,.245,.420),
    Spec(4,'青峦','X',4.86,1.98,1.585,2.90,1.470,.374,.241,.254,.269,'dce1d9',.185,.647,.357),
    Spec(5,'逐日','9',4.78,2.04,1.080,2.88,1.385,.357,.229,.292,.330,'16b4bd',.084,.180,.492),
)
# 自定义材质键→游戏材质序号、sRGB、金属度、粗糙度、清漆、发光。
# 所有饰面均以参数和空间噪声生成，不携带厂商标志或外部贴图。
MATS={
'车漆':(1,'ec461e',.25,.24,1,0),
'隔热玻璃':(2,'b8d6e8',.00,.048,.28,0),
'光学面罩':(3,'f1faff',.01,.037,.42,0),
'钻石切面':(4,'c7c9cd',.91,.196,.48,0),
'拉丝银':(4,'929eaa',.83,.28,.15,0),
'香槟金':(4,'ad8555',.87,.25,.30,0),
'镜铬':(5,'dce1ed',.97,.092,.30,0),
'胎侧':(6,'272729',.00,.59,0,0),
'胎肩':(6,'1e1e1f',.00,.66,0,0),
'切痕':(6,'0d0e10',.00,.83,0,0),
'胶条':(7,'0e0f11',.00,.57,0,0),
'黑塑':(7,'1d2027',.02,.48,.05,0),
'制动盘':(8,'898889',.72,.345,0,0),
'盘纹':(8,'5c5c5b',.76,.39,0,0),
'卡钳红':(9,'ce211b',.24,.235,.84,0),
'卡钳金':(9,'e7a735',.25,.255,.80,0),
'钛灰':(10,'363e4a',.68,.29,.48,0),
'轮辐暗':(10,'25282d',.66,.265,.44,0),
'钢灰':(11,'66676b',.71,.29,.16,0),
'钢青':(11,'46566c',.75,.184,.14,0),
'碳纤':(12,'22262d',.48,.33,.52,0),
'蜂窝':(13,'202328',.36,.44,0,0),
'孔洞':(13,'060708',.04,.72,0,0),
'黑钢琴':(14,'0c1017',.22,.185,.64,0),
'消光':(14,'090b0e',.03,.47,.02,0),
'座椅':(15,'262529',.02,.5,.05,0),
'蓝色防火布':(15,'1c4872',.01,.67,.0,0),
'红色防火布':(15,'941c21',.01,.63,.0,0),
'灰色防火布':(15,'444956',.01,.72,.0,0),
'肩带':(17,'a1181f',.01,.68,.0,0),
'麂皮':(15,'15171d',.02,.62,.0,0),
'皮革':(15,'51342b',.03,.50,.03,0),
'地毯':(16,'131318',.00,.89,0,0),
'缝线':(17,'ae4a2c',.01,.49,.05,0),
'尾灯':(18,'e10b0a',.12,.14,.92,.82),
'尾灯深':(18,'770304',.22,.12,.86,.11),
'制动灯':(19,'cf0706',.21,.15,.77,.59),
'灯芯':(20,'8ba7bf',.36,.19,.28,.37),
'日行':(21,'def7ff',.04,.138,.44,2.9),
'仪表':(21,'78bfd0',.05,.275,.26,.81),
'琥珀':(27,'fd8306',.22,.176,.59,.46),
'鎏金':(22,'e4ae43',.58,.273,.36,0),
'象牙白':(23,'e3e6e9',.16,.275,.44,0),
'深红':(24,'8b1319',.17,.41,.15,0),
'电蓝':(25,'146797',.28,.257,.45,0),
'牌架':(28,'111823',.28,.277,.28,0),
'速度针':(29,'ef3229',.16,.234,.20,.97),
'转速针':(30,'ff532b',.16,.224,.20,.91),
'中后视':(32,'b1bcc9',.97,.081,.30,0),
'左后视':(33,'b2bec8',.97,.080,.30,0),
'右后视':(34,'b2bec8',.97,.080,.30,0),
'路书':(35,'09202b',.20,.188,.44,.13),
'琥珀仪表':(21,'ffb662',.03,.281,.28,.54),
'白金仪表':(21,'d8e5d9',.09,.203,.31,.65),
'红色仪表':(21,'f63832',.10,.232,.26,.58),
'胡桃饰面':(15,'5b3420',.01,.435,.31,0),
'釉灰饰面':(15,'4f5662',.04,.43,.06,0),
'橄榄缝线':(17,'d4b48a',.09,.57,.01,0),
}
BATCHES=['车身','透光组件','右后轮','右后卡钳','左后轮','左后卡钳','左前轮','左前卡钳','右前轮','右前卡钳','车手']

class Build:
    def __init__(self,car):
        self.car=car; self.design=car.id
        self.group='车身';self.batch=0
        self.surfaces={}
        self.mats=dict(MATS)
        self.mats['车漆']=(1,car.color,*self.mats['车漆'][2:])
    def section(self,name,batch=0):
        self.group=name;self.batch=batch
    def mesh(self,m,P,F,N=None,flat=False):
        pos=np.asarray(P,dtype='f').reshape((-1,3))
        fc=np.asarray(F,dtype='i4')
        if not len(fc):return
        cnt=fc.shape[1]
        if N is None:
            u,v,w=pos[fc[:,0]],pos[fc[:,1]],pos[fc[:,2]]
            if cnt==4:face=unit(np.cross(w-u,pos[fc[:,3]]-v))
            else:face=unit(np.cross(v-u,w-u))
            if flat:
                pos=pos[fc].reshape(-1,3)
                N=np.repeat(face,cnt,0)
                fc=np.arange(len(pos),dtype='i4').reshape((-1,cnt))
            else:
                N=np.zeros_like(pos)
                for i in range(cnt):np.add.at(N,fc[:,i],face)
                N=unit(N)
        if cnt==3:fc=np.c_[fc,fc[:,2]]
        slot=(1 if self.batch==0 and self.mats[m][0]in(2,3) else self.batch,self.group,m)
        self.surfaces.setdefault(slot,[]).append((pos,np.asarray(N,dtype='f').reshape((-1,3)),fc))
    def grid(self,m,P,aim=None,*,loop=False,wrap=False,flat=False,N=None):
        # 列向与行向的切向外积指定正面。用期望法线统一修正左右件绕序。
        P=A(P);h,w=P.shape[:2]
        i=np.arange(h if wrap else h-1)[:,None];j=np.arange(w if loop else w-1)[None,:]
        a=i*w+j;b=i*w+(j+1)%w;c=(i+1)%h*w+(j+1)%w;d=(i+1)%h*w+j
        fc=np.stack((a,b,c,d),-1).reshape(-1,4)
        n=np.cross(periodic_diff(P,1,loop),periodic_diff(P,0,wrap))
        if aim is not None and np.sum(aim*n)<0:
            fc=fc[:,::-1];n=-n
        if N is None and not flat:N=unit(n)
        self.mesh(m,P,fc,N,flat=flat)
    def disk(self,m,points,aim):
        p=A(points);v=p.mean(0)
        if np.sum(np.cross(p-v,np.roll(p,-1,0)-v)*aim)<0:p=p[::-1]
        ids=np.arange(len(p));f=np.stack((ids,np.roll(ids,-1),ids*0+len(p)),-1)
        pos=np.vstack([p,v])
        self.mesh(m,pos,f,np.broadcast_to(unit(aim),pos.shape))
    def lathe(self,m,c,axis,profile,n=56,*,flat=False,start=0,end=tau,phase=0):
        c=A(c);ax=unit(axis);p=A(profile)
        loop=(end-start)>=tau-1e-6
        a=Y if ab(ax[0])>.8 else X;b=unit(np.cross(ax,a));a=np.cross(b,ax)
        t=(np.arange(n+(0 if loop else 1))*(end-start)/n+start+phase)
        R=cos(t)[:,None]*a+sin(t)[:,None]*b
        xyz=c+p[:,0,None,None]*ax+p[:,1,None,None]*R
        self.grid(m,xyz,loop=loop,flat=flat)
    def cyl(self,m,c,axis,r,depth,n=32,*,caps=True,flat=False):
        h=depth*.5;c=A(c);a=unit(axis)
        if h>0:self.lathe(m,c,a,[(-h,r),(h,r)],n,flat=flat)
        if caps:
            b=Y if ab(a[0])>.8 else X;d=unit(np.cross(a,b));b=np.cross(d,a)
            xy=c+r*cos(arc(n))[:,None]*b+r*sin(arc(n))[:,None]*d
            self.disk(m,xy+a*h,a)
            if h>0:self.disk(m,xy-a*h,-a)
    def torus(self,m,c,ax,r,t,n=48,d=6):
        a=arc(d);ax=unit(ax);b=Y if ab(ax[0])>.8 else X
        z=unit(np.cross(ax,b));b=np.cross(z,ax)
        P=cos(arc(n))[:,None]*b+sin(arc(n))[:,None]*z
        N=cos(a)[:,None,None]*P+sin(a)[:,None,None]*ax
        self.grid(m,c+r*P+t*N,N,loop=True,wrap=True,N=N)
    def oval(self,m,c,d,n=20,h=10,basis=None):
        # 球面两极保留极小切片，导出时去掉退化三角形。
        phi=(steps(h)-.5)*(pi-.0001);t=arc(n);d=A(d)
        P=V(cos(phi[:,None])*cos(t),cos(phi[:,None])*sin(t),sin(phi[:,None]))
        N=unit(P/d);P=P*d
        if basis is not None:P=P@A(basis);N=N@A(basis)
        self.grid(m,A(c)+P,N,loop=True,N=N)
    def tube(self,m,pts,r,*,n=7,ref=Z,loop=False,caps=True):
        p=A(pts);v=unit(periodic_diff(p,0,loop))
        q=np.cross(v,ref)
        if np.any(norm(q)<1e-3):
            ref=X if np.max(ab(v[:,0]))<.985 else Y
            q=np.cross(v,ref)
        a=unit(q);b=np.cross(v,a)
        t=arc(n)[None,:,None]
        N=a[:,None]*cos(t)+b[:,None]*sin(t)
        xyz=p[:,None]+A(r).reshape(-1,1,1)*N
        if isinstance(m,list):
            # 同一段弯曲衣袖在纺织拼缝处共用截面，避免两层曲面相互穿插。
            for low,high,material in m:
                q=slice(low,high+1)
                self.grid(material,xyz[q],N[q],loop=True,N=N[q])
            if caps:
                self.disk(m[0][2],xyz[0],-v[0]);self.disk(m[-1][2],xyz[-1],v[-1])
        else:
            self.grid(m,xyz,N,loop=True,wrap=loop,N=N)
            if caps and not loop:
                self.disk(m,xyz[0],-v[0]);self.disk(m,xyz[-1],v[-1])
    def prism(self,m,outline,axis,thickness,bevel=0,*,flat=False,cap=True):
        p=A(outline);axis=unit(axis)
        center=p.mean(0);radial=p-center
        if bevel:
            inset=p-unit(radial)*bevel
            grid=np.stack((inset-axis*thickness,p-axis*(thickness-bevel),p-axis*bevel,inset))
            self.grid(m,grid,radial,loop=True,flat=flat)
        else:
            inset=p
            self.grid(m,[p-axis*thickness,p],radial,loop=True,flat=flat)
        if cap:
            self.disk(m,inset,axis);self.disk(m,inset-axis*thickness,-axis)
    def box(self,m,c,d,r=0,basis=None):
        # 圆角方向为局部高度，六个面通过小倒角连接。
        x,y,z=A(d)*.5
        a,b,k=(X,Y,Z) if basis is None else A(basis)
        q=rect(-x,-y,x,y,r,n=3) if r>0 else A([(-x,-y),(x,-y),(x,y),(-x,y)])
        p=A(c)+q[:,0,None]*a+q[:,1,None]*b+z*k
        self.prism(m,p,k,2*z,min(.19*r,.41*z),flat=not bool(r))
    def write(self):
        TEMP.mkdir(exist_ok=True)
        mapping=[];v=[];n=[];f=[];i=0
        centers=A([self.car.center(j)for j in range(4)])
        for (batch,key,m),patches in sorted(self.surfaces.items()):
            mat=self.mats[m];count=0;num=0
            for vs,ns,ff in patches:
                if not np.all(np.isfinite(vs)) or not np.all(np.isfinite(ns)):raise ValueError((key,m))
                if np.max(ab(vs))>2.4999:raise ValueError((key,m,vs.min(0),vs.max(0)))
                v.append(vs);n.append(ns);f.append(ff+i)
                i+=len(vs);count+=len(vs);num+=len(ff)
            mapping.append((batch,key,m,mat,count,num))
        v=np.vstack(v);n=np.vstack(n);f=np.vstack(f)
        print('MESH',self.design,v.shape[0],len(f)*2-int((f[:,2]==f[:,3]).sum()),len(mapping),v.min(0),v.max(0),flush=True)
        np.savez(TEMP/f'model{self.design}.npz',v=v,n=n,f=f,centers=centers,
                 meta=np.array(json.dumps(mapping,ensure_ascii=False)),title=self.car.title+' '+self.car.grade)
