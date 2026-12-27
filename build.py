"""南湖飞车 Windows x64 构建入口。首次生成素材、编译并校验，之后可仅更新代码。"""
from __future__ import annotations

import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT/'src'))

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--jobs',type=int,default=2,choices=range(1,7),help='同时生成的地图数，内存较小时选 1')
    parser.add_argument('--exact-ao',action='store_true',help='重新烘焙每个方向的顶点遮蔽')
    parser.add_argument('--rebuild',action='store_true',help='无视本地地图缓存，重新生成几何')
    parser.add_argument('--maps',type=int,nargs='+',help='已有完整资源时，仅更新指定的校园地图编号，例如 4 8 26')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--code-only',action='store_true',help='已构建过的项目，更新游戏代码与字库')
    mode.add_argument('--assets-only',action='store_true',help='只烘焙 data，不生成 exe')
    mode.add_argument('--check',action='store_true',help='校验现有游戏文件与资源')
    opt=parser.parse_args()
    if os.name!='nt' or sys.maxsize<2**32 or sys.version_info<(3,12):
        parser.error('需要 64 位 Windows 和 Python 3.12 或更新版本，推荐 3.13')
    os.chdir(ROOT)
    if not (ROOT/'src/community.h').is_file():parser.error('缺少协作仓库标识')
    if not opt.check:
        for tool in ('g++','windres'):
            if not shutil.which(tool):parser.error('找不到 '+tool+'，请按 README 将 MinGW-w64 工具目录加入 PATH')
    if (opt.check or opt.code_only) and (opt.maps or opt.rebuild or opt.exact_ao):
        parser.error('资源烘焙参数不能与仅验证或仅编译一起使用')
    from tools import assets
    from tools.campus import DATA, NAMES
    from manifest31 import NAME, inventory
    if opt.check or opt.code_only:
        assets.verify()
        assets.prepare_root()
        if not (DATA/NAME).is_file() or set(inventory(DATA))!=assets.required():
            parser.error('本地资源不完整，请先运行 python -X utf8 build.py')
        if opt.code_only:assets.finish()
    else:
        if opt.maps and not (DATA/NAME).is_file():parser.error('首次构建需要先生成全部资源')
        if opt.maps and not set(opt.maps)<=NAMES.keys():parser.error('支持校园地图编号 0 到 22 以及 26')
        assets.all_assets(opt.jobs,opt.maps,opt.exact_ao,opt.rebuild)
    if not opt.assets_only:
        subprocess.run([sys.executable,'-X','utf8','-u','src/client32.py','--check' if opt.check else '--fast'],cwd=ROOT,check=True)
        print('就绪',ROOT/'NanhuGP.exe')

if __name__=='__main__':
    main()
