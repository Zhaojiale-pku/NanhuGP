"""按原始米制控制点、校园网格和立面重新生成 24 条赛道的几何与光照。"""
import hashlib
import lzma
import os
from pathlib import Path
import struct
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor, as_completed

import numpy as np
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools import probes

ROOT = Path(__file__).resolve().parents[1]
SRC, ASSETS, DATA, STAGE = (ROOT/k for k in ('src','assets','data','.stage33'))
sys.path.insert(0, str(SRC))
from depot32 import write, safe

NAMES = dict(enumerate('base fly rush jet turn pulse mach chain orbit plaza dorm hall relay comet switch lake twin glow bolt reef tower cargo abyss'.split()))
NAMES[26]='lantern'
LIGHT=ASSETS/'light'

def run(*args, log=None):
    env=dict(os.environ, OPENBLAS_NUM_THREADS='1', MKL_NUM_THREADS='1', OMP_NUM_THREADS='1')
    subprocess.run(list(map(str,args)), cwd=ROOT, env=env, stdout=log, stderr=subprocess.STDOUT, check=True)

def prefix(k):
    return '' if not k else NAMES[k]+'-'

def shade(k, scene):
    """只在顶点完全相同的情况下将原版 18 向顶点遮蔽附回场景。"""
    source=LIGHT/(NAMES[k]+'.ao.xz')
    if not source.is_file():return False
    cache=lzma.decompress(source.read_bytes())
    data=bytearray(scene.read_bytes())
    if hashlib.sha256(data).digest()!=cache[:32]:
        return False
    pos=0
    start=32
    while pos<len(data):
        n=struct.unpack_from('<I',data,pos)[0]
        if not n or n%3 or pos+28+20*n>len(data) or start+n>len(cache):
            raise ValueError('场景缓存损坏 '+str(k))
        np.ndarray(n,np.uint8,data,pos+43,(20,))[:]=np.frombuffer(cache,dtype='u1',count=n,offset=start)
        start+=n
        pos+=28+n*20
    if start!=len(cache):raise ValueError('多余的顶点遮蔽数据')
    write(scene,data)
    return True

def unpack_probe(k, n):
    white, red = probes.decode(LIGHT, prefix(k), n)
    write(DATA/(prefix(k)+'probes.bin'), white)
    write(DATA/(prefix(k)+'red-probes.bin'), red)

def map_files(k):
    names=['route.bin','campus.bin','sun.bin','height.bin','probes.bin','red-probes.bin']
    if k>=2:names+=['layout.txt']
    if k==5 or 9<=k<15:names+=['windows.txt']
    if k>=15:names+=['show.txt']
    return [DATA/(prefix(k)+name) for name in names]

def signature():
    common=['bake','track','courses','grove','campus_run','pulse','special20','lantern23',
            'underpass','ocean21','overdrive','teaching','portals']
    paths=[SRC/(s+'.py') for s in common]+[SRC/'light.cpp',SRC/'plants.txt',SRC/'campus.raw',DATA/'twigs.bin',Path(__file__)]
    h=hashlib.sha256()
    for f in paths:h.update(f.read_bytes())
    return h

def one(k, stamp, exact, rebuild):
    t=time.monotonic()
    name=NAMES[k]
    scene=DATA/(prefix(k)+'campus.bin')
    outputs=map_files(k)
    h=stamp.copy()
    for inp in (LIGHT/(name+'.ao.xz'), *probes.paths(LIGHT, prefix(k))):
        if inp.is_file():h.update(inp.read_bytes())
    stamp_file=safe(STAGE/(name+'.cache'))
    def fingerprint():
        return h.hexdigest()+'\n'+'\n'.join(f'{p.name} {p.stat().st_size} {p.stat().st_mtime_ns}' for p in outputs)
    if not rebuild and not exact and stamp_file.is_file() and all(p.is_file() for p in outputs) and stamp_file.read_text('utf8')==fingerprint():
        return f'{k:02d} {name} 已是最新'
    stamp_file.unlink(missing_ok=True)
    log=safe(STAGE/('campus-'+name+'.log'))
    with log.open('wb') as f:
        try:
            for tool in ('track','bake'):
                run(sys.executable,'-X','utf8','-u',SRC/(tool+'.py'),'--map', k,log=f)
            count=(DATA/(prefix(k)+'route.bin')).stat().st_size//32
            unpack_probe(k, min(336,(count+9)//10))
            cache=not exact and shade(k,scene)
            cmd=[STAGE/'light.exe']
            if k:cmd.append('--fly' if k==1 else name)
            if cache:cmd.append('--depth-only')
            run(*cmd,log=f)
        except Exception as e:
            raise RuntimeError(f'第 {k} 图生成失败。详见 {log}') from e
    if not all(p.is_file() and p.stat().st_size for p in outputs):
        raise RuntimeError(f'第 {k} 图缺少输出，详见 {log}')
    write(stamp_file,fingerprint().encode('utf8'))
    return f'{k:02d} {name} {time.monotonic()-t:.1f} 秒 / {"复用顶点遮蔽" if cache else "重算顶点遮蔽"}'

def cook(jobs=2, maps=None, exact=False, rebuild=False):
    for folder in (DATA,STAGE):safe(folder).mkdir(exist_ok=True)
    write(SRC/'campus.raw',lzma.decompress((ASSETS/'campus/campus.raw.xz').read_bytes()))
    write(SRC/'plants.txt',(ASSETS/'campus/plants.txt').read_bytes())
    if rebuild or not (DATA/'twigs.bin').exists() or (SRC/'grove.py').stat().st_mtime_ns>(DATA/'twigs.bin').stat().st_mtime_ns:
        run(sys.executable,'-X','utf8',SRC/'grove.py')
    run('g++','-std=c++17','-O3','-static',SRC/'light.cpp','-o',STAGE/'light.exe')
    stamp=signature()
    queue=list(NAMES if maps is None else dict.fromkeys(maps))
    if not set(queue)<=NAMES.keys():raise ValueError('未找到这张校园地图')
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        pending=[pool.submit(one,k,stamp,exact,rebuild) for k in queue]
        try:
            for i,task in enumerate(as_completed(pending),1):
                print(f'[{i}/{len(queue)}]',task.result(),flush=True)
        except BaseException:
            for task in pending:task.cancel()
            raise
if __name__=='__main__':
    cook()
