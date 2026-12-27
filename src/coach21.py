from open_fonts import face
from coachwork import *
from PIL import Image,ImageDraw,ImageFont
clear=m('a9d9f8',12);gun=m('192330',14);edge=m('58616c',12);honey=m('454a54',14)
def typeface(text,xyz,colour,size=18):
 im=Image.new("L",(502,54));font=face('arialbd.ttf',size)
 ImageDraw.Draw(im).text((1,1),text,255,font);im=im.crop(im.getbbox())
 w,h=im.size
 for j,r in enumerate(np.asarray(im)):
  b=np.where(np.diff(np.r_[0,(r>95).astype(int),0]))[0]
  for a,c in zip(b[::2],b[1::2]):quad(xyz(a/w,j/h),xyz(c/w,j/h),xyz(c/w,(j+1)/h),xyz(a/w,(j+1)/h),colour)
def mesh(x,y,z,rx,rz,step):
 for u in np.arange(-rx,rx,step):
  for v in np.arange(-rz,rz,step*.8):
   a=x+u;b=z+v
   quad((a,y,b),(a+.003,y,b),(a+.003+step/2,y,b+step*.4),(a+step/2,y,b+step*.4),honey)
   quad((a+step/2,y,b+step*.4),(a+.003+step/2,y,b+step*.4),(a+.003,y,b+step*.8),(a,y,b+step*.8),honey)
   quad((a,y,b),(a+.003,y,b),(a+.003-step/2,y,b+step*.4),(a-step/2,y,b+step*.4),honey)
   quad((a-step/2,y,b+step*.4),(a+.003-step/2,y,b+step*.4),(a+.003,y,b+step*.8),(a,y,b+step*.8),honey)
