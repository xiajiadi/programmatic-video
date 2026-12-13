"""Extract a storyboard from the final video. Usage: python3 tools/storyboard.py CASE MASTER"""
import csv, subprocess, sys
from pathlib import Path
folder, master = map(Path, sys.argv[1:])
(folder / 'stills').mkdir(exist_ok=True)
def stamp(s):
    minutes, seconds = divmod(float(s), 60)
    return f"{int(minutes):02}:{seconds:05.2f}".rstrip("0").rstrip(".")
lines = ['# 分镜与声音设计', '', '左图取自最终成片。区间按剪辑时间划分，点击图片查看大图。', '', '| 成片截帧 | 时间与调度 |', '| --- | --- |']
with (folder / 'shots.tsv').open(encoding='utf-8') as f:
    previous = 0.
    for i, (a, b, t, title, action, cue) in enumerate(csv.reader(f, delimiter='\t'), 1):
        assert previous == float(a) <= float(t) < float(b)
        previous = float(b)
        name = f'stills/{i:02}.jpg'
        subprocess.run(['ffmpeg', '-v', 'error', '-y', '-threads', '2', '-ss', t, '-i', str(master),
                        '-frames:v','1','-vf','scale=960:540:flags=lanczos','-q:v','3',str(folder/name)], check=True)
        lines.append(f'| [<img src="{name}" width="460" alt="{title}，{stamp(t)}">]({name}) | **{stamp(a)}–{stamp(b)}　{title}**<br>{action}<br>声音与节奏 · {cue}<br>截帧 {stamp(t)} |')
(folder/'storyboard.md').write_text('\n'.join(lines)+'\n', encoding='utf-8')
