#!/bin/bash
set -eo pipefail
render_segment(){
./film 1920 $(($1*24)) $(($2*24)) | ffmpeg -v error -y -f rawvideo -pix_fmt bgr0 -s 1920x1080 -r 24 -i - -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -threads 4 -g 48 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf scale=out_color_matrix=bt709 "$3.mp4"
}
case "${1:-all}" in
first) render_segment 0 114 first ;;
second) render_segment 114 180 second ;;
merge) printf "file 'first.mp4'\nfile 'second.mp4'\n" > clips.txt
ffmpeg -v error -y -f concat -safe 0 -i clips.txt -i score.wav -c:v copy -c:a aac -b:a 224k -movflags +faststart ChatGPT_星星琴.mp4 ;;
all) bash compile.sh; bash render.sh first; bash render.sh second; python3 score.py; bash render.sh merge ;;
esac