def rear(i):
 w,L,wb,H,R,hub,tw=models[i]
 if i!=4:
  for x in ([0] if i in (9,16) else [-w*.386,w*.386]):
   top=H-.155; y0=-.32 if i!=16 else -.224
   box(x,y0,top-.246,.386,.114,.344,trim)
   for s in [-1,1]:
    tube([(x+.166*s,y0+.126,top-.41),(x+.187*s,y0+.07,top-.243),(x+.126*s,y0,top-.086)],[.032,.047,.033],grip)
    box(x+s*.065,y0,top-.085,.012,.012,.128,steel)
   box(x,y0-.019,top-.035,.205,.123,.135,trim)
   box(x,y0-.082,top-.034,.136,.005,.012,led if i==16 else grip)
  x=0 if i in (9,16) else -w*.386
  ring(x,.328,H-.357,1,[(-.011,.136),(-.021,.156),(0,.166),(.02,.149),(0,.136)],dark,40)
  disk(x,.317,H-.357,.051,trim)
  for j in (0,1,2):
   tube([(x,.315,H-.357),(x+.146*cos(2.094*j+.5),.316,H-.357+.146*sin(2.094*j+.5))],.014,gun)
 # 各车型的车牌框、冲压边缘、牌照灯、铆钉
 offset=[.096,.096,.096,.096,.018,.104,.121,.101,.119,.121]
 z=([.379,.379,.379,.379,.344,.434,.543,.407,.383,.376][i] if i<10 else .365)
 y=-L-(offset[i] if i<10 else .105)-.016
 box(0,y+.012,z,.486,.019,.132,gun)
 for k in [-1,1]:
  box(0,y,z+k*.06,.486,.003,.006,edge)
  box(k*.241,y,z,.006,.004,.127,edge)
  for j in [-1,1]:disk(.233*k,y-.004,z+.049*j,.0042,steel,1,9)
  box(.153*k,y+.002,z+.081,.072,.036,.018,gun)
  box(.153*k,y-.015,z+.075,.055,.004,.009,white)
 if i in [0,1,2,3]:
  mesh(0,L+.091,.29,.387,.068,.033)
  # 半透式光学灯罩下分割出独立灯碗与棱圈
  for s in [-1,1]:
   if i!=2:
    for j in range([2,2,0,4][i]):
     x=s*([.617,.649,0,.714][i]-j*[.204,.226,0,.151][i])
     r=([.086,.109,0,.066][i])*(.794 if i==1 and j else 1)
     k=-L-(.079 if i==3 else .041);Z=[.662,.76,.697,.698][i]
     ring(x,k,Z,1,[(-.016,r*1.114),(-.024,r*1.058),(-.023,r*.981)],edge,68)
     for a in np.arange(24)*pi/12:
      disk(x+.807*r*cos(a),k-.029,Z+.807*r*sin(a),.0045,led if i!=3 or j else amber,1,8)
   if i==0:
    box(s*.556,-L-.047,.461,.233,.032,.012,dark)
   if i==3 or s<0:
    ring(.566*s,-L-.126,.188,1,[(.008,.079),(-.008,.081),(-.013,.078),(-.012,.072),(-.005,.069)],edge)
   # 翻灯盖的耳座、透镜和密封唇
   if i==0 or i==2:
    for j in (-1,1):
     x=s*.529+j*.069;h=[.693,.7,.772,.65][i]
     box(.68*s,L-.292,h,.012,.197,.057,trim)
   for k in (-1,1):
    x=s*(w-.094)
    tube([(x,-.78,.119),(x+s*.08,-.62,.116),(x+s*.094,.62,.116),(x,.86,.16)],.014,gun,8)
  typeface(['RX-7','GT-R','TRUENO','Supra'][i],lambda a,b:(.126*(a-.5),-L-.048,.682-b*.036 if i!=1 else .777-b*.042),steel)
 if i==16:
  # 耐力赛原型车的镂空双层扩散器、铆接板、雨灯、变速箱护板与中冷器。
  mesh(0,-L-.05,.51,.82,.063,.027)
  for s in [-1,1]:
   for j in range(2):
    x=s*(.696+.126*j)
    ring(x,-L-.072,.505,1,[(-.014,.059),(-.024,.057),(-.024,.054)],edge,44)
    for a in np.arange(16)*pi/8:disk(x+.044*cos(a),-L-.098,.505+.044*sin(a),.0037,led,1,7)
   for a in range(7):
    x=s*(.13+a*.118)
    disk(x,-L-.058,.586,.009,steel,1,10)
   for j in range(4):
    x=s*(.27+j*.179)
    surface([[(x+r,-L+t,z) for t,z in [(-.164,.077),(-.147,.149),(.182,.194),(.314,.095),(-.164,.077)]] for r in [-.007,.007]],gun,False)
   surface([[(s*x,-L+t,z) for t,z in [(-.167,.074),(-.16,.081),(.114,.156),(.404,.095)]] for x in [.071,.862]],gun)
   tube([(s*.25,-L-.05,.123),(s*.374,-L-.089,.305),(s*.581,-L-.062,.389)],.011,steel,9)
   box(s*.502,-L-.042,.338,.448,.051,.094,gun)
   for j in range(5):box(s*.496,-L-.076,.304+j*.016,.412,.007,.004,edge)
   for j in range(3):box(s*.606,-L+.021,.646+j*.021,.496,.056,.009,gun)
   # 翼面端板、拉杆与快拆阀
   tube([(s*.38,-L+.058,.613),(s*.558,-L+.23,1.018)],.009,steel)
   for r in [-.024,0,.024]:disk(s*.571,-L+.054,.899+r,.007,steel,0)
   box(s*.967,-L+.13,1.035,.021,.458,.198,m('0f553c'))
   for x in np.arange(.38,.92,.128):disk(s*x,L-.012,.164,.007,steel)
   # 低鼻进气与侧导流
   quad((s*.151,L-.41,.399),(s*.323,L-.81,.518),(s*.525,L-.866,.535),(s*.364,L-.421,.422),dark)
   box(s*.59,L-.018,.126,.729,.134,.022,gun)
   for t in [.31,.346,.382]:box(s*.955,.066,t,.092,.61,.009,gun)
   for y0 in [-1.74,1.73]:
    disk(s*.978,y0,.356,.014,steel,0,14)
  typeface('MAZDA',lambda u,v:((u-.5)*1.36,-L-.079,1.09-v*.072),m('fafafa',13),27)
  box(0,-L-.076,.984,1.92,.022,.032,gun)
  box(0,-L-.072,1.055,1.91,.006,.096,gun)
  for s in [-1,1]:
   typeface('787B',lambda u,v:(s*.983,-L+.14+s*(u-.5)*.339,1.074-v*.086),m('f6efdc',13))
   # 原型车外露拖钩和行车灯
   ring(s*.718,-L-.121,.208,1,[(0,.043),(-.008,.04),(-.008,.028),(.002,.028)],red)
  typeface('NANHU  /  55',lambda u,v:((u-.5)*.72,-L-.055,.571-v*.085),m('dededb',13))
  box(0,L-.029,.137,1.99,.108,.042,gun);box(0,L+.012,.266,.711,.025,.139,dark)
  mesh(0,L+.029,.25,.324,.053,.022)
  tube([(0,-.38,1.03),(.006,-.495,1.382)],[.008,.002],dark)
 if i in [8,9,13,14,17,19]:
  for s in (-1,1):
   for n in range(3):
    x=(.299+n*.132)*s
    surface([[(x+t,-L+u,z) for u,z in [(-.128,.096),(-.131,.146),(.278,.174),(.362,.105),(-.128,.096)]] for t in (-.006,.006)],gun,False)
 # 内轮罩与端板衔接，避免胎面与车壳间漏光。
 for s in [-1,1]:
  for t in [-1,1]:
   x=s*(w-tw*.8-.102)
   disk(x,t*wb/2,R,R*.93,gun,0,50)
