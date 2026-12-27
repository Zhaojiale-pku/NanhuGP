# 工程与测试

## 仓库地图

| 开发目标 | 建议从这里开始 |
| --- | --- |
| Windows 入口、资源与循环 | [main.cpp](../src/main.cpp)、[runtime32.h](../src/runtime32.h)、[guard31.h](../src/guard31.h)。客户端通过头文件组合成一个主要翻译单元。 |
| 首页、故事分页、车库 | [retail32.h](../src/retail32.h) 管输入与状态，[menus32.h](../src/menus32.h) 和 [crossroads33.h](../src/crossroads33.h) 负责画面，[guide31.h](../src/guide31.h) 负责操作说明。 |
| 车辆与手感 | [cars.h](../src/cars.h)、[race.h](../src/race.h)、[drive10.h](../src/drive10.h)、[balance31.h](../src/balance31.h)。公路和砂石驾驶分别测试。 |
| 赛道与渲染 | [track.py](../src/track.py)、[bake.py](../src/bake.py)、[light.cpp](../src/light.cpp)、[render.h](../src/render.h)、[venues32_scene.h](../src/venues32_scene.h)。 |
| 剧情与拉力 | [station.h](../src/station.h)、[journey21.h](../src/journey21.h)、[signal22.h](../src/signal22.h)、[series32.h](../src/series32.h)、[rally25.h](../src/rally25.h)。 |
| 计时与影车 | [storage31.h](../src/storage31.h)、[import33.h](../src/import33.h)、[ghost.h](../src/ghost.h)、[course_records.h](../src/course_records.h)。 |
| 制作工具 | [build.py](../build.py) 调用 [素材生成](../tools/assets.py)、[校园烘焙](../tools/campus.py) 和 [客户端构建](../src/client32.py)。 |

源码文件名末尾的数字是模块历史编号。游戏版本在 [product.h](../src/product.h)。[community.h](../src/community.h) 选择协作素材与独立存档。不要删除此标记。首页、车辆、存档共用稳定的内部编号，切勿为了展示排序重排旧编号。

## 本地命令

先完成 [环境准备](../README.md)。在项目根目录的 PowerShell 中执行。下面用 `$py` 表示虚拟环境中的解释器。

```powershell
$py = ".\.venv\Scripts\python.exe"
& $py -X utf8 tools/audit.py
& $py -X utf8 -u tools/test.py --routes-only
& $py -X utf8 -u build.py --jobs 2
& $py -X utf8 -u build.py --check
```

- 只改 C++ 或菜单文字，使用 `build.py --code-only`，会重新生成字库和校验资源。
- 初次运行 `build.py` 会完整生成资源。再次执行会复用未变的地图。使用 `--assets-only` 可跳过编译客户端。修改美术源请重新完整构建。
- 只调校园赛道时可用 `build.py --maps 4 8 26`，前提是已生成过所有资源。有效编号为 0–22 和 26。23–25 是野外赛道，27–42 是由客户端生成的山海场地。
- 校园按 48 米分块，生成行车网格、8192² 太阳深度图、4096² 天顶高度图。仅有顶点数据逐字节相同时复用已有遮蔽。其他情况下自动重新烘焙。使用 `--exact-ao` 强制进行较慢的 18 向重算。
- [无损反射](../tools/probes.py)在 24 张图上分别保留白墙、红墙两套环境。每个点依次为 ±X、±Y、±Z 六个 128 × 128 RGB 面。白墙文件使用 XZ 无损压缩，红墙保存每字节相对于白墙的差，构建时按模 256 还原。修改采样点后同时更新两套。将原生采样输出放在独立文件夹，执行 `python tools/probes.py 采样目录 --maps 8` 重新打包，附加 `--check` 可逐字节核验。
- [剧情地形](terrain.md)将高程、道路、建筑和水体按原顺序还原。章节封面在 `assets/story/card22-*.bin.xz`，按 1600 × 900 RGB 无损解压。
- 车库会先生成车身、车轮，再用 [garage.py](../tools/garage.py) 安装 Blender 制作的灯具、底板、紧固件和轮组并烘焙自阴影。只在改动基础车型挂点时才需要 Blender 5.3。请先运行 `python src/coachwork.py` 生成没有附件的底模，然后运行 `blender --background --factory-startup --python-exit-code 1 --python src/garage_detail.py -- --blend`。可编辑文件在 `art/Garage-details.blend`，请将生成的 `assets/garage/details.bin.xz` 与清单更新一起提交。重新构建会自动安装新附件。
- 公开版的 S8 在内部车位 20。日常客户端保留原 458，另把 S8 追加到内部车位 33，避免改变旧档编号。拉力车固定使用 27 至 32。公开版和日常客户端共用驾驶、文字与灯光逻辑。合作开发使用独立的开发存档，无需导入任何个人档案。更新资源后先核对来源，再用 `python tools/assets.py --index` 刷新输入校验值。

## 验收层次

