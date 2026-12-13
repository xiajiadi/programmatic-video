#!/bin/bash
set -euo pipefail
for range in "37.5 52.5" "62.5 72.5" "92.5 110" "130 135" "157.5 170"
do
 read -r a b <<< "$range"
 echo "Rendering $a to $b"
 ./film 1920 $(awk -v v="$a" 'BEGIN {print v*48}') $(awk -v v="$b" 'BEGIN {print v*48}') | ffmpeg -loglevel error -y -f rawvideo -pix_fmt bgr0 -s 1920x1080 -r 48 -i - -c:v libx264 -preset veryfast -crf 18.7 -pix_fmt yuv420p -threads 4 -g 96 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf scale=out_color_matrix=bt709 "ui$a.mp4"
done
