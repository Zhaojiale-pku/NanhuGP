"""将已构建的协作版原样打为单个 Windows 免安装包。不会联网或上传。"""
from __future__ import annotations

import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

import assets
from manifest31 import NAME, digest, inventory, load

ROOT = assets.ROOT
DATA = ROOT / 'data'
EXE = ROOT / 'NanhuGP.exe'
HOME = 'https://github.com/Zhaojiale-pku/NanhuGP'
OUTPUT = 'NanhuGP-Windows-x64.7z'
NOTICES = (
    'LICENSE', 'AUTHORS.md', 'THIRD_PARTY.md', 'docs/play.md', 'docs/terrain.md',
    'docs/images/handbook.jpg', 'docs/images/chapters.jpg',
    'assets/osm/NOTICE.txt', 'assets/sound/music-credit.txt', 'assets/sound/salute-credit.txt',
    'licenses/MakeHuman-CC0.txt', 'licenses/OFL-Barlow.txt',
    'licenses/OFL-BarlowCondensed.txt', 'licenses/OFL-Noto.txt', 'licenses/three-MIT.txt',
)
RUNTIME = (
    'gcc-libs/COPYING3', 'gcc-libs/COPYING.LIB', 'gcc-libs/COPYING.RUNTIME',
    'crt/COPYING', 'crt/COPYING.MinGW-w64-runtime.txt', 'crt/COPYING.MinGW-w64.txt',
    'libwinpthread/COPYING',
)


def welcome(version):
    return f"""南湖飞车   NANHU GP   {version}   /   Windows x64
开发者 Jiale Zhao
{HOME}

欢迎回到黄高！建议先开一圈「凝晖破晓」，再试试「星火艺夜」。

一、开始游戏

请先把整个压缩包解压到一个新文件夹，再双击 NanhuGP.exe。
保留程序旁边的 data 文件夹。无需安装游戏、Python、编译器或 Blender。
需要 64 位 Windows 和支持 OpenGL 4.0 兼容模式的显卡驱动。
若压缩包里只看见 build.py 和 src，请到下方发布页获取 {OUTPUT}。
{HOME}/releases/tag/v{version}

二、跑第一圈

回车进入，Esc 返回或暂停，首页 H 打开驾驶指南，O 打开设置。
竞技车库中 F2 选车，T 选图，E 选天气，U 切换校园，G 切换影车。
W 加速，S 刹车或倒车，A / D 转向，空格漂移，Shift 使用氮气。
C 切换视角，Q 掉头，F11 切换全屏。拉力赛中可按 F2 更换拉力赛车。
极速有上限和无上限分开计时。先在同一赛道、同一档位跑完有效圈，再挑战自己的影车。

三、更新与存档

游戏会把个人进度存在当前用户的 %LOCALAPPDATA%\\NanhuGP-Dev 目录。
受限时可能改用用户目录下的 Saved Games\\NanhuGP-Dev。备份前请先退出游戏。
更新时将新版本完整解压到一个新文件夹，不要把新旧 data 混在一起。

四、关于作品

这是怀念高中校园的个人作品。场景和故事经过艺术加工，部分剧情仍较粗糙。
游戏使用 AI 辅助编程、美术与文字创作，部分配乐由 AI 生成。
安全提示　含虚拟竞速、追车、飞跃和灾害救援场景。请勿在校园或公共道路上模仿危险驾驶。
遇到险情，请听从现场专业人员指引。

欢迎免费游玩与非商业协作。商业使用请先取得 Jiale Zhao 的书面许可。
项目许可、第三方署名及运行库声明随附在 Docs 中。地图数据 © OpenStreetMap contributors，
按 ODbL 1.0 单独提供，详见 data/map-credits.txt 和 https://www.openstreetmap.org/copyright 。
编译使用 MinGW-w64 与 GCC。相关条款见 Docs/runtime，独立许可不受项目非商业条款限制。
源码与完整制作记录见 {HOME}/tree/v{version}
反馈和交流可来 {HOME}/discussions
合作请加 QQ 2725325807 或发邮件到 2725325807@qq.com，请注明来意。
"""


def require_dir(folder):
    if folder.resolve() != folder or folder.is_junction() or folder.is_symlink():
        raise RuntimeError('请使用普通本地文件夹：' + str(folder))


def source(path):
    if path.resolve() != path or path.is_symlink() or not path.is_file():
        raise RuntimeError('缺失文件或遇到重定向：' + str(path))
    return path


def stage_file(src, dst):
    # 只在临时目录中创建新条目。非 NTFS 目录或不支持硬链接的环境改用临时副本。
    try:
        os.link(src, dst)
    except OSError:
        if dst.exists():
            raise
        shutil.copyfile(src, dst)


