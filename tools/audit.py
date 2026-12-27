"""检查 Git 已跟踪内容、第三方说明、署名与构建输入。不会读取用户存档目录。"""
from __future__ import annotations
import re
import subprocess
from pathlib import Path
from urllib.parse import unquote

import assets
from PIL import Image

ROOT=assets.ROOT
def tracked():
    raw=subprocess.check_output(['git','ls-files','-s','-z'],cwd=ROOT)
    if not raw:raise ValueError('Git 中没有已跟踪的文件')
    for item in raw.rstrip(b'\0').split(b'\0'):
        header,name=item.decode('utf8').split('\t',1)
        if header.split()[0] not in ('100644','100755'):raise ValueError('不跟踪外部目录或符号链接 '+name)
        yield name

def check_image(p):
    """拒绝可识别的照片定位字段。不自行抹掉署名、许可或内容来源标识。"""
    with Image.open(p) as im:
        tags = im.getexif()
        # 0x8825 是 EXIF 的 GPSInfo 指针。JPEG、PNG 和 WebP 都可能携带 XMP。
        if 0x8825 in tags:
            raise ValueError('图片含定位元数据，请改用无定位的导出副本 '+p.name)
        values = [v for k,v in im.info.items() if 'xmp' in k.lower() or 'xml' in k.lower()]
        values.extend(v for k,v in getattr(im, 'applist', []) if k == 'APP1')
        if any(re.search(r'GPS(?:Dest)?(?:Latitude|Longitude|Position|Altitude)', str(v), re.I)
               for v in values):
            raise ValueError('请核对图片的坐标字段 '+p.name)


def check_text(name, text):
    # 仅报告相对文件名，不把潜在凭据写进公开日志。
    found = re.search(
        r'(?i)(?:[A-Z]:[/\\]+(?:users|documents and settings|game_school_simulator)[/\\]'
        r'|/(?:users|home)/[^/\s]+/|-----BEGIN (?:RSA |EC |OPENSSH |DSA |ENCRYPTED )?PRIVATE KEY-----'
        r'|gh[pousr]_[A-Za-z0-9]{30,}|github_pat_[A-Za-z0-9_]{40,}'
        r'|https?://[^/\s:@"<>]+:[^/\s@"<>]+@[^/\s]+|\bAKIA[A-Z0-9]{16}\b)', text)
    if found:
        raise ValueError('请检查本机路径或密钥 '+name)