def rim(i):
 w,L,wb,H,R,hub,tw=models[i];d=.5*tw
 if i not in [4,5]:
  ring(0,0,0,0,[(d+.003,.984*hub),(d+.018,.959*hub),(d+.019,.933*hub),(d+.016,.91*hub),(d-.006,.89*hub)],edge,80)
  for k in range(26):
   a=(k+.23)*2*pi/26
   disk(d+.022,.939*hub*sin(a),.939*hub*cos(a),.0033,steel,0,9)
  for k in range(6):
   a=2*pi*k/6
   ring(d+.021,.035*cos(a),.035*sin(a),0,[(0,.009),(.011,.008),(.012,.005),(.009,.005)],steel,6)
  if i==16:
   ring(0,0,0,0,[(d+.016,.033),(d+.039,.028),(d+.042,.025),(d+.042,.014)],m('dba854'),6)
   for k in range(5):
    a=2*pi*k/5
    for s in [-1,1]:
     tube([(d+.018,.054*cos(a),.054*sin(a)),(d+.011,.125*cos(a+s*.129),.125*sin(a+s*.129)),(d+.009,.201*cos(a+s*.252),.201*sin(a+s*.252))],[.009,.012,.006],m('cd8d2d'),8)
 for j in range(41):
  a=2*pi*j/41
  for s in [-1,1]:
   tube([(s*(d-.007),R*.952*cos(a),R*.952*sin(a)),(s*(d-.008),R*.931*cos(a+.029),R*.931*sin(a+.029))],.0017,grip,5)
 if i in (0,1,3,8,9,13,14,16,17,19):
  for a in [0,pi]:
   typeface('NANHU   GP',lambda u,v:(d+.009,(R-.04+.017*v)*cos(a+.87*(u-.5)),(R-.04+.017*v)*sin(a+.87*(u-.5))),m('d6d3bd') if i==16 else m('696c70'),15)
