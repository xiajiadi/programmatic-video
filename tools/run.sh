#!/usr/bin/env bash
# Run the supplied Linux renderers in their own working directories.
set -euo pipefail
base=$(cd "$(dirname "$0")/.." && pwd)
case "${1:-}" in
  02) case_dir=02-star-piano; stills=(12 73 125 147 163 177) ;;
  03) case_dir=03-verilecture; stills=(19 48 67 104 125 164) ;;
  *) echo 'Usage: bash tools/run.sh 02|03 [preview|render]' >&2; exit 2 ;;
esac
for cmd in g++ python3 ffmpeg ffprobe fc-match; do command -v "$cmd" >/dev/null || { echo "Missing $cmd" >&2; exit 1; }; done
cd "$base/cases/$case_dir"
config=$(mktemp)
trap 'rm -f "$config"' EXIT
python3 - "$config" "$base/resources/fonts" <<'PY'
from pathlib import Path
from xml.sax.saxutils import escape
import sys
Path(sys.argv[1]).write_text('<fontconfig><include>/etc/fonts/fonts.conf</include><dir>'+escape(sys.argv[2])+'</dir></fontconfig>')
PY
export FONTCONFIG_FILE="$config"
for name in 'Noto Sans CJK SC' 'Noto Serif CJK SC' 'DejaVu Sans Mono' 'Liberation Sans' 'Inter' 'Caveat' 'DM Mono'; do
  actual=$(fc-match -f '%{family}' "$name")
  [[ "$actual" == *"$name"* ]] || { echo "Missing font $name (found $actual)" >&2; exit 1; }
done
case "${2:-preview}" in
  preview) bash compile.sh; mkdir -p test; python3 preview.py "${stills[@]}"; echo "$PWD/preview.png" ;;
  render) python3 -c 'import numpy, scipy'; bash render.sh ;;
  *) echo 'Expected preview or render' >&2; exit 2 ;;
esac
