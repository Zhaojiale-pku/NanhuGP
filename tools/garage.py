"""将 Blender 中烘焙的灯具、底板和轮圈装到 20 款车身。玻璃继续放在末尾单独绘制。"""
from __future__ import annotations

from io import BytesIO
import lzma
from pathlib import Path
import struct
import sys

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'src'))
from depot32 import write


def faces(stream):
    header = stream.read(4)
    if len(header) != 4:
        raise ValueError('缺少车库零件长度')
    n, = struct.unpack('<I', header)
    if not 0 < n <= 2_000_000 or n % 4:
        raise ValueError('车库四边形数量越界')
    data = stream.read(n * 20)
    if len(data) != n * 20:
        raise ValueError('零件数据被截断')
    return np.frombuffer(data, dtype=np.uint8).reshape(-1, 4, 20)


def assemble():
    path = ROOT / 'data' / 'garage.bin'
    packed = ROOT / 'assets' / 'garage' / 'details.bin.xz'
    with lzma.open(packed, 'rb') as f:
        detail = BytesIO(f.read((64 << 20) + 1))
    if detail.getbuffer().nbytes > 64 << 20 or detail.read(4) != b'NGP1':
        raise ValueError('Blender 附件版本或长度错误')
    output = BytesIO()
    parts = [0, 0]
    with path.open('rb') as body:
        for i in range(20):
            dims = body.read(28)
            if len(dims) != 28 or dims != detail.read(28):
                raise ValueError(f'车辆 {i} 尺寸变更，请重新烘焙车库附件')
            output.write(dims)
            for slot in range(2):
                base, item = faces(body), faces(detail)
                parts[slot] += len(item)
                mesh = np.concatenate((base, item))
                glass = mesh[:, 0, 19] == 11
                if glass.any():
                    mesh = np.concatenate((mesh[~glass], mesh[glass]))
                output.write(struct.pack('<I', len(mesh) * 4))
                output.write(mesh.tobytes())
        if body.read(1) or detail.read(1):
            raise ValueError('车身或附件文件尾部有多余数据')
    write(path, output.getvalue())
    print('已完成 20 辆车的总装，额外车身面与单轮面', *parts)


if __name__ == '__main__':
    assemble()
