"""第十一版车库。坐标单位米。车身为独立纵截面与横截面放样，车灯和轮圈独立分件。"""
from coachwork import *
models.extend([
 (.895,2.260,2.400,1.303,.337,.194,.205),(.829,2.228,2.438,1.220,.337,.191,.195),
 (.914,2.332,2.743,1.303,.336,.202,.235),(.880,2.180,2.500,1.050,.327,.196,.246),
 (.999,2.070,2.450,1.070,.334,.200,.313),(.902,2.082,2.224,1.344,.315,.195,.233),
 (.997,2.391,2.662,1.003,.332,.226,.305),(.905,2.215,2.530,1.170,.312,.209,.236),
 (.885,2.182,2.520,1.390,.317,.213,.237),(1.000,2.231,2.710,1.160,.351,.255,.286)])
# 从车尾到车头的腰线、宽度比例、车窗四个纵向控制点、座舱宽度、轮眉隆起高度。
sections=[
 ([.59,.72,.86,.81,.754,.795,.813,.768,.674],[.62,.84,.98,.963,.923,.977,1,.852,.723],(-1.535,-1.04,-.18,.374),.77,.119),
 ([.58,.711,.769,.775,.713,.706,.72,.61,.516],[.536,.79,1,.947,.884,.968,1,.882,.694],(-1.95,-.964,-.261,.339),.715,.157),
 ([.79,.889,.906,.853,.833,.839,.854,.828,.77],[.869,.973,1,.976,.94,.987,.994,.97,.90],(-2.02,-.847,.013,.751),.809,.052),
 ([.68,.761,.8,.778,.718,.693,.694,.523,.408],[.855,.972,1,.958,.923,.946,1,.898,.723],(-1.77,-.536,.33,1.06),.721,.102),
 ([.743,.809,.862,.811,.76,.716,.64,.476,.326],[.899,.986,1,.946,.857,.887,.961,.896,.727],(-1.721,-.603,.227,1.516),.642,.127),
 ([.822,.914,.916,.869,.887,.903,.863,.821,.758],[.906,.985,1,.983,.948,.99,1,.981,.846],(-1.848,-.785,.326,.866),.822,.049),
 ([.579,.622,.657,.634,.579,.536,.473,.332,.259],[.975,.992,1,.989,.964,.973,1,.989,.875],(-2.04,-.53,.175,1.298),.525,.265),
 ([.718,.774,.826,.786,.735,.681,.656,.515,.425],[.889,.983,1,.956,.938,.949,.983,.94,.802],(-1.681,-.643,.234,1.299),.72,.106),
 ([.833,.907,.928,.93,.912,.903,.872,.821,.763],[.872,.973,1,.989,.958,.992,1,.959,.855],(-1.69,-.927,.353,.942),.829,.046),
 ([.695,.813,.852,.814,.745,.698,.685,.636,.565],[.831,.959,1,.908,.836,.918,1,.931,.812],(-1.847,-.541,.137,1.213),.686,.133)]
chrome=m('dbe1e7',12); graphite=m('303844'); alloy=m('939da6',12);carbon=m('161a20');gold=m('cb9041')
titanium=m('717e8a');ruby=m('920818',17);warm=m('ffe7b0',13);emerald=m('03714f');frost=m('eaeae8')
def oval(x,y,z,rx,rz,depth,k,sign=1,power=1,n=52):
 # 超椭圆截面，倒角法线和端面分离。
 q=np.linspace(0,2*pi,n+1)
 c=np.cos(q);s=np.sin(q)
 a=np.array([rx*np.sign(c)*abs(c)**power,q*0,rz*np.sign(s)*abs(s)**power]).T
 b=np.array([x,y,z]);v=np.array([0,sign*depth,0])
 surface([b+a*.89,b+a+v*.28,b+a*.99+v*.77,b+a*.91+v],k)
 surface([b+a*.91+v,b+a*.0001+v],k,False)
def beam(x,y,z,r,hue=white):
 # 镀铬灯圈、反射碗、透镜、环形日行灯、压纹。
 ring(x,y,z,1,[(0,r*1.1),(.022,r*1.084),(.032,r),(.031,r*.941),(.013,r*.878)],chrome)
 disk(x,y+.017,z,.936*r,graphite);disk(x,y+.02,z,.76*r,alloy)
 ring(x,y,z,1,[(.022,r*.755),(.026,r*.844)],hue)
 oval(x,y+.022,z,r*.523,r*.523,.023,hue,n=32)
 for a in np.arange(12)*pi/6:
  tube([(x+cos(a)*r*t,y+.024,z+sin(a)*r*t) for t in [.572,.713]],.0017,steel,4)
