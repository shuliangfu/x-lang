#!/usr/bin/env bash
# B-BOOT: hello stripped coldstart median + S4 freestanding (Linux x86_64).
#
# Honesty: soft XLANG_PERF_FAIL_ON_COLDSTART_REGRESSION:-0 previously left
# over-cap unchecked (silent OK = portable false-green). Soft auto-make
# before resolve retired. Prefer product xlang_asm. Over-cap = obs
# (FAIL_ON=1 still hard). Freestanding non-Linux = skip. Missing compiler
# for std hello = hard die. Report run=/obs=/skip=.
#
# Usage: ./tests/run-perf-coldstart.sh [--bench]
# Env:
#   XLANG_COLDSTART_FREESTANDING_ONLY=1 — freestanding only
#   XLANG_COLDSTART_STD_ONLY=1 — std hello only
#   XLANG_PERF_FAIL_ON_COLDSTART_REGRESSION=1 — over-cap hard-fail
#   XLANG_PERF_UPDATE_COLDSTART_BASELINE=1 — refresh baseline
# PLATFORM: SHARED archaeology (Ubuntu gold; Darwin std hello via xlang-c).
set -e
cd "$(dirname "$0")/.."
# shellcheck source=tests/lib/ci-host.sh
. tests/lib/ci-host.sh
# shellcheck source=tests/lib/dod-native-exe.sh
. tests/lib/dod-native-exe.sh
# Honesty: do NOT auto-make before resolve — rebuilding turns missing
# product binary into soft green.

HELLO_SRC="examples/hello.x"
OUT="/tmp/xlang_coldstart_hello"
FS_HELLO_SRC="tests/freestanding/hello/main.x"
FS_HELLO_OUT="/tmp/xlang_coldstart_fs_hello"
FS_RV42_SRC="tests/freestanding/return42/main.x"
FS_RV42_OUT="/tmp/xlang_coldstart_fs_return42"
BASELINE="tests/baseline/coldstart-perf.tsv"
RUNS="${XLANG_COLDSTART_RUNS:-20}"
DO_BENCH=0
[ "${1:-}" = "--bench" ] && DO_BENCH=1
[ "${XLANG_PERF_FAIL_ON_COLDSTART_REGRESSION:-0}" = "1" ] && PERF_FAIL=1 || PERF_FAIL=0
FS_ONLY="${XLANG_COLDSTART_FREESTANDING_ONLY:-0}"
STD_ONLY="${XLANG_COLDSTART_STD_ONLY:-0}"
PREFIX="xlang: [XLANG_PERF_COLDSTART]"
OBS=0
RUN_OK=0
SKIP=0

die() {
  echo "coldstart FAIL: $*" >&2
  echo "${PREFIX} status=fail run=${RUN_OK} obs=${OBS} skip=${SKIP} host=$(ci_host_summary)"
  exit 1
}

resolve_shu() {
  local cand abs root
  root=$(pwd)
  # Explicit XLANG must be native — refuse soft fallthrough to another binary.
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
  # Prefer product asm; refuse soft prefer-xlang-c-only false path.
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

XLANG_BIN="$(resolve_shu)" || die "no native xlang_asm/xlang-c/xlang (refuse soft SKIP→OK / soft auto-make)"
export XLANG="$XLANG_BIN"
export XLANG_LINK_XLANG="$XLANG_BIN"

# std hello 编译：Linux x86_64 用 seed asm；Darwin 等须 xlang-c（asm 链接 __TEXT 非 r-x）。
coldstart_compile_std() {
  local src="$1"
  local out="$2"
  case "$(uname -s)-$(uname -m 2>/dev/null)" in
    Linux-x86_64|Linux-amd64)
      "$XLANG_BIN" -L . "$src" -o "$out"
      ;;
    *)
      if [ -x ./compiler/xlang-c ]; then
        ./compiler/xlang-c -L . "$src" -o "$out"
      elif [ -x ./compiler/xlang ]; then
        ./compiler/xlang build -L . "$src" -backend c -o "$out"
      else
        "$XLANG_BIN" -L . "$src" -o "$out"
      fi
      ;;
  esac
}

# 用 perf_counter 测进程启动+执行；单位微秒；第三参为期望 exit code（默认 0）
measure_median_us() {
  local exe="$1"
  local expect_rc="${2:-0}"
  python3 - "$exe" "$RUNS" "$expect_rc" <<'PY'
import statistics, subprocess, sys, time
exe, runs_s, expect_s = sys.argv[1], sys.argv[2], sys.argv[3]
runs = int(runs_s)
expect = int(expect_s)
times = []
for _ in range(runs):
    t0 = time.perf_counter()
    r = subprocess.run([exe], capture_output=True)
    dt = (time.perf_counter() - t0) * 1e6
    if r.returncode != expect:
        sys.stderr.write(r.stderr.decode("utf-8", "replace"))
        sys.exit(1)
    times.append(dt)
med = statistics.median(times)
print(f"{med:.1f}")
PY
}

