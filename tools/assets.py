"""离线资源入口。只从明确文件清单展开，不访问网络、桌面、用户照片或外部游戏目录。"""
from __future__ import annotations

import argparse
import hashlib
import lzma
from pathlib import Path
import sys
import time
import re
import shutil
from concurrent.futures import ThreadPoolExecutor

from PIL import Image

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/'src'))
sys.path.insert(0, str(ROOT))
from depot32 import write, displays, safe
from tools.campus import ASSETS, SRC, DATA, STAGE, run, NAMES, map_files, cook
from manifest31 import inventory, NAME, run as manifest
import type31
from tools import garage, aid_signs

INDEX=ROOT/'assets.sha256'
SUBDIRS=('cars','terrain','roads','sound','story','relief','station')
SCRIPTS={
    'art': 'ui.bin ui.txt grain.bin',
    'art25': 'ridge25.txt ridge25.bin livery25.bin gravel25.bin',
    'signs':'signs.bin',
    'stunt_signs':'stunt-signs.bin',
    'renewal':'renewal.bin renewal-hall.bin renewal-comet.bin',
    'epochs22':'epochs22.bin',
    'landmarks22':'landmarks22.bin',
    'cargo21':'freighter.bin',
    'coachwork':'garage.bin clearcoat20.bin',
    'pulse18':'signal.pcm',
    'works_art':' '.join('wrap-'+str(i)+'.bin' for i in [29,30,31,32,16,9,15,7,2,1,3,18])
}
EXTRAS='map-credits.txt normal.bin surface.bin sea-gantry.bin gantry.bin sea-led21.bin led21.bin twigs.bin ink33.bin'.split()
def inventory_inputs():
    for base in (ASSETS,ROOT/'art'/'fonts31'):
        for file in sorted(safe(base).rglob('*')):
            safe(file)
            if file.is_dir():continue
            if not file.is_file() or not re.fullmatch(r'[A-Za-z0-9_.-]+',file.name) or file.suffix not in ('.txt','.xz','.jpg','.png','.ttf','.otf'):
                raise ValueError('不支持的资源路径 '+str(file))
            if not 0<file.stat().st_size<=48*1024**2:raise ValueError('输入资源大小越界 '+str(file))
            yield file

def verify(update=False):
    files=list(inventory_inputs())
    lines=[]
    for f in files:
        # 文本在 Git 索引中使用 LF，首次提交前的 Windows 工作树可能仍为 CRLF。
        if f.suffix=='.txt':
            digest=hashlib.sha256(f.read_bytes().replace(b'\r\n',b'\n')).hexdigest()
        else:
            with f.open('rb') as fp:
                digest=hashlib.file_digest(fp,'sha256').hexdigest()
        lines.append(f'{digest}  {f.relative_to(ROOT).as_posix()}\n')
    text=''.join(lines)
    if update:write(INDEX,text.encode('utf8'))
    else:
        old=INDEX.read_text('utf8')
        if text!=old:
            changes=sorted(set(old.splitlines()) ^ set(text.splitlines()))
            raise ValueError('资源与清单不匹配 '+str([line[66:] for line in changes[:8]])+
                             '。请先检查文件完整性。主动编辑素材后可运行 python tools/assets.py --index')
    print('素材清单通过',len(files),'项',flush=True)

def to_data():
    result={}
    for folder in SUBDIRS:
        for p in sorted((ASSETS/folder).iterdir()):
            if p.suffix in ('.png','.jpg'):continue
            name=p.stem if p.suffix=='.xz' else p.name
            if name in result or not re.fullmatch(r'[a-z0-9-]+\.(?:bin|pcm|txt)',name):
                raise ValueError('目标文件错误 '+name)
            result[name]=p
    return result

