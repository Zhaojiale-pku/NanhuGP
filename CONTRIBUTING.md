# 一起来做《南湖飞车》

欢迎来玩，也欢迎一起打磨这款游戏。你可以从自己最熟悉的一段路、一辆车或者一句台词开始。

**开发者 Jiale Zhao**。合作请加 QQ **2725325807**，或发邮件至 [2725325807@qq.com](mailto:2725325807@qq.com)，请注明来意。说说想做的事就好。

## 从哪里开始

- 想晒成绩、聊黄高的记忆、找人一起做赛道？欢迎到[讨论区](https://github.com/Zhaojiale-pku/NanhuGP/discussions/1)来坐坐。
- 碰到了问题，或者有一条具体建议？可以[写一条 Issue](https://github.com/Zhaojiale-pku/NanhuGP/issues/new/choose)。告诉我们当时选了什么车、跑哪条路、发生了什么。暂时找不到复现方法也没关系。
- 想试着改游戏？文档、操作提示、小范围的场景调整都很适合第一次提交。如果你想做整张新图，先发一张路线草稿聊聊，常常能省下不少返工。

## 第一次发 Pull Request

举个例子，想帮大家看清八弯竞速的刹车标记，可以这样做。

1. 点 [Fork](https://github.com/Zhaojiale-pku/NanhuGP/fork)，把项目复制到自己的 GitHub 账号。再点自己仓库里的 Code，把副本克隆到电脑上。已有协作权限的朋友也可以直接在项目里建分支。
2. 打开项目目录，新建分支。先按 [README](README.md) 跑一次，截图留作对照。
3. 调整标记，开同一辆车用相同天气再跑一次。确认车道、计时和原来的落点仍然正常。
4. 提交这次的改动，推到自己的分支。下面是示例，实际文件请按你的改动选择。

```powershell
git switch -c track/braking-sign
# 修改、运行和检查完，再执行下面的命令
git status --short
git add -p
git diff --cached --check
git commit -m "让八弯竞速的刹车标记在雨夜更清楚"
git push -u origin track/braking-sign
```

5. 在 GitHub 点 **Compare & pull request**，目标选 `Zhaojiale-pku/NanhuGP` 的 `main`。说说改了什么、怎么验证、还有什么想请别人帮忙看。可以先开草稿。大家能在里面讨论，维护者确认后再合并。后续调整继续推到同一分支就行。

[GitHub 的 Fork 指南](https://docs.github.com/zh/pull-requests/how-tos/work-with-forks/fork-a-repo) · [从 Fork 发起合并请求](https://docs.github.com/zh/pull-requests/collaborating-with-pull-requests/proposing-changes-to-your-work-with-pull-requests/creating-a-pull-request-from-a-fork)

## 哪些信息能帮上忙

| 做了什么 | 可以分享什么 |
| --- | --- |
| 菜单和操作 | 一张前后对照图，写几步怎么进、怎么退。 |
| 驾驶手感 | 相同车辆、路线、天气、辅助和极速档下，两次进弯的区别。 |
| 车、建筑、灯光 | 参考资料、来源，以及车库或赛道上的实际效果。 |
| 存档和影车 | 换档、重启和回放的结果。测试工具可以生成独立档案。 |
| 赛道 | 试过哪些弯、断桥、检查点和对手，改动会不会影响旧圈速。 |

没有合适的显卡或手柄，写明能试到哪一步就好。[工程与测试](docs/development.md)里有专门的无窗口用例。

## 署名与贡献授权

你创作的内容，著作权依然属于你。署名会留在项目的 Git 记录里。项目公开源码，欢迎非商业使用与协作。商业使用前，请先取得 Jiale Zhao 的书面许可。详见[项目许可](LICENSE)。

我们希望大家事先了解作品将来的用途。为了让《南湖飞车》以后也可以正式发行，在合并原创贡献之前，会请你在 Pull Request 里确认下面这段授权。**聊天、报问题、提建议或创建 Fork 都不需要作这项授权。**

> 我有权提交本次原创贡献，并按本项目许可供公众非商业使用。我另行非独占、免费地授权 Jiale Zhao，在全球范围及相关著作权保护期内，为开发、维护、宣传和发行《南湖飞车》及其后续版本，复制、修改、改编、编译、展示、发行、通过网络传播及商业使用本次原创贡献，并就上述用途向项目的合作开发者、发行商、平台和最终用户再许可。我的署名随项目贡献记录保留。另列的第三方材料按各自许可处理。

如果作品属于团队，或你希望另行约定使用方式，欢迎先联系我们。我们会等授权范围明确后再合并相关内容。

## 分享素材和保护隐私

新加的素材请附上作者、原始链接、许可和修改说明，方便一直保留原作者的署名。[第三方说明](THIRD_PARTY.md)有现成的例子。素材确认无误后，运行 `python -X utf8 tools/assets.py --index` 更新清单，看看差异是否符合预期。

提交时只选打算公开的文件。成品程序、生成的 `data`、个人存档、原始私人照片、本机路径和密钥留在自己电脑上就好。遇到可能涉及隐私的问题，欢迎先私下发邮件。
