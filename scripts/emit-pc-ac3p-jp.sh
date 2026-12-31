#!/usr/bin/env bash
# Emit Japanese AC3P with the M3-A and optional M3-C replacements.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
GAME="ac3p-jp"
BUILD_ROOT="${BUILD_ROOT:-$ROOT/build-pc}"
. "$ROOT/scripts/common.sh"

[ "$GAME" = ac3p-jp ] || die "this emitter is reserved for the ac3p-jp target"
need_tool
[ -f "$ELF" ] || die "no $ELF — run GAME=ac3p-jp scripts/01-extract-decrypt.sh first"
case "$FPS_LOOP" in
    0|1) ;;
    *) die "FPS_LOOP must be 0 or 1 (got: $FPS_LOOP)" ;;
esac

EXPECTED_GEN="$ROOT/games/ac3p-jp/generated"
[ "$(realpath -m "$GEN")" = "$(realpath -m "$EXPECTED_GEN")" ] || \
    die "refusing to clean unexpected generated directory: $GEN"
rm -rf -- "$GEN"
mkdir -p "$GEN"
REPLACE_FOR_EMIT="$REPLACE_LIST"
if [ "$FPS_LOOP" = 0 ]; then
    REPLACE_FOR_EMIT="$(mktemp "$REPORTS/.replace-ac3p-jp.XXXXXX")"
    trap 'rm -f "$REPLACE_FOR_EMIT"' EXIT
    awk '
        $0 == "# FPS_LOOP_BEGIN" { in_fps = 1; next }
        $0 == "# FPS_LOOP_END"   { in_fps = 0; next }
        !in_fps { print }
    ' "$REPLACE_LIST" > "$REPLACE_FOR_EMIT"
fi

info "emitting $TITLE (FPS_LOOP=$FPS_LOOP) with replacements from $REPLACE_LIST"
"$AR" emit "$ELF" "$GEN" "$PREFIX" --replace "@$REPLACE_FOR_EMIT" | tee "$REPORTS/emit-pc-ac3p-jp.txt"
if [ "$FPS_LOOP" = 1 ]; then
    python3 "$ROOT/scripts/fps-loop.py" ac3p-jp "$GEN"
    info "generated the ac3p-jp 30 Hz simulation / high-rate render loop"
fi
info "emitted $(find "$GEN" -maxdepth 1 -name '*.c' | wc -l) C translation units"
