# 课溯《第七章》流畅版

成片为 1920 × 1080，180 秒。五段软件界面用 48 帧/秒逐帧渲染，其余镜头沿用原片的 24 帧/秒。MP4 采用可变帧率，部分播放器的属性栏会显示平均帧率 32。音频从原片直接复制。软件界面为参照项目截图绘制的动画，回听为文字节选和声音设计。

## 生成成片

在 Linux 或 Windows 的 WSL 中，解压后进入源码目录。建议使用 FFmpeg 7.1 或兼容版本，预留 3 GB 空间，至少 4 GB 可用内存。需安装 Noto Sans CJK SC、Noto Serif CJK SC、DM Mono、Caveat、Inter 与 Liberation Sans 字体以匹配字宽。

```bash
sudo apt-get install g++ libcairo2 ffmpeg python3-numpy python3-scipy python3-pil fonts-noto-cjk fonts-liberation2 fonts-dejavu-core
bash render.sh
```

无参数时会先用 original 目录里的原版源码和 score.py 重建原片，再生成流畅版。如果已有原版 MP4，可用以下命令直接更新五段界面。参数只适用于这部片子的 24 帧原版。重新运行会覆盖同名生成文件。

```bash
bash render.sh /path/to/VeriLecture_第七章.mp4
```

输出为 VeriLecture_第七章_流畅版.mp4。生成后 verify.py 会对比两版音频数据与时间戳，检查帧时间，并核对保留镜头的解码画面。

## 界面镜头

| 时间（秒） | 内容 |
| --- | --- |
| 37.5–52.5 | 音频导入、选择文件、开始处理 |
| 62.5–72.5 | 原始转写与时间点 |
| 92.5–110 | 考试重点与回听 |
| 130–135 | 导出 Markdown |
| 157.5–170 | 产品全景 |

surface.h 在固定的四倍分辨率画布上完成排版，生成多级缩小版本。product.h 对整个屏幕执行平移与缩放，阅读时暂停。app.h 将交互反馈与固定界面分开。shots.sh 只渲染以上时段。stitch.py 复用原片的其他画面与音轨，重建变帧率时间表。静帧预览可用以下命令。

```bash
bash compile.sh
python3 preview.py 39 49 63 66 71 94 101 108 132 164
```

参考 [课溯项目](https://github.com/xiajiadi/verilecture-v3) 的 v0.3.0-alpha.4 说明和 docs/screenshots 目录下的实机界面。片中聊天、笔记、机器、播放波形和处理速度为剧情演绎。原片中的课程记录只用作产品演示。
