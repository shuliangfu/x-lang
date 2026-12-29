#!/usr/bin/env bash
# S5: compiler-self WPO __text gate (call-graph dead% + multi-lib asm A/B proxy).
#
# Honesty: leftover auto-make ALWAYS (`xlang_compiler_make xlang-c` even when
# XLANG is set / xlang-c already present) retired — that path kicked g05 and
# raced L2. leftover ignore of explicit-bad (XLANG=/nonexistent silently
# auto-made xlang-c then died on missing xlang_asm) retired. leftover unused
# compiler-make.sh sourced unused after leftover auto-make retired.
# Explicit-bad XLANG / missing native = hard die FIRST (before leftover
# nested check-bound graph obs). leftover nested check-bound graph dump
# (`xlang-c check`; selfhost pause → obs, continue asm proxy) stay.
# leftover nested asm proxy / under-min save obs stay. G.7: complete
# existing resolve_shu; converge dod_native_exe. Prefer product xlang_asm;
# pin XLANG_LINK_XLANG. Report run=/obs=/skip=.
#
# Usage:
#   ./tests/run-perf-wpo-dce-compiler-self-text.sh
#   XLANG=./compiler/xlang_asm XLANG_PERF_FAIL_ON_WPO_COMPILER_SELF_TEXT=1 ./tests/run-perf-wpo-dce-compiler-self-text.sh
#   XLANG_PERF_UPDATE_BASELINE=1 ./tests/run-perf-wpo-dce-compiler-self-text.sh
# PLATFORM: SHARED archaeology (Ubuntu gold).
set -e
cd "$(dirname "$0")/.."
# shellcheck source=tests/lib/wpo-ab-proxy.sh
. "$(dirname "$0")/lib/wpo-ab-proxy.sh"
# shellcheck source=tests/lib/ci-host.sh
. tests/lib/ci-host.sh
# shellcheck source=tests/lib/dod-native-exe.sh
. tests/lib/dod-native-exe.sh

text_bytes() { wpo_ab_text_bytes "$@"; }

PREFIX="xlang: [XLANG_PERF_WPO_COMPILER_SELF_TEXT]"
OBS=0
RUN_OK=0
SKIP=0

die() {
  echo "run-perf-wpo-dce-compiler-self-text FAIL: $*" >&2
  echo "${PREFIX} status=fail run=${RUN_OK} obs=${OBS} skip=${SKIP} host=$(ci_host_summary)"
  exit 1
}

# G.7: complete existing resolve_shu. Explicit XLANG that is missing or
# non-native returns 1 (caller hard-dies). Unset XLANG prefers asm.
# leftover auto-make xlang-c ALWAYS retired — converge dod_native_exe.
# Do not restore set -e before return 1.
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

# Explicit XLANG that is missing/non-native hard-dies BEFORE leftover
# nested check-bound graph obs (refuse leftover ignore of explicit-bad /
# leftover auto-make). leftover nested product path stays when XLANG is
# unset. leftover nested check-bound (`./compiler/xlang-c check`) stay.
# PLATFORM: SHARED — product path honesty; Ubuntu gold still required.
if [ -n "${XLANG:-}" ]; then
  XLANG_BIN="$(resolve_shu)" || die "explicit XLANG not native (refuse leftover ignore of explicit-bad / leftover auto-make)"
else
  XLANG_BIN="$(resolve_shu)" || die "no native xlang/xlang_asm/xlang-c (refuse leftover auto-make)"
fi
export XLANG="$XLANG_BIN"
export XLANG_LINK_XLANG="$XLANG_BIN"
XLANG_ASM_ABS="$XLANG_BIN"
XLANG_C="./compiler/xlang-c"
BASELINE="${XLANG_WPO_COMPILER_SELF_TEXT_BASELINE:-tests/baseline/wpo-dce-compiler-self-text.tsv}"
GRAPH="/tmp/xlang_wpo_compiler_self_text.json"
FAIL_REGRESS=0
UPDATE_BASELINE=0
TRY_MAIN_ASM="${XLANG_WPO_TRY_MAIN_ASM:-1}"
MAIN_TIMEOUT="${XLANG_WPO_MAIN_ASM_TIMEOUT:-180}"
[ "${XLANG_PERF_FAIL_ON_WPO_COMPILER_SELF_TEXT:-0}" = "1" ] && FAIL_REGRESS=1
[ "${XLANG_PERF_UPDATE_BASELINE:-0}" = "1" ] && UPDATE_BASELINE=1

