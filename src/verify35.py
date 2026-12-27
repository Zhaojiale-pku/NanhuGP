"""在项目内编译诊断程序，按指定场景直接运行。完成或出错时都清理本次测试程序。"""
import argparse
import hashlib
import os
import re
from pathlib import Path
import subprocess as sp
from client32 import call, root, work, safe

cases = {
    'modes': ('--modes', 'three modes OK'),
    'legacy': ('--legacy', 'old library OK'),
    'ghost-rally': ('--ghost-rally', 'ghost SS OK'),
    'ghost': ('--ghost-screen', 'ghost screen OK'),
    'ghost-video': ('--ghost-motion', 'ghost video OK'),
    'finish-ref': ('--finish-ref', 'paint verification OK ref36-'),
    'finish': ('--finish-check', 'paint verification OK now36-'),
    'roads': ('--merge-roads', 'TEST END --merge-roads'),
    'cups': ('--merge-cups', 'TEST END --merge-cups'),
    'stories': ('--merge-stories', 'TEST END --merge-stories'),
    'film': ('--film', 'film101 OK'),
    'video': ('--film-video', 'video101 OK'),
    'fleet': ('--finish-fleet', 'paint verification OK fleet102-'),
    'boost': ('--merge-boost', 'TEST END --merge-boost'),
    'journeys': ('--merge-journeys', 'TEST END --merge-journeys'),
    'input': ('--input', 'input verification OK'),
    'season': ('--season plain', 'season test OK'),
    'rally': ('--merge-rally', 'TEST END --merge-rally'),
    'rally-road': ('--merge-rally-road', 'TEST END --merge-rally-road'),
    'allcars': ('--merge-garage', 'TEST END --merge-garage'),
    'garage': ('--merge', 'TEST END --merge /'),
}

def preview(exe, args, info, encoder):
    """只有显式要求 video 时调用用户指定的本地 FFmpeg，客户端和正常测试没有此依赖。"""
    version = re.search(r'#define NANHU_VERSION "(\d+\.\d+\.\d+)"',
                        (root/'src/product.h').read_text('utf8'))[1]
    name = ('Ghost-' if args == '--ghost-motion' else 'NanhuGP-') + version + '.mp4'
    output = safe(work/'evidence'/name)
    pending = safe(output.with_name('record-%d.mp4' % os.getpid()))
    if pending.exists():
        raise FileExistsError(pending)
    flags = dict(cwd=root, startupinfo=info, creationflags=sp.CREATE_NO_WINDOW)
    try:
        with sp.Popen([str(exe), *args.split()], stdout=sp.PIPE, **flags) as client:
            try:
                sp.run([str(encoder), '-nostdin', '-v', 'error', '-n', '-f', 'rawvideo',
                        '-pixel_format', 'rgb24', '-video_size', '1600x900', '-framerate', '30',
                        '-i', 'pipe:0', '-vf', 'vflip,scale=1280:720:flags=lanczos', '-an',
                        '-c:v', 'libx264', '-threads', '5', '-maxrate', '6200k', '-bufsize', '9000k',
                        '-preset', 'medium', '-crf', '21', '-pix_fmt', 'yuv420p', '-movflags',
                        '+faststart', str(pending)], stdin=client.stdout, timeout=550, check=True, **flags)
                code = client.wait(timeout=15)
            finally:
                if client.poll() is None:
                    client.terminate()
        if code or not pending.is_file() or pending.stat().st_size < 100000:
            raise RuntimeError('实机画面采集失败，检查 run.log')
        os.replace(pending, output)
        print('录像', output, output.stat().st_size, flush=True)
        return sp.CompletedProcess(client.args, code)
    finally:
        pending.unlink(missing_ok=True)


