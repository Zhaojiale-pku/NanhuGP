"""按车型生成车身截面，分离轮圈、车身与刹车灯。米制，+Y 朝车头。"""
import numpy as np
from scipy.interpolate import PchipInterpolator
from math import pi,sin,cos,sqrt
import struct
from pathlib import Path
# 半宽、半长、轴距、车高、轮胎半径、轮圈半径、胎宽
models=[(.88,2.1425,2.425,1.23,.319,.216,.235),(.89,2.30,2.665,1.36,.327,.229,.245),(.8125,2.1025,2.4,1.335,.300,.178,.19),(.905,2.26,2.55,1.275,.328,.216,.25)]
# T 型车、甲壳虫、经典 Mini、930、F40、F1。车身不含后视镜宽度。
models.extend([(.84,1.74,2.54,1.86,.393,.301,.104),(.775,2.04,2.40,1.49,.319,.19,.165),
 (.705,1.527,2.036,1.35,.255,.134,.16),(.887,2.145,2.272,1.31,.316,.204,.244),
 (.985,2.179,2.45,1.124,.335,.216,.28),(.91,2.144,2.718,1.14,.333,.216,.26)])
def m(c,t=14):return (*bytes.fromhex(c),t)
paint=m('ffffff',16);dark=m('0b0c0e');trim=m('232732');steel=m('b8c8d1',12);glass=m('172638',11)
red=m('ab0a17',17);led=m('ff4526',18);amber=m('ff8b28',13);white=m('e7f8ff',13);rubber=m('17181a')
grip=m('242429');allparts=[]
def surface(p,c,smooth=True):
 p=np.asarray(p,dtype='f')
 n=np.cross(np.gradient(p,axis=0),np.gradient(p,axis=1))
 a=np.concatenate((p,n),axis=-1)
 q=np.stack((a[:-1,:-1],a[1:,:-1],a[1:,1:],a[:-1,1:]),axis=2).reshape(-1,4,6)
 if not smooth:
  normals=np.cross(q[:,1,:3]-q[:,0,:3],q[:,2,:3]-q[:,0,:3])
  q[:,:,3:]=normals[:,None]
 q[:,:,3:]/=np.maximum(1.e-9,np.linalg.norm(q[:,:,3:],axis=-1,keepdims=True))
 cols=np.broadcast_to(np.array(c,'u1'),(len(p)-1,len(p[0])-1,4)).reshape(-1,4)
 data=np.empty((len(q),4,5),'f');data[:,:,:3]=q[:,:,:3]
 data[:,:,3:4].view('i1')[:,:,:3]=np.round(q[:,:,3:]*127)
 data[:,:,3:4].view('i1')[:,:,3]=0
 data[:,:,4:].view('u1')[:]=cols[:,None,:]
 allparts.append(data)
def quad(a,b,c,d,k):surface([[a,d],[b,c]],k,False)
def box(x,y,z,w,l,h,k):
 a=np.array([[x+u*w*.5,y+v*l*.5,z-h*.5] for u,v in [(-1,-1),(1,-1),(1,1),(-1,1)]])
 b=a+[0,0,h];surface([a[[0,1,2,3,0]],b[[0,1,2,3,0]]],k,False)
 quad(*a,k);quad(*b,k)
def tube(path,r,k,n=8,cap=False):
 p=np.asarray(path);d=np.gradient(p,axis=0);d=d/np.maximum(1e-8,np.linalg.norm(d,axis=1,keepdims=True))
 vec=np.eye(3)[np.argmin(abs(d).max(axis=0))]
 u=np.cross(d,vec);u/=np.maximum(.00001,np.linalg.norm(u,axis=1,keepdims=True));v=np.cross(u,d)
 a=np.linspace(0,2*pi,n+1)[None,:,None]
 e=p[:,None]+np.array(r).reshape(-1,1,1)*(u[:,None]*np.sin(a)+v[:,None]*np.cos(a))
 surface(e,k)
 if cap:
  for j in [0,-1]:surface([np.broadcast_to(p[j],e[j].shape),e[j]],k,False)
def ring(x,y,z,axis,profile,c,n=48):
 a=np.linspace(0,2*pi,n+1);co=np.cos(a);si=np.sin(a)
 b=np.array([np.array([a*0+u,r*co,r*si]).T for u,r in profile])
 surface(b[:,:,[0,1,2] if axis==0 else [1,0,2]]+[x,y,z],c)
