#!/usr/bin/env bash
# pure_ld_shared.sh — 11.1.4 pure-ld platform helpers (G.7 single authority)
#
# Sourced by:
#   · bootstrap_driver_seed_link.sh  (cold phase1/final · wave772)
#   · g05_relink_xlang.sh            (product g05 final link · wave773)
#
# PLATFORM: SHARED — freestanding eligibility + multidef / entry composition
# PLATFORM: MACOS  — syslibroot / -dynamic / -arch / -platform_version / -lSystem
# PLATFORM: LINUX  — --dynamic-linker (glibc INTERP; -lc dynamic) + multidef;
#                    g05 nostdlib -static ignores the interp flag
# PLATFORM: WINDOWS — pure-ld not eligible (caller uses named CC residual only)
#
# G.7: Do not open a second pure-ld platform table in cold or g05.
# Object lists stay at the caller (Makefile export / g05_relink_env).
# wave774: callers must not silently fall back to CC after pure_ld_try_link fails;
#          FORCE_CC / ineligible host are the only named CC residual entries.
#
# Wave: 772 platform prefix in seed_link · 773 extract + g05 prefer · 774 drop silent fallback.

# ---------------------------------------------------------------------------
# pure_ld_platform_prefix — stdout: space-separated ld flags
# Returns 1 when host cannot pure-ld (Windows / missing Darwin SDK /
# Linux glibc interp not found).
# ---------------------------------------------------------------------------
pure_ld_platform_prefix() {
  local os arch sdk ver interp c
  os="$(uname -s 2>/dev/null || echo Unknown)"
  arch="$(uname -m 2>/dev/null || echo unknown)"
  case "$os" in
    Darwin)
      sdk=""
      if command -v xcrun >/dev/null 2>&1; then
        sdk="$(xcrun --show-sdk-path 2>/dev/null || true)"
      fi
      if [ -z "$sdk" ] || [ ! -d "$sdk" ]; then
        for c in \
          /Applications/Xcode.app/Contents/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk \
          /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk
        do
          if [ -d "$c" ]; then sdk="$c"; break; fi
        done
      fi
      if [ -z "$sdk" ] || [ ! -d "$sdk" ]; then
        echo "pure_ld_shared: Darwin SDK not found (need xcrun --show-sdk-path)" >&2
        return 1
      fi
      ver="$(sw_vers -productVersion 2>/dev/null || echo 14.0)"
      case "$arch" in
        arm64|aarch64) arch=arm64 ;;
        x86_64|amd64) arch=x86_64 ;;
      esac
      # Match clang freestanding link shape (dynamic + syslibroot + platform).
      printf '%s\n' "-syslibroot ${sdk} -dynamic -arch ${arch} -platform_version macos ${ver} ${ver}"
      return 0
      ;;
    Linux)
      # PLATFORM: LINUX — cold seed pure-ld uses -lc (dynamic). GNU ld
      # without --dynamic-linker may write PT_INTERP /lib/ld64.so.1
      # (ENOENT on Ubuntu glibc; binutils 2.46 sit-red 2026-09-05).
      # Candidate list = labi_linux_hosted_dyn_linker (runtime_link_abi).
      # G.7 complete this prefix; do not open a second interp table.
      # g05 nostdlib -static ignores --dynamic-linker.
      interp=""
      case "$arch" in
        x86_64|amd64)
          for c in \
            /lib64/ld-linux-x86-64.so.2 \
            /lib/x86_64-linux-gnu/ld-linux-x86-64.so.2 \
            /lib/ld-linux-x86-64.so.2
          do
            if [ -e "$c" ]; then interp="$c"; break; fi
          done
          ;;
        aarch64|arm64)
          for c in \
            /lib/ld-linux-aarch64.so.1 \
            /lib/aarch64-linux-gnu/ld-linux-aarch64.so.1
          do
            if [ -e "$c" ]; then interp="$c"; break; fi
          done
          ;;
      esac
      if [ -z "$interp" ]; then
        echo "pure_ld_shared: Linux dynamic linker not found (arch=$arch)" >&2
        return 1
      fi
      printf '%s\n' "--dynamic-linker ${interp}"
      return 0
      ;;
    *)
      echo "pure_ld_shared: unsupported host OS=$os for pure-ld" >&2
      return 1
      ;;
  esac
}

# ---------------------------------------------------------------------------
# pure_ld_multidef_flags — host multidef for final executable / ld -r merge
# PLATFORM: MACOS — Apple ld treats `-multiply_defined` as obsolete (warning on
#           every g05 pure-ld; new ld may error `path=suppress`). Product g05
#           relies on G.7 single authority (no duplicate strong T), so Darwin
#           returns empty — same as experimental_bootstrap. Do NOT reintroduce.
# PLATFORM: LINUX — GNU ld still supports --allow-multiple-definition (thin
#           inject first-wins / residual strong overlays).
# PLATFORM: WINDOWS — MinGW/MSYS ld is GNU-like; same flag for leftover-PE
#           pabi rest+standalone first-wins merge (709 overlapping T). Darwin
#           stays empty (obsolete -multiply_defined).
# ---------------------------------------------------------------------------
pure_ld_multidef_flags() {
  case "$(uname -s 2>/dev/null || echo Unknown)" in
    Darwin) printf '%s\n' "" ;;
    Linux) printf '%s\n' "--allow-multiple-definition" ;;
    Windows_NT*|MINGW*|MSYS*|CYGWIN*) printf '%s\n' "--allow-multiple-definition" ;;
    *) printf '%s\n' "" ;;
  esac
}

# ---------------------------------------------------------------------------
# pure_ld_freestanding_ok — 0 if freestanding crt0 pure-ld is eligible
# Mirrors Makefile SEED_LINK_PURE_OK (Darwin any arch · Linux x86_64).
# ---------------------------------------------------------------------------
pure_ld_freestanding_ok() {
  local os arch
  os="$(uname -s 2>/dev/null || echo Unknown)"
  arch="$(uname -m 2>/dev/null || echo unknown)"
  case "$os" in
    Darwin) return 0 ;;
    Linux)
      case "$arch" in
        x86_64|amd64) return 0 ;;
        *) return 1 ;;
      esac
      ;;
    *) return 1 ;;
  esac
}

# ---------------------------------------------------------------------------
# pure_ld_default_entry — freestanding entry flag (stdout)
# ---------------------------------------------------------------------------
pure_ld_default_entry() {
  printf '%s\n' "-e _start"
}

# ---------------------------------------------------------------------------
# pure_ld_default_libc_tail — -lSystem / -lc for freestanding-with-libc
# (cold seed · g05 when not nostdlib). Empty string for nostdlib product.
# ---------------------------------------------------------------------------
pure_ld_default_libc_tail() {
  case "$(uname -s 2>/dev/null || echo Unknown)" in
    Darwin) printf '%s\n' "-lSystem" ;;
    Linux) printf '%s\n' "-lc" ;;
    *) printf '%s\n' "" ;;
  esac
}

