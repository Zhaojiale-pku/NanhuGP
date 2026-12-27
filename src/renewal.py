from open_fonts import face
"""按正面和斜视照片重建翻新部分。局部坐标为朝立面看时的右、向外、向上。"""
import numpy as np
from PIL import Image,ImageDraw,ImageFont
from pathlib import Path
from portals import carve
tri=[]; inks=[]
def wall(x,y,right,out):
 global origin,axes
 origin=np.array([x,y,0])
 axes=np.array([(*right,0),(*out,0),(0,0,1)])
def quad(a,b,c,d,color):
 tri.extend([[a,b,c],[a,c,d]])
 inks.extend([tuple(bytes.fromhex(color))]*2)
def box(x,y,z,w,d,h,k):
 pts=origin+(np.array([x,y,z])+np.array([[-1,-1,-1],[1,-1,-1],[1,1,-1],[-1,1,-1],[-1,-1,1],[1,-1,1],[1,1,1],[-1,1,1]])*[w*.5,d*.5,h*.5])@axes
 for a,b,c,e in [(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7),(4,5,6,7),(0,3,2,1)]:
  quad(pts[a],pts[b],pts[c],pts[e],k)
def panel(x,y,z,w,h,k):
 a,b,c,d=origin+np.array([[x-w/2,y,z-h/2],[x+w/2,y,z-h/2],[x+w/2,y,z+h/2],[x-w/2,y,z+h/2]])@axes
 quad(a,b,c,d,k)
def script(word,x,y,z,sz,spacing,vertical=False):
 font=face('simkai.ttf',88)
 for i,ch in enumerate(word):
  im=Image.new('L',(104,104))
  ImageDraw.Draw(im).text((52,52),ch,anchor='mm',fill=255,font=font)
  im=im.crop(im.getbbox());w,h=im.size;scale=sz/max(w,h)
  t=(i-(len(word)-1)/2)*spacing
  for j,row in enumerate(np.asarray(im)):
   edges=np.flatnonzero(np.diff(np.r_[False,row>95,False]))
   for a,b in edges.reshape(-1,2):
    u=x+(0 if vertical else t)+(.5*(a+b)-.5*w)*scale
    v=z-(t if vertical else 0)+(.5*h-j-.5)*scale
    panel(u,y,v,(b-a)*scale,scale*1.01,'fff6df05')
dark='272c3200';metal='49515900';lip='69757a00';glass='4b708201'
brick='cc674a1a';slat='151d2300';cream='efdcb600';lamp='ffd1951b'
wall(0,11.4,(1,0),(0,-1))
# 凝晖楼两侧通高包柱和退进的两道门套
for sign in [-1,1]:
 box(sign*10.92,.42,14.37,4.71,1.12,21.39,brick)
 box(sign*8.18,.62,12.88,2.34,.89,17.41,'51646f00')
 box(sign*6.24,.44,12.36,1.7,.89,16.41,'353b4200')
 for i in range(14):
  box(sign*8.18,1.071,4.31+i*1.29,2.34,.026,.027,dark)
 for dx in [-1,1]:box(sign*8.18+dx*1.149,1.08,12.91,.045,.044,17.46,lip)
 box(sign*5.42,.943,10.03,.104,.091,11.72,metal)
 box(sign*10.87,1.004,24.89,4.76,.082,.075,lamp)
box(0,.32,22.04,17.39,.94,1.69,brick)
box(0,.71,20.98,18.65,.73,1.33,'51646f00')
box(0,.46,18.13,14.1,.91,4.56,'363c4200')
for i in range(-7,8):box(i*1.25,1.09,20.98,.034,.04,1.33,dark)
for i in range(-5,6):box(i*1.25,.922,18.13,.027,.028,4.53, dark)
box(0,.46,10.04,10.94,.65,11.74,'44798c01')
for i in range(-5,6):box(i*1.069,.854,10.04,.062,.14,11.73,dark)
for i in range(11):box(0,.852,4.19+i*1.172,10.83,.12,.062,dark)
for u in (-3.6,-1.8,0,1.8,3.6):box(u,.941,5.63,.084,.13,2.98,metal)
box(0,1.92,7.59,11.95,2.42,.29,dark)
box(0,3.142,7.62,11.92,.045,.068,lamp)
for i in [-3,-1,1,3]:
 box(i*1.04,1.131,8.2,.046,.061,1.35,metal)
for h in [7.87,8.5]:box(0,1.125,h,6.29,.056,.036,metal)
script('凝晖楼',0,1.25,8.34,1.14,2.46)
# 门额上方飞鸟图案，轮廓为照片近似
for i in range(2):
 path=[(-1.08,-.22),(-.66,-.48),(.04,-.39),(.51,-.21),(1.03,.34),(.45,.14),(.13,.11),(.37,1.03),(-.24,.44),(-.44,-.12),(-.89,.03)]
 pts=[origin+np.array([u*(1.09 if not i else 1),1.+i*.026,18.+v*(1.09 if not i else 1)])@axes for u,v in path]
 for a,b,c in [(0,1,10),(1,9,10),(1,2,9),(9,2,6),(6,2,3),(6,3,5),(5,3,4),(9,6,8),(6,7,8)]:
  tri.append([pts[a],pts[b],pts[c]]);inks.append((244,205,160,0) if not i else (207,42,47,5))
