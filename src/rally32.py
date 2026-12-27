"""驰境发行候选版 · 高原拉力工坊。

在此目录运行 python -X utf8 src/rally32.py。只写 .stage32/rally 下的六个已知数据文件。
保留运行时二进制接口和尺寸。没有网络、旧模型、地图、旧图集或操作系统字体依赖。
源与许可记录见 rally32.md。
"""
from pathlib import Path
import argparse
import hashlib
import os
import struct
import tempfile

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from scipy.ndimage import gaussian_filter, map_coordinates

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / '.stage32' / 'rally'
FONTS = ROOT / 'art' / 'fonts31'
SOIL = '13b6bf76c8576254e08aa35cd5a8d2e2e079d309e867a9ccee980f2c81ae95eb'
SIZES = {
    'basin26.bin': 2048 * 1536 * 2,
    'livery25.bin': 1024 * 512 * 4,
    'brush26.bin': 1024 * 1024 * 4,
    'gravel25.bin': 1024 * 1024 * 4,
    'soil26.bin': 2048 * 2048 * 4,
    'r5-25.bin': None,
}


def digest(raw):
    return hashlib.sha256(raw).hexdigest()


def check(name: str, raw: bytes):
    expected = SIZES[name]
    if expected and len(raw) != expected:
        raise ValueError(f'{name} 尺寸错误')
    if name == 'r5-25.bin':
        offset = 0
        counts = []
        while offset < len(raw):
            n, = struct.unpack_from('<I', raw, offset)
            if not n or n % 4 or n > 2_000_000 or offset + 4 + n * 20 > len(raw):
                raise ValueError(f'车模部件截断 {offset}')
            offset += 4
            xyz = np.ndarray((n, 3), '<f4', raw, offset, (20, 4))
            if not np.isfinite(xyz).all() or np.abs(xyz).max() > 2.6:
                raise ValueError(f'车模尺寸错误 {offset}')
            counts.append(n//4)
            offset += n * 20
        if len(counts) != 4 or min(counts) < 32:
            raise ValueError(f'车模部件错误 {counts}')
        print('车身 / 车轮 / 车窗 / 制动钳  面数', *counts)
    if name == 'soil26.bin' and digest(raw) != SOIL:
        raise ValueError('CC0 源材质不符，详见 src/rally32.md')


def install(name: str, raw: bytes):
    check(name, raw)
    target = OUT / name
    if target.is_symlink() or target.resolve().parent != OUT:
        raise ValueError(target)
    if target.exists() and digest(target.read_bytes()) == digest(raw):
        return
    temp = None
    try:
        with tempfile.NamedTemporaryFile(dir=OUT, delete=False) as f:
            temp = Path(f.name)
            f.write(raw)
            f.flush()
            os.fsync(f.fileno())
        os.replace(temp, target)
    finally:
        if temp is not None:
            temp.unlink(missing_ok=True)


def lettering():
    # 上半幅对应侧门，下半幅对应顶部门楣及后风窗。Alpha 留给玻璃反射。
    page = Image.new('RGBA', (2048, 1024))
    pen = ImageDraw.Draw(page)
    white, gold = '#f7f4e9', '#ffc248'

    def text(x, y, s, h, color, face='BarlowCondensed-BlackItalic.ttf'):
        f = ImageFont.truetype(str(FONTS / face), h*2)
        pen.text((x*2, y*2), s, font=f, fill=color, anchor='lt')

    def stripe(x, y, w, h, color):
        pen.polygon([(2*xx, 2*yy) for xx, yy in
                     [(x, y), (x+w, y), (x+w-.3*h, y+h), (x-.3*h, y+h)]], fill=color)

    for y in (0, 256):
        stripe(94, y+33, 17, 188, '#e94326')
        stripe(120, y+33, 7, 188, white)
        text(146, y+38, '17', 229, gold)
    text(411, 44, '逐 沙', 112, white, 'NotoSansCJKsc-Bold.otf')
    text(420, 177, 'SAND RUN   /   FOUR WHEEL DRIVE', 45, white)
    for i in range(4):
        stripe(870+i*27, 44, 18, 94, '#d4452b' if i == 0 else gold)
    text(408, 300, '山 海 同 行', 102, white, 'NotoSansCJKsc-Bold.otf')
    text(418, 425, 'HIGH COUNTRY     /     RALLY', 53, gold)
    return page.resize((1024, 512), Image.Resampling.LANCZOS).tobytes()


def massif():
    # 不加载地图。经扭曲的棱脊分形加侧向支流，竖向以 0.25 m 量化。
    # 横向比例和赛道附近削平逻辑见 basin26.h。仅表示虚构的山脉起伏。
    rng = np.random.default_rng(32909)
    y, x = np.indices((1536, 2048), dtype=np.float32)

    def field(w, u=x, v=y):
        r = rng.normal(0, .78, (72, 72)).astype('f')
        return map_coordinates(r, [v / w, u / w], order=3, mode='grid-wrap')

    u = x + field(176)*66 + field(39)*9 + field(11)*1.45
    v = y + field(111)*33 + field(28)*4 + field(7)*.85
    long = np.abs(np.sin(.0138 * v + .0028*u + .53*field(165)))
    spur = np.abs(np.cos(.0173 * u - .0038*v + .47*field(133)))
    relief = (1-long)*.69 + .32*spur
    detail = 0
    for wavelength, power in [(93, .237), (44, .121), (17, .067), (8, .029), (4, .014)]:
        detail += power*(.61-np.minimum(1.38, np.abs(field(wavelength, u, v))))
    drainage = np.abs(np.sin(u*.0359 + v*.0113 - .31*field(67)))
    gully = np.maximum(0, 1-drainage*3.2)**2
    h = np.clip(2460 + (relief + detail - .066*gully)*1430 + field(228)*104, 2350, 4210)
    return np.rint(h*4).astype('<u2').tobytes()


def grit():
    # 青灰砾石和细沙。红绿为可平铺切线扰动，蓝为反照率，透明度通道控制面积起伏。
    rng = np.random.default_rng(3209)
    n = 1024
    sand = rng.normal(0, 1, (n,n)).astype('f')

    def blur(s):
        t = gaussian_filter(sand, s, mode='wrap')
        return t/t.std()

    sample = Image.new('F', (n+48, n+48))
    pen = ImageDraw.Draw(sample)
    for i in range(13500):
        x, y = rng.uniform(24, n+24, 2)
        a = np.arange(6)*np.pi/3 + rng.uniform(-.45, .45)
        r = min(13., 1+rng.exponential(1.48)) * rng.uniform(.68, 1.32, 6)
        pts = np.stack([np.cos(a)*r+x, .79*np.sin(a)*r+y], axis=1)
        shade = float(rng.uniform(-.45,.79))
        # 邻格镜像复用同一石块形状，避免重复贴图边出现线缝。
        for i in ([0, n] if x < 44 else [0, -n] if x > n+4 else [0]):
            for j in ([0, n] if y < 44 else [0, -n] if y > n+4 else [0]):
                pen.polygon([tuple(p) for p in pts + [i,j]], shade)
    gravel = np.asarray(sample)[24:-24,24:-24]
    base = sand*.15 + blur(1.2)*.235 + blur(3.4)*.139 + blur(14)*.115 + gravel*.97
    z = gaussian_filter(base, .65, mode='wrap')
    dx,dy = [(np.roll(z,-1,c)-np.roll(z,1,c))*.72 for c in (1,0)]
    t = np.stack([dx+.5,dy+.5,.5+.45*base,.5+blur(24)*.18], axis=-1)
    return np.clip(t*255, 0, 255).astype('u1').tobytes()


def clumps():
    # 4 类草簇。带弧度的叶、穗轴和稀疏芒须保持透明间隙。
    rng = np.random.default_rng(32247)
    result = Image.new('RGBA',(2048,2048))
    for kind, tint in enumerate(([103,140,76],[198,155,91],[193,187,132],[129,138,86])):
        page = Image.new('RGBA',(1024,1024))
        pen = ImageDraw.Draw(page)
        for k in range((14, 11, 12, 15)[kind]):
            cx, cy = rng.uniform(178,850), rng.uniform(917,992)
            height = rng.uniform(250,736) if kind != 1 else rng.uniform(438,810)
            for z in range((61, 38, 45, 53)[kind]):
                x = cx + rng.normal(0,36)
                w = float(rng.uniform(1.8,6.2))
                reed = kind in (1,2) and z%13 == 0
                h = height*(1.08 if reed else rng.uniform(.36, .96))
                reach = min(992,max(32,x+rng.normal(0,113)+13)) - x
                shade = rng.uniform(.66,1.32)
                bend = rng.uniform(-.12,.12)*h
                prev = (x,cy)
                for j in range(1,10):
                    t = j/9
                    p = x + reach*t**1.39 + bend*t*(1-t), cy - h*(1-(1-t)**1.18)
                    rgb = tuple(int(min(255,c*shade*(.41+.74*t))) for c in tint)
                    pen.line([prev,p],fill=rgb+(255,),width=max(1,int(w*(1-.74*t))))
                    prev = p
                if reed:
                    px, py = prev
                    sign = 1 if reach>0 else -1
                    pen.line([prev,(px+sign*8,py-44)],(224,192,134,255),width=5)
                    for k in range(6):
                        pen.line([(px+sign*k,py-k*5),(px+(-1)**k*12,py-k*5-29)],(207,187,136,235),width=2)
        result.paste(page,(1024*(kind%2),1024*(kind//2)))
    return result.resize((1024,1024),Image.Resampling.LANCZOS).tobytes()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true', help='只读校验已生成资源')
    parser.add_argument('--part', choices=['vehicle','world'], help='单独重烘指定部分')
    opts = parser.parse_args()
    if OUT.resolve() != OUT or OUT.is_symlink():
        raise ValueError('构建目录不允许符号链接或联接点')
    if not opts.check:
        OUT.mkdir(parents=True, exist_ok=True)
        if opts.part != 'vehicle':
            # 仅复用经过审核和散列核对的四层 CC0 土壤图集。
            install('soil26.bin', (ROOT/'data'/'soil26.bin').read_bytes())
            install('basin26.bin', massif())
            install('brush26.bin', clumps())
            install('gravel25.bin', grit())
        if opts.part != 'world':
            from rally32_car import build
            install('livery25.bin', lettering())
            install('r5-25.bin', build())
    for name in SIZES:
        if opts.part is not None and (opts.part == 'vehicle') != (name in ('livery25.bin','r5-25.bin')):
            continue
        raw = (OUT / name).read_bytes()
        check(name,raw)
        print(name, len(raw), digest(raw))
    if opts.check and {x.name for x in OUT.iterdir()} != set(SIZES):
        raise ValueError('输出包含额外文件，禁止将未核验的目录复制到安装包')


if __name__ == '__main__':
    main()
