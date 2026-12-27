"""各地沿线的单独模型，+X 方向沿线，正立面朝向 -Y。"""
from coachwork import *
f=open('data/landmarks22.bin','wb')
def save(t):print(t,dump(f),flush=True)
def col(s):return m(s,70)
clay=col('aa7342');brick=col('9e5638');wall=col('ddd2ae');stone=col('777675');beam=col('57271c');slate=col('38414a');iron=col('393f42');red=col('bb3d1b');gold=col('c58d4f');glass=m('314450',71);lamp=m('ffad47',72);blue=m('96d7ea',72);lampred=m('fe4027',72)
# 0 夯土烽燧
surface([[(-a,-a,z),(-a,a,z),(a,a,z),(a,-a,z),(-a,-a,z)] for a,z in [(8,-3),(6,8),(5.9,11),(5.9,11.24),(.01,11.24)]],clay,False)
for d in [-1,1]:
 for i in range(7):
  for x,y in [(5.84*d,-5.64+i*1.87),(-5.64+i*1.87,5.84*d)]:box(x,y,11.77,.93,.93,1.1,clay)
 for k in range(4):box(-4.16+2.78*k,d*6.44,6,.35,.29,1.44,beam)
 box(d*4,0,14.62,.149,.149,7.5,beam);box(d*4,-1.88,17.12,.072,3.77,1.76,red)
save('烽燧')
# 1 徽州铺面
box(0,0,3.33,10.33,7,7.25,wall)
for d in [-1,1]:
 for j in range(4):
  x=d*5.14;y=-3.1+1.8*j;z=7.26+(1 if j in [1,2] else .04)
  box(x,y,z-.51,.442,1.846,1.87,wall);box(x,y,z+.46,.564,2.012,.18,slate)
 for n in range(36):
  x=-5+n*.284
  tube([(x,d*.02,8.52),(x,d*2.21,7.33),(x,d*4.36,6.898)],.15,slate,6)
for j in range(6):
 x=-4.53+j*1.81;box(x,-3.57,3.19,.179,.24,6.57,beam)
 for z in [1.45,4.79]:
  box(x+.64,-3.52,z,1.076,.16,2.17,beam)
  for a in range(4):box(x+.268+.236*a,-3.624,z,.163,.051,1.59,lamp if j%3==0 else glass)
for z in [.26,3.34,6.44]:box(0,-3.72,z,10.854,.51,.244,beam)
for d in [-1,1]:
 tube([(d*3.798,-4.117,2.25),(d*3.798,-4.117,2.418),(d*3.798,-4.117,2.951),(d*3.798,-4.117,3.22)],[.159,.32,.35,.122],lamp,16)
save('店铺')
# 2 汉阳机车厂
box(0,0,5.25,28,13.4,11.44,brick)
for j in range(9):
 x=j*3.08-12.24
 box(x,-6.79,6.4,2.48,.244,5.44,glass)
 for z in range(4,10):box(x,-6.944,z,2.48,.061,.049,stone)
 for a in [-.58,.58]:box(x+a,-6.94,6.4,.064,.051,5.47,stone)
 box(x+1.46,-6.768,5.442,.27,.868,11.39,clay)
for i in range(3):
 x=9.44*i-9.44
 for d in [-1,1]:quad((x,-7,13),(x+4.721*d,-7,10.9),(x+4.721*d,7,10.9),(x,7,13),slate)
tube([(9,0,9),(9,0,27),(9,0,28)],[1.934,.975,1.031],brick,20,True)
for z in range(13,27,3):tube([(9,0,z),(9,0,z+.14)],1.86-.046*(z-12),iron,20)
for j in range(9):
 x=j*3.08-12.24
 box(x,6.79,6.4,2.48,.244,5.44,glass)
 for z in range(4,10):box(x,6.944,z,2.48,.061,.049,stone)
 for a in [-.58,.58]:box(x+a,6.94,6.4,.064,.051,5.47,stone)
 box(x+1.46,6.768,5.442,.27,.868,11.39,clay)
for d in [-1,1]:
 for j in range(4):
  box(d*14.15,j*3-4.5,6, .26,2.33,4,lamp if j==2 else glass)
  box(d*14.3,j*3-4.5,6,.137,.14,4,iron)
save('机厂')
# 3 供水塔
for d in [-1,1]:
 for a in [-1,1]:
  tube([(2*d,2*a,0),(1.72*d,1.72*a,9)],.19,iron,9)
  tube([(2*d,2*a,1),(1.78*d,-1.78*a,8)],.075,iron)
tube([(0,0,8),(0,0,12),(0,0,13)],[3,3,.11],brick,25,True)
for z in [8.3,9.2,11,11.83]:tube([(0,0,z),(0,0,z+.11)],3.056,iron,25)
tube([(0,0,1),(0,0,7),(0,-3,7),(0,-3,4.477)],.214,iron)
save('水塔')
# 4 火车站台
box(0,0,.46,88,9.1,.95,stone);box(0,-4.148,.949,88,.193,.04,gold)
box(0,1.39,5.55,82,6,.237,slate)
for i in range(13):
 x=-36+i*6
 box(x,1.076,3,.219,.207,5,iron)
 for d in [-1,1]:tube([(x,1.077,4.39),(x,1.077+2.46*d,5.446)],.067,iron)
 box(x,-.79,5.377,1.94,.177,.066,lamp)
 box(x,3.108,3.074,5.93,.126,4,glass)
