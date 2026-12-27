from open_fonts import face
# 校园赛事专用标识。依照凝晖楼的六层窗格、伸展两翼和中央挑檐绘制图案。
from PIL import Image,ImageDraw,ImageFont
from pathlib import Path
im=Image.new('RGBA',(4096,2944))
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
for i,name in enumerate(['黄 冈 中 学','弘 德 尚 学','笃 行 致 远','南 湖 路  1  号','凝 晖 楼','求 真 楼','崇 德 楼','弘 毅 楼','佑 铭 楼','临 湘 楼','奥 德 赛 楼','黄 州 府 中 学 堂','中 心 广 场','田 径 场','人 工 湖','体 育 馆','南 门','校 园 超 市','学 生 食 堂','黄 高  •  1904']):
 tile(i);bg=[navy,red,paper,navy][i%4];ink=red if bg==paper else paper
 d.rectangle((0,0,1024,128),fill=bg)
 d.rectangle((0,0,9,128),fill=gold);school(164,22,ink)
 txt(562,60,name,58 if len(name)<=9 else 48,ink,'simkai.ttf')
 d.rectangle((801,29,803,98),fill=ink);txt(909,43,'HGHS',45,ink,'impact.ttf');txt(908,94,'EST.  1904',23,ink,'arialbd.ttf')
 send(i)
for i,s in enumerate(['弘德','尚学','笃行','致远']):
 tile(20+i);d.rectangle((0,0,1023,127),fill=[red,navy,sky,red][i])
 txt(113,59,'0'+str(i+1),86,gold,'impact.ttf');stripe(222,gold)
 txt(496,54,s[0]+'    '+s[1],86,paper,'simkai.ttf');school(846,25,paper);send(20+i)
for i,s in enumerate(['黄 冈 中 学','弘 德 尚 学     笃 行 致 远','南 湖 路    /    1904','奥德赛楼     临湘楼     佑铭楼','求真楼     崇德楼     弘毅楼','凝 晖 楼','黄 州 府 中 学 堂','弘 德','尚 学','笃 行','致 远']):
 tile(24+i);txt(512,55,s,92 if i==0 or i>=7 else 62,paper,'simkai.ttf');send(24+i)
for i in range(5):
 tile(36+i);d.rectangle((0,0,1023,127),fill=navy)
 stripe(58,red);school(252,21,paper)
 txt(614,47,['黄 冈 中 学','弘 德    /    田 径 场','尚 学    /    体 育 馆','笃 行    /    林 荫 道','致 远    /    西 楼 高 架'][i],55 if i==0 else 37,paper,'simkai.ttf')
 txt(612,99,'N A N H U    G P      /      1 9 0 4',18,gold,'arialbd.ttf')
 txt(919,58,'0'+str(i) if i else 'HG',72,mint,'impact.ttf');send(36+i)
def number(i,label,retro=False):
 tile(i)
 fill='#30251c' if retro else '#164c7a'
 fg='#ffdd8c' if retro else '#e8f4fe'
 d.rounded_rectangle((9,4,1014,122),radius=15,fill=fill,outline=fg,width=4)
 txt(512,59,label,112,fg,'arialbd.ttf')
 send(i)
for i,label in enumerate(['HG · 1904','HG · 0034','HG · 0086','HG · 0080']):
 number(i+41,label)
for i in range(4):
 tile(i+45)
 txt(512,59,'0'+str(i+1)+'   /   '+['弘 德','尚 学','笃 行','致 远'][i],90,gold,'msyhbd.ttc');send(i+45)
# 四种双面赛旗横向存储，绘制时沿旗杆旋转
for i,name in enumerate(['黄冈中学','弘德尚学','笃行致远','南湖赛道']):
 tile(i+50);banner=Image.new('RGBA',(128,1024),[red,navy,red,sky][i]);d=ImageDraw.Draw(banner)
 d.rectangle((0,8,127,19),fill=gold);d.rectangle((0,987,127,1012),fill=gold)
 txt(64,88,'HG',69,paper,'impact.ttf');txt(64,161,'1904',36,gold,'arialbd.ttf')
 for j,letter in enumerate(name):txt(64,288+j*180,letter,97,paper,'simkai.ttf')
 panel=banner.transpose(Image.Transpose.ROTATE_90);send(i+50)
for i,name in enumerate(['黄 冈 中 学','东 区   /   弘 毅 楼','南 门   /   南 湖 路','西 区   /   奥 德 赛 楼','高 架   /   归 途']):
 tile(54+i);d.rectangle((0,0,1023,127),fill=navy);stripe(58,red);school(252,21,paper)
 txt(609,49,name,40,paper,'simkai.ttf');txt(609,99,'S K Y    R U N     /     1 9 0 4',18,gold,'arialbd.ttf')
 txt(919,58,'0'+str(i) if i else 'HG',72,mint,'impact.ttf');send(54+i)
for i,name in enumerate(['南 湖 狂 飙','凌 空 快 线','九 曲 回 廊','双 廊 追 光','破 风 长 廊','连 跳 天 梯','凌 云 交 叉','凝 晖 破 晓','西 楼 归 途','凌 空 课 间','双 翼 接 力','逐 日 彗 星','八 弯 竞 速','南 湖 潜 流','双 环 追 光','星 火 回 廊','穿 星 长 廊']):
 tile(59+i);d.rectangle((0,0,1023,127),fill=navy)
 tone=['#40ffcb','#58cbff','#ff9843','#81f5ff','#ffe43d','#4affad','#c684ff','#ffd369','#7df9d3','#8ee8ff','#ff7456','#90ff42','#ffad42','#30eaff','#f875d8','#ffb940','#5cffe4'][i];stripe(58,tone);school(252,21,paper)
 txt(610,45,name,51,paper,'msyhbd.ttc');txt(609,99,'N A N H U   /   '+['R U S H','S K Y','D R I F T','P U L S E','M A C H','C H A I N','O R B I T','P L A Z A','W E S T','H A L L','R E L A Y','C O M E T','A P E X','L A K E','T W I N','G L O W','B O L T'][i],20,tone,'arialbd.ttf')
 txt(919,58,str(i+3).zfill(2),72,tone,'impact.ttf');send(59+i if i<7 else 72+i-7 if i<13 else [90,91,35,49][i-13])
for i,year in enumerate([1908,1938,1963,1975,1987,1992]):
 number(i+66,'HG · '+str(year),i<3)
for index,name,color in [(78,'刹 车    /    BRAKE','#ffb565'),(79,'起 漂    /    DRIFT','#58fff4')]:
 tile(index)
 txt(512,64,name,86,color,'msyhbd.ttc')
 send(index)
for i,year in enumerate([1954,1961,1967,1966,1985,1984,1991,1990,1998,2005]):
 number(80+i,'HG · '+str(year),i<4)
Path('data/signs.bin').write_bytes(im.tobytes())
