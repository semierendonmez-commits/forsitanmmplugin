#!/usr/bin/env bash
#
# Rebuild the forsitan .mmplugin from source, reproducibly.
#
# Both the upstream plugin and the MetaModule SDK are pinned to exact commits,
# so this produces the plugin that is checked in here: every file inside it is
# byte-identical (only the archive's own timestamps differ). To port a newer
# upstream release, change UPSTREAM_REF, run it, and read what mmport reports:
# an overlay patch that no longer applies stops the build on purpose.
#
# Needs: git, python3, cmake, ninja (optional), and an SVG rasterizer
# (rsvg-convert, resvg, inkscape, or the cairosvg Python package).
# The ARM toolchain (arm-none-eabi-gcc 12.3) is downloaded into ~/.mmport if
# a 12.x toolchain is not already on PATH.

set -euo pipefail

UPSTREAM_URL=https://github.com/gosub/forsitan-modulare
UPSTREAM_REF=c642f12512a9484ec9bf92aec5ae843ba62b5163   # v2.17.0

SDK_URL=https://github.com/4ms/metamodule-plugin-sdk
SDK_REF=5c552ef4f56c0e6ce9700f85777848d4585797b4        # SDK 2.4.0

HERE="$(cd "$(dirname "$0")" && pwd)"
WORK="${WORK:-$HERE/.work}"

fetch() {   # fetch <url> <ref> <dir>: shallow checkout of one exact commit
	local url=$1 ref=$2 dir=$3
	if [ "$(git -C "$dir" rev-parse HEAD 2>/dev/null || true)" = "$ref" ]; then
		return
	fi
	rm -rf "$dir"
	git init -q "$dir"
	git -C "$dir" remote add origin "$url"
	git -C "$dir" fetch -q --depth 1 origin "$ref"
	git -C "$dir" checkout -q FETCH_HEAD
}

mkdir -p "$WORK"
echo "upstream  $UPSTREAM_REF"
fetch "$UPSTREAM_URL" "$UPSTREAM_REF" "$WORK/forsitan-modulare"
echo "sdk       $SDK_REF"
fetch "$SDK_URL" "$SDK_REF" "$WORK/metamodule-plugin-sdk"
git -C "$WORK/metamodule-plugin-sdk" submodule update -q --init --recursive --depth 1

PLUGIN_VERSION=2.17.0     # tracks the upstream release
FIRMWARE=2.4              # SDK 2.4.0 needs MetaModule firmware 2.4.0 or later
OUT="forsitan-v$PLUGIN_VERSION-fw-$FIRMWARE.mmplugin"

export MMPORT_SDK_DIR="$WORK/metamodule-plugin-sdk"
# Who maintains this port: the 4ms plugin site uses these as the contact for
# the MetaModule build. Upstream's author is credited in the description.
export MMPORT_MAINTAINER="Semi Erendönmez"
export MMPORT_MAINTAINER_URL="https://github.com/semierendonmez-commits/forsitanmmplugin"
rm -rf "$WORK/port"
PYTHONPATH="$HERE/tools" python3 -m mmport "$WORK/forsitan-modulare" -o "$WORK/port"

rm -f "$HERE"/forsitan*.mmplugin
cp "$WORK/port/metamodule-plugins/forsitan.mmplugin" "$HERE/$OUT"
echo
echo "wrote $HERE/$OUT"
