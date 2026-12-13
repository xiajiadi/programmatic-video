# 从一张预览到完整成片

下列命令从仓库根目录运行。01 使用 Windows 的 Edge、WebGL2 和系统 AAC 编码器，按 [Astra 的说明](../cases/01-astra/README.md)操作。02 和 03 使用 Linux 或 WSL，输出会覆盖各自目录中的同名生成文件。首次使用建议保留 5 GB 空间。

## 安装与预览

在 Debian 13 或配有 FFmpeg 7.1 的兼容环境使用以下命令。发行版自带的 Python 需能导入这些包。可另装 libqrencode4 和 libzbar0 检查片尾二维码，默认渲染直接读取已存档的 qr.h。

```bash
sudo apt-get update
sudo apt-get install g++ libcairo2 fontconfig ffmpeg fonts-noto-cjk fonts-dejavu-core fonts-liberation2 python3-numpy python3-scipy python3-pil
bash tools/run.sh 02 preview
bash tools/run.sh 03 preview
```

每个案例内会出现一张 preview.png 和六张 test/*.png。脚本会临时让 Fontconfig 加载 [Inter、DM Mono 与 Caveat](../resources/fonts/)，退出时移除临时配置。三个字体目录各自附有 OFL 许可证。要改预览时刻，编辑 run.sh 中的 stills 数组。预览宽 800 像素，最终排版以全尺寸渲染为准。

## 完整渲染

```bash
bash tools/run.sh 02 render
bash tools/run.sh 03 render
python3 tools/check.py 02 cases/02-star-piano/ChatGPT_星星琴.mp4 --decode
python3 tools/check.py 03 cases/03-verilecture/VeriLecture_第七章_流畅版.mp4 --decode
```

02 的画面按 114 秒拆成两段。03 先生成 24 fps 原版，取用相同的音轨，仅重绘五个软件镜头。请保留中间文件直到 verify.py 通过。单独重做片段的办法见 [02 渲染说明](../cases/02-star-piano/RENDER.md) 和 [03 渲染说明](../cases/03-verilecture/RENDER.md)。

## 核对发行文件与重做分镜

```bash
python3 tools/check.py 01 cases/01-astra/download/GPTAstra100_4K.mp4 --release
python3 tools/check.py 02 StarPiano-1080p.mp4 --release
python3 tools/check.py 03 ChapterSeven-1080p.mp4 --release
python3 tools/storyboard.py cases/01-astra cases/01-astra/download/GPTAstra100_4K.mp4
python3 tools/storyboard.py cases/02-star-piano StarPiano-1080p.mp4
python3 tools/storyboard.py cases/03-verilecture ChapterSeven-1080p.mp4
```

每个 shots.tsv 按制表符分隔六列，依次是起点秒数、终点秒数、截帧秒数、标题、画面调度和声音提示。区间首尾相接。脚本从母版截取 960 × 540 的 JPEG，同时更新 storyboard.md。不同版本的编译器、编码器、驱动和字体会改变个别像素和压缩文件，因此仅对未经修改的发行文件开启 --release。网页版本经过压缩，校验时用 Releases 中的母版。

参考环境为 Debian 13 x86_64、GCC 14.2、FFmpeg 7.1.6、NumPy 2.3.5、SciPy 1.17.0 和 Pillow 13.0.0。渲染代码使用 C++17、OpenMP 与 Cairo。界面动画的整段运动需要在播放器中检查，单帧用来核对构图、字号和遮挡。