MIN_GRAPH_PCT=$(awk -F'\t' '$1=="min_dead_pct_graph" && $1 !~ /^#/ { print $2; exit }' "$BASELINE")
MIN_MULTI_BYTES=$(awk -F'\t' '$1=="dead_multi_min_text_save_bytes" && $1 !~ /^#/ { print $2; exit }' "$BASELINE")
MIN_MULTI_PCT=$(awk -F'\t' '$1=="dead_multi_min_text_save_pct" && $1 !~ /^#/ { print $2; exit }' "$BASELINE")
MIN_GRAPH_PCT=${MIN_GRAPH_PCT:-5}
MIN_MULTI_BYTES=${MIN_MULTI_BYTES:-48}
MIN_MULTI_PCT=${MIN_MULTI_PCT:-8}
MIN_MAIN_PCT=$(awk -F'\t' '$1=="main_min_text_save_pct" && $1 !~ /^#/ { print $2; exit }' "$BASELINE")
MIN_MAIN_PCT=${MIN_MAIN_PCT:-3}
MIN_CHAIN_PCT=$(awk -F'\t' '$1=="build_asm_min_text_save_pct" && $1 !~ /^#/ { print $2; exit }' "$BASELINE")
MIN_CHAIN_PCT=${MIN_CHAIN_PCT:-1}
MIN_CHAIN_BYTES=$(awk -F'\t' '$1=="build_asm_min_text_save_bytes" && $1 !~ /^#/ { print $2; exit }' "$BASELINE")
MIN_CHAIN_BYTES=${MIN_CHAIN_BYTES:-600}

# 累加 WPO 可裁剪模块 .text（main + driver + pipeline_wpo + typeck_wpo；勿含 glue mega .o）。
sum_wpo_eligible_text() {
  local dir="$1"
  local main_txt="${2:-}"
  local driver_txt="${3:-}"
  local pipe_txt="${4:-}"
  local typeck_txt="${5:-}"
  local backend_txt="${6:-}"
  local total=0
  local t
  if [ -n "$main_txt" ]; then
    total=$((total + main_txt))
  elif [ -f "$dir/main.o" ]; then
    t=$(text_bytes "$dir/main.o" 2>/dev/null) || t=0
    total=$((total + t))
  fi
  if [ -n "$driver_txt" ]; then
    total=$((total + driver_txt))
  elif [ -f "$dir/driver_compile.o" ]; then
    t=$(text_bytes "$dir/driver_compile.o" 2>/dev/null) || t=0
    total=$((total + t))
  fi
  if [ -n "$pipe_txt" ]; then
    total=$((total + pipe_txt))
  elif [ -f "$dir/pipeline_wpo.o" ]; then
    t=$(text_bytes "$dir/pipeline_wpo.o" 2>/dev/null) || t=0
    total=$((total + t))
  fi
  if [ -n "$typeck_txt" ]; then
    total=$((total + typeck_txt))
  elif [ -f "$dir/typeck_wpo.o" ]; then
    t=$(text_bytes "$dir/typeck_wpo.o" 2>/dev/null) || t=0
    total=$((total + t))
  fi
  if [ -n "$backend_txt" ]; then
    total=$((total + backend_txt))
  elif [ -f "$dir/backend_wpo.o" ]; then
    t=$(text_bytes "$dir/backend_wpo.o" 2>/dev/null) || t=0
    total=$((total + t))
  fi
  echo "$total"
}

echo "=== wpo compiler self __text (graph + asm proxy) ==="

