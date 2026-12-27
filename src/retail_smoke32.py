"""合并程序黑盒启动验收。只向脚本创建的游戏进程发送窗口事件，所有个人档案使用全新临时路径。"""
from pathlib import Path
import ctypes as c,ctypes.wintypes as w,subprocess as sp, tempfile,os,time,hashlib,sys
root=Path(__file__).resolve().parents[1]
PROFILE_NAME='NanhuGP-Dev' if (root/'src/community.h').is_file() else 'Chijing'
base=(root/'.stage33').resolve()
user=c.WinDLL("user32",use_last_error=True)
post=user.PostMessageW;post.argtypes=[w.HWND,w.UINT,w.WPARAM,w.LPARAM];post.restype=w.BOOL
owner=user.GetWindowThreadProcessId;owner.argtypes=[w.HWND,c.POINTER(w.DWORD)]
klass=user.GetClassNameW;klass.argtypes=[w.HWND,w.LPWSTR,c.c_int]
enum=c.WINFUNCTYPE(w.BOOL,w.HWND,w.LPARAM)
def need(ok,msg):
    if not ok:raise RuntimeError(msg)
def sibling_window():
    """测试进程新建一个不可见、同类名的窗口，模拟同时运行中的开发客户端。"""
    class WC(c.Structure):
        _fields_=[('style',w.UINT),('proc',c.c_void_p),('cls',c.c_int),('wnd',c.c_int),
                  ('instance',w.HINSTANCE),('icon',w.HANDLE),('cursor',w.HANDLE),('brush',w.HANDLE),
                  ('menu',w.LPCWSTR),('name',w.LPCWSTR)]
    kernel=c.WinDLL('kernel32',use_last_error=True)
    kernel.GetModuleHandleW.restype=w.HMODULE
    module=kernel.GetModuleHandleW(None)
    wc=WC(proc=c.cast(user.DefWindowProcW,c.c_void_p),instance=module,name='NanhuGP')
    user.RegisterClassW.argtypes=[c.POINTER(WC)]
    user.UnregisterClassW.argtypes=[w.LPCWSTR,w.HINSTANCE]
    user.DestroyWindow.argtypes=[w.HWND]
    user.CreateWindowExW.restype=w.HWND
    user.CreateWindowExW.argtypes=[w.DWORD,w.LPCWSTR,w.LPCWSTR,w.DWORD,c.c_int,c.c_int,c.c_int,c.c_int,
                                   w.HWND,w.HANDLE,w.HINSTANCE,c.c_void_p]
    need(user.RegisterClassW(c.byref(wc)),'test class registration')
    sibling=user.CreateWindowExW(0,wc.name,'QA / independent client',0x80000000,0,0,1,1,None,None,module,None)
    need(sibling,'test sibling creation')
    def close():
        need(user.DestroyWindow(sibling),'test sibling cleanup')
        need(user.UnregisterClassW(wc.name,module),'test class cleanup')
    return close

def find_game(p):
    rows=[]
    @enum
    def accept(hwnd,_):
        pid=w.DWORD()
        owner(hwnd,c.byref(pid))
        if pid.value==p.pid:
            name=c.create_unicode_buffer(255)
            klass(hwnd,name,len(name));rows.append((hwnd,name.value))
        return True
    user.EnumWindows(accept,0)
    if any(x[1]=='#32770' for x in rows):
        for hwnd,name in rows:
            if name=='#32770':post(hwnd,0x10,0,0)
        raise RuntimeError('游戏弹出错误对话框')
    return next((h for h,n in rows if n in ('NanhuGP','ChijingDriveBeyond')),0)