def disk(x,y,z,r,c,axis=1,n=32):ring(x,y,z,axis,[(0,.0001),(0,r)],c,n)
def dump(file):
 data=np.concatenate(allparts)
 mask=data[:,0,4:5].view('u1')[:,3]==11
 if np.any(mask):data=np.concatenate([data[~mask],data[mask]])
 file.write(struct.pack('I',data.size//5));data.tofile(file);allparts.clear()
 return len(data)
def glazed_details(i,roof,lo,hi,a,b,width):
 # 双雨刷、独立雨刷臂、前后挡风玻璃密封条和高位刹车灯。
 for side in [-1,1]:
  length=width*(.83 if i!=9 else .91)
  def point(t,offset,lift):
   y=hi-.061-.068*t-offset
   x=side*width*.388+(t-.5)*length
   return (x,y,float(roof(y))+.019-.027*(x/width)**2+lift)
  blade=[point(t,0,0) for t in np.linspace(0,1,14)]
  tube(blade,.009,rubber,7)
  tube([point(.05,-.031,.01),point(.24,-.029,.01),point(.56,0,.007)],.007,trim,7)
  tube([(side*width*.51*t,hi-.025,float(roof(hi-.025))+.014-.013*t*t) for t in np.linspace(0,1,11)],.009,trim)
 if i in (0,1,3,9):
  y=a-.083;h=float(roof(y))+.016
  box(0,y,h,.437,.045,.022,trim);box(0,y-.026,h,.383,.014,.016,red)
def mirror(i,side,w,y,h):
 length=.109 if i!=6 else .088
 for f,g,k in [(-1,.25,paint),(.25,.42,trim),(.42,.63,paint)]:
  # 流线型镜罩开口朝后，内嵌镜片
  arr=[]
  for t in np.linspace(f,g,14):
   scale=sqrt(max(.00001,1-t*t))
   arr.append([(side*(w+.041+length*scale*cos(q)),y-.078*t,h+.063*scale*sin(q)+.011*cos(q)) for q in np.linspace(0,2*pi,25)])
  surface(arr,k)
 surface([[(side*(w+.041+length*r*cos(q)),y-.05,h+(.063*sin(q)+.011*cos(q))*r) for q in np.linspace(0,2*pi,25)] for r in [.001,.771]],steel)
def lens(x,y,z,r,hue):
 # 灯罩镀铬饰圈、分区透镜与放射状棱纹
 ring(x,y,z,1,[(.017,r*1.055),(.004,r*1.064),(-.002,r*1.025),(0,r*.977)],trim,48)
 ring(x,y,z,1,[(.002,r*.964),(-.006,r*.895)],hue,48)
 ring(x,y,z,1,[(-.006,r*.895),(-.009,r*.798)],red if hue!=amber else amber,48)
 ring(x,y,z,1,[(-.009,r*.798),(-.01,r*.646)],hue,48)
 disk(x,y-.009,z,r*.636,m('5b141b') if hue!=amber else m('a95714'))
 ring(x,y,z,1,[(-.011,r*.402),(-.011,r*.515)],hue,40)
 for angle in np.arange(16)*pi/8:
  tube([(x+r*f*cos(angle),y-.009,z+r*f*sin(angle)) for f in [.825,.957]],.00145,m('915345'),4)
def body(i):
 w,L,wb,H,R,hub,tw=models[i];ax=wb*.5
 square=i in (1,2)
 # 前后悬、隆起的轮拱、引擎盖、车门腰线分别放样
 lengths=[-1,-.94,-.82,-.62,-.37,0,.35,.61,.81,.95,1]
 heights=[[.755,.838,.872,.89,.823,.807,.801,.783,.695,.589,.511],[.872,.956,.961,.948,.932,.904,.9,.88,.821,.773,.702],[.834,.891,.903,.871,.847,.832,.811,.772,.721,.653,.606],[.806,.907,.957,.959,.868,.81,.813,.79,.721,.623,.556]][i]
 ratios=[[.83,.965,.993,1,.961,.951,.975,1,.977,.872,.705],[.905,.982,.995,1,.984,.975,.981,1,.982,.944,.88],[.918,.972,.984,1,.986,.978,.983,1,.978,.94,.904],[.804,.945,.989,1,.971,.948,.969,1,.984,.868,.692]][i]
 fy=PchipInterpolator(np.array(lengths)*L,heights);fw=PchipInterpolator(np.array(lengths)*L,np.array(ratios)*w)
 def sample(y):
  ay=abs(abs(y)-ax);inside=ay<R+.041
  hole=R+sqrt(max(0,(R+.041)**2-ay*ay)) if inside else .135
  top=float(fy(y));flare=max(0,1-((abs(y)-ax)/.594)**2)**2*(.026 if square else .083)
  return float(fw(y)),hole,top,flare
 def profile(y,s):
  b,u,t,f=sample(y);j=t+f-.113
  q=[(b-.181,u+.015),(b-.033,u),(b-.014,u+.011),(b,max(u+.019,j-.135)),(b-.003,max(u+.024,j-.047)),(b-.009,max(u+.028,j+.029)),(b-.026,max(u+.029,j+.078)),(b-.066,j+.101),(b*.799,t+f),(b*.67,t+f*.74+.015),(b*.56,t+.015),(b*.33,t+.026),(0,t+.034)]
  return [(s*x,y,z) for x,z in q]
 ys=np.unique(np.r_[np.linspace(-L,L,164),*[a+(R+.041)*np.cos(np.linspace(0,pi,39)) for a in [-ax,ax]]])
 for s in (-1,1):
  grid=[profile(y,s) for y in ys]
  cols=np.tile(paint,(len(ys)-1,12,1));cols[:,0]=dark
  if i==2:cols[:,1:4]=trim
  surface(grid,cols)
  for end in [-1,1]:
   z=profile(end*L,s)
   for j in range(1,len(z)-1):
    a,b=z[j:j+2];quad(a,b,(0,b[1],b[2]),(0,a[1],a[2]),paint if i!=2 or j>=4 else trim)
  for a in (-ax,ax):
   path=[];inside=[]
   for ang in np.linspace(-.01,pi+.01,40):
    y=a+cos(ang)*(R+.041);z=R+sin(ang)*(R+.041)
    path.append((s*(float(fw(y))-.01),y,z))
    inside.append((s*(w-.251),y,z))
   tube(path,.011,paint,12)
   surface([inside,path],dark)
   surface([inside,[(s*(w-.251),y,.145) for x,y,z in inside]],dark)
  box(s*(w-.078),0,.122,.106,wb-2*R-.071,.058,trim)
  box(s*(w-.081),0,.178,.085,wb-2*R-.095,.062,paint if i!=2 else dark)
  # 车门缝、把手和进气口
  for y in (-.71,.715):
   tube([(s*(float(fw(y))-.003),y,.206),(s*(float(fw(y))+.004),y,.51),(s*(float(fw(y))-.004),y,float(fy(y))-.106),(s*(float(fw(y))-.044),y,float(fy(y))-.019)],.0048,dark,6)
  box(s*(float(fw(-.556))-.008),-.556,float(fy(-.55))-.12,.028,.17,.037,dark)
  if i in (0,3):
   y=.705 if i==0 else -.746
   x=s*(float(fw(y))+.003)
   quad((x,y-.092,.298),(x,y+.06,.23),(x,y+.08,.603),(x,y-.028,.57),trim)
   for u in range(3):box(x+s*.003,y+.018,.33+u*.071,.012,.091,.013,dark)
  if i==2:
   for z in [.383,.415,.659]:box(s*(w-.018),0,z,.018,1.62,.013,dark)
  if i==1:
   for y in [.765,.84]:box(s*(w-.004),y,.402,.022,.047,.166,trim)
  # 低矮引擎盖折线
  line=[]
  for y in np.linspace(.92,L-.114,27):
   b,u,t,f=sample(y);line.append((s*b*.56,y,t+.017))
  tube(line,.005,trim,6)
 box(0,0,.215,1.33,2*L-.16,.19,dark)
 # 前风窗、侧窗、后玻璃和车顶连续过渡
 lo=[-1.7,-1.526,-1.892,-1.691][i];hi=[.93,.905,.862,.996][i]
 a=[-.513,-.796,-.917,-.601][i];b=[.104,.266,.303,.11][i]
 knots=[lo,lo+.08,(lo+a)*.5,a-.091,a,a+.19,b-.107,b,b+.089,(b+hi)*.5,hi-.042,hi]
 roof=PchipInterpolator(knots,[float(fy(lo))+.028,float(fy(lo))+.089,(H+float(fy(lo)))/2+.058,H-.043,H-.014,H,H-.001,H-.016,H-.049,(H+float(fy(hi)))/2+.056,float(fy(hi))+.071,float(fy(hi))+.028])
 def shell(y,s):
  base=float(fy(y))-.016;top=float(roof(y));delta=top-base
  bottom=float(fw(y))-.089
  topx=bottom-.065-.23*delta-.077*max(0,1-(y-lo)/.83)
  return [(s*x,y,z) for x,z in [(bottom,base-.03),(bottom-.003,base+.041),(bottom-.009,base+.057),(topx+.021,top-.052),(topx,top-.033),(topx-.037,top-.026),(topx*.71,top-.013),(topx*.47,top-.005),(0,top)]]
 for s in (-1,1):
  # 单独收边的后三角窗和 B 柱
  lines=np.linspace(lo,hi,127);tints=[]
  for y in lines[:-1]:
   cap=y<lo+.064 or y>hi-.059
   hood=paint if a<y<b or cap else glass
   side=glass if a-.461<y<hi-.184 and abs(y-a-.122)>.033 else paint
   if abs(y-a-.122)<.034:side=dark
   tints.append([paint,trim,side,trim if side==glass else paint,paint,hood,hood,hood])
  surface([shell(y,s) for y in lines],tints)
  tube([shell(y,s)[2] for y in lines[3:-2]],.011,dark)
  tube([shell(y,s)[4] for y in lines[2:-1]],.014,paint)
  for fraction in np.arange(.13,.9,.11):
   yy=lo+(a-lo)*fraction;row=shell(yy,s)
   tube([(x,y,z+.004) for x,y,z in row[5:]],.0026,m('555353'),4)
  # 独立镜座及反光镜
  tube([(s*(w-.134),.64,.865),(s*(w+.025),.59,.934)],.028,trim)
  mirror(i,s,w,.58,.952)
  # 门槛与车门上沿双道密封胶条
  tube([(s*(float(fw(y))-.002),y,.21) for y in np.linspace(-.73,.73,23)],.008,trim)
  for y in [a+.125,hi-.176]:
   tube(shell(y,s)[2:5],.017,trim)
  for y in (-.61,-.53):
   box(s*(float(fw(y))+.007),y,float(fy(y))-.119,.012,.011,.018,steel)
 glazed_details(i,roof,lo,hi,a,b,w*.768)
 # 后杠及尾翼
 def bumper(sign,z,height,rim,shade):
  rows=[]
  for d,bw in [(0,.954),(.017,.976),(.05,1),(height-.032,1),(height-.009,.982),(height,.955)]:
   rows.append([(w*bw*sin(q),sign*(L-.085+rim*cos(q)),z+d) for q in np.linspace(-pi/2,pi/2,48)])
  surface(rows,shade)
 for sign in [-1,1]:
  bumper(sign,.107,.073,.169,trim)
  bumper(sign,.175,.26 if sign==1 else .3,.146,paint if i!=2 else trim)
  for s in [-1,1]:
   # 前后保险杠角部与轮拱连接
   box(s*(w-.121),sign*(L-.24),.245,.106,.327,.184,paint if i!=2 else trim)
 box(0,-L-.064,.377,.514,.021,.153,dark)
 box(0,-L-.079,.379,.432,.014,.112,m('142f45'))
 if i!=2:
  for j in range(5):box((j-2)*.155,-L-.073,.153,.012,.167,.077,dark)
 for s in ([-1] if i!=3 else [-1,1]):
  ring(.566*s,-L-.126,.188,1,[(.179,.065),(.004,.079),(0,.078),(-.003,.071),(.079,.065)],steel,36)
  disk(.566*s,-L-.107,.188,.072,dark)
  if i==3:disk(.566*s,-L-.065,.188,.06,dark)
 if i in [0,1]:
  for s in [-1,1]:
   x=s*(.56 if i==0 else .652)
   # 双支座，弧形翼面
   surface([[(x+side,y,z) for y,z in [(-L+.081,.79),(-L+.183,1.063),(-L+.336,1.133),(-L+.387,.819),(-L+.081,.79)]] for side in [-.049,.049]],paint,False)
   for side in [-.048,.048]:quad((x+side,-L+.081,.79),(x+side,-L+.183,1.063),(x+side,-L+.336,1.133),(x+side,-L+.387,.819),paint)
   box(s*.793,-L+.196,1.139,.032,.299,.118,paint)
  rows=[]
  for xx in np.linspace(-.8,.8,42):
   yy=-L+.178+.069*xx*xx;zz=1.083+.082*xx*xx
   rows.append([(xx,yy+y,zz+z) for y,z in [(-.103,.039),(-.109,.01),(.059,-.021),(.119,.009),(.084,.035),(-.103,.039)]])
  surface(rows,paint if i==0 else trim)
 elif i==3:
  # A80 高位一体式拱翼
  pts=np.linspace(-pi/2,pi/2,52)
  surface([[((.786-.063*cos(q))*sin(t),-L+.244+.116*sin(q)+.071*sin(t)**2,.86+(.373+.041*cos(q))*max(0,cos(t))**.55) for q in np.linspace(0,2*pi,21)] for t in pts],paint)
 else:box(0,-L+.012,.883,1.436,.153,.049,trim)
 # 尾灯和牌照凹槽
 z=[.662,.76,.697,.698][i]
 pane=.746 if i==0 else .78
 box(0,-L-.008,z,pane*2,.042,.235 if i!=2 else .205,trim if i==0 or i==2 else paint)
 for s in (-1,1):
  box(s*.66,-L-.04,.326,.176,.019,.036,red)
  if i==2:
   box(s*.502,-L-.037,z,.49,.019,.146,red)
   box(s*.689,-L-.052,z-.031,.11,.016,.062,amber)
   for q in [-1,0,1]:box(s*.502,-L-.058,z+.036*q,.48,.009,.007,trim)
   box(s*.299,-L-.058,z-.03,.055,.009,.041,m('ede4dc'))
  else:
   if i==3:box(s*.483,-L-.047,z,.637,.053,.196,dark)
   for j in range([2,2,0,4][i]):
    x=s*([.617,.649,0,.714][i]-j*[.204,.226,0,.151][i])
    r=([.086,.109,0,.066][i])*(.794 if i==1 and j else 1)
    y=-L-(.079 if i==3 else .041)
    disk(x,y,z,r+.014,dark)
    disk(x,y-.004,z,r,amber if j==0 and i==3 else red)
    ring(x,y-.008,z,1,[(0,r*.65),(-.002,r*.92)],led if j or i!=3 else amber)
    lens(x,y-.014,z,r,led if j or i!=3 else amber)
    disk(x,y-.026,z,r*.315,m('81121b') if i!=3 or j!=3 else white)
   if i==1:disk(s*.588,-L-.068,.361,.052,red if s<0 else white)
 # 进气、前灯。FD 和 AE86 的翻灯采用升起姿态
 box(0,L+.066,.299,.867,.03,.174,dark)
 for j in range(5):box(0,L+.086,.237+j*.031,.817,.012,.009,m('4b5359'))
 for s in (-1,1):
  box(s*.588,L+.044,.332,.207,.012,.115,trim)
  if i in (0,2):
   h=float(fy(L-.265))+.026;x=.529*s
   box(x,L-.264,h+.051,.339,.18,.156,dark)
   box(x,L-.166,h+.051,.276,.02,.117,steel)
   if i==0:
    for k in [-1,1]:disk(x+k*.069,L-.148,h+.046,.048,white)
   else:box(x,L-.15,h+.051,.222,.012,.076,white)
   quad((x-.184,L-.144,h+.144),(x+.184,L-.144,h+.144),(x+.179,L-.541,h+.108),(x-.179,L-.541,h+.108),paint)
   box(s*.534,L+.031,.463,.306,.019,.048,white);box(s*.701,L+.031,.463,.084,.021,.05,amber)
  else:
   z=.617 if i==1 else .502
   box(s*.526,L+.014,z,.487,.034,.155,trim)
   for j in range(3):
    x=s*(.38+.145*j)
    disk(x,L+.039,z,.061,steel)
    disk(x,L+.043,z,.044,white if j!=2 else amber)
   if i==1:box(0,L+.014,z,.504,.027,.128,dark)
brass=m('d39642',12);leather=m('68341e');ivory=m('f1ead8')
def touring():
 # 外露底盘、车桥、黄铜水箱、独立头灯与备胎
 w,L,wb,H,R,hub,tw=models[4]
 box(0,-.02,.474,.85,3.11,.15,dark)
 for y in [-1.27,1.27]:
  tube([(-.78,y,R),(.78,y,R)],.043,trim)
  for s in [-1,1]:
   for a in [0,.035,.07]:tube([(s*.38,y-.41,.52+a),(s*.38,y,.439+a),(s*.38,y+.41,.52+a)],.014,steel)
   surface([[(s*x,y+.494*cos(t),.39+.54*sin(t)) for x in [.60,.73,.877]] for t in np.linspace(-.19,pi+.19,41)],paint)
   tube([(s*.877,y+.494*cos(t),.39+.54*sin(t)) for t in np.linspace(-.19,pi+.19,41)],.014,trim)
 box(0,-.444,.744,1.18,1.86,.46,paint)
 box(0,1.0,.817,.79,1.06,.58,paint)
 box(0,1.515,.835,.827,.11,.654,brass);box(0,1.58,.824,.704,.02,.548,dark)
 for j in range(18):box(-.315+.037*j,1.595,.823,.009,.017,.521,trim)
 tube([(0,1.51,1.115),(0,1.51,1.225)],.042,brass,16,True)
 for y in [-1.111,-.069]:
  box(0,y,.99,1.12,.21,.415,leather)
  for j in range(11):tube([(-.493+j*.098,y-.111,.917),(-.493+j*.098,y-.111,1.183)],.021,leather)
 box(0,-.48,H-.047,1.322,2.02,.102,rubber)
 box(0,-1.417,1.443,1.252,.068,.71,rubber)
 box(0,-1.456,1.528,.851,.012,.272,glass)
 for s in [-1,1]:
  box(s*.694,0,.385,.28,1.89,.075,dark)
  for y in [-1.384,-.436,.423]:tube([(s*.594,y,.825),(s*.626,y,1.82)],.024,trim)
  for y in [-1.16,-.19]:box(s*.6,y,.848,.03,.418,.287,paint)
  for y in np.arange(.748,1.395,.064):box(s*.4,y,.903,.016,.026,.264,trim)
  tube([(s*.363,1.32,.74),(s*.595,1.32,1.0)],.025,brass)
  ring(s*.595,1.32,1,1,[(-.11,.01),(-.054,.097),(.07,.111)],brass)
  disk(s*.595,1.396,1,.093,white)
  box(s*.549,-1.427,.799,.124,.104,.146,brass);disk(s*.549,-1.484,.8,.055,red)
  box(s*.589,-1.44,1.299,.04,.043,.71,trim)
 for z in [1.16,1.49,1.742]:box(0,.424,z,1.25,.036,.036,brass)
 box(0,.425,1.448,1.143,.012,.53,glass)
 ring(0,-1.567,.856,1,[(-.07,.294),(-.068,.361),(-.021,.395),(.05,.383),(.073,.295)],rubber)
 ring(0,-1.644,.856,1,[(0,.028),(0,.301)],leather)
 for s in [-1,1]:box(s*.156,-1.657,.856,.046,.016,.523,trim)
 box(0,-1.707,.365,1.18,.044,.078,steel)
 # 木质方向盘、辐条、驻车杆与两侧门边
 tube([(-.315,.409,.933),(-.315,.213,1.164)],.019,brass)
 def spoke(t):return (-.315+.177*cos(t),.213+.128*sin(t),1.164+.122*sin(t))
 tube([spoke(t) for t in np.linspace(0,pi*2,45)],.015,m('9e5725'))
 for t in np.arange(4)*pi/2:tube([(-.315,.213,1.164),spoke(t)],.009,brass)
 tube([(.048,.293,.954),(.048,.179,1.199)],.012,steel,10)
 tube([(.048,.179,1.183),(.048,.175,1.224)],.024,dark,14,True)
 for s in [-1,1]:
  tube([(s*.6,-1.34,.977),(s*.6,.416,.977)],.022,leather)
  for y in [.145,-.893]:box(.605*s,y,.908,.025,.103,.023,brass)
  tube([(s*.391,1.544,.525),(s*.386,1.544,1.135)],.02,brass)
 tube([(0,1.53,.677),(0,1.704,.677),(.095,1.704,.713),(.095,1.789,.713)],.016,steel)
def classic(i):
 if i==4:return touring()
 w,L,wb,H,R,hub,tw=models[i]
 # 每个截面由左右轮廓、肩部曲线和轮拱包络生成，车顶另行放样。
 top,width,roofpts,side,roundness=[
 ([.52,.656,.794,.836,.852,.832,.79,.652,.487],[.57,.81,.985,1,.95,1,.97,.79,.56],[-1.76,-.66,.22,1.15],.74,.138),
 ([.783,.858,.868,.86,.852,.846,.823,.8,.73],[.867,.976,.99,1,1,1,.99,.97,.846],[-1.44,-1.18,.43,.88],.885,.032),
 ([.707,.805,.89,.842,.809,.778,.774,.643,.533],[.789,.963,1,.955,.917,.952,.968,.843,.733],[-1.773,-.681,.08,.987],.698,.121),
 ([.781,.827,.873,.811,.756,.729,.697,.532,.397],[.938,.988,1,.97,.919,.952,.986,.903,.812],[-1.819,-.619,.012,1.29],.637,.061),
 ([.682,.779,.812,.763,.734,.715,.688,.559,.423],[.839,.96,.998,.97,.925,.956,.998,.86,.66],[-1.802,-.622,.156,1.382],.615,.084)
 ][i-5]
 yy=np.array([-1,-.92,-.65,-.34,0,.34,.65,.92,1])*L
 height=PchipInterpolator(yy,top);span=PchipInterpolator(yy,np.array(width)*w)
 lo,a,b,hi=roofpts
 roof=PchipInterpolator([lo,(lo+a)*.5,a,(a+b)*.5,b,(b+hi)*.5,hi],
  [height(lo)+.031,(height(lo)+H)*.5+(.162 if i==5 else .036),H-.022,H,H-.021,(H+height(hi))*.5+.039,height(hi)+.026])
 ys=np.unique(np.r_[np.linspace(-L,L,174),*[ax+(R+.031)*np.cos(np.linspace(0,pi,45)) for ax in [-wb/2,wb/2]]])
 def contour(y,s):
  t=float(height(y));W=float(span(y));d=abs(abs(y)-wb*.5)
  cut=R+sqrt(max(0,(R+.031)**2-d*d)) if d<=R+.031 else .139
  wing=max(.0,1-(d/(R+.304))**2)**2
  crest=t+roundness*wing
  # 曲面鼻锥。向两侧后掠，避免平切的车头。
  taper=max(0,(y-L+.41)/.41)**2*(.14 if i==5 else .029 if i==6 else .098)
  return [(s*x,y-taper*(x/W)**2,z) for x,z in [(W-.19,cut),(W-.035,cut),(W-.012,cut+.01),(W,max(crest-.225,cut+.037)),(W-.014,max(crest-.092,cut+.044)),(W-.064,crest-.014),(W-.113,crest+.012),(.706*W,t+.028),(.338*W,t+.04),(0,t+.046)]]
 def canopy(y,s):
  t=float(roof(y));u=float(height(y));v=float(span(y))*(.88 if i!=5 else .819)
  c=v*(1-.19*abs((y-(lo+hi)/2)/((hi-lo)/2))**2)*side/.82
  return [(s*x,y,z) for x,z in [(v,u-.032),(v-.008,u+.048),(c+.025,t-.057),(c,t-.026),(.81*c,t-.008),(.43*c,t+.011),(0,t+.014)]]
 for s in (-1,1):
  cols=np.tile(paint,(len(ys)-1,9,1));cols[:,0]=dark
  if i==8:cols[:,1:2]=trim
  surface([contour(y,s) for y in ys],cols)
  for end in [-L,L]:
   row=contour(end,s)
   for j in range(1,len(row)-1):
    x,y,z=row[j];x1,y1,z1=row[j+1];quad(row[j],row[j+1],(0,y1,z1),(0,y,z),paint)
  for ax in [-wb/2,wb/2]:
   arc=[];inner=[]
   for t in np.linspace(0,pi,42):
    y=ax+(R+.031)*cos(t);z=R+(R+.031)*sin(t)
    arc.append((s*(float(span(y))-.021),y,z));inner.append((s*(w-tw-.04),y,z))
   surface([inner,arc],dark);tube(arc,.018,trim if i in [6,7] else paint)
   if i==5:
    surface([[(s*(float(span(y))-.023-r*.153),y,z+.076*r) for x,y,z in arc] for r in [0,.34,.67,1]],paint)
  box(s*(w-.077),0,.157,.096,wb-2*R-.073,.078,steel if i<=6 else trim)
  cabin=np.linspace(lo,hi,128);col=[]
  for y in cabin[:-1]:
   frame=abs(y-(a+.214))<.024 or y<a-(.2 if i<=6 else .33) or y>b+.438
   metal=paint if y<a-.31 else trim
   cap=(ivory if i==6 else paint) if a<y<b else glass
   col.append([paint,metal if frame else glass,trim,cap,cap,cap])
  surface([canopy(y,s) for y in cabin],col)
  for index in [1,3]:tube([canopy(y,s)[index] for y in cabin],.012,steel if i<=6 else trim)
  for y in [lo+.035,a,b,hi-.035]:tube(canopy(y,s)[1:],.018,paint)
  for y in [a+.21,b+.431]:
   tube([(x+.004*s,y,z) for x,y,z in contour(y,s)[2:6]],.005,trim,6)
  box(s*(float(span(a+.352))-.01),a+.352,float(height(a+.352))-.11,.025,.133,.031,steel if i<7 else trim)
  tube([(s*(w-.125),.467,.839),(s*(w+.043),.499,.945)],.021,trim)
  mirror(i,s,w,.493,.944)
  for y in [a+.214,b+.414]:tube(canopy(y,s)[1:4],.016,trim if i>=7 else steel)
  if i not in [8,9]:
   for fraction in np.arange(.13,.92,.09):
    row=canopy(lo+(a-lo)*fraction,s)
    tube([(x,y,z+.004) for x,y,z in row[3:]],.0028,m('685953'),4)
 glazed_details(i,roof,lo,hi,a,b,w*.703)
 box(0,0,.224,w*1.64,2*L-.14,.149,dark)
 for s in [-1,1]:
  if i==6 and s>0:
   for j in [-1,1]:box(0,L*j,.315,1.396,.128,.096,steel)
  if i<8:
   x=s*w*(.684 if i==6 else .758)
   y=L*(.977 if i==6 else .921 if i==7 else .905)
   z=.655 if i==6 else .726 if i==7 else .649
   tube([(x,y-.372,z-.08),(x,y-.156,z-.022),(x,y,z)],[.152,.146,.124],paint,32,True)
   ring(x,y,z,1,[(0,.123),(.034,.112),(.054,.103)],steel)
   disk(x,y+.058,z,.097,white)
   if i==6:box(x,L-.041,.421,.104,.093,.048,amber)
   if i!=6:
    ring(x,y,z,1,[(.009,.126),(.018,.123)],trim)
    ring(x,y,z,1,[(.059,.089),(.059,.078)],m('e1d3b0',12))
  else:
   # 沿车鼻表面放样灯罩。透镜和装饰圈共用曲面坐标。
   def lamp(u,v,lift=.0):
    y=L-(.036 if i==8 else .071)-v-(.087 if i==9 else .036)*(u+.5)
    x=(.50 if i==8 else .453)+u*(.36 if i==8 else .341)+v*(.383 if i==9 else .281)
    row=contour(y,1)[5:][::-1]
    z=np.interp(x,[k[0] for k in row],[k[2] for k in row])
    offset=max(0,(y-L+.41)/.41)**2*.098*(x/float(span(y)))**2
    return (s*x,y-offset,z+.009+lift)
   depth=.221 if i==8 else .204
   corners=[(u,v) for u,v in [(-.51,.024),(-.48,0),(.427,0),(.51,.036),(.467,depth-.022),(.40,depth),(-.411,depth),(-.504,depth-.014),(-.51,.024)]]
   boundary=[(a+(c-a)*t,b+(d-b)*t) for (a,b),(c,d) in zip(corners,corners[1:]) for t in np.linspace(0,1,8,endpoint=False)]
   boundary.append(boundary[0])
   surface([[lamp(u*t,.5*depth+(v-.5*depth)*t) for u,v in boundary] for t in np.linspace(.001,1,10)],glass)
   tube([lamp(u,v,.003) for u,v in boundary],.008,trim,7)
   for d in [-1,1]:
    def optic(r,h):
     return [lamp(.23*d+r*.189*cos(t),depth*.494+.067*r*sin(t),h) for t in np.linspace(0,2*pi,25)]
    for (r,h),(q,k),mat in [((1,.004),(.846,.009),steel),((.846,.009),(.7,.013),trim),((.7,.013),(.331,.025),white),((.331,.025),(.001,.029),ivory)]:
     surface([optic(r,h),optic(q,k)],mat)
   # 弧形前唇以及树脂进气道边框
   for z in [.146,.205]:
    tube([(s*(.21+.67*f),L+.066-.326*f**3,z) for f in np.linspace(.0,1,26)],.022,trim)
   box(s*.592,L-.039,.305,.24,.153,.119,trim)
   def scoop(y,z):return (s*(float(span(y))+.006),y,z)
   for z,r in [(.22,.419),(.644,.071)]:
    quad(scoop(-.674,z),scoop(-.59,z+r),scoop(-.284,z+r*.6),scoop(-.087,z+r*.23),trim)
    tube([scoop(-.672,z),scoop(-.592,z+r),scoop(-.284,z+r*.6),scoop(-.087,z+r*.23)],.011,paint)
   for y in np.linspace(-.592,-.434,4):box(s*(float(span(y))+.008),y,.371,.014,.014,.203,dark)
  if i in [5,6]:
   x=s*(.55 if i==6 else .558);z=.59 if i==6 else .496;y=-L*(.99 if i==6 else .878)
   box(x,y,z,.16,.164,.246,steel)
   box(x,y-.09,z,.137,.034,.181,red)
   box(x,y-.111,z+.06,.129,.016,.043,amber)
   box(x,y-.111,z-.062,.118,.016,.021,led)
  if i==7:
   box(0,-L-.031,.574,1.514,.08,.137,red);box(s*.693,-L-.077,.58,.171,.02,.096,amber)
   box(0,-L-.073,.572,.83,.014,.083,trim)
   box(0,-L-.013,.299,1.533,.094,.097,trim)
  if i>=8:
   if s==1:box(0,-L-.021,.562,1.75 if i==8 else 1.51,.062,.37 if i==8 else .264,dark)
   for j in range(2):
    x=s*((.561 if i==8 else .463)+j*(.202 if i==8 else .177));y=-L-.078
    disk(x,y,.588,.096,steel);disk(x,y-.01,.588,.087,red)
    lens(x,y-.012,.588,.086,amber if j and i==8 else led)
   for j in range(5):box(s*(.263+j*.081),-L-.032,.171,.017,.194,.111,trim)
   if s==1:
    surface([[(q*w*(.937 if i==8 else .901),L+.077-.251*q**4+dy,z) for dy,z in [(-.141,.13),(0,.136),(0,.19),(-.147,.215),(-.141,.13)]] for q in np.linspace(-1,1,54)],trim,False)
  if i==8:box(s*.862,-1.936,.965,.076,.451,.461,paint)
  if i==9:
   for j in range(5):box(s*.601,-1.52+j*.061,.857,.262,.019,.034,trim)
  if i<8:
   x=s*.546
   ring(x,-L,.222,1,[(-.129,.042),(-.146,.055),(.011,.057)],steel);disk(x,-L-.13,.222,.04,dark)
 if i==5:
  for y in np.linspace(-1.87,-1.632,9):box(0,y,float(roof(max(y,lo)))+.012,.563,.013,.014,trim)
 if i==6:
  box(0,L+.023,.511,.728,.055,.25,dark)
  for j in range(9):box(0,L+.058,.403+j*.027,.703,.018,.013,steel)
  for x in [-.379,-.132,.132,.379]:disk(x,L+.106,.42,.093,white)
 if i==7:
  box(0,-1.815,.917,1.246,.522,.127,paint)
  box(0,-1.962,.979,1.494,.316,.101,trim)
  for j in range(7):box(0,-2.1+j*.034,1.029,.78,.015,.012,dark)
 if i==8:
  box(0,-1.972,1.199,1.806,.37,.068,paint)
  for j in range(9):
   y=-1.657+.117*j;box(0,y,float(roof(y))+.017,.849,.036,.024,trim)
  box(0,-L-.051,.838,1.837,.09,.061,paint)
 if i==9:
  box(0,-.33,1.168,.295,.438,.078,paint);box(0,-.103,1.168,.236,.025,.061,dark)
  box(0,-2.062,.788,1.529,.16,.049,paint)
 # 前后裙线、转向灯、散热器和排气各按车型布置
 def wrap(j,z,r,k):
  angles=np.linspace(-pi*.51,pi*.51,56)
  tube([(w*.94*sin(u),j*(L-.199+.278*cos(u)),z) for u in angles],r,k,12,True)
 if i==5:
  for end in [-1,1]:
   wrap(end,.308,.048,steel);wrap(end,.314,.015,dark)
   for s in [-1,1]:
    tube([(s*.436,end*(L+.015),.233),(s*.436,end*(L+.048),.436)],.028,steel,10,True)
    box(s*.493,end*(L-.09),.304,.049,.223,.038,trim)
  for s in [-1,1]:
   tube([(s*.608,L-.246,.739),(s*.608,L-.231,.79)],.042,steel,16,True)
   disk(s*.608,L-.176,.782,.034,amber)
   tube([(s*(float(span(y))+.002),y,float(height(y))-.147) for y in np.linspace(-.826,.826,44)],.012,steel)
   for z in [.398,.425,.452]:
    tube([(s*x,L+.004-.139*(x/.438)**2,z) for x in np.linspace(.214,.36,9)],.009,trim)
  tube([(0,y,float(height(y))+.049) for y in np.linspace(1.131,L,35)]+[(0,L+.009,.425)],.009,steel)
  tube([(0,L+.023,.416),(0,L+.036,.505)],.016,steel)
 if i==7:
  wrap(1,.388,.069,paint);wrap(1,.387,.043,dark);wrap(1,.167,.042,trim)
  box(0,L+.005,.271,.79,.079,.123,dark)
  for j in range(4):box(0,L+.046,.224+.027*j,.776,.012,.009,trim)
  for s in [-1,1]:
   box(s*.576,L+.002,.401,.259,.083,.096,trim)
   box(s*.572,L+.047,.4,.213,.014,.064,amber)
   box(s*.556,L+.011,.261,.198,.042,.069,steel)
   for t in np.linspace(.071,.289,7):box(s*.744,L-t,.392,.106,.016,.121,trim)
   tube([(s*(float(span(y))+.001),y,.321) for y in np.linspace(-.787,.787,35)],.017,dark)
   tube([(s*float(span(y))*.546,y,float(height(y))+.037) for y in np.linspace(1.034,L-.086,31)],.005,trim)
 if i>=8:
  w0=.426 if i==8 else .319
  quad((-w0,L+.021,.214),(w0,L+.021,.214),(w0*.82,L+.018,.356),(-w0*.82,L+.018,.356),dark)
  for j in range(4):box(0,L+.023,.232+j*.032,w0*(1.907-j*.111),.006,.007,trim)
  for s in (-1,1):
   box(s*.561,L+.009,.298,.213,.029,.127,trim)
   box(s*.608,L+.026,.342,.125,.012,.021,amber)
   tube([(s*float(span(y))*.486,y,float(height(y))+.039) for y in np.linspace(1.313,L-.184,31)],.005,trim)
   if i==8:
    surface([[(s*u,y,float(height(y))+.052) for u in [.094+.026*f,.155+.115*f]]
             for f in np.linspace(0,1,14) for y in [1.478+.276*f]],dark)
    tube([(s*(float(span(y))+.004),y,.505) for y in np.linspace(-.73,.755,16)],.008,trim)
   for j in range(7):box(s*.224,-L-.057,.476+j*.031,.445,.011,.008,trim)
  for x,z in ([(-.116,.239),(0,.239),(.116,.239)] if i==8 else [(a*.198,.236+b*.051) for a in (-1,1) for b in (-1,1)]):
   ring(x,-L,z,1,[(-.109,.042),(-.132,.056),(.008,.057)],steel,28)
   disk(x,-L-.127,z,.042,dark)
  box(0,-L-.074,.383,.558,.059,.103,trim)
  box(0,-L-.067,.637,.135,.015,.015,steel)
def finish_body(i):
 w,L,wb,H,R,hub,tw=models[i]
 # 牌照底座与牌照灯，保留尾部灯组的不同高度
 z=[.379,.379,.379,.379,.344,.434,.543,.407,.383,.376][i]
 y=-L-[.096,.096,.096,.096,.018,.104,.121,.101,.119,.121][i]
 steel2=m('8c9ba3',12)
 box(0,y+.029,z,.516,.062,.156,trim)
 box(0,y-.004,z,.498,.009,.135,brass if i==4 else steel2)
 box(0,y-.011,z,.485,.011,.121,dark)
 for s in [-1,1]:
  for dz in [-.049,.049]:disk(s*.226,y-.018,z+dz,.008,steel,1,10)
  box(s*.152,y-.015,z+.069,.073,.022,.016,ivory)
 if i==4:
  # 备胎花纹、双层顶棚的包边、油灯和车身铆钉
  for t in np.arange(42)*2*pi/42:
   tube([(.393*cos(t),-1.611,.856+.393*sin(t)),(.393*cos(t+.04),-1.54,.856+.393*sin(t+.04))],.009,grip,5)
  for s in [-1,1]:
   for j in range(15):disk(s*(.233+j*.024),-1.458,1.32,.009,brass,1,8)
   tube([(s*.669,-1.466,1.789),(s*.669,.526,1.789)],.012,leather)
   box(.626*s,.379,1.134,.099,.099,.145,brass)
   disk(.626*s,.433,1.134,.039,white)
  ring(-.371,-L,.21,1,[(-.116,.043),(-.121,.034),(.125,.041)],steel2)
  disk(-.371,-L-.116,.21,.03,dark)
  return
 for s in [-1,1]:
  # 弧形侧裙、轮眉外缘和分件线，车底加入有厚度的护板。
  extent=.5*wb-R-.057
  if i not in [5,6]:
   surface([[(s*(w+dx-.062-.028*(1-t*t)),t*extent,z) for dx,z in [(-.092,.093),(.026,.091),(.044,.117),(.037,.138),(.017,.144),(-.031,.15)]] for t in np.linspace(-1,1,23)],trim)
  if i<=3:
   for j in range(6):box(s*.585,L+.065,.268+j*.023,.171,.009,.008,steel2)
   box(s*.575,-L-.041,.263,.29,.016,.039,trim)
   box(s*.575,-L-.052,.265,.205,.013,.016,red)
   tube([(s*x,-L-.08+(.143*(x/w)**2),.175) for x in np.linspace(.12,w*.94,31)],.011,trim)
   box(s*(w-.134),-.003,.159,.041,2*extent,.041,dark)
 if i in (0,1,2,3,8,9):
  # 后扩散器底板与导流鳍、位于两侧的螺栓和散热网
  box(0,-L+.177,.139,1.31,.472,.038,dark)
  box(0,-L-.031,.112,1.28,.083,.031,trim)
  for x in np.linspace(-.427,.427,9):
   if i>3 and abs(x)<.248:continue
   surface([[(x+t,-L+a,z) for a,z in [(-.149,.084),(-.142,.134),(.001,.187),(.347,.124),(.34,.105),(-.149,.084)]] for t in [-.008,.008]],trim,False)
  for s in [-1,1]:
   for j in range(4):disk(s*(.355+.069*j),-L-.086,.13,.007,steel2,1,9)
 if i in (0,1,3):
  bar=[.673,.76,.697,.694][i]
  if i==0:
   box(0,-L-.03,bar,.568,.019,.09,dark)
   box(0,-L-.044,bar+.014,.52,.011,.017,red)
  if i==1:
   box(0,-L-.034,bar-.088,.631,.02,.042,dark)
   box(0,-L-.046,bar-.082,.489,.012,.021,red)
  ring(0,-L-.05,bar,1,[(0,.042),(-.002,.031)],steel,30)
  box(0,-L-.055,bar,.104,.011,.014,steel)
  for s in [-1,1]:
   for j in range(4):box(.415*s,-L-.036,.297+j*.022,.117,.028,.009,trim)
   if i in (0,1):
    for j in (-1,1):disk(.796*s,-L+.056,1.139+j*.031,.009,steel,1,9)
 if i==2:
  box(0,-L-.047,.694,.46,.037,.136,dark)
  for s in [-1,1]:
   box(.531*s,-L-.07,.713,.421,.009,.011,led)
   box(.681*s,-L-.057,.699,.091,.008,.056,amber)
   tube([(s*.619,-L-.041,.623),(s*.203,-L-.072,.622)],.007,steel2,5)
 if i in (5,6):
  for s in [-1,1]:
   box(s*.554,-L*(.99 if i==6 else .878)-.111,.53 if i==6 else .438,.12,.018,.017,led)
   tube([(s*.276,-L-.023,.531),(s*.261,-L-.041,.541)],.012,steel)
  if i==5:
   for s in [-1,1]:
    tube([(s*.289,-L,.442),(s*.32,-L+.112,.673),(s*.368,-L+.292,.77)],.008,steel)
  else:
   box(0,-L-.033,.692,.321,.019,.017,steel)
 if i==7:
  for s in [-1,1]:
   for j in range(6):box(s*.615,-L-.093,.533+.017*j,.31,.011,.005,m('551918'))
   box(s*.632,-L-.082,.422,.148,.031,.047,red)
   box(s*.715,-L-.068,.337,.072,.056,.211,trim)
  for x in np.linspace(-.328,.328,7):box(x,-L-.086,.577,.047,.011,.015,steel2)
 if i in (8,9):
  for x in np.arange(-.426,.43,.019):
   if i==9 and abs(x)>.36:continue
   box(x,-L-.067,.577,.005,.005,.204,m('323336'))
  box(0,-L-.076,.704,.344,.019,.027,red)
  for s in [-1,1]:
   box(s*.674,-L-.058,.377,.152,.017,.027,red)
   for j in range(3):
    box(s*.697,-L-.018,.245+.026*j,.189,.016,.012,dark)
   if i==8:
    for j in range(6):
     y=-1.924+j*.051
     box(s*.962,y,.602,.014,.025,.24,trim)
    tube([(s*.829,-2.155,1.18),(s*.829,-2.155,.869)],.013,trim)
   else:
    tube([(s*.684,-2.008,.681),(s*.669,-2.087,.78)],.032,paint)
    for q in range(3):box(.41*s,-L-.026,.319+q*.019,.23,.026,.011,trim)
  if i==9:
   for s in [-1,1]:
    x=s*.197
    ring(x,-L,.236,1,[(-.127,.112),(-.136,.11),(-.139,.105)],trim,28)
def wheels(i):
 w,L,wb,H,R,hub,tw=models[i];d=tw*.5
 # 轮胎肩部细槽、滚花、胎壁护圈和轮圈切削亮边
 for j in range(50):
  a=2*pi*j/50
  for s in [-1,1]:
   path=[]
   for t,angle,rad in [(.13,0,R+.001),(.46,.021,R+.001),(.69,.037,R+.0008),(.85,.057,R-.01)]:
    path.append((s*d*t,rad*cos(a+angle),rad*sin(a+angle)))
   tube(path,.0026,dark,4)
 for a in [.18,.76]:
  r=hub+(R-hub)*a
  ring(0,0,0,0,[(d-.002,r-.004),(d+.003,r),(d,r+.004)],grip,64)
 ring(0,0,0,0,[(d+.005,hub-.006),(d+.01,hub-.01),(d+.008,hub-.017)],brass if i==4 else steel,64)
 # 本地 +X 为外侧，制动钳固定，车轮绕 X 轴转动
 ring(0,0,0,0,[(-d,hub),(-d,R-.043),(-d+.013,R-.012),(-d+.032,R),(d-.032,R),(d-.012,R-.01),(d,R-.038),(d,hub)],rubber,64)
 for j in np.linspace(-.6,.6,4):
  ring(0,0,0,0,[(j*d-.004,R+.0006),(j*d+.004,R+.0006)],dark)
 ring(0,0,0,0,[(d,hub+.008),(d+.006,hub+.004),(d+.006,hub-.014),(d-.083,hub-.019)],steel,64)
 ring(0,0,0,0,[(d+.002,R-.043),(d+.002,R-.039)],grip)
 if i==4:
  for j in range(12):
   a=j*pi/6;tube([(0,0,0),(0,.303*sin(a),.303*cos(a))],.018,brass,8)
  disk(d+.01,0,0,.071,brass,0)
  return
 if i==5:
  disk(d,0,0,.164,ivory,0)
  ring(0,0,0,0,[(d,.105),(d+.031,.091),(d+.043,.008)],steel)
  return
 ring(0,0,0,0,[(d-.046,.041),(d-.046,hub*.799)],m('72777b',12))
 disk(d-.085,0,0,hub-.02,dark,0)
 for f in [.562,.656,.755]:ring(0,0,0,0,[(d-.045,hub*f),(d-.045,hub*f+.0018)],trim,56)
 for j in range(48):
  a=j*pi/24;r=hub*(.602 if j%2 else .716)
  disk(d-.044,r*sin(a),r*cos(a),.0055,dark,0,7)
 n=[10,6,8,5,12,8,8,5,5,5,16,24,5,8,5,12,6,5,6,12][i]
 for j in range(n):
  a=j*2*pi/n
  for branch in ([-1,1] if i in (0,11,15,19) else [0]):
   pts=[]
   for r,b,q,u in [(.031,.022,a,.012),(.089,.014 if i==0 else .026,a+branch*.054,.021),(hub-.009,.009 if i==0 else .017,a+branch*.121,.002)]:
    if i in (10,11):b=.004 if i==11 else .008
    elif i in (15,19):b*=.53
    pts.append([(d+u+xx,r*cos(q)-v*sin(q),r*sin(q)+v*cos(q)) for v,xx in [(-b,-.022),(-b,0),(b,0),(b,-.022),(-b,-.022)]])
   surface(pts,(m('d8a84c',14) if i in (16,18) else m('79633f' if i==2 else '575960' if i in (0,12,17) else 'acb1b8',12)),False)
 disk(d+.024,0,0,.051,trim,0)
 disk(d+.025,0,0,.023,steel,0)
 for j in range(5):
  disk(d+.026,.036*sin(j*1.2566),.036*cos(j*1.2566),.0068,steel,0,8)
if __name__=='__main__':
 from collection import build
 build()