for s,xf,names in [(1,54.8,('求真楼','崇德楼','弘毅楼')),(-1,-61.8,('奥德赛楼','临湘楼','佑铭楼'))]:
 for j,(m,name) in enumerate(zip([-29.625,-73.625,-117.225],names)):
  wall(xf,m,(0,-s),(-s,0))
  mid=j==1;w=18.13 if mid else 14.42
  box(0,1.48,3.89,w,3.21,.48,dark)
  box(0,3.097,3.83,w,.047,.049,lamp)
  for a in range(-6,7):box(a*w/13,3.091,3.89,.023,.027,.47,lip)
  if mid:
   for side in (-1,1):
    box(11.36*side,1.19,10.13,4.89,.78,19.31,brick)
    for offset in (-1,1):
     for row in (3,4):
      z=2.37+row*3.9;u=11.36*side+offset*1.085
      box(u,1.62,z,1.78,.17,2.35,glass)
      for h in (-.6,0,.6):box(u,1.72,z+h,1.81,.041,.036,lip)
      box(u,1.72,z,.04,.04,2.35,lip)
    for i,words in enumerate(('为党育人','为国育才') if side<0 else ('弘德尚学','笃行致远')):
     script(words,11.36*side+(i-.5)*1.89,1.648,9.36,1.13,1.79,True)
   for row in range(1,5):
    z=2.21+row*3.9
    box(0,.49,z,17.96,.54,3.22,'314d5d01')
    box(0,.45,z+1.93,18.24,.49,.688,brick)
    for i in range(-17,18):box(i*.516,.808,z,.045,.12,3.22,dark)
    for h in (-1.49,.12,1.49):box(0,.82,z+h,17.84,.1,.06,dark)
  else:
   # 暗色窗盒、暖白竖梃、外机格栅与侧面透空砖屏
   for side in [-1,1]:
    u=side*6.37
    box(u,.62,10.06,1.87,1.03,12.21,brick)
    for dx in [-.36,.31]:
     box(u+dx,1.15,10.16,.45,.073,11.63,slat)
     for k in range(33):box(u+dx,1.216,4.55+.35*k,.46,.075,.045,metal)
   box(0,.44,10.11,11.14,.59,12.08,brick)
   for row in range(3):
    z=6.12+row*3.94
    for side in [-1,1]:
     u=side*2.759
     box(u,.82,z,5.166,.34,3.62,slat)
     box(u,1.013,z+.12,4.88,.125,2.68,'71828a01')
     for dx in [-2.59,2.59]:box(u+dx,1.152,z,.155,.93,3.74,metal)
     for dz in [-1.776,1.776]:box(u,1.15,z+dz,5.29,.93,.175,dark)
     for dx in [-1.48,.11,1.52]:box(u+dx,1.119,z+.092,.079,.098,2.76,dark)
     box(u,1.105,z+1.033,4.92,.11,.094,dark)
     box(u+(1 if (row+(side>0))%2 else -1)*1.553,1.43,z,.234,.57,3.53,cream)
     for k in range(5):box(u,1.361,z-1.533+k*.096,3.25,.137,.059,metal)
   box(0,.96,16.156,11.15,1.324,.17,metal)
   box(0,1.65,16.156,11.15,.068,.06,lamp)
  for a in [-3,-1,1,3]:box(a*1.21,2.12,4.79,.043,.07,1.38,metal)
  for z in [4.45,5.08]:box(0,2.13,z,8.02,.09,.039,metal)
  script(name,0,2.25,4.87,1.206,2.22)
# 屋顶压边、下照灯和翼楼折线。沿原钢檐的前沿布置。
for x,y,length,cosa,sina in [(-48.39,4.38,42.24,.9304,.3667),(45.71,6.27,37.09,.9293,-.3692),(0,10.37,36.45,1.,0.)]:
 wall(x,y,(cosa,sina),(sina,-cosa))
 z=24.49 if x else 25.82
 box(0,0,z,length,.49,.49,metal)
 box(0,.204,z-.225,length,.09,.114,lamp)
 box(0,.27,z+.178,length,.079,.065,lip)
 for t in np.linspace(-length*.48,length*.48,16):
  box(t,-.14,z-.299,.26,.61,.08,lamp)
  box(t,.253,z,.026,.035,.42,dark)
def save(name,g,c):
 normals=np.cross(g[:,1]-g[:,0],g[:,2]-g[:,0])
 normals/=np.maximum(np.linalg.norm(normals,axis=1,keepdims=True),1e-9)
 buf=np.zeros((len(g),3,5),'f')
 buf[:,:,:3]=g
 buf[:,:,3:4].view('i1')[:,:,:3]=np.round(normals[:,None,:]*126)
 buf[:,:,4:5].view('u1')[:]=c[:,None,:]
 buf.tofile(Path('data')/name)
 print(name,len(g),'triangles')
g=np.asarray(tri,'f');c=np.asarray(inks,'u1')
save('renewal.bin',g,c)
for y in [-73.6,-29.6]:
 g,c=carve(g[:,:,[1,0,2]],c,[y],-134,150)
 g=g[:,:,[1,0,2]]
 if y==-73.6:save('renewal-comet.bin',g,c)
save('renewal-hall.bin',g,c)