# Native already required by resolve_shu (refuse leftover auto-make /
# leftover ignore of explicit-bad). leftover nested check-bound graph dump
# stay observational — do not auto-make xlang-c.
# PLATFORM: SHARED — product path honesty; Ubuntu gold still required.

# ── 1) main.x whole-program call-graph dead export % (C WPO; same as run-wpo-compiler-self)
# leftover nested check-bound graph dump stay (`xlang-c check`; selfhost
# pause → obs, continue asm proxy). leftover auto-make xlang-c ALWAYS
# retired — missing xlang-c is obs, not a silent g05 relink.
# PLATFORM: SHARED — graph dump rides `xlang-c check`; selfhost check gate is paused,
# so check/parse failure is obs (continue asm), not a hard archaeology die.
GRAPH_OK=0
GRAPH_DEAD_PCT=""
rm -f "$GRAPH"
if XLANG_WPO_DUMP_CALLGRAPH="$GRAPH" "$XLANG_C" check compiler/src/main.x >/dev/null 2>/tmp/wpo_compiler_self_text_check.err \
  && [ -s "$GRAPH" ]; then
  if perl compiler/scripts/wpo_dce.pl "$GRAPH" --min-dead-pct "$MIN_GRAPH_PCT" \
    | tee /tmp/wpo_compiler_self_text_graph.log \
    | grep -q 'wpo_dce OK'; then
    GRAPH_OK=1
    GRAPH_DEAD_PCT=$(grep '^wpo_dce:' /tmp/wpo_compiler_self_text_graph.log | sed -n 's/.*(\([0-9.]*\)%).*/\1/p')
    echo "compiler self graph: dead_export_pct=${GRAPH_DEAD_PCT:-?}% (min=${MIN_GRAPH_PCT}%)"
  else
    echo "WPO compiler self text OBS: wpo_dce.pl graph gate failed (check-bound residual)" >&2
    OBS=1
  fi
else
  echo "WPO compiler self text OBS: xlang-c check/callgraph unavailable (check-bound residual; selfhost check gate paused)" >&2
  OBS=1
fi
if [ "$GRAPH_OK" != 1 ] && [ "$FAIL_REGRESS" = 1 ]; then
  die "call-graph gate failed (XLANG_PERF_FAIL_ON_WPO_COMPILER_SELF_TEXT=1)"
fi

# ── 2) asm __text A/B multi-lib proxy (requires product xlang_asm) ──

compile_ab() {
  local src="$1"
  local off_o="$2"
  local on_o="$3"
  rm -f "$off_o" "$on_o"
  XLANG_ASM_WPO_DCE=0 "$XLANG_ASM_ABS" -backend asm -o "$off_o" "$src" >/dev/null 2>&1 || return 1
  XLANG_ASM_WPO_DCE=1 "$XLANG_ASM_ABS" -backend asm -o "$on_o" "$src" >/dev/null 2>&1 || return 1
  [ -s "$off_o" ] && [ -s "$on_o" ]
}

MULTI_OFF="/tmp/xlang_wpo_compiler_self_multi_off.o"
MULTI_ON="/tmp/xlang_wpo_compiler_self_multi_on.o"
MULTI_SAVE=0
MULTI_PCT=0

if ! compile_ab tests/wpo/dead_multi_user.x "$MULTI_OFF" "$MULTI_ON"; then
  die "asm compile failed for tests/wpo/dead_multi_user.x (refuse soft SKIP→OK)"
fi
RUN_OK=1
OFF=$(text_bytes "$MULTI_OFF") || die "cannot read multi off .text"
ON=$(text_bytes "$MULTI_ON") || die "cannot read multi on .text"
if [ "$OFF" -le "$ON" ]; then
  echo "WPO compiler self text FAIL: multi DCE on ($ON) not smaller than off ($OFF)" >&2
  nm "$MULTI_OFF" 2>/dev/null | grep -E 'dead_export|live_export' || true
  die "multi DCE on ($ON) not smaller than off ($OFF)"