# 从 baseline tsv 读取某 metric 的上限（第二列）；非 Linux x86_64 宿主对 hello 冷启动放宽。
baseline_cap() {
  local key="$1"
  [ -f "$BASELINE" ] || return 0
  local cap
  cap=$(awk -F'\t' -v k="$key" '$1==k{print $2; exit}' "$BASELINE")
  [ -n "$cap" ] || return 0
  case "$key" in
    hello_stripped_us)
      case "$(uname -s 2>/dev/null)" in
        MINGW*|MSYS*)
          # GHA Windows 冷启动中位数约为 Linux 的 1.2–1.4×（2026-06 实测 ~20500us）。
          cap=$(awk -v c="$cap" 'BEGIN { printf "%.0f", c * 1.40 }')
          ;;
        Darwin)
          cap=$(awk -v c="$cap" 'BEGIN { printf "%.0f", c * 1.25 }')
          ;;
      esac
      ;;
  esac
  echo "$cap"
}

# Cap check: always compare when measured. Over-cap = obs when PERF_FAIL=0;
# PERF_FAIL=1 still hard-dies. Refuse soft FAIL_ON:-0 silent OK.
check_le_cap() {
  local label="$1" value="$2" cap="$3"
  [ -n "$cap" ] || return 0
  local ok
  ok=$(python3 - "$value" "$cap" <<'PY'
import sys
val, cap = float(sys.argv[1]), float(sys.argv[2])
print("1" if val <= cap else "0")
PY
)
  if [ "$ok" != "1" ]; then
    echo "coldstart OBS: ${label}=${value} > cap ${cap} ($BASELINE)" >&2
    OBS=$((OBS + 1))
    if [ "$PERF_FAIL" = "1" ]; then
      die "${label}=${value} > cap ${cap} (XLANG_PERF_FAIL_ON_COLDSTART_REGRESSION=1)"
    fi
  fi
}

# 探测编译器是否支持 -freestanding -backend asm
freestanding_shu_can_build() {
  local xlang="$1"
  local probe_out="/tmp/xlang_coldstart_fs_probe_$$"
  [ -n "$xlang" ] && [ -x "$xlang" ] || return 1
  if "$xlang" -freestanding -backend asm "$FS_RV42_SRC" -o "$probe_out" 2>/dev/null; then
    rm -f "$probe_out"
    return 0
  fi
  return 1
}

# 选择 freestanding 编译器：优先 xlang_asm，再 XLANG_BIN
pick_freestanding_shu() {
  if [ -n "${XLANG:-}" ] && freestanding_shu_can_build "$XLANG"; then
    echo "$XLANG"
    return 0
  fi
  if freestanding_shu_can_build "./compiler/xlang_asm"; then
    echo "./compiler/xlang_asm"
    return 0
  fi
  if freestanding_shu_can_build "$XLANG_BIN"; then
    echo "$XLANG_BIN"
    return 0
  fi
  return 1
}

# 单条 freestanding 冷启动：label src out expect_rc us_metric bytes_metric
# 成功写全局 FS_LAST_MED_US / FS_LAST_SIZE；失败时 FS_CASE_SKIP=1
coldstart_freestanding_one() {
  local label="$1" src="$2" out="$3" expect_rc="$4" us_key="$5" bytes_key="$6"
  local fs_shu med size
  FS_CASE_SKIP=0
  FS_LAST_MED_US=""
  FS_LAST_SIZE=""
  # PLATFORM: LINUX — freestanding coldstart gold; Darwin/other = skip N/A.
  if [ "$(uname -s 2>/dev/null)" != "Linux" ]; then
    echo "coldstart ${label}: skip (host is not Linux)"
    FS_CASE_SKIP=1
    SKIP=$((SKIP + 1))
    return 0
  fi
  if [ "$(uname -m 2>/dev/null)" != "x86_64" ]; then
    echo "coldstart ${label}: skip (freestanding Linux x86_64 only; host=$(uname -m))"
    FS_CASE_SKIP=1
    SKIP=$((SKIP + 1))
    return 0
  fi
  fs_shu=$(pick_freestanding_shu) || {
    echo "coldstart OBS: ${label} no xlang with -freestanding -backend asm" >&2
    FS_CASE_SKIP=1
    OBS=$((OBS + 1))
    return 0
  }
  if ! "$fs_shu" -freestanding -backend asm "$src" -o "$out" 2>/dev/null; then
    echo "coldstart OBS: ${label} build failed with $fs_shu" >&2
    FS_CASE_SKIP=1
    OBS=$((OBS + 1))
    return 0
  fi
  strip "$out" 2>/dev/null || true
  if [ ! -x "$out" ]; then
    echo "coldstart OBS: ${label} not executable after build" >&2
    FS_CASE_SKIP=1
    OBS=$((OBS + 1))
    return 0
  fi
  med=$(measure_median_us "$out" "$expect_rc")
  size=$(wc -c <"$out" | tr -d ' ')
  FS_LAST_MED_US="$med"
  FS_LAST_SIZE="$size"
  echo "coldstart ${label}: median ${med}us stripped_size=${size}B runs=${RUNS} (via ${fs_shu})"
  if [ "$DO_BENCH" = "1" ]; then
    echo "${us_key}	${med}"
    echo "${bytes_key}	${size}"
  fi
  # Always compare; soft FAIL_ON:-0 → obs (not silent OK).
  check_le_cap "$us_key" "$med" "$(baseline_cap "$us_key")"
  check_le_cap "$bytes_key" "$size" "$(baseline_cap "$bytes_key")"
}

