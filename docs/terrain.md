# 剧情地形与地图数据

游戏将地形和地表景物分开保存。每个场地都有一份高程网格和一份完整的地图地物网格，构建时先写高程，再写地物。客户端按块绘制。路线、物理与故事脚本独立。

**地图数据 © OpenStreetMap contributors** · [版权与来源](https://www.openstreetmap.org/copyright) · [OpenFreeMap](https://openfreemap.org/) · [© OpenMapTiles](https://openmaptiles.org/) · [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/)

[完整派生地物数据](../assets/osm/)按 ODbL 1.0 单独提供，可直接下载。项目的非商业使用条件不适用于该组数据。每份文件保留实机使用的完整道路、标线、墙面、屋顶及水面几何。它们以局部米制坐标表示，经过裁剪、道路拓宽、高程过渡和建筑挤出。地图经过游戏化调整，不能用于实际导航。

[高程层](../assets/relief/)来自 AWS Terrain Tiles 的 Terrarium 高程。SRTM data courtesy of the U.S. Geological Survey. SRTM source NASA / NGA. GMTED2010 data courtesy of the U.S. Geological Survey. 另见[素材来源](../THIRD_PARTY.md)。

场地名用来区分故事。山口、起降区、建筑和路线均为游戏关卡设计，无法据此判断现实设施、救灾人员行踪或通行条件。请勿为了复现赛道去校园或道路冒险实测。

## 文件编号

| 编号 | 场地 | 编号 | 场地 |
| --- | --- | --- | --- |
| 0 | 河西驿道 | 6 | 峡江救援 |
| 1 | 徽州夜渡 | 7 | 雪域航路 |
| 2 | 汉阳机厂 | 8 | 空降先导 |
| 3 | 陇山煤线 | 9 | 风暴走廊 |
| 4 | 秦岭慢车 | 10 | 云岭逆流 |
| 5 | 江汉客专 | 11 | 茂县云隙 |

## 独立读取

两个目录都按 `survey22-编号.bin.xz` 命名。XZ 解压后按小端序顺次读取所有块。块头为顶点数 `uint32` 及包围盒下界、上界各三个 `float32`。顶点为 20 字节，包含位置、法线、预留字节、RGB 和材质号。每四个顶点表示一面。下例在仓库根目录运行，只读取地物文件。

```python
import lzma
import struct
from pathlib import Path
from collections import Counter

counts = Counter()
header = struct.Struct("<I6f")
vertex = struct.Struct("<3f3bx4B")
for path in sorted(Path("assets/osm").glob("survey22-*.bin.xz")):
    buf = lzma.decompress(path.read_bytes())
    pos = 0
    while pos < len(buf):
        n, *bounds = header.unpack_from(buf, pos)
        pos += header.size
        assert n and n % 4 == 0 and pos + n * vertex.size <= len(buf)
        for k in range(0, n, 4):
            face = [vertex.unpack_from(buf, pos + (k + i) * vertex.size) for i in range(4)]
            counts[face[0][-1]] += 1
        pos += n * vertex.size
print(counts, sum(counts.values()))
```

材质 70 为标线，74 为屋顶，77 为水面，79 为道路，80 为立面，78 仅用于高程地表。1.1.1 共 140,102 个地物面。游戏首页按 H 可查看来源，构建后 `data/map-credits.txt` 也保留[署名与数据获取方式](../assets/osm/NOTICE.txt)。
