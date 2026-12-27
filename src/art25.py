from open_fonts import face
"""拉力模式独立字库、车贴及碎石纹理。"""
from pathlib import Path
import numpy as np,random
from scipy.ndimage import gaussian_filter as gf
from PIL import Image, ImageDraw, ImageFont
rng=np.random.default_rng(258)
font=lambda s,n='msyhbd.ttc': face(n,s)
items={
'launch6':'天山拉力','subtitle6':'巴音布鲁克　F6','ryName':'巴音布鲁克','ryOver':'天山拉力锦标赛    /    TIANSHAN  RALLY',
'rySub':'封闭砂石赛段    ·    单车计时    ·    图形路书','ryR5':'疾岚  R5    /    1.6T    ·    四驱    ·    五速序列式',
'ryStage0':'九曲西岸','ryStage1':'风口达坂','ryStage2':'落日长坡','rySeries':'三赛段联赛','rySingle':'单段挑战',
'ryDesc0':'河谷快弯，飞坡之后的窄桥要留出刹车距离。','ryDesc1':'沿山脊爬升，连续发卡弯。重刹，转向，再给油。','ryDesc2':'一路下坡，别让落日和最后的飞坡骗了你。',
'ryHow':'方向键  选赛段      T  轮胎      N  氮气模式      G  影车','ryKeys':'W  加速     S  刹车     A D  转向     空格  手刹     C  视角     B  回望     Shift  喷氮',
'ryEnter':'ENTER     发车','ryEsc':'ESC    回首页','ryStart':'发车倒计时','ryGo':'出发','ryTeam':'西风车队    /    17','ryFinish':'冲线','rySS':'特别赛段','ryT0':'紧密砂石胎','ryT1':'开放花纹胎','ryTire0':'硬地抓地更强','ryTire1':'松石和积水更稳',
'ryNOS0':'N   分次喷射','ryNOS1':'N   一键全喷','ryGhost0':'影车关','ryGhost1':'影车开','ryKm':'公里','ryM':'米','ryNotes':'路书   /   数字越小，弯越急','ryHp':'车况','ryGear':'挡','ryBreak':'减速','ryLift':'收油','ryStay':'稳住','ryHot':'重刹','ryTake':'前方','ryNow':'当前','ryThen':'接','ryClock':'赛段时间','rySplit':'分段','ryLimit':'路肩    /    减速回线','ryPenalty':'罚时','ryWet':'涉水','ryLoose':'浮石','ryDry':'砂石','ryBridge':'桥面','ryJump':'腾空','ryPB':'个人最佳','ryTotal':'累计时间','ryResult':'赛段完成','ryEnd':'全程完赛','ryGold':'刷新个人纪录','ryNext':'ENTER  继续','ryEndKeys':'R   重跑本段       ESC   选赛段       Q   回首页','ryPause':'比赛暂停','ryUnpause':'ESC  继续       R  重新发车       Q  回首页',
'ryTop':'最高时速','ryAir':'最大离地','ryPace':'原始用时','rySum':'含罚时','ryLap':'全程最佳','ryRush':'奔向山口','ryMenu':'F6    /    拉力赛','ryIntro':'山口没有捷径。','ryIntro2':'认准弯心，出弯全喷。','ryWin':'冲线以后，山路还在。','ryMap':'路书    /    PACE NOTES','ryP':'P  暂停','ryBad':'偏离赛道','ryCar':'尘土与风','ryPts':'通过计时点'}
items.update({'ryVersion':'天 山 拉 力     /     2 9','ryFilm':'F   精彩回放','ryFilmOn':'本场回放     /     ENTER  返回','ryRank':'暂列','ryWin1':'总冠军','ryWin2':'亚军','ryWin3':'季军','ryTarget':'领跑成绩','ryVs':'对领跑车','ryVsPB':'对个人最佳','ryChamp':'冠军目标    09:00.44','ryLapText':'三车争冠   /   按总用时排名','ryH1':'认准弯心，出弯全喷。','ryH2':'风大，掉头弯别贪。','ryH3':'最后一段。看路，别看表。'})
items.update({'ryStage3':'天山纵贯','ryLong':'长距离挑战','ryDesc3':'八段悬崖，九座飞坡。越过分水岭，沿湖冲刺。','ryS4':'SS  04','ryH4':'翻过山口，沿湖冲刺。','ryLongKey':'按住 B   回望扬尘     /     个人最佳','ryHill':'高程剖面     /     26.86 KM','ryRegion0':'西岸草场','ryRegion1':'驼背山道','ryRegion2':'分水岭','ryRegion3':'落石峡谷','ryRegion4':'高湖长堤','ryRegion5':'冲积扇','ryView':'按住 B   回望扬尘'})
items.update({'rySelect27':'临崖练习     /     1 – 8  选段      0  全程','ryNoPB':'分段练习，不计入全程纪录','ryPractice':'临崖练习','ryFull27':'全程挑战','ryCliffL':'左侧临崖','ryCliffR':'右侧临崖','ryExit27':'出口','ryPick27':'练习完成'})
for j,t in enumerate(['红砂峡','冰湖上坡','分水岭','碎石垭口','北坡回转','峡谷出口','水库弯道','金岸长坡']):items['ryCut'+str(j)]=t
items.update({'ryBoost':'氮气','ryReady':'Shift   一键全喷','ryOne':'Shift   分次喷射','ryRB':'RB   喷射','ryEarn':'漂移 · 飞跃 · 回充','ryCharging':'氮气回充','ryFive':'五重爆发','ryBurn':'喷射中','ryOut':'赛车退赛','ryRoll':'失控','ryRetry28':'Esc  后按 R 重跑本段     /     Q 返回首页','ryCharge28':'漂移和飞跃落地可补充氮气'})
for i,t in enumerate(['准备','出发']+[d+str(n) for d in ('左','右')for n in range(1,7)]+['飞坡','窄桥','涉水','终点','左发卡','右发卡','乱石']):items['ryB'+str(i)]=t
for j in range(1,4):items['ryS'+str(j)]='SS  0'+str(j)
items.update({'rySeparate29':'两档纪录独立保存','ryDetail29':'圈速、极速、平均时速与影车随档位切换','ryPolicy29':'同一场比赛使用两档，不计入纪录','ryMixed29':'本场混用两档，不计入纪录','ryRestart29':'重跑即可按当前档位计入纪录','ryLegacy29':'旧版成绩未标注档位，已保留原文件','ryCupBack29':'返回联赛'})
im=Image.new('L',(2048,2048));meta=[];x=y=h=0
for k,t in items.items():
 f=font(90 if k in ['ryName','ryEnd','ryResult','ryGo']else 54 if k.startswith(('ryStage','ryB')) else 35)
 l,b,r,d=f.getbbox(t);w=r-l+6;m=d-b+6
 if x+w>=2048:x=0;y+=h+8;h=0
 ImageDraw.Draw(im).text((x+3-l,y+3-b),t,fill=255,font=f)
 meta.append(f'{k} {x} {y} {w} {m}');x+=w+8;h=max(h,m)