def grille(x,y,z,rx,rz,sign=1,p=.43,metal=trim):
 oval(x,y,z,rx,rz,.022,metal,sign,p)
 oval(x,y+.019*sign,z,rx-.011,rz-.009,.013,dark,sign,p)
 for f in np.arange(-.72,.79,.024/rz):
  h=(rx-.022)*(1-abs(f)**(2/p))**(.5*p)
  box(x,y+.035*sign,z+f*(rz-.009),2*h,.007,.005,graphite)
def wing(w,y,z,base,chord=.25,colour=paint,end=True):
 for s in (-1,1):
  x=s*w*(.58 if end else .946)
  rows=[[(x+t,y+u,z+v) for u,v in [(-.065,base-z),(-.08,-.014),(.066,-.012),(.133,base-z),(-.065,base-z)]] for t in [-.027,.027]]
  surface(rows,carbon if end else colour,False)
  for row in rows:quad(*row[:4],carbon if end else colour)
  if end:
   box(s*w,y,z,.023,chord+.052,.153,colour)
   for dy in (-.071,.071):disk(s*(w+.013),y+dy,z,.007,steel,0,8)
 surface([[(x,y+chord*t+.038*x*x,z+r+.04*x*x) for t,r in [(-.55,.042),(-.524,.017),(-.03,-.022),(.38,-.026),(.51,-.008),(.461,.012),(-.15,.018),(-.55,.042)]] for x in np.linspace(-w,w,56)],colour)