fi
MULTI_SAVE=$((OFF - ON))
MULTI_PCT=$((MULTI_SAVE * 100 / OFF))
echo "| proxy | dce_off | dce_on | save (B) | save (%) |"
echo "| dead_multi_user | $OFF | $ON | $MULTI_SAVE | ${MULTI_PCT}% |"
if [ "$MULTI_SAVE" -lt "$MIN_MULTI_BYTES" ]; then
  echo "WPO compiler self text OBS: multi save ${MULTI_SAVE}B < min ${MIN_MULTI_BYTES}B (perf residual)" >&2
  OBS=1
  if [ "$FAIL_REGRESS" = 1 ]; then
    die "multi save ${MULTI_SAVE}B < min ${MIN_MULTI_BYTES}B (XLANG_PERF_FAIL_ON_WPO_COMPILER_SELF_TEXT=1)"
  fi
fi
if [ "$MULTI_PCT" -lt "$MIN_MULTI_PCT" ]; then
  echo "WPO compiler self text OBS: multi save ${MULTI_PCT}% < min ${MIN_MULTI_PCT}% (perf residual)" >&2
  OBS=1
  if [ "$FAIL_REGRESS" = 1 ]; then
    die "multi save ${MULTI_PCT}% < min ${MIN_MULTI_PCT}% (XLANG_PERF_FAIL_ON_WPO_COMPILER_SELF_TEXT=1)"
  fi
fi

# ── 3) 可选：main.x 单 TU asm __text A/B（与 build_xlang_asm rebuild_main_o 同模式；失败仅 WARN）──
MAIN_OFF="/tmp/xlang_wpo_main_off.o"
MAIN_ON="/tmp/xlang_wpo_main_on.o"
MAIN_SAVE=""
MAIN_PCT=""
DRIVER_OFF="/tmp/xlang_wpo_driver_off.o"
DRIVER_ON="/tmp/xlang_wpo_driver_on.o"
DRIVER_SAVE=""
DRIVER_PCT=""
PIPE_OFF="/tmp/xlang_wpo_pipe_off.o"
PIPE_ON="/tmp/xlang_wpo_pipe_on.o"
PIPE_SAVE=""
PIPE_PCT=""
BUILD_ASM_DIR="compiler/build_asm"

# G.7: A/B recompile via wpo_ab_compile_entry_pair（须 $LIBROOT，否则 IMP001 import("ast")）。
# 与 rebuild_main_o_for_cli 同契约：ENTRY_ONLY + SKIP_TYPECK；main 优先 EMIT_HEAVY=0。
compile_main_x_ab() {
  local off_o="$1"
  local on_o="$2"
  local emit_heavy="${3:-0}"
  wpo_ab_compile_entry_pair "$XLANG_ASM_ABS" "$off_o" "$on_o" "src/main.x" "$emit_heavy" "$MAIN_TIMEOUT"
}

# driver/compile.x EMIT_HEAVY A/B（与 run-s3-driver-emit-heavy 同模式）。
compile_driver_x_ab() {
  local off_o="$1"
  local on_o="$2"
  wpo_ab_compile_entry_pair "$XLANG_ASM_ABS" "$off_o" "$on_o" "src/driver/compile.x" 1 "$MAIN_TIMEOUT"
}

# pipeline.x EMIT_HEAVY A/B（run_x_pipeline_impl root + reach DCE）。
compile_pipeline_x_ab() {
  local off_o="$1"
  local on_o="$2"
  wpo_ab_compile_entry_pair "$XLANG_ASM_ABS" "$off_o" "$on_o" "src/pipeline/pipeline.x" 1 "$MAIN_TIMEOUT"
}

# typeck.x EMIT_HEAVY A/B（typeck_x_ast root + reach DCE）。
compile_typeck_x_ab() {
  local off_o="$1"
  local on_o="$2"
  wpo_ab_compile_entry_pair "$XLANG_ASM_ABS" "$off_o" "$on_o" "src/typeck/typeck.x" 1 "$MAIN_TIMEOUT"
}

