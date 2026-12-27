"""为两套救援场景生成青绿色脉搏指示牌。位置和尺寸采用各自场景的局部米制坐标。"""
from math import hypot
from struct import Struct

COUNT = Struct('<I')
VERTEX = Struct('<3f3bx4B')
# 每套场景的部件号和空白标牌模型面数。更换场景输入时需重新核对安装位置。
SITES = {'convoy24.bin': (11, 88), 'cloudship24.bin': (17, 510)}


def plaque(origin, normal, scale):
    """外沿、内板、固定件和脉搏线均为网格，四边形正面朝外。"""
    out = bytearray()
    nx, ny, _ = normal

    def face(points, depth, rgb, material=70):
        for u, v in points:
            x = origin[0] - ny * u * scale + nx * depth
            y = origin[1] + nx * u * scale + ny * depth
            z = origin[2] + v * scale
            out.extend(VERTEX.pack(x, y, z, 127*nx, 127*ny, 0, *rgb, material))

    def plate(w, h, bevel, depth, colour):
        for a, b, left, right in [(-h, -h+bevel, w-bevel, w),
                                  (-h+bevel, h-bevel, w, w),
                                  (h-bevel, h, w, w-bevel)]:
            face([(-left, a), (left, a), (right, b), (-right, b)], depth, colour)

    plate(1, .73, .15, .012, (202, 236, 223))
    plate(.948, .678, .125, .023, (10, 111, 119))
    for u in (-.803, .803):
        for v in (-.53, .53):
            face([(u-.046, v), (u, v-.046), (u+.046, v), (u, v+.046)], .03, (164, 204, 195))
    # 单笔折线，分段端点自然相接。与底板留出距离，远镜头保持清晰。
    wave = [(-.82, -.048), (-.49, -.048), (-.348, .146), (-.205, -.193),
            (-.043, .472), (.136, -.465), (.302, .108), (.416, -.048), (.82, -.048)]
    for (x, y), (s, t) in zip(wave, wave[1:]):
        dx, dy = s-x, t-y
        r = .066 / hypot(dx, dy)
        a, b = dx*r, dy*r
        face([(x-a+b, y-b-a), (s+a+b, t+b-a), (s+a-b, t+b+a), (x-a-b, y-b+a)],
             .049, (223, 255, 241), 72)
    return bytes(out)


def build(name, raw):
    """只更换指定部件，保留所有场景索引、顶点格式和其余部件的原始字节。"""
    part, faces = SITES[name]
    i = offset = 0
    while offset < len(raw):
        n, = COUNT.unpack_from(raw, offset)
        start = offset + COUNT.size
        end = start + n * VERTEX.size
        if not n or n % 4 or end > len(raw):
            raise ValueError('场景网格不完整 ' + name)
        if i == part:
            if n != faces * 4:
                raise ValueError('救护站应使用未挂牌的底模 ' + name)
            if name == 'convoy24.bin':
                signs = b''.join(plaque((x, side * 6.254, 1.83), (0, side, 0), .985)
                                 for side in (-1, 1) for x in (-6, 6))
            else:
                signs = b''.join(plaque((-3.6375, side * 1.71, 1.39), (-1, 0, 0), .647)
                                 for side in (-1, 1))
            count = COUNT.pack(n + len(signs) // VERTEX.size)
            return raw[:offset] + count + raw[start:end] + signs + raw[end:]
        offset, i = end, i+1
    raise ValueError('未找到救护站 ' + name)
