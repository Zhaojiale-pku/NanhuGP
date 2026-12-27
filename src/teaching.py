"""教学楼立面布尔裁切、室内墙裙、教室门窗与板书。"""
import numpy as np
from campus_run import sections
from portals import carve
def cut(v,col,level):
 rows=sections[level-9]
 if level==12:return carve(v,col,[116,-104])
 if level<11:
  return carve(v,col,[rows[0][1]])
 # 横向长廊以局部横轴切割两个楼翼，保留上下楼层
 v=v[:,:,[1,0,2]]
 for axis,c,a,b,tag in rows:
  v,col=carve(v,col,[c],min(a,b)-3.3,max(a,b)+3.3)
 return v[:,:,[1,0,2]],col
def furnish(box,rgb,level):
 ivory=rgb('e9e5d8',4);blue='587873';wood='aa774d';chalk='e3ebc9'
 for axis,c,a,b,tag in sections[level-9]:
  start=min(a,b);length=abs(a-b)
  def piece(u,x,z,l,w,h,k):
   if axis=='y':box((c+x,start+u,z),w,l,h,k)
   else:box((start+u,c+x,z),l,w,h,k)
  # 9、10 号图保留首发的纵向教室门楣和横梁尺寸，其他路线沿用加高后的走廊净空。
  original=level in (9,10)
  count=round(length/4.67);span=length/count
  piece(length*.5,0,15.55,length,16.9,.39,ivory)
  for j in range(count+1):
   u=j*span
   piece(u,0,15.02 if original else 15.14,.34,16.8,.55 if original else .43,ivory)
   for s in [-1,1]:
    piece(u,7.91*s,7.83,.41,.47,7.48,ivory)
    piece(u,7.648*s,8.75,.09,.048,5.96,rgb('ffc374',13))
   if j==count:continue
   m=u+span*.5
   for k in [-1,1]:
    piece(m,3.64*k,15.41,span*.73,.38,.16,'524b48')
    for dx in [-.12,.12]:piece(m,3.64*k+dx,15.374,span*.69,.087,.043,rgb('fff9c4',13))
   for s in [-1,1]:
    piece(m,8.12*s,7.78,span,.35,2.19,blue)
    piece(m,7.98*s,9.96,span,.25,.119,wood)
    piece(m,8.08*s,13.69,span,.35,1.92,ivory)
    # 长廊每隔两跨开侧窗，露出真实操场和校舍
    if (j+(s==1))%3==0:
     piece(m,8.12*s,10.03,span,.28,3.7,ivory)
     piece(m,7.96*s,10.31,span-.58,.097,2.74,wood)
     piece(m,7.905*s,10.41,span-.75,.044,2.54,'1c4340')
     piece(m,7.81*s,10.3,span-.6,.23,.085,wood)
     # 黑板分栏、函数图像、粉笔笔迹
     piece(m,7.87*s,10.61,.025,.037,2.12,chalk)
     for line in range(6):
      for k in range(4):
       piece(m-span*.33+k*.314,7.868*s,12.58-line*.332,.11+.095*((k+j*3+line)%2),.021,.031,chalk)
     for k in range(32):
      piece(m+.22+k*.045,7.868*s,11.01+2.41*(k*.045-.726)**2,.056,.022,.054,chalk)
    elif axis=='y' or j%4==1:
     piece(m,8.16*s,10,span,.29,3.7,ivory)
     piece(m-.7,7.995*s,8.64,1.59,.14,4.51,'674c3d')
     piece(m-.7,7.91*s,8.75,1.41,.08,4.24,wood)
     piece(m-.7,7.851*s,11.27,1.12,.048,1.43,rgb('566a6d',1))
     piece(m-.14,7.78*s,10.55,.1,.17,.13,'dbbd7d')
     piece(m+.89,7.94*s,10.54,1.31,.18,2.51,'57473b')
     for k in [-1,1]:piece(m+.89+.318*k,7.84*s,10.62,.566,.032,2.34,rgb('66838d',1))
     piece(m+.46,7.8*s,13.26,.86,.19,.353,'23585a')
    else:
     for k in [-1,0,1]:piece(m+k*span/4,8.02*s,10.04,.072,.17,3.74,ivory)
     for z in (10.47,12.84):piece(m,8.01*s,z,span,.21,.093,ivory)
  for end in [0,length]:
   header=15.08 if axis=='x' else 14.29
   piece(end,0,header,.65,16.53,.95 if original else .87,'1d353c')
   piece(end,0,header-(.06 if original else .061),.69,16.53,.059,rgb('ffdb82',13))
   piece(end,0,15.58,.67,17,.37,ivory)
   for s in [-1,1]:
    piece(end,8.18*s,7.77,.6,.75,8.14,ivory)
    piece(end,7.72*s,8.56,.74,.16,6.74,rgb('ffc66c',13))
