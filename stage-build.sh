#!/bin/sh
# Stage the AgenticMBD artifacts the SIL suite (tests/) reads from build/:
# ELF, A2L, HEX, DBC, generated sources and the design pins.csv.
# Usage: ./stage-build.sh [outdir]   (default: build)
set -eu
cd "$(dirname "$0")"
out=${1:-build}
rtw=AgenticMBD_dk5744p_tlc_rtw
pins=reqs/docs/design/pins.csv

for f in AgenticMBD.elf AgenticMBD.a2l AgenticMBD.hex "$rtw/AgenticMBD.dbc" "$pins"; do
    [ -f "$f" ] || { echo "stage-build: missing $f (run the model build first)" >&2; exit 1; }
done

mkdir -p "$out/src"
cp AgenticMBD.elf AgenticMBD.a2l AgenticMBD.hex "$rtw/AgenticMBD.dbc" "$pins" "$out/"
cp "$rtw"/*.c "$rtw"/*.h "$out/src/"