def check():
    assets.verify()
    files=set(tracked())
    required={'LICENSE','README.md','SECURITY.md','tools/aid_signs.py','CONTRIBUTING.md','AUTHORS.md','THIRD_PARTY.md',
              'src/main.cpp','build.py','requirements.txt','src/community.h','src/product.h',
              'src/client32.rc','src/client32.manifest','.github/workflows/windows.yml',
              'assets.sha256','tools/campus.py','tools/assets.py','tools/test.py',
              'tools/probes.py','tools/garage.py','tools/gallery.py','tools/verify_pair.py','docs/making-of.md','docs/images/lap.webp','src/garage_detail.py','docs/terrain.md','assets/osm/NOTICE.txt'}
    required.update(p.relative_to(ROOT).as_posix() for p in assets.inventory_inputs())
    if missing:=required-files:raise ValueError('Git 缺少构建或文档输入 '+str(sorted(missing)))
    bad_paths=re.compile(r'(?:^|/)(?:data|\.stage\w*|records|latest|personal|profile|history|__pycache__|research\d+|\.env)(?:/|$)',re.I)
    allowed={'.h','.cpp','.py','.rc','.ico','.manifest','.md','.txt','.otf','.ttf','.xz','.jpg','.png','.webp','.sha256','.yml'}
    binary={'.xz','.jpg','.png','.webp','.ico','.ttf','.otf'}
    size=largest=0
    for name in sorted(files):
        p=ROOT/name
        if p.suffix=='.webp' and name!='docs/images/lap.webp':raise ValueError('预览位置不符 '+name)
        if bad_paths.search(name) or (p.suffix not in allowed and name not in {'LICENSE','.gitattributes','.gitignore'}):
            raise ValueError('不应包含此类文件 '+name)
        if p.resolve()!=p or not p.is_file():raise ValueError('文件无效 '+name)
        n=p.stat().st_size
        size+=n
        largest=max(largest,n)
        if n>48*1024**2:raise ValueError('请拆小素材 '+name)
        if p.suffix in {'.png','.jpg','.webp','.ico'}:check_image(p)
        if p.suffix in binary:continue
        text=p.read_text('utf-8-sig')
        check_text(name, text)
        if p.suffix=='.md':
            for url in re.findall(r'\]\(([^)]+)\)',text):
                if url.startswith(('https://','http://','mailto:','#')):continue
                link=(p.parent/unquote(url.split('#')[0])).resolve()
                if not link.is_relative_to(ROOT):
                    raise ValueError('链接超出仓库 '+name+' -> '+url)
                target=link.relative_to(ROOT).as_posix()
                if target not in files and not (link.is_dir() and any(f.startswith(target+'/') for f in files)):
                    raise ValueError('缺少文档引用 '+name+' -> '+url)
    product=(ROOT/'src/product.h').read_text('utf8')
    author=re.search(r'#define NANHU_DEVELOPER "([^"]+)"',product)[1]
    phone=re.search(r'QQ (\d+)',product)[1]
    email=re.search(r'[\w.+-]+@[\w.-]+\.[a-z]+',product)[0]
    version=re.search(r'#define NANHU_VERSION "([\d.]+)"',product)[1]
    if f'version="{version}.0"' not in (ROOT/'src/client32.manifest').read_text('utf8'):
        raise ValueError('请同步 Windows 客户端清单的版本')
    for page in ['README.md','CONTRIBUTING.md','AUTHORS.md','docs/play.md','SECURITY.md','LICENSE']:
        txt=(ROOT/page).read_text('utf8')
        keys=[author] if page=='LICENSE' else [author,phone,email,'注明来意']
        if page=='README.md':keys.append(version)
        if not all(k in txt for k in keys):raise ValueError('请同步署名、版本或联系方式 '+page)
    for name in ('LICENSE','README.md','CONTRIBUTING.md'):
        notice=(ROOT/name).read_text('utf8')
        if '非商业' not in notice or f'商业使用前，请先取得 {author} 的书面许可' not in notice:
            raise ValueError('缺少非商业或书面授权说明 '+name)
        if re.search(r'(?i)MIT License|\[MIT[^\]]*\]\(LICENSE\)',notice):
            raise ValueError('项目许可与使用范围矛盾 '+name)
    for name in ('THIRD_PARTY.md','docs/terrain.md','assets/osm/NOTICE.txt'):
        notice=(ROOT/name).read_text('utf8')
        if not all(word in notice for word in ('OpenStreetMap contributors','OpenFreeMap','OpenMapTiles','ODbL')):
            raise ValueError('地图来源不全 '+name)
    for v in range(12):
        if f'assets/osm/survey22-{v}.bin.xz' not in files:raise ValueError('缺少剧情地物 '+str(v))
    if any(k.endswith(('italia30.bin.xz','probes.jpg')) for k in files):
        raise ValueError('禁止加入替换下来的第三方网格或低分辨率采样')
    from tools import probes, campus
    for k in assets.NAMES:
        for p in probes.paths(assets.ASSETS/'light',campus.prefix(k)):
            if p.relative_to(ROOT).as_posix() not in files:raise ValueError('缺少完整反射采样 '+p.name)
    print(f'Git 审查通过 / {len(files)} 个文件 / {size/1024**2:.1f} MiB / 最大 {largest/1024**2:.1f} MiB')

if __name__=='__main__':check()
