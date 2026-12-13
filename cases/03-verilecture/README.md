[← 案例集](../../)　/　03　/　产品宣传片

# 第七章　·　课溯 VeriLecture

**「第七章，老师说考吗？」** 班群里有人问，纸上的笔记只记到第六章。一段 29 分 03 秒的课堂录音，答案藏在第 40 秒。

[▶ 在线观看](https://xiajiadi.github.io/verilecture-v3/#film)　·　[下载 1080p 流畅版](https://github.com/xiajiadi/programmatic-video/releases/download/v2.0.0/ChapterSeven-1080p.mp4)　·　[19 组分镜](storyboard.md)　·　[课溯项目](https://github.com/xiajiadi/verilecture-v3)

[![课溯，点击播放宣传片](stills/05.jpg)](https://xiajiadi.github.io/verilecture-v3/#film)

## 故事怎样变成一段产品演示

| 问题 | 证据 | 回答 |
| --- | --- | --- |
| ![缺了一章的笔记](stills/03.jpg) | ![重点与回听入口](stills/11.jpg) | ![补上了出处](stills/17.jpg) |
| 纸上的空白说明为什么要找。 | 从重点点回对应时间。 | 补上的时间戳让同学也能核对。 |

1. **开场 30 秒**　[props.h](props.h) 把机械计数器、手机消息与纸页放进同一张桌面。录音时长先给观众一个尺度，手动拖动进度条交代查找的困难。
2. **30 至 92.5 秒**　从卷盘的弧线过渡到铜色声线与墨绿标志。交替展示导入、芯片、本地转写、授权与纸条归类。[director.h](director.h) 调度镜头，[light.h](light.h) 与 [end.h](end.h) 等文件绘制场景。整体以 96 BPM 组织，四拍一小节，72 小节。
3. **92.5 至 130 秒**　在重点列表停下。108.75 秒点击回听，卷盘倒转到录音 00:40，再用原话节选揭晓答案。这里的 00:40 是课堂录音时间，影片里约在 01:50 开始回溯。
4. **最后 50 秒**　导出 Markdown，回到班群和纸面，补上遗漏的第七章。产品全景保持稳定，片尾二维码指向课溯仓库。

### 实机参考

动画以 [Windows 界面存档](https://github.com/xiajiadi/verilecture-v3/tree/246f551589c8fa90158fa520ae0c58443c16a035/docs/screenshots) 为依据，分别参照 [导入](https://github.com/xiajiadi/verilecture-v3/blob/246f551589c8fa90158fa520ae0c58443c16a035/docs/screenshots/audio-import-selected.png)、[原始转写](https://github.com/xiajiadi/verilecture-v3/blob/246f551589c8fa90158fa520ae0c58443c16a035/docs/screenshots/result-transcript-source.png) 与 [重点回听](https://github.com/xiajiadi/verilecture-v3/blob/246f551589c8fa90158fa520ae0c58443c16a035/docs/screenshots/result-points-trace.png)。界面由程序重新绘制，群聊、波形与处理耗时服务于叙事。回听使用字幕节选和声音设计，不含课堂录音。

## 从初版到流畅版

初版的软件界面在推近时出现了字形和按钮细微跳动。修订目标很窄，只改软件镜头，保留故事、节奏和音轨。两套实现都在工程里。

| 读代码的顺序 | 改动 |
| --- | --- |
| [初版](original/product.h) → [流畅版](product.h) | 界面在同一平面上移动。五次缓动曲线让移动开始与结束时的速度、加速度都回到零。 |
| [固定排版](surface.h) → [界面交互](app.h) | 每个版面在四倍画布上排版一次，逐级缩小缓存，运镜时整张采样。光标与播放反馈单独更新。 |
| [重绘](shots.sh) → [拼接](stitch.py) | 导入、转写、重点、导出和全景共 60 秒改为 48 fps，其余 120 秒沿用 24 fps。 |
| [校验](verify.py) | 比较两版音频包与时间戳，逐帧核对原样保留的镜头，并检查最终时间表。 |

![带时间点的原始转写](stills/08.jpg)

观察上图对应的转写镜头。63.77 至 66.42 秒推进，66.42 至 67.94 秒停稳阅读，随后再靠近下一行。观察文字与左边时间戳的相对位置，能分辨整屏移动与局部跳字。

## 复现与验收

[安装依赖](../../tools/)后，在仓库根目录运行以下命令。完整流程先由 [original](original/) 和共用的 score.py 重建原版，再局部重绘并验证。播放器可能显示平均 32 fps，实际是变帧率。

```bash
bash tools/run.sh 03 preview
bash tools/run.sh 03 render
```

输出为本目录的 VeriLecture_第七章_流畅版.mp4。验收结果为 5,760 帧，原样保留的 2,880 帧均匹配，音频包内容和时间戳一致。要只重做五段界面，请参照[分段渲染说明](RENDER.md)。二维码数据在 [qr.h](qr.h)，重建和扫码验证分别见 [qr.py](qr.py) 与 [verifyqr.py](verifyqr.py)。

[截帧时间表](shots.tsv)　·　[初版渲染程序](original/render.sh)　·　[最终渲染程序](render.sh)
