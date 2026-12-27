from open_fonts import face as font_face
"""NH-04 重型穿梭货机。机体截面、带翼型的高单翼、尾翼、开合式鼻门和内舱。"""
from coachwork import *
from PIL import Image,ImageDraw,ImageFont
o=open('data/freighter.bin','wb')
pearl=m('dfedf0',70);steel=m('677d8c',70);alu=m('aabcc5',70);navy=m('102a4a',70);teal=m('029aab',70);red=m('ff6633',70)
glass=m('091c2e',71);rub=m('162131',70)
warn=m('ff912f',72);blue=m('65efff',72);sun=m('fff6cc',72)
inside=m('263549',73);rib=m('70879c',73);strut=m('536679',73);black=m('0b1727',73)
def sign(text,face,P,size=60):
 font=font_face('arialbd.ttf',size)
 im=Image.new('L',(1024,size*2));ImageDraw.Draw(im).text((2,2),text,255,font)
 im=im.crop(im.getbbox());w,h=im.size
 for j,line in enumerate(np.asarray(im)):
  k=np.where(np.diff(np.r_[0,(line>128).astype(int),0]))[0]
  for a,b in zip(k[::2],k[1::2]):
   quad(P(a/w,j/h),P(b/w,j/h),P(b/w,(j+1)/h),P(a/w,(j+1)/h),face)
def flush(label):print(label,dump(o),flush=True)
stations=np.array([[-43,8.4,3.86,6.82],[-36,9.1,3.64,7.68],[-29,9.41,3.38,7.98],[-19,9.51,3.31,8.08],[0,9.55,3.31,8.08],[16,9.52,3.31,8.16],[23,9.44,3.32,8.27],[28,9.32,3.36,8.31],[33,9.07,3.36,7.93],[36,8.89,3.37,7.44],[40,8.54,3.41,6.88],[43,8.1,3.47,6.57],[47,6.88,3.47,5.54],[50,4.52,3.23,3.97],[51.6,2.22,3.21,2.21],[52.2,.004,3.21,.004]])
form=PchipInterpolator(stations[:,0],stations[:,1:])
def fus(x,t,r=0):
 w,z,h=form(x);return (x,(w+r)*cos(t),z+(h+r)*sin(t))
def side(x,z,d,dr=.02):
 w,b,h=form(x);return (x,d*(w*sqrt(max(.001,1-((z-b)/h)**2))+dr),z)
def stripe(xs,ts,c,dr=.027):
 surface([[fus(x,t,dr) for t in ts] for x in xs],c)
def skin(a,b):
 xs=np.linspace(a,b,int((b-a)*2)+1)
 stripe(xs,np.linspace(0,2*pi,113),pearl,0)
 stripe(xs,np.linspace(pi+.30,2*pi-.30,53),navy,.015)
 for d in [-1,1]:
  def band(x,a):return (0 if d>0 else pi)+d*(a+max(0,(-x-17)*.017)**1.6)
  for lo,hi,c in [(-.306,-.082,navy),(-.084,-.054,teal),(-.049,-.013,red)]:
   surface([[fus(x,band(x,t),.033) for t in np.linspace(lo,hi,5)] for x in xs],c)
 for x in np.arange(a+1,b,3.39):stripe([x,x+.018],np.linspace(0,2*pi,99),alu,.011)