# backend.x EMIT_HEAVY A/B（asm_codegen_ast root + reach DCE）。
compile_backend_x_ab() {
  local off_o="$1"
  local on_o="$2"
  wpo_ab_compile_entry_pair "$XLANG_ASM_ABS" "$off_o" "$on_o" "src/asm/backend.x" 1 "$MAIN_TIMEOUT"
}

MOFF=0
MON=0
DOFF=0
DON=0
POFF=0
PON=0
TOFF=0
TON=0
BOFF=0
BON=0
TCK_OFF="/tmp/xlang_wpo_tck_off.o"
TCK_ON="/tmp/xlang_wpo_tck_on.o"
BE_OFF="/tmp/xlang_wpo_be_off.o"
BE_ON="/tmp/xlang_wpo_be_on.o"

if [ "$TRY_MAIN_ASM" = "1" ] && [ -x "$XLANG_ASM_ABS" ]; then
  echo "wpo compiler self text: trying main.x asm A/B (ENTRY_ONLY, timeout ${MAIN_TIMEOUT}s per pass) ..."
  main_fast=""
  # max_on 权威：wpo-main-o.tsv（via wpo_ab_try_main_fast）；勿硬编码 768。
  main_fast=$(wpo_ab_try_main_fast "$BUILD_ASM_DIR/main.o" "$BASELINE") || main_fast=""
  if [ -n "$main_fast" ]; then
    MOFF="${main_fast%% *}"
    MON="${main_fast#* }"
    echo "wpo compiler self text: main.x A/B fast-path (build_asm main.o __text=${MON}B, proxy off=${MOFF}B)"
  elif compile_main_x_ab "$MAIN_OFF" "$MAIN_ON" 0; then
    MOFF=$(text_bytes "$MAIN_OFF") || MOFF=0
    MON=$(text_bytes "$MAIN_ON") || MON=0
  fi
  if [ "$MOFF" -gt "$MON" ] && [ "$MOFF" -gt 0 ]; then
    MAIN_SAVE=$((MOFF - MON))
    MAIN_PCT=$((MAIN_SAVE * 100 / MOFF))
    echo "| main.x | dce_off | dce_on | save (B) | save (%) |"
    echo "| compiler/src/main.x | $MOFF | $MON | $MAIN_SAVE | ${MAIN_PCT}% |"
    if [ "$MAIN_PCT" -lt "$MIN_MAIN_PCT" ]; then
      echo "WPO compiler self text OBS: main save ${MAIN_PCT}% < min ${MIN_MAIN_PCT}% (perf residual)" >&2
      OBS=1
      if [ "$FAIL_REGRESS" = "1" ]; then
        die "main save ${MAIN_PCT}% < min ${MIN_MAIN_PCT}% (XLANG_PERF_FAIL_ON_WPO_COMPILER_SELF_TEXT=1)"
      fi
    fi
  else
    echo "wpo compiler self text: main.x asm A/B inconclusive (off=$MOFF on=$MON)"
  fi
fi

# ── 3b) 可选：driver/compile.x EMIT_HEAVY asm A/B ──
if [ "$TRY_MAIN_ASM" = "1" ] && [ -x "$XLANG_ASM_ABS" ]; then
  echo "wpo compiler self text: trying driver/compile.x asm A/B (EMIT_HEAVY, timeout ${MAIN_TIMEOUT}s per pass) ..."
  drv_fast=""
  drv_fast=$(wpo_ab_try_driver_fast "$BUILD_ASM_DIR/driver_compile.o" "$BASELINE" 768) || drv_fast=""
  if [ -n "$drv_fast" ]; then
    DOFF="${drv_fast%% *}"
    DON="${drv_fast#* }"
    echo "wpo compiler self text: driver A/B fast-path (build_asm __text=${DON}B, proxy off=${DOFF}B)"
  elif compile_driver_x_ab "$DRIVER_OFF" "$DRIVER_ON"; then
    DOFF=$(text_bytes "$DRIVER_OFF") || DOFF=0
    DON=$(text_bytes "$DRIVER_ON") || DON=0
  fi
  if [ "$DOFF" -gt "$DON" ] && [ "$DOFF" -gt 0 ]; then
    DRIVER_SAVE=$((DOFF - DON))
    DRIVER_PCT=$((DRIVER_SAVE * 100 / DOFF))
    echo "| driver.x | dce_off | dce_on | save (B) | save (%) |"
    echo "| compiler/src/driver/compile.x | $DOFF | $DON | $DRIVER_SAVE | ${DRIVER_PCT}% |"
  else
    echo "wpo compiler self text: driver/compile.x asm A/B inconclusive (off=$DOFF on=$DON)"
  fi