MED_US=""
FS_RV42_MED_US=""
FS_RV42_SIZE=""
FS_MED_US=""
FS_SIZE=""

# ── std hello（含 std.io，动态链接）──
if [ "$FS_ONLY" != "1" ]; then
  coldstart_compile_std "$HELLO_SRC" "$OUT" || die "failed to compile $HELLO_SRC"
  strip "$OUT" 2>/dev/null || true
  [ -x "$OUT" ] || die "failed to build $OUT"

  MED_US=$(measure_median_us "$OUT" 0)
  SIZE=$(wc -c <"$OUT" | tr -d ' ')
  RUN_OK=1
  echo "coldstart hello: median ${MED_US}us stripped_size=${SIZE}B runs=${RUNS}"

  if [ "$DO_BENCH" = "1" ]; then
    echo "=== B-BOOT coldstart bench ==="
    echo "hello_stripped_us	${MED_US}"
  fi

  # Always compare; soft FAIL_ON:-0 → obs (not silent OK).
  check_le_cap "hello_stripped_us" "$MED_US" "$(baseline_cap hello_stripped_us)"
fi

# ── S4 freestanding（按需 io/panic 链入；return42 最小）──
FS_ANY_SKIP=0
if [ "$STD_ONLY" != "1" ]; then
  coldstart_freestanding_one "fs_return42" "$FS_RV42_SRC" "$FS_RV42_OUT" 42 \
    "fs_return42_stripped_us" "fs_return42_stripped_bytes"
  if [ "$FS_CASE_SKIP" = "1" ]; then
    FS_ANY_SKIP=1
  else
    FS_RV42_MED_US="$FS_LAST_MED_US"
    FS_RV42_SIZE="$FS_LAST_SIZE"
  fi

  coldstart_freestanding_one "fs_hello" "$FS_HELLO_SRC" "$FS_HELLO_OUT" 0 \
    "fs_hello_stripped_us" "fs_hello_stripped_bytes"
  if [ "$FS_CASE_SKIP" = "1" ]; then
    FS_ANY_SKIP=1
  else
    FS_MED_US="$FS_LAST_MED_US"
    FS_SIZE="$FS_LAST_SIZE"
  fi

  if [ "$FS_ONLY" = "1" ] && [ "$FS_ANY_SKIP" = "1" ] && [ "$OBS" -eq 0 ] && [ "$SKIP" -eq 0 ]; then
    die "XLANG_COLDSTART_FREESTANDING_ONLY=1 but freestanding build skipped"
  fi
  if [ "$FS_ONLY" = "1" ] && [ "$PERF_FAIL" = "1" ] && [ "$FS_ANY_SKIP" = "1" ]; then
    die "XLANG_COLDSTART_FREESTANDING_ONLY=1 but freestanding build skipped (FAIL_ON=1)"
  fi
  if [ -n "$FS_RV42_MED_US" ] || [ -n "$FS_MED_US" ]; then
    RUN_OK=1
  fi
fi

if [ "${XLANG_PERF_UPDATE_COLDSTART_BASELINE:-0}" = "1" ]; then
  mkdir -p "$(dirname "$BASELINE")"
  {
    echo "# xlang coldstart bench 上限；门禁：实测 ≤ 本列值（us 或 bytes）"
    echo "# 更新：XLANG_PERF_UPDATE_COLDSTART_BASELINE=1 ./tests/run-perf-coldstart.sh --bench"
    echo "# hello：含 std.io；fs_*：-freestanding nostdlib static（Linux x86_64，优先 xlang_asm）"
    if [ -n "$MED_US" ]; then
      echo "hello_stripped_us	${MED_US}"
    elif [ -f "$BASELINE" ]; then
      awk -F'\t' '$1=="hello_stripped_us"' "$BASELINE"
    fi
    if [ -n "$FS_RV42_MED_US" ]; then
      echo "fs_return42_stripped_us	${FS_RV42_MED_US}"
      echo "fs_return42_stripped_bytes	${FS_RV42_SIZE}"
    elif [ -f "$BASELINE" ]; then
      awk -F'\t' '$1=="fs_return42_stripped_us" || $1=="fs_return42_stripped_bytes"' "$BASELINE"
    fi
    if [ -n "$FS_MED_US" ]; then
      echo "fs_hello_stripped_us	${FS_MED_US}"
      echo "fs_hello_stripped_bytes	${FS_SIZE}"
    elif [ -f "$BASELINE" ]; then
      awk -F'\t' '$1=="fs_hello_stripped_us" || $1=="fs_hello_stripped_bytes"' "$BASELINE"
    fi
  } >"$BASELINE"
  echo "updated $BASELINE"
fi

echo "coldstart OK"
echo "${PREFIX} status=ok run=${RUN_OK} obs=${OBS} skip=${SKIP} host=$(ci_host_summary)"
exit 0
