#!/bin/bash
set -eo pipefail
render_segment(){
./film 1920 $(awk -v v="$1" 'BEGIN {print v*24}') $(awk -v v="$2" 'BEGIN {print v*24}') | ffmpeg -v error -y -f rawvideo -pix_fmt bgr0 -s 1920x1080 -r 24 -i - -c:v libx264 -preset veryfast -crf 18.7 -pix_fmt yuv420p -threads 4 -g 48 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf scale=out_color_matrix=bt709 "$3.mp4"
}
case "${1:-all}" in
first) render_segment 0 30 first ;;
segment) render_segment "$2" "$3" "$4" ;;
merge) printf "file 'first.mp4'\nfile 'part2.mp4'\nfile 'part3.mp4'\n" > clips.txt
ffmpeg -v error -y -f concat -safe 0 -i clips.txt -i score.wav -c:v copy -c:a aac -b:a 224k -movflags +faststart VeriLecture_第七章.mp4 ;;
all) bash compile.sh; bash render.sh first; bash render.sh segment 30 82.5 part2; bash render.sh segment 82.5 180 part3; python3 score.py; bash render.sh merge ;;
esac
