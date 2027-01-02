#!/bin/bash
# g05_prepare_and_relink.sh — G-05 100%：产品路径编排（依赖准备 + 最终链接）
#
# 产品日常 xlang/xlang_asm 的**编排图**全部在 shell：
#   g05_ensure_relink_prereqs.sh → g05_relink_env.sh → g05_relink_xlang.sh
# Makefile **不**参与产品路径（仅冷启动 / 单文件 .o 规则兜底）。
#
# 用法（compiler/ 目录）：
#   bash scripts/g05_prepare_and_relink.sh              # default: sync xlang → xlang_asm
#   bash scripts/g05_prepare_and_relink.sh --no-sync     # xlang only (relink-xlang)
#   bash scripts/g05_prepare_and_relink.sh --sync        # force sync (explicit)
#   G05_SYNC_ASM=0 bash scripts/g05_prepare_and_relink.sh  # env still honored when no CLI flag
#
# wave885 B7B residual G05_SYNC inject hygiene (G.7 有则补全):
#   Makefile no longer injects G05_SYNC_ASM=0/1 on recipes. CLI --no-sync is the
#   intentional override for relink-xlang; bare call defaults to sync (=1).
#   Env G05_SYNC_ASM remains for xbuild / refresh / probes (not recipe inject).
# PLATFORM: SHARED — product link path identical on mac / Ubuntu / Windows host.
# NOT physical delete — thin edges + B2 + mk lists + LD / pipeline bags remain.

set -e
# Knife 255 / 10.1: product path forbids typeck/codegen residual host-cc
# in g05_relink_env (tip allow_legacy + keep typeck_ctfe.o). Archaeology:
# XLANG_TYPECK_HOST_CC=1. Full cold zero-cc is 10.2.
XLANG_TYPECK_HOST_CC="${XLANG_TYPECK_HOST_CC:-0}"
export XLANG_TYPECK_HOST_CC
cd "$(dirname "$0")/.."

# Default: sync xlang_asm (historic G05_SYNC_ASM:-1).
SYNC_ASM="${G05_SYNC_ASM:-1}"
_cli_sync_set=0
for arg in "$@"; do
  case "$arg" in
    --no-sync|nosync|0)
      SYNC_ASM=0
      _cli_sync_set=1
      ;;
    --sync|sync|1)
      SYNC_ASM=1
      _cli_sync_set=1
      ;;
    -h|--help)
      cat <<'EOF'
Usage: g05_prepare_and_relink.sh [--no-sync|--sync]
  --no-sync  build/relink xlang only (do not cp to xlang_asm)
  --sync     also sync xlang → xlang_asm (default when unset)
  G05_SYNC_ASM=0|1 still honored when no CLI flag is given
EOF
      exit 0
      ;;
    *)
      echo "g05_prepare_and_relink: unknown arg: $arg (try --help)" >&2
      exit 2
      ;;
  esac
done
# CLI flag is authoritative when present; else env/default already applied.
if [ "$_cli_sync_set" = "1" ]; then
  :
fi

# Class BV: compact token/typekind tag tables (strong; leftover Cap stubs weak).
if [[ ! -s src/token_typekind_tag_tables.o || seeds/token_typekind_tag_tables.c -nt src/token_typekind_tag_tables.o ]]; then
  echo "g05_prepare_and_relink: cc -c seeds/token_typekind_tag_tables.c"
  ${CC:-cc} ${CFLAGS:--O2} -I include -c seeds/token_typekind_tag_tables.c -o src/token_typekind_tag_tables.o
fi