# ---------------------------------------------------------------------------
# pure_ld_resolve_ld — pick ld binary (arg preferred, else PATH)
# ---------------------------------------------------------------------------
pure_ld_resolve_ld() {
  local preferred="${1:-}"
  if [ -n "$preferred" ]; then
    if [ -x "$preferred" ]; then
      printf '%s\n' "$preferred"
      return 0
    fi
    if command -v "$preferred" >/dev/null 2>&1; then
      command -v "$preferred"
      return 0
    fi
  fi
  if command -v ld >/dev/null 2>&1; then
    command -v ld
    return 0
  fi
  return 1
}

# ---------------------------------------------------------------------------
# pure_ld_darwin_force_load_prefer_archives — rewrite OBJS for Apple ld.
#
# PLATFORM: MACOS — `pure_ld_partial_merge` may leave a libtool **static archive**
# named `*.o` when `ld -r` rejects F7 two-segment MH_OBJECT / strong dups.
# Apple ld archive semantics: a **weak** definition already present from a real
# MH_OBJECT (e.g. `asm_experimental_symbol_bridge` XLANG_WEAK
# `asm_asm_codegen_elf_o`) satisfies the reference, so the archive member that
# holds the **strong** product body is never pulled → tip product keeps the
# weak stub → asm codegen returns immediately → CG002 `code_len=0`.
#
# Prefer thin+rest merges are ≤2 real members. Multi-slice first-wins archives
# (labi / pipeline_abi / driver_no_c, many members, intentional selective pull)
# must stay plain archives — force-loading them surfaces duplicate strongs.
#
# G.7: single consume-side fix in pure_ld (cold seed + g05). Do not strip
# experimental weak stubs (still needed for experimental chains without the
# real bridge). LINUX ELF prefer stays real ET_REL `.o` (no-op here).
#
# Usage: pure_ld_darwin_force_load_prefer_archives "OBJS..." → stdout rewritten
# ---------------------------------------------------------------------------
pure_ld_darwin_force_load_prefer_archives() {
  local objs="$1"
  local o ft n abs out="" n_force=0
  case "$(uname -s 2>/dev/null || echo Unknown)" in
    Darwin) ;;
    *) printf '%s\n' "$objs"; return 0 ;;
  esac
  for o in $objs; do
    case "$o" in
      -*) out="${out}${out:+ }$o"; continue ;;
    esac
    if [ ! -f "$o" ]; then
      out="${out}${out:+ }$o"
      continue
    fi
    ft="$(file -b "$o" 2>/dev/null || true)"
    case "$ft" in
      *archive*|*ar\ archive*)
        n="$(ar t "$o" 2>/dev/null | grep -cv 'SYMDEF' || echo 0)"
        n="$(printf '%s' "$n" | tr -d '[:space:]')"
        if [ -n "$n" ] && [ "$n" -le 2 ] 2>/dev/null; then
          abs="$(cd "$(dirname "$o")" && pwd)/$(basename "$o")"
          out="${out}${out:+ }-force_load ${abs}"
          n_force=$((n_force + 1))
        else
          out="${out}${out:+ }$o"
        fi
        ;;
      *) out="${out}${out:+ }$o" ;;
    esac
  done
  if [ "$n_force" -gt 0 ]; then
    echo "pure_ld_shared: Darwin -force_load prefer archives ×${n_force} (weak-stub vs libtool .o)" >&2
  fi
  printf '%s\n' "$out"
}

# pure_ld_try_link — run pure ld once
# Usage: pure_ld_try_link OUT "OBJS..." ENTRY TAIL [EXTRA_LD_FLAGS] [LD_BIN]
#   ENTRY/TAIL/EXTRA are space-separated flag strings (may be empty).
# Returns 0 on success. Does not fall back to CC (caller owns residual).
# ---------------------------------------------------------------------------
pure_ld_try_link() {
  local out="$1"
  local objs="$2"
  local entry="${3:-}"
  local tail="${4:-}"
  local extra="${5:-}"
  local ld_pref="${6:-}"
  local plat ld_bin multidef n_objs

  if [ -z "$out" ] || [ -z "$objs" ]; then
    echo "pure_ld_shared: pure_ld_try_link needs OUT and OBJS" >&2
    return 1
  fi
  if ! pure_ld_freestanding_ok; then
    echo "pure_ld_shared: host not freestanding pure-ld eligible" >&2
    return 1
  fi
  plat="$(pure_ld_platform_prefix)" || return 1
  ld_bin="$(pure_ld_resolve_ld "$ld_pref")" || {
    echo "pure_ld_shared: ld not found" >&2
    return 1
  }
  multidef="$(pure_ld_multidef_flags)"
  # PLATFORM: MACOS — expand prefer libtool archives so strong bodies beat weak stubs.
  objs="$(pure_ld_darwin_force_load_prefer_archives "$objs")"
  n_objs=$(printf '%s\n' "$objs" | wc -w | tr -d ' ')
  echo "pure_ld_shared: ld=$(basename "$ld_bin") → $out ($n_objs objs)" >&2
  # shellcheck disable=SC2086
  if "$ld_bin" $plat $multidef $extra $entry -o "$out" $objs $tail; then
    echo "pure_ld_shared: OK pure-ld $out" >&2
    return 0
  fi
  echo "pure_ld_shared: pure-ld failed for $out" >&2
  return 1
}

