from open_fonts import face
# 生成游戏文字图集与启动图标
from PIL import Image,ImageDraw,ImageFont
import numpy as np
from scipy.ndimage import gaussian_filter
from pathlib import Path
def assets():
 im=Image.new("L",(4096,8192));draw=ImageDraw.Draw(im)
 meta=open('data/ui.txt','w',encoding='ascii')
 x=y=tall=0
 def add(key,value,sz=42,font='msyhbd.ttc',slant=0):
  nonlocal x,y,tall
  ft=face(font,sz)
  a,b,r,d=ft.getbbox(value)
  if key.startswith('d_'):b,d=ft.getbbox('0')[1::2]
  w,h=r-a+int(slant*(d-b))+4,d-b+4
  if x+w>=4096:x=0;y+=tall+8;tall=0
  canvas=Image.new('L',(w,h));ImageDraw.Draw(canvas).text((2-a,2-b),value,fill=255,font=ft)
  if slant:canvas=canvas.transform(canvas.size,Image.Transform.AFFINE,(1,slant,-slant*h,0,1,0),Image.Resampling.BICUBIC)
  im.paste(canvas,(x,y));meta.write(f'{key} {x} {y} {w} {h}\n')
  x+=w+8;tall=max(tall,h)
 add('title','驰境',164,slant=.23)
 for j,v in enumerate('0123456789.:/-+R'):add('d_'+v,v,116,'impact.ttf')
 for j,v in enumerate(['RX-7','SKYLINE GT-R','SPRINTER TRUENO','SUPRA']):add('name'+str(j),v,90,'impact.ttf',.15)
 for k,v in enumerate(['MAZDA     /     FD3S','NISSAN     /     R34','TOYOTA     /     AE86','TOYOTA     /     A80']):add('brand'+str(k),v,36,'arialbd.ttf')
 for k,v in enumerate(['13B-REW   双转子双涡轮    /    后驱','RB26DETT   直列六缸    /    四驱','4A-GE   自然吸气    /    后驱','2JZ-GTE   直列六缸    /    后驱']):add('motor'+str(k),v,35)
 for k,v in enumerate(['黄冈中学   /   南湖路校区','H U A N G G A N G     •     C I R C U I T    0 1','加速','操控','极速','竞速赛','计时赛','自由练习','3 圈    /    6 辆车','单圈    /    挑战个人纪录','不限圈数    /    单人','开始比赛','左右选车     ↑ ↓  赛制     X  车漆','车库','赛道全长    2.685 KM      /      4 处飞跃','当前圈速','最佳','名次','圈数','KM/H','挡位','氮气','准备飞跃','腾空','米','落地','重回赛道','右弯','左弯','比赛暂停','继续','重新开始','返回车库','冲线','个人新纪录','总用时','最快单圈','出发','黄冈中学','弘德尚学    笃行致远','方向辅助开','方向辅助关','背景音乐开','背景音乐关','静音','进度','计时中','单圈成绩','紧急制动','车手','再次挑战','退出游戏','排位','飞跃','纪录','外侧','内侧','转子','准备起跑','南湖路赛道','暂无纪录','起点','正在载入','切换车辆','贴近护栏','赛道复位','漂移','加速中','转速','练习中','冲刺','制动','菜单','再跑一圈','最佳圈速','第','名','音乐','音效','声音开','圈速','冲线成绩','助力','车身颜色','加速中','菜单操作']):add('t'+str(k),v,36)
 for key,label in {
 'map':'TAB   赛道总览','overview':'赛道总览','mapclose':'TAB  /  ESC     返回','jump1':'01   田径场','jump2':'02   体育馆','jump3':'03   林荫道','jump4':'04   西楼高架','line':'起点   /   终点','tour':'赛道巡览','summit':'最高处    32.3 M','mapsub':'2.685 KM      /      4 处飞跃      /      逆时针与顺时针组合弯','mapnote':'黄冈中学     •     南湖路校区','menu':'← →  选车    ↑ ↓  赛制    X  换色','s3':'漂移积分','s4':'限时闯关','mode3':'弯中连漂   /   碰墙断连','mode4':'5 个检查点   /   过门加时','level0':'Z   对手难度    /    入门','level1':'Z   对手难度    /    标准','level2':'Z   对手难度    /    专家',
 'combo':'连漂','scored':'得分已计入','driftScore':'漂移积分','maxcombo':'最高倍率','timer':'剩余时间','gate':'检查点','timeup':'时间耗尽','rush':'闯关纪录','tow':'尾流加速','add':'秒','garage2':'校庆涂装','pad':'手柄已连接','bank':'待结算','driftbest':'最高积分','keyb':'B   回看','hdr2':'HGHS   /   1904     •     DRIVE BEYOND    31',
 'wetOn':'动态倒影开','wetOff':'动态倒影关','skyRun':'黄冈中学   /   飞越六楼     •     1.036 KM',
 'circuit0':'T    切换赛道     /     南湖环线    01',
 'circuit1':'T    切换赛道     /     飞越六楼    02',
 'skySub':'1.036 KM     /     6 栋教学楼     /     4 次飞跃     /     12 面玻璃',
 'cross1':'求真  →  崇德','cross2':'崇德  →  弘毅','cross3':'佑铭  →  临湘','cross4':'临湘  →  奥德赛',
 'ahead':'领先影车','behind':'落后影车','target':'参考影车','pb':'纪录影车',
 'ghostOther':'G   参考影车','demo':'示范影车','demoCar':'G   示范影车',
 'ghost':'G   纪录影车','ghostOff':'G   影车关闭','ghostNone':'完成一圈，记录影子车','trial':'上次最佳','help10':'B            按住向后看','help11':'T   选图   ← →   切换组别   J   走线   K   镜头效果','help12':'手柄        RT / LT 油门与刹车，A 漂移，RB 氮气','help13':'手柄        Y 换视角，LB 回看，右摇杆按下复位',
 'rule3':'弯道按住空格转向    ·    1.5 秒内接漂可累加倍率','rule4':'倒计时结束前穿过下一道龙门','padmenu':'方向键  选车 / 赛制    X  换色','padgo':'A     出发','go':'ENTER    出发','back':'ESC   退出','help':'H   驾驶指南',
 'gp':'NANHU    /    GRAND PRIX','track':'黄冈中学   /   南湖路 1 号     •     2.685 KM','event':'赛事选择','game':'驰境',
 'header':'N A N H U    •    M O T O R S P O R T','keys':'W   油门      S   刹车 / 倒车      A D   转向      空格   漂移      Shift   氮气',
 'keys2':'Q   掉头    Shift   氮气喷射    C   镜头    R   复位','help0':'W / S     油门、刹车与倒车        Q  掉头','help1':'A / D      转向，也可以使用方向键',
 'help2':'空格       按住漂移，转向时补充氮气','help3':'Shift / Ctrl   释放氮气，按 O 可选释放方式','help4':'R            复位到赛道中央','help5':'C            切换远追尾、近追尾、车头',
 'help6':'F            切换转向与刹车辅助','help7':'M / V      背景音乐、全局静音','help8':'F11    全屏      E    环境      N    昼夜切换','help9':'Esc   暂停或返回      G   纪录影车开关',
 'resume':'ENTER    继续比赛','reset':'R    重开比赛','leave':'Q    返回车库','again':'ENTER    再来一局','guide':'驾驶指南','close':'H  /  ESC    关闭',
 'speed':'KM / H','record':'BEST LAP','lap':'LAP','pos':'POS','nitro':'NITRO','check':'CHECKPOINT','jump':'AIR','finish':'FINISH','start':'START',
 'gate0':'黄 冈 中 学     /     N A N H U    G P','gate1':'01    /    田 径 场     •     STADIUM','gate2':'02    /    体 育 馆     •     ARENA','gate3':'03    /    林 荫 道     •     AVENUE','gate4':'04    /    云 端     •     SKYLINE',
 'time':'TIME TRIAL','lapmode':'练习','meters':'M','phase':'计时赛','dash':'—','car':'CAR','brake':'减速','zone':'赛段','exit':'ESC   返回车库','auto':'辅助','nos':'氮气加速','version':'01     /     校园赛道','jumptext':'飞跃距离','assist':'F   驾驶辅助',
 }.items():add(key,label,34 if len(label)>14 else 44)
 for key,value in {
  'cupHot':'C    南湖锦标赛','cupBack':'C    继续锦标赛','recordHot':'L    个人纪录','optionsHot':'O    设置','padHot':'Y   锦标赛    LB   纪录    RB   设置',
  'weather3':'霓虹黑夜','weather0':'晴朗白天','weather1':'南湖阵雨','weather2':'蓝调时刻','weatherHot':'Y   天气','locked':'随赛程',
  'season':'南湖锦标赛','seasonEn':'N A N H U   /   C H A M P I O N S H I P',
  'legs':'三站联赛     •     6 位车手     •     按总分排名','ptsGuide':'各站积分    10  /  7  /  5  /  3  /  2  /  1     ·     同分比较末站名次',
  'round0':'南湖环线   /   揭幕战','round1':'飞越六楼   /   雨战','round2':'南湖环线   /   决赛','cupStart':'ENTER    开赛','cupNext':'ENTER    下一站','cupCont':'ENTER    继续赛季','cupDone':'ENTER    返回车库',
  'abandon':'R   重置赛季','sure':'再按 R 确认清空当前赛季进度','cupSelect':'← →    选车       ↑ ↓    难度',
  'cupTip':'每站结束自动存档     ·     夺冠解锁鎏金车漆','cupWin':'总冠军','cupResults':'赛季成绩','legResults':'分站成绩','cupHud':'锦标赛','award':'冠军车漆已解锁    /    车库按 X 切换','paintGold':'限定    /    鎏金',
  'field':'车手','team':'赛车','col0':'揭幕战','col1':'雨战','col2':'决赛','pointsHead':'积分','placeHead':'名次','lapUnit':'圈','roundUnit':'站','saved':'已保存','cupTime':'本站用时','champ':'生涯奖杯','medal0':'金','medal1':'银','medal2':'铜',
  'pilot0':'你','pilot1':'凌风','pilot2':'星野','pilot3':'竹影','pilot4':'白帆','pilot5':'长川',
  'diff0':'入门','diff1':'标准','diff2':'专家','out':'ESC    返回','backToHub':'Q   返回车库',
  'history':'个人纪录','histTop':'P E R S O N A L   /   L A P   B O O K','carTitle':'车辆',
  'event0':'竞速与练习','event1':'单圈计时','event2':'漂移积分','event3':'限时闯关','archiveKeys':'方向键    选择纪录         T    切换赛道','watch':'ENTER    观看回放','missing':'暂无可回放轨迹','track0':'南湖环线','track1':'飞越六楼',
  'oldScore':'仅有历史成绩','hasReplay':'可回放','replayTime':'轨迹时长','playHead':'个人回放','stopped':'已暂停','ended':'回放结束',
  'replayKeys':'空格    暂停 / 继续       ← →    跳转 5 秒       ↑ ↓    倍速       C    镜头       R    重播       Esc    返回',
  'rate0':'0.5×','rate1':'1.0×','rate2':'2.0×','sector':'计时点','gain':'快','loss':'慢','seconds':'秒',
  'tune':'游戏设置','tuneKeys':'↑ ↓    选择项目      ← →    调整      Esc    保存并返回',
  'opt0':'天气与光线','opt1':'音乐音量','opt2':'音效音量','opt3':'实时路面倒影','opt4':'个人影车','opt5':'驾驶辅助','opt6':'驾驶视角','opt7':'全屏显示','opt8':'全局静音','opt9':'建议走线    J','opt10':'镜头效果    K','opt12':'氮气释放','opt11':'极速上限','capped':'有上限','openSpeed':'无上限',
  'guideOn':'建议走线已开','guideOff':'建议走线已关','launch':'完美起步','revNow':'现在踩油门','holdGas':'保持油门','launchHelp':'最后一格亮起时踩下油门，触发完美起步',
  'on':'开','off':'关','angle0':'远追尾','angle1':'近追尾','angle2':'车头','angle3':'侧前跟拍','muteSong':'已关闭',
  'saveError':'未能写入存档，请检查目录权限','ghostOn':'影车已开启',
  'hotMenu':'← →   选车     ↑ ↓   赛制     X   换色     T   选图','hubHelp':'H   帮助        Tab   地图       Esc   退出',
  'optsGuide':'O    设置       H    驾驶指南','clipBadge':'R E P L A Y','garageLeague':'S E A S O N   /   0 1','podium':'领奖台',
  'padCup':'Y    锦标赛','padRecord':'LB    纪录','padOpt':'RB    设置',
  'continued':'进行中','stage1':'第 1 站','stage2':'第 2 站','stage3':'第 3 站',
  'viewClip':'回放','scores':'车手积分榜','finishTime':'比赛用时','fastLap':'本站最快圈','raceAgain':'ENTER    再跑一场','status':'当前赛季','filmOn':'镜头效果已开','filmOff':'镜头效果已关','total':'总成绩','classify':'赛后排名','resultSub':'N A N H U    /    R A C E   R E S U L T','timesHead':'冲线用时 / 剩余距离','myLaps':'我的单圈','bestLocal':'本场最快','carAhead':'前车','carBehind':'后车','winRace':'分站冠军','allBest':'历史最快圈','km':'KM'
 }.items():add(key,value,31 if len(value)>14 else 42)
 for i,(name,tag,tip,km,stats) in enumerate([
  ('南湖环线','经典环线','从校门出发，沿人工湖绕回西楼高架。','2.685','4 处坡顶'),
  ('飞越六楼','楼间穿梭','穿过两列教学楼，连续撞碎 12 面玻璃。','1.036','4 处断桥'),
  ('南湖狂飙','连续飞跃','选线压过箭头加速，空中穿过金环补充氮气。','2.685','13 处断桥'),
  ('凌空快线','高速双层','跨上双层高架，挑战 143 米的长距离飞跃。','2.532','7 处断桥'),
  ('九曲回廊','技术漂移','沿湖连续换向，发卡弯漂移可快速补充氮气。','2.163','4 处断桥'),
  ('双廊追光','穿楼夜赛','四次穿越教学区，撞碎 24 面玻璃，飞上北侧高架。','1.820','11 处断桥'),
  ('破风长廊','极速直线','开场连踩六块加速带，后段挑战 216 米长跳。','4.166','20 处断桥'),
  ('连跳天梯','连续飞跃','长直道接折返弯，连续对准 19 座断桥的金环。','2.832','19 处断桥'),
  ('凌云交叉','立体交叉','在双层高架之间俯冲，冲上 176 米的斜跨长桥。','2.828','16 处断桥'),
  ('凝晖破晓','广场起跑','从凝晖楼前转入东区三栋教学楼，沿人工湖加速，直冲食堂南路。','1.753','6 面玻璃'),
  ('西楼归途','西区穿楼','从南门长直道冲入佑铭楼，连跳两次，绕宿舍区回到田径场。','1.581','6 面玻璃'),
  ('凌空课间','长廊飞跃','冲破四段长廊，飞越中心广场，折返再跳 113 米。','1.980','8 面玻璃'),
  ('双翼接力','六楼连跳','南侧直道蓄速飞跃 182 米，连续击穿东西六栋楼。','1.960','12 面玻璃'),
  ('逐日彗星','三层交叉','从临湘楼飞入崇德楼，飞越 216 米断桥后俯冲回校。','3.173','7 处断桥'),
  ('八弯竞速','发卡连弯','橙线刹车，青线起漂。五个场内折返接西区三连弯。','2.431','8 个急弯'),
  ('南湖潜流','湖底加速','沿南门直道飞跃，潜入湖底，再从教学区下方冲回地面。','2.614','双隧道'),
  ('双环追光','双层交叉','两条斜线从不同深度交叉，出洞接七段飞跃和北环大弯。','2.788','双隧道'),
  ('星火回廊','广场穿行','迎着凝晖楼下潜，从北区冲向湖边，越过六处断桥。','2.256','双隧道'),
  ('穿星长廊','连续增压','隧道里连续加速，出洞起飞。北侧长直道飞越 168 米。','4.870','三隧道'),
  ('南湖水镜','玻璃潜航','潜入湖底 24 米，在鱼群下穿过弧形玻璃管，出水后飞过北区。','2.726','七连跃'),
  ('天台破窗','分层着陆','起跳时速达到 160 进二层，达到 245 进三层。对准发光窗框。','2.109','三层窗'),
  ('云端空运','空中接驳','从尾舱驶入运输机，越过南门，从机鼻冲向第二段断桥。','3.252','十二跃'),
  ('鲸落深蓝','深海远征','下潜 43 米，穿越 2.64 公里玻璃长廊。出海后飞过教学区。','4.557','深海九跃'),
  ('空降先导','荒原空运','追上运载机，飞出尾舱，在泥地上接住一次长达 169 米的飞跃。','4.069','七处飞跃'),
  ('风暴走廊','雨夜补给','在峡谷中连续切弯，沿着机场灯带冲上补给线。','4.060','九处飞跃'),
  ('云岭逆流','盘山救援','沿山洪向上爬升 152 米，越过十处塌方，冲下山脊。','4.089','十处飞跃'),('星火艺夜','科技文化艺术节','穿过光幕与星弧，从体育场飞越凝晖楼前的舞台。','3.855','十四跃')]):
  if i>=2:
   add('track'+str(i),name)
   add('page'+str(i),('黄冈中学   /   ' if i<23 or i==26 else '山河远征   /   ')+name+'     •     '+km+' KM',33)
   add('circuit'+str(i),'T    赛道选择     /     '+str(i+1).zfill(2)+'     •     '+stats,33)
   if i<5:add('fancy'+str(i-2),name+'   /   '+['揭幕战','雨战','决赛'][i-2])
   add('overview'+str(i),name+'      /      '+km+' KM      /      '+stats+'      /      蓝点为加速带'+('     ·     紫色为特殊路段' if 15<=i<19 else '     ·     紫色为特技段' if i>=19 else '     ·     粉色为楼内通道' if i>=9 else ''),32)
  add('stat'+str(i),tag+'    /    '+km+' KM    /    '+stats,29)
  add('tip'+str(i),tip,33)
 for key,value in {
  'nightCup':'追光夜赛','nightHot':'C    追光夜赛','nightKey':'N    切换黑夜','dayKey':'N    切换白天',
  'moon0':'飞越六楼   /   揭幕战','moon1':'凌空快线   /   高速战','moon2':'双廊追光   /   决赛',
  'tunnelIn':'隧道','tunnelLegend':'紫色为特殊路段    /    金色为起跳点','fireStat':'烟花','mapSpeed':'最高时速','mapFast':'最快单圈','mapMean':'最快圈均速','mapUnit':'公里 / 小时','lightKeys':'F9    互动灯屏与烟花','showOn':'灯屏与烟花开启','showOff':'灯屏与烟花关闭','mapTitle':'赛道选择','mapHeader':'H G H S    /    N A N H U     •     3 0','mapPick':'ENTER   选择赛道','mapKeys':'← →  原图 / 特技      ↑ ↓  选择赛道','mapNow':'当前',
  'mapHeight':'高度变化','mapLap':'单圈','mapJump':'飞跃','mapExit':'ESC   返回','mapAir':'空中穿环','mapBoost':'箭头加速','flightCup':'飞跃锦标赛','flightHot':'C    飞跃锦标赛',
  'ringWin':'穿环    +0.44 包','padWin':'加速带   /   PAD','padTrack':'按左摇杆选图','padChoose':'A    选择赛道','padExit':'B    返回','rise':'爬升与俯冲','padIntro':'压过箭头提速    /    空中穿环补充氮气',
 }.items():add(key,value,32 if len(value)>14 else 42)
 for i,(name,brand,motor) in enumerate([
  ('MODEL T','FORD     /     1908','直列四缸     ·     流水线推动汽车普及'),
  ('BEETLE','VOLKSWAGEN     /     TYPE 1','后置风冷水平对置     ·     大众化小车'),
  ('MINI COOPER S','MORRIS     /     1963','横置前驱     ·     小型车空间布局革新'),
  ('911 TURBO','PORSCHE     /     930','后置水平对置六缸     ·     量产涡轮经典'),
  ('F40','FERRARI     /     1987','双涡轮 V8     ·     轻量化复合材料车身'),
  ('F1','McLAREN     /     1992','自然吸气 V12     ·     碳纤维单体壳与中置驾驶席'),
  ('300 SL','MERCEDES-BENZ     /     1954','鸥翼双门     ·     直列六缸汽油直喷'),
  ('E-TYPE','JAGUAR     /     1961','长车头短车尾     ·     四轮独立悬架'),
  ('MUSTANG GT','FORD     /     1967','美式快背     ·     V8 与三段式尾灯'),
  ('MIURA','LAMBORGHINI     /     1966','横置中置 V12     ·     百叶式后机盖'),
  ('COUNTACH','LAMBORGHINI     /     1985','楔形车身     ·     纵置 V12 与高位尾翼'),
  ('SPORT QUATTRO','AUDI     /     1984','短轴距四驱     ·     拉力赛直列五缸'),
  ('787B','MAZDA     /     1991','四转子 R26B     ·     勒芒耐力赛冠军'),
  ('NSX','HONDA     /     1990','铝合金单体壳     ·     中置 V6 跑车'),
  ('IMPREZA 22B','SUBARU     /     1998','水平对置涡轮     ·     宽体与四轮驱动'),
  ('VEYRON 16.4','BUGATTI     /     2005','四涡轮 W16     ·     千匹马力量产跑车')],4):
  add('name'+str(i),name,90,'impact.ttf',.15)
  add('brand'+str(i),brand,36,'arialbd.ttf');add('motor'+str(i),motor,35)
 for key,values in [
 ('sky',['晴空','多云','阵雨','浓雾','飘雪','暴雨']),
 ('hour',['破晓','日出','正午','金色午后','日落','深夜']),
 ('season',['春季','夏季','秋季','冬季']),
 ('setting',['时段','天气','季节','校园']),
 ('skyHelp',['晴空下路面抓地稳定','云层柔化阳光','湿地制动距离增加','能见度低，留意方向牌','积雪降低抓地力','雨幕更密，入弯提前减速']),
 ('schoolRound',['凝晖破晓   /   东区','西楼归途   /   西区','凌空课间   /   决赛']),
 ('where',['黄冈中学','弘德尚学','笃行致远','南湖路','凝晖楼','求真楼','崇德楼','弘毅楼','佑铭楼','临湘楼','奥德赛楼','黄州府中学堂','中心广场','田径场','人工湖','体育馆','南门','宿舍区','学生食堂','校园大道']),
 ('extreme',['破风长廊   /   直线','连跳天梯   /   飞跃','凌云交叉   /   决赛'])]:
  for j,s in enumerate(values):add(key+str(j),s,36)
 for key,v in {'conditions':'赛道环境','envKey':'E    环境选择','envPad':'RS    环境选择','applySky':'ENTER   应用','envHelp':'↑ ↓   选择项目     ← →   调整','envClose':'ESC    取消','routeLegend':'粉色为楼内通道     /     金色为断桥起跳点','era0':'白墙旧貌','era1':'红墙新貌','eraKey0':'U    校园    /    白墙旧貌','eraKey1':'U    校园    /    红墙新貌','practiceInfo':'Z    单弯重练      X    下一弯','pCorner':'单弯练习','endBend':'弯道用时','skipRecord':'练习段不计入圈速','trainHint':'Z    进入单弯练习','uSpin':'掉头中','holdArc':'稳住弯心','peak':'本场最高时速','colPeak':'最高时速','assistOnInfo':'入弯过快时，系统会收油、刹车。','assistOnEdge':'靠近外侧护栏或出弯时帮你稳住车身。','assistOffInfo':'油门和刹车由你控制，入弯前记得减速。','assistOffEdge':'没有护栏修正，出弯时需要自己回正。','assistHint':'F   快速开关     /     起漂和转向由你控制','arcGas':'给油续漂','arcLock':'动力漂移','slideAngle':'侧滑角','degree':'°','arcCatch':'反打回正','turnHint':'松油入弯','turnWait':'离开跳台再掉头','apexLeft':'左发卡弯','apexRight':'右发卡弯','braking':'刹车','flick':'起漂','releaseGas':'稳住油门','early':'起漂过早','late':'起漂过晚','clean':'精准过弯','fastIn':'入弯过快','slowIn':'入弯偏慢','scrape':'擦碰护栏','counter':'回正出弯','wind':'松油准备','against':'逆向行驶','backGear':'倒车','charged':'氮气包已满','timed':'点按喷射','perfectGas':'落地提速','waveGas':'全力爆发','jets':'氮气喷射','saveGas':'氮气储备','toNew':'F2    新增车型','toOld':'F2    原有车型','studio':'I    近看车辆','carPrev':'←    上一辆','carNext':'下一辆    →','studioKeys':'拖动旋转   /   滚轮缩放        B E   环绕     T G   高度     X   换色     N   昼夜     R   复位','schoolCup':'校园穿梭赛','schoolKey':'C    校园穿梭赛','smashCount':'碎窗','fastSeason':'极速挑战赛','fastKey':'C    极速挑战赛','nextPage':'下一页','lastPage':'上一页','envPreview':'两代校园可自由搭配时段、天气和季节','applyPad':'A    应用','envPadClose':'B    取消'}.items():add(key,v,37)
 for key,t in {'baseTab':'原图   /   CLASSIC','airTab':'特技   /   STUNTS','airLegend':'紫色为特技段，金色为断桥','noBag':'能量不足  /  EMPTY','multiBag':'叠加  /  STACK','maxBag':'五重爆发  /  MAX','mulJet':'×','jetBlast':'氮气爆发  /  N2O','oneBag':'氮气包  +1  /  READY','tapBag':'SHIFT   /   使用一包','rbBag':'RB   /   使用一包','gainBag':'积攒氮气  /  CHARGE'}.items():add(key,t,32,slant=.095)
 for key,v in {
  'allGas':'一键全用','eachGas':'分次使用','allHint':'点一次，所有整包同时喷射。零头保留。','eachHint':'点一次用一包，连按可叠加五层推力。',
  'gasHint':'SHIFT  /  CTRL  /  RB      长按只触发一次','tapAll':'SHIFT   /   全部喷射','rbAll':'RB   /   全部喷射',
  'storyKey':'B    剧情模式   /   STORY','storySmall':'第一章     吊销的驾驶证','chapterLine':'第一章      /      01      •      南湖东站     23:17',
  'storyName':'吊销的驾驶证','storyMiss':'尾灯消失了','storyCrash':'车停在了路边',
  'prologue0':'她在南湖东站说了分手。我问，还有没有可能。','prologue1':'她隔着检票口，回了我一句话。','prologue2':'“只要你能追上高铁，我就回头。”',
  'miss0':'最后一节车厢也从桥上消失了。','miss1':'列车至少开到每小时 350 公里。','miss2':'按住油门，找准空隙再变道。','crash0':'第五次碰撞后，车再也提不起速。','crash1':'留意前车的尾灯，提前选好空车道。','crash2':'方向键配合空格，可以快速侧滑到相邻车道。',
  'storyTime':'用时与极速','storyControls':'白色 ATS-L    /    沿江高速    12.8 KM    •    R 返回存档点',
  'storyStart':'ENTER     开始追逐','storyRetry':'ENTER     重新挑战','storyLeave':'ESC    回车库',
  'storyHUD':'追逐','enRoute':'列车领先','station':'沿江高速    /    RIVERSIDE','toGate':'前方路程','checked':'进度已保存',
  'railSpeed':'列车时速','traffic':'已超车','strikes':'车况','passTitle':'贴身超车     + 氮气','openTips':'W 加速     A / D 换道     空格 + 方向 侧滑避让',
  'goal19':'穿过车流，咬住列车。五次碰撞或掉队将中断追逐。',
  'teaser0':'表针越过三百。那一刻，我当真了。','teaser1':'一扇扇亮着的窗，和我并排往前走。','teaser2':'我不知道她坐在哪一扇窗后。','teaser3':'水温表的指针，越过了最后一道红线。',
  'film0':'发动机最后响了一声，彻底报废了。','film1':'车停了。那趟列车还在往前开。','film2':'交警收走了车钥匙，拍了拍我的肩。','film3':'“兄弟，没伤着吧？来，坐下缓一缓。”',
  'film4':'那晚我被带走。后来，驾驶证被吊销，终身禁驾。','film5':'很久以后，我在失恋博物馆又见到了它。','film6':'白车沉在鱼缸底。只有气泡还在赶路。','film7':'她没有回头。后来，我也没有再追。',
  'film8':'那天离开展馆，我慢慢走回了家。','film9':'她走她的路。往后的日子，我也该好好爱自己了。',
  'gallery':'失恋博物馆   /   01     水下的白车','police':'沿江高速       /       23:19','skip19':'ENTER    下一幕','end19':'第一章    /    完'
 }.items():add(key,v,35 if key!='storyName' else 68,slant=.06)
 for i,(tag,sub) in enumerate([('PELAGIC     /     24 M','玻璃长廊  ·  水下鱼群'),('SKYLINE     /     3 F','天台断桥  ·  速度选层'),('AIRLIFT     /     53 M','驶入机腹  ·  空中接力'),('ABYSS     /     43 M','水母星海  ·  鲸鲨洄游'),('AIRLIFT','追上货机  ·  尾舱空投'),('STORM','峡谷补给  ·  激流飞跃'),('RESCUE','逆流盘山  ·  十处断桥'),('GLOW','艺节灯海  ·  十四跃')]):
  add('stunt'+str(i),tag,30,slant=.095);add('stuntInfo'+str(i),sub,29)
 for key,text in [('aquarium','水下长廊'),('jumpRoof','天台破窗'),('freight','空中接驳'),('takePlane','尾舱开启    /    驶入货舱'),('inPlane','空运中    /    准备离舱'),('offPlane','机鼻开启    /    前方断桥'),('tier0','1F     /     低于 160 KM/H'),('tier1','2F     /     160–244 KM/H'),('tier2','3F     /     245 KM/H  以上')]:add(key,text,32)
 from lines20 import opening,ending
 for key,text in [('skipScene','ENTER    跳过'),('preStation','南湖东站     /     23:17'),('signA','南 湖 东 站'),('signB','NANHUDONG   RAILWAY STATION'),('signC','03    站台    PLATFORM'),('signD','G 1217     23:18     正在检票'),('signE','请站在安全黄线以内'),('signF','南 湖 东'),('signG','失 恋 博 物 馆'),('signH','MUSEUM   OF   BROKEN   HEARTS'),('signI','01     平行线      /      PARALLELS'),('outro20','后来，我学会了好好爱自己。'),('epilogue20','第一章     /     吊销的驾驶证'),('quiet20','沿江高速    12.8 KM     •     W 加速     A / D 换道     空格 侧滑')]:
  add(key,text,44)
 for j,(_,_,_,line) in enumerate(opening+ending):add('cue'+str(j),line,45,'msyh.ttc')
 add('brand21','驰境',279,slant=.23)
 add('word21','D R I V E   B E Y O N D',50,'arialbd.ttf',.18)
 add('promise','山河万里，代代有路。',49,'msyh.ttc')
 for i,(a,b) in enumerate([('竞速出发','车库    /    27 条赛道    +    21 款赛车'),('吊销的驾驶证','第一章    /    南湖东站'),('穿过风暴','第二章    /    荒原空投'),('回家的路','第三章    /    云岭山洪'),('中国行迹','八段行程    /    山河有信')]):
  add('launch'+str(i),a,52,slant=.085);add('subtitle'+str(i),b,32)
 for i,q in enumerate(['为热爱出发，为彼此抵达。','山河万里，代代有路。','从一座校门，走向万里山河。','有人追赶时间，有人为别人争取时间。','后来的人，沿着前人的脚印走得更远。','故乡有多远，回家的路就有多长。','路是一步一步走出来的。','把风雨留在身后，把平安送到前方。','每一次抵达，都有人在等。','从一声马蹄，到一日千里。','向前走，也记得回头看。','同走一程，互相照应。']):
  add('motto'+str(i),q,36,'msyh.ttc')
 for tag,txt in {
 'lobbyHelp':'↑ ↓   选择      ENTER   出发      ESC   退出','lobbyTiny':'山 河 有 信     /     2 4','chapter2':'第二章     穿过风暴','chapter3':'第三章     回家的路',
 'fieldBack':'Q    返回首页','part1':'第二章   /   穿过风暴       01    空降先导','part2':'第二章   /   穿过风暴       02    风暴走廊','part3':'第三章   /   回家的路       01    云岭逆流',
 'goal1':'冲入货舱。空投后驾驶履带车，赶到峡口接应车队。','goal2':'把救护站急需的物资送到前线。避开橙色爆点。','goal3':'逆流上山，避开滚石和漂木，在老屋前停稳接人。',
 'introA1':'最后一班运载机已经开始滑跑。','introB1':'驾驶 M1A2 进舱，同车离机，为七号发电车开路。',
 'introA2':'峡口的路通了。雨里，只剩一盏车灯。','introB2':'把七号发电车开到救护站，给呼吸机供电。',
 'introA3':'水淹到了门框上那道一米二的刻痕。','introB3':'开皮卡回老屋，停车接上爸妈，再去安置点。',
 'goField':'ENTER    发动引擎','driveField':'W 油门    S 刹车    A D 转向    空格 漂移    SHIFT 氮气    R 复位',
 'done1':'峡口已通','done2':'救护站亮起了灯','done3':'一家人，一起到家','lost1':'未能会合','lost2':'运输中断','lost3':'救援中断',
 'endA1':'“车队收到。辛苦了，剩下这段路交给我。”','endA2':'监护仪又响了。何宁终于换下了夜班。','endA3':'安置点里，一家三口靠在一起。','endB3':'那一截门框，还能再添几笔。',
 'runAgain':'ENTER    重试本段','nextField':'ENTER    换乘运输车','again21':'ENTER    再来一次','leave21':'ESC    返回首页','holdField':'已暂停    /    ENTER 继续    R 重试    Q 返回首页',
 'waitField':'停车接上家人','safeField':'家人已上车，驶向山顶安置点','injury':'车况','avoid':'擦身而过    +    氮气','walk1':'追上尾舱','walk2':'准备空投','walk3':'穿过峡口','walk4':'送达救护站','walk5':'逆流回家','walk6':'前往安置点',
 'late21':'没赶上飞机，起步时多给油。','time21':'时间用尽，试试在直道释放氮气。','hurt21':'车辆受损，留意前方的障碍。',
 'safeLeft':'右侧危险   向左避让','safeRight':'左侧危险   向右避让','range':'距目标','tankSlide':'履带漂移','rideHome':'ESC    首页','life21':'山 河 有 信     /     中 国 行 迹','rideHelp':'← →   选择故事      ENTER   出发      ESC   返回',
 'trainHelp':'W 牵引    S 制动    空格 紧急制动    C 视角    ESC 返回','flyHelp':'W 加速    S 减速    A D 转向    E 上升    Q 下降    C 视角    ESC 返回',
 'horseHelp':'W 加速    S 减速    A D 转向    空格 冲刺    C 视角    ESC 返回','testHelp':'W 油门    S 制动    A D 转向    空格 漂移    C 视角    ESC 返回','altitude':'高度','speedup':'按住 W 加速起飞','station21':'停车进站','land21':'抵达终点    /    ENTER 再跑一次    ESC 返回'
 }.items():add(tag,txt,33,slant=.05)
 for i,v in enumerate(['驭马','马车','蒸汽动力车','蒸汽火车','绿皮火车','高速列车','直升机','运输机']):
  add('eraRide'+str(i),v,59,slant=.08)
 from lines22 import lines, scenes, cast
 for i,(s,r,t) in enumerate(lines):add('cue22'+str(i),t,37)
 for i,v in enumerate(cast):add('actor22'+str(i),v,33)
 for i,(a,b,_) in scenes.items():add('scene22'+str(i),a,42);add('slug22'+str(i),b,31)
 for key,v in {'skip22':'空格    跳过','dirt22':'深泥','pond22':'积水','rock22':'硬土','groove22':'循迹','bail22':'冲出泥潭    /    牵引恢复','steady22':'稳住方向，落地后给油','driver22':'C   切换追车视角','left22':'靠左','right22':'靠右','stop22':'踩住刹车，在门前停稳','gas22':'油门出弯    +    氮气','trailer22':'发电车    07','tent22':'河谷救护站','rest22':'云溪安置点','ramp22':'尾舱锁定','launch22':'绿灯放行','hill22':'北岭山口','night22':'云溪上游'}.items():add(key,v,35)
 from roads22 import chapters
 for i,(a,b,c,d,e,g,ls) in enumerate(chapters):
  for pre,item in zip(['area','tale','itinerary','job','hint','meter22'],[a,b,c,d,e,g]):add(pre+str(i),item,37)
  for j,item in enumerate(ls):add('roadcue'+str(3*i+j),item,34)
 for key,item in {'arrived22':'已抵达','over22':'行程中断','replay22':'ENTER   再来一次      ESC   选集','home22':'ESC   选集      C   视角      R   重开','partial22':'停留作业中','park22':'停车位置','platform22':'进入停车区，刹停','slow22':'开始制动','need22':'预计制动距离','take22':'拉起离地','score22':'平稳通过','rpm22':'锅炉缺水，未在水塔停稳','glass22':'颠簸过大，瓷器破损','stamp22':'错过红旗驿口','overrun22':'冲过停车区','timeup22':'未能及时赶到','crash22':'着陆冲击过大或偏离跑道','stall22':'失速或未能越过山脊','whistle22':'错过鸣笛道口','test22':'高速试验未达标','hover22':'未完成悬停接人','signal22':'前方道口    按空格鸣笛','red22':'旗门','bank22':'桥上慢行','depot22':'停车补水','sw22':'桃溪站    停车接人','last22':'终点站    对标准停','hq22':'低速悬停','return22':'接到伤员，医院降落','final22':'对正跑道，缓降接地','gate22':'越岭最低高度  145 米','near22':'进入下滑道','dock22':'医院','alarm22':'锅炉过压，安全阀放汽','rideTip22':'W   前进    S   制动    A D   方向    C   视角    R   重开    ESC   返回','down22':'下降率','up22':'爬升率','descent22':'目标高度','flag22':'鸣笛确认','limit22':'秒内抵达','rideTip23':'先收油减速，再缓慢下降','prose22':'虚构故事    /    沿途旁白','pause22':'P   暂停或继续','meters22':'米／秒','miles22':'公里','hp22':'装载完成','star22':'最佳时间','clear22':'已完成'}.items():add(key,item,34)
 for key,item in {'switchCard22':'←   →     选择分段','show22':'←   →     选择行程','badge22':'已抵达','cover22':'山河有信','slot22':'最快抵达','recent22':'已完成','ledger22':'旅程记录','continue22':'ENTER   出发','passenger22':'实时过场    /    中文字幕','tankCard22':'M1A2    /    空降先导','nightMenu22':'南湖东站','rainMenu22':'山口接力','waterMenu22':'云溪上游','brief22':'驾驶指引','viewKeys22':'TAB    操作与任务','backKeys22':'TAB    收起','keyX22':'M   音乐       V   静音'}.items():add(key,item,35)
 for i,(a,b) in enumerate([('站台上的一句话，成了一场追不上的告别。','夜间高速    /    避让车流'),('驾驶艾布拉姆斯进入运输机，离舱后为七号车开路。','进入尾舱    /    空投开路'),('村外只剩一盏手灯。赶在天亮前，把电送进救护站。','避开爆点    /    送达发电车'),('水淹到门框上那道刻痕了。接上爸妈，一个也不能少。','逆流上山    /    停车接人')]):
  add('coverLine'+str(i),a,38);add('coverGoal'+str(i),b,31)
 add('source22','© OpenStreetMap contributors   ·   OpenFreeMap   ·   OpenMapTiles   ·   地形  Mapzen',27)
 from signal22 import ui,lines as rescue22
 for key,val in ui.items():add(key,val,48 if key in ('launch5','mayPhase5') else 33)
 for i,(_,text) in enumerate(rescue22):add('mvoice'+str(i),text,32)
 for k,s,h in [('festTitle','科技文化艺术节',148),('festSite','黄 冈 中 学     /     HUANGGANG  HIGH  SCHOOL',60),('festTheme','弘 德 尚 学      笃 行 致 远',86),('festWalk','S P A R K     /     N I G H T    0 1',52),('end23','冲线时刻',74),('intro23','发车前夕',74),('skip23','空格    跳过镜头',32),('peak23','本场极速',39),('drive23','驰 境      /      D R I V E    B E Y O N D',42)]:add(k,s,h)
 for k,s in [('brace23','尾板释放时点按空格，缓冲着水'),('release23','空格    现在释放'),('good23','平稳着水    /    氮气补给 +2'),('late23','落点偏迟    /    调整车身'),('early23','落点偏早    /    稳住方向'),('flow23','深水段    /    迎着水流，避开漂木'),('land23','低空投送'),('first23','操舵瞄准落点，光标入金区时点按空格')]:add(k,s,37)
 from script24 import text
 for k,s in text.items():add(k,s,33)
 add('name20','NANHU S8',90,'impact.ttf',.15)
 add('brand20','NANHU     /     2026',36,'arialbd.ttf')
 add('motor20','中置 V8    /    七速双离合    /    双座赛道版',35)
 add('level3','Z   对手难度    /    极限',36)
 add('diff3','极限',36)
 add('jump458','F1    NANHU S8',36,'arialbd.ttf')
 add('help458','车库按 F1    直达 NANHU S8',36)
 add('close458','1  车头     2  车尾     3  轮组     4  发动机     5  座舱         空格  隐藏界面',36)
 # 两种 20 号车位共用界面图集，运行时只使用对应车型的五个标签。
 add('spider_name20','458 SPIDER',90,'impact.ttf',.15)
 add('spider_brand20','FERRARI     /     2011',36,'arialbd.ttf')
 add('spider_motor20','4.5 L 自然吸气 V8    /    七速双离合    /    硬顶敞篷',35)
 add('spider_jump458','F1    458 SPIDER',36,'arialbd.ttf')
 add('spider_help458','车库按 F1    直达 458 SPIDER',36)
 print('高度',y+tall);assert y+tall<=8192
 im.tobytes();Path('data/ui.bin').write_bytes(im.tobytes())
 ico=Image.new('RGBA',(256,256));d=ImageDraw.Draw(ico);d.rounded_rectangle((1,1,254,254),56,'#101826')
 for x in [20,92]:d.polygon([(x,186),(x+57,70),(x+117,70),(x+60,186)],fill='#cbff3b')

 a=np.random.default_rng(33).normal(size=(1024,1024));b=gaussian_filter(a,32,mode='wrap')
 np.clip(np.stack((128+60*a,128+33*b/b.std(),128+42*a),axis=2),0,255).astype('u1').tofile('data/grain.bin')
assets()
