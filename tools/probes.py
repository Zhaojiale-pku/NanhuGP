"""无损保存道路环境采样。只读取所选地图的白墙和红墙采样，不访问存档。"""
from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
import hashlib
import lzma
from pathlib import Path
import sys

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'src'))
from depot32 import safe, write

SIDE = 128
STRIDE = 6 * SIDE * SIDE * 3
MAX_CELLS = 336


def paths(folder: Path, prefix: str):
    return (safe(folder / (prefix + 'probes.bin.xz')),
            safe(folder / (prefix + 'red-probes.delta.xz')))


def _unpack(file: Path, size: int) -> bytes:
    """解压前检查预期长度，解压后拒绝截断、拼接流和错误大小。"""
    if size <= 0 or size > STRIDE * MAX_CELLS or size % STRIDE:
        raise ValueError('反射采样数量越界')
    if not 0 < file.stat().st_size <= 48 << 20:
        raise ValueError('采样输入大小越界 ' + file.name)
    codec = lzma.LZMADecompressor(format=lzma.FORMAT_XZ, memlimit=128 << 20)
    raw = codec.decompress(file.read_bytes(), max_length=size + 1)
    if not codec.eof or codec.unused_data or len(raw) != size:
        raise ValueError(f'{file.name} 与路线采样数量不符，请同步重烘两套环境反射')
    return raw


def decode(folder: Path, prefix: str, cells: int):
    """保留原始六面顺序。红墙的每个颜色分量在 0–255 范围循环相加，可精确还原。"""
    original, delta = paths(folder, prefix)
    white = _unpack(original, cells * STRIDE)
    change = _unpack(delta, len(white))
    red = np.add(np.frombuffer(white, dtype=np.uint8),
                 np.frombuffer(change, dtype=np.uint8), dtype=np.uint8)
    return white, red.tobytes()


def pack(source: Path, target: Path, prefix: str, check_only=False):
    original, delta = paths(target, prefix)
    files = [source / (prefix + name) for name in ('probes.bin', 'red-probes.bin')]
    size = files[0].stat().st_size
    if not 0 < size <= MAX_CELLS * STRIDE or size % STRIDE or files[1].stat().st_size != size:
        raise ValueError('两代校园采样不匹配 ' + str(files[0]))
    white, red = (file.read_bytes() for file in files)
    if not check_only:
        change = np.subtract(np.frombuffer(red, dtype=np.uint8),
                             np.frombuffer(white, dtype=np.uint8), dtype=np.uint8)
        for file, buf in ((original, white), (delta, change)):
            if file.is_file():
                try:
                    if _unpack(file, size) == bytes(buf):
                        continue
                except (ValueError, lzma.LZMAError):
                    # 主动重新采样时允许路线长度变化。核验模式不会重写文件。
                    pass
            compressed = lzma.compress(buf, preset=2)
            if len(compressed) > 48 << 20:
                raise ValueError('单图反射输入超出项目上限 ' + file.name)
            write(file, compressed)
    restored = decode(target, prefix, size // STRIDE)
    if restored != (white, red):
        raise ValueError('反射还原失败 ' + prefix)
    hashes = ' '.join(hashlib.sha256(b).hexdigest() for b in restored)
    return f'{prefix or "base"} {size // STRIDE} cells, 2 x {size} bytes, sha256 {hashes}'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path, help='引擎采集的 128 像素六面采样输入目录')
    parser.add_argument('--maps', type=int, nargs='+', help='仅处理指定地图编号')
    parser.add_argument('--check', action='store_true', help='逐字节核验已有无损输入')
    parser.add_argument('--jobs', type=int, choices=range(1, 5), default=2)
    args = parser.parse_args()
    sys.path.insert(0, str(ROOT))
    from tools.campus import LIGHT, NAMES, prefix
    keys = list(NAMES if args.maps is None else dict.fromkeys(args.maps))
    if not set(keys).issubset(NAMES):
        parser.error('未知的校园编号')
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        pending = [pool.submit(pack, args.source, LIGHT, prefix(k), args.check) for k in keys]
        for n, job in enumerate(as_completed(pending), 1):
            print(f'[{n}/{len(keys)}] {job.result()}', flush=True)


if __name__ == '__main__':
    main()
