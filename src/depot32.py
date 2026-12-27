"""为合并版更新山海路牌和点阵屏，共用根目录的资源清单。"""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
import hashlib, os, argparse
from manifest31 import run as manifest

root=Path(__file__).resolve().parents[1]
fontdir=root/'art/fonts31'
data=root/'data'
def safe(d):
    p=d.resolve()
    if not p.is_relative_to(root) or p!=d or d.is_symlink() or d.is_junction():
        raise RuntimeError('路径包含联接或重解析点 '+str(d))
    return d
def digest(p):
    with p.open('rb') as fd:return hashlib.file_digest(fd,'sha256').digest()
def write(p,b):
    safe(p)
    if p.is_file() and p.stat().st_size==len(b) and digest(p)==hashlib.sha256(b).digest():return
    tmp=safe(p.with_suffix('.part-'+str(os.getpid())))
    with tmp.open('xb')as f:f.write(b)
    tmp.replace(p)
def font(name,n):return ImageFont.truetype(str(fontdir/name),n)
def letters(text,w,h,en=False):
    f=font('BarlowCondensed-ExtraBold.ttf'if en else 'NotoSansCJKsc-Bold.otf',220)
    panel=Image.new('L',(4000,480))
    pen=ImageDraw.Draw(panel)
    x=15
    for c in text:
        pen.text((x,0),c,255,f,stroke_width=3 if not en else 0)
        x+=f.getlength(c)+(11 if en else 24)
    panel=panel.crop(panel.getbbox())
    W,H=panel.size
    slant=.115
    panel=panel.transform((W+int(H*slant),H),Image.Transform.AFFINE,(1,slant,-H*slant,0,1,0),Image.Resampling.BICUBIC)
    return panel.resize((w,h),Image.Resampling.LANCZOS)
def displays():
    gantry=Image.new('L',(2048,2048))
    for j,(han,latin) in enumerate([('前方飞跃','AIR TIME'),('隧道入口','TUNNEL'),('漂移入弯','DRIFT'),('全力加速','BOOST'),('南湖飞车','NANHU GP'),('冲刺终点','FINISH')]):
        gantry.paste(letters(han,936,206),(25,j*256+24))
        gantry.paste(letters(latin,919,180,True),(1055,j*256+33))
    for i,c in enumerate('0123456789-'):
        w,h=(70,186) if i==1 else (100,22) if i==10 else (119,186)
        gantry.paste(letters(c,w,h,True),(8+160*i+(160-w)//2,1544+(240-h)//2))
    gantry.paste(letters('KM/H',466,170,True),(15,1831))
    write(data/'sea-gantry.bin',gantry.tobytes())
    led=Image.new('RGB',(2048,2048))
    red=(255,0,0);blue=(0,0,255);green=(0,255,0)
    for j,(han,latin) in enumerate([('南湖飞车','NANHU GP'),('向海而生','TIDAL'),('越过山巅','ASCENT'),('破风而行','SLIPSTREAM'),('山河万里','ONWARD'),('一路向前','FORWARD'),('此刻出发','LAUNCH'),('热爱无界','BEYOND')]):
        p=Image.new('RGB',(2048,256));d=ImageDraw.Draw(p)
        for m in range(0,2048,32):d.line([(m,221),(m+55,36)],(22,12,8),2)
        for side in range(2):
            for i in range(5):
                x=68+62*i+1580*side
                k=green if i<2 else red
                d.polygon([(x,51),(x+34,51),(x+95,128),(x+34,205),(x,205),(x+56,128)],k)
        d.line([(462,37),(1572,37)],(98,55,10),4)
        d.line([(462,219),(1572,219)],(98,55,10),4)
        p.paste(blue,(491,61),letters(han,562,132))
        p.paste(red,(1114,83),letters(latin,433,90,True))
        led.paste(p,(0,j*256))
    write(data/'sea-led21.bin',led.tobytes())

def deploy(check=False,quick=False):
    safe(data)
    if not check:
        displays()
    manifest(data,data/'manifest31.txt',check)

if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--check',action='store_true')
    cli.add_argument('--ui',action='store_true')
    args=cli.parse_args()
    deploy(args.check,args.ui)
