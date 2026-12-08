#!/usr/bin/env bash
#
# Run the MetaModule code paths of the modules whose port needed patches, on the
# desktop: the patched upstream sources from ./build.sh, built with METAMODULE
# defined against stand-ins for the SDK's AsyncThread and file browser (stub/),
# under AddressSanitizer and UBSan. Runs upstream's own smoke tests plus
# smoke_pellicula_mm.cpp (pellicula has no upstream smoke test).
#
#   ./build.sh && RACK_DIR=/path/to/Rack-SDK tools/hosttest/run.sh
#
# smoke_imber's worker_not_realtime check is expected to fail: it inspects the
# desktop thread that the MetaModule build deliberately does not start.

set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
SRC="${SRC:-$HERE/../../.work/port/upstream-src}"
: "${RACK_DIR:?set RACK_DIR to a Rack 2 SDK}"
OUT="$(mktemp -d)"
cp -r "$SRC/." "$OUT/"
cp "$HERE/smoke_pellicula_mm.cpp" "$OUT/test/"
cd "$OUT/test"
status=0
for t in smoke_pellicula_mm smoke_tabes smoke_perge smoke_imber smoke_vates vates_invariants; do
	g++ -std=c++17 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -DMETAMODULE \
		-I"$HERE/stub" -I"$RACK_DIR/include" -I"$RACK_DIR/dep/include" "$t.cpp" -o "$t" \
		-L"$RACK_DIR" -lRack -Wl,-rpath,"$RACK_DIR" -lpthread
	if ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 ./"$t" --no-header > "$t.log" 2>&1; then
		echo "$t: $(grep -c ',PASS' "$t.log") pass"
	else
		echo "$t: $(grep -c ',PASS' "$t.log") pass, failed:"; grep -v ',PASS' "$t.log" | head -5
		status=1
	fi
done
exit $status