# ---------------------------------------------------------------------------
# pure_ld_partial_merge — merge .o files into a single relocatable .o.
# Replaces `$CC -r -nostdlib -o OUT OBJS...` in the prefer hybrid path
# (thin.o + rest.o → final.o) used by ensure_host_cc_seed_o.sh and
# g05_ensure_relink_prereqs.sh (Stage 12.2.3 zero-CC partial-merge).
#
# When XLANG_ZERO_CC_LD=1: uses `ld -r` with multidef flags (zero-CC).
# When unset (default): uses `$CC -r -nostdlib` plus the same host first-wins
# flags via `-Wl` (G.7 complete: prefer/inject thin+rest is first-wins).
#
# Usage: pure_ld_partial_merge OUT OBJS...
#   OBJS is one or more .o paths (space-separated).
# Returns 0 on success, non-zero on failure. Caller owns stderr redirect.
#
# PLATFORM: SHARED — ld -r + first-wins; no syslibroot/dynamic (relocatable
#           merge, not final executable link). Flags from
#           pure_ld_multidef_flags (Darwin: empty — obsolete flag removed;
#           Linux: --allow-multiple-definition).
# PLATFORM: LINUX — gcc/ld -r without --allow-multiple-definition errors
#           "multiple definition" when thin inject overlays a strong leftover
#           (reent/arrcopy/ttc/blkpeel). Product default did not set
#           XLANG_ZERO_CC_LD, so $CC -r must wrap the same ld flag (`-Wl`).
#           Sit-red: pipeline_abi inject restore-base; hybrid stay ELF -r.
# PLATFORM: MACOS — F7 MH_OBJECT emits LC_SEGMENT __TEXT + __DATA (vtable
#           __DATA,__const). Apple `ld -r` / `cc -r` then fail:
#           "more than one LC_SEGMENT found in object file". Duplicate
#           strong defs also fail `ld -r` (obsolete `-multiply_defined` no
#           longer passed). Current product xlang -c produces two-segment
#           objects, so prefer hybrid cannot wait on a writer rewrite.
#           Complete this merge: if -r fails, `libtool -static` concatenates
#           members (Darwin final ld accepts the archive on the object list).
#           Consume-side pair: `pure_ld_darwin_force_load_prefer_archives` in
#           `pure_ld_try_link` — ≤2-member prefer archives must `-force_load` or
#           weak stubs in MH_OBJECT suppress strong member pull (CG002 code_len=0).
# ---------------------------------------------------------------------------
pure_ld_partial_merge() {
  local out="$1"; shift
  local objs="$*"
  local ld_bin multidef os cc_md _merge_pid=""
  if [ -z "$out" ] || [ -z "$objs" ]; then
    echo "pure_ld_shared: pure_ld_partial_merge needs OUT and OBJS" >&2
    return 1
  fi
  os="$(uname -s 2>/dev/null || echo Unknown)"
  # tip_l4 Win: MinGW gcc -r often fails on COFF partial link; ld -r works
  # (fmt thin+rest measured). Prefer ld -r on Windows hosts.
  # PLATFORM: WINDOWS|MSYS|MINGW|CYGWIN.
  case "$os" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      XLANG_ZERO_CC_LD="${XLANG_ZERO_CC_LD:-1}"
      ;;
  esac
  if [ "${XLANG_ZERO_CC_LD:-0}" = "1" ]; then
    ld_bin="$(pure_ld_resolve_ld)" || {
      echo "pure_ld_shared: ld not found for partial_merge" >&2
      return 1
    }
    multidef="$(pure_ld_multidef_flags)"
    # shellcheck disable=SC2086
    # PLATFORM: WINDOWS — MSYS wait can stay blocked after ld has already
    # written the merged object. r55 left rtemit_merged on disk and never
    # installed src/runtime/rt_emit_state.o. Poll the ld pid and require a
    # non-empty output. Other hosts keep the ld exit status.
    case "$os" in
      MINGW*|MSYS*|CYGWIN*|Windows_NT*)
        "$ld_bin" -r $multidef -o "$out" $objs &
        _merge_pid=$!
        if ! pure_asm_win_child_gone "$_merge_pid" 60; then
          kill -TERM "$_merge_pid" 2>/dev/null || true
          sleep 1
          kill -KILL "$_merge_pid" 2>/dev/null || true
          return 1
        fi
        if [ -s "$out" ]; then
          return 0
        fi
        return 1
        ;;
    esac
    if "$ld_bin" -r $multidef -o "$out" $objs; then
      return 0
    fi
  else
    # Product default: $CC -r. Prefer/inject first-wins needs the host
    # multiple-definition flag; ZERO_CC_LD=1 already passed it to ld.
    # Wrap pure_ld_multidef_flags as one -Wl token (spaces → commas).
    # PLATFORM: LINUX — required for ELF thin inject. PLATFORM: MACOS —
    # clang -r still rejects dups / two LC_SEGMENT; libtool below.
    multidef="$(pure_ld_multidef_flags)"
    cc_md=""
    if [ -n "$multidef" ]; then
      cc_md="-Wl,$(printf '%s' "$multidef" | tr ' ' ',')"
    fi
    # shellcheck disable=SC2086
    if ${CC:-cc} -r -nostdlib $cc_md -o "$out" $objs; then
      return 0
    fi
  fi
  # PLATFORM: MACOS — F7 two-segment MH_OBJECT / strong dups cannot ld -r.
  if [ "$os" = "Darwin" ] && command -v libtool >/dev/null 2>&1; then
    # shellcheck disable=SC2086
    libtool -static -o "$out" $objs
    return $?
  fi
  return 1
}

# ---------------------------------------------------------------------------
# pure_as_compile — assemble a .s file into a .o (zero-CC COMPILE elimination).
# Replaces `$CC -c -o OUT SRC.s` in R2 panic/crt0/typeck_f64 paths
# (Stage 12.2.3 zero-CC COMPILE migration for pure assembly files).
#
# When XLANG_ZERO_CC_AS=1: uses system `as` (zero-CC; .s files are pure
#   assembly, no C preprocessor needed — verified: 0 cpp directives in all
#   crt0_*.s / runtime_panic_*.s / typeck_f64_bits_*.s).
# When unset (default): uses `$CC -c` (original behavior; zero regression).
#
# Usage: pure_as_compile OUT SRC.s
# Returns 0 on success, non-zero on failure.
#
# PLATFORM: SHARED — `as` is available on macOS (Xcode tools) and Linux
#           (binutils). .s (lowercase) = no cpp; .S (uppercase) would need cpp
#           and must NOT use this helper.
# ---------------------------------------------------------------------------
pure_as_compile() {
  local out="$1"
  local src="$2"
  if [ -z "$out" ] || [ -z "$src" ]; then
    echo "pure_ld_shared: pure_as_compile needs OUT and SRC" >&2
    return 1
  fi
  if [ "${XLANG_ZERO_CC_AS:-0}" = "1" ]; then
    # Zero-CC: system assembler (no C compiler invoked).
    as -o "$out" "$src"
  else
    # Original path: $CC -c (zero regression when flag unset).
    # shellcheck disable=SC2086
    ${CC:-cc} -c -o "$out" "$src"
  fi
}

# ---------------------------------------------------------------------------
# pure_asm_find_objcopy — stdout: path to objcopy that supports --weaken.
# Used by pure_asm weak polish (Stage 12.0.5 ldpc pure-asm hybrid residual).
# Prefer XLANG_OBJCOPY, then llvm-objcopy / objcopy / common install paths.
# PLATFORM: SHARED — Darwin (homebrew llvm) · Linux (binutils/llvm).
# ---------------------------------------------------------------------------
pure_asm_find_objcopy() {
  local c path
  for c in \
    "${XLANG_OBJCOPY:-}" \
    llvm-objcopy \
    objcopy \
    gobjcopy \
    /opt/homebrew/opt/llvm/bin/llvm-objcopy \
    /usr/local/opt/llvm/bin/llvm-objcopy \
    /usr/bin/llvm-objcopy \
    /usr/bin/objcopy; do
    [ -n "$c" ] || continue
    path=""
    if [ -x "$c" ]; then
      path="$c"
    elif command -v "$c" >/dev/null 2>&1; then
      path="$(command -v "$c")"
    fi
    [ -n "$path" ] || continue
    # Require --weaken (llvm-objcopy / GNU binutils); nmedit cannot weak pure-asm.
    # PLATFORM: SHARED — use /usr/bin/grep when present so agent/shells that
    # shadow `grep` (ugrep wrappers without -q) do not false-negative objcopy.
    if "$path" --help 2>&1 | command grep -q -- '--weaken' 2>/dev/null \
      || "$path" --help 2>&1 | /usr/bin/grep -q -- '--weaken' 2>/dev/null; then
      printf '%s\n' "$path"
      return 0
    fi
  done
  return 1
}