# s295: typool typool-shown typool typool-in-place typool typool-G.7 typool typool-redefine typool typool-of typool typool-live typool typool-.o typool typool-files typool typool-broke typool typool-official typool typool-env typool typool-gates typool typool-that typool typool-nm typool typool-the typool typool-original typool typool-name
# typool typool-(cg002 typool typool-skipped typool typool-arm64_enc_addsub_sp_imm_chunks typool typool-override typool typool-prepend typool typool-→ typool typool-undef). typool typool-Restore typool typool-any typool typool-leftover typool typool-__s295_loser typool typool-names typool typool-before typool typool-ensure typool typool-loads typool typool-env.
# typool typool-Later typool typool-G.7 typool typool-demotes typool typool-on typool typool-sidecar typool typool-copies typool typool-only typool typool-; typool typool-this typool typool-restore typool typool-is typool typool-a typool typool-no-op typool typool-when typool typool-no typool typool-leftover typool typool-remains.
# PLATFORM: MACOS|DARWIN · no FORCE_CC.
if [ "$(uname -s 2>/dev/null)" = "Darwin" ]; then
  _s295_oc=""
  if [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _s295_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _s295_oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v llvm-objcopy >/dev/null 2>&1; then
    _s295_oc=$(command -v llvm-objcopy)
  elif command -v objcopy >/dev/null 2>&1; then
    _s295_oc=$(command -v objcopy)
  fi
  python3 - "$_s295_oc" <<'PYEOF' || exit 1
import os, re, subprocess, sys
from pathlib import Path

oc = sys.argv[1] if len(sys.argv) > 1 else ""
pat = re.compile(r"^(.*)__s295_loser(?:_[0-9a-f]{8})?$")
nfiles = nsyms = 0
pending = []
for p in Path(".").rglob("*.o"):
    if "g05_s295_g7" in p.parts:
        continue
    try:
        out = subprocess.check_output(["nm", "-m", str(p)], stderr=subprocess.DEVNULL, text=True, errors="replace")
    except (OSError, subprocess.CalledProcessError):
        continue
    present = set()
    to_restore = []
    for line in out.splitlines():
        if "undefined" in line:
            continue
        if " external " not in line:
            continue
        parts = line.split()
        if not parts:
            continue
        typool_sym = parts[-1]
        present.add(typool_sym)
        m = pat.match(typool_sym)
        if m and m.group(1).startswith("_"):
            to_restore.append((typool_sym, m.group(1)))
    if not to_restore:
        continue
    cmds = []
    seen_old = set()
    for old, new in to_restore:
        if old in seen_old:
            continue
        seen_old.add(old)
        if new in present:
            print("g05_prepare_and_relink: WARN s295 typool typool-skip typool typool-restore typool typool-%s typool typool-→ typool typool-%s typool typool-on typool typool-%s typool typool-(typool typool typool-original typool typool-name typool typool-already typool typool-present)" % (old, new, p), file=sys.stderr)
            continue
        cmds.append((old, new))
        present.add(new)
    if cmds:
        pending.append((str(p), cmds))

if pending and not oc:
    print("g05_prepare_and_relink: ERROR s295 typool typool-needs typool typool-objcopy typool typool-to typool typool-restore typool typool-%d typool typool-in-place typool typool-G.7 typool typool-leftover typool typool-file(s)" % len(pending), file=sys.stderr)
    sys.exit(1)

for path, cmds in pending:
    cmd = [oc]
    for old, new in cmds:
        cmd.append("--redefine-sym=" + old + "=" + new)
    cmd.append(path)
    r = subprocess.run(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True, errors="replace")
    if r.returncode != 0:
        print("g05_prepare_and_relink: ERROR s295 typool typool-restore typool typool-failed typool typool-on typool typool-%s typool typool-(rc typool typool-%d): typool typool-%s" % (path, r.returncode, (r.stderr or "").strip()), file=sys.stderr)
        sys.exit(1)
    nfiles += 1
    nsyms += len(cmds)

if nfiles:
    print("g05_prepare_and_relink: s295 typool typool-restored typool typool-%d typool typool-in-place typool typool-G.7 typool typool-leftover typool typool-name(s) typool typool-in typool typool-%d typool typool-file(s) typool typool-before typool typool-ensure typool typool-env typool typool-gates" % (nsyms, nfiles), file=sys.stderr)
PYEOF
  unset _s295_oc
fi

echo "g05_prepare_and_relink: ensure prereqs (shell, no make)"
# Egg renames (assign_rhs → _mega, logor/logand → _pabi_stubdead) run
# only under this flag. Bootstrap phase1 also sources g05_relink_env via
# pthin prefer and must keep the short names. PLATFORM: SHARED.
export XLANG_G05_PRODUCT_LINK=1
# Pin the overlay compiler stamp for this prepare. The first env source
# rebuilds thins older than this stamp; later sources in the same prepare
# reuse them even after the link updates xlang. PLATFORM: SHARED.
mkdir -p build_asm
: > build_asm/g05_overlay_cc.stamp
export XLANG_G05_OVERLAY_STAMP_PIN=1
bash scripts/g05_ensure_relink_prereqs.sh

echo "g05_prepare_and_relink: export link env (shell) + final link"
# shellcheck disable=SC2046
eval "$(bash scripts/g05_relink_env.sh)"
export G05_CC G05_CFLAGS G05_OUT G05_XLANG_C G05_BOOTSTRAP G05_OBJS G05_LINK_WINNERS
# g05_relink_xlang also reads G05_SYNC_ASM; prepare owns outer cp when SYNC_ASM=1.
# Keep inner sync off so we do not double-cp; outer block below is the authority.
export G05_SYNC_ASM=0
bash scripts/g05_relink_xlang.sh
# Win tip: driver_run_asm_backend misloads 7th arg (argv) from 0x10(%rbp).
if [ "$(uname -s 2>/dev/null | cut -c1-5)" = "MINGW" ] || [ "$(uname -o 2>/dev/null)" = "Msys" ] || [ -n "$WINDIR" ]; then
  python3 scripts/win_pe_argv7_patch.py ./xlang.exe ./xlang ./xlang_asm.exe ./xlang_asm 2>/dev/null || true
fi

if [ "$SYNC_ASM" = "1" ]; then
  _sync_src="${G05_OUT:-xlang}"
  # MinGW -o xlang often materializes as xlang.exe. PLATFORM: WINDOWS.
  case "$(uname -s 2>/dev/null)" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      if [ -f "${_sync_src}.exe" ]; then
        _sync_src="${_sync_src}.exe"
      fi
      ;;
  esac
  cp -f "$_sync_src" xlang_asm
  # Keep xlang_asm.exe for PE tools that expect the .exe suffix.
  case "$(uname -s 2>/dev/null)" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      if [ -f "$_sync_src" ]; then
        cp -f "$_sync_src" xlang_asm.exe 2>/dev/null || true
      fi
      ;;
  esac
  echo "g05_prepare_and_relink: xlang_asm OK (synced from $_sync_src)"
fi

# Stage-2: pin egg may have baked fmt_check_cmd_driver via host-C (auto-deny
# pure-asm when lea_rax missing) or a stale pure-asm thin. Once this-wave
# xlang_asm carries pipeline_asm_modlet_lea_rax_*, FORCE rebuild fmt with it
# and relink once so product ships pure-asm fmt. PLATFORM: SHARED · G.7
# single ensure body (try-other-l2-prefer); skip when lea_rax absent.
_fmt_o="src/driver/fmt_check_cmd_driver.o"
_stage2_xl=""
if [ -x ./xlang_asm ]; then
  _stage2_xl=./xlang_asm
elif [ -x ./xlang ]; then
  _stage2_xl=./xlang
fi
# note743y.6.23: tip-cold tip SEGV on fmt_check_cmd_thin; Cap tip / pin-egg
# emit. Probe tip; on signal/CG002 miss, switch XLANG to Cap tip / egg so
# FORCE does not fill g05_xasm_crash.log. PLATFORM: MACOS tip cold.
if [ "$(uname -s 2>/dev/null || true)" = "Darwin" ] && [ -n "$_stage2_xl" ]; then
  _s2_probe="$(mktemp "${TMPDIR:-/tmp}/stage2_fmt_probe.XXXXXX.o")"
  _s2_rc=0
  "$_stage2_xl" -backend asm -c src/driver/fmt_check_cmd_thin.x -o "$_s2_probe" \
    >/dev/null 2>&1 || _s2_rc=$?
  if [ "$_s2_rc" -ne 0 ] || [ ! -s "$_s2_probe" ]; then
    _s2_alt=""
    for _s2c in /tmp/cap_tip_l4_safe_406200eef /tmp/cap_tip_l4_safe_* \
      "${HOME:-}/.cache/xlang_cap_tip_l4" .cap_tip_l4_cache; do
      [ -x "$_s2c/xlang_asm" ] && { _s2_alt="$_s2c/xlang_asm"; break; }
      [ -x "$_s2c/xlang" ] && { _s2_alt="$_s2c/xlang"; break; }
    done
    if [ -z "$_s2_alt" ] && [ -x seeds/bootstrap_xlangc.darwin.arm64 ]; then
      _s2_alt=seeds/bootstrap_xlangc.darwin.arm64
    fi
    if [ -n "$_s2_alt" ]; then
      echo "g05_prepare_and_relink: stage2 tip fmt probe FAIL (rc=$_s2_rc) → $_s2_alt" >&2
      _stage2_xl="$_s2_alt"
    fi
  fi
  rm -f "$_s2_probe"
  unset _s2_probe _s2_rc _s2_alt _s2c
fi
if [ -n "$_stage2_xl" ] \
  && nm "$_stage2_xl" 2>/dev/null | grep -q 'pipeline_asm_modlet_lea_rax_' \
  && [ -f scripts/ensure_host_cc_seed_o.sh ]; then
  _fmt_before=0
  if [ -f "$_fmt_o" ]; then
    # GNU stat -f is --file-system. It prints free-block text on stdout and
    # exits non-zero, so `stat -f %m || stat -c %Y` stores both. Two reads
    # then differ whenever the volume changes, stage2 relinks, and Linux
    # links the Darwin assign-rhs twin (U glue_emit_assign_rhs_elf_c_mega).
    # Darwin stat -f %m is the file mtime. PLATFORM: SHARED.
    if [ "$(uname -s 2>/dev/null || true)" = "Darwin" ]; then
      _fmt_before=$(stat -f %m "$_fmt_o" 2>/dev/null || echo 0)
    else
      _fmt_before=$(stat -c %Y "$_fmt_o" 2>/dev/null || echo 0)
    fi
  fi
  echo "g05_prepare_and_relink: stage2 FORCE fmt_check_cmd_driver (lea_rax tip)"
  # shellcheck disable=SC2097,SC2098
  if XLANG="$_stage2_xl" FORCE=1 XLANG_G05_PREFER_X_O=1 \
    bash scripts/ensure_host_cc_seed_o.sh try-other-l2-prefer "$_fmt_o"; then
    _fmt_after=0
    if [ -f "$_fmt_o" ]; then
      if [ "$(uname -s 2>/dev/null || true)" = "Darwin" ]; then
        _fmt_after=$(stat -f %m "$_fmt_o" 2>/dev/null || echo 0)
      else
        _fmt_after=$(stat -c %Y "$_fmt_o" 2>/dev/null || echo 0)
      fi
    fi
    if [ "$_fmt_after" != "$_fmt_before" ]; then
      echo "g05_prepare_and_relink: stage2 fmt rebuilt; relink once"
      # shellcheck disable=SC2046
      eval "$(bash scripts/g05_relink_env.sh)"
      export G05_CC G05_CFLAGS G05_OUT G05_XLANG_C G05_BOOTSTRAP G05_OBJS G05_LINK_WINNERS
      export G05_SYNC_ASM=0
      bash scripts/g05_relink_xlang.sh
      if [ "$SYNC_ASM" = "1" ]; then
        _sync_src="${G05_OUT:-xlang}"
        case "$(uname -s 2>/dev/null)" in
          MINGW*|MSYS*|CYGWIN*|Windows_NT*)
            if [ -f "${_sync_src}.exe" ]; then
              _sync_src="${_sync_src}.exe"
            fi
            ;;
        esac
        cp -f "$_sync_src" xlang_asm
        case "$(uname -s 2>/dev/null)" in
          MINGW*|MSYS*|CYGWIN*|Windows_NT*)
            cp -f "$_sync_src" xlang_asm.exe 2>/dev/null || true
            ;;
        esac
        echo "g05_prepare_and_relink: stage2 xlang_asm re-synced"
      fi
    else
      echo "g05_prepare_and_relink: stage2 fmt unchanged (already tip)"
    fi
  else
    echo "g05_prepare_and_relink: WARN stage2 fmt ensure failed (keep prior .o)" >&2
  fi
fi

# PLATFORM: LINUX — tip asm slot frames (sub $0x1038 / $0x8a8) overlap
# u8[4] with Option_ptr_u8. Host-cc the authoritative .x thins and
# trampoline. Good prologues (warm gcc / Darwin / already trampolined)
# return in the probe, before -E. PLATFORM: SHARED call, Linux body.
if [ -f scripts/overlay_tip_slot_bytes_gcc.sh ] && [ -f xlang_asm ]; then
  bash scripts/overlay_tip_slot_bytes_gcc.sh xlang_asm
fi

echo "g05_prepare_and_relink OK"
