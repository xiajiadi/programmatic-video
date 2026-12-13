# 星星琴 · ChatGPT 创意短片

3 分钟，1920 × 1080，24 帧/秒，48 kHz 双声道。所有人物、场景、转场、乐器与音效都由程序合成。片中聊天窗口和对话为剧情演绎，屏幕上的 JavaScript 是概念示例。成片没有配音。

## 重新生成

在 Linux 或 Windows 的 WSL 中解压，在源码目录运行。示例依赖适用于 Debian / Ubuntu。字体替换可能造成文字位置变化。建议至少预留 1 GB 磁盘空间。

```bash
sudo apt-get install g++ libcairo2 ffmpeg fonts-noto-cjk fonts-dejavu-core fonts-liberation2 python3-numpy python3-scipy python3-pil
bash render.sh
```

输出为当前目录的 ChatGPT_星星琴.mp4。再次执行会覆盖同名输出与中间文件。编译和生成过程无需额外下载媒体。

## 从几个镜头开始改

```bash
bash compile.sh
mkdir -p test
python3 preview.py 12 23 52 73 91 125 145 153 178
```

参数是秒数。单帧预览保存在 test 目录，拼图名为 preview.png。完整渲染按 114 秒分段，可执行 bash render.sh first 或 bash render.sh second 更新某一段。修改配乐后运行 python3 score.py。两个片段和音轨都存在时，使用 bash render.sh merge 合成。

| 文件 | 内容 |
| --- | --- |
| film.cpp | 以秒为时间轴的场景调度，多线程渲染，输出帧序列 |
| canvas.h | Cairo 画布，矢量图形、中文字体、缓动与相机变换 |
| world.h | 城市、列车、月亮、女孩与猫 |
| room.h | 开场、眼睛、电脑桌和模拟的对话界面 |
| musicbox.h | 星星琴、发声波纹、银河漩涡与调试段落 |
| voyage.h | 平板、手势、鲸鱼的分段运动、海面与片尾 |
| finish.h | 辉光、暗角、抖动与淡出 |
| score.py | 120 BPM 原创配乐、音效合成和混响 |
| compile.sh / render.sh | 编译与 FFmpeg 编码合成 |

## 节拍

每拍 0.5 秒，每小节 2 秒。第 40、42、44 秒是第一次触星。第 46 秒开始上行音阶。第 76 秒停奏，第 89 秒恢复单音。第 121 至 127 秒手指划过七颗星，第 134 秒鲸鱼出现。第 158 秒回到阳台，第 174 秒进入品牌收尾。画面与配乐各自在代码中按时间触发，改动节奏时应同步调整。