def launch(exe,wd,home,run,ghost_case=None):
    first=run==1
    info=sp.STARTUPINFO()
    info.dwFlags|=sp.STARTF_USESHOWWINDOW;info.wShowWindow=0
    profile=home/PROFILE_NAME
    log=profile/'run.log'
    if not first:
        old=log.stat().st_mtime_ns
        need('menu presented' in log.read_text('utf8'),'first menu')
    env=dict(os.environ,LOCALAPPDATA=str(home))
    p=sp.Popen([str(exe)],cwd=wd,env=env,startupinfo=info,creationflags=sp.CREATE_NO_WINDOW)
    since=time.monotonic()
    def info_log():
        return log.read_text('utf8',errors='replace') if log.exists() else ''
    try:
        while time.monotonic()-since<120:
            need(p.poll() is None,'early exit '+str(p.returncode))
            hwnd=find_game(p)
            if hwnd and log.exists() and (first or log.stat().st_mtime_ns>old)and 'menu presented MSAA, GL 0'in info_log():break
            time.sleep(.12)
        else:raise RuntimeError('no menu within 120 s')
        print(run,'main menu GL 0, %.2fs'%(time.monotonic()-since),flush=True)
        def send(msg,key=0):
            need(p.poll()is None,'app already closed')
            pid=w.DWORD();owner(hwnd,c.byref(pid));need(pid.value==p.pid,'foreign handle')
            need(post(hwnd,msg,key,0),'event failed')
        def key(k,t=.18):
            send(0x100,k);time.sleep(.045);send(0x101,k);time.sleep(t)
        UP,DOWN,LEFT,RIGHT,ESC,OK=38,40,37,39,27,13
        if ghost_case:
            if first:
                # 同一入口再次启动必须立即返回，不能出现一个无法保存的第二窗口。
                need("profile: writer ready / primary" in info_log(),"no writer")
                before=log.read_bytes()
                close_sibling=sibling_window()
                try:
                    dup=sp.run([str(exe)],cwd=wd,env=env,startupinfo=info,
                               creationflags=sp.CREATE_NO_WINDOW,timeout=12)
                finally:
                    close_sibling()
                need(dup.returncode==0 and p.poll() is None and find_game(p)==hwnd
                     and log.read_bytes().startswith(before),"lost writer on relaunch")
                print("PASS second launch found the original writer with a second same-class window",flush=True)
            # 真实窗口和正式加载路径。保留游戏自己的设置文件和备份，跨四次重启验证。
            key(OK,.47)
            if run in (3,4):
                key(ord('O'));key(UP);key(UP);key(RIGHT);key(ESC,.41)
            key(32,.68)
            cap=int(run!=3)
            enabled=int(run!=2)
            target=16 if cap else -1
            prefix=f'race ghost / route 8 / cap {cap} / enabled {enabled} / model {target} / time '
            for _ in range(90):
                if prefix in info_log():break
                time.sleep(.12)
            race=next((l for l in info_log().splitlines() if l.startswith(prefix)),None)
            need(race,'unexpected ghost or speed class')
            print(race,flush=True)
            segment=race[len(prefix):].split(' / frames ')
            need(len(segment)==2 and abs(float(segment[0])-cap*ghost_case[0])<.001 and
                 int(segment[-1])==cap*ghost_case[1],'wrong track time or pose count')
            key(32,.46)
            if run<=2:key(ord('G'),.46)
            send(0x100,ord('W'));time.sleep(3.97);send(0x101,ord('W'))
            send(0x10);need(p.wait(timeout=20)==0,'exit ghost')
            state=(profile/'profile'/'settings.txt').read_text('utf8').split()
            need(int(state[5])==int(run!=1) and int(state[22])==cap,'ghost switch not saved')
            need('missing glyph'not in info_log() and ' failed 'not in info_log(),'ghost log warning')
            return
        if first:
            # 第一次启动，首页设置切换极速、氮气与显示项，再进入竞速的自选车库。
            key(ord('O'));key(UP);key(RIGHT);key(UP);key(LEFT)
            key(9);key(UP);key(RIGHT);key(UP);key(LEFT);key(ESC)
            key(OK);key(113);key(DOWN);key(OK);key(ord('T'))
            for _ in range(4):key(RIGHT)
            key(OK,1.45)
            key(ord('I'));key(ord('3'));key(ESC);key(ESC)
        elif run==2:
            # 第二次启动直接测试巡回模式，显式中止，不靠进度推测设置。
            key(DOWN);key(OK);key(LEFT);key(OK,1.65);key(32);key(ESC,.36);key(ord('Q'),1.75);key(ESC)
        else:
            # 正式窗口键盘事件。保持赛道，在两种模式逐辆确认，额外重启一次核对末项。
            key(OK,.48)
            if run==11:
                key(113)
                if PROFILE_NAME=='NanhuGP-Dev':
                    key(36)
                    for _ in range(20):key(DOWN,.10)
                else:key(35)
                key(OK,.35)
            if run==3:
                key(113)
                for _ in range(6):key(DOWN)
                key(OK)
            if run in (4,6,7,8,9):
                key(113);key(DOWN);key(OK)
            if run in (3,4,6,7,8,9,11):
                key(ord('I'));key(ord('2'));key(ESC)
            if run in (3,5):
                key(ord('O'));key(9)
                for _ in range(6):key(DOWN)
                key(RIGHT);key(ESC)
            if run in (3,4,6,7,8,9,11):
                key(32,4.08)
                send(0x100,ord('W'));time.sleep(1.83);key(16,.28);send(0x101,ord('W'))
                key(ESC,.35);key(ord('Q'),.55)
            key(ESC)
            if 6<=run<=10:
                key(117,1.65)  # 主页 F6，高原拉力。
                if run==10:
                    key(ord('I'));key(ESC,.35)  # 上次保存第 6 辆，再向后一辆应回到第 1 辆。
                else:
                    key(113);key(ord(str(run-3)));key(OK,.33);key(OK,1.12)
                    key(OK,3.61)
                    send(0x100,ord('W'));time.sleep(1.26);send(0x101,ord('W'))
                    key(ESC,.35);key(ord('Q'),.63)
        send(0x10);need(p.wait(timeout=20)==0,'abnormal exit')
        lines=info_log()
        records=profile/'profile'/'records'/'unlimited'
        need((records/'tour-jet-record.txt').is_file(),'quick race save not found')
        expected={3:'27',4:'28',5:'28',6:'29',7:'30',8:'31',9:'32',10:'32'}.get(run,'21')
        if 6<=run<=10:
            offroad=(profile/'profile'/'tianshan25.cfg').read_text('utf8').split()
            need('Tianshan SS' in lines and offroad[0]=='TS28' and offroad[-1]==('0' if run==10 else str(run-4)),'rally car not retained')
            print('rally',offroad,flush=True)
        if run>=11:
            expected='20' if PROFILE_NAME=='NanhuGP-Dev' else '33'
            need('NANHU S8 / GPU' in lines,'S8 mesh missing')
        if run>=3:
            fields=(records/'tour-jet-record.txt').read_text('utf8').splitlines()[0].split()
            need(fields[:2]==['GP11','33' if PROFILE_NAME=='NanhuGP-Dev' else '34'] and fields[-8]==expected,'wrong car saved')
        if run==2:
            fields=(records/'tour-orbit-record.txt').read_text('utf8').splitlines()[0].split()
            need(fields[-8]=='21' and fields[-2:]==['0','0'],'tour did not restore its own car and difficulty')
        print('\n'.join(l for l in lines.splitlines() if l.startswith(('venue ','profile:','data loaded','menu '))),flush=True)
        s=(profile/'profile'/'settings.txt').read_text('utf8').split()
        prefs=(profile/'profile'/'prefs31.txt').read_text('utf8').split()
        print('settings',s,'prefs',prefs,flush=True)
        need(s[0]=='GP04' and s[7:9]==['46',expected] and s[22]=='0' and s[24]=='0','preferences not retained')
        need(prefs[9]==('1' if run in (3,4) else '0'),'intro and finish setting changed')
        need(prefs[-3:]==['0','1','50'],'driver seat and playlist not retained')
        need('missing glyph'not in lines and ' failed 'not in lines,'log warning')
        return s,prefs
    except BaseException:
        print(info_log()[-680:],flush=True);raise
    finally:
        if p.poll()is None:p.terminate();p.wait(timeout=10)
