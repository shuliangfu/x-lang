#!/usr/bin/env bash
# STD-135: std.datetime fixed-offset timezone gate — honesty leftover unused compiler-make →硬绿.
#
# Honesty: leftover unused compiler-make.sh sourced unused (no
# xlang_compiler_make) retired. Prefer product xlang_asm; pin XLANG_LINK_XLANG.
# Explicit bad XLANG / missing native = hard die (refuse leftover unused
# compiler-make / soft SKIP→OK / prefer-c / soft ensure rebuild). Product
# timezone.x -o exit0 = hard run (run=1). check / host-C archaeology = obs.
# Report: run=/obs=/skip=. G.7: complete existing resolve_shu; drop unused
# compiler-make.sh.
# PLATFORM: SHARED archaeology — Ubuntu gold still required.
# Usage: ./tests/run-std-datetime-timezone-gate.sh
set -euo pipefail
cd "$(dirname "$0")/.."
# shellcheck source=tests/lib/ci-host.sh
. tests/lib/ci-host.sh
# shellcheck source=tests/lib/dod-native-exe.sh
. tests/lib/dod-native-exe.sh

DOC="${XLANG_STD135_DATETIME_TIMEZONE_DOC:-analysis/archive/std/std-datetime-timezone-v1.md}"
MANIFEST="${XLANG_STD135_DATETIME_TIMEZONE_MANIFEST:-tests/baseline/std-datetime-timezone-manifest.tsv}"
MOD_X="std/datetime/mod.x"
DT_X="std/datetime/datetime.x"
LIB="tests/lib/std-datetime-timezone.sh"
SMOKE_X="tests/std-datetime/timezone.x"
SMOKE_C="tests/std-datetime/timezone_smoke_ok.c"
SMOKE_EXPECT=0

# shellcheck source=tests/lib/std-datetime-timezone.sh
. "$LIB"

RUN_OK=0
OBS=0
SKIP=0

die() {
  echo "std-datetime-timezone gate FAIL: $*" >&2
  std_datetime_timezone_emit_report "fail" "$RUN_OK" "$OBS" "$SKIP"
  exit 1
}

resolve_shu() {
  local cand abs root
  root=$(pwd)
  if [ -n "${XLANG:-}" ]; then
    case "$XLANG" in
      /*|[A-Za-z]:/*|[A-Za-z]:\*) abs="$XLANG" ;;
      *) abs="$root/$XLANG" ;;
    esac
    if dod_native_exe "$abs"; then
      echo "$abs"
      return 0
    fi
    return 1
  fi
  # Prefer product asm; refuse soft auto-make / prefer-c.
  # PLATFORM: SHARED — product path honesty; Ubuntu gold still required.
  for cand in ./compiler/xlang_asm ./compiler/xlang-c ./compiler/xlang; do
    case "$cand" in
      /*) abs="$cand" ;;
      *) abs="$root/$cand" ;;
    esac
    if dod_native_exe "$abs"; then
      echo "$abs"
      return 0
    fi
  done
  return 1
}

echo "=== STD-135: datetime timezone manifest ==="
for f in "$DOC" "$MANIFEST" "$LIB" "$MOD_X" "$DT_X" "$SMOKE_X" "$SMOKE_C"; do
  [ -f "$f" ] || die "missing $f"
done

for kw in STD-135 TimeZone timezone_from_name parse_offset_min to_zoned_fields; do
  grep -qF -- "$kw" "$DOC" 2>/dev/null || die "doc missing '$kw'"
done
grep -qF '## 4. Gate' "$DOC" 2>/dev/null || die "doc missing '## 4. Gate'"

sym_miss="$(std_datetime_timezone_symbols_ok "$MOD_X" "$DT_X" "$MANIFEST" || true)"
[ "${sym_miss:-0}" -eq 0 ] || die "symbol_miss=${sym_miss}"
echo "std-datetime-timezone manifest OK"

if [ "${XLANG_STD135_DATETIME_TIMEZONE_MANIFEST_ONLY:-0}" = "1" ]; then
  SKIP=1
  std_datetime_timezone_emit_report "ok" "$RUN_OK" "$OBS" "$SKIP"
  echo "std-datetime-timezone gate OK (manifest only)"
  exit 0
fi

XLANG_BIN="$(resolve_shu)" || die "no native xlang/xlang_asm/xlang-c (refuse soft SKIP→OK / soft auto-make)"
export XLANG="$XLANG_BIN"
export XLANG_LINK_XLANG="$XLANG_BIN"
echo "=== STD-135: smoke (XLANG=$XLANG_BIN; check/host-C obs; product -o hard) ==="

# Host-C archaeology = obs only; refuse leftover unused compiler-make.sh /
# soft ensure/auto-make rebuild. Product -o is the hard path.
# PLATFORM: SHARED archaeology — leave wrap body / ensure_std family alone.
if std_datetime_timezone_run_c_smoke; then
  echo "std-datetime-timezone c smoke OK (observational)"
else
  echo "std-datetime-timezone OBS c smoke (host-C archaeology; refuse soft ensure/auto-make)" >&2
  OBS=$((OBS + 1))
fi

set +e
"$XLANG_BIN" check -L . "$SMOKE_X" >/tmp/xlang_std135_tz_check.log 2>&1
chk=$?
set -e
if [ "$chk" -ne 0 ]; then
  echo "std-datetime-timezone OBS check (paused / CHK residual ec=$chk; refuse soft SKIP→OK)" >&2
  OBS=$((OBS + 1))
fi

OUT="/tmp/xlang_std135_datetime_tz_$$"
LOG="/tmp/xlang_std135_datetime_tz_build_$$.log"
rm -f "$OUT" "$LOG"
set +e
"$XLANG_BIN" -L . "$SMOKE_X" -o "$OUT" >"$LOG" 2>&1
o_ec=$?
set -e
if [ "$o_ec" -ne 0 ] || [ ! -x "$OUT" ]; then
  tail -n 20 "$LOG" 2>/dev/null || true
  rm -f "$OUT"
  die "product -o failed (ec=$o_ec; refuse soft SKIP→OK)"
fi
set +e
"$OUT" >/dev/null 2>&1
exitcode=$?
set -e
rm -f "$OUT"
[ "$exitcode" -eq "$SMOKE_EXPECT" ] || die "runnable exit=$exitcode (expect $SMOKE_EXPECT)"
RUN_OK=$((RUN_OK + 1))
echo "std-datetime-timezone OK: product -o"

std_datetime_timezone_emit_report "ok" "$RUN_OK" "$OBS" "$SKIP"
echo "std-datetime-timezone gate OK"