# ---------------------------------------------------------------------------
# pure_asm_win_child_gone PID LIMIT
# PLATFORM: WINDOWS — MSYS `wait` can stay blocked after the child has already
# exited. r54 left objcopy as a zombie under lsp_diag_pipeline_ctx polish.
# r55 left the rt_emit_state merge object on disk and never installed the
# leaf. Poll kill -0 and do not call wait. Return 0 when the pid is gone,
# 124 when it is still alive after LIMIT seconds.
# POSIX callers keep foreground wait so the child exit status stays exact.
# ---------------------------------------------------------------------------
pure_asm_win_child_gone() {
  local pid="$1" limit="$2" waited=0
  if [ -z "$pid" ] || [ -z "$limit" ]; then
    return 1
  fi
  while [ "$waited" -le "$limit" ]; do
    if ! kill -0 "$pid" 2>/dev/null; then
      return 0
    fi
    sleep 1
    waited=$((waited + 1))
  done
  if kill -0 "$pid" 2>/dev/null; then
    return 124
  fi
  return 0
}

# pure_asm_objcopy_run OBJCOPY [args...]
# Run one objcopy. Windows backgrounds it and polls, because a foreground
# objcopy can exit while bash stays in wait. A zero return on Windows means
# the pid disappeared; the caller still checks nm. Other hosts keep the
# objcopy exit status. PLATFORM: SHARED.
pure_asm_objcopy_run() {
  local oc="$1"
  local os="" pid="" rc=0
  shift
  if [ -z "$oc" ]; then
    return 1
  fi
  os="$(uname -s 2>/dev/null || echo Unknown)"
  case "$os" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      "$oc" "$@" >/dev/null 2>&1 &
      pid=$!
      if ! pure_asm_win_child_gone "$pid" 30; then
        kill -TERM "$pid" 2>/dev/null || true
        sleep 1
        kill -KILL "$pid" 2>/dev/null || true
        return 1
      fi
      return 0
      ;;
    *)
      "$oc" "$@" 2>/dev/null
      rc=$?
      return "$rc"
      ;;
  esac
}

# pure_asm_sym_is_weak OBJ SYM
# True when nm lists SYM, or the Darwin underscore form, as W or w.
# Used after a Windows objcopy whose exit status was not waited.
# PLATFORM: SHARED.
pure_asm_sym_is_weak() {
  local obj="$1" sym="$2"
  if [ -z "$obj" ] || [ -z "$sym" ] || [ ! -s "$obj" ]; then
    return 1
  fi
  nm -g "$obj" 2>/dev/null | grep -E " [Ww] _?${sym}$" >/dev/null 2>&1
}

# ---------------------------------------------------------------------------
# pure_asm_apply_weak_polish OUT
# Mirror rt_prefer_try_x_to_o C rewrite of G05_X_O_WEAK / G05_X_O_WEAK_FUNCS
# after freestanding pure-asm emit (no temp C). G.7 有则补全 on pure_asm path:
#   · G05_X_O_WEAK=1        → objcopy --weaken (all defined globals weak)
#   · G05_X_O_WEAK_FUNCS    → --weaken-symbol per bare C name
#                             (Darwin Mach-O: try _name first, then name)
# Returns 0 on success; 1 if no capable objcopy or polish failed (caller must
# fall through to -E+$CC so product hybrid stays green without the tool).
# PLATFORM: SHARED — ELF/Mach-O weak binding; PE residual still -E path.
# Windows objcopy goes through pure_asm_objcopy_run.
# ---------------------------------------------------------------------------
pure_asm_apply_weak_polish() {
  local out="$1"
  local oc="" uname_s="" _old_ifs="" _wfn="" _ok=0
  if [ -z "$out" ] || [ ! -s "$out" ]; then
    return 1
  fi
  # No polish requested: success no-op (pure_asm caller only invokes when set).
  if [ "${G05_X_O_WEAK:-0}" != "1" ] && [ -z "${G05_X_O_WEAK_FUNCS:-}" ]; then
    return 0
  fi
  oc="$(pure_asm_find_objcopy)" || return 1
  uname_s="$(uname -s 2>/dev/null || echo Unknown)"
  if [ -n "${G05_X_O_WEAK_FUNCS:-}" ]; then
    # Named weak only (seed_link_compat 6 stubs etc.). Do NOT --weaken all.
    _old_ifs="$IFS"
    IFS=','
    for _wfn in $G05_X_O_WEAK_FUNCS; do
      _wfn="$(printf '%s' "$_wfn" | tr -d '[:space:]')"
      [ -z "$_wfn" ] && continue
      _ok=0
      # PLATFORM: MACOS|DARWIN — C symbols in Mach-O objects are underscore-prefixed.
      if [ "$uname_s" = "Darwin" ]; then
        if pure_asm_objcopy_run "$oc" --weaken-symbol="_${_wfn}" "$out"; then
          _ok=1
        fi
      fi
      if [ "$_ok" != "1" ]; then
        if ! pure_asm_objcopy_run "$oc" --weaken-symbol="${_wfn}" "$out"; then
          IFS="$_old_ifs"
          return 1
        fi
      fi
      # Windows poll does not carry objcopy's exit status. Require the symbol
      # to be weak before the next name. A missing symbol stays a hard fail,
      # same as a non-zero objcopy on the foreground path.
      case "$uname_s" in
        MINGW*|MSYS*|CYGWIN*|Windows_NT*)
          if ! pure_asm_sym_is_weak "$out" "$_wfn"; then
            IFS="$_old_ifs"
            return 1
          fi
          ;;
      esac
    done
    IFS="$_old_ifs"
    return 0
  fi
  # G05_X_O_WEAK=1: weaken every defined global (matches -E perl XLANG_WEAK polish).
  if ! pure_asm_objcopy_run "$oc" --weaken "$out"; then
    return 1
  fi
  case "$uname_s" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      # Poll has no exit status. A strong global text symbol means --weaken
      # did not finish. PLATFORM: WINDOWS.
      if nm -g "$out" 2>/dev/null | grep -E ' T ' >/dev/null 2>&1; then
        return 1
      fi
      ;;
  esac
  return 0
}

# ---------------------------------------------------------------------------
# xlang_strip_tree_prefer_asm_unless_allowed — Stage 12.0.5 tree PREFER ban.
# G.7 single authority: product must not inherit ambient tree-level
# XLANG_PREFER_ASM_O=1 (historic full-hybrid SEGV map; pipeline_abi hang when
# pure-asm leaked into mega ensure). Prefer families scope PREFER_ASM_O=1 only
# inside their pure_asm subshells (LABI/RT/G05 defaults).
#
# Policy:
#   · XLANG_ALLOW_TREE_PREFER_ASM=1 → keep ambient PREFER_ASM_O (opt-in maps /
#     ABI bisect; explicit operator consent).
#   · else if PREFER_ASM_O=1 → unset + one-line stderr note.
#   · else → no-op.
#
# Callers (product entry, after sourcing this file):
#   · ensure_host_cc_seed_o.sh
#   · g05_ensure_relink_prereqs.sh
# Prefer-family try_* also unset PREFER when family=0 unless ALLOW_TREE (belt).
# PLATFORM: SHARED — shell env hygiene; mac + Ubuntu product soft-g05.
# ---------------------------------------------------------------------------
xlang_strip_tree_prefer_asm_unless_allowed() {
  if [ "${XLANG_PREFER_ASM_O:-0}" != "1" ]; then
    return 0
  fi
  if [ "${XLANG_ALLOW_TREE_PREFER_ASM:-0}" = "1" ]; then
    return 0
  fi
  echo "xlang: tree XLANG_PREFER_ASM_O=1 stripped (ban default; prefer families scope pure-asm; set XLANG_ALLOW_TREE_PREFER_ASM=1 to keep)" >&2
  unset XLANG_PREFER_ASM_O
  return 0
}

