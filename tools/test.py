"""Windows 上的无窗口回归。所有写入限于临时测试根，旧记录由用例即时合成。"""
from __future__ import annotations

import argparse
from pathlib import Path
import secrets
import shutil
import subprocess
import sys
import tempfile

ROOT=Path(__file__).resolve().parents[1]
STAGE=ROOT/'.stage33'

def call(args,wd,record=None):
    print('>',*args,flush=True)
    if record:
        with record.open('wb') as out:
            subprocess.run(args,cwd=wd,stdout=out,check=True,timeout=900)
    else:subprocess.run(args,cwd=wd,check=True,timeout=900)

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--extended',action='store_true',help='跨车辆和赛道实跑，需已生成完整资源')
    parser.add_argument('--routes-only',action='store_true',help='在空目录先生成测试用的赛道路径，适用于持续集成')
    parser.add_argument('--s8',action='store_true',help='单独验证南湖 S8，43 条赛道各跑两档极速')
    opts=parser.parse_args()
    if sum([opts.s8,opts.extended,opts.routes_only])>1:parser.error('每次只选一种测试范围')
    STAGE.mkdir(exist_ok=True)
    if STAGE.resolve()!=STAGE or STAGE.is_junction():raise RuntimeError('需要普通临时目录')
    with tempfile.TemporaryDirectory(dir=STAGE,prefix='smoke-') as temp:
        work=Path(temp)
        (work/'.stage33').mkdir()
        (work/'data').mkdir()
        if opts.routes_only:
            # save() 会检查基础赛道路由，8 号赛道负责实跑。两份都用正式脚本生成。
            for k in ('0','8'):
                call([sys.executable,'-X','utf8',str(ROOT/'src/track.py'),'--map',k],work,work/('track-'+k+'.log'))
        else:
            for pattern in ('*route.bin','*layout.txt','*show.txt','*windows.txt'):
                for source in (ROOT/'data').glob(pattern):
                    shutil.copyfile(source,work/'data'/source.name)
        if not (work/'data/orbit-route.bin').is_file():parser.error('请先构建游戏，或仅运行 --routes-only')
        def binary(unit):
            path=work/(unit+'.exe')
            call(['g++','-std=c++17','-O1','-g0','-static','src/'+unit+'.cpp','-o',str(path),
                  '-lgdi32','-lopengl32','-lwinmm','-pthread'], ROOT)
            return str(path)
        token=str(secrets.randbelow(10**12)+10000)
        storage=binary('storage104_test')
        for op in ('write','read','fault'):call([storage,op,token],work)
        call([binary('import33_test')],work/'.stage33')
        if opts.s8:
            report=STAGE/'sprints-s8.csv'
            call([binary('sprint35_test'),'--s8'],work,report)
            print(len(report.read_bytes().splitlines())-1,'组 S8 驾驶回归',report)
        if opts.extended:
            speed=binary('sprint35_test')
            for i,params in enumerate(([],['--works'],['--rally-rest'])):
                report=STAGE/f'sprints-{i}.csv'
                call([speed,*params],work,report)
                print(len(report.read_bytes().splitlines())-1,'组驾驶回归',report)
    print('PASS 跨进程读档、影车分档、受损恢复和旧版导入')
if __name__=='__main__':main()