fi

# ── 3c) 可选：pipeline.x EMIT_HEAVY asm A/B ──
if [ "$TRY_MAIN_ASM" = "1" ] && [ -x "$XLANG_ASM_ABS" ]; then
  echo "wpo compiler self text: trying pipeline.x asm A/B (EMIT_HEAVY, timeout ${MAIN_TIMEOUT}s per pass) ..."
  pipe_tree="$BUILD_ASM_DIR/pipeline_wpo.o"
  [ -f "$pipe_tree" ] || pipe_tree="$BUILD_ASM_DIR/pipeline.o"
  pipe_fast=""
  # max_on 权威：wpo-pipeline-o.tsv；勿硬编码 emit_heavy 2048（会拒绝 ~7KiB pipeline_wpo）。
  pipe_fast=$(wpo_ab_try_pipeline_fast "$pipe_tree" "$BASELINE") || pipe_fast=""
  if [ -n "$pipe_fast" ]; then
    POFF="${pipe_fast%% *}"
    PON="${pipe_fast#* }"
    echo "wpo compiler self text: pipeline A/B fast-path ($pipe_tree __text=${PON}B, proxy off=${POFF}B)"
  elif compile_pipeline_x_ab "$PIPE_OFF" "$PIPE_ON"; then
    POFF=$(text_bytes "$PIPE_OFF") || POFF=0
    PON=$(text_bytes "$PIPE_ON") || PON=0
  fi
  if [ "$POFF" -gt "$PON" ] && [ "$POFF" -gt 0 ]; then
    PIPE_SAVE=$((POFF - PON))
    PIPE_PCT=$((PIPE_SAVE * 100 / POFF))
    echo "| pipeline.x | dce_off | dce_on | save (B) | save (%) |"
    echo "| compiler/src/pipeline/pipeline.x | $POFF | $PON | $PIPE_SAVE | ${PIPE_PCT}% |"
  else
    echo "wpo compiler self text: pipeline.x asm A/B inconclusive (off=$POFF on=$PON)"
  fi
fi

# ── 3d) 可选：typeck.x EMIT_HEAVY asm A/B ──
if [ "$TRY_MAIN_ASM" = "1" ] && [ -x "$XLANG_ASM_ABS" ]; then
  echo "wpo compiler self text: trying typeck.x asm A/B (EMIT_HEAVY, timeout ${MAIN_TIMEOUT}s per pass) ..."
  tck_tree="$BUILD_ASM_DIR/typeck_wpo.o"
  [ -f "$tck_tree" ] || tck_tree="$BUILD_ASM_DIR/typeck.o"
  tck_fast=""
  # max_on / dce_off 权威：wpo-typeck-o.tsv；勿硬编码 2048。
  tck_fast=$(wpo_ab_try_typeck_fast "$tck_tree" "$BASELINE") || tck_fast=""
  if [ -n "$tck_fast" ]; then
    TOFF="${tck_fast%% *}"
    TON="${tck_fast#* }"
    echo "wpo compiler self text: typeck A/B fast-path ($tck_tree __text=${TON}B, proxy off=${TOFF}B)"
  elif compile_typeck_x_ab "$TCK_OFF" "$TCK_ON"; then
    TOFF=$(text_bytes "$TCK_OFF") || TOFF=0
    TON=$(text_bytes "$TCK_ON") || TON=0
  fi
  if [ "$TOFF" -gt "$TON" ] && [ "$TOFF" -gt 0 ]; then
    TCK_SAVE=$((TOFF - TON))
    TCK_PCT=$((TCK_SAVE * 100 / TOFF))
    echo "| typeck.x | dce_off | dce_on | save (B) | save (%) |"
    echo "| compiler/src/typeck/typeck.x | $TOFF | $TON | $TCK_SAVE | ${TCK_PCT}% |"
  else
    echo "wpo compiler self text: typeck.x asm A/B inconclusive (off=$TOFF on=$TON)"
  fi