def shell(i):
 w,L,wb,H,R,hub,tw=models[i]
 high,span,(lo,a,b,hi),scale,flare=sections[i-10]
 knots=np.array([-1,-.912,-.616,-.288,0,.315,.61,.91,1])*L
 height=PchipInterpolator(knots,high);width=PchipInterpolator(knots,w*np.array(span))
 ht=lambda q:float(height(q))
 wd=lambda q:float(width(q))
 old=i<=13; angular=i in (12,14,15,18);prototype=i==16
 seam=chrome if i in (10,11,12) else carbon
 def cross(y,s):
  W=wd(y);u=ht(y);dy=abs(abs(y)-wb/2);r=R+.034
  cut=R+sqrt(max(0,r*r-dy*dy)) if dy<=r else (.081 if prototype else .121)
  crest=max(cut+.065,u+flare*max(0,1-(dy/(R+.286))**2)**2)
  taper=(.047 if angular else .117)*max(0,(abs(y)-L+.435)/.435)**2
  rows=[(W-.173,cut+.014),(W-.047,cut),(W-.023,cut+.008),(W-.017,cut+.031),
   (W,cut+.39*(crest-cut)),(W,cut+.69*(crest-cut)),(W-.007,crest-.052),(W-.026,crest-.018),
   (W-.069,crest+.005),(W*.841,crest+.014),(W*.724,crest*.566+u*.434+.02),(W*.594,u+.024),(W*.322,u+.041),(0,u+.048)]
  return [(s*x,y-(1 if y>0 else -1)*taper*(x/W)**2,z) for x,z in rows]
 roof=PchipInterpolator([lo,.53*lo+.47*a,a,(a+b)*.5,b,.48*b+.52*hi,hi],
  [ht(lo)+.035,.49*(ht(lo)+H)+(.067 if not angular else .041),H-.019,H,H-.024,.5*(H+ht(hi))+.046,ht(hi)+.041])
 def cabin(y,s):
  h=float(roof(y));t=ht(y);base=wd(y)*(.65 if prototype else .857)
  top=w*scale*(1-(.206 if not angular else .118)*((y-(lo+hi)*.5)*2/(hi-lo))**2)
  v=min(top,base-.023)
  return [(s*x,y,z) for x,z in [(base,t-.033),(base-.006,t+.054),(.47*base+.53*v,(t+h)*.505+.019),(v+.018,h-.065),(v,h-.032),(v-.058,h-.012),(v*.68,h+.007),(v*.34,h+.015),(0,h+.017)]]
 ys=np.unique(np.r_[np.linspace(-L,L,246),*[ax+(R+.034)*np.cos(np.linspace(0,pi,47)) for ax in [-wb/2,wb/2]]])
 for s in [-1,1]:
  rows=[cross(y,s) for y in ys]
  cols=np.tile(paint,(len(ys)-1,13,1));cols[:,0]=dark
  if i in (14,15,16,17):cols[:,1:3]=carbon
  if i==19:cols[:,10:]=graphite
  if i==16:
   for j,y in enumerate(ys[:-1]):
    for v in range(1,13):
     f=abs(rows[j][v][0])/w
     if abs(y+.08)<.69 and v<9:cols[j,v]=paint
     if abs(abs(y+.08)-.69)<.016 and v<9:cols[j,v]=frost
  surface(rows,cols)
  for end,row in [(-1,rows[0]),(1,rows[-1])]:
   # 将弧面延伸到前后围，避免截面扇形互相穿插。
   # 翼子板在前后围倒圆，沿轮廓向下包裹到下扰流板。避免角落拉成长三角。
   border=row[4:]
   def cap(x,y,z):
    t=abs(x)/wd(end*L)
    depth=abs(y)
    edge=(L-.074*t**4)
    return [(x,y,z),(x*.997,end*(.9*depth+.1*edge),z-.022),
            (x*.987,end*(.24*depth+.76*edge),.188+(z-.188)*.694),
            (x*.976,end*edge,.195+(z-.195)*.44),
            (x*.953,end*(edge-.023),.153),
            (x*.903,end*(edge-.068),.114)]
   surface([cap(*p) for p in border],paint)
   surface([row[:5],cap(*border[0])[-2::-1]],paint)
  for ax in [-wb/2,wb/2]:
   arc=[];inner=[]
   for t in np.linspace(0,pi,56):
    y=ax+(R+.034)*cos(t);z=R+(R+.034)*sin(t)
    arc.append((s*(wd(y)-.015),y,z));inner.append((s*(w-tw-.057),y,z))
   surface([inner,arc],dark)
   tube(arc,.022 if angular else .013,paint if i not in (15,16) else trim,10)
   for t in [-1,1]:
    y=ax+t*(R+.034);tube([(s*(wd(y)-.015),y,h) for h in [.137,R]],.013,paint)
   if i in (12,14,15,18):
    surface([[(x+s*.018*sin(pi*t),y,z+.083*t) for x,y,z in arc] for t in [0,.28,.63,1]],paint)
  side=np.linspace(lo,hi,158)
  col=[]
  for y in side[:-1]:
   pillar=y<a-.32 or abs(y-a-.142)<.029 or y>b+(hi-b)*.715
   pillarShade=paint if y<a-.31 else seam
   cap=glass if not a<y<b else (carbon if i==17 else graphite if i==19 else paint)
   col.append([paint]+[pillarShade if pillar else glass]*3+[seam]+[cap]*3)
  surface([cabin(y,s) for y in side],col)
  for n in (1,4):
   tube([cabin(y,s)[n] for y in side],.012,seam,8)
  for y in [a,b,lo+.027,hi-.039]:
   tube(cabin(y,s)[4:],.013,seam,8)
  for y in [a+.148,b+(hi-b)*.689]:
   tube(cabin(y,s)[1:5],.019,seam,8)
  # 车门缝线沿真实截面，门把手和底边包条。
  stop=min(.5*wb-R-.085,b+.573)
  start=max(-.5*wb+R+.084,a+.065)
  for y in [start,stop]:
   tube([(x+s*.003,y,z) for x,y,z in cross(y,s)[3:9]],.0045,trim,5)
  if not prototype:
   box(s*wd(start+.138),start+.138,ht(start+.138)-.117,.025,.168,.034,seam)
  x0=wb/2-R-.048
  surface([[(s*(wd(y)+dx),y,z) for dx,z in [(-.093,.109),(.014,.107),(.02,.135),(-.018,.182),(-.097,.194)]] for y in np.linspace(-x0,x0,38)],seam if old else carbon)
  my=b+.345;mh=ht(my)+.104
  tube([(s*(wd(my)*.83),my+.013,mh-.084),(s*(w+.045),my,mh)],.018,seam)
  mirror(i,s,w,my,mh)
  if i in (10,11,12,15,18):
   for ratio in np.arange(.1,.9,.081):
    tube([(x,y,z+.004) for x,y,z in cabin(lo+(a-lo)*ratio,s)[5:]],.0019,m('655648'),4)
  for y in [lo+.075,hi-.071]:
   tube(cabin(y,s)[4:],.006,rubber,6)
  # 引擎盖接缝沿车身曲面延伸至车鼻。
  for n in [10 if not prototype else 11]:
   tube([(x,y,z+.002) for x,y,z in [cross(y,s)[n] for y in np.linspace(hi+.018,L-.069,52)]],.0041,trim,5)
 glazed_details(i,roof,lo,hi,a,b,w*scale)
 box(0,0,.161,w*1.53,2*L-.109,.094,dark)
 fascia(i,ht,wd,roof)

