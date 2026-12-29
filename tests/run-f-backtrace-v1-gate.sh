#!/usr/bin/env bash
# F-backtrace v1: std.backtrace de-C (backtrace.c → backtrace.x; glue in v2).
#
# Usage: ./tests/run-f-backtrace-v1-gate.sh
#        XLANG=./compiler/xlang_asm ./tests/run-f-backtrace-v1-gate.sh
# 2026-08-27: Honesty — hard-fail static TSV + ## Gate + prefer-asm ensure +
# STD-052 symbolicate hard delegate. Soft XLANG_F_BACKTRACE_V1_FAIL retired.
# Root: soft die→exit0 = portable false-green (static+STD-052 already green;
# STD-147 xplat still red on fossil DOC sections). xplat observational.
# Report static=/ensure=/sym=/xplat=/skip=.
# Honesty: leftover XLANG fallthrough (`for cand in "${XLANG:-}" …`)
# retired. Explicit-bad XLANG / missing native = hard die FIRST (before
# static / leftover nested std-backtrace-symbolicate / leftover nested
# std-backtrace-xplat; refuse leftover ignore of explicit-bad). leftover
# auto-make of backtrace.o (`xlang_compiler_make` even when the leaf is
# present — try-heat/g05 raced L2) retired. leftover unused
# compiler-make.sh sourced unused after leftover auto-make retired.
# Missing leaf .o = hard die. leftover nested std-backtrace-symbolicate
# / leftover nested std-backtrace-xplat stay.
# G.7: complete existing resolve_shu; converge dod_native_exe; do not
# fork a third resolver.
# PLATFORM: SHARED archaeology.
set -e
cd "$(dirname "$0")/.."
# shellcheck source=tests/lib/dod-native-exe.sh
source "$(dirname "$0")/lib/dod-native-exe.sh"
# shellcheck source=tests/lib/ci-host.sh
. "$(dirname "$0")/lib/ci-host.sh"

DOC="analysis/archive/phase/phase-f-backtrace-v1.md"
MANIFEST="tests/baseline/f-backtrace-v1-closure.tsv"
PREFIX="xlang: [XLANG_F_BACKTRACE_V1]"

# G.7: complete existing resolve_shu. Explicit XLANG that is missing or
# non-native returns 1 (caller hard-dies). Unset XLANG prefers asm.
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

die() {
  echo "f-backtrace-v1 gate FAIL: $*" >&2
  echo "${PREFIX} status=fail static=${STATIC_OK:-0} ensure=${ENSURE_OK:-0} sym=${SYM_OK:-0} xplat=${XPLAT_OK:-0} skip=${SKIP:-0} host=$(ci_host_summary)"
  exit 1
}

STATIC_OK=0
ENSURE_OK=0
SYM_OK=0
XPLAT_OK=0
SKIP=1

# Explicit XLANG that is missing/non-native hard-dies BEFORE static /
# leftover nested std-backtrace-symbolicate / leftover nested
# std-backtrace-xplat (refuse leftover SKIP→OK / leftover ignore of
# explicit-bad / leftover XLANG fallthrough). leftover nested product
# path stays when XLANG is unset (do not rewrite leftover nested
# std-backtrace-symbolicate / leftover nested std-backtrace-xplat).
# PLATFORM: SHARED — product path honesty; Ubuntu gold still required.
if [ -n "${XLANG:-}" ]; then
  XLANG_BIN="$(resolve_shu)" || die "explicit XLANG not native (refuse leftover XLANG fallthrough / leftover ignore of explicit-bad / leftover SKIP→OK)"
fi

echo "=== F-backtrace v1: backtrace.c → backtrace.x (honesty) ==="
[ -f "$DOC" ] || die "missing $DOC"
grep -q 'F-backtrace v1' "$DOC" || die "doc missing F-backtrace v1 marker"
grep -qE '^## Gate' "$DOC" || die "doc missing ## Gate section"
[ -f "$MANIFEST" ] || die "missing $MANIFEST"
[ -f xbuild ] || die "missing xbuild"
if [ -f compiler/Makefile ]; then
  die "compiler/Makefile resurrected (use ./xbuild)"
fi
[ -f std/backtrace/backtrace.x ] || die "missing backtrace.x"
[ ! -f std/backtrace/backtrace.c ] || die "backtrace.c should be deleted"
grep -q 'backtrace_f_backtrace_v1_marker_c' std/backtrace/backtrace.x || die "backtrace.x missing v1 marker"

while IFS=$'\t' read -r item_id kind anchor _notes; do
  [ -z "${item_id:-}" ] && continue
  case "$item_id" in \#*) continue ;; esac
  case "$kind" in
    file|doc|gate|makefile)
      [ -f "$anchor" ] || die "missing $anchor ($item_id)"
      ;;
    absent)
      [ ! -f "$anchor" ] || die "$anchor should be absent ($item_id)"
      ;;
    *)
      die "manifest unknown kind '$kind' for $item_id"
      ;;
  esac
done < "$MANIFEST"
STATIC_OK=1

if [ -n "${XLANG:-}" ]; then
  XLANG_BIN="$(resolve_shu)" || die "explicit XLANG not native (refuse leftover XLANG fallthrough / leftover ignore of explicit-bad / leftover SKIP→OK)"
else
  XLANG_BIN="$(resolve_shu)" || die "no native xlang/xlang_asm/xlang-c (refuse leftover XLANG fallthrough / leftover SKIP→OK / leftover auto-make)"
fi
export XLANG="$XLANG_BIN"
export XLANG_LINK_XLANG="$XLANG_BIN"
export XLANG_SKIP_SUBSCRIPT_MAKE=1
SKIP=0

# leftover auto-make retired: require the leaf already present (refuse try-heat/g05).
# PLATFORM: SHARED — missing leaf = hard die; Ubuntu gold still required.
if [ ! -f std/backtrace/backtrace.o ]; then
  die "missing std/backtrace/backtrace.o (refuse leftover auto-make)"
fi
ENSURE_OK=1

# Hard-delegate already soft→硬绿 STD-052 symbolicate.
if [ -f tests/run-std-backtrace-symbolicate-gate.sh ]; then
  echo "=== F-backtrace v1: delegate run-std-backtrace-symbolicate-gate ==="
  chmod +x tests/run-std-backtrace-symbolicate-gate.sh
  if ! tests/run-std-backtrace-symbolicate-gate.sh; then
    die "std-backtrace-symbolicate sub-gate failed"
  fi
  SYM_OK=1
fi

# STD-147 xplat observational: fossil DOC sections (product residual).
if [ -f tests/run-std-backtrace-xplat-gate.sh ]; then
  echo "=== F-backtrace v1: std-backtrace-xplat (observational; DOC residual) ==="
  chmod +x tests/run-std-backtrace-xplat-gate.sh
  if tests/run-std-backtrace-xplat-gate.sh; then
    XPLAT_OK=1
  else
    echo "f-backtrace-v1 WARN: std-backtrace-xplat failed (observational)" >&2
    XPLAT_OK=0
  fi
fi

echo "${PREFIX} status=ok static=${STATIC_OK} ensure=${ENSURE_OK} sym=${SYM_OK} xplat=${XPLAT_OK} skip=${SKIP} host=$(ci_host_summary)"
echo "f-backtrace-v1 std.backtrace gate OK (F-backtrace v1; honesty)"