def prepare(stage, licenses, version):
    require_dir(DATA)
    source(ROOT / 'src' / 'community.h')
    files = inventory(DATA)
    manifest = load(source(DATA / NAME))
    if (files.keys() != manifest.keys() or files.keys() != assets.required()
            or 's8.bin' not in files or 'italia30.bin' in files):
        raise RuntimeError('协作版资源与构建清单不一致')
    # 在新目录中仅放白名单文件。硬链接只用于只读打包，避免另占一份解压体积。
    (stage / 'data').mkdir()
    stage_file(source(EXE), stage / EXE.name)
    for name in sorted([*files, NAME]):
        stage_file(source(DATA / name), stage / 'data' / name)
    subprocess.run([stage / EXE.name, '--check-data'], cwd=stage, check=True, timeout=600)
    for name in NOTICES:
        p = stage / 'Docs' / name
        p.parent.mkdir(parents=True, exist_ok=True)
        src = source(ROOT / name)
        if name.endswith('.md'):
            # 包里没有开发代码，相关链接指回生成这份游戏的版本。
            def point(m):
                link = m[1]
                if link.startswith(('https://', 'http://', 'mailto:', '#')):
                    return m[0]
                where = (src.parent / link.split('#')[0]).resolve().relative_to(ROOT).as_posix()
                if where in NOTICES:
                    return m[0]
                return '](' + HOME + '/blob/v' + version + '/' + where + link[len(link.split('#')[0]):] + ')'
            p.write_text(re.sub(r'\]\(([^)]+)\)', point, src.read_text('utf8')), encoding='utf8')
        else:
            shutil.copyfile(src, p)
    for name in RUNTIME:
        p = stage / 'Docs' / 'runtime' / name
        p.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source(licenses / name), p)
    (stage / '开始游戏.txt').write_text(welcome(version), encoding='utf-8-sig', newline='\r\n')
    return {p.relative_to(stage).as_posix(): manifest[p.name] if p.parent == stage / 'data'
            and p.name in manifest else digest(p) for p in stage.rglob('*') if p.is_file()}


def verify_extracted(where, index):
    found = {p.relative_to(where).as_posix(): p for p in where.rglob('*') if p.is_file()}
    if found.keys() != index.keys():
        raise ValueError('解压后的文件清单不匹配')
    for name, path in found.items():
        if digest(source(path)) != index[name]:
            raise ValueError('解压内容与原文件不同 ' + name)
    subprocess.run([where / EXE.name, '--check-data'], cwd=where, check=True, timeout=600)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--archiver', default='7z', help='64 位 7z.exe 的路径')
    parser.add_argument('--licenses', type=Path, help='构建用 MinGW-w64 的 share/licenses')
    parser.add_argument('--threads', type=int, default=6, choices=range(2, 33))
    opts = parser.parse_args()
    archiver = shutil.which(opts.archiver)
    if not archiver:
        parser.error('找不到 7z.exe，请用 --archiver 指定')
    if not opts.licenses and not shutil.which('g++'):
        parser.error('请用 --licenses 指定构建用运行库的许可目录')
    licenses = (opts.licenses or Path(shutil.which('g++')).parents[1] / 'share/licenses').resolve()
    version = re.search(r'#define NANHU_VERSION "(\d+\.\d+\.\d+)"',
                        (ROOT / 'src/product.h').read_text('utf8'))[1]
    dist = ROOT / 'dist'
    require_dir(dist)
    dist.mkdir(exist_ok=True)
    target = dist / OUTPUT
    checksum = dist / (OUTPUT + '.sha256')
    if target.exists() or checksum.exists():
        parser.error('成品或校验文件已存在，请先归档，不会覆盖')
    with tempfile.TemporaryDirectory(prefix='package-', dir=dist) as tmp:
        work = Path(tmp)
        stage = work / 'input'
        stage.mkdir()
        index = prepare(stage, licenses, version)
        print(f'v{version} 共 {len(index)} 个文件，开始无损压缩', flush=True)
        archive = work / OUTPUT
        # 采用常规 LZMA2，不加密、不分卷、不添加自解压程序。
        subprocess.run([archiver, 'a', '-t7z', '-mx=7', '-m0=LZMA2:d=128m:fb=64',
                        f'-mmt={opts.threads}', '-ms=on', '-mtm=off', '-mtc=off',
                        '-mta=off', '-bd', '-bb1', '-y', archive, '*'], cwd=stage, check=True)
        if archive.stat().st_size >= 2**31:
            raise RuntimeError('超过 GitHub 单附件上限，未生成发布包')
        print('正在对照原文件逐项复核解压结果', flush=True)
        check = work / '解压 验证'
        check.mkdir()
        subprocess.run([archiver, 'x', '-bd', '-y', archive, '-o' + str(check)], check=True)
        verify_extracted(check, index)
        sha = digest(archive)[1]
        archive.rename(target)
        checksum.write_text(f'{sha}  {OUTPUT}\n', encoding='ascii', newline='\n')
        print('验证通过', target.name, target.stat().st_size, sha, flush=True)


if __name__ == '__main__':
    main()
