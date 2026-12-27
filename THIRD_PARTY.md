# 素材来源和许可

《南湖飞车》开发者 **Jiale Zhao**。本页区分代码许可、输入素材和生成结果。承接新素材时请在同一项写清作者、原址、许可、制作步骤和包内路径。

## 原创内容

[非商业使用与协作许可](LICENSE)适用于本项目原创的程序、工具脚本、参数化建模、游戏叙事与本项目有权许可的原创美术。项目使用生成式 AI 辅助编程和美术制作。运行游戏无需在线生成服务。

- `assets/campus` 为本项目自制 Blender 校园的三角形、颜色和树位。赛道由 `src/track.py`、`src/bake.py` 等生成。场景、投影、路网和故事经过游戏化处理，不作为测绘成果或历史影像。
- `assets/light` 保存原场景逐顶点遮蔽和游戏内采集的反射环境。每个采样点保留六张 128 × 128 RGB 反射面。白墙版全量保存，红墙版用逐字节无损差分保存。
- `assets/cars` 包含本项目的原创车队、参数化赛车、驾驶手套及拉力车缓存。S8 使用本项目中置平台和自绘几何，见 [s8.py](src/s8.py)。代码中的旧车位名称和 `458S` 网格标识为兼容数据格式保留。未随仓库发布原有第三方跑车模型及其贴图。
- `assets/station` 为 [rail19.py](src/rail19.py) 建立的轨道、车站、列车、道路和角色。其余自制场景在 `assets/story` 和 `assets/roads`。项目中涉及现实车型、地名、人物原型或事件的内容均为游戏化表达。名称、商标和标识的权利仍属于原权利人，不表示合作或背书。
- 《云开一线》参考[中国军网《十五勇士惊天一跳》](https://photo.81.cn/zhuanti/2017-07/31/content_7691792.htm)公开记载的救援背景。人物与对白为群像创作，未将角色台词作为当事人口述或史料引用。救护站使用本项目设计的[脉搏线指示牌](tools/aid_signs.py)。虚构关卡中的装备及场景不对应现实军事部署。
- 章节封面在 `assets/story/card22-*.bin.xz` 中按原始 RGB 无损保存。仓库首页和指南中的图片是协作版实机画面。未附带影视原片、视频素材库、个人照片库或其他游戏的成品资源。
- 《末班信号》由本项目的 [pulse18.py](src/pulse18.py) 离线合成，见[音乐制作记录](assets/sound/music-credit.txt)。《潮汐序章》和《翻越天际》使用 OpenAI Sound 生成并为本游戏混音，文件为 `tide32.pcm.xz`、`summit32.pcm.xz`。口型曲线为动作数据，仓库不含旧版人声录音。

## 开放字体

`art/fonts31` 包含 [Barlow 与 Barlow Condensed](https://github.com/jpt/barlow) 和 [Noto Sans CJK SC](https://github.com/notofonts/noto-cjk)。字体按 SIL Open Font License 1.1 分发，保留 [Barlow](licenses/OFL-Barlow.txt)、[Barlow Condensed](licenses/OFL-BarlowCondensed.txt)、[Noto](licenses/OFL-Noto.txt) 的原文。界面、赛道牌和车贴的字形从这些文件生成。详见 [OFL FAQ](https://openfontlicense.org/ofl-faq/)。

## 其他来源

| 包内位置 | 来源及处理 |
| --- | --- |
| `assets/terrain` 的天空、表面、法线、土壤、车库环境光 | [Poly Haven](https://polyhaven.com/license)，[CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/)。原图包括 [Kloppenheim 06](https://polyhaven.com/a/kloppenheim_06_puresky)、[Studio Small 09](https://polyhaven.com/a/studio_small_09)、[Aerial Grass Rock](https://polyhaven.com/a/aerial_grass_rock)、[Withered Grass](https://polyhaven.com/a/withered_grass)、[Rock Face 03](https://polyhaven.com/a/rock_face_03)、[Gravel Road](https://polyhaven.com/a/gravel_road)。已转换为引擎贴图，部分按四象限拆分。 |
| `assets/terrain/basin26.bin.xz` 和 `assets/relief` | [AWS Terrain Tiles](https://registry.opendata.aws/terrain-tiles/)，参见 [Tilezen 数据署名](https://github.com/tilezen/joerd/blob/master/docs/attribution.md)。SRTM data courtesy of the U.S. Geological Survey. GMTED2010 data courtesy of the U.S. Geological Survey. SRTM 原始数据由 NASA / NGA 提供。提取高程，经重采样、赛道路基过渡和分块处理。高程表面与下列地物分开保存。 |
| [assets/osm](assets/osm/) 的独立地物数据 | 地图数据 [© OpenStreetMap contributors](https://www.openstreetmap.org/copyright)，通过 [OpenFreeMap](https://openfreemap.org/) 获取，图层结构 [© OpenMapTiles](https://openmaptiles.org/)。12 份完整的派生地物网格单独按 [ODbL 1.0](https://opendatacommons.org/licenses/odbl/1-0/) 提供，可免费获取。见[声明](assets/osm/NOTICE.txt)和[解码说明](docs/terrain.md)。游戏的非商业条款不适用于该独立数据集。 |
| `assets/story` 中的部分人物基础网格 | [MakeHuman 核心资产](https://static.makehumancommunity.org/about/license.html)，[CC0 全文](licenses/MakeHuman-CC0.txt)。按角色重新塑形、配装、拆分为游戏网格。 |
| `assets/sound/salute.pcm.xz` | rubberduck 的 [25 CC0 Bang / Firework SFX](https://opengameart.org/content/25-cc0-bang-firework-sfx)，CC0。剪辑与混音见[制作记录](assets/sound/salute-credit.txt)。 |
| `src/rescue23.h` | 指数阻尼参考 [three.js MathUtils](https://github.com/mrdoob/three.js/blob/dev/src/math/MathUtils.js)。保留 [three.js MIT 原文](licenses/three-MIT.txt)。 |

编译器、Python 库和可选的 Blender 由开发者自行安装。它们有各自的许可。本项目的非商业许可不会改变第三方字体、音效、地图数据、商标、人物肖像或其他独立权利的适用条件。

## Windows 游戏包

免安装包内的 `NanhuGP.exe` 使用 MinGW-w64 和 GCC 生成，静态链接的运行库声明、许可与 [GCC 运行库例外](https://gcc.gnu.org/onlinedocs/libstdc++/manual/license.html) 随包保存在 `Docs/runtime/`。包括 MinGW-w64 CRT、winpthreads、GCC 系列许可和例外原文。归档使用 7-Zip，压缩包未附带压缩软件或自解压程序。下载游戏不需要安装编译器。

`Docs/` 包含作者信息、原创部分的许可、第三方来源、驾驶和地形说明。地物数据的独立获取方式及许可同时保存在 `data/map-credits.txt` 中。
