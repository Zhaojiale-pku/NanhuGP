from pathlib import Path
import numpy as np
from scipy.interpolate import CubicSpline
from scipy.spatial import cKDTree
# 以广场起跑线为零点。相交的线路按各自高程采样。
points=np.array([
 (0,-101,.33),(0,-60,.33),(10,-31,.38),(40,-14,.55),(78,-11.3,.65),(108,-4,1.4),(129,16,2.1),(152,39,1.7),
 (185,44,1.3),(228,44,1.4),(292,44,1.1),(336,32,.7),(365,-9,.6),(357,-69,.6),(326,-114,.7),(289,-127,.7),
 (251,-108,.72),(240,-66,.7),(255,-23,1.35),(285,-11,3.9),(307,-32,6.7),(305,-81,9.8),(297,-128,11.8),
 (273,-163,10.9),(229,-166,9.5),(165,-162,6),(113,-167,2.8),(57,-198,3.9),(-3,-210,6.3),(-78,-202,4.9),
 (-147,-184,1.8),(-197,-141,.7),(-216,-74,.62),(-202,-10,.72),(-161,38,1),(-110,53.8,1.1),(-30,54.6,1.25),(19,54.5,1.45),
 (54,63,1.6),(65,101,1.5),(61,149,2.7),(37,196,5.9),(-8,217,8.5),(-76,216,12.8),(-124,188,18.5),
 (-134,137,24.6),(-128,78,27.8),(-111,13,28.3),(-106,-47,26.4),(-102,-101,25.7),(-88,-141,21.1),
 (-54,-159,14.8),(-20,-154,7.5),(-4,-135,2.7),(0,-101,.33)])
import sys
import courses
level=int(sys.argv[sys.argv.index('--map')+1]) if '--map' in sys.argv else int('--fly' in sys.argv)
import special20
import lantern23
prefix='lantern-' if level==26 else courses.prefixes[level] if level<19 else special20.names[level-19]
fly=level==1
import pulse,overdrive,campus_run
import underpass
if level==26:points=lantern23.points
elif level>=19:points=special20.path(level)
elif level>=15:points=underpass.path(level)
elif level>=9:points=campus_run.path(level)
elif level>=6:points=overdrive.path(level)
if level==5:points=pulse.path
if level==3:points=courses.sky
if level==4:points=courses.drift
if fly:
 points=np.array([(110,62,17),(110,30,11),(110,0,8.6),(110,-22,8.6),(110,-55,8.6),(110,-92,8.6),(110,-130,8.6),(110,-148,8.2),(102,-175,7),(69,-197,5),(27,-196,2),(-18,-174,1.2),(-65,-178,2),(-101,-171,5.2),(-116,-148,8),(-117,-130,8.6),(-117,-99,8.6),(-117,-60,8.6),(-117,-22,8.6),(-117,8,9),(-117,43,13),(-117,87,22),(-95,124,27),(-50,133,26),(3,123,25),(44,141,25),(81,139,24),(106,109,22),(110,62,17)])
d=np.r_[0,np.cumsum(np.linalg.norm(np.diff(points[:,:2],axis=0),axis=1))]
cs=CubicSpline(d,points,bc_type='periodic')
q=np.linspace(0,d[-1],40001)
a=cs(q)
s=np.r_[0,np.cumsum(np.linalg.norm(np.diff(a[:,:2],axis=0),axis=1))]
length=s[-1];N=round(length); step=length/N
dist=np.arange(N)*step
u=np.interp(dist,s,q)
xyz=cs(u);xyz[:,2]=np.maximum(.32,xyz[:,2])
jumps=[]
if fly:
 for x,y in [(110,-36.7),(110,-80.7),(-117,-110.15),(-117,-66.55)]:
  jumps.append(int(np.argmin(np.linalg.norm(xyz[:,:2]-[x,y],axis=1))))
 for x in [110,-117]:
  mask=(np.abs(xyz[:,0]-x)<2)&(xyz[:,1]<-9)&(xyz[:,1]>-138)
  xyz[mask,0]=x;xyz[mask,2]=8.6
for k,height in ([] if level else [(8,4.5),(25,5.3),(35,4.75),(47,4.1)]):
 start=np.interp(d[k],q,s)+[12,7,11,4][[8,25,35,47].index(k)]
 jumps.append(start)
 t=dist-start
 # 坡底平滑进入直坡，坡顶后路面下降，低速也有连续路面可走
 xyz[:,2]+=height*np.where(t<0,np.clip((t+40)/40,0,1)**1.63,np.clip(1-t/44,0,1)**1.48)