def fascia(i,ht,wd,roof):
 w,L,wb,H,R,hub,tw=models[i];Y=-L;front=L+.007
 # 不同年代的前后杠与牌照架
 for s in (-1,1):
  W=wd(L*s)
  if i in (10,11,12):
   for side in [-1,1]:
    tube([(side*(W+.067)*sin(q),s*(L-.115+.19*cos(q)),.329+.045*sin(q)**2) for q in np.linspace(.0 if i!=11 or s<0 else .615,pi/2,40)],.034,chrome,14,True)
    tube([(side*.388,s*(L+.046),z) for z in [.231,.33,.428]],.023,chrome,12,True)
  else:
   surface([[(W*t*(1+dx),s*(L+.027-.136*t*t+dy),z) for dx,dy,z in [(0,0,.116),(.034,.043,.132),(.042,.042,.158),(.022,.006,.207),(-.051,-.029,.211)]] for t in np.linspace(-1.05,1.05,54)],carbon)
 box(0,Y-.052,.365,.523,.106,.157,trim)
 box(0,Y-.109,.365,.498,.016,.122,steel)
 for s in (-1,1):
  for z in (.312,.419):disk(s*.231,Y-.119,z,.006,alloy,1,12)
  box(s*.171,Y-.117,.44,.076,.018,.01,ivory)
  if i!=19 and (s<0 or i not in (15,16,18)):
   for x in ([.51] if i==16 else [.54,.43] if i in (13,14) else [.11] if i==11 else [.54]):
    r=.079 if i==16 else .054
    ring(s*x,Y,.244 if i==16 else .206,1,[(.076,r),(-.117,r+.006),(-.145,r),(-.145,r-.009),(-.109,r-.01)],chrome,36)
    disk(s*x,Y-.109,.244 if i==16 else .206,r-.009,dark)
  if i>=13 and i!=15:
   for j in range(3):
    x=s*(.17+j*.081)
    surface([[(x+v,Y+dy,z) for dy,z in [(-.112,.09),(-.108,.168),(.415,.19),(.41,.115),(-.112,.09)]] for v in [-.008,.008]],carbon,False)
 # 各车独立光组、前围和发动机盖
 if i==10:
  grille(0,front,.539,.517,.149,1,.73,chrome)
  box(0,L+.055,.537,1.009,.014,.023,chrome)
  ring(0,L+.072,.538,1,[(0,.097),(.012,.096),(.011,.087)],chrome)
  for q in [pi*.5,pi*7/6,pi*11/6]:tube([(0,L+.082,.538),(.09*cos(q),L+.082,.538+.09*sin(q))],[.017,.004],chrome)
  for s in [-1,1]:
   oval(s*.631,L-.08,.686,.14,.146,.122,paint)
   beam(s*.631,L+.038,.686,.111)
   beam(s*.575,L+.017,.449,.042,warm)
   for ax in [-wb/2,wb/2]:
    tube([(s*wd(y),y,ht(y)+.096-.091*((y-ax)/.56)**2) for y in np.linspace(ax-.57,ax+.51,25)],.022,paint)
   box(s*wd(.577),.577,.52,.023,.433,.238,dark)
   for z in [.468,.562]:box(s*(wd(.577)+.021),.577,z,.018,.439,.014,chrome)
   for y in [.442,.711]:box(s*(wd(.577)+.025),y,.519,.022,.021,.252,chrome)
   tube([(s*.345,y,ht(y)+.048) for y in np.linspace(.477,1.893,32)],.014,paint)
   oval(s*.422,Y-.006,.523,.124,.048,.031,chrome,-1)
   oval(s*.422,Y-.034,.523,.116,.04,.017,ruby,-1)
   tube([(s*.295,y,float(roof(y))+.021) for y in np.linspace(-1.069,-.172,25)],.004,trim)
 if i==11:
  grille(0,front,.386,.35,.124,1,.96,chrome)
  box(0,L+.054,.385,.675,.01,.011,chrome)
  oval(0,L+.049,.388,.036,.036,.018,ruby)
  for s in (-1,1):
   tube([(s*.155,y,ht(y)+.052) for y in np.linspace(.48,2.04,42)],.017,paint)
   for y in np.linspace(.601,1.238,16):
    box(s*.328,y,ht(y)+.046,.172,.011,.012,trim)
   oval(s*.506,L-.201,.575,.158,.133,.184,paint)
   beam(s*.506,L-.016,.575,.113)
   oval(s*.476,L+.014,.412,.103,.021,.018,amber)
   for size,k,o in [(1,chrome,.023),(.925,ruby,.043)]:
    oval(s*.364,Y-o,.468,.193*size,.047*size,.025,k,-1,.78)
   oval(s*.487,Y-.071,.47,.046,.037,.01,amber,-1)
   tube([(s*.148,Y-.014,.558),(s*.049,Y-.029,.565)],.009,chrome)
 if i==12:
  grille(0,front,.614,.534,.146,1,.32,chrome)
  oval(0,L+.053,.616,.064,.047,.017,alloy)
  grille(0,L+.008,.233,.428,.057)
  for s in [-1,1]:
   beam(s*.68,L+.006,.635,.106);beam(s*.318,L+.053,.622,.073,warm)
   box(s*.532,L+.019,.245,.205,.028,.043,amber)
   for a in np.linspace(-1.63,-.966,7):
    box(s*wd(a),a,.893,.042,.059,.071,trim)
   for j in range(3):
    x=s*(.411+.118*j)
    oval(x,Y-.023,.616,.047,.122,.033,chrome,-1,.26)
    oval(x,Y-.057,.616,.036,.111,.012,ruby,-1,.27)
    box(x,Y-.071,.616,.013,.009,.177,led)
   for x in [.225,.447]:
    tube([(s*x,y,ht(y)+.044) for y in np.linspace(.833,1.299,20)],.019,paint)
  disk(0,Y-.025,.626,.11,chrome);disk(0,Y-.035,.626,.088,graphite)
  disk(0,Y-.043,.626,.042,steel)
 if i>=13:
  if i not in (15,19):grille(0,front,.287 if i!=16 else .217,.357 if i!=17 else .462,.074 if i!=16 else .042)
  if i in (13,14,16):
   for j in range(10):
    y=-1.883+j*.129;t=j/10
    z=max(ht(y)+.051,float(roof(max(y,-1.7)))+.017)
    box(0,y,z,.988-.184*t,.086,.023,carbon)
    box(0,y-.041,z+.01,.956-.184*t,.01,.008,graphite)
  if i in (15,18):
   grille(0,L+.006,.61,.383,.122)
   grille(0,L+.008,.31,.451,.101)
   for j in range(5):box(0,L+.047,.541+j*.034,.685,.02,.009,alloy)
   for s in [-1,1]:
    oval(s*.58,L,.628,.202,.114,.037,graphite,1,.27)
    if i==15:
     for dx in (-.078,.078):
      oval(s*(.575+dx),L+.041,.626,.071,.083,.017,warm,1,.2)
     for x in [.115,.343]:beam(s*x,L+.093,.413,.099)
    else:
     for dx in (-.068,.068):beam(s*(.571+dx),L+.051,.636,.061)
     beam(s*.594,L+.013,.304,.093,warm)
    box(s*.744,L+.04,.626,.046,.036,.153,amber)
    oval(s*.546,Y-.021,.652,.219,.104,.039,ruby,-1,.3)
    box(s*.672,Y-.065,.684,.129,.012,.05,amber)
    box(s*.417,Y-.067,.682,.083,.012,.046,ivory)
    for z in [.596,.617,.636]:box(s*.546,Y-.065,z,.371,.009,.006,led)
   if i==18:
    wing(.791,Y+.186,1.158,.829,.246,paint,False)
    oval(0,1.272,ht(1.272)+.068,.266,.083,.144,paint,1,.41)
    grille(0,1.409,ht(1.272)+.08,.217,.047)
    for s in (-1,1):
     for j in range(5):box(s*.423,1.156+.039*j,ht(1.156+.039*j)+.045,.116,.022,.021,trim)
   else:
    wing(.775,Y+.173,.991,.832,.249,carbon,False)
    for j in range(5):box(0,1.548+j*.053,ht(1.548+j*.053)+.05,.694,.018,.019,carbon)
    for s in [-1,1]:
     for j,col in enumerate([ruby,graphite,ivory]):box(s*(wd(-.531)+.014),-.418-.081*j,.497,.018,.068,.574,col)
  if i==13:
   for s in [-1,1]:
    x=s*.548
    oval(x,L-.198,.561,.155,.129,.116,carbon)
    beam(x,L-.086,.559,.105)
    for t in np.linspace(.173,2.963,12):
     tube([(x+.143*cos(t),L-.093,.557+.125*sin(t)),(x+.18*cos(t),L-.14,.557+.146*sin(t))],.005,trim,5)
    grille(s*.548,L+.011,.28,.135,.069)
    oval(s*.546,Y-.013,.587,.188,.062,.025,chrome,-1,.4)
    oval(s*.546,Y-.039,.587,.175,.053,.021,ruby,-1,.4)
    box(s*.653,Y-.062,.586,.098,.011,.088,amber)
    for j in range(6):box(s*(wd(-.719)-.018),-.861+j*.052,.781,.038,.021,.162,trim)
   grille(0,Y-.007,.648,.327,.079,-1)
  if i==14:
   wing(.892,Y+.32,1.177,.792,.34,paint,False)
   for s in (-1,1):
    oval(s*.553,L+.012,.305,.208,.066,.022,trim,1,.26)
    box(s*.504,L+.037,.304,.206,.017,.075,ivory)
    box(s*.689,L+.039,.304,.136,.019,.071,amber)
    for y in [1.502,1.815]:
     tube([(s*x,y,ht(y)+.071-(.015 if x<.4 else 0)) for x in np.linspace(.41,.663,13)],.006,trim)
    box(s*.744,-.867,.934,.338,.598,.169,paint)
    grille(s*.744,-.556,.943,.147,.066)
    for j in range(5):box(s*.734,-1.332-.062*j,.922,.295,.032,.023,carbon)
    oval(s*.561,Y-.024,.578,.31,.128,.021,carbon,-1,.29)
    for j,col in enumerate([ivory,ruby,ruby,amber]):
     box(s*(.366+.13*j),Y-.057,.578,.117,.016,.144,col)
  if i==16:
   wing(.97,Y+.137,1.032,.582,.385,carbon)
   grille(0,Y-.012,.498,.92,.117,-1)
   for s in [-1,1]:
    x=s*.676
    oval(x,L-.281,.301,.194,.111,.272,graphite,1,.57)
    for t in [-1,1]:beam(x+t*.075,L-.006,.304,.061)
    for z in (.18,.421):box(x,L-.015,z,.363,.038,.019,paint)
    for j in range(2):lens(s*(.696+.126*j),Y-.072,.505,.052,led)
    for j in range(6):
     y=1.07+j*.072
     z=ht(y)+.265*max(0,1-((y-1.331)/.618)**2)**2
     box(s*.835,y,z+.014,.156,.035,.017,carbon)
    box(s*.659,-1.176,.696,.326,.49,.11,emerald)
    grille(s*.659,-.925,.703,.148,.048)
    # 侧舱白色号码牌和 55 号点阵。
    box(s*.974,-.12,.446,.023,.598,.297,frost)
    for d in (-.117,.117):
     for z in (.353,.446,.539):box(s*.988,d-.12,z,.014,.153,.026,carbon)
     for k in (-1,1):box(s*.988,d-.12-s*k*.063,.446+k*.045,.014,.028,.092,carbon)
  if i==17:
   wing(.779,Y+.145,.865,.693,.154,paint,False)
   oval(0,Y-.021,.606,.795,.087,.041,ruby,-1,.32)
   box(0,Y-.066,.636,1.487,.01,.017,led)
   for s in [-1,1]:
    box(s*.653,Y-.068,.58,.185,.012,.033,amber)
    box(s*.525,L+.034,.371,.277,.018,.055,white)
    box(s*.697,L+.036,.37,.068,.022,.059,amber)
    box(s*.538,L-.349,.575,.31,.21,.144,paint)
    oval(s*.538,L-.237,.569,.146,.059,.015,carbon,1,.19)
    box(s*.538,L-.216,.566,.231,.017,.074,white)
    box(s*wd(-.779),-.779,.445,.029,.273,.227,trim)
    for j in range(3):box(s*(wd(-.779)+.019),-.779,.38+j*.063,.019,.239,.018,paint)
  if i==19:
   grille(0,L+.013,.363,.209,.238,1,.77,chrome)
   grille(0,Y-.011,.571,.774,.162,-1)
   oval(0,Y-.056,.196,.149,.079,.058,chrome,-1,.56)
   oval(0,Y-.112,.197,.132,.059,.021,dark,-1,.56)
   for s in [-1,1]:
    grille(s*.505,L+.007,.311,.211,.122)
    oval(s*.548,L+.006,.543,.214,.067,.024,carbon,1,.47)
    for j in range(4):beam(s*(.408+.09*j),L+.028,.544,.034)
    for j in [0,1]:
     lens(s*(.443+j*.222),Y-.066,.579,.095,ruby)
     ring(s*(.443+j*.222),Y-.083,.579,1,[(0,.094),(-.004,.097)],chrome)
    tube([(s*(wd(y)+.005),y,z) for y,z in [(.55,.833),(-.214,.837),(-.784,.75),(-.906,.533),(-.77,.29),(-.535,.187),(.669,.181)]],.022,chrome,12)
    oval(s*.567,-1.202,.944,.139,.089,.163,alloy)
    grille(s*.567,-1.038,.949,.121,.069)
    for j in range(6):box(s*.158,-1.068-.099*j,float(roof(-1.068-.099*j))+.041,.249,.046,.036,steel)
   oval(0,L+.062,.527,.052,.026,.012,ruby)


