# 仅穿楼赛道使用。对长楼板也要沿四个边界切割，保留洞口以外的网格。
import numpy as np
def carve(verts,col,lanes=(110,-117),start=-130,end=-17):
 for x in lanes:
  parts=[];cols=[]
  lo=verts.min(1);hi=verts.max(1)
  hit=(lo[:,0]<x+8.48)&(hi[:,0]>x-8.48)&(lo[:,1]<end)&(hi[:,1]>start)&(lo[:,2]<15.91)&(hi[:,2]>7.74)
  inside=(hi[:,0]<x+8.48)&(lo[:,0]>x-8.48)&(hi[:,1]<end)&(lo[:,1]>start)&(hi[:,2]<15.91)&(lo[:,2]>7.74)
  for index in np.where(hit&~inside)[0]:
   poly=list(verts[index])
   for axis,border,d in [(0,x-8.48,1),(0,x+8.48,-1),(2,7.74,1),(2,15.91,-1),(1,start,1),(1,end,-1)]:
    rest=[];out=[]
    for k,b in enumerate(poly):
     a=poly[k-1];u=(a[axis]-border)*d;v=(b[axis]-border)*d
     if (u>0)!=(v>0):
      p=a+(b-a)*u/(u-v);rest.append(p);out.append(p)
     (rest if v>0 else out).append(b)
    for j in range(2,len(out)):
     parts.append([out[0],out[j-1],out[j]]);cols.append(col[index])
    poly=rest
    if not poly:break
  verts=verts[~hit];col=col[~hit]
  if parts:verts,col=np.concatenate((verts,parts)),np.concatenate((col,cols))
 return verts,col
def halls(box,rgb,lanes=(110,-117)):
 for X in lanes:
  for y in [-36.7,-80.7,-124.3]:
   def b(x,q,z,w,d,h,c):box((X+x,y+q,z),w,d,h,c)
   for s in [-1,1]:
    b(8.35*s,7,7.75,.28,14.22,8.15,rgb('c6bda9',4))
    b(8.18*s,7,8,.1,14.18,2.04,'536f6c')
    for z in [10.08,12.16,14.94]:b(8.15*s,7,z,.14,14.2,.113,'96784f')
    for q in [0,4.72,9.44,14.15]:
     b(8*s,q,7.92,.52,.35,7.87,'f1ede3')
     b(7.71*s,q,8.84,.07,.36,5.28,rgb('ffcb78',5))
    for q in [2.36,7.08,11.8]:
     b(8.11*s,q,10.6,.12,3.92,3.22,'d1cbba')
     for j in range(4):
      for z in [10.67,12.88]:b(8.033*s,q-1.43+j*.953,z,.04,.865,2.11 if z<11 else .84,rgb('476269',1))
   b(0,7.06,15.58,17,14.24,.32,'d9d2bf')
   for q in [.03,4.72,9.44,14.12]:
    b(0,q,14.92,16.3,.39,.75,'ddd5c6')
    for s in [-1,1]:b(s*4,q,14.86,5,.25,.07,rgb('ffedcc',13))
   for q in [-.26,14.4]:
    for z in [7.78,15.71]:b(0,q,z,17.52,.46,.38,'ede8dc')
    for a in [-1,1]:
     b(a*8.43,q,7.81,.56,.42,8.09,'ede9dc')
     b(a*7.9,q,8.61,.15,.5,6.65,rgb('ffbd70',13))
    b(0,q,14.26,15.98,.61,1.38,'202732')
    b(0,q,14.23,15.98,.64,.072,rgb('ffdb82',13))
