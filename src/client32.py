"""构建唯一的 Windows 客户端。共用 data，链接与校验成功以后才更新 NanhuGP.exe。"""
from pathlib import Path
import argparse
import hashlib
import os
import subprocess as sp
import sys
import manifest31

root=Path(__file__).resolve().parents[1]
work=root/'.stage33'
target=root/'NanhuGP.exe'
data=root/'data'

def call(*args):
    print('>',*map(str,args),flush=True)
    sp.run(list(map(str,args)),cwd=root,check=True)

def safe(p):
    if p.resolve()!=p or not p.is_relative_to(root) or p.is_symlink() or p.is_junction():
        raise RuntimeError('路径包含目录联接或符号链接 '+str(p))
    return p

def certify(exe):
    if not safe(exe).is_file() or exe.stat().st_size<650000:
        raise RuntimeError('找不到有效的游戏程序')
    sp.run([str(exe),'--check-data'],cwd=root,check=True,timeout=300,creationflags=sp.CREATE_NO_WINDOW)
    print('OK',exe,hashlib.sha256(exe.read_bytes()).hexdigest(),flush=True)

def build(args):
    os.chdir(root)
    safe(work).mkdir(exist_ok=True)
    safe(data)
    stage=safe(work/target.name)
    packaged=manifest31.load(data/manifest31.NAME)
    if args.check:
        certify(stage if args.stage else target)
        return
    if not args.fast:
        from type31 import make
        from depot32 import write
        ink=safe(work/('ink33-'+str(os.getpid())+'.bin'))
        if ink.exists():raise RuntimeError('构建临时文件被占用')
        try:
            make(ink)
            write(data/'ink33.bin',ink.read_bytes())
        finally:
            ink.unlink(missing_ok=True)
        manifest31.run(data,data/manifest31.NAME,False)
    else:
        files=manifest31.inventory(data)
        if packaged.keys()!=files.keys() or any(p.stat().st_size!=packaged[k][0] for k,p in files.items()):
            raise RuntimeError('资源条目变化，请去掉 --fast 后重试')
    if args.data_only:return
    name='client-'+str(os.getpid())
    rc=safe(work/(name+'.o'))
    temp=safe(work/(name+'.exe'))
    if rc.exists() or temp.exists():raise RuntimeError('构建临时文件被占用')
    try:
        call('windres','--codepage=65001','src/client32.rc','-O','coff','-o',rc)
        call('g++','src/main.cpp',rc,'-std=c++17','-O3','-s','-static','-mwindows',
             '-fno-ident','-ffunction-sections','-fdata-sections','-Wl,--gc-sections,--no-insert-timestamp',
             '-o',temp,'-lgdi32','-lopengl32','-lwinmm','-pthread')
        certify(temp)
        os.replace(temp,stage if args.stage else safe(target))
    finally:
        rc.unlink(missing_ok=True)
        temp.unlink(missing_ok=True)
    print('已生成',stage if args.stage else target)
if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--check',action='store_true',help='只验证现有程序与资源')
    ap.add_argument('--fast',action='store_true',help='复用现有字库与资源清单，仍执行全量校验')
    ap.add_argument('--data-only',action='store_true',help='只更新字库与清单')
    ap.add_argument('--stage',action='store_true',help='在工作区临时目录验证后等待实机测试')
    build(ap.parse_args())