# ---------------------------------------------------------------------------
# pure_asm_x_to_o — freestanding .x → .o via asm backend (zero host-cc COMPILE).
# Stage 12.0.5: G.7 single authority for pure asm module emit.
#
# Callers (Stage 12.0.5 product pure-asm defaults; authorized 2026-08-12):
#   · labi_prefer_try_x_to_o — XLANG_PREFER_ASM_O_LABI default 1 (labi slices).
#   · rt_prefer_try_x_to_o — XLANG_PREFER_ASM_O_RT default 1 (rt / async / R3 /
#     l2-asm / tcpu / ldpc / other-l2 / B1–B3 prefer families reusing harness).
#   · g05_try_x_to_o — XLANG_PREFER_ASM_O_G05 default 1 (residual g05 direct).
# Each scopes XLANG_PREFER_ASM_O=1 in a subshell only for this helper; tree
# PREFER_ASM_O stays unset by default (product entry strips ambient unless
# XLANG_ALLOW_TREE_PREFER_ASM=1). Fall through to -E+$CC on reject/fail.
# Ban: tree-level PREFER_ASM_O=1 as product default (see
# xlang_strip_tree_prefer_asm_unless_allowed).
# pipeline_abi mega pure-asm product skip (instant return 1): monofile pure-asm
# emit is green (mac ~45–60s / ~895KiB / ~1948 T) but product install is still
# incomplete — Cap residual faces (pipeline_type_region_*, grow_vec_*, arena_*,
# …) live only in seed rest under FROM_X; pure monofile leaves them out → pure-ld
# UNDEF. pure thin+rest under G05_X_O_WEAK also hits Darwin ld weak-multidef
# assert. Opaque freestanding surface is closed (XLANG_WEAK bodies in
# runtime_driver_abi.from_x.c; pure-asm may U those faces). Hang wall closed
# (typeck slim). Call-site ensure_pipeline_abi_prefer_one forces
# XLANG_PREFER_ASM_O_RT=0 so product thin never pays pure-asm wall then hybrid.
# Hang guard: pure_asm_emit_with_timeout (default 90s). Escape: PREFER_ASM_O_*=0.
#
# When XLANG_PREFER_ASM_O=1: run `$XLANG -backend asm -c` via a staged `*.o`
#   path (driver only emits relocatable objects when OUT ends with `.o`;
#   ensure mktemp thins are extension-less).
# When unset: return 1 immediately (callers that did not scope a family default).
#
# Skip (return 1) when:
#   · SRC is runtime_pipeline_abi.x (mega pure monofile incomplete for product
#     bag — Cap residual only in seed rest; see ban comment above)
#   · emit exceeds XLANG_PURE_ASM_TIMEOUT_SEC (default 90; hang residual safety)
#   · G05_X_O_SYM_RENAME set (still needs C identifier rewrite; no pure-asm polish)
#   · object has U xlang_panic or bare U __error (g05 pure-ld surface mismatch)
#   · CG002 / typeck / empty output
#   · XLANG_PREFER_ASM_O_ONLY set and SRC basename not in the allow-list
#   · G05_X_O_WEAK / G05_X_O_WEAK_FUNCS set but objcopy --weaken unavailable/fails
#     (fall through to historic -E+$CC weak polish)
# Note: U xlang_driver_*_opaque / stdout_ptr / thread_fn_ptr are NOT rejected —
# freestanding bag provides XLANG_WEAK bodies (runtime_driver_abi.from_x.c).
#
# Weak polish (Stage 12.0.5 residual close for ldpc pure-asm hybrid):
#   After successful pure-asm emit, apply pure_asm_apply_weak_polish so product
#   hybrid under G05_X_O_WEAK=1 no longer multidefs vs strong peers (e.g.
#   lsp_diag_{hover,definition,references}_at vs lsp_diag_x.o). nmedit cannot
#   mark pure-asm objects weak; llvm-objcopy/binutils --weaken is the authority.
#
# XLANG_PREFER_ASM_O_ONLY (optional, Stage 12.0.5 ABI bisect):
#   Comma-separated basenames or stems, e.g. "rt_util.x,rt_content" or "rt_util".
#   When set with PREFER_ASM_O=1, only matching sources take pure-asm; others
#   return 1 immediately so callers fall through to -E+$CC. Unset = all
#   PREFER_ASM_O sources try pure-asm (historic full-hybrid behavior).
#   Used to single-slice / binary-search L2 SIGSEGV under product hybrid.
#
# Usage: pure_asm_x_to_o OUT SRC.x
# Returns 0 on success (OUT non-empty), non-zero to fall through.
#
# PLATFORM: SHARED — asm backend object emit; no temp C; no host-cc on this path.
# ---------------------------------------------------------------------------

