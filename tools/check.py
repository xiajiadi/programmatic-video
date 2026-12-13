"""Check streams, optionally compare an unmodified release to its published hash."""
import argparse
import hashlib
import json
import subprocess
from pathlib import Path

specs = {
    '01': (3840, 2160, 210, 6300, 'cd9449bf0f9c91ba6046ed0ed46ab1f39420a4eba54f44cea28a8346a8831d9d'),
    '02': (1920, 1080, 180, 4320, 'aea090c04d95770ee066af07a8caecafea62e4e03a242a883435f96d6a817c70'),
    '03': (1920, 1080, 180, 5760, '1e2670ebfc23531415e01405178e3857874c9d7aed5c288199420a5f8341dca7'),
}
parser = argparse.ArgumentParser()
parser.add_argument('case', choices=specs)
parser.add_argument('file', type=Path)
parser.add_argument('--release', action='store_true', help='check exact published bytes')
parser.add_argument('--decode', action='store_true', help='decode all frames and audio packets')
args = parser.parse_args()
width, height, seconds, frames, sha = specs[args.case]
streams = json.loads(subprocess.check_output(['ffprobe', '-v','error','-show_streams','-of','json',args.file]))['streams']
video, = [s for s in streams if s['codec_type']=='video']
audio, = [s for s in streams if s['codec_type']=='audio']
if (video['width'],video['height'],int(video['nb_frames']),video['codec_name']) != (width,height,frames,'h264'):
    raise SystemExit('Unexpected video format, dimensions or frame count')
if audio['codec_name']!='aac' or audio['channels']!=2 or any(abs(float(s['duration'])-seconds)>.08 for s in (video,audio)):
    raise SystemExit('Unexpected audio format or track duration')
if args.release:
    digest = hashlib.sha256()
    with args.file.open('rb') as src:
        for block in iter(lambda: src.read(1048576), b''):
            digest.update(block)
    if digest.hexdigest()!=sha:
        raise SystemExit('Release SHA-256 mismatch')
if args.decode:
    subprocess.run(['ffmpeg','-v','error','-xerror','-i',args.file,'-map','0:v','-map','0:a','-f','null','-'],check=True)
print(f'OK {args.case} {width}×{height}, {seconds}s, {frames} frames, stereo AAC')