save('站台')
# 5 跨江桥塔及斜拉索
for d in [-1,1]:
 tube([(0,d*11,-21),(0,d*8,7),(0,d*5.64,42)],1.29,wall,8)
 for j in range(10):
  for a in [-1,1]:tube([(0,d*5.862,41-j*1.97),(a*(94-j*8),d*5.8,.21)],.079,wall,6)
 box(0,d*5.64,43,.448,.448,.82,lampred)
box(0,0,22,1.45,14,1.6,wall)
save('桥塔')
# 6 城市轮廓
box(0,0,26,18,16,63,slate)
for d in [-1,1]:
 for j in range(15):
  z=j*3.82+3.15
  box(0,d*8.115,z,17.642,.222,2.827,glass)
  box(d*9.115,0,z,.255,15.431,2.827,glass)
  if j%3==0:box(j%7-4,d*8.255,z,3.138,.065,1.435,lamp)
 box(d*8.943,0,26,.202,16.564,66,stone)
box(0,0,58,11,9,2.129,stone)
save('写字楼')
# 7 乡村吊脚楼
box(0,0,3.337,9.7,7.6,6.84,wall)
for j in range(5):
 for z in [1.8,4.85]:
  box(j*1.948-3.891,-3.856,z,1.325,.14,1.89,beam)
  box(j*1.948-3.891,-3.951,z,1.18,.079,1.65,lamp if j%3==2 else glass)
for d in [-1,1]:
 quad((-5.3,0,8.19),(5.3,0,8.19),(5.3,d*4.5,6.57),(-5.3,d*4.5,6.57),slate)
 for a in [-1,1]:box(4.3*d,3.43*a,-1.65,.38,.38,3.93,beam)
for d in [-1,1]:
 for w in range(3):
  box(d*4.92,w*2.3-2.31,4.46,.124,1.44,1.68,glass if w!=1 else lamp)
 for h in [.4,3.27,6.21]:box(d*4.9,0,h,.21,7.89,.16,beam)
save('村屋')
# 8 管制塔
tube([(0,0,-2),(0,0,23),(0,0,26)],[3.4,2.3,6.02],wall,12)
tube([(0,0,26),(0,0,29)],[5.56,6.48],glass,12)
tube([(0,0,29),(0,0,30)],6.69,slate,12,True)
tube([(0,0,30),(0,0,37)],.084,iron)
box(0,0,37,.37,.37,.51,lampred)
save('塔台')
# 9 山口隧道
for d in [-1,1]:
 box(0,d*5.51,3.1,13,3,6.2,stone)
 box(0,d*6,4.2,13.08,.11,.222,lamp)
surface([[(x,4.35*cos(t),5.61+4.35*sin(t))for t in np.linspace(0,pi,29)]for x in [-6.55,6.55]],slate)
save('隧道')
# 10 驿旗
tube([(0,0,0),(0,0,4.3)],.074,beam)
for i in range(5):box(-.17-i*.331,.05*sin(i),3.481,.35,.054,1.056,red)
box(-.621,-.02,3.51,.338,.144,.331,gold)
save('驿旗')
# 11 铁道信号灯
box(0,0,2.54,.146,.146,5.12,iron);box(0,0,4.83,.37,.627,1.59,iron)
for d in [-1,1]:disk(-.219,0,4.86+d*.39,.213,lamp if d<0 else blue,0)
save('信号机')
# 12 码头木船
surface([[(-a,-b,z),(-a,b,z),(a,b,z),(a,-b,z),(-a,-b,z)]for a,b,z in [(7,1,-1),(9,2,.7),(9.4,2.14,1.09),(8.9,1.95,1.13),(.01,.01,.46)]],beam,False)
box(.1,0,1.91,6.9,3.48,2.66,clay)
for d in [-1,1]:box(.1,d*1.86,2.23,6.44,.22,1.113,glass)
box(.1,0,3.33,7.56,4,.193,slate)
save('乌篷船')
# 13 接触网支柱与绝缘子
box(0,0,3.83,.193,.193,7.87,iron)
tube([(0,0,7.68),(0,-3.6,6.96),(0,-3.6,6.6)],.043,iron)
tube([(0,0,5.14),(0,-3.6,6.9)],.055,iron)
for j in range(6):disk(0,-.3-j*.16,7.62-j*.034,.114,wall,1,10)
save('接触网')
# 14 山林和滩涂
rng=np.random.default_rng(117)
for j in range(14):
 x,y=rng.uniform(-16,16,2);z=rng.uniform(4,14)
 tube([(x,y,-3),(x+.8,y,z)],[.48,.114],beam,6)
 for u in [0,1]:
  tube([(x,y,z-5+u*1.7),(x,y,z-2+u*1.7),(x,y,z+1.3+u*1.7)],[3.4-u,3.8-u,.46],m(['3b5639','3e522f','586534','657044'][j%4],74),8)
save('林带')
# 15 浮码头
box(0,0,-.08,17,6.5,.62,beam)
for i in range(17):box(i-8,0,.24,.87,6.5,.071,clay)
for d in [-1,1]:
 for i in range(5):box(-8+i*4,d*3.24,.14,.21,.21,2.44,beam)
save('栈桥')
f.close()