skin(-43,39)
# 尾舱外框向上收拢到垂直安定面。
surface([[(-43-q*13,8.38*(1-q*.94)*cos(t),10.13+1.06*q+1.53*(1-q*.86)*sin(t)) for t in np.linspace(0,2*pi,53)] for q in np.linspace(0,1,17)],pearl)
for d in (-1,1):
 def sidepanel(ax,bx,h,k,col):
  surface([[side(x,z,d,.067) for z in [h,k]] for x in np.linspace(ax,bx,7)],col)
 sign('NANHU   CARGO',navy,lambda u,v:side((.5-u)*d*25+16,7.33-2.36*v,d,.066),36)
 sign('B-1904',navy,lambda u,v:side((.5-u)*d*6.33-26,6.08-1.26*v,d,.077),27)
 for x in list(range(-31,2,3))+[31,33]:
  sidepanel(x,x+.67,6.64,7.38,steel);sidepanel(x+.056,x+.61,6.7,7.32,glass)
 for x in [-33,-10,1,29]:
  for z in [3.83,7.96]:sidepanel(x-1,x+1,z,z+.064,steel)
  for a in (x-1,x+.95):surface([[side(q,z,d,.06) for q in [a,a+.058]] for z in np.linspace(3.84,7.96,10)],steel)
  sidepanel(x-.21,x+.21,6.4,7.09,glass)
 # 方向舵，识别条带和垂尾图腾
 def tail(t,j):
  return (-22-19*t-(27-18*t)*j,d*(.165+.69*(1-t*.65)*sin(pi*j)),10+19.3*t)
 surface([[tail(t,j) for j in np.linspace(0,1,25)] for t in np.linspace(0,1,23)],navy)
 for edge in [0,1]:surface([[tail(t,edge), (tail(t,edge)[0],0,tail(t,edge)[2])] for t in np.linspace(0,1,25)],navy)
 for a,b,c in [(.18,.39,teal),(.4,.48,red),(.88,.94,pearl)]:
  surface([[(x,y+d*.035,z) for x,y,z in [tail(t,j) for j in np.linspace(.005,.999,33)]] for t in np.linspace(a,b,5)],c)
 for k in range(3):
  x=-38-k*1.83
  quad((x,d*.819,20.6),(x-1.31,d*.819,20.6),(x-4.9,d*.702,25.95),(x-3.6,d*.702,25.95),sun if k==0 else pearl)
 # 翼展 112 米，襟翼与缝翼沿翼型曲线分段。
 for small in [False,True]:
  def wing(u,t,sgn=1):
   span=22 if small else 56
   lead=-38-12*u if small else 16-34*u
   chord=12-7*u if small else 28-22*u
   h=27.54+u*.65 if small else 10.35-4.2*u+3.54*u**4
   thick=chord*.54*(.2969*sqrt(t)-.126*t-.3516*t*t+.2843*t**3-.1036*t**4)
   return lead-chord*t,d*(span*u),h+chord*.017*sin(t*pi)+sgn*thick
  for s in (-1,1):
   for a,b,c in [(0,.046,alu),(.046,.11,steel),(.11,.13,alu),(.13,.71,pearl),(.71,.719,steel),(.719,.958,alu),(.958,1,steel)]:
    surface([[wing(q,t,s) for t in np.linspace(a,b,11)] for q in np.linspace(.005,1,43)],c)
   for u in np.arange(.2,1,.087):
    surface([[wing(a,t,s*1.01) for t in np.linspace(.11,.989,19)] for a in (u,u+.0008)],steel)
  if not small:
   for j in range(4):
    u=.246+.16*j
    x,y,z=wing(u,.68,-1)
    ring(x,y,z-.26,0,[(-5,.02),(-3,.39),(0,.61),(3,.4),(4,.01)],alu)
   a,b=wing(1,0),wing(1,1)
   quad(a,b,(-25,d*56.9,11),(-22,d*56.9,11),teal)
   tube([a,(-22,d*56.9,11)],.15,warn if d==1 else blue)
   # 悬挂涡扇，带进气唇、整流罩、旁通和排气锥。
 for j in range(2):
  x=8.14-10.12*j;y=d*(19.3+14.2*j);z=2.92-.95*j
  def engine(p,c):ring(x,y,z,0,p,c,72)
  box(x-1,y,z+4.2,7.7,1.17,3.93,steel)
  engine([(-5.8,2.19),(-4.8,2.83),(-2.6,3.17),(1.7,3.38),(4.05,3.33),(4.42,3.14)],navy)
  engine([(3.74,3.36),(4.19,3.32),(4.55,3.12),(4.56,2.98),(4.45,2.84)],alu)
  engine([(4.45,2.84),(3.23,2.7),(2.6,.001)],rub)
  engine([(-4.24,2.72),(-4.53,2.84)],red)
  engine([(-5.8,2.19),(-5.84,1.92),(-3.4,1.97)],steel)
  engine([(-4.43,1.81),(-6.6,1.55),(-7.8,1.3),(-7.8,1.03),(-6.8,.99),(-6.8,.01)],rub)
  engine([(-6.8,.74),(-8.59,.012)],alu)
  for t in range(15):
   a=t*2*pi/15
   def blade(u,b):return x+3.48,y+u*cos(b),z+u*sin(b)
   quad(blade(.45,a),blade(2.71,a+.52),blade(2.71,a+.74),blade(.45,a+.36),steel)
  engine([(3.1,.72),(3.68,.58),(4.1,.009)],alu)
  for u in [-2.36,1.68]:engine([(u,3.21 if u<0 else 3.4),(u+.045,3.21 if u<0 else 3.4)],steel)
# 翼梢灯、流线型翼根整流罩
for d in [-1,1]:
 ring(-3,8*d,9.71,0,[(-19,.02),(-11,1.27),(4,1.95),(13,1.6),(20,.06)],pearl)
 for k in range(2):ring(15,11*d+k*d,9.2,0,[(0,.19),(.72,.09)],sun)
