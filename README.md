# 程序生成视频　·　Programmatic Video

一台拍到明天的显示器，一架送给妹妹的星星琴，一段藏着考试范围的课堂录音。

这里收录用代码拍成的三部短片。每个案例都有独立的故事、渲染工程、分镜截图和制作记录。点画面进入对应工程，点分镜可以对着时间轴读代码。

| 电影 | 从哪里看起 |
| --- | --- |
| [<img src="cases/01-astra/stills/02.jpg" width="470" alt="Astra 100 的推理强度被拖到 Ultra 2×">](cases/01-astra/) | **01　[时间回执 · Astra 100](cases/01-astra/)**<br><br>一条来自明天的回执，能让时间倒流吗？<br><br>科幻短片　03:30　4K · 30 fps<br>JavaScript / Canvas / WebGL2<br><br>[4K 分卷](https://github.com/xiajiadi/programmatic-video/releases/tag/v1.0.0)　[7 组分镜](cases/01-astra/storyboard.md)　[虚拟拍屏拆解](cases/01-astra/#四个镜头是怎么拍出来的) |
| [<img src="cases/02-star-piano/stills/19.jpg" width="470" alt="女孩和猫乘着由星星连成的鲸鱼飞过海面">](cases/02-star-piano/) | **02　[星星琴 · ChatGPT](cases/02-star-piano/)**<br><br>妹妹问星星唱歌是什么声音。生日之前，哥哥决定做一架琴。<br><br>叙事动画　03:00　1080p · 24 fps<br>C++ / Cairo / Python<br><br>[下载成片](https://github.com/xiajiadi/programmatic-video/releases/download/v2.0.0/StarPiano-1080p.mp4)　[22 组分镜](cases/02-star-piano/storyboard.md)　[渲染流程](cases/02-star-piano/RENDER.md) |
| [<img src="cases/03-verilecture/stills/03.jpg" width="470" alt="笔记本上第七章被红笔圈起">](cases/03-verilecture/) | **03　[第七章 · 课溯](cases/03-verilecture/)**<br><br>班群里问「第七章考吗？」笔记停在了第六章。答案藏在录音的第 40 秒。<br><br>产品宣传片　03:00　1080p · 24/48 fps<br>C++ / Cairo / FFmpeg<br><br>[在线观看](https://xiajiadi.github.io/verilecture-v3/#film)　[下载成片](https://github.com/xiajiadi/programmatic-video/releases/download/v2.0.0/ChapterSeven-1080p.mp4)　[19 组分镜](cases/03-verilecture/storyboard.md) |

## 先试一个镜头

- **想知道屏幕怎么拍得像真的**　从 [Astra 的四组对照图](cases/01-astra/#四个镜头是怎么拍出来的)开始。左边是程序画出的桌面，右边是同一帧经过虚拟手机镜头的样子。
- **想看一场戏怎样跟上节拍**　读[星星琴的触星与停奏](cases/02-star-piano/)，再改 [film.cpp](cases/02-star-piano/film.cpp) 里的场景切点。
- **想让产品文字在推镜时保持稳定**　对照[课溯的原版](cases/03-verilecture/original/product.h)和[流畅版](cases/03-verilecture/product.h)，重点看转写页的两次推进和中间停留。

## 从源代码复现

下载 [ZIP](https://github.com/xiajiadi/programmatic-video/archive/refs/heads/main.zip) 或克隆仓库。成片单独存放在 [Releases](https://github.com/xiajiadi/programmatic-video/releases)，制作工程可以独立运行。

```bash
git clone https://github.com/xiajiadi/programmatic-video.git
cd programmatic-video
```

[Windows 上渲染 Astra](cases/01-astra/#在-windows-上渲染)　·　[Linux / WSL 安装、预览与成片校验](tools/)　·　[复现记录](REPRODUCTION.md)　·　[新增案例](CASE_TEMPLATE.md)

装好依赖后，用以下命令各生成六张预览。将 preview 改为 render 即可渲染全片。

```bash
bash tools/run.sh 02 preview
bash tools/run.sh 03 preview
```

本仓库由原 gptastra100-time-reversal 仓库更名扩展，保留 [Astra 的原始目录快照](https://github.com/xiajiadi/programmatic-video/tree/198de8f88d5297b8d9cf71a457ca432bdbf3b9e8) 和提交历史。独立创作，片中虚构界面及情节不代表产品承诺。Astra 的上游代码、字体及第三方素材归属见[案例说明](cases/01-astra/)和[许可证](LICENSE)。附带字体的许可与字体放在同一目录。
