#!/usr/bin/env bash
# Build every sample in src/ to WebAssembly, then decompile each with NotDec.
#
# For every program <name> the directory out/<name>/ gets:
#   <name>.wasm       the compiled module
#   <name>.opt.ll     LLVM IR from --tr-level=1  (lifted + simple optimizations, no type recovery)
#   <name>.ll         LLVM IR from --tr-level=$TR_LEVEL (type recovery)
#   <name>.c          decompiled C from --tr-level=$TR_LEVEL
#   notdec_*.log      NotDec output for each of the three runs
#   original_run.txt  output of the original .wasm under wasmtime (if installed)
# A result file is only kept if that NotDec run succeeded.
#
# Usage:  ./run_all.sh                 # all samples
#         ./run_all.sh hello file      # only samples whose name contains "hello" or "file"
# Env:    WASI_SDK  (default /opt/wasi-sdk-20.0)
#         NOTDEC    (default ../../NotDec/build/bin/notdec relative to this script)
#         OPT       (default -O0)     TR_LEVEL (default 3)
#         TIMEOUT   (default 900 s)   FALLBACK (default 1: retry with interproc/SAT disabled)
set -u
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# This is for Ubuntu on Distrobox
WASI_SDK="${WASI_SDK:-/opt/wasi-sdk}"
# This is for Fedora
# WASI_SDK="${WASI_SDK:-/opt/wasi-sdk-20.0}"
NOTDEC="${NOTDEC:-$HERE/../../NotDec/build/bin/notdec}"
CC="$WASI_SDK/bin/clang"
OPT="${OPT:--O0}"
TR_LEVEL="${TR_LEVEL:-3}"
TIMEOUT="${TIMEOUT:-900}"
FALLBACK="${FALLBACK:-1}"
OUT="$HERE/out"

[ -x "$CC" ]     || { echo "wasi-sdk clang not found at $CC (set WASI_SDK=...)"; exit 1; }
[ -x "$NOTDEC" ] || { echo "notdec not found at $NOTDEC (set NOTDEC=...)"; exit 1; }
mkdir -p "$OUT"

MODE=-
# decompile <wasm> <final-output-file> <tr-level> <log>
# The output format is chosen by NotDec from the file extension (.ll / .c).
decompile() {
  local wasm=$1 final=$2 lvl=$3 log=$4
  local tmp; tmp="$(dirname "$final")/.tmp_$(basename "$final")"
  rm -f "$tmp" "$final"
  timeout "$TIMEOUT" "$NOTDEC" "$wasm" -o "$tmp" --tr-level="$lvl" >"$log" 2>&1
  if [ $? -eq 0 ] && [ -s "$tmp" ]; then mv "$tmp" "$final"; MODE=full; return 0; fi
  rm -f "$tmp"
  if [ "$FALLBACK" = 1 ]; then
    echo "--- full run failed; retrying with NOTDEC_DISABLE_INTERPROC=1 NOTDEC_SAT_DISABLE=1 ---" >>"$log"
    NOTDEC_DISABLE_INTERPROC=1 NOTDEC_SAT_DISABLE=1 \
      timeout "$TIMEOUT" "$NOTDEC" "$wasm" -o "$tmp" --tr-level="$lvl" >>"$log" 2>&1
    if [ $? -eq 0 ] && [ -s "$tmp" ]; then mv "$tmp" "$final"; MODE=light; return 0; fi
    rm -f "$tmp"
  fi
  MODE=-
  return 1
}

SUMMARY="$OUT/results.txt"
printf "%-26s %-8s %-10s %-10s %-10s\n" "program" "wasm" "opt.ll" "ll" "c" | tee "$SUMMARY"

for src in "$HERE"/src/*.c; do
  name="$(basename "$src" .c)"
  if [ $# -gt 0 ]; then
    match=0; for f in "$@"; do case "$name" in *"$f"*) match=1;; esac; done
    [ $match = 1 ] || continue
  fi
  d="$OUT/$name"; mkdir -p "$d"
  wasm="$d/$name.wasm"

  if ! "$CC" --target=wasm32-wasi $OPT -nostdlib -I"$HERE/include" \
        -Wl,--no-entry -Wl,--export=_start -o "$wasm" "$src" >"$d/compile.log" 2>&1; then
    printf "%-26s %-8s %-10s %-10s %-10s\n" "$name" "FAIL" "-" "-" "-" | tee -a "$SUMMARY"
    continue
  fi

  if command -v wasmtime >/dev/null 2>&1; then
    mkdir -p "$d/sandbox"
    ( cd "$d/sandbox" && timeout 20 wasmtime --dir=. "../$name.wasm" a bb ccc >../original_run.txt 2>&1
      echo "[exit code $?]" >>../original_run.txt )
  fi

  r_opt=FAIL; r_ll=FAIL; r_c=FAIL
  decompile "$wasm" "$d/$name.opt.ll" 1          "$d/notdec_opt_ll.log" && r_opt="ok($MODE)"
  decompile "$wasm" "$d/$name.ll"     "$TR_LEVEL" "$d/notdec_ll.log"     && r_ll="ok($MODE)"
  decompile "$wasm" "$d/$name.c"      "$TR_LEVEL" "$d/notdec_c.log"      && r_c="ok($MODE)"
  printf "%-26s %-8s %-10s %-10s %-10s\n" "$name" "ok" "$r_opt" "$r_ll" "$r_c" | tee -a "$SUMMARY"
done

echo
echo "Results in: $OUT   (summary: $SUMMARY)"
echo "ok(full) = normal run, ok(light) = only succeeded with inter-procedural analysis disabled"
