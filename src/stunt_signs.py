from open_fonts import face
# 校园赛事专用标识。依照凝晖楼的六层窗格、伸展两翼和中央挑檐绘制图案。
from PIL import Image,ImageDraw,ImageFont
from pathlib import Path
im=Image.new('RGBA',(1024,512))
navy='#112644';red='#b52330';paper='#fff6df';gold='#f4cf7c';sky='#316b87';mint='#d2fc49'
def tile(i):
 global panel,d
 panel=Image.new('RGBA',(1024,128));d=ImageDraw.Draw(panel)
def send(i):im.paste(panel,(i%4*1024,i//4*128))
def txt(x,y,t,sz,c=paper,font='msyhbd.ttc',anchor='mm'):
 f=face(font,sz)
 d.text((x,y),t,font=f,fill=c,anchor=anchor)
def school(x,y,c):
 for s in [-1,1]:
  def box(a,b,h,k):
   a,kx=sorted((x+a*s,x+h*s));d.rectangle((a,y+b,kx,y+k),fill=c)
  box(0,2,42,6);box(0,11,31,14);box(0,77,125,80)
  for xx in [8,18,29]:box(xx,11,xx+2,76)
  for h in range(19,70,10):box(0,h,30,h+2)
  for j in range(7):
   u=j*13+33;v=21+int((j-3)**2*.42)
   box(u,v,u+2,76);box(u-1,v-2,u+15,v)
   for h in range(30,72,8):box(u,h,u+13,h+1)
  box(33,73,124,75)
def stripe(x,c):
 for t in [0,18,36]:d.polygon([(x+t,10),(x+t+10,10),(x+t-22,118),(x+t-32,118)],fill=c)

for j,(name,code,tone) in enumerate([('南 湖 水 镜','P E L A G I C','#58eaff'),('天 台 破 窗','S K Y L I N E','#ffb14a'),('云 端 空 运','A I R L I F T','#afa1ff'),('鲸 落 深 蓝','A B Y S S','#52efc8')]):
 tile(j);d.rectangle((0,0,1023,127),fill=navy);stripe(58,tone);school(252,21,paper)
 txt(610,45,name,51,paper);txt(609,99,'N A N H U    /    '+code,20,tone,'arialbd.ttf')
 txt(919,58,str(20+j),72,tone,'impact.ttf');im.paste(panel,(0,j*128))
Path('data/stunt-signs.bin').write_bytes(im.tobytes())