if level==5:
 for x in pulse.lanes:
  mask=(np.abs(xyz[:,0]-x)<4)&(xyz[:,1]<-6)&(xyz[:,1]>-137)
  raw=xyz[mask];k=np.clip(np.minimum(-raw[:,1]-6,raw[:,1]+137)/10,0,1)
  xyz[mask,0]=raw[:,0]*(1-k)+x*k
  xyz[mask,2]=raw[:,2]*(1-k)+8.6*k
if 9<=level<15:campus_run.prepare(level,xyz,u,d)
def diff(a):return (np.roll(a,-1,axis=0)-np.roll(a,1,axis=0))/(2*step)
f=diff(xyz);t=f[:,:2]/np.linalg.norm(f[:,:2],axis=1)[:,None]
right=np.stack([t[:,1],-t[:,0]],axis=1)
curve=np.sum(diff(t)*right,axis=1)
from scipy.ndimage import gaussian_filter1d
bank=gaussian_filter1d(np.clip(-curve*3.45,-.128,.128),4,mode='wrap')
if level>=2:
 if level==26:panes,tags,spans,arches,pads=lantern23.spec(xyz,dist)
 elif level>=19:panes,tags,spans,arches,pads=special20.design(level,xyz)
 elif level>=15:panes,tags,spans,arches,pads=underpass.design(level,dist,xyz,curve,bank)
 elif level>=9:
  panes,tags,spans,arches,pads=campus_run.design(level,xyz,curve)
 elif level>=6:
  spans,arches,pads=overdrive.course(level,dist,xyz,curve)
 elif level==5:
  panes,spans,pads=pulse.design(xyz)
  arches=[5,419,850,1155,1495]
  print('门窗',panes)
 else:
  spans,arches=courses.profile(level,N)
  pads=courses.pads(level)
 if level==2:xyz[:,2]+=3.4*np.exp(-((dist-946)/47)**2)
 # 分层避让教学楼屋顶、体育场看台和校门，起终点坡面连续。
 if level==4:
  xyz[:,2]=gaussian_filter1d(np.interp(dist,
   [0,65,149,204,300,410,470,539,634,775,886,990,1160,1250,1320,1420,1490,1580,1660,1700,1820,1930,2010,2110,N],
   [22,24,31,27,11,7,17,18,11,6,2,1,3,8,25,45,43,31,29,26,5,2,6,20,22]),16,mode='wrap')
 if level==3:
  xyz[:,2]+=13*np.exp(-((dist-947)/99)**2)+13*np.exp(-((dist-2028)/67)**2)
 if level==2:
  xyz[:,2]+=17*np.exp(-((dist-2654)/52)**2)+17*np.exp(-((dist+N-2654)/52)**2)
 jumps=[a for a,b,c in spans]
 # 断桥内路基只供物理和相机采样，两端横坡逐步过渡到相同方向。
 bank=gaussian_filter1d(np.clip(-curve*(7.2 if level==3 else 4.65),-.23,.23),7,mode='wrap')
 for a,b,c in spans:
  v=dist-a
  if (level!=5 and level<9) or (level<19 and b>35 and a not in (panes if level>=9 else [])):xyz[:,2]+=np.where(v<0,np.clip((v+34)/34,0,1)**1.68,np.clip(1-v/b,0,1))*min(4.6,c*.43)
  bank*=np.clip((np.maximum(-v,v-b))/18,0,1)
if level>=9:
 for a,b in zip(panes[::2],panes[1::2]):
  bank*=np.clip(np.maximum(a-dist-2,dist-b-2)/12,0,1)
# 抬升低处弯道，保证倾斜的内侧路肩也高于校园铺地和树池。
extra=np.maximum(0,.5+7.6*np.abs(bank)-xyz[:,2])
if level<15:xyz[:,2]+=np.maximum(extra,gaussian_filter1d(extra,8,mode='wrap')+.06)
f=diff(xyz)
w=7.1
tree=cKDTree(xyz[:,:2])
if __name__=='__main__':
 Path('data').mkdir(exist_ok=True)
 np.column_stack((xyz,t,curve,bank,f[:,2])).astype('f').tofile('data/'+prefix+'route.bin')
 print('长度',length,N,'飞跃',jumps,'最大坡度',max(abs(f[:,2])),'最小半径',1/max(abs(curve)))
 if level>=2:
  if level==26:lantern23.save(prefix)
  elif level>=19:special20.save(level,prefix)
  elif level>=15:underpass.save(level,prefix)
  elif level>=9:np.savetxt('data/'+prefix+'windows.txt',np.array([panes[::2],panes[1::2],tags]).T,fmt='%d')
  if level==5:np.savetxt('data/pulse-windows.txt',panes,fmt='%d')
  with open('data/'+prefix+'layout.txt','w') as out:
   print(N,*arches,len(spans),len(pads),file=out)
   for row in spans+pads:print(*row,file=out)
  if level<19:courses.inspect(xyz,curve)
 else:
  for i in range(0,N,60):print(i,np.round(xyz[i],1))
