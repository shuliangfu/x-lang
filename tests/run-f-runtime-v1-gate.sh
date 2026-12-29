#!/usr/bin/env bash
# F-runtime v1: std.runtime de-C (runtime.x; zero glue C).
#
# Usage: ./tests/run-f-runtime-v1-gate.sh
#        XLANG=./compiler/xlang_asm ./tests/run-f-runtime-v1-gate.sh
# 2026-08-27: Honesty — hard-fail static TSV + ## Gate + prefer-asm ensure +
# STD-028 runtime-panic-hook hard delegate. Soft XLANG_F_RUNTIME_V1_FAIL retired.
# Root: soft die→exit0 = portable false-green (static+panic-hook already green).
# Report static=/ensure=/panic=/skip=.
# Honesty: leftover XLANG fallthrough (`for cand in "${XLANG:-}" …`)
# retired. Explicit-bad XLANG / missing native = hard die FIRST (before
# static / leftover nested std-runtime-panic-hook; refuse leftover ignore
# of explicit-bad). leftover auto-make of runtime.o (`xlang_compiler_make`
# even when the leaf is present — try-heat/g05 raced L2) retired.
# leftover unused compiler-make.sh sourced unused after leftover
# auto-make retired. Missing leaf .o = hard die. leftover nested
# std-runtime-panic-hook stay.
# G.7: complete existing resolve_shu; converge dod_native_exe; do not
# fork a third resolver.
# PLATFORM: SHARED archaeology.
set -e
cd "$(dirname "$0")/.."
# shellcheck source=tests/lib/dod-native-exe.sh
source "$(dirname "$0")/lib/dod-native-exe.sh"
# shellcheck source=tests/lib/ci-host.sh
. "$(dirname "$0")/lib/ci-host.sh"

DOC="analysis/archive/phase/phase-f-runtime-v1.md"
MANIFEST="tests/baseline/f-runtime-v1-closure.tsv"
PREFIX="xlang: [XLANG_F_RUNTIME_V1]"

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
  echo "f-runtime-v1 gate FAIL: $*" >&2
  echo "${PREFIX} status=fail static=${STATIC_OK:-0} ensure=${ENSURE_OK:-0} panic=${PANIC_OK:-0} skip=${SKIP:-0} host=$(ci_host_summary)"
  exit 1
}

STATIC_OK=0
ENSURE_OK=0
PANIC_OK=0
SKIP=1

# Explicit XLANG that is missing/non-native hard-dies BEFORE static /
# leftover nested std-runtime-panic-hook (refuse leftover SKIP→OK /
# leftover ignore of explicit-bad / leftover XLANG fallthrough). leftover
# auto-make of runtime.o retired; leftover nested std-runtime-panic-hook
# stay.
# PLATFORM: SHARED — product path honesty; Ubuntu gold still required.
if [ -n "${XLANG:-}" ]; then
  XLANG_BIN="$(resolve_shu)" || die "explicit XLANG not native (refuse leftover XLANG fallthrough / leftover ignore of explicit-bad / leftover SKIP→OK)"
fi

echo "=== F-runtime v1: std.runtime runtime.c → runtime.x (honesty) ==="
[ -f "$DOC" ] || die "missing $DOC"
grep -q 'F-runtime v1' "$DOC" || die "doc missing F-runtime v1 marker"
grep -qE '^## Gate' "$DOC" || die "doc missing ## Gate section"
[ -f "$MANIFEST" ] || die "missing $MANIFEST"
[ -f xbuild ] || die "missing xbuild"
if [ -f compiler/Makefile ]; then
  die "compiler/Makefile resurrected (use ./xbuild)"
fi
[ -f std/runtime/runtime.x ] || die "missing runtime.x"
[ ! -f std/runtime/runtime.c ] || die "runtime.c should be deleted"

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
if [ ! -f std/runtime/runtime.o ]; then
  die "missing std/runtime/runtime.o (refuse leftover auto-make)"
fi
ENSURE_OK=1

# STD-028 panic-hook already green; hard-delegate as product signal.
if [ -f tests/run-std-runtime-panic-hook-gate.sh ]; then
  echo "=== F-runtime v1: delegate run-std-runtime-panic-hook-gate ==="
  chmod +x tests/run-std-runtime-panic-hook-gate.sh
  if ! tests/run-std-runtime-panic-hook-gate.sh; then
    die "std-runtime-panic-hook sub-gate failed"
  fi
  PANIC_OK=1
fi

echo "${PREFIX} status=ok static=${STATIC_OK} ensure=${ENSURE_OK} panic=${PANIC_OK} skip=${SKIP} host=$(ci_host_summary)"
echo "f-runtime-v1 std.runtime gate OK (F-runtime v1; honesty)"