# pure_asm_emit_with_timeout XL STAGE SRC
# Run `$XL -backend asm -c -o STAGE SRC` with hang guard.
# XLANG_PURE_ASM_TIMEOUT_SEC default 90; 0 disables (unbounded; bisect only).
# Returns 0 if the emit process exited 0; else 1 (and best-effort rm STAGE).
# PLATFORM: SHARED — Stage12.0.5 hang residual (mega pure-asm 180s+ stall map);
# bash job control only (no GNU timeout required on Darwin).
# G.7: sole pure-asm emit launcher used by pure_asm_x_to_o.
pure_asm_emit_with_timeout() {
  local xl="$1" stage="$2" src="$3"
  local to="${XLANG_PURE_ASM_TIMEOUT_SEC:-90}"
  local pid="" killer="" rc=0
  # Unset keeps the historic argv and discards stderr. Parser's cold
  # rebuild sets both: the -L list the direct asm emit used, and a log
  # path. Other callers leave them empty. PLATFORM: SHARED.
  local _pure_err="${XLANG_PURE_ASM_ERR:-/dev/null}"

  if [ -z "$xl" ] || [ -z "$stage" ] || [ -z "$src" ]; then
    return 1
  fi
  # Non-numeric / empty → default 90 (avoid silent disable from bad env).
  case "$to" in
    ''|*[!0-9]*) to=90 ;;
  esac

  # Timeout 0: historic unbounded emit (diagnostic maps only).
  if [ "$to" = "0" ]; then
    if [ -n "${XLANG_PURE_ASM_LIBROOT:-}" ]; then
      # shellcheck disable=SC2086
      "$xl" -backend asm -c ${XLANG_PURE_ASM_LIBROOT} -o "$stage" "$src" 2>"$_pure_err"
    else
      "$xl" -backend asm -c -o "$stage" "$src" 2>"$_pure_err"
    fi
    return $?
  fi

  # Hang guard: kill emit if it exceeds `to` seconds.
  # Map 2026-08-12: mega pure-asm hung 180s+ with empty OUT/stderr; basename ban
  # covers runtime_pipeline_abi.x, timeout is residual safety for any other
  # unbounded pure-asm emit that could stall try-*-prefer before -E fallthrough.
  # LIBROOT is split by the shell. Paths have no spaces. An empty value
  # stays on the historic argv so bash 3.2 + set -u never expands an
  # empty array. PLATFORM: SHARED.
  if [ -n "${XLANG_PURE_ASM_LIBROOT:-}" ]; then
    # shellcheck disable=SC2086
    "$xl" -backend asm -c ${XLANG_PURE_ASM_LIBROOT} -o "$stage" "$src" 2>"$_pure_err" &
  else
    "$xl" -backend asm -c -o "$stage" "$src" 2>"$_pure_err" &
  fi
  pid=$!
  # knife256: redirect so a leftover killer cannot hold an outer
  # `(cmd)|tee` write-end open after the emit returns (L4 step5 hang).
  # PLATFORM: SHARED.
  (
    sleep "$to"
    kill -TERM "$pid" 2>/dev/null || true
    sleep 1
    kill -KILL "$pid" 2>/dev/null || true
  ) >/dev/null 2>&1 &
  killer=$!
  rc=0
  # PLATFORM: WINDOWS — MSYS `wait` can stay blocked after the compiler
  # has already written the stage object and exited. r53 left
  # pure_asm.QFdX3H.o on disk for about 40 minutes with no compiler
  # child, and parser_asm_thin_glue.o was never installed. Poll kill -0
  # instead of wait. A non-empty stage after the pid is gone is success;
  # the caller still rejects an empty stage. POSIX keeps wait so the
  # compiler exit status stays exact.
  _emit_os="$(uname -s 2>/dev/null || echo Unknown)"
  case "$_emit_os" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      _emit_waited=0
      rc=1
      while [ "$_emit_waited" -le "$to" ]; do
        if ! kill -0 "$pid" 2>/dev/null; then
          if [ -s "$stage" ]; then
            rc=0
          else
            rc=1
          fi
          break
        fi
        sleep 1
        _emit_waited=$((_emit_waited + 1))
      done
      if kill -0 "$pid" 2>/dev/null; then
        kill -TERM "$pid" 2>/dev/null || true
        sleep 1
        kill -KILL "$pid" 2>/dev/null || true
        rc=124
      fi
      kill -TERM "$killer" 2>/dev/null || true
      _kill_wait=0
      while [ "$_kill_wait" -lt 3 ] && kill -0 "$killer" 2>/dev/null; do
        sleep 1
        _kill_wait=$((_kill_wait + 1))
      done
      ;;
    *)
      wait "$pid" 2>/dev/null || rc=$?
      kill -TERM "$killer" 2>/dev/null || true
      wait "$killer" 2>/dev/null || true
      ;;
  esac
  # Non-zero (incl. 128+SIGTERM/SIGKILL from hang guard) → reject stage.
  if [ "$rc" -ne 0 ]; then
    rm -f "$stage" 2>/dev/null || true
    return 1
  fi
  return 0
}

