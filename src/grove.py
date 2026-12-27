# 原生树位，体积树冠由分枝骨架和带透明边缘的枝梢组成。
from math import sin,cos,pi
import random
from PIL import Image,ImageDraw
import numpy as np
def generate():
 rng=random.Random(2922);U=rng.uniform
 atlas=Image.new('RGBA',(2048,2048))
 for i in range(4):
  needle=i>=2
  img=Image.new('RGBA',(1024,1024),(83,98,50,0));d=ImageDraw.Draw(img)
  def twig(x,y,t,L,n):
   ang=t+U(-.22,.22);X=x+cos(ang)*L;Y=y+sin(ang)*L
   d.line((x,y,X,Y),(79,65,41,255),1+n*2)
   if n:
    for j in range(5 if needle else 4):
     k=(j+U(.53,.98))/(5 if needle else 4)
     twig(x+(X-x)*k,y+(Y-y)*k,ang+U(.37,1.06)*(-1)**j,L*U(.43,.81),n-1)
   if n<=1:
    for j in range(24 if needle else 12):
     k=U(.04,1.08)
     a=ang+U(.32,1.54)*(-1)**j
     r=U(17,40)*(1 if needle else 1.32);w=r*U(.08,.17) if needle else r*U(.27,.52)
     u=x+(X-x)*k;v=y+(Y-y)*k
     def pt(q,b):return (u+cos(a)*r*q-sin(a)*w*b,v+sin(a)*r*q+cos(a)*w*b)
     val=U(.58,1.44)*(.9+.27*k)
     shade=rng.choice([(92,111,57),(126,139,64),(83,105,47),(103,122,61)]) if not needle else (62,90,65)
     for s in [1,-1]:
      c=tuple(int(t*val*(.93+s*.13)) for t in shade)+(255,)
      d.polygon([pt(0,0),pt(.35,s*.56),pt(.7,s*.46),pt(1,0)],c)
  for j in range(3):
   twig(512,959,-pi*.5+.44*(j-1),U(325,390),3)
  atlas.paste(img,(i%2*1024,i//2*1024))
 np.array(atlas).tofile('data/twigs.bin')
def grow(face,rng,x,y,z,r,h,cedar):
 U=rng.uniform
 def limb(a,b,rad,top):
  def ring(p,r,k):return p[0]+r*cos(k*pi/3),p[1]+r*sin(k*pi/3),p[2]
  for k in range(6):face(ring(a,rad,k),ring(a,rad,k+1),ring(b,top,k+1),ring(b,top,k),(88,74,59,21))
 h-=z
 limb((x,y,z),(x,y,z+h*.87),min(.29,h*.024),.046)
 tone=U(.78,1.16);warm=U(.91,1.12)
 for i in range(32 if cedar else 19):
  a=i*2.4+U(-.42,.42)
  v=i/(32 if cedar else 19)
  L=r*U(.67,1.17)*((1-.87*v) if cedar else (1-v*v)**.52)
  p=z+h*((.195+.765*v) if cedar else (.26+.58*v))
  dz=h*(U(-.035,.018) if cedar else U(.062,.21))
  def b(q):return (x+cos(a)*L*q,y+sin(a)*L*q,p+q*dz)
  limb(b(0),b(.73),.077 if cedar else .091,.014)
  for j in range(6 if cedar else 9):
   theta=a+U(-1.28,1.28);co=cos(theta);si=sin(theta)
   t=U(.22,.81)
   X,Y,H=b(t)
   size=r*U(.54,1.04)*(1-.69*v if cedar else .95)
   elev=U(-.6,.48) if cedar else U(-.8,1.49)
   if j==0:elev=1.45;X=x;Y=y
   tilt=U(-1.3,1.3)
   def leaf(w,l):
    forward=(l-.13)*cos(elev)-w*sin(tilt)*sin(elev);side=w*cos(tilt)
    return X+size*(forward*co-side*si),Y+size*(forward*si+side*co),H+size*((l-.13)*sin(elev)+w*sin(tilt)*cos(elev))
   c=U(.76,1.1)*tone*(.77+v*.32)
   face(leaf(-.56,0),leaf(.56,0),leaf(.56,1),leaf(-.56,1),(int(141*c*warm),int(141*c),int(141*c/warm),22+2*int(cedar)+rng.randrange(2)))
if __name__=='__main__':generate()