```powershell
& $py -X utf8 -u tools/test.py --extended
& $py -X utf8 -u tools/test.py --s8
& $py -X utf8 -u src/verify35.py modes input garage stories journeys season cups
& $py -X utf8 -u src/verify35.py roads allcars rally rally-road ghost
& $py -X utf8 -u src/retail_smoke32.py --ghost
& $py -X utf8 -u src/retail_smoke32.py
```

无窗口用例会尝试制造锁冲突、损坏、写入中断、恢复和两档切换，工作目录由脚本临时创建。完整回归额外运行多种车型与驾驶组合。

实机诊断需要 Windows 图形桌面和 OpenGL 驱动。结果在 `.stage33/validate-*.log` 和 `.stage33/evidence/`。先运行 `verify35.py ghost` 生成测试圈，再运行 `retail_smoke32.py --ghost`。后者使用正式程序、独立环境变量和临时目录，覆盖同类名窗口与重复启动。普通启动验收在切换车辆、剧情、设置和拉力赛车后重启。测试时请勿修改游戏目录或手动操作测试窗口。

GitHub Actions 运行输入检查、编译和无窗口测试。手动触发时还执行全量构建。托管环境的测试不能替代本机图形、声音和手柄体验。

## 兼容规则

1. 竞技的「有上限」通过渐进阻力增加高速加速难度。保留氮气提速和超越标称速度的空间。「无上限」关闭该附加阻力，保留抓地、空气阻力、制动与碰撞。
2. 个人最快圈、最高时速和影车按赛道与极速档分组。比赛从本档完整可回放的记录中选择最快目标，回放页可选具体车。没有同档记录就不显示其他档位的车。
3. 切换首页模式不应改写所选赛道和车辆。剧情退回先前的列表与选择。开发者信息仅见于标题页和指南。
4. 不把编译或显卡诊断输出提交到仓库。每次正式发布提交一份 Git 记录和三段式版本标签。

## 制作与核验 Windows 免安装包

[打包工具](../tools/package_windows.py) 只读已构建的协作版，在 `dist/` 生成 7z 和 SHA-256 文件。它不会上传附件。打包、桌面验收和发布是分开的步骤。

1. 在与版本标签一致的干净代码和素材上执行全量构建。确认 `src/product.h` 的三段式版本、`src/community.h`、南湖 S8 和 `data/manifest31.txt`，运行上面的资源和存档测试。不要使用个人客户端目录。
2. 使用同一套 MSYS2 UCRT64 环境。另备 64 位 [7-Zip](https://www.7-zip.org/)，临时解压校验建议再留 16 GiB 空间。不支持文件硬链接时会临时复制资源，建议再多留 12 GiB。使用下方命令，按实际安装位置指定 `--archiver`。
3. 脚本只暂存程序、清单内的运行资源、说明和许可。它会验证输入，解压到含中文与空格的独立目录，逐文件对比大小和 SHA-256，并再次运行 `--check-data`。目标文件已存在时停止，不会覆盖上次发布的包。
4. 用最终压缩包从新目录解压，按普通玩家的方式启动，检查首页、竞技、剧情、拉力赛与重启读档。使用单独的测试档案，核对投放内容及下面的公开前检查。把 `.7z` 作为版本标签的 [GitHub Release 附件](https://docs.github.com/zh/repositories/releasing-projects-on-github/about-releases)，不提交成品文件到 Git。
5. 在发行说明里写上版本、构建提交、文件名、容量和 SHA-256。保持附件名为 `NanhuGP-Windows-x64.7z`，以便[首页下载按钮一直指向最新正式版](https://docs.github.com/zh/repositories/releasing-projects-on-github/linking-to-releases)。发布后用未登录的访问方式下载核对。

```powershell
python -X utf8 tools/package_windows.py --archiver "C:\Program Files\7-Zip\7z.exe"
Get-FileHash -Algorithm SHA256 .\dist\NanhuGP-Windows-x64.7z
```

## 公开前的内容检查

- 按[合作约定](../CONTRIBUTING.md#一起守护这份校园记忆)检查这次改动。引用史实请附上原始公开出处，剧情人物和情节要与史料区分开。宣传图和片段也需保留必要的安全提示、素材署名和 AI 内容说明。
- 运行 `python -X utf8 tools/audit.py`，再看一遍 `git diff --cached` 的文件和图片。自动检查可以发现部分位置元数据、路径和凭据，识别人脸、学校内部信息、素材权属和历史表述仍需要人工检查。
- 计划在中国大陆公开发行、运营或制作正式安装包时，单独确认出版要求、选题、地图、素材和未成年人保护事项。涉及个人隐私或尚未公开的内容，请按[私下反馈说明](../SECURITY.md)处理。

## 资料

[MinGW-w64 与 MSYS2 环境](https://www.msys2.org/docs/environments/) · [GitHub 文件大小说明](https://docs.github.com/en/repositories/working-with-files/managing-large-files/about-large-files-on-github) · [Xbox 菜单导航建议](https://learn.microsoft.com/en-us/gaming/accessibility/xbox-accessibility-guidelines/112) · [Windows 顶层窗口枚举](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-enumwindows) · [文件共享与锁](https://learn.microsoft.com/en-us/windows/win32/api/fileapi/nf-fileapi-createfilew)
