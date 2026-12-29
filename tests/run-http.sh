#!/usr/bin/env bash
# std.http leftover runner: tests/http/main.x product -o exit 0 (GET smoke).
#
# Honesty: leftover soft auto-make (`xlang_compiler_make -q || xlang_compiler_make`
# + ensure_std_c_o http.o) + default ./compiler/xlang + fossil `$XLANG build`
# retired. Prefer product xlang_asm; pin XLANG_LINK_XLANG. Explicit bad XLANG /
# missing native = hard die (refuse soft SKIP→OK / leftover XLANG fallthrough /
# soft auto-make / soft ensure). Check path = obs= (check gate paused 2026-08-05).
# Product `-o` tests/http/main.x must exit 0. Report: run=/obs=/skip=
# PLATFORM: SHARED archaeology — Ubuntu gold still required.
# Usage: ./tests/run-http.sh
set -euo pipefail
cd "$(dirname "$0")/.."
# shellcheck source=tests/lib/ci-host.sh
. tests/lib/ci-host.sh
# shellcheck source=tests/lib/dod-native-exe.sh
. tests/lib/dod-native-exe.sh

PREFIX="${XLANG_HTTP_PREFIX:-xlang: [HTTP]}"
SMOKE="tests/http/main.x"
RUN_OK=0
OBS=0
SKIP=0

die() {
  echo "http FAIL: $*" >&2
  echo "${PREFIX} status=fail run=${RUN_OK} obs=${OBS} skip=${SKIP} host=$(ci_host_summary)"
  exit 1
}

ok_report() {
  echo "${PREFIX} status=ok run=${RUN_OK} obs=${OBS} skip=${SKIP} host=$(ci_host_summary)"
}

# G.7: complete the existing per-script resolve_shu family (dod_native_exe);
# do not fork a third resolver. Explicit XLANG that is missing/non-native
# returns 1 (caller hard-dies; refuse leftover XLANG fallthrough).
# PLATFORM: SHARED — product path honesty; Ubuntu gold still required.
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

[ -f "$SMOKE" ] || die "missing $SMOKE"
ulimit -s 65532 2>/dev/null || ulimit -s hard 2>/dev/null || true

echo "=== http leftover (prefer asm; hard; refuse leftover auto-make) ==="
# Cap tip L4: local HTTP on 127.0.0.1:18765 for tests/http/main.x
# (example.com Cap-dial path intermittently returns n==0 empty EOF).
_XLANG_HTTP_SMOKE_PORT=18765
_XLANG_HTTP_SMOKE_PID=""
_xlang_http_smoke_server_stop() {
  if [ -n "${_XLANG_HTTP_SMOKE_PID}" ]; then
    kill "${_XLANG_HTTP_SMOKE_PID}" 2>/dev/null || true
    wait "${_XLANG_HTTP_SMOKE_PID}" 2>/dev/null || true
    _XLANG_HTTP_SMOKE_PID=""
  fi
}
trap '_xlang_http_smoke_server_stop' EXIT INT TERM
python3 tests/lib/http_smoke_local_server.py "$_XLANG_HTTP_SMOKE_PORT" &
_XLANG_HTTP_SMOKE_PID=$!
sleep 0.15
if ! kill -0 "${_XLANG_HTTP_SMOKE_PID}" 2>/dev/null; then
  die "local smoke HTTP server failed to start on 127.0.0.1:${_XLANG_HTTP_SMOKE_PORT}"
fi

if [ -n "${XLANG:-}" ]; then
  if ! XLANG_BIN="$(resolve_shu)"; then
    die "explicit XLANG not native (refuse leftover XLANG fallthrough / soft auto-make)"
  fi
elif ! XLANG_BIN="$(resolve_shu)"; then
  die "no native xlang/xlang_asm/xlang-c (refuse soft SKIP→OK / soft auto-make)"
fi
export XLANG="$XLANG_BIN"
export XLANG_LINK_XLANG="$XLANG_BIN"
echo "XLANG=$XLANG_BIN"

set +e
"$XLANG_BIN" check -L . "$SMOKE" >/tmp/xlang_http_check.log 2>&1
chk_ec=$?
set -e
if [ "$chk_ec" -ne 0 ]; then
  echo "http OBS check (paused / CHK residual ec=$chk_ec; refuse soft SKIP→OK)" >&2
  OBS=$((OBS + 1))
fi

exe="/tmp/xlang_http_$$"
rm -f "$exe" 2>/dev/null || true
set +e
"$XLANG_BIN" -L . "$SMOKE" -o "$exe" >/tmp/xlang_http_o.log 2>&1
o_ec=$?
set -e
if [ "$o_ec" -ne 0 ] || [ ! -x "$exe" ]; then
  tail -n 12 /tmp/xlang_http_o.log 2>/dev/null || true
  rm -f "$exe"
  die "product -o failed (ec=$o_ec; refuse leftover auto-make / fossil XLANG build / ensure_std_c_o)"
fi
set +e
"$exe" >/dev/null 2>&1
run_ec=$?
set -e
rm -f "$exe"
[ "$run_ec" -eq 0 ] || die "runnable exit=$run_ec (expected 0)"
RUN_OK=$((RUN_OK + 1))

ok_report
echo "http test OK"