pure_asm_x_to_o() {
  local out="$1"
  local src="$2"
  local xl=""
  local _pure_asm_stage=""
  local _pure_u=""
  local _bn="" _stem="" _only="" _tok="" _match=0 _old_ifs=""
  if [ -z "$out" ] || [ -z "$src" ]; then
    return 1
  fi
  # Gate: ambient XLANG_PREFER_ASM_O=1 only. Prefer families scope this via
  # subshell when PREFER_ASM_O_{LABI,RT,G05} defaults on (product pure-asm
  # default; authorized 2026-08-12). Tree PREFER_ASM_O is stripped at product
  # entry unless XLANG_ALLOW_TREE_PREFER_ASM=1 (diagnostic maps / ABI bisect).
  if [ "${XLANG_PREFER_ASM_O:-0}" != "1" ]; then
    return 1
  fi
  # SYM_RENAME still needs C identifier rewrite; pure-asm cannot rename.
  if [ -n "${G05_X_O_SYM_RENAME:-}" ]; then
    return 1
  fi
  if [ ! -f "$src" ]; then
    return 1
  fi
  # PLATFORM: SHARED — pipeline_abi mega product pure-asm skip (Cap residual gap).
  # Opaque U surface closed (WEAK on driver_abi bag); ban is monofile completeness,
  # not hang. Instant skip so ensure never pays pure-asm wall then hybrid.
  # F1-2026-08-18: XLANG_PABI_ALLOW_PURE_ASM=1 opts in pure-asm THIN only (never
  # monofile-as-.o): dev-box mega -E OOMs (~22GB jetsam on 64GB); thin+rest merge
  # stays hybrid-complete (rest owns Cap residual; first-wins keeps .x authority).
  _bn="$(basename "$src")"
  if [ "$_bn" = "runtime_pipeline_abi.x" ] && [ "${XLANG_PABI_ALLOW_PURE_ASM:-0}" != "1" ]; then
    return 1
  fi
  # PLATFORM: SHARED — P12g lift (2026-09-14, wave660 root fix): the former
  # pure-asm ban for pthin_skip_tl.x is removed. Root cause of the rc=139
  # trait-probe crashes was NOT big-function call-arg marshaling but the
  # commutative-binop rbx-park bug: a complex left operand staged its literal
  # into rbx over the parked simple right operand (`(cn*4) + (nargs as usize)`
  # emitted cn*4+4, shifting g_call_typearg_lens rows → T001; earlier symptom
  # was the frame-corruption crash). Fixed in glue_try_binop_commutative
  # _rax_rbx_elf_c (.x + seed twins): simple-operand-first branches now gated
  # on glue_expr_emit_may_clobber_rbx_elf_c of the opposite side. Verified:
  # bound_method quartet + trait/array_lit probes 27/27 lane-identical, L2
  # matrix 5/5 on Darwin; Ubuntu must re-verify (git pull --ff-only).
  # Bisect opt-out if a new pure-asm regression appears: re-add a
  # XLANG_P12G_DENY_PURE_ASM gate here.
  # PLATFORM: SHARED — fmt_check_cmd_thin pure-asm is product-default when the
  # emitting compiler has modlet lea→rax (tip). Pin egg / pre-lea compilers
  # still emit the (&n)>=n cmp bug → silent `xlang fmt` exit 1 (stderr newline
  # only). Auto host-C fallback until nm sees pipeline_asm_modlet_lea_rax_*.
  # Opt-out bisect: XLANG_FMT_DENY_PURE_ASM=1. Do not revive empty-needle patches.
  if [ "$_bn" = "fmt_check_cmd_thin.x" ]; then
    if [ "${XLANG_FMT_DENY_PURE_ASM:-0}" = "1" ]; then
      return 1
    fi
    _fmt_xl=""
    if [ -n "${XLANG:-}" ] && [ -x "$XLANG" ]; then
      _fmt_xl="$XLANG"
    elif [ -x ./xlang ]; then
      _fmt_xl=./xlang
    elif [ -x ./xlang_asm ]; then
      _fmt_xl=./xlang_asm
    elif [ -x ./xlang-c ]; then
      _fmt_xl=./xlang-c
    elif [ -x ./bootstrap_xlangc ]; then
      _fmt_xl=./bootstrap_xlangc
    fi
    if [ -z "$_fmt_xl" ] \
      || ! nm "$_fmt_xl" 2>/dev/null | grep -q 'pipeline_asm_modlet_lea_rax_'; then
      return 1
    fi
  fi
  # Optional single-slice / allow-list gate for hybrid ABI bisect.
  # PLATFORM: SHARED diagnostic harness — does not change default-all behavior.
  if [ -n "${XLANG_PREFER_ASM_O_ONLY:-}" ]; then
    _bn="$(basename "$src")"
    _stem="${_bn%.x}"
    _match=0
    _old_ifs="$IFS"
    IFS=','
    for _tok in $XLANG_PREFER_ASM_O_ONLY; do
      _tok="$(printf '%s' "$_tok" | tr -d '[:space:]')"
      [ -z "$_tok" ] && continue
      if [ "$_tok" = "$_bn" ] || [ "$_tok" = "$_stem" ] \
        || [ "$_tok" = "${_stem}.x" ]; then
        _match=1
        break
      fi
    done
    IFS="$_old_ifs"
    if [ "$_match" != "1" ]; then
      return 1
    fi
  fi
  # Prefer product xlang (g05 / soft-relink tip), then explicit XLANG, then
  # experimental xlang_asm / seed eggs. Preferring xlang_asm over product
  # silently re-emitted stale pure-asm (no Stage12.0.5 sxtw) under hybrid
  # bisect — PLATFORM: SHARED harness.
  # s298: Darwin pin-egg first (class s297 / note743t / Darwin
  # _g05_pure_overlay). A hanging product -c must not pin official ensure.
  # Do not treat ./bootstrap_xlangc as the pin-egg when it is the hanging
  # product twin. Honor XLANG when it already is the archived pin-egg.
  # PLATFORM: MACOS.
  _pa_os="$(uname -s 2>/dev/null | tr "[:upper:]" "[:lower:]")"
  _pa_arch="$(uname -m 2>/dev/null)"
  case "$_pa_os" in darwin) _pa_os=darwin ;; *) _pa_os="" ;; esac
  case "$_pa_arch" in x86_64|amd64) _pa_arch=x86_64 ;; arm64|aarch64) _pa_arch=arm64 ;; *) _pa_arch="" ;; esac
  _pa_egg=""
  if [ "$_pa_os" = "darwin" ] && [ -n "$_pa_arch" ]; then
    _pa_egg="seeds/bootstrap_xlangc.${_pa_os}.${_pa_arch}"
  fi
  if [ -n "$_pa_egg" ] && [ -x "$_pa_egg" ]; then
    xl="$_pa_egg"
    if [ -n "${XLANG:-}" ] && [ -x "$XLANG" ]; then
      case "$XLANG" in
        "$_pa_egg"|*/bootstrap_xlangc.darwin.*) xl="$XLANG" ;;
      esac
    fi
  elif [ -n "${XLANG:-}" ] && [ -x "$XLANG" ]; then
    xl="$XLANG"
  elif [ -x ./xlang ]; then
    xl=./xlang
  elif [ -x ./xlang_asm ]; then
    xl=./xlang_asm
  elif [ -x ./xlang-c ]; then
    xl=./xlang-c
  elif [ -x ./bootstrap_xlangc ]; then
    xl=./bootstrap_xlangc
  else
    return 1
  fi
  mkdir -p "$(dirname "$out")" 2>/dev/null || true
  # PLATFORM: SHARED — freestanding asm .o; stderr discarded (caller has seed fallback).
  # Critical: product `xlang -backend asm -c -o PATH` only emits a relocatable
  # object when PATH ends with `.o`. Otherwise the driver treats PATH as a final
  # link target (needs main) → BLD001 ld fail. ensure thin temps from mktemp are
  # extension-less (`rtpref_*_thin.XXXXXX`), so always stage via a `*.o` temp
  # then mv into the caller path (G.7 single authority; callers stay unchanged).
  # BSD/macOS mktemp needs X-run at end of template — create bare temp, append .o.
  # Hang guard: pure_asm_emit_with_timeout (default 90s) — residual safety net
  # for unbounded pure-asm after basename ban (COMPILE residual Stage12.0.5).
  _pure_asm_stage=$(mktemp "${TMPDIR:-/tmp}/pure_asm.XXXXXX") || return 1
  rm -f "$_pure_asm_stage"
  _pure_asm_stage="${_pure_asm_stage}.o"
  if pure_asm_emit_with_timeout "$xl" "$_pure_asm_stage" "$src" \
    && [ -s "$_pure_asm_stage" ]; then
    # Product g05 pure-ld surface guard (Stage 12.0.5 residual):
    # · asm bounds checks emit U xlang_panic_ — not in g05 freestanding bag
    #   (runtime_panic.o is user-domain cold twin; g05 has no T xlang_panic_).
    # · bare U __error was Darwin mangling miss (fixed Stage 12.0.5: always
    #   prepend '_' so C __error → ___error). Keep reject as safety net if any
    #   residual path still emits unmangled __error.
    # · U xlang_driver_*_opaque / stdout_ptr / thread_fn_ptr: NO longer rejected.
    #   Stage12.0.5: XLANG_WEAK bodies in seeds/runtime_driver_abi.from_x.c resolve
    #   at pure-ld (same pattern as fmt xlang_fmt_* WEAK). Prologue static inline
    #   remains for -E inlining only (local `t`, no multidef vs weak globals).
    # PLATFORM: SHARED reject list · G.7 freestanding surface (panic / bare __error only).
    # w1546: ELF nm -u lists xlang_panic_ next to a definition in the same
    # object, because an x86 bounds call is an external reloc. That
    # definition is the body (build_lexer_x weakens it afterwards). Reject
    # only a missing body. Bare __error stays a hard reject.
    # PLATFORM: SHARED — ELF shows the extra U; Mach-O usually does not.
    _pure_u="$(nm -u "$_pure_asm_stage" 2>/dev/null || true)"
    if nm "$_pure_asm_stage" 2>/dev/null | grep -E ' [TtWw] _?xlang_panic_$' >/dev/null 2>&1; then
      _pure_u="$(printf '%s\n' "$_pure_u" | grep -v 'xlang_panic_' || true)"
    fi
    # Parser, codegen, and typeck installed objects reference
    # xlang_panic_ and do not define it. The weak body stays in
    # lexer_x.o. Rejecting that undefined would throw away a full emit
    # and fall through to host cc. Opt in only from those rebuilds.
    # A newer compiler may emit the same TU with no panic reloc; the
    # flag still has to be set, or the older shape is rejected.
    # Bare __error is still rejected.
    # PLATFORM: SHARED flag; the parser, codegen, and typeck callers
    # are LINUX.
    if [ "${XLANG_PURE_ASM_ALLOW_U_PANIC:-0}" = "1" ]; then
      _pure_u="$(printf '%s\n' "$_pure_u" | grep -v 'xlang_panic_' || true)"
    fi
    if printf '%s\n' "$_pure_u" | grep -E 'xlang_panic|^__error$' >/dev/null 2>&1; then
      rm -f "$_pure_asm_stage"
      return 1
    fi
    # Weak polish before install: G05_X_O_WEAK / G05_X_O_WEAK_FUNCS (G.7).
    # Fail polish → drop stage and fall through to -E+$CC (same as missing objcopy).
    if [ "${G05_X_O_WEAK:-0}" = "1" ] || [ -n "${G05_X_O_WEAK_FUNCS:-}" ]; then
      if ! pure_asm_apply_weak_polish "$_pure_asm_stage"; then
        rm -f "$_pure_asm_stage"
        return 1
      fi
    fi
    if mv -f "$_pure_asm_stage" "$out" 2>/dev/null; then
      return 0
    fi
    # mv failed (cross-device rare): try cp then rm
    if cp -f "$_pure_asm_stage" "$out" 2>/dev/null && [ -s "$out" ]; then
      rm -f "$_pure_asm_stage"
      return 0
    fi
  fi
  rm -f "$_pure_asm_stage" 2>/dev/null || true
  return 1
}