print('atlas',y+h);assert y+h<=2048
Path('data/ridge25.txt').write_text('\n'.join(meta),'ascii')
Path('data/ridge25.bin').write_bytes(im.tobytes())
# 车侧门号与尾门车贴
im=Image.new('RGBA',(1024,512));d=ImageDraw.Draw(im)
for p,t,z,c in [((144,29),'17',175,'#ffcd18'),((432,22),'南 湖 飞 车',98,'white'),((478,168),'WEST WIND    /    RALLY',36,'white'),((28,267),'西 风 车 队',92,'white'),((646,261),'17',166,'#ffbd19'),((32,414),'DRIVE  BEYOND    •    MOTORSPORT',34,'#e7e0d2')]:
 d.text(p,t,fill=c,font=font(z))
Path('data/livery25.bin').write_bytes(im.tobytes())
# 物理长度 3.8 m 的砾石小样，RGB 保存切线导数和反照率，A 是疏密
n=1024
p=rng.normal(size=(n,n))
def field(s):
 a=gf(p,s,mode='wrap');return a/a.std()
stone=Image.new('F',(n,n));d=ImageDraw.Draw(stone)
for j in range(16600):
 x,y=rng.uniform(0,n,2);r=min(13,1+rng.exponential(1.33));d.polygon([(x+r*np.cos(t)*rng.uniform(.6,1.3),y+.8*r*np.sin(t))for t in np.arange(.12,6.3,1.08)],float(rng.uniform(-.4,.9)))
stones=np.array(stone)
low=field(27);base=.18*p+.21*field(1.4)+.14*field(3.8)+.13*field(13)+.86*stones
z=gf(base,.66,mode='wrap');dy,dx=np.gradient(z)
t=np.stack([.5+dx*1.45,.5+dy*1.45,.5+.42*base,.5+low*.16],axis=2)
Path('data/gravel25.bin').write_bytes(np.uint8(np.clip(t*255,0,255)).tobytes())