def refine(i):
 w,L,wb,H,R,hub,tw=models[i]
 # 双曲保险杠、内衬、层叠导风口。追尾视角能看到漆面与底板之间的分缝。
 if i>=10:
  for sign in [-1,1]:
   W=w*sections[i-10][1][0 if sign<0 else -1]
   for s in [-1,1]:
    def lip(z,u,v,dx=0):
     return (s*(W*u+dx),sign*(L+.019-.141*u**6+v),z)
    if i<=12:
     surface([[lip(z,u,v) for z,v in [(.177,-.074),(.209,-.031),(.255,-.009),(.279,-.024),(.277,-.109)]] for u in np.linspace(.0,1,34)],paint)
     tube([lip(.282,u,-.005) for u in np.linspace(.0,1,32)],.008,chrome)
    else:
     surface([[lip(z,u,v,dx) for z,v,dx in [(.129,-.047,-.018),(.176,-.003,0),(.201,.013,0),(.218,.009,0),(.237,-.013,-.006),(.246,-.068,-.024)]] for u in np.linspace(.02,1.04,51)],paint)
     surface([[lip(z,u,v) for z,v in [(.102,-.076),(.106,.036),(.124,.051),(.144,.047),(.149,-.021)]] for u in np.linspace(.0,1.035,42)],carbon)
     tube([lip(.151,u,.031) for u in np.linspace(.0,1.023,42)],.004,alloy)
     if sign<0:
      oval(s*W*.771,-L-.012,.325,.113,.021,.022,ruby,-1,.41)
      box(s*W*.771,-L-.037,.33,.153,.004,.006,led)
     elif i not in (15,16,18,19):
      grille(s*W*.737,L+.001,.271,.084,.045)
   if sign==-1:
    for s in [-1,1]:
     if i<=12:
      tube([(s*x,Y,z) for x,Y,z in [(.069,-L-.018,.517),(.071,-L-.023,.511),(.194,-L-.031,.511)]],.006,steel)
     else:
      for j in range(4):
       box(s*.337,-L-.016,.283+.022*j,.124,.014,.008,carbon)
     if i not in (10,11,12):
      box(0,-L-.024,.468,.337,.017,.012,red)
  if i==16:
   for s in [-1,1]:
    for j in range(4):
     tube([(s*(.245+j*.127),-L+u,z) for u,z in [(-.098,.096),(-.113,.185),(.371,.157)]],.008,graphite,6)
  if i==19:
   for s in [-1,1]:
    # 鳍状侧进气口，沿侧围弧线贴合
    pts=[(s*(w*.918),-.697,.341),(s*w*.951,-.907,.512),(s*w*.924,-.748,.719),(s*w*.874,-.447,.742),(s*w*.914,-.632,.542),(s*w*.862,-.368,.219)]
    surface([pts[:3],pts[3:][::-1]],carbon)
    tube(pts[:4],.019,chrome)
  return
 if i==4:
  for s in [-1,1]:
   for j in range(12):
    box(s*.376,.73+j*.039,.743,.028,.013,.188,brass)
   for j in range(17):disk(.632*s,-1.453,.572+j*.044,.007,brass,1,9)
  return
 if i in (5,6,7):
  for s in [-1,1]:
   x=s*w*(.684 if i==6 else .758);y=L*(.977 if i==6 else .921 if i==7 else .905)
   z=.655 if i==6 else .726 if i==7 else .649
   beam(x,y+.055,z,.094,warm if i==5 else white)
   if i in (5,6):
    Y=-L*(.99 if i==6 else .878)-.113
    for t in range(6):box(s*(.55 if i==6 else .558),Y,.446+.015*t+(.094 if i==6 else 0),.122,.011,.004,led)
   else:
    # 930 前保险杠的连续黑色防撞条和两端小灯
    tube([(s*.788*t,L+.116-.162*t**4,.387) for t in np.linspace(0,1,42)],.037,rubber,14,True)
    oval(s*.57,L+.082,.387,.123,.037,.035,amber,1,.39)
    for j in range(9):box(.512*s,-L-.081,.526+.013*j,.184,.009,.004,ruby)
 if i in (8,9):
  # 带厚度的中置引擎进气道，贴合原曲面。后甲板通风格栅与双壁尾管。
  for s in [-1,1]:
   for j in range(6):
    z=.34+.041*j
    tube([(s*(w-.033),-.629,z),(s*(w-.037),-.484,z+.028)],.008,graphite)
   for j in range(9):
    box(s*.194,-L-.079,.497+.018*j,.309,.005,.004,graphite)
   for x in [.12,.26,.379]:
    disk(s*x,-L-.084,.672,.006,alloy,1,9)
  for s in (-1,1):
   grille(s*.585,L+.029,.285,.131,.073)
   oval(.594*s,L+.061,.336,.102,.014,.014,amber,1,.47)
  if i==9:
   for s in (-1,1):
    for z in [-1,1]:
     ring(s*.198,-L,.236+.051*z,1,[(-.118,.038),(-.139,.047),(-.142,.042),(-.122,.037)],alloy,32)
   oval(0,-.099,1.166,.113,.031,.035,carbon,1,.42)
   for t in np.linspace(-.095,.095,7):box(t,-.061,1.166,.005,.009,.044,graphite)
   for s in (-1,1):
    tube([(s*.602,-2.094,.823),(s*.602,-2.033,.826),(s*.602,-1.964,.818)],.009,alloy)
 if i in (0,1,2,3):
  # 散热孔、框架和拖车钩。轮拱、杠皮接缝按前后悬分别定位。
  for j in range(-16,17):box(.024*j,L+.086,.3,.004,.004,.145,trim)
  ring(-.374,L+.097,.185,1,[(0,.029),(.01,.034),(.018,.022),(.0,.02)],ruby,24)
  for s in [-1,1]:
   for end in [-1,1]:
    W=.921*w
    tube([(s*W*u,end*(L-.085+.146*sqrt(max(.0,1-u*u))),.447 if end<0 else .405) for u in np.linspace(.15,.969,38)],.004,trim)
   if i in (0,2):
    if i==0:
     for v in (-1,1):beam(s*.529+v*.069,L-.152,.046+.026+float(PchipInterpolator([-.01,.81,.95,1],[.807,.695,.589,.511])(1-.265/L)),.043)
    for n in range(8):
     box(s*(.468+n*.027),L+.044,.462,.006,.009,.034,alloy)
   if i in (1,3):
    for j in range(3):beam(s*(.38+j*.145),L+.041,.617 if i==1 else .502,.048,white if j<2 else amber)
    for z in (.238,.26,.282):box(s*.634,-L-.05,z,.176,.012,.006,graphite)
   if i==1:
    for j in range(5):box(0,L+.038,.572+j*.022,.461,.017,.005,graphite)
    oval(.149,L+.053,.622,.031,.03,.009,ruby)
   if i==3:
    for j in range(6):disk(s*.303,-L-.094,.289+j*.015,.0038,steel,1,7)
  for x in np.linspace(-.246,.246,17):
   box(x,-L-.063,.523,.006,.017,.057,graphite)