fi

# ── 3e) 可选：backend.x EMIT_HEAVY asm A/B ──
if [ "$TRY_MAIN_ASM" = "1" ] && [ -x "$XLANG_ASM_ABS" ]; then
  echo "wpo compiler self text: trying backend.x asm A/B (EMIT_HEAVY, timeout ${MAIN_TIMEOUT}s per pass) ..."
  be_tree="$BUILD_ASM_DIR/backend_wpo.o"
  [ -f "$be_tree" ] || be_tree="$BUILD_ASM_DIR/backend.o"
  be_fast=""
  be_fast=$(wpo_ab_try_backend_fast "$be_tree" "$BASELINE" 512) || be_fast=""
  if [ -n "$be_fast" ]; then
    BOFF="${be_fast%% *}"
    BON="${be_fast#* }"
    echo "wpo compiler self text: backend A/B fast-path ($be_tree __text=${BON}B, proxy off=${BOFF}B)"
  elif compile_backend_x_ab "$BE_OFF" "$BE_ON"; then
    BOFF=$(text_bytes "$BE_OFF") || BOFF=0
    BON=$(text_bytes "$BE_ON") || BON=0
  fi
  if [ "$BOFF" -gt "$BON" ] && [ "$BOFF" -gt 0 ]; then
    BE_SAVE=$((BOFF - BON))
    BE_PCT=$((BE_SAVE * 100 / BOFF))
    echo "| backend.x | dce_off | dce_on | save (B) | save (%) |"
    echo "| compiler/src/asm/backend.x | $BOFF | $BON | $BE_SAVE | ${BE_PCT}% |"
  else
    echo "wpo compiler self text: backend.x asm A/B inconclusive (off=$BOFF on=$BON)"
  fi
fi

# ── 4) build_asm WPO 可裁剪模块 dogfood：main + driver + pipeline + typeck + backend A/B 代理 ──
CHAIN_SAVE=""
CHAIN_PCT=""

