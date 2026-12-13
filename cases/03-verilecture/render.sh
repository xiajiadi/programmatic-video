#!/usr/bin/env bash
# Run in the source directory. With no argument the original cut is rebuilt.
set -euo pipefail
cd "$(dirname "$0")"
if [ "$#" -eq 0 ]; then
  cp score.py original/
  (cd original && bash render.sh)
  master="original/VeriLecture_第七章.mp4"
else
  master=$1
fi
bash compile.sh
bash shots.sh
python3 stitch.py "$master"
python3 verify.py "$master"