def wheel_detail(i):
 w,L,wb,H,R,hub,tw=models[i];d=tw/2
 if i in (4,5):return
 # 胎唇、气门嘴、中心盖、轮辋螺栓与侧壁成组凸字纹。
 face=m('42464b');seal=m('363638')
 ring(0,0,0,0,[(d+.007,hub-.004),(d+.009,hub+.004),(d+.003,hub+.008)],alloy,72)
 ring(0,0,0,0,[(d+.026,.025),(d+.028,.021),(d+.028,.018)],chrome,40)
 disk(d+.029,0,0,.018,red if i in (1,8,17) else carbon,0,24)
 for j in range(22):
  a=(j+.36)*2*pi/22
  disk(d+.011,(hub-.009)*cos(a),(hub-.009)*sin(a),.0036,trim,0,7)
 for j in range(2):
  for k in range(22):
   a=j*pi+k*.024+.85
   h=hub+.42*(R-hub)
   tube([(d+.004,(h+dr)*cos(a+t),(h+dr)*sin(a+t)) for dr,t in [(0,0),(.011 if k%3 else .017,.011)]],.0014,seal if i!=16 else ivory,4)
 tube([(d-.018,0,hub-.022),(d+.019,0,hub-.028)],.006,rubber,7,True)
def build():
 with open('data/garage.bin','wb') as f:
  for i,params in enumerate(models):
   f.write(struct.pack('7f',*params))
   if i<10:
    (body if i<4 else classic)(i)
    finish_body(i)
   else:shell(i)
   from coach21 import rear,rim
   refine(i);rear(i);a=dump(f);wheels(i);wheel_detail(i);rim(i);b=dump(f)
   print(i,'车身与四轮三角面',2*(a+4*b),flush=True)