# ---------------------------------------------------------------------------
# pure_asm_x_to_o_or_pin_egg OUT SRC
# note743m: tip-cold g05 may leave tip/bootstrap as the same CG002 body
# (code_len=0). Try product xl first (pure_asm_x_to_o), then retry with
# XLANG=seeds/bootstrap_xlangc.<os>.<arch> (same pin-egg authority as
# note743k lexer / note743l rcp). PLATFORM: SHARED.
# ---------------------------------------------------------------------------
pure_asm_x_to_o_or_pin_egg() {
  local out="$1"
  local src="$2"
  local _egg_os _egg_arch _egg _aside
  if pure_asm_x_to_o "$out" "$src"; then
    return 0
  fi
  _egg_os="$(uname -s 2>/dev/null | tr "[:upper:]" "[:lower:]")"
  _egg_arch="$(uname -m 2>/dev/null)"
  case "$_egg_os" in
    darwin) _egg_os=darwin ;;
    linux) _egg_os=linux ;;
    # tip_l4 Win: tip CG002 hollow; try tip_aside/xlang_bi then windows egg.
    # Measured: xlang_bi emits Cap-good rt_run_exec (T driver_run_test).
    # PLATFORM: WINDOWS|MSYS|MINGW|CYGWIN.
    mingw*|msys*|cygwin*|windows_nt|windows) _egg_os=windows ;;
    *) return 1 ;;
  esac
  case "$_egg_arch" in x86_64|amd64) _egg_arch=x86_64 ;; arm64|aarch64) _egg_arch=arm64 ;; *) return 1 ;; esac
  if [ "$_egg_os" = "windows" ]; then
    for _aside in \
        ${XLANG_L4_TIP_ASIDE:+"${XLANG_L4_TIP_ASIDE}/xlang.exe"} \
        ${XLANG_L4_TIP_ASIDE:+"${XLANG_L4_TIP_ASIDE}/xlang"} \
        ./xlang_bi.exe ./xlang_bi \
        ./xlang.pre_l4_aside.exe ./xlang.pre_l4_aside; do
      if [ -n "$_aside" ] && [ -x "$_aside" ]; then
        rm -f "$out"
        if "$_aside" -backend asm -c "$src" -o "$out" >/dev/null 2>&1 \
          && [ -s "$out" ]; then
          echo "pure_asm_x_to_o_or_pin_egg: via $_aside (Win tip_aside/bi)" >&2
          return 0
        fi
        rm -f "$out"
      fi
    done
  fi
  _egg="seeds/bootstrap_xlangc.${_egg_os}.${_egg_arch}"
  if [ ! -x "$_egg" ]; then
    return 1
  fi
  echo "pure_asm_x_to_o_or_pin_egg: tip/product failed; retry XLANG=$_egg (note743m)" >&2
  XLANG="$_egg" pure_asm_x_to_o "$out" "$src"
}

# ---------------------------------------------------------------------------
# pure_ld_hosted_crt1 — stdout: path to system crt1.o for hosted (with libc)
# pure-ld links. Complements the freestanding crt0 path (pure_ld_default_entry
# + nostdlib). Used by relink_xlang_asm_experimental_bootstrap.sh to replace
# `$CC -o ...` (which auto-includes crt1.o) with pure `ld` (Stage 12.2.3).
#
# Returns 0 and prints crt1.o path on success; returns 1 if not found.
#
# PLATFORM: MACOS — $SDK/usr/lib/crt1.o (via xcrun or fallback SDK paths).
# PLATFORM: LINUX — /usr/lib/<triple>/crt1.o or /usr/lib/crt1.o (glibc).
# PLATFORM: WINDOWS — not eligible (caller uses CC residual).
# ---------------------------------------------------------------------------
pure_ld_hosted_crt1() {
  local os arch sdk
  os="$(uname -s 2>/dev/null || echo Unknown)"
  arch="$(uname -m 2>/dev/null || echo unknown)"
  case "$os" in
    Darwin)
      sdk=""
      if command -v xcrun >/dev/null 2>&1; then
        sdk="$(xcrun --show-sdk-path 2>/dev/null || true)"
      fi
      if [ -z "$sdk" ] || [ ! -d "$sdk" ]; then
        for c in \
          /Applications/Xcode.app/Contents/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk \
          /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk; do
          if [ -d "$c" ]; then sdk="$c"; break; fi
        done
      fi
      if [ -n "$sdk" ] && [ -f "$sdk/usr/lib/crt1.o" ]; then
        printf '%s\n' "$sdk/usr/lib/crt1.o"
        return 0
      fi
      echo "pure_ld_shared: crt1.o not found under SDK=$sdk" >&2
      return 1
      ;;
    Linux)
      local triple=""
      case "$arch" in
        x86_64|amd64) triple="x86_64-linux-gnu" ;;
        aarch64) triple="aarch64-linux-gnu" ;;
      esac
      for c in \
        "/usr/lib/${triple}/crt1.o" \
        "/usr/lib/crt1.o" \
        "/usr/lib64/crt1.o"; do
        if [ -f "$c" ]; then
          printf '%s\n' "$c"
          return 0
        fi
      done
      echo "pure_ld_shared: crt1.o not found (triple=$triple)" >&2
      return 1
      ;;
    *)
      echo "pure_ld_shared: crt1.o not available on $os" >&2
      return 1
      ;;
  esac
}