# 飞行甲板和挡风玻璃
for j,(a,b) in enumerate([(0,.74),(.74,.96),(.96,1.62),(1.62,3.14),(3.14,4.68),(4.68,5.31),(5.31,5.45),(5.45,6.28)]):
 def blister(x,t):return x,max(.2,5.68-.062*(x-27)**2)*cos(t),10.34+2.74*sin(t)-.036*(x-30)**2
 if a>=3.14:continue
 xs=np.linspace(22,38,36);surface([[blister(x,t) for t in np.linspace(a,b,9)] for x in xs],pearl)
for d in [-1,1]:
 for a,b in [(0,1.52),(1.68,3.23),(3.36,4.43),(4.56,5.42)]:
  def pane(u,h):return 37.92-u*u*.169-h*1.76,d*u,9.08+1.95*h+.13*u
  quad(pane(a,0),pane(b,0),pane(b,1),pane(a,1),glass)
  tube([pane(a,0),pane(b,0)],.059,steel)
# 内舱地板与货物锁轨
box(0,0,-.33,97.6,15.46,.627,inside)
for d in [-1,1]:
 for u in [1.63,4.25,6.16]:
  box(0,d*u,.003,97,.39,.022,black)
  for j in range(-96,96):box(j*.5,d*u,.022,.267,.26,.026,alu)
 for x in range(-48,49,2):
  box(x,d*3.45,.004,.035,6.9,.01,steel)
  box(x,d*6.8,.018,1.74,.17,.019,warn)
  for y in [.43,2.94,5.56]:box(x+.28,d*y,.021,.14,.22,.016,rub)
 box(0,d*7.41,.34,97,.59,.68,black);box(0,d*7.16,.72,97,.11,.056,warn)
 for j in range(-10,10):
  x=j*4+.5
  wall=[(7.94,.4),(7.99,4.56),(7.12,6.83),(4.88,8.66),(0,8.86)]
  def hoop(x,shift):return [(x,d*(a+shift),b+shift) for a,b in wall]
  surface([hoop(x,.16),hoop(x+4,.16)],inside,False)
  surface([hoop(x,-.11),hoop(x+.31,-.11)],rib,False)
  surface([hoop(x,-.11),hoop(x,.16)],strut,False)
  surface([hoop(x+.31,-.11),hoop(x+.31,.16)],black,False)
  box(x+2,d*7.837,3.05,3.42,.16,3.72,strut)
  box(x+2,d*7.73,3.05,3.12,.098,3.38,black)
  for e in [-1,1]:
   tube([(x+.47,d*7.59,3.04+1.67*e),(x+3.58,d*7.59,3.04-1.67*e)],.063,rib)
  for z in [1,5,5.26]:tube([(x,d*7.5,z),(x+4,d*7.5,z)],.102,red if z==5 else steel)
  box(x+2,d*7.42,1.09,3.39,.12,.13,blue)
  box(x+2,d*5.64,7.76,2.86,.34,.16,sun)
  box(x+2,d*2,8.48,3.72,.22,.16,blue)
  box(x+.153,d*7.46,3.51,.27,.24,1.26,warn)
for d in [-1,1]:
 for u in [0,1,2]:
  x=u*.41-43
  tube([(x,d*7.43,.51),(x,d*7.43,5.8),(x,d*6.34,7.54),(x,d*4.4,8.76),(x,0,8.81)],.14,blue if u==1 else navy)
 for i in range(13):
  box(-43.05,d*7.84,.42+i*.461,.21,.52,.44,black if i%2 else warn)
flush('airframe')
skin(39,52.2)
box(39.21,0,3.86,.39,15.87,9.43,inside)
for d in [-1,1]:
 for j in range(4):
  y=d*(.94+j*1.87)
  box(38.9,y,3.82,.24,1.75,8.34,strut)
  for v in range(4):box(38.72,y,.83+2*v,.18,1.55,1.7,inside)
 box(38.5,d*7.53,4.13,.17,.15,7.8,warn)
 for k in range(3):
  for s in [-1,1]:tube([(38.35,d*(2.03+k*1.65),3.76),(38.35,d*(3.26+k*1.65),3.76+s*1.78)],.17,blue)
sign('NH   04',sun,lambda u,v:(38.3,3.04-u*6.08,7.54-1.29*v),27)
flush('visor')
for d in [-1,1]:
 for x in [-19,-14,22]:
  y=d*6.23
  box(x,y,-4.5,.66,.66,5.31,steel)
  for j in [-1,1]:
   for k in [-1,1]:
    ring(x+j*1.27,y+k*.64,-7.2,1,[(-.5,.01),(-.51,.9),(-.44,1.13),(-.21,1.22),(.2,1.22),(.46,1.12),(.52,.84),(.51,.01)],rub,32)
    disk(x+j*1.27,y+k*.64+d*.54,-7.2,.59,steel)
flush('gear')
o.close()
