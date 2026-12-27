"""对比两个已构建的客户端，只检查游戏文件，不读取玩家目录。"""
from __future__ import annotations

import argparse
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'src'))
import manifest31

# 较早安装可能保留这些文件。当前游戏不加载它们，不允许当成实际游玩差异的豁免。
OLD = re.compile(r'(?:(?:[a-z]+-)?pace-\d+\.bin|(?:drop|ridge|monsoon)-field\.bin|'
                 r'(?:cloudship2[23]|hardware2[23]|globe2[23]|convoy2[123]|plateau22|epochs21|ink31)\.bin|'
                 r'(?:may22|platform-voice|museum-voice|scene22|roads22)\.pcm)')


def normalized(path):
    return '\n'.join(line.rstrip() for line in path.read_text('utf-8-sig').splitlines()).strip()


def read(root, rehash):
    data = root / 'data'
    files = manifest31.inventory(data)
    manifest = manifest31.load(data / manifest31.NAME)
    if files.keys() != manifest.keys():
        raise ValueError('清单和实际目录不一致')
    for name, path in files.items():
        if manifest[name][0] != path.stat().st_size:
            raise ValueError('文件长度不符 ' + name)
        if rehash and manifest31.digest(path) != manifest[name]:
            raise ValueError('文件校验失败 ' + name)
    return manifest


def check(other, rehash):
    if other == ROOT or not (ROOT / 'src/community.h').exists() or (other / 'src/community.h').exists():
        raise ValueError('请提供独立的日常客户端源码根目录')
    public = read(ROOT, rehash)
    daily = read(other, rehash)
    if ('s8.bin' not in public or 'italia30.bin' in public or
            'italia30.bin' not in daily or 's8.bin' not in daily):
        raise ValueError('两边都应有南湖 S8，仅日常版额外保留 458')
    ignored = {k for k in daily if k not in public and OLD.fullmatch(k)}
    pub = public.keys()
    ref = daily.keys() - ignored - {'italia30.bin'}
    if diff := pub ^ ref:
        raise ValueError('实际使用的文件不一致 ' + ', '.join(sorted(diff)))
    if changed := sorted(k for k in pub if public[k] != daily[k]):
        raise ValueError('素材与日常版不一致 ' + ', '.join(changed))
    source = [p for p in (ROOT / 'src').iterdir() if p.suffix in {'.h', '.cpp', '.rc', '.manifest'}
              and p.name != 'community.h']
    for path in source:
        if normalized(path) != normalized(other / 'src' / path.name):
            raise ValueError('代码不同 ' + path.name)
    counts = {suffix: sum(k.endswith(suffix) for k in pub)
              for suffix in ('probes.bin', 'campus.bin', 'route.bin', 'sun.bin', 'height.bin', '.pcm')}
    if counts['probes.bin'] != 48:
        raise ValueError('校园反射数量不完整')
    print('PASS', len(source), 'shared source files,', len(pub), 'identical active files,',
          len(ignored), 'inactive legacy files, shared S8, daily-only 458')
    print(counts, 'verified bytes' if rehash else 'verified manifest hashes and file sizes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('other', type=Path, help='要对照的已构建日常版根目录')
    parser.add_argument('--rehash', action='store_true', help='重新读取并计算两边的每个文件')
    opt = parser.parse_args()
    check(opt.other.resolve(strict=True), opt.rehash)