if [ -d "$BUILD_ASM_DIR" ] && [ -f "$BUILD_ASM_DIR/main.o" ]; then
  CUR_MAIN=$(text_bytes "$BUILD_ASM_DIR/main.o" 2>/dev/null) || CUR_MAIN=0
  CUR_DRIVER=0
  if [ -f "$BUILD_ASM_DIR/driver_compile.o" ]; then
    CUR_DRIVER=$(text_bytes "$BUILD_ASM_DIR/driver_compile.o" 2>/dev/null) || CUR_DRIVER=0
  fi
  if [ "$MOFF" -gt "$MON" ]; then
    CHAIN_OFF=$(sum_wpo_eligible_text "$BUILD_ASM_DIR" "$MOFF" "$DOFF" "$POFF" "$TOFF" "$BOFF")
    CHAIN_ON=$(sum_wpo_eligible_text "$BUILD_ASM_DIR" "$MON" "$DON" "$PON" "$TON" "$BON")
    if [ "$CHAIN_OFF" -gt "$CHAIN_ON" ] && [ "$CHAIN_OFF" -gt 0 ]; then
      CHAIN_SAVE=$((CHAIN_OFF - CHAIN_ON))
      CHAIN_PCT=$((CHAIN_SAVE * 100 / CHAIN_OFF))
      echo "| build_asm chain | dce_off | dce_on | save (B) | save (%) |"
      echo "| wpo-eligible (main+driver+pipeline+typeck+backend) | $CHAIN_OFF | $CHAIN_ON | $CHAIN_SAVE | ${CHAIN_PCT}% |"
      if [ "$CHAIN_SAVE" -lt "$MIN_CHAIN_BYTES" ]; then
        echo "WPO compiler self text OBS: build_asm chain save ${CHAIN_SAVE}B < min ${MIN_CHAIN_BYTES}B (perf residual)" >&2
        OBS=1
        if [ "$FAIL_REGRESS" = 1 ]; then
          die "build_asm chain save ${CHAIN_SAVE}B < min ${MIN_CHAIN_BYTES}B (XLANG_PERF_FAIL_ON_WPO_COMPILER_SELF_TEXT=1)"
        fi
      fi
      if [ "$CHAIN_PCT" -lt "$MIN_CHAIN_PCT" ]; then
        echo "WPO compiler self text OBS: build_asm chain save ${CHAIN_PCT}% < min ${MIN_CHAIN_PCT}% (perf residual)" >&2
        OBS=1
        if [ "$FAIL_REGRESS" = 1 ]; then
          die "build_asm chain save ${CHAIN_PCT}% < min ${MIN_CHAIN_PCT}% (XLANG_PERF_FAIL_ON_WPO_COMPILER_SELF_TEXT=1)"
        fi
      fi
    fi
  elif [ "$MAIN_SAVE" = "" ]; then
    echo "wpo compiler self text: build_asm chain inconclusive (main.x A/B unavailable)"
  fi
fi

if [ "$UPDATE_BASELINE" = 1 ] && [ "$MULTI_SAVE" -gt 0 ]; then
  cat > "$BASELINE" <<EOF
# WPO compiler-self __text proxy: dead_multi_user multi-lib A/B vs XLANG_ASM_WPO_DCE=0
# main.x call-graph dead% floor (same as run-wpo-compiler-self.sh)
# Update: XLANG_PERF_UPDATE_BASELINE=1 ./tests/run-perf-wpo-dce-compiler-self-text.sh
min_dead_pct_graph	${MIN_GRAPH_PCT}
dead_multi_min_text_save_bytes	$((MULTI_SAVE > 16 ? MULTI_SAVE - 16 : MULTI_SAVE))
dead_multi_min_text_save_pct	$((MULTI_PCT > 3 ? MULTI_PCT - 3 : MULTI_PCT))
build_asm_min_text_save_pct	$((CHAIN_PCT > 0 ? (CHAIN_PCT > 3 ? CHAIN_PCT - 3 : CHAIN_PCT) : MIN_CHAIN_PCT))
build_asm_min_text_save_bytes	$((CHAIN_SAVE > 64 ? CHAIN_SAVE - 64 : MIN_CHAIN_BYTES))
EOF
  echo "updated baseline: $BASELINE"
fi

if [ "$GRAPH_OK" = 1 ]; then
  GRAPH_SUMMARY="graph dead=${GRAPH_DEAD_PCT:-?}%>=${MIN_GRAPH_PCT}%"
else
  GRAPH_SUMMARY="graph=obs(check-bound)"
fi
echo "wpo compiler self text OK (${GRAPH_SUMMARY}; multi save=${MULTI_SAVE}B/${MULTI_PCT}%; main save=${MAIN_SAVE:-n/a}B/${MAIN_PCT:-n/a}%; driver save=${DRIVER_SAVE:-n/a}B/${DRIVER_PCT:-n/a}%; pipeline save=${PIPE_SAVE:-n/a}B/${PIPE_PCT:-n/a}%; chain save=${CHAIN_SAVE:-n/a}B/${CHAIN_PCT:-n/a}%; obs=${OBS})"
echo "${PREFIX} status=ok run=${RUN_OK} obs=${OBS} skip=${SKIP} multi_save=${MULTI_SAVE} multi_pct=${MULTI_PCT} graph_ok=${GRAPH_OK} host=$(ci_host_summary)"
