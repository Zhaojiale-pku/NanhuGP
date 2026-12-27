"""水下外景与内层透明管道分开制作。61 为低铁玻璃桥面，60 为远水，62 和 63 为海底。"""
import math,random
from math import sin,cos,pi
def aquarium(level,xyz,P,strip,face,rgb):
 start,end=(314,958) if level==19 else (237,2880)
 lo,hi=(420,850) if level==19 else (355,2758)
 rng=random.Random(1941);U=rng.uniform
 def tissue(i):
  return max(0,min(255,round(255*(i-start)/(end-start))))
 dark='162737';rim='5794a1';lit=rgb('95f6ff',13)
 def pt(i,a,r=1):
  return P(i,9.18*cos(a)*r,1.1+8.68*sin(a)*r)
 def arc(i,r,j,rr,a,b,c):
  face(pt(i,a,r),pt(i,b,r),pt(j,b,rr),pt(j,a,rr),c)
 for i in range(start,end):
  col=(tissue(i),0,0,61);sea=(tissue(i),0,0,60)
  strip(i,-7.16,7.16,0,col)
  for d in [-1,1]:
   strip(i,d*7.27,d*7.27,-.52,dark,.45)
   strip(i,d*7.13,d*7.13,-.06,dark,.49)
   strip(i,d*7.13,d*7.26,.49,'95bbbe')
   strip(i,d*7.12,d*7.12,.3,lit,.36)
   strip(i,d*6.15,d*6.3,.02,lit)
   strip(i,d*5.95,d*6.05,.025,'108b9c')
   if i%16<3:strip(i,d*5.61,d*5.88,.018,'ffe8a3')
   if i%6==0:strip(i,0,d*6.14,.012,'2c6776')
   if i%21==0:strip(i,d*6.4,d*7.06,.014,'e4e7bf')
  if i<lo or i>=hi:
   for k in range(-1,17):arc(i,1.05,i+1,1.05,k*pi/16,(k+1)*pi/16,sea)
  if lo<=i<hi:
   if (i-lo)%3==0:
    for k in range(-2,18):arc(i,2.18,min(i+3,hi),2.18,k*pi/16,(k+1)*pi/16,sea)
   strip(i,-23,23,-3.52,(tissue(i),16,8,62))
  if i in (lo,hi):
   for k in range(-2,18):arc(i,1.04,i,2.19,k*pi/16,(k+1)*pi/16,sea)
  # 管壁尽量不遮挡鱼群。钛合金拱架采用双层窄边。
  for a in (pi*.06,pi*.94):
   arc(i,1,i+1,1,a,a+.013,dark);arc(i,.998,i+1,.998,a,a+.004,lit)
  if i%42==0 or i in (start,end-1):
   for k in range(-2,34):
    a=k*pi/32;b=a+pi/32
    for j in (i,i+1):arc(j,.999,j,1.043,a,b,dark)
    arc(i,.999,i+1,.999,a,b,'29455e')
    if k in (-1,0,1,6,15,16,25,30,31,32):arc(i,.996,i+1,.996,a+.01,b-.01,lit)
  elif i%14==0:
   for k in range(-1,17):arc(i,1,i,1.006,k*pi/16,(k+1)*pi/16,rim)
 # 多层珊瑚、柳珊瑚扇、岩台与草带分布在透明层之外。
 def add(p,a,b,c):return p[0]+a,p[1]+b,p[2]+c
 for i in range(lo+4,hi-5,5):
  for d in [-1,1]:
   rock=rng.choice(['103953','1b4c58','103359','295978','233852'])
   h=U(1.8,5.8)+1.45*sin(i*.067)
   if (i//77)%4==0:h+=2.7
   ctr=P(i,d*U(12.5,15.4),-3.42);rx=U(2.5,4.9);ry=U(3.1,5.52)
   bot=[add(ctr,rx*cos(j*pi/4),ry*sin(j*pi/4),-.47) for j in range(8)]
   for l in range(1,4):
    top=[add(ctr,rx*cos((j+.24*l)*pi/4)*U(.84,1.18)*(1-.086*l*l),ry*sin((j+.24*l)*pi/4)*U(.87,1.23)*(1-.086*l*l),h*(l+U(-.35,.35))/3) for j in range(8)]
    for j in range(8):face(bot[j-1],bot[j],top[j],top[j-1],rgb(rock,63))
    bot=top
   for j in range(8):face(bot[j-1],bot[j],add(ctr,0,0,h*1.06),bot[j-1],rgb(rock,63))
   for w in range(4):
    x=U(-1.7,1.7);y=U(-1.9,1.9);o=add(ctr,x,y,h*.91)
    q=U(0,2*pi)
    def tr(a,b,z):return add(o,a*cos(q)+b*sin(q),b*cos(q)-a*sin(q),z)
    if w<2:
     c=rgb(rng.choice(['ff6352','ff4b94','ffad43','cb6bf8','fa5d88','ffa561','f6d671']),63)
     def limb(x,z,l,a,n):
      xx=x+sin(a)*l;zz=z+cos(a)*l;r=.087*l
      face(tr(x-r,0,z),tr(x+r,0,z),tr(xx+.56*r,0,zz),tr(xx-.56*r,0,zz),c)
      if n:
       for s in [-1,1]:limb(xx,zz,l*U(.48,.81),a*.73+U(.31,.9)*s,n-1)
     for a in [-.76,.07,.8]:limb(0,-.23,U(.56,1.15),a,3)
    else:
     c=rgb(rng.choice(['099885','20debd','439dce','5d59ce','7ef4d2']),63)
     for j in range(9):
      a=U(-1.04,1.04);b=U(-.42,.42);l=U(.65,2.4)
      face(tr(a*.29-.095,b,-.41),tr(a*.29+.095,b,-.41),tr(a+.18,b,l*.58),tr(a+.01,b,l*.58),c)
      face(tr(a+.01,b,l*.58),tr(a+.18,b,l*.58),tr(a*1.27,b,l),tr(a*1.27,b,l),c)