def expand():
    for name,p in to_data().items():
        if p.suffix=='.xz':
            with lzma.open(p,'rb') as f:
                raw=f.read(128*1024**2+1)
            if not 0<len(raw)<=128*1024**2:raise ValueError(p)
        else:raw=p.read_bytes()
        if re.fullmatch(r'survey22-\d+\.bin', name):
            # 高程和地图地物分别许可、分别储存，组装顺序与实机读取顺序一致。
            with lzma.open(ASSETS/'osm'/(name+'.xz'), 'rb') as overlay:
                objects = overlay.read((32 << 20) + 1)
            if not 0 < len(objects) <= 32 << 20:
                raise ValueError('地物数据长度错误 '+name)
            raw += objects
        if name in aid_signs.SITES:
            raw = aid_signs.build(name, raw)
        write(DATA/name,raw)
    write(DATA/'map-credits.txt', (ASSETS/'osm/NOTICE.txt').read_bytes())
    for name,mode in [('surface','RGBA'),('normal','LA')]:
        out=Image.new(mode,(4096,4096))
        for j in range(4):
            with Image.open(ASSETS/'terrain'/f'{name}-{j}.png') as tile:
                if tile.size!=(2048,2048) or tile.mode!=mode:raise ValueError('贴图格式错误 '+name)
                out.paste(tile,(j%2*2048,j//2*2048))
        write(DATA/(name+'.bin'),out.tobytes())

def render(name):
    now=time.monotonic()
    path=safe(STAGE/(name+'.log'))
    with path.open('wb') as log:
        try:
            run(sys.executable,'-X','utf8','-u',SRC/(name+'.py'),log=log)
            if name=='coachwork':
                garage.assemble()
                run('g++','-std=c++17','-O3','-static',SRC/'paint20.cpp','-o',STAGE/'paint20.exe',log=log)
                run(STAGE/'paint20.exe',log=log)
            if name=='works_art':
                for output in SCRIPTS[name].split():write(DATA/output,(STAGE/output).read_bytes())
        except Exception as e:
            raise RuntimeError('生成失败，详见 '+str(path)) from e
    print(f'  {name}  {time.monotonic()-now:.1f} 秒',flush=True)

def decals():
    displays()
    for name in ('gantry.bin','led21.bin'):write(DATA/name,(DATA/('sea-'+name)).read_bytes())

def required():
    result=set(to_data())|set(EXTRAS)|{f'card22-{i}.bin' for i in range(13)}
    for outputs in SCRIPTS.values():result.update(outputs.split())
    for k in NAMES:result.update(p.name for p in map_files(k))
    return result

def prepare_root():
    if not (SRC/'community.h').is_file():raise RuntimeError('需要在协作仓库中生成资源')
    for d in (STAGE, DATA):safe(d).mkdir(exist_ok=True)
    # 首次克隆时 data 尚未填充。完整清单只在至少有一项资源时有效。
    if not any(p.name!=NAME for p in DATA.iterdir()):return
    extra=inventory(DATA).keys()-required()
    if extra:raise RuntimeError('data 中发现非构建文件，请单独保管后再继续 '+str(sorted(extra)[:5]))

def finish():
    type31.make(DATA/'ink33.bin')
    files=set(inventory(DATA))
    diff=files^required()
    if diff:raise RuntimeError('构建条目不一致 '+str(sorted(diff)))
    manifest(DATA, DATA/NAME, False)

def all_assets(jobs, maps=None, exact=False, rebuild=False):
    verify()
    prepare_root()
    now=time.monotonic()
    if maps is None:
        available=shutil.disk_usage(ROOT).free+sum(p.stat().st_size for p in DATA.iterdir() if p.is_file())
        if available<13*(1024**3):raise ValueError('首次构建请预留至少 13 GiB 空间')
        print('正在展开车辆、地形与剧情资源',flush=True)
        expand()
        print('正在制作车贴、场景、仪表与文字',flush=True)
        with ThreadPoolExecutor(max_workers=jobs) as pool:
            list(pool.map(render,SCRIPTS))
        decals()
    cook(jobs,maps,exact,rebuild)
    finish()
    print(f'资源就绪，用时 {time.monotonic()-now:.1f} 秒',flush=True)

if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--index',action='store_true',help='核对并更新美术输入清单，提交前须检查差异')
    args=cli.parse_args()
    verify(args.index)