def verify_ghost_frames(case):
    """对同一时刻的开关帧做差，车身区不含仪表、文字或小地图。"""
    def rgb(name):
        raw=safe(work/'evidence'/('g103-'+name+'.ppm')).read_bytes()
        header=b'P6\n1600 900\n255\n'
        if not raw.startswith(header) or len(raw)!=len(header)+1600*900*3:
            raise ValueError('错误的实机画幅 '+name)
        return memoryview(raw)[len(header):]
    def count(name, rect, minimum):
        a,b=rgb(name),rgb(name+'-off')
        x0,y0,x1,y1=rect
        n=0
        for y in range(y0,y1):
            for i in range((1600*y+x0)*3,(1600*y+x1)*3,3):
                if a[i+2]-a[i]<=40 or a[i+1]-a[i]<=35:continue
                if abs(a[i]-b[i])>30 or abs(a[i+1]-b[i+1])>30 or abs(a[i+2]-b[i+2])>30:n+=1
        print('青色目标变化像素',name,rect,n,flush=True)
        if n<minimum:raise RuntimeError(name+' 影车或定位标记不可见')
    if case=='ghost-rally':
        for name in ('ss-count','ss-near','ss-overlap'):count(name,(560,320,1040,660),700)
    elif case=='ghost':
        for name in ('near','outside','nose','night','lookback',*('seat'+str(i) for i in range(21,27))):
            count(name,(460,240,1160,528),800)
        count('live',(470,262,1170,499),80)
        count('mirror',(922,55,1536,280),180)
        for name in ('overlap','exact'):count(name,(483,255,1130,660),230)
        count('far',(48,545,343,813),110)

def verify(names, encoder=None):
    if any(k.endswith('video') for k in names) and (not encoder or not encoder.is_file() or not encoder.name.lower().startswith('ffmpeg')):
        raise ValueError('请用 --encoder 指定本地 FFmpeg 的路径')
    safe(work).mkdir(exist_ok=True)
    if not safe(root/'data'/'manifest31.txt').is_file():
        raise RuntimeError('找不到资源清单')
    log = safe(work/'run.log')
    for folder in ('src', 'evidence'):
        safe(work/folder).mkdir(exist_ok=True)
    exe = safe(work/f'diagnostic-{os.getpid()}.exe')
    if exe.exists():
        raise FileExistsError(exe)
    info = sp.STARTUPINFO()
    info.dwFlags |= sp.STARTF_USESHOWWINDOW
    info.wShowWindow = sp.SW_HIDE
    try:
        call('g++', 'src/main.cpp', '-std=c++17', '-DCHIJING_DIAGNOSTICS', '-O1',
             '-g0', '-static', '-o', exe, '-lgdi32', '-lopengl32', '-lwinmm', '-pthread')
        digest = hashlib.sha256(safe(exe).read_bytes()).hexdigest()
        print('本地编译', digest, flush=True)
        for key in names:
            args, mark = cases[key]
            if hashlib.sha256(safe(exe).read_bytes()).hexdigest() != digest:
                raise RuntimeError('测试程序发生变化，停止本批验证')
            print('开始验证', key, flush=True)
            last = log.stat().st_mtime_ns if log.exists() else None
            # 仅运行本次编译的测试程序。通过标准子进程接口传参，直接检查退出码和隔离日志。
            if key.endswith('video'):
                child = preview(exe, args, info, encoder.resolve())
            else:
                child = sp.run([str(exe), *args.split()], cwd=root, startupinfo=info,
                               creationflags=sp.CREATE_NO_WINDOW, timeout=360, check=False)
            lines = log.read_text('utf-8', errors='replace') if log.is_file() else ''
            if not lines or log.stat().st_mtime_ns == last:
                raise RuntimeError(key+' 没有生成诊断日志')
            safe(work/f'validate-{key}.log').write_text(lines, encoding='utf-8')
            print(*lines.splitlines()[-3:], sep='\n', flush=True)
            child.check_returncode()
            verify_ghost_frames(key)
            if mark not in lines:
                raise RuntimeError(key+' 未跑到预期终点')
    finally:
        safe(exe).unlink(missing_ok=True)

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('cases', nargs='+', choices=cases)
    parser.add_argument('--encoder', type=Path, help='仅采集实机预览需要，指定本机 ffmpeg.exe')
    options = parser.parse_args()
    verify(options.cases, options.encoder)