def content(d):
    return {p.relative_to(d).as_posix():(p.stat().st_size,p.stat().st_mtime_ns) for p in d.rglob('*')if p.is_file()}
def main():
    args=sys.argv[1:]
    test_ghost='--ghost' in args
    if test_ghost:args.remove('--ghost')
    exe=Path(args[0]).resolve() if args else root/'NanhuGP.exe'
    need(exe in (base/'NanhuGP.exe',root/'NanhuGP.exe') and exe.is_file(),'only test a local game executable')
    print(exe,hashlib.sha256(exe.read_bytes()).hexdigest(),flush=True)
    base.mkdir(exist_ok=True);need(base.parent==root,'unsafe QA root')
    wd=Path(tempfile.mkdtemp(dir=base,prefix='native-'))
    home=wd/'隔离存档 测试';home.mkdir()
    source=home/PROFILE_NAME/'personal'/'profile'/'settings.txt'
    source.parent.mkdir(parents=True)
    source.write_bytes(b'GP04 0 0.7 0.9 1 1 0 8 20 0 1 0 1 0 1 0 1 0 2 0 1 1 1 1 1\n')
    original=source.read_bytes()
    def inventory():
        return ({p.name:(p.stat().st_size,p.stat().st_mtime_ns) for p in root.iterdir() if p.is_file()},
                content(root/'data'),hashlib.sha256(exe.read_bytes()).hexdigest())
    before=inventory()
    if test_ghost:
        import struct
        # 只接受在独立测试目录里通过实跑写出的那一圈。原始存档、安装目录保持不变。
        b=(base/'evidence'/'g103-sample.bin').read_bytes()
        lap=struct.unpack_from('<f',b)[0]
        count=(len(b)-20)//28
        need(.5<lap<720 and abs(count-lap*30)<3 and
             abs(struct.unpack_from('<f',b,4+28*(count-1))[0]-2828)<.1,'invalid fixture')
        track=source.parent/'records'/'limited'/'orbit-best-16.bin'
        track.parent.mkdir(parents=True);track.write_bytes(b)
        for k in range(1,5):launch(exe,wd,home,k,(lap,count))
        need(track.read_bytes()==b and source.read_bytes()==original,'changed legacy files')
        real=home/PROFILE_NAME/'profile'/'records'
        need((real/'limited'/track.name).read_bytes()==b and not (real/'unlimited'/track.name).exists(),'crossed speed classes')
        need(before==inventory(),'install directory modified')
        print('PASS ghost restart, G, limited, unlimited, limited again',str(wd),flush=True)
        return
    first=launch(exe,wd,home,1);second=launch(exe,wd,home,2)
    need(first==second,'changed after restart')
    saved=[launch(exe,wd,home,n) for n in range(3,11)]
    need(saved[1][0]==saved[2][0] and saved[-1][0]==saved[-2][0],'last car lost on restart')
    s8=launch(exe,wd,home,11)
    need(s8==launch(exe,wd,home,12),'S8 not retained after restart')
    print('PASS S8 from F2, showroom, race, restart',flush=True)
    need(before==inventory(),'install directory modified')
    need(list(wd.iterdir())==[home] and source.read_bytes()==original,'legacy profile modified')
    need((home/PROFILE_NAME/'merged-v33.done').exists(),'import incomplete')
    print('PASS twelve launches, quick race, animation settings, restarts, all six rally cars, four classics in both modes, tour, isolation',str(wd),flush=True)
if __name__=='__main__':main()
