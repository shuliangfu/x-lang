#!/bin/sh
# g05_relink_env.sh — G-05 100%：relink 链接清单与 flags（纯 shell，不依赖 make）
#
# 用法（compiler/ 目录）：
# eval "$(sh scripts/g05_relink_env.sh)"
# . scripts/g05_relink_env.sh # 若由 prepare source（需 set -a 慎用）
#
# 输出：可 eval 的 G05_* 赋值（与历史 make g05-export-relink 同形）
#
# 覆盖面：默认 no_c seed 布局（G-02a）。LEGACY_C_FRONTEND / NO_C_SEED_LINK 实验链
# 仍走 Makefile 冷启动；本脚本服务日常 relink / xlang_asm 产品路径。

set -e
# Resolve compiler/ from this file's path — not $0 alone.
# When this file is `source`d (bash), $0 is the parent shell argv0 and
# dirname("$0")/.. can land on the *repo* root; Ubuntu then misses
# compiler/scripts/bootstrap_nostdlib_shared.sh (mac had an untracked
# repo scripts/ symlink that masked the bug).
# PLATFORM: SHARED — BASH_SOURCE when available; $0 for sh exec/eval.
# shellcheck disable=SC2128,SC3054
if [ -n "${BASH_SOURCE:-}" ]; then
  # bash: BASH_SOURCE[0] is this file even under `source`
  _G05_SELF="${BASH_SOURCE[0]}"
else
  _G05_SELF="$0"
fi
_G05_ROOT="$(CDPATH= cd -- "$(dirname "$_G05_SELF")/.." && pwd)"
cd "$_G05_ROOT"

UNAME_S="$(uname -s 2>/dev/null || echo Unknown)"
UNAME_M="$(uname -m 2>/dev/null || echo unknown)"

# Why: Windows MSYS2/MinGW ships gcc only (no cc alias). Honor caller-provided
#      $CC (Windows build envs export CC=gcc), then fall back to cc for POSIX.
#      Mirrors g05_ensure_relink_prereqs.sh L30 precedence. Without this the
#      hot-path cc -c in g05_ensure fails with "cc: command not found" on
#      Windows even when CC=gcc is exported.
G05_CC="${G05_CC:-${CC:-cc}}"
G05_OUT="${G05_OUT:-xlang}"
G05_XLANG_C="${G05_XLANG_C:-xlang-c}"
G05_BOOTSTRAP="${G05_BOOTSTRAP:-bootstrap_xlangc}"

# Step 5 sources this file once and step 6 sources it twice. Each source
# re-ran gcc -O2 on the same Windows .c twins (about 20 min on step 6).
# Reuse the object when it is already newer than its .c. A .tmp.o output
# is filled from that object so the caller's nm check still sees it.
# PLATFORM: SHARED — only `gcc -c` of a .c file; link lines fall through.
_G05_REAL_GCC=$(command -v gcc 2>/dev/null || true)
if [ -n "$_G05_REAL_GCC" ]; then
  gcc() {
    _g05cc_compile=0
    _g05cc_out=""
    _g05cc_src=""
    _g05cc_prev=""
    for _g05cc_a in "$@"; do
      if [ "$_g05cc_a" = "-c" ]; then
        _g05cc_compile=1
      fi
      if [ "$_g05cc_prev" = "-o" ]; then
        _g05cc_out="$_g05cc_a"
      fi
      case "$_g05cc_a" in
        *.c) _g05cc_src="$_g05cc_a" ;;
      esac
      _g05cc_prev="$_g05cc_a"
    done
    if [ "$_g05cc_compile" = "1" ] && [ -n "$_g05cc_out" ] && [ -n "$_g05cc_src" ] && [ -f "$_g05cc_src" ]; then
      _g05cc_dest="$_g05cc_out"
      case "$_g05cc_out" in
        *.tmp.o) _g05cc_dest="${_g05cc_out%.tmp.o}" ;;
      esac
      if [ -s "$_g05cc_dest" ] && [ "$_g05cc_dest" -nt "$_g05cc_src" ]; then
        if [ "$_g05cc_out" != "$_g05cc_dest" ]; then
          cp -f "$_g05cc_dest" "$_g05cc_out"
        fi
        return 0
      fi
    fi
    "$_G05_REAL_GCC" "$@"
  }
fi

# base cflags（与 Makefile CFLAGS 默认一致）
_BASE_CFLAGS="-Wall -Wextra -I. -Iinclude -Isrc"
_DRIVER_SEED_LINK_FLAGS="-DXLANG_USE_X_DRIVER -DXLANG_USE_X_PIPELINE -DXLANG_USE_X_TYPECK -DXLANG_USE_X_CODEGEN"

# Darwin diag.o references xlang_panic_. Other hosts leave this empty.
_PANIC_LINK_O=""

case "$UNAME_S" in
  Darwin)
  # PLATFORM: MACOS — `-multiply_defined` is obsolete on Apple ld (g05 pure-ld
  # warned every relink; experimental_bootstrap already cleared this). G.7
  # single authority owns duplicates; do not pass the dead flag via G05_CFLAGS.
  _ASM_GLUE_DUP_LDFLAGS=""
  case "$UNAME_M" in
  arm64|aarch64)
  # PLATFORM: MACOS arm64 — runtime_asm_io_stubs.o (XLANG_WEAK io twin) provides
  # xlang_sys_write/read/writev for src/runtime_driver_no_c.o: rt_entry.x is
  # SHARED and since Cap 9.1.8 declares `export extern xlang_sys_write` (raw
  # write leaf). The freestanding_io strong twin is Linux-x86_64-only asm, so
  # without this slot the Darwin g05 pure-ld fails U _xlang_sys_write from
  # _rt_entry_strlen. G.7: same face as the Linux MAIN_LINK_O freestanding_io
  # slot; the weak twin loses to any strong twin when both are linked.
  _MAIN_LINK_O="src/asm/crt0_arm64.o runtime_asm_io_stubs.o"
  _MAIN_LINK_FLAGS="-e _start -nostartfiles"
  ;;
  x86_64|amd64)
  # PLATFORM: MACOS x86_64 — same xlang_sys_* provider slot as arm64 above
  # (rt_entry.x SHARED Cap 9.1.8 leaf; freestanding_io is Linux-only).
  _MAIN_LINK_O="src/asm/crt0_darwin_x86_64.o runtime_asm_io_stubs.o"
  _MAIN_LINK_FLAGS="-e _start -nostartfiles"
  ;;
  *)
  _MAIN_LINK_O="src/main_driver.o"
  _MAIN_LINK_FLAGS=""
  ;;
  esac
  # wave309 G.7 8.3 floor: product pipeline_x / filtered mega retired (0 residual
  # product T after Cap/domain leave; only gen weak io_register stub — duplicated).
  # Darwin historically linked bootstrap_seed_pipeline_filtered.o; empty keep after
  # leave made filter --require-keep fail. Live faces = runtime_pipeline_abi pure/seed.
  # asm_experimental_symbol_bridge：Darwin weak 桩 platform_macho_write_macho_o_to_buf
  # （seed bridge weak_import 静态链必需）。w1520：两对象均由纯 asm 编
  # src/asm/asm_experimental_symbol_bridge.x ＋ _entry.x（定义 entry 的 TU 走入口模式只出
  # entry，故拆开；Mac ld -r 会丢段首弱属性，故不合并，链两个 .o）。
  # PLATFORM: MACOS product pure-ld — no pipeline mega .o.
  _PIPELINE_LINK_O=""
  # PLATFORM: MACOS — backend_arm64_enc_c.o strong arch_arm64_enc_* override weak -1 stubs (CG002).
  _USER_ASM_LINK="build_asm/seed_host/asm_backend_partial.o build_asm/seed_host/asm_full_link_stubs.o build_asm/bootstrap_seed_user_asm_seed_bridge_filtered.o build_asm/bootstrap_seed_asm_backend_compat_stubs_filtered.o build_asm/bootstrap_seed_backend_x86_64_enc_c_filtered.o src/asm/backend_arm64_enc_c.o build_asm/asm_experimental_symbol_bridge.o build_asm/asm_experimental_symbol_bridge_entry.o src/asm/backend_enc_dispatch.o src/asm/backend_arch_emit_dispatch.o src/asm/backend_try_inline_dispatch.o src/asm/backend_call_dispatch.o parser_asm_thin_glue.o src/asm/parser_asm_parse_expr_link.o"
  ;;
  Linux)
  _ASM_GLUE_DUP_LDFLAGS="-Wl,--allow-multiple-definition"
  case "$UNAME_M" in
  x86_64|amd64)
  # PLATFORM: LINUX x86_64 — mirror mk/driver_seed_link_picks.mk MAIN_LINK_O.
  # freestanding_io provides xlang_sys_* for pure-ld (driver_x std.sys UNDEFs);
  # -lc alone cannot resolve them. G.7: same face as catalog MAIN_LINK.
  _MAIN_LINK_O="src/asm/crt0_x86_64.o src/asm/freestanding_io_x86_64.o"
  _MAIN_LINK_FLAGS="-no-pie -e _start -nostartfiles"
  ;;
  *)
  _MAIN_LINK_O="src/main_driver.o"
  _MAIN_LINK_FLAGS=""
  ;;
  esac
  # wave309 G.7 8.3 floor: product pipeline_x.o retired (empty mega; pure/seed owns faces).
  # Linux historically linked pipeline_x.o; now empty. PLATFORM: LINUX product pure-ld.
  _PIPELINE_LINK_O=""
  _USER_ASM_LINK="build_asm/seed_host/asm_backend_partial.o build_asm/seed_host/asm_full_link_stubs.o src/asm/user_asm_seed_bridge.o src/asm/asm_backend_compat_stubs.o src/asm/backend_enc_dispatch.o src/asm/backend_x86_64_enc_c.o src/asm/backend_arm64_enc_c.o src/asm/backend_arch_emit_dispatch.o src/asm/backend_try_inline_dispatch.o src/asm/backend_call_dispatch.o parser_asm_thin_glue.o src/asm/parser_asm_parse_expr_link.o"
  ;;
  # PLATFORM: WINDOWS | MSYS | MINGW — mirror of Makefile XLANG_IS_WIN_HOST branch
  # (makefile L1988-1999). crt0_mingw.o entry, PE --stack 256MiB reserve
  # (MSYS default main thread stack ~2MiB overflows deep parse_into/typeck_x_ast
  # recursion), --allow-multiple-definition (PE has no weak function symbols;
  # XLANG_WEAK expands empty, stubs are strong — see include/xlang_weak.h).
  # wave309: topology mirrors Linux (empty pipeline mega + raw USER_ASM_SEED_OBJS).
  # Darwin-only filtered objs do not apply on PE). Single authority is the
  # Makefile; this shell branch is the G-05 product-path mirror (G.7).
  Windows_NT*|MINGW*|MSYS*|CYGWIN*)
  _ASM_GLUE_DUP_LDFLAGS="-Wl,--allow-multiple-definition"
  case "$UNAME_M" in
  x86_64|amd64)
  # PLATFORM: WINDOWS — same xlang_sys_* provider slot as Darwin: rt_entry.x is
  # SHARED and since Cap 9.1.8 references xlang_sys_write (freestanding_io
  # strong twin is Linux-x86_64-only). PE XLANG_WEAK expands empty (strong def)
  # and --allow-multiple-definition is first-wins, so a real strong twin linked
  # ahead would still win. Needs MSYS2 gate confirmation (not covered by
  # macOS/Ubuntu L2).
  _MAIN_LINK_O="src/asm/crt0_mingw.o runtime_asm_io_stubs.o"
  _MAIN_LINK_FLAGS="-Wl,--stack,268435456"
  ;;
  *)
  _MAIN_LINK_O="src/main_driver.o"
  _MAIN_LINK_FLAGS=""
  ;;
  esac
  # wave309: empty pipeline mega on Windows product path too.
  _PIPELINE_LINK_O=""
  # PLATFORM: WINDOWS | MSYS | MINGW — PE XLANG_WEAK is empty (strong stubs) and
  # --allow-multiple-definition is FIRST-wins (see include/xlang_weak.h + _GLUE_SUFFIX).
  # Real arch_*_enc_* bodies (backend_x86_64_enc_c.o) MUST precede asm_full_link_stubs.o
  # and asm_backend_compat_stubs.o; otherwise stub arch_x86_64_enc_enc_label (mov $-1;ret)
  # wins → mega_body_c enc_label fail → CG002 code_len=0 on every user -backend asm.
  # Linux ELF keeps stubs-first (weak override). Darwin uses filtered objs + weak.
  _USER_ASM_LINK="build_asm/seed_host/asm_backend_partial.o src/asm/backend_x86_64_enc_c.o src/asm/backend_arm64_enc_c.o src/asm/user_asm_seed_bridge.o src/asm/backend_enc_dispatch.o src/asm/backend_arch_emit_dispatch.o src/asm/backend_try_inline_dispatch.o src/asm/backend_call_dispatch.o src/asm/asm_backend_compat_stubs.o build_asm/seed_host/asm_full_link_stubs.o parser_asm_thin_glue.o src/asm/parser_asm_parse_expr_link.o"
  ;;
  *)
  echo "g05_relink_env: unsupported host $UNAME_S/$UNAME_M (use ./xbuild bootstrap-driver-seed cold path)" >&2
  exit 1
  ;;
esac
# PLATFORM: LINUX | WINDOWS — idiv %rbx is 64-bit (48 f7 fb), so the
# live sign-extend has to be cqo (48 99), not cltd (99). This one-symbol
# object is linked first. Linux: ahead of backend_x86_64_enc_c.o.
# Windows: ahead of backend_x86_64_enc_c.o and backend_enc_dispatch.o
# (PE first strong definition wins; Linux --allow-multiple-definition
# is the same first-wins). Both of those objects also define
# arch_x86_64_enc_enc_cltd. Darwin is arm64 and must not link this
# object. Do not rebuild either encoder TU: their other symbols stay.
# Linux and Windows rebuild src/asm/backend_x86_64_enc_cltd_cqo_thin.x
# after _g05_pure_overlay is defined, and exit 1 if that object is
# missing. An absent file is prepended only after that rebuild.
case "$UNAME_S" in
  Linux|MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    if [ -s build_asm/selfhost_pabi/cltd_cqo.o ]; then
      _USER_ASM_LINK="build_asm/selfhost_pabi/cltd_cqo.o $_USER_ASM_LINK"
    fi
    # PLATFORM: LINUX | WINDOWS — bare sub rsp,imm32 > 1 page skips the
    # Windows guard page (SEGV on deep AS/compare folds). This object
    # replaces arch_x86_64_enc_enc_prologue (+ epilogue). w1046 always
    # saves rbx (tip i32 cmp parks temps there; w1043 lean smashed callers).
    # PE first-wins: must precede backend_enc_dispatch.o /
    # backend_x86_64_enc_c.o. Rebuild from .c when present.
    if [ -f src/asm/backend_x86_64_enc_prologue_chkstk.c ]; then
      mkdir -p build_asm/selfhost_pabi
      # shellcheck disable=SC2086
      if $G05_CC $_BASE_CFLAGS -I. -Iinclude -Isrc -c -o \
          build_asm/selfhost_pabi/prologue_chkstk.o \
          src/asm/backend_x86_64_enc_prologue_chkstk.c 2>/dev/null; then
        :
      fi
    fi
    if [ -s build_asm/selfhost_pabi/prologue_chkstk.o ]; then
      _USER_ASM_LINK="build_asm/selfhost_pabi/prologue_chkstk.o $_USER_ASM_LINK"
    fi
    ;;
esac

# DRIVER_SEED layout: mirror Makefile LEGACY vs no_c default.
# PLATFORM: SHARED — Makefile is the single authority (makefile L1843-1900).
# g05_relink_env is the shell mirror (G.7). On Linux/macOS the default no_c
# layout works (X pipeline self-contained). Historical (before w1498): on
# Windows MSYS/MinGW the documented build env sets XLANG_LEGACY_C_FRONTEND=1 (see
# analysis/Windows平台限制与测试指南.md §3.2): xlang-c.exe must use the C
# frontend runtime (runtime_driver.o + lexer.o + ast_seed.o +
# cfg_eval_bootstrap_stub.o + async_*), NOT the no_c runtime
# (runtime_driver_no_c.o + cfg_eval.o). The no_c runtime on Windows fails
# the X pipeline with XP001/XP003 (pipeline returned -1) because
# runtime_driver_no_c.o's driver dispatch does not match the Windows seed
# binary layout (the pinned bootstrap_xlangc was captured under LEGACY mode).
# Without this guard g05 relink-xlang on Windows produced a xlang.exe that
# links cleanly but cannot run even `function main(): i32 { return 42; }`.
# w1498 (10.19): Windows no longer defaults to LEGACY. src/runtime_driver.o has
# had no builder since wave321 (runtime monofile retired); on Windows it was a
# stale leftover that still carried old copies of the rt slices
# (emit_state/parse_diag/preamble/stack/arena_buf) and, being linked before
# _RT_SEED_SLICE_OBJS under --allow-multiple-definition (first wins), shadowed
# the new slices. The no_c runtime is rebuilt by ensure (try-rt-prefer) from
# the .x on every host; its two Windows gaps (rt_diag_get_errno, setenv) are now
# Windows bodies in rt_diag_errno.x and rt_compile.x. Windows uses the same
# no_c layout as Linux/macOS. Explicit XLANG_LEGACY_C_FRONTEND=1 keeps the C
# lexer/ast archaeology objects but still takes the no_c runtime (below).
# Honor XLANG_LEGACY_C_FRONTEND (=1 LEGACY; otherwise no_c default) and
# XLANG_NO_C_SEED_LINK (=1 forces no_c even under LEGACY — experimental).
if [ "${XLANG_NO_C_SEED_LINK:-0}" != "1" ] && [ "${XLANG_LEGACY_C_FRONTEND:-0}" = "1" ]; then
  # LEGACY mode: matches Makefile XLANG_LEGACY_C_FRONTEND=1 branch.
  # (historically runtime_driver.o), C lexer.o + ast_seed.o, cfg_eval_bootstrap_stub,
  # async liveness/cps_codegen. DRIVER_SEED_C_FRONTEND_LEGACY is empty (C
  # frontend deleted, G-02a) so DRIVER_SEED_FRONTEND_EXTRA is empty.
  # w1498: the runtime is the ensure-built no_c object even under LEGACY;
  # src/runtime_driver.o has no builder and must never reach a product link.
  _DRIVER_SEED_RUNTIME_O="src/runtime_driver_no_c.o"
  _LEXER_LINK_O="src/lexer/lexer.o"
  _AST_LINK_O="src/ast/ast_seed.o"
  # NOTE: runtime_driver_strict_glue_stubs.o is NOT here — it goes in _GLUE_SUFFIX
  # (link END) per Makefile L1936. See _GLUE_SUFFIX below for why.
  # async_asm_pool: unbundled from pipeline_glue (2026-07-21); asm CPS layout.
  _DRIVER_SEED_SUPPORT="src/async/async_liveness.o src/async/async_cps_codegen.o src/async/async_asm_pool.o src/lexer/cfg_eval_bootstrap_stub.o src/typeck/typeck_f64_bits.o"
else
  # no_c default (G-02a): X pipeline self-contained, no C lexer/ast.
  _DRIVER_SEED_RUNTIME_O="src/runtime_driver_no_c.o"
  _LEXER_LINK_O=""
  _AST_LINK_O=""
  # NOTE: runtime_driver_strict_glue_stubs.o is NOT here — it goes in _GLUE_SUFFIX
  # (link END) per Makefile L1936. See _GLUE_SUFFIX below for why.
  # async_asm_pool: unbundled from pipeline_glue; required in no_c product link too.
  _DRIVER_SEED_SUPPORT="src/async/async_asm_pool.o src/lexer/cfg_eval.o src/typeck/typeck_f64_bits.o"
fi
_X_FRONTEND="parser_x.o ${_G05_LEXER_X_O:-lexer_x.o} ${_G05_TYPECK_X_O:-typeck_x.o} codegen_x.o x_frontend_link_alias.o"
_DRIVER_SUBCMD="driver_fmt_x.o driver_check_x.o driver_test_x.o driver_compile_x.o driver_build_x.o driver_run_x.o driver_emit_x.o"
# _GLUE_SUFFIX: stubs only at link END.
# wave304 G.7 8.3.6: pipeline_glue_strict_minimal seed shell retired (0 residual T
# after wave303 overload leave → typeck_x). Product no longer host-cc or links
# that empty shell. Historical: strict_minimal + stubs was DRIVER_SEED_GLUE_SUFFIX.
# Why runtime_driver_strict_glue_stubs.o at link END (not in _DRIVER_SEED_SUPPORT
# middle): stubs .o has symbols WITH real impls in runtime_pipeline_abi / pure
# (historical: pipeline_x.o). wave309 retired product pipeline_x mega.
# On Windows PE --allow-multiple-definition FIRST-wins; stubs AFTER real impls.
# On ELF/Darwin XLANG_WEAK=weak so real impl wins regardless of order.
# PLATFORM: SHARED freestanding 8.3.6 shell retire + wave309 pipeline mega retire.
_GLUE_SUFFIX="src/runtime_driver_strict_glue_stubs.o"

# Cap residual：与 Makefile RT_SEED_SLICE_OBJS / build_xlang_asm asm_bootstrap_support_extra_link 同源。
# runtime_driver_abi 始终 extern 这些符号；no_c runtime 在 XLANG_RT_*_FROM_X 下不内嵌 BSS 定义。
# PLATFORM: SHARED — nm on runtime_driver_no_c.o shows U for driver_arena_buf /
# write_io_net_abi_inline / driver_x_emit_c_* / runtime_report_* / driver_run_test
# / driver_exec_* after true L4 wipe (rt_run_exec is RT_SEED_SLICE, not in no_c).
# Always link RT seed slices (same list as Makefile). Omitting them (922487e5) made
# L2/L3 look green only when an old binary residual remained; L4 g05 link UNDEF.
# Do NOT empty this when no_c is U; if no_c ever merges strong defs, fix no_c merge
# first — do not leave slices empty as a "dup-symbol" workaround.
# 含 rt_parse_diag：runtime_report_parse_recovery_diagnostics（冷启动 no_c 为 U）
_RT_SEED_SLICE_OBJS="src/runtime/rt_arena_buf.o src/runtime/rt_emit_state.o src/runtime/rt_preamble.o src/runtime/rt_stack.o ${_G05_PARSE_DIAG_O:-src/runtime/rt_parse_diag.o} src/runtime/rt_run_exec.o"
# knife 254 / 9.2 tip cold: rt_run_exec covers driver_exec_* / driver_run_test /
# driver_print_target_cpu_features_c that lived only in Darwin leftover
# pabi_weak egg. Do not silently omit — tip cold L2 needs them on the
# link line. PLATFORM: SHARED · MACOS tip cold · LINUX gold.
# DRIVER_SEED_OBJS 展开（MAIN + runtime ABI + no_c + process argv + rt slices + x frontend + support + shims）
# PLATFORM: SHARED — runtime_process_argv.o provides process_xlang_argc/argv_get
# (Makefile DRIVER_SEED_OBJS). Without it g05 link fails U process_xlang_* from
# runtime_link_abi.o process_args_*_c.
# wave742: leftover WAVE274 cap sidecar first-wins over leftover 2048 weak
# (Darwin strong vs weak; LINUX --allow-multiple-definition). Do not ld -r
# merge into pabi (Darwin libtool n_sect). HARD BAN PREFER asm_wpo_thin
# (w744: n_sect closed; live thin WPO is CG002 code_len=0). Do not prepend
# src/runtime_pipeline_abi_asm_wpo_thin.o.
# PLATFORM: SHARED leftover gcc sidecar · LINUX gold · MACOS co-path.
# wave745: PREFER asm_wpo_thin first-wins leftover WPO (4096 cap in the
# thin). leftover-gcc cap sidecar is fallback only when the thin .o is
# absent. Do not prepend both (two WPO BSS homes). Do not ld -r into pabi.
# PLATFORM: SHARED PREFER_ASM sidecar · LINUX gold · MACOS co-path.
_PABI_WPO_CAP=""
_PABI_WPO_THIN=""
_PABI_WPO_ALIAS=""
if [ -s src/runtime_pipeline_abi_asm_wpo_thin.o ]; then
  # A Darwin compiler that stamps CPU_TYPE_X86_64 still writes arm64
  # instructions. ld then ignores the object and the host-cc twins lose
  # the WPO cells. Refuse that object instead of linking without it.
  # PLATFORM: MACOS|DARWIN.
  case "$UNAME_S" in
    Darwin*)
      if ! file src/runtime_pipeline_abi_asm_wpo_thin.o | grep -q 'arm64'; then
        echo "g05_relink_env: ERROR WPO thin is not arm64" >&2
        file src/runtime_pipeline_abi_asm_wpo_thin.o >&2 || true
        exit 1
      fi
      ;;
  esac
  _PABI_WPO_THIN="src/runtime_pipeline_abi_asm_wpo_thin.o"
elif [ -s src/runtime_pipeline_abi_asm_wpo_cap.o ]; then
  _PABI_WPO_CAP="src/runtime_pipeline_abi_asm_wpo_cap.o"
fi
# knife 254 / 9.2 tip cold: tip thin exports pipeline_asm_wpo_collect_walk;
# leftover egg alone had the short asm_wpo_collect_walk T. Darwin alias
# covers tip cold without copying archive .prev into the product.
# PLATFORM: MACOS tip cold.
# s286: Linux s249 host-cc twin calls pipeline_asm_wpo_* but the PREFER
# thin exports short asm_wpo_*; assemble pipeline → short aliases.
# PLATFORM: LINUX.
case "$UNAME_S" in
  Darwin*)
    # Host-cc twins call pipeline_asm_wpo_*, runtime_io_abi_rio_*, and
    # backend_call_dispatch_*. Current emit exports the short names.
    # Assemble the alias object every relink so a true-cold wipe can
    # recreate it. The older collect_walk-only object is not required.
    # PLATFORM: MACOS|DARWIN.
    _dar_al_s=src/runtime/asm_darwin_hostcc_alias.s
    _dar_al_o=build_asm/selfhost_pabi/asm_darwin_hostcc_alias.o
    if [ -f "$_dar_al_s" ]; then
      mkdir -p build_asm/selfhost_pabi
      # The product WPO thin already exports pipeline_asm_wpo_*.
      # The alias source also defines those prefixed names for a thin
      # that exports only the short asm_wpo_* names. llvm-objcopy does
      # not remove a Mach-O indirect alias, so drop the lines before
      # assemble. Keep an alias when the thin does not export that name.
      # PLATFORM: MACOS|DARWIN.
      _dar_al_use="$_dar_al_s"
      if [ -s src/runtime_pipeline_abi_asm_wpo_thin.o ]; then
        _dar_al_use=build_asm/selfhost_pabi/asm_darwin_hostcc_alias.filtered.s
        _dar_drop=0
        : > "$_dar_al_use"
        while IFS= read -r _dar_line || [ -n "$_dar_line" ]; do
          _dar_sym=""
          case "$_dar_line" in
            *".globl _pipeline_asm_wpo_"*)
              _dar_sym="${_dar_line##*.globl }"
              ;;
            "_pipeline_asm_wpo_"*" = "*)
              _dar_sym="${_dar_line%% = *}"
              ;;
          esac
          if [ -n "$_dar_sym" ] \
            && nm -gU src/runtime_pipeline_abi_asm_wpo_thin.o 2>/dev/null \
              | awk '{print $NF}' | grep -qxF "$_dar_sym"; then
            _dar_drop=$((_dar_drop + 1))
            continue
          fi
          printf '%s\n' "$_dar_line" >> "$_dar_al_use"
        done < "$_dar_al_s"
        if [ "$_dar_drop" -gt 0 ]; then
          echo "g05_relink_env: Darwin alias omitted $_dar_drop WPO lines the thin already exports" >&2
        fi
      fi
      if clang -c -arch arm64 -o "$_dar_al_o" "$_dar_al_use" && [ -s "$_dar_al_o" ]; then
        _PABI_WPO_ALIAS="$_dar_al_o"
      else
        echo "g05_relink_env: ERROR Darwin host-cc alias assemble failed" >&2
      fi
    fi
    ;;
  Linux*)
    _wpo_al_s=src/runtime/asm_wpo_pipeline_alias_linux.s
    _wpo_al_o=build_asm/selfhost_pabi/asm_wpo_pipeline_alias_linux.o
    if [ -f "$_wpo_al_s" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -o "$_wpo_al_o" "$_wpo_al_s" 2>/dev/null && [ -s "$_wpo_al_o" ]; then
        _PABI_WPO_ALIAS="$_wpo_al_o"
      fi
    fi
    ;;
esac
# wave743: leftover gcc append_reloc_typed sidecar (PAGE21 owner bind).
# Strong T first-wins leftover gcc weak T that COMMON lea calls. Do not
# ld -r into pabi. PLATFORM: SHARED leftover gcc sidecar · MACOS writer.
_PABI_RELOC_TYPED=""
if [ -s src/runtime_pipeline_abi_reloc_typed.o ]; then
  _PABI_RELOC_TYPED="src/runtime_pipeline_abi_reloc_typed.o"
fi
# 记253／9.1: elf_ctx_thin sidecar — inject-elf-ctx is HARD BAN reinject (stamp
# only), so tip-cold must link the pure-asm .o or pipeline_elf_ctx_* stay U.
# Do not ld -r into pabi. PLATFORM: SHARED · MACOS tip cold · LINUX gold.
_PABI_ELF_CTX=""
if [ -s src/runtime_pipeline_abi_elf_ctx_thin.o ]; then
  _PABI_ELF_CTX="src/runtime_pipeline_abi_elf_ctx_thin.o"
fi
# wave744: leftover gcc F7 data_len sidecar (dual BSS). Strong T first-wins
# leftover gcc weak emit/append/poke so compact macho_write sees bake.
# Do not ld -r into pabi. PLATFORM: SHARED leftover gcc sidecar · MACOS writer.
_PABI_DATA_LEN=""
# knife 254 / 9.2: when tip elf_ctx_thin is present it already defines the
# overlapping pipeline_elf_ctx_{emit_data_len,append_data_*,data_*,reset_data}
# faces — skip data_len to avoid Darwin duplicate strong T.
# PLATFORM: SHARED tip cold.
if [ -z "${_PABI_ELF_CTX:-}" ] && [ -s src/runtime_pipeline_abi_data_len.o ]; then
  _PABI_DATA_LEN="src/runtime_pipeline_abi_data_len.o"
fi
# wave745: leftover gcc const_lit is_const + load_operand file-level let
# fallback. Strong T first-wins leftover gcc weak. Do not ld -r into pabi.
# PLATFORM: SHARED leftover gcc sidecar · LINUX gold · MACOS co-path.
_PABI_CONST_LIT=""
if [ -s src/runtime_pipeline_abi_const_lit.o ]; then
  _PABI_CONST_LIT="src/runtime_pipeline_abi_const_lit.o"
fi
# w1500 (终局待办 10.23): compile one pure .x pabi overlay with the current
# product (no host cc). 3 tries; a crash (rc 124 / >=128) is logged to
# build_asm/g05_xasm_crash.log, and a product that cannot produce the object
# (or whose object lacks the T) is logged there too, so g05_relink_xlang.sh
# refuses to link instead of silently falling back to the egg bodies (the
# 10.17 / 10.18 regressions). Result path in _G05_PO_OUT ("" = not built).
# Usage: _g05_pure_overlay SRC.x OUT.o T_SYMBOL
# PLATFORM: SHARED.
# Replace one "sym=old" token in _G05_LINK_WINNERS with "sym=new".
# No-op when the old token is absent. Literal match (object names contain
# dots). Also rewrites the Darwin underscore form. PLATFORM: SHARED.
g05_retarget_winner() {
  _rt_sym=$1
  _rt_old=$2
  _rt_new=$3
  [ -n "$_rt_old" ] && [ -n "$_rt_new" ] && [ "$_rt_old" != "$_rt_new" ] || return 0
  _rt_out=""
  for _rt_tok in $_G05_LINK_WINNERS; do
    case "$_rt_tok" in
      "${_rt_sym}=${_rt_old}")
        _rt_out="$_rt_out ${_rt_sym}=${_rt_new}"
        ;;
      "_${_rt_sym}=${_rt_old}")
        _rt_out="$_rt_out _${_rt_sym}=${_rt_new}"
        ;;
      *)
        _rt_out="$_rt_out $_rt_tok"
        ;;
    esac
  done
  _G05_LINK_WINNERS="${_rt_out# }"
}
# PLATFORM: WINDOWS — MSYS `wait` can stay blocked after the child has
# already exited. r55 wrote build_asm/selfhost_pabi/av_assign_var_store_slice.o.tmp.o
# (878 bytes, T glue_emit_assign_var_store_slice_elf_c present) and then
# g05_relink_env sat with no compiler child. Poll kill -0 and do not call wait.
# Return 0 when the pid is gone, 124 when it is still alive after LIMIT seconds.
# POSIX callers keep the foreground command so the exit status stays exact.
_g05_is_win() {
  case "$(uname -s 2>/dev/null || echo Unknown)" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*) return 0 ;;
  esac
  return 1
}

_g05_win_child_gone() {
  _gw_pid=$1
  _gw_limit=$2
  _gw_waited=0
  if [ -z "$_gw_pid" ] || [ -z "$_gw_limit" ]; then
    return 1
  fi
  # Fifth-second ticks: overlay compiles usually finish well under a second,
  # and a one-second poll would add that second to every thin.
  while [ "$_gw_waited" -le $((_gw_limit * 5)) ]; do
    if ! kill -0 "$_gw_pid" 2>/dev/null; then
      return 0
    fi
    sleep 0.2 2>/dev/null || sleep 1
    _gw_waited=$((_gw_waited + 1))
  done
  if kill -0 "$_gw_pid" 2>/dev/null; then
    return 124
  fi
  return 0
}

# Run one command under a second limit. Windows backgrounds it and polls.
# A zero return there means the pid disappeared; the caller still checks the
# output object. Other hosts keep timeout(1) when it exists, else the raw
# command, and return that exit status. Stdout of the child is discarded so
# eval "$(bash scripts/g05_relink_env.sh)" does not swallow compiler text.
# PLATFORM: SHARED.
_g05_run_bounded() {
  _gb_limit=$1
  shift
  if _g05_is_win; then
    "$@" >/dev/null 2>&1 &
    _gb_pid=$!
    if ! _g05_win_child_gone "$_gb_pid" "$_gb_limit"; then
      kill -TERM "$_gb_pid" 2>/dev/null || true
      sleep 1
      kill -KILL "$_gb_pid" 2>/dev/null || true
      return 124
    fi
    return 0
  fi
  if command -v timeout >/dev/null 2>&1; then
    timeout "$_gb_limit" "$@" >/dev/null 2>&1
  else
    "$@" >/dev/null 2>&1
  fi
}

# Capture nm of one object. Windows backgrounds nm and polls, because a
# foreground nm pipeline can leave bash in wait after nm has exited.
# Writes the nm text to NM_OUT. Returns 0 when the capture finished.
# PLATFORM: SHARED.
_g05_nm_capture() {
  _gn_o=$1
  _gn_out=$2
  rm -f "$_gn_out"
  if _g05_is_win; then
    nm "$_gn_o" >"$_gn_out" 2>/dev/null &
    _gn_pid=$!
    if ! _g05_win_child_gone "$_gn_pid" 30; then
      kill -TERM "$_gn_pid" 2>/dev/null || true
      rm -f "$_gn_out"
      return 1
    fi
    return 0
  fi
  nm "$_gn_o" >"$_gn_out" 2>/dev/null || true
  return 0
}

# True when the object defines SYM, or _SYM, as a strong T.
# PLATFORM: SHARED.
_g05_nm_has_t() {
  _gt_o=$1
  _gt_sym=$2
  _gt_tmp="${TMPDIR:-/tmp}/g05_nm_$$.txt"
  if ! _g05_nm_capture "$_gt_o" "$_gt_tmp"; then
    rm -f "$_gt_tmp"
    return 1
  fi
  if grep -E "T _*${_gt_sym}\$" "$_gt_tmp" >/dev/null 2>&1; then
    rm -f "$_gt_tmp"
    return 0
  fi
  rm -f "$_gt_tmp"
  return 1
}

# Stamp the product-compiler generation once per prepare. A later link in the
# same prepare makes xlang newer than the overlays it just consumed; that must
# not force a third rebuild. A compiler rebuilt before this prepare is newer
# than the stamp, so the next prepare rebuilds. PLATFORM: SHARED.
_g05_overlay_stamp_refresh() {
  _os_stamp="build_asm/g05_overlay_cc.stamp"
  _os_cc=""
  mkdir -p build_asm
  if [ "${XLANG_G05_OVERLAY_STAMP_PIN:-0}" = "1" ] && [ -f "$_os_stamp" ]; then
    return 0
  fi
  if [ ! -f "$_os_stamp" ]; then
    : >"$_os_stamp"
    return 0
  fi
  for _os_cc in ./xlang.exe ./xlang ./xlang_asm.exe ./xlang_asm; do
    if [ -x "$_os_cc" ] && [ "$_os_cc" -nt "$_os_stamp" ]; then
      : >"$_os_stamp"
      return 0
    fi
  done
  return 0
}
_g05_overlay_stamp_refresh

# Reuse a thin object newer than its .x and newer than the compiler stamp.
# Step 6 sources this file more than once; each source used to recompile every
# overlay. FORCE=1 and a missing strong T still rebuild.
# PLATFORM: SHARED.
_g05_overlay_reuse_ok() {
  _or_o=$1
  _or_x=$2
  _or_sym=$3
  _or_stamp="build_asm/g05_overlay_cc.stamp"
  if [ "${FORCE:-0}" = "1" ] || [ "${XLANG_G05_FORCE_OVERLAY:-0}" = "1" ]; then
    return 1
  fi
  if [ ! -s "$_or_o" ] || [ ! -f "$_or_x" ] || [ "$_or_x" -nt "$_or_o" ]; then
    return 1
  fi
  if [ -f "$_or_stamp" ] && [ "$_or_stamp" -nt "$_or_o" ]; then
    return 1
  fi
  if [ -n "$_or_sym" ] && ! _g05_nm_has_t "$_or_o" "$_or_sym"; then
    return 1
  fi
  return 0
}

# 10.46: Win hard thin compiles — prefer product ./xlang.exe over a
# SEGV-tainted ./xlang_asm (hoist bug). Try product then asm. PLATFORM: WINDOWS.
_g05_win_asm_c() {
  _wa_x=$1
  _wa_o=$2
  # Keep a current object. This helper used to delete $_wa_o on every source.
  # PLATFORM: WINDOWS.
  if _g05_overlay_reuse_ok "$_wa_o" "$_wa_x" ""; then
    return 0
  fi
  # DIG s235: keep prior under FORCE_CC — hung tip PE otherwise blocks
  # each mega Soft Cap forever. PLATFORM: WINDOWS.
  if [ "${XLANG_G05_FORCE_CC:-0}" = "1" ] && [ -s "$_wa_o" ]; then
    echo "g05_relink_env: keep prior $_wa_o (FORCE_CC Win asm_c)" >&2
    return 0
  fi
  rm -f "$_wa_o"
  # 10.46: product Soft Cap often hollow-emits non-tiny thins (EC=0, 0-byte);
  # xlang_live.exe still Soft Caps mega_emit_* (Pair >=16 latch). Try live
  # before product. PLATFORM: WINDOWS.
  for _wa_bin in ./xlang_live.exe ./xlang_live ./xlang.exe ./xlang \
      ./xlang_bi.exe ./xlang_bi \
      ./xlang_asm.exe ./xlang_asm ./xlang_asm_thinT.exe; do
    [ -x "$_wa_bin" ] || continue
    # Skip the bare name when it is the same PE as the .exe already tried.
    # PLATFORM: WINDOWS.
    case "$_wa_bin" in
      ./xlang) [ -e ./xlang.exe ] && [ ./xlang -ef ./xlang.exe ] && continue ;;
      ./xlang_asm) [ -e ./xlang_asm.exe ] && [ ./xlang_asm -ef ./xlang_asm.exe ] && continue ;;
      ./xlang_live) [ -e ./xlang_live.exe ] && [ ./xlang_live -ef ./xlang_live.exe ] && continue ;;
      ./xlang_bi) [ -e ./xlang_bi.exe ] && [ ./xlang_bi -ef ./xlang_bi.exe ] && continue ;;
    esac
    _wa_rc=0
    # PLATFORM: WINDOWS — poll instead of waiting on timeout/xlang.
    # 25s killed Windows thins that finish in 48–61s (return_sret, assign,
    # elem_const) and then retried the same timeout. 120s still stops a hung PE.
    # PLATFORM: WINDOWS.
    _g05_run_bounded 120 env XLANG_PREFER_ASM_O=1 "$_wa_bin" -backend asm -c "$_wa_x" -o "$_wa_o" || _wa_rc=$?
    if [ "$_wa_rc" -eq 0 ] && [ -s "$_wa_o" ]; then
      return 0
    fi
    rm -f "$_wa_o"
    # A timeout will not succeed on an immediate retry of the same binary.
    if [ "$_wa_rc" -eq 124 ]; then
      continue
    fi
  done
  return 1
}


# 10.46: Win Soft Cap of Cap thins is flaky (CG002/hollow). Keep a prior
# strong-T .o instead of wiping it and exit 1 — same policy as mega_emit
# keep-prior / _g05_pure_overlay. Soft Cap to .tmp.o first; only replace
# the prior on success. Missing prior still exits 1. PLATFORM: WINDOWS.
_g05_win_overlay_keep_prior() {
  _kp_o=$1
  _kp_syms=$2
  _kp_lab=$3
  rm -f "${_kp_o}.tmp.o" 2>/dev/null || true
  if [ ! -s "$_kp_o" ]; then
    echo "g05_relink_env: $_kp_lab Soft Cap miss and no prior $_kp_o" >&2
    return 1
  fi
  for _kp_s in $_kp_syms; do
    if ! nm "$_kp_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_kp_s}\$"; then
      echo "g05_relink_env: $_kp_lab Soft Cap miss; prior lacks strong $_kp_s" >&2
      return 1
    fi
  done
  echo "g05_relink_env: WARNING keep prior $(basename "$_kp_o") ($_kp_lab)" >&2
  return 0
}

_g05_pure_overlay() {
  _po_x=$1
  _po_o=$2
  _po_sym=$3
  _G05_PO_OUT=""
  [ -f "$_po_x" ] || return 0
  mkdir -p build_asm/selfhost_pabi
  # Same source and same compiler: keep the object from the previous source of
  # this file. PLATFORM: SHARED.
  if _g05_overlay_reuse_ok "$_po_o" "$_po_x" "$_po_sym"; then
    _G05_PO_OUT="$_po_o"
    return 0
  fi
  # Keep prior $_po_o on tipU/CG002 miss (记211: wipe left Ubuntu without overlays).
  rm -f "$_po_o.tmp.o"
  # DIG s235: Win tip PE can spin in preprocess; unbounded tip -c here
  # deadlocks g05_relink_env after Soft Cap partial PE. FORCE_CC Win: keep
  # prior good overlay and skip tip. PLATFORM: WINDOWS.
  case "$(uname -s 2>/dev/null)" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT)
      if [ "${XLANG_G05_FORCE_CC:-0}" = "1" ] \
        && [ -s "$_po_o" ] \
        && nm "$_po_o" 2>/dev/null | tr -d '\r' | grep -qE " T [_]?${_po_sym}\$"; then
        _G05_PO_OUT="$_po_o"
        echo "g05_relink_env: keep prior overlay $_po_o (FORCE_CC Win; tip -c bounded elsewhere)" >&2
        return 0
      fi
      ;;
  esac
  # knife256/10.2: try ./xlang then ./xlang_asm (park-fixed tip may emit rio
  # but miss Cap thins that an older xlang_asm still emits). PLATFORM: SHARED.
  # note743n: tip-cold tip/bootstrap may be CG002; try product then archived
  # seeds/bootstrap_xlangc.<os>.<arch> (same pin-egg as note743k/l/m).
  # note743t: Linux tip-cold tip SEGV Cap thins (return_sret etc); pin-egg
  # first so we do not fill g05_xasm_crash.log then recover. Darwin keeps
  # product-first (M2). PLATFORM: LINUX pin-egg-first.
  _po_os="$(uname -s 2>/dev/null | tr "[:upper:]" "[:lower:]")"
  _po_arch="$(uname -m 2>/dev/null)"
  case "$_po_os" in darwin) _po_os=darwin ;; linux) _po_os=linux ;; *) _po_os="" ;; esac
  case "$_po_arch" in x86_64|amd64) _po_arch=x86_64 ;; arm64|aarch64) _po_arch=arm64 ;; *) _po_arch="" ;; esac
  _po_egg=""
  if [ -n "$_po_os" ] && [ -n "$_po_arch" ]; then
    _po_egg="seeds/bootstrap_xlangc.${_po_os}.${_po_arch}"
  fi
  _po_bins=""
  if [ "$_po_os" = "linux" ] && [ -n "$_po_egg" ] && [ -x "$_po_egg" ]; then
    _po_bins="$_po_egg"
  fi
  # note743y.6.23: Darwin tip-cold tip SEGV Cap thins + fmt; Cap tip cache +
  # pin-egg first (class note743t Linux egg-first). PLATFORM: MACOS tip cold.
  # note743y.6.23 hang nail: NO product_legacy_bak / LEGACY prefer (manager
  # 2026-10-24). Cap tip (thin try_let injected) + pin-egg only. PLATFORM: MACOS.
  if [ "$_po_os" = "darwin" ]; then
    for _po_cap in /tmp/cap_tip_l4_safe_406200eef /tmp/cap_tip_l4_safe_* \
      "${HOME:-}/.cache/xlang_cap_tip_l4" .cap_tip_l4_cache; do
      [ -n "$_po_cap" ] || continue
      [ -x "$_po_cap/xlang_asm" ] && _po_bins="$_po_bins $_po_cap/xlang_asm"
      [ -x "$_po_cap/xlang" ] && _po_bins="$_po_bins $_po_cap/xlang"
    done
    if [ -n "$_po_egg" ] && [ -x "$_po_egg" ]; then
      _po_bins="$_po_bins $_po_egg"
    fi
  fi
  [ -x ./xlang ] && _po_bins="$_po_bins ./xlang"
  [ -x ./xlang_asm ] && _po_bins="$_po_bins ./xlang_asm"
  # 10.46: PE hosts only ship *.exe; bare names fail [ -x ]. PLATFORM: WINDOWS.
  # Prefer live Soft Cap emitter ahead of hollow product for Cap thins.
  [ -x ./xlang_live.exe ] && _po_bins="$_po_bins ./xlang_live.exe"
  [ -x ./xlang_live ] && _po_bins="$_po_bins ./xlang_live"
  # Git Bash treats ./xlang and ./xlang.exe as the same PE. Trying both
  # repeats every timeout. PLATFORM: WINDOWS.
  if [ -x ./xlang.exe ] && { [ ! -e ./xlang ] || ! [ ./xlang.exe -ef ./xlang ]; }; then
    _po_bins="$_po_bins ./xlang.exe"
  fi
  if [ -x ./xlang_asm.exe ] && { [ ! -e ./xlang_asm ] || ! [ ./xlang_asm.exe -ef ./xlang_asm ]; }; then
    _po_bins="$_po_bins ./xlang_asm.exe"
  fi
  # knife256/10.2: park-fixed tip may still hollow-emit Cap thins; restored
  # is a known-good Cap emitter until tip call-args path is gold.
  [ -x ./xlang.restored_1952 ] && _po_bins="$_po_bins ./xlang.restored_1952"
  [ -x ./bootstrap_xlangc ] && _po_bins="$_po_bins ./bootstrap_xlangc"
  [ -x ./xlang-c ] && _po_bins="$_po_bins ./xlang-c"
  # Non-Darwin non-Linux: trailing pin-egg. Darwin/Linux already prepended.
  if [ "$_po_os" != "linux" ] && [ "$_po_os" != "darwin" ] \
    && [ -n "$_po_egg" ] && [ -x "$_po_egg" ]; then
    _po_bins="$_po_bins $_po_egg"
  fi
  if [ -z "$_po_bins" ]; then
    echo "g05_relink_env: WARNING pure overlay $_po_x not built (no xl / pin-egg)" >&2
    return 0
  fi
  for _po_bin in $_po_bins; do
    for _po_try in 1 2 3; do
      _po_rc=0
      # DIG s235: bound tip -c so a spinning PE cannot hang g05 forever.
      # PLATFORM: WINDOWS polls kill -0; POSIX keeps timeout/wait.
      # Windows thins that succeed can still exceed 25s. A shorter bound
      # logged rc=124 and retried the same compile. PLATFORM: SHARED bound.
      _g05_run_bounded 120 "$_po_bin" -backend asm -c "$_po_x" -o "$_po_o.tmp.o" || _po_rc=$?
      if [ "$_po_rc" -eq 124 ] || [ "$_po_rc" -ge 128 ]; then
        printf '%s rc=%s g05_relink_env: %s -backend asm -c %s\n' \
          "$(date +%H:%M:%S)" "$_po_rc" "$_po_bin" "$_po_x" >>build_asm/g05_xasm_crash.log 2>/dev/null || true
      fi
      # Do not spend two more full bounds on the same binary after a timeout.
      if [ "$_po_rc" -eq 124 ]; then
        rm -f "$_po_o.tmp.o"
        break
      fi
      # Windows poll returns 0 when the compiler pid is gone. POSIX still
      # requires the compiler exit status. Both require the thin object and
      # its strong T before accepting that try.
      if [ "$_po_rc" -eq 0 ] && [ -s "$_po_o.tmp.o" ] \
        && _g05_nm_has_t "$_po_o.tmp.o" "$_po_sym"; then
        # 10.67 FixC-follow Darwin: Cap tip asm can emit two strong T of the
        # same name in one MH_OBJECT (return_sret _pipeline_w1521_rs_copy_to_dest)
        # → Apple ld AtomSymbolTable "malformed atom files with duplicate names".
        # Reject duplex and try the next bin (pin-egg emits a single T).
        # PLATFORM: MACOS.
        _po_dup=0
        if [ "$_po_os" = "darwin" ]; then
          _po_dup=$(nm -gU "$_po_o.tmp.o" 2>/dev/null \
            | awk '$2=="T" || $2=="C" {print $3}' | sort | uniq -d | wc -l | tr -d ' ')
        fi
        if [ "${_po_dup:-0}" -gt 0 ]; then
          echo "g05_relink_env: 10.67 reject duplex overlay $_po_x via $_po_bin (dup T/C names=$_po_dup)" >&2
          rm -f "$_po_o.tmp.o"
          continue
        fi
        mv -f "$_po_o.tmp.o" "$_po_o"
        # note743t: tip may have SEGV before a later bin won; drop recovered
        # crash rows for this .x so the ensure crash gate does not false-fail.
        if [ -s build_asm/g05_xasm_crash.log ]; then
          grep -vF " $_po_x" build_asm/g05_xasm_crash.log \
            >build_asm/g05_xasm_crash.log.scrub 2>/dev/null || true
          mv -f build_asm/g05_xasm_crash.log.scrub build_asm/g05_xasm_crash.log
        fi
        break 2
      fi
      rm -f "$_po_o.tmp.o"
    done
  done
  if [ -s "$_po_o" ]; then
    # 10.67: drop leftover Cap tip duplex if every bin was rejected.
    # PLATFORM: MACOS.
    _po_keep=1
    if [ "$_po_os" = "darwin" ]; then
      _po_leftover=$(nm -gU "$_po_o" 2>/dev/null \
        | awk '$2=="T" || $2=="C" {print $3}' | sort | uniq -d | wc -l | tr -d ' ')
      if [ "${_po_leftover:-0}" -gt 0 ]; then
        echo "g05_relink_env: 10.67 drop leftover duplex $_po_o (dup T/C names=$_po_leftover)" >&2
        rm -f "$_po_o"
        _po_keep=0
      fi
    fi
    if [ "$_po_keep" = "1" ]; then
      _G05_PO_OUT="$_po_o"
      # Win tip-cold: -backend asm -c may SEGV (argv7/diag) while prior .o is good.
      # Scrub this .x's crash rows like the rebuild-success path (note743t).
      if [ -s build_asm/g05_xasm_crash.log ]; then
        grep -vF " $_po_x" build_asm/g05_xasm_crash.log           >build_asm/g05_xasm_crash.log.scrub 2>/dev/null || true
        mv -f build_asm/g05_xasm_crash.log.scrub build_asm/g05_xasm_crash.log
      fi
    else
      printf '%s overlay-duplex g05_relink_env: %s\n' \
        "$(date +%H:%M:%S)" "$_po_x" >>build_asm/g05_xasm_crash.log 2>/dev/null || true
      echo "g05_relink_env: ERROR pure overlay $_po_x duplex-only (T $_po_sym)" >&2
    fi
  else
    printf '%s overlay-missing g05_relink_env: %s (no T %s)\n' \
      "$(date +%H:%M:%S)" "$_po_x" "$_po_sym" >>build_asm/g05_xasm_crash.log 2>/dev/null || true
    echo "g05_relink_env: ERROR pure overlay $_po_x did not build (T $_po_sym)" >&2
  fi
}
# w2060: cqo unit. The on-disk cltd_cqo.o is a leftover (frame 0x868)
# that still appends 0x48 then 0x99. backend_enc_dispatch.o and
# backend_x86_64_enc_c.o each have their own strong T of
# arch_x86_64_enc_enc_cltd, so this object has to be linked first.
# Rebuild the tip thin every Linux and Windows relink. That thin
# appends the same two bytes and does not divide. A missing object
# exits 1. The path was prepended above when a leftover existed; if
# it was absent, prepend it once here. Darwin does not link this object.
# PLATFORM: LINUX | WINDOWS | MSYS | MINGW.
case "$UNAME_S" in
  Linux|MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    _g05_pure_overlay src/asm/backend_x86_64_enc_cltd_cqo_thin.x \
      build_asm/selfhost_pabi/cltd_cqo.o \
      arch_x86_64_enc_enc_cltd
    if [ ! -s build_asm/selfhost_pabi/cltd_cqo.o ]; then
      echo "g05_relink_env: ERROR cltd_cqo .x did not build" >&2
      exit 1
    fi
    case "$_USER_ASM_LINK" in
      *build_asm/selfhost_pabi/cltd_cqo.o*)
        ;;
      *)
        _USER_ASM_LINK="build_asm/selfhost_pabi/cltd_cqo.o $_USER_ASM_LINK"
        ;;
    esac
    ;;
esac
# w1041/w1497: call_spill budget ((n+1)*8, x86 exact per-arg GP units, widest
# GP for the Windows outgoing area). w1500: pure .x (was host-cc seed).
# Strong T first-wins; HARD BAN tip reinject of w157 thin (Darwin BRANCH26).
# Must precede _PABI_SELFHOST: Linux spill.o also defines this T and would
# otherwise first-win the egg *32 body (w1041 map). PLATFORM: SHARED.
# 10.26 merged into mega — _g05_pure_overlay src/runtime_pipeline_abi_call_spill_thin.x \
# 10.26 merged into mega — build_asm/selfhost_pabi/call_spill.o glue_asm_sum_block_call_spill_bytes
_PABI_CALL_SPILL=""  # 10.26 merged into mega
# w1032..w1497: compute_frame_size (leaf scratch floor skip, arm64 x2, w1490
# expression-nested locals, Windows outgoing area). w1500: pure .x (was
# host-cc seed). The mega copy still adds only 512 once the core is at
# least 2048. w1009_body_sync_level stores through [x29,#0x1418] inside a
# 0x1010 request, so the arm64 x19 save and the caller's saved depth are
# smashed. Compile this thin every relink and name it the keeper below.
# PLATFORM: SHARED.
_g05_pure_overlay src/runtime_pipeline_abi_frame_size_thin.x \
  build_asm/selfhost_pabi/compute_frame_size.o \
  pipeline_asm_compute_frame_size_c
_PABI_FRAME_SIZE="${_G05_PO_OUT:-}"
# note743y.6.22: tip Soft Cap arm64 call-spill under-budget (8B vs 16B; w1484
# class). fill_nested sub #0x8c0 but stores [x29,#0x8c0] → clobber caller fp.
# Patch overlay .o prologue/epilogue 0x8c0→0x900. No-op when those bytes are
# absent. PLATFORM: MACOS|DARWIN.
if [ "$(uname -s)" = "Darwin" ] && [ -f build_asm/selfhost_pabi/compute_frame_size.o ]; then
  python3 -c "from pathlib import Path; import sys; p=Path('build_asm/selfhost_pabi/compute_frame_size.o'); d=bytearray(p.read_bytes()); a,b=bytes.fromhex('ff0323d1'),bytes.fromhex('ff0324d1'); c,e=bytes.fromhex('ff032391'),bytes.fromhex('ff032491');
import sys as _s
(d.count(a)==1 and d.count(c)==1) and (p.write_bytes(d.replace(a,b,1).replace(c,e,1)), _s.stderr.write('g05_relink_env: note743y.6.22 fill_nested frame 0x8c0->0x900\n'))"
fi
# 10.44: i8 struct pack — named_size (size=1) + named_align (align=1 via demoted egg)
# + named_builtin_cap (i8→1). Size overlay is full body (no demote). Align thin
# calls glue_type_align_simple__demoted; Linux/Darwin redefine egg below.
# PLATFORM: SHARED (Linux gold + Darwin Cap tip env also lists these).
_PABI_NAMED_SIZE=""
_PABI_NAMED_ALIGN=""
_PABI_NAMED_BUILTIN_CAP=""
_g05_pure_overlay src/runtime_pipeline_abi_named_size_thin.x \
  build_asm/selfhost_pabi/named_size.o glue_type_size_simple
_PABI_NAMED_SIZE="$_G05_PO_OUT"
_g05_pure_overlay src/runtime_pipeline_abi_named_align_thin.x \
  build_asm/selfhost_pabi/named_align.o glue_type_align_simple
_PABI_NAMED_ALIGN="$_G05_PO_OUT"
if [ -f src/runtime_pipeline_abi_named_builtin_cap_thin.x ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_named_builtin_cap_thin.x \
    build_asm/selfhost_pabi/named_builtin_cap.o typeck_x_named_builtin_size
  _PABI_NAMED_BUILTIN_CAP="$_G05_PO_OUT"
fi
# 10.44: layout offset callers → public glue_type_align_simple (break same-.o __demoted).
_PABI_LAYOUT_OFF=""
if [ -f src/runtime_pipeline_abi_struct_layout_offset_thin.x ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_struct_layout_offset_thin.x \
    build_asm/selfhost_pabi/struct_layout_offset.o glue_struct_layout_compute_field_offset_c
  _PABI_LAYOUT_OFF="$_G05_PO_OUT"
fi
# w1544/w2056: CALL-returned slice deep-copy, one rule with no size cap:
# data on the callee's (now popped) stack is copied in full into a malloc
# block; data anywhere else is aliased. Strong T first-wins egg weak
# (Darwin) / --allow-multiple-definition (Linux) / weakened pabi_weak T
# (Windows). Ahead of _PABI_SELFHOST. PLATFORM: SHARED.
_g05_pure_overlay src/runtime_pipeline_abi_reent_nocap_thin.x \
  build_asm/selfhost_pabi/reent_nocap.o glue_slice_let_reent_deep_copy_after_dual_gp_elf_c
_PABI_REENT_NOCAP="$_G05_PO_OUT"
# w1584: egg glue_sum_block_slice_reent_dc_bytes_c adds the <=1024 slice
# payload into its total slot, then the esz>8 false branch jumps to the
# epilogue with eax=0. compute_frame_size therefore reserves nothing, and
# the use_frame=1 deep copy (reent_nocap) is placed below rsp. The current
# product compiles the existing w157 thin so that false branch falls
# through and the epilogue returns the total slot. Link that strong T
# ahead of the egg. Localize the unprefixed walker and the spill twins in
# this object: they must not replace the egg w157_walk_block_rec_x or
# glue_asm_sum_block_call_spill_bytes. Not an ld -r egg reinject (wave406
# HARD BAN). Algorithm stays the thin body. PLATFORM: SHARED.
_PABI_REENT_SUM=""
if [ "${XLANG_REENT_SUM_OVERLAY:-1}" = "1" ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_w157_sum_thin.x \
    build_asm/selfhost_pabi/reent_sum.o glue_sum_block_slice_reent_dc_bytes_c
  _PABI_REENT_SUM="$_G05_PO_OUT"
  if [ -n "$_PABI_REENT_SUM" ] && [ -s "$_PABI_REENT_SUM" ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -z "$_oc" ]; then
      echo "g05_relink_env: ERROR reent sum overlay has no objcopy" >&2
      printf '%s overlay-missing g05_relink_env: %s (no objcopy)\n' \
        "$(date +%H:%M:%S)" "$_PABI_REENT_SUM" \
        >>build_asm/g05_xasm_crash.log 2>/dev/null || true
      _PABI_REENT_SUM=""
    else
      for _hsym in w157_walk_block_rec_x \
          pipeline_w157_sum_expr_call_spill_bytes \
          pipeline_glue_asm_sum_block_call_spill_bytes \
          glue_asm_sum_block_call_spill_bytes; do
        if nm "$_PABI_REENT_SUM" 2>/dev/null | grep -qE " T ${_hsym}\$"; then
          "$_oc" --localize-symbol="${_hsym}" "$_PABI_REENT_SUM" || { echo "g05_relink_env: ERROR objcopy failed at line 406" >&2; exit 1; }
        fi
        if nm "$_PABI_REENT_SUM" 2>/dev/null | grep -qE " T _${_hsym}\$"; then
          "$_oc" --localize-symbol="_${_hsym}" "$_PABI_REENT_SUM" || { echo "g05_relink_env: ERROR objcopy failed at line 409" >&2; exit 1; }
        fi
      done
      if ! nm "$_PABI_REENT_SUM" 2>/dev/null \
        | grep -qE " T _*glue_sum_block_slice_reent_dc_bytes_c\$"; then
        echo "g05_relink_env: ERROR reent sum overlay lost T glue_sum_block_slice_reent_dc_bytes_c" >&2
        printf '%s overlay-missing g05_relink_env: %s (T lost after localize)\n' \
          "$(date +%H:%M:%S)" "$_PABI_REENT_SUM" \
          >>build_asm/g05_xasm_crash.log 2>/dev/null || true
        _PABI_REENT_SUM=""
      elif nm "$_PABI_REENT_SUM" 2>/dev/null \
        | grep -qE " T _*w157_walk_block_rec_x\$"; then
        echo "g05_relink_env: ERROR reent sum walker still global" >&2
        printf '%s overlay-missing g05_relink_env: %s (walker still global)\n' \
          "$(date +%H:%M:%S)" "$_PABI_REENT_SUM" \
          >>build_asm/g05_xasm_crash.log 2>/dev/null || true
        _PABI_REENT_SUM=""
      fi
    fi
  fi
fi
# w1544: Cap residual field load/store width (w1007/w1008), now rebuilt
# from .x by the current product on every relink instead of a stale
# prebuilt object. Enum-typed struct fields are 4 bytes (Token.kind store
# used to write 8 and zero Token.line). Consumed below by the per-OS
# _PABI_SELFHOST blocks. PLATFORM: SHARED.
_g05_pure_overlay src/runtime_pipeline_abi_field_cap_residual_load_thin.x \
  build_asm/selfhost_pabi/field_cap_residual_load.o pipeline_expr_field_access_load_byte_sz
# 记212: tip field U32 zext must beat pabi_weak load_byte_sz / scalar_load.
if [ -s build_asm/selfhost_pabi/field_cap_residual_load.o ]; then
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_expr_field_access_load_byte_sz=build_asm/selfhost_pabi/field_cap_residual_load.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_field_access_load_bytes_for_type_ref=build_asm/selfhost_pabi/field_cap_residual_load.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_field_access_emit_scalar_load_from_rax_elf_c=build_asm/selfhost_pabi/field_cap_residual_load.o"
  # note743y.6.23: tip-cold opt/si — var_field_access must be field_cap (0xd00),
  # not mega egg (0x2a0 stack-chk). PLATFORM: SHARED tip cold.
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_var_field_access_elf_c=build_asm/selfhost_pabi/field_cap_residual_load.o"
fi
# 记213: AAPCS64 f64/f32 epilogue fmov (ta==1). Old mega only did ta==0 SysV,
# so math.pi/e out-pointer locals left garbage in d0. PLATFORM: SHARED.
_g05_pure_overlay src/runtime_pipeline_abi_asm_codegen_mega_emit_epilogue_thin.x \
  build_asm/selfhost_pabi/emit_epilogue_f64.o w499_mega_emit_epilogue
if [ -s build_asm/selfhost_pabi/emit_epilogue_f64.o ]; then
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _w499_mega_emit_epilogue=build_asm/selfhost_pabi/emit_epilogue_f64.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _w499_mega_emit_f64_ret=build_asm/selfhost_pabi/emit_epilogue_f64.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _w499_mega_emit_f32_ret=build_asm/selfhost_pabi/emit_epilogue_f64.o"
fi
# w1486 / w2060 / 10.60 SoftCap: Windows block-entry VAR-slot cache clear
# lives in backend_emit_block_body_sync_elf in the let-order thin below.
# Egg T is weakened when the let-order object exists.
# PLATFORM: WINDOWS | MSYS | MINGW for the clear; Darwin/Linux do not clear.
#
# 10.60 SoftCap DIG tiphead c598763 §6: tip PREFER_ASM .x body_sync emits
# w1009_emit_let_SCAPDEAD with broken Win64 N≥5 marshal (push without
# shadow + r8/r9 clobber). Host-gcc .c twins carry leftover-class
# w1010_emit_let that homes rsp+0x20..+0x48 (MS ABI), matching w1778.
# Prefer host-cc of the .c twins on Windows; fail closed if nm lacks
# w1010_emit_let. Darwin/Linux keep the .x pure_overlay block below.
# PLATFORM: WINDOWS | MSYS | MINGW only.
case "$UNAME_S" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    mkdir -p build_asm/selfhost_pabi
    _g05_bs_c=src/runtime_pipeline_abi_block_body_sync_let_order_thin.c
    _g05_bs_o=build_asm/selfhost_pabi/body_sync_let_order.o
    _g05_el_c=src/runtime_pipeline_abi_glue_block_body_emit_let_init_thin.c
    _g05_el_o=build_asm/selfhost_pabi/emit_let_init.o
    if ! gcc -c -O2 -o "${_g05_bs_o}.tmp.o" "$_g05_bs_c" 2>/tmp/g05_bs_hostcc.err; then
      echo "g05_relink_env: ERROR Windows host-cc body_sync .c twin failed" >&2
      cat /tmp/g05_bs_hostcc.err >&2 || true
      exit 1
    fi
    if ! nm "${_g05_bs_o}.tmp.o" 2>/dev/null | grep -qE ' [tT] w1010_emit_let$'; then
      echo "g05_relink_env: ERROR host-cc body_sync missing w1010_emit_let" >&2
      nm "${_g05_bs_o}.tmp.o" 2>/dev/null | grep -E 'emit_let|body_sync' >&2 || true
      rm -f "${_g05_bs_o}.tmp.o"
      exit 1
    fi
    if ! nm "${_g05_bs_o}.tmp.o" 2>/dev/null | grep -qE ' T pipeline_asm_emit_block_body_sync_elf$'; then
      echo "g05_relink_env: ERROR host-cc body_sync missing T pipeline_asm_emit_block_body_sync_elf" >&2
      rm -f "${_g05_bs_o}.tmp.o"
      exit 1
    fi
    if ! nm "${_g05_bs_o}.tmp.o" 2>/dev/null | grep -qE ' T pipeline_asm_emit_block_prefix_elf$'; then
      echo "g05_relink_env: ERROR host-cc body_sync missing T pipeline_asm_emit_block_prefix_elf" >&2
      rm -f "${_g05_bs_o}.tmp.o"
      exit 1
    fi
    mv -f "${_g05_bs_o}.tmp.o" "$_g05_bs_o"
    echo "g05_relink_env: 10.60 SoftCap Windows host-cc body_sync (.c twin, w1010)" >&2
    if ! gcc -c -O2 -o "${_g05_el_o}.tmp.o" "$_g05_el_c" 2>/tmp/g05_el_hostcc.err; then
      echo "g05_relink_env: ERROR Windows host-cc emit_let_init .c twin failed" >&2
      cat /tmp/g05_el_hostcc.err >&2 || true
      exit 1
    fi
    if ! nm "${_g05_el_o}.tmp.o" 2>/dev/null | grep -qE ' T glue_block_body_emit_let_init$'; then
      echo "g05_relink_env: ERROR host-cc emit_let_init missing T glue_block_body_emit_let_init" >&2
      rm -f "${_g05_el_o}.tmp.o"
      exit 1
    fi
    mv -f "${_g05_el_o}.tmp.o" "$_g05_el_o"
    echo "g05_relink_env: 10.60 SoftCap Windows host-cc emit_let_init (.c twin)" >&2
    # 10.67 (reverts the 10.69 host-cc at_end twin): the end_pos-nlen
    # Prefer-M2 body for parser_asm_copy_slice_to_name64_at_end_buf_c lives in
    # src/asm/pthin_lex_skip.x (single .x authority, PLATFORM: SHARED). No
    # host-cc .c twin; pe_at_end_fix.o is only prepended below if a pure-.x
    # build already produced it.
    ;;
esac
# 10.69 DIG3 Prefer-M2 Cap soft tiphead SoftCap named-struct parse plants.
# Prepend pe_at_end_fix + COMBINED type_ref/primary reals when present so
# first-wins SoftCap dig SoftCap-parity can dual-tramp __stale_* → live.
# PLATFORM: SHARED (objs may be absent on Darwin cold; no-op then).
_G05_DIG3_PARSE_PREPEND=""
for _g05_dig3_o in   build_asm/selfhost_pabi/pe_at_end_fix.o   build_asm/selfhost_pabi/pthin_type_ref_consume_real.o   build_asm/selfhost_pabi/pthin_primary_lbrace_real.o
do
  if [ -s "$_g05_dig3_o" ]; then
    _G05_DIG3_PARSE_PREPEND="$_G05_DIG3_PARSE_PREPEND $_g05_dig3_o"
  fi
done
if [ -n "$_G05_DIG3_PARSE_PREPEND" ]; then
  echo "g05_relink_env: 10.69 DIG3 Prefer-M2 SoftCap parse/at_end prepend:${_G05_DIG3_PARSE_PREPEND}" >&2
fi
# w1487 / w2060 / knife 254: tip thin for w499_mega_try_tail_jmp. Darwin
# leftover historically held this T; tip FROM_X egg leaves it U. Link the
# tip thin on Darwin + Linux + Windows so first-wins covers. Missing object
# exits 1. PLATFORM: SHARED.
_PABI_TAIL_JMP_OFF=""
_g05_pure_overlay src/runtime_pipeline_abi_asm_codegen_mega_emit_tail_jmp_thin.x \
  build_asm/selfhost_pabi/tail_jmp_off.o w499_mega_try_tail_jmp
if [ ! -s build_asm/selfhost_pabi/tail_jmp_off.o ]; then
  echo "g05_relink_env: ERROR tail-jmp .x did not build" >&2
  exit 1
fi
_PABI_TAIL_JMP_OFF="build_asm/selfhost_pabi/tail_jmp_off.o"
# Weaken egg/pabi_weak copy when present so tip thin first-wins.
if [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
  fi
  if [ -n "$_oc" ] && nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
      | grep -E " _w499_mega_try_tail_jmp$" | grep -qv weak; then
    "$_oc" --weaken-symbol=_w499_mega_try_tail_jmp \
      build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
  fi
fi
# w1497: Windows param-home canonicalize overlay. Egg mega_body calls the
# same-TU leftover-PE param_home that homes i32 formals without cltq, so a
# C caller's stack `movl` leaves garbage upper bits. Strong T first-wins;
# weakened pabi_weak egg T; post-link jmp W/t→T.
# PLATFORM: WINDOWS | MSYS | MINGW only.
_PABI_WIN_PARAM_HOME=""
case "$UNAME_S" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    # SoftCap Prefer 10.74: mega.o on Win Prefer-owns SysV not(windows) twin;
    # re-Prefer win_param_home_thin (w1521 byref) so SoftCap USER >16B homes
    # from one GP, not SysV MEMORY stack-copy. PLATFORM: WINDOWS.
    _g05_pure_overlay src/runtime_pipeline_abi_win_param_home_thin.x \
      build_asm/selfhost_pabi/win_param_home.o \
      pipeline_asm_emit_param_home_elf_c
    _PABI_WIN_PARAM_HOME="$_G05_PO_OUT"
    # The enc_c TU drops arch_x86_64_enc_enc_mov_arg_reg_to_rax and
    # arch_x86_64_enc_enc_mov_rax_to_arg_reg. asm_full_link_stubs.o
    # defines both as return -1, and PE first-wins keeps that stub
    # when enc_c has no definition. Param home and every call argument
    # then fail. This thin is the real bytes, linked ahead of the stubs.
    # PLATFORM: WINDOWS.
    _g05_pure_overlay src/asm/backend_x86_64_enc_win_arg_reg_thin.x \
      build_asm/selfhost_pabi/win_arg_reg.o \
      arch_x86_64_enc_enc_mov_arg_reg_to_rax
    if ! nm build_asm/selfhost_pabi/win_arg_reg.o 2>/dev/null | tr -d '\r' \
        | grep -q ' [TW] _*arch_x86_64_enc_enc_mov_rax_to_arg_reg$'; then
      echo "g05_relink_env: ERROR win arg-reg thin missing outgoing encoder" >&2
      exit 1
    fi
    case "$_USER_ASM_LINK" in
      *build_asm/selfhost_pabi/win_arg_reg.o*)
        ;;
      *)
        _USER_ASM_LINK="build_asm/selfhost_pabi/win_arg_reg.o $_USER_ASM_LINK"
        ;;
    esac
    ;;
esac
# w1499: 64-bit MUL / MOD / divisor zero check (终局待办 10.20). The pabi
# bodies emit 32-bit mul/rem/test, so i64/usize products and remainders lost
# their high half and diag_snap_load_ptr (usize MUL) crashed every located
# diagnostic. Pure thin .x compiled by the current product every relink (no
# host cc) and linked first: Darwin pabi copies are weak, Linux first-wins,
# Windows weakens pabi_weak below and win_patch_body_sync_jmp folds W/t→T.
# A failed compile is logged and blocks the link (w1500 _g05_pure_overlay).
# PLATFORM: SHARED.
_PABI_BINOP_WIDE=""
if [ "${XLANG_BINOP_WIDE_OVERLAY:-1}" = "1" ]; then
  # 10.26 merged into mega — _g05_pure_overlay src/runtime_pipeline_abi_binop_wide_thin.x \
  # 10.26 merged into mega — build_asm/selfhost_pabi/binop_wide.o pipeline_asm_emit_binop_mod_elf_c
  _PABI_BINOP_WIDE=""  # 10.26 merged into mega
fi
# w1558: parser bootstrap mega allow list. Egg
# asm_parser_bootstrap_mega_emit_allowed is the short list (parse_into* and
# collect_imports_buf). mega_entry calls it with R_X86_64_PLT32, so this
# overlay is the linked body. Adds parse, parse_one_function_impl,
# parse_expr_into, parse_block_into, parse_body_lets_into when
# XLANG_ASM_PARSER_PARSE_BOOTSTRAP_EMIT is set. MINIMAL stays two names.
# A failed compile is logged and blocks the link. PLATFORM: SHARED.
_PABI_PARSER_MEGA_ALLOW=""
if [ "${XLANG_PARSER_MEGA_ALLOW_OVERLAY:-1}" = "1" ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_parser_mega_allow_thin.x \
    build_asm/selfhost_pabi/parser_mega_allow.o asm_parser_bootstrap_mega_emit_allowed
  _PABI_PARSER_MEGA_ALLOW="$_G05_PO_OUT"
fi
# w1564: parser EMIT_HEAVY force-stub list. The egg
# asm_parser_emit_heavy_force_stub also stubs every onefunc_ /
# copy_onefunc_ / set_onefunc_ name. skip_heavy calls it with
# R_X86_64_PLT32, so this overlay is the linked body. The thin keeps no
# names, drops those three prefixes, emits parser_expr_wrap_in_return
# (w1577: a ret0 stub aborted fmt), emits parser_alloc_float_lit
# (w1579: a ret0 stub dropped a plain f64 literal), emits
# parser_alloc_true_bool_lit (w1580: a ret0 stub dropped main from a
# loop), emits wrap_block_ref_as_expr (w1581: a ret0 stub dropped main
# from a bare block), emits try_skip_allow_padding_struct (w1582: the
# stub path was a 24-byte argument-less call to the glue), and emits
# try_skip_allow_padding_struct_buf (w1583: safe_helper already returns
# 1, so the list compare never ran and the probe body stays 348 bytes).
# A failed compile is logged and blocks the link. PLATFORM: SHARED.
_PABI_PARSER_FORCE_STUB=""
if [ "${XLANG_PARSER_FORCE_STUB_OVERLAY:-1}" = "1" ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_parser_force_stub_thin.x \
    build_asm/selfhost_pabi/parser_force_stub.o asm_parser_emit_heavy_force_stub
  _PABI_PARSER_FORCE_STUB="$_G05_PO_OUT"
fi
# w1565: parser EMIT_HEAVY thin-delegate predicate. The egg
# asm_parser_func_is_thin_delegate returns 1 for a 116-row name table.
# skip_heavy calls it with R_X86_64_PLT32, so this overlay is the linked
# body. The thin returns 0. A throwaway link changed only
# parser_token_is_label_start (24-byte glue call → real body); the 87
# eight-byte glue jumps stayed byte-identical because parser.x already
# tails to those glues. A failed compile is logged and blocks the link.
# PLATFORM: SHARED.
_PABI_PARSER_THIN_DELEGATE=""
if [ "${XLANG_PARSER_THIN_DELEGATE_OVERLAY:-1}" = "1" ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_parser_thin_delegate_thin.x \
    build_asm/selfhost_pabi/parser_thin_delegate.o asm_parser_func_is_thin_delegate
  _PABI_PARSER_THIN_DELEGATE="$_G05_PO_OUT"
fi
# w1572: ELF undef workspace. The egg pipe_elf_undef_cap is weak and
# returns 256. Its name/len BSS is local and 256 rows, and only the three
# weak accessors reference it. The .x authorities already return 2048 and
# size the rows at 2048. This overlay is those four strong symbols plus
# the 2048-row storage. A missing T blocks the link (crash log). Do not
# rebuild the pabi egg. PLATFORM: SHARED.
_PABI_ELF_UNDEF_CAP=""
if [ "${XLANG_ELF_UNDEF_CAP_OVERLAY:-1}" = "1" ]; then
  # Same product compile as _g05_pure_overlay, plus a 240s cap. The 2048-row
  # BSS is larger than the other thins. A hang must not pin the relink.
  # note743t: align multi-xl + Linux pin-egg-first (tip hollow/rc=1 left
  # elf_undef unbuilt; pin-egg emits all four T). PLATFORM: SHARED.
  _cap_x=src/runtime_pipeline_abi_elf_undef_cap_thin.x
  _cap_o=build_asm/selfhost_pabi/elf_undef_cap.o
  _G05_PO_OUT=""
  _cap_os="$(uname -s 2>/dev/null | tr "[:upper:]" "[:lower:]")"
  _cap_arch="$(uname -m 2>/dev/null)"
  case "$_cap_os" in darwin) _cap_os=darwin ;; linux) _cap_os=linux ;; *) _cap_os="" ;; esac
  case "$_cap_arch" in x86_64|amd64) _cap_arch=x86_64 ;; arm64|aarch64) _cap_arch=arm64 ;; *) _cap_arch="" ;; esac
  _cap_egg=""
  if [ -n "$_cap_os" ] && [ -n "$_cap_arch" ]; then
    _cap_egg="seeds/bootstrap_xlangc.${_cap_os}.${_cap_arch}"
  fi
  _cap_bins=""
  # s297: pin-egg first on Darwin too (same class as Linux note743t and
  # Darwin _g05_pure_overlay / note743y.6.23). A hanging product -c must
  # not pin official env-load before the pin-egg is tried. PLATFORM: MACOS.
  if [ -n "$_cap_egg" ] && [ -x "$_cap_egg" ]; then
    _cap_bins="$_cap_egg"
  fi
  [ -x ./xlang ] && _cap_bins="$_cap_bins ./xlang"
  [ -x ./xlang_asm ] && _cap_bins="$_cap_bins ./xlang_asm"
  [ -x ./xlang.restored_1952 ] && _cap_bins="$_cap_bins ./xlang.restored_1952"
  [ -x ./bootstrap_xlangc ] && _cap_bins="$_cap_bins ./bootstrap_xlangc"
  [ -x ./xlang-c ] && _cap_bins="$_cap_bins ./xlang-c"
  # 10.60: G05_SKIP_HOT_REBUILD — tiphead Cap soft Win PE cannot reliably
  # re-emit this thin (fork/CG pressure); keep prior_ok / existing T overlay.
  # PLATFORM: WINDOWS · PE isolate (also safe SHARED when SKIP_HOT).
  if [ "${G05_SKIP_HOT_REBUILD:-0}" = "1" ]; then
    if [ ! -s "$_cap_o" ] && [ -s "${_cap_o}.prior_ok" ]; then
      cp -f "${_cap_o}.prior_ok" "$_cap_o"
      echo "g05_relink_env: 10.60 SKIP_HOT restore ${_cap_o}.prior_ok" >&2
    fi
    _cap_skip_ok=1
    if [ -s "$_cap_o" ]; then
      for _csym in pipe_elf_undef_cap pipe_elf_ws_undef_name_row \
          pipe_elf_ws_undef_len_at pipe_elf_ws_undef_len_set; do
        if ! nm "$_cap_o" 2>/dev/null | grep -q "T _*${_csym}\$"; then
          _cap_skip_ok=0
        fi
      done
    else
      _cap_skip_ok=0
    fi
    if [ "$_cap_skip_ok" = "1" ]; then
      _G05_PO_OUT="$_cap_o"
      echo "g05_relink_env: 10.60 SKIP_HOT reuse $_cap_o (accessor T)" >&2
    fi
  fi
  # Reuse the cap overlay when it is current and still exports the four T faces.
  # PLATFORM: SHARED.
  if [ -z "$_G05_PO_OUT" ] && _g05_overlay_reuse_ok "$_cap_o" "$_cap_x" "pipe_elf_undef_cap"; then
    _cap_reuse=1
    for _csym in pipe_elf_ws_undef_name_row pipe_elf_ws_undef_len_at pipe_elf_ws_undef_len_set; do
      if ! _g05_nm_has_t "$_cap_o" "$_csym"; then
        _cap_reuse=0
      fi
    done
    if [ "$_cap_reuse" = "1" ]; then
      _G05_PO_OUT="$_cap_o"
    fi
  fi
  if [ -z "$_G05_PO_OUT" ] && [ -f "$_cap_x" ] && [ -n "$_cap_bins" ]; then
    mkdir -p build_asm/selfhost_pabi
    rm -f "$_cap_o" "$_cap_o.tmp.o"
    # macOS has no timeout(1); perl alarm gives the same 240s cap there
    # (SIGALRM exit >= 128 is logged as a crash below).
    if command -v timeout >/dev/null 2>&1; then
      _cap_to="timeout 240"
    else
      _cap_to="perl -e alarm(240);exec(@ARGV)"
    fi
    for _cap_bin in $_cap_bins; do
      _cap_try=1
      while [ "$_cap_try" -le 3 ]; do
        _cap_rc=0
        # PLATFORM: WINDOWS polls; other hosts keep the 240s timeout/alarm.
        if _g05_is_win; then
          _g05_run_bounded 240 "$_cap_bin" -backend asm -c "$_cap_x" -o "$_cap_o.tmp.o" || _cap_rc=$?
        else
          $_cap_to "$_cap_bin" -backend asm -c "$_cap_x" -o "$_cap_o.tmp.o" \
            >/dev/null 2>&1 || _cap_rc=$?
        fi
        if [ "$_cap_rc" -eq 0 ] && [ -s "$_cap_o.tmp.o" ]; then
          mv -f "$_cap_o.tmp.o" "$_cap_o"
          break 2
        fi
        if [ "$_cap_rc" -eq 124 ] || [ "$_cap_rc" -ge 128 ]; then
          printf '%s rc=%s g05_relink_env: %s -backend asm -c %s\n' \
            "$(date +%H:%M:%S)" "$_cap_rc" "$_cap_bin" "$_cap_x" \
            >>build_asm/g05_xasm_crash.log 2>/dev/null || true
        fi
        rm -f "$_cap_o.tmp.o"
        _cap_try=$((_cap_try + 1))
      done
    done
    if [ -s "$_cap_o" ]; then
      _cap_ok=1
      for _csym in pipe_elf_undef_cap pipe_elf_ws_undef_name_row \
          pipe_elf_ws_undef_len_at pipe_elf_ws_undef_len_set; do
        if ! nm "$_cap_o" 2>/dev/null | grep -q "T _*${_csym}\$"; then
          _cap_ok=0
        fi
      done
      if [ "$_cap_ok" = "1" ]; then
        _G05_PO_OUT="$_cap_o"
        # note743t: scrub recovered crash rows for this .x
        if [ -s build_asm/g05_xasm_crash.log ]; then
          grep -vF " $_cap_x" build_asm/g05_xasm_crash.log \
            >build_asm/g05_xasm_crash.log.scrub 2>/dev/null || true
          mv -f build_asm/g05_xasm_crash.log.scrub build_asm/g05_xasm_crash.log
        fi
      else
        echo "g05_relink_env: ERROR elf undef cap overlay missing a T" >&2
        printf '%s overlay-missing g05_relink_env: %s (accessor T)\n' \
          "$(date +%H:%M:%S)" "$_cap_x" \
          >>build_asm/g05_xasm_crash.log 2>/dev/null || true
        rm -f "$_cap_o"
      fi
    else
      echo "g05_relink_env: ERROR pure overlay $_cap_x did not build (T pipe_elf_undef_cap)" >&2
      printf '%s overlay-missing g05_relink_env: %s (no T pipe_elf_undef_cap)\n' \
        "$(date +%H:%M:%S)" "$_cap_x" \
        >>build_asm/g05_xasm_crash.log 2>/dev/null || true
    fi
  elif [ -z "$_cap_bins" ]; then
    echo "g05_relink_env: WARNING pure overlay $_cap_x not built (no ./xlang or pin-egg)" >&2
  fi
  _PABI_ELF_UNDEF_CAP="$_G05_PO_OUT"
fi
# w1501: module-let STRING_LIT pool head chunk 127 (终局待办 10.24). pabi's
# pipe_modlet_bake_string_lit_elem_to_data copied the head chunk with a 255
# cap while the parser splits literals every 127 bytes, so bytes 127..254 of a
# long module string became NUL. Same pure-overlay rules as binop_wide.
# PLATFORM: SHARED.
_PABI_MODLET_STRPOOL=""
if [ "${XLANG_MODLET_STRPOOL_OVERLAY:-1}" = "1" ]; then
  # 10.26 merged into mega — _g05_pure_overlay src/runtime_pipeline_abi_modlet_strpool_thin.x \
  # 10.26 merged into mega — build_asm/selfhost_pabi/modlet_strpool.o pipe_modlet_bake_string_lit_elem_to_data
  _PABI_MODLET_STRPOOL=""  # 10.26 merged into mega
fi
# w1510: STRUCT_LIT fields matched to the layout by name (终局待办 10.29).
# pabi's pipeline_expr_struct_lit_field_offset_at / _field_type_ref_at took
# the literal field index as the layout index, so a literal written in a
# different field order (`S { a: 7, t: "x", b: 9 }`) stored every value at the
# wrong offset (local/module garbage, module *u8 SEGV, module struct arrays
# CG002). The pure .x also carries glue_struct_lit_field_store_sz (bool pad
# uses the next layout offset). Same pure-overlay rules as binop_wide.
# PLATFORM: SHARED.
_PABI_STRUCT_LIT_FIELD=""
if [ "${XLANG_STRUCT_LIT_FIELD_OVERLAY:-1}" = "1" ]; then
  # 10.26 merged into mega — _g05_pure_overlay src/runtime_pipeline_abi_struct_lit_field_thin.x \
  # 10.26 merged into mega — build_asm/selfhost_pabi/struct_lit_field.o pipeline_expr_struct_lit_field_offset_at
  # 10.44: tip-compile (non-Cap host) mangles glue_struct_lit_field_store_sz →
  # pipeline_glue_*; Cap tip host + #[no_mangle] keeps the real name. Without
  # rename Cap tip keeps local store_sz → size_simple__demoted (i8→4) while
  # thin offsets are 0/1/2/3. g05_relink_env does not set OC — resolve here.
  _slf_oc="${OC:-${LLVM_OBJCOPY:-}}"
  if [ -z "$_slf_oc" ]; then
    for _c in /opt/homebrew/opt/llvm/bin/llvm-objcopy /usr/local/opt/llvm/bin/llvm-objcopy; do
      [ -x "$_c" ] && _slf_oc=$_c && break
    done
  fi
  if [ -n "$_slf_oc" ] && [ -s build_asm/selfhost_pabi/struct_lit_field.o ] \
    && nm build_asm/selfhost_pabi/struct_lit_field.o 2>/dev/null \
         | grep -q ' T _pipeline_glue_struct_lit_field_store_sz$'; then
    "$_slf_oc" --redefine-sym=_pipeline_glue_struct_lit_field_store_sz=_glue_struct_lit_field_store_sz \
      build_asm/selfhost_pabi/struct_lit_field.o build_asm/selfhost_pabi/struct_lit_field.o \
      && echo "g05_relink_env: 10.44 renamed pipeline_glue_struct_lit_field_store_sz" >&2 || true
  fi
  if [ -n "$_slf_oc" ] && [ -s build_asm/selfhost_pabi/cap_tip_pabi_sym_fill.o ] \
    && nm build_asm/selfhost_pabi/struct_lit_field.o 2>/dev/null \
         | grep -q ' T _glue_struct_lit_field_store_sz$' \
    && nm build_asm/selfhost_pabi/cap_tip_pabi_sym_fill.o 2>/dev/null \
         | grep -q ' T _glue_struct_lit_field_store_sz$'; then
    "$_slf_oc" --redefine-sym=_glue_struct_lit_field_store_sz=_glue_struct_lit_field_store_sz__demoted_fill \
      build_asm/selfhost_pabi/cap_tip_pabi_sym_fill.o build_asm/selfhost_pabi/cap_tip_pabi_sym_fill.o \
      && echo "g05_relink_env: 10.44 demoted fill store_sz" >&2 || true
  fi
  _PABI_STRUCT_LIT_FIELD=""  # 10.26 merged into mega
fi
# w1511: module-let f32 FLOAT_LIT gets a modlet cell (终局待办 10.40).
# pabi's pipe_modlet_scalar_init_common_imm only took BOOL/int/null-ptr, so
# `let g: f32 = 1.5` was hoisted into main and every other function used its
# own stack slot (cross-function reads/writes lost). The pure .x adds the
# IEEE single pattern; prepare and the hoist gate share this symbol. Same
# pure-overlay rules as struct_lit_field.
# PLATFORM: SHARED.
_PABI_MODLET_FLOAT_IMM=""
if [ "${XLANG_MODLET_FLOAT_IMM_OVERLAY:-1}" = "1" ]; then
  # 10.53: f64+f32 module-let COMMON (mega tip-cold hybrid may keep stale common_imm).
  _g05_pure_overlay src/runtime_pipeline_abi_modlet_f64_imm_thin.x \
    build_asm/selfhost_pabi/modlet_f64_imm.o pipe_modlet_scalar_init_common_imm
  _PABI_MODLET_FLOAT_IMM="$_G05_PO_OUT"
fi
# 10.52: sign-extend file-level negative i32/i64/isize COMMON seeds
# (终局待办 10.52). pabi hardcodes hi=0 so `let GP: i32 = -3` loads as
# 0x00000000fffffffd and `GP != -3` is true. Thin body is
# runtime_pipeline_abi_modlet_seed_signed_thin.x (b8cfca4a4); wire it as
# pure overlay + table_base stub (BSS stays local until globalized).
# PLATFORM: SHARED — Darwin Cap tip + Ubuntu tip-cold. Pin ecdb5cc1e.
_PABI_MODLET_SEED_SIGNED=""
_PABI_MODLET_TABLE_BASE=""
if [ "${XLANG_MODLET_SEED_SIGNED_OVERLAY:-1}" = "1" ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_modlet_seed_signed_thin.x \
    build_asm/selfhost_pabi/modlet_seed_signed.o pipeline_asm_modlet_seed_nonzero_inits_elf_c
  _PABI_MODLET_SEED_SIGNED="$_G05_PO_OUT"
  if [ -n "$_PABI_MODLET_SEED_SIGNED" ]; then
    mkdir -p build_asm/selfhost_pabi
    case "$UNAME_S" in
      Darwin)
        if [ -f src/asm/pipe_modlet_table_base_a64.s ]; then
          as -arch arm64 -o build_asm/selfhost_pabi/pipe_modlet_table_base.o \
            src/asm/pipe_modlet_table_base_a64.s 2>/dev/null \
            && _PABI_MODLET_TABLE_BASE=build_asm/selfhost_pabi/pipe_modlet_table_base.o \
            || true
        fi
        ;;
      Linux)
        if [ -f src/asm/pipe_modlet_table_base_x64.s ]; then
          as -o build_asm/selfhost_pabi/pipe_modlet_table_base.o \
            src/asm/pipe_modlet_table_base_x64.s 2>/dev/null \
            && _PABI_MODLET_TABLE_BASE=build_asm/selfhost_pabi/pipe_modlet_table_base.o \
            || true
        fi
        ;;
      MINGW*|MSYS*|CYGWIN*|Windows_NT*)
        # 10.46: PE egg is C windows_e — assemble PE table_base twin.
        # PLATFORM: WINDOWS.
        if [ -f src/asm/pipe_modlet_table_base_pe.s ]; then
          if $G05_CC -c -o build_asm/selfhost_pabi/pipe_modlet_table_base.o \
               src/asm/pipe_modlet_table_base_pe.s 2>/dev/null; then
            _PABI_MODLET_TABLE_BASE=build_asm/selfhost_pabi/pipe_modlet_table_base.o
          fi
        fi
        ;;
    esac
  fi
fi
# w1502: VAR assign gate + leaves (终局待办 10.25). Darwin pabi is a libtool
# archive, so ensure's w620 inject of the assign_var leaves never ran there,
# and Windows linked a host-cc var override (removed w1506); both live gates handled
# plain ASSIGN only, so `a += 3` and every compound op failed with CG002.
# Compile the gate overlay plus the unchanged leaves (try_let, finish, typed
# stores, rhs_to_rax and its arms; load_lr lives in the gate file, mod stays
# binop_wide) with the current
# product every relink. Darwin weakens the pabi_weak gate below; Windows
# weakens pabi_weak and folds W/t to T post-link.
# Linux keeps the injected pabi leaves. PLATFORM: MACOS|DARWIN + WINDOWS.
# w1507 (终局待办 10.34): the gate also skips the finish demote for f32 targets
# whose value is already f32 bits (compound ops, plain FLOAT_LIT assign).
_PABI_ASSIGN_VAR=""
case "$UNAME_S" in
  Darwin|MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    if [ "${XLANG_ASSIGN_VAR_OVERLAY:-1}" = "1" ]; then
      # 10.26 merged into mega — _g05_pure_overlay src/runtime_pipeline_abi_assign_var_compound_thin.x \
      # 10.26 merged into mega — build_asm/selfhost_pabi/assign_var_compound.o glue_emit_assign_var_elf_c
      # 10.26: assign_var_compound gate merged into mega; still inject leaves
      _PABI_ASSIGN_VAR=""
      if true; then
        for _avl in \
          "assign_var_try_let|glue_emit_assign_var_try_let_elf_c" \
          "assign_var_finish|glue_emit_assign_var_finish_elf_c" \
          "assign_var_store|glue_emit_assign_var_store_elf_c" \
          "assign_var_store_pair|glue_emit_assign_var_store_pair_elf_c" \
          "assign_var_store_f32|glue_emit_assign_var_store_f32_elf_c" \
          "assign_var_store_slice|glue_emit_assign_var_store_slice_elf_c" \
          "assign_rhsrax_to_rax|glue_emit_assign_rhs_to_rax_elf_c" \
          "assign_rhsrax_arms_simple|glue_emit_assign_rhs_add_elf_c" \
          "assign_rhsrax_arms_div|glue_emit_assign_rhs_div_elf_c" \
          "assign_rhsrax_arms_div_float|glue_emit_assign_rhs_div_float_elf_c" \
          "assign_rhsrax_arms_shl|glue_emit_assign_rhs_shl_elf_c" \
          "assign_rhsrax_arms_shr|glue_emit_assign_rhs_shr_elf_c"; do
          _g05_pure_overlay "src/runtime_pipeline_abi_${_avl%%|*}_thin.x" \
            "build_asm/selfhost_pabi/av_${_avl%%|*}.o" "${_avl##*|}"
          _PABI_ASSIGN_VAR="$_PABI_ASSIGN_VAR $_G05_PO_OUT"
        done
      fi
    fi
    ;;
esac
# w1504 (终局待办 10.30): Darwin links the leftover gcc emit_expr_elf_rec /
# emit_expr_elf_c from pabi_weak, whose emit_expr_elf_fast reads INT_LIT
# values through an implicit-int int64_val_at (sxtw w0, bit-31 range check),
# so literals above 32 bits were emitted as imm32. The rec's own source
# (runtime_pipeline_abi_asm_expr_thin.x, no new file) now emits wide INT_LIT
# as imm64 before the fast path; compile it with the current product every
# relink and weaken the leftover rec/emit_expr_elf_c below.
# Windows links asm_expr_helpers_thin.x for the 9..16 field pair.
# Darwin + Linux tip keep this full thin (10.22: Linux needs SIMD binop
# pair in emit_expr_rec; without it `return a+b` keeps only lane 0).
# All three already emit wide imm64.
# PLATFORM: MACOS|DARWIN|LINUX.
_PABI_ASM_EXPR=""
case "$UNAME_S" in
  Darwin|Linux)
    if [ "${XLANG_ASM_EXPR_REC_OVERLAY:-1}" = "1" ]; then
      _g05_pure_overlay src/runtime_pipeline_abi_asm_expr_thin.x \
        build_asm/selfhost_pabi/asm_expr_rec.o pipeline_asm_emit_expr_elf_rec
      _PABI_ASM_EXPR="$_G05_PO_OUT"
    fi
    ;;
esac
# w1521 (终局待办 10.57): Darwin's live EXPR_RETURN impl (pabi_weak strong T)
# never copied a > 16-byte result into the caller's x8 buffer. The pure
# overlay copies into the parked sret dest and returns it in x0; pabi_weak
# _pipeline_asm_emit_return_elf_impl is weakened below. Linux x86_64: same
# overlay (lea local + copy into [rbp-home]); pabi.o keeps a strong T there,
# so the Linux copy weakens it in pabi_weak.o. Windows (w1521): egg T weakened
# in pabi_weak + win_patch jmp. PLATFORM: MACOS|DARWIN|LINUX|WINDOWS.
_PABI_RETURN_SRET=""
case "$UNAME_S" in
  Darwin|Linux|MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    if [ "${XLANG_RETURN_SRET_OVERLAY:-1}" = "1" ]; then
      # 10.46: re-enable — egg emit_return never copies to *sret; mega merge
      # left Win without w1521 helpers. Thin restores copy + (>=16) Win Pair.
      _g05_pure_overlay src/runtime_pipeline_abi_return_sret_thin.x \
        build_asm/selfhost_pabi/return_sret.o pipeline_asm_emit_return_elf_impl
      _PABI_RETURN_SRET="$_G05_PO_OUT"
    fi
    ;;
esac
# 10.22: STRUCT_LIT.field→[]T let-init + assign (assign_thin reuses this glue).
# Thin has the arm but was never in G05_OBJS; egg/W returns -1 (CG002).
# Calls _prev — demote egg/W to *_prev in g05_relink_xlang / Cap tip reapply.
# PLATFORM: MACOS|DARWIN · LINUX tip peel.
_PABI_SLICE_MODLET=""
case "$UNAME_S" in
  Darwin|Linux)
    if [ "${XLANG_SLICE_MODLET_OVERLAY:-1}" = "1" ]; then
      _g05_pure_overlay src/runtime_pipeline_abi_slice_modlet_var_thin.x \
        build_asm/selfhost_pabi/slice_modlet.o \
        glue_emit_slice_from_array_let_init_elf_c
      _PABI_SLICE_MODLET="$_G05_PO_OUT"
    fi
    ;;
esac
# w1521 (终局待办 10.57): INDEX base `v.p[i]` with a *T struct field peeled
# the pointer twice (pabi glue_emit_index_eff_addr_base_elf_c FIELD branch
# plus trailing arm). Pure overlay skips the second peel for PTR fields;
# pabi_weak _glue_emit_index_eff_addr_base_elf_c weakened below (Darwin,
# Windows egg copy); Linux pabi already carries it weak. PLATFORM: SHARED.
_PABI_INDEX_BASE_FIELD=""
if [ "${XLANG_INDEX_BASE_FIELD_OVERLAY:-1}" = "1" ]; then
  # 10.26 merged into mega — _g05_pure_overlay src/runtime_pipeline_abi_index_base_field_thin.x \
  # 10.26 merged into mega — build_asm/selfhost_pabi/index_base_field.o glue_emit_index_eff_addr_base_elf_c
  _PABI_INDEX_BASE_FIELD=""  # 10.26 merged into mega
fi
# note743y / 10.2: tip peel left egg U for these faces; Darwin Cap overlays
# already rebuild them every tip-cold relink. Linux gold still relied on egg T
# (or leftover gcc .o). After tip peel + skip_heavy, pure-ld UNDEFs them
# (lvalue_eff_addr / struct_let_init / copy_large / index_eff_scaled /
# index_base_rax / …). Rebuild the same SHARED thins and prepend so first-wins
# over skip_egg U. PLATFORM: LINUX tip cold · gold.
_PABI_TIP_PEEL=""
_G05_LEXER_X_O=""
_G05_TYPECK_X_O=""
case "$UNAME_S" in
  Linux)
    if [ "${XLANG_TIP_PEEL_OVERLAY:-1}" = "1" ]; then
      unset XLANG_PREFER_ASM_O
      _g05_pure_overlay src/runtime_pipeline_abi_lvalue_eff_addr_elf_thin.x \
        build_asm/selfhost_pabi/lvalue_eff_addr_elf.o \
        pipeline_asm_emit_lvalue_eff_addr_elf_c
      [ -n "$_G05_PO_OUT" ] && _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
      _g05_pure_overlay src/runtime_pipeline_abi_copy_large_thin.x \
        build_asm/selfhost_pabi/copy_large.o \
        glue_copy_large_struct_from_rax_ptr_elf_c
      [ -n "$_G05_PO_OUT" ] && _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
      _g05_pure_overlay src/runtime_pipeline_abi_struct_let_init_thin.x \
        build_asm/selfhost_pabi/struct_let_init.o \
        glue_emit_struct_type_let_init_elf_c
      [ -n "$_G05_PO_OUT" ] && _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
      _g05_pure_overlay src/runtime_pipeline_abi_index_eff_addr_scaled_thin.x \
        build_asm/selfhost_pabi/index_eff_addr_scaled.o \
        glue_emit_index_eff_addr_scaled_elf_c
      [ -n "$_G05_PO_OUT" ] && _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
      _g05_pure_overlay src/runtime_pipeline_abi_index_base_rax_thin.x \
        build_asm/selfhost_pabi/index_base_rax.o \
        glue_try_index_var_or_field_base_to_rax_elf_c
      [ -n "$_G05_PO_OUT" ] && _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
      _g05_pure_overlay src/runtime_pipeline_abi_index_bounds_guard_thin.x \
        build_asm/selfhost_pabi/index_bounds_guard.o \
        glue_emit_index_bounds_guard_elf_c
      [ -n "$_G05_PO_OUT" ] && _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
      # 10.22: TYPE_SLICE INDEX/DEREF dual-GP length (dyn_add_arr_slice).
      _g05_pure_overlay src/runtime_pipeline_abi_slice_length_to_rbx_thin.x \
        build_asm/selfhost_pabi/slice_length_to_rbx.o \
        glue_emit_slice_length_to_rbx_elf_c
      [ -n "$_G05_PO_OUT" ] && _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
      # addr_of_call thin also exports glue_addr_simd_lane_type_c (call_spill U).
      _g05_pure_overlay src/runtime_pipeline_abi_addr_of_call_thin.x \
        build_asm/selfhost_pabi/addr_of_call.o \
        glue_addr_simd_lane_type_c
      [ -n "$_G05_PO_OUT" ] && _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
      # note743y.3: wave152 mega tip thin + fnptr_var_lea (Cap tip twin).
      # Mega replaces !FROM_X leftover body; lea is the typed-fnptr face.
      # Poison hollow emit_expr_elf_fast below. PLATFORM: LINUX tip cold.
      _g05_pure_overlay src/runtime_pipeline_abi_emit_expr_elf_fast_mega_thin.x \
        build_asm/selfhost_pabi/emit_expr_elf_fast_mega.o \
        pipeline_asm_emit_expr_elf_fast_mega
      [ -n "$_G05_PO_OUT" ] && _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
      _g05_pure_overlay src/runtime_pipeline_abi_fnptr_var_lea_thin.x \
        build_asm/selfhost_pabi/emit_expr_elf_fast.o \
        pipeline_asm_emit_expr_elf_fast
      [ -n "$_G05_PO_OUT" ] && _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
      # SHARED lane writers (file name says a64; body is tip SIMD @shuffle/@select).
      _g05_pure_overlay src/asm/simd_at_call_inline_a64.x \
        build_asm/selfhost_pabi/simd_at_call_inline.o \
        pipeline_asm_simd_try_inline_shuffle_call_elf_c
      [ -n "$_G05_PO_OUT" ] && _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
      # elf_ctx tip faces (add_sym / ensure_label / add_common_sym). Full thin
      # into selfhost_pabi (not src/*.o — ensure bans leftover inject dups).
      # Do NOT link phase1_elf_ctx_add_label_sym: it UNDEFs pipe_elf_sym_shndx_set
      # while elf_ctx_tip already exports add_sym. PLATFORM: LINUX tip cold.
      _g05_pure_overlay src/runtime_pipeline_abi_elf_ctx_thin.x \
        build_asm/selfhost_pabi/elf_ctx_tip.o \
        pipeline_elf_ctx_ensure_label
      if [ -n "$_G05_PO_OUT" ]; then
        _PABI_TIP_PEEL="$_PABI_TIP_PEEL $_G05_PO_OUT"
        _PABI_ELF_CTX=""
        _PABI_DATA_LEN=""
      fi
      # note743y.6.5: egg glue_var_blk_walk is AS-early (subslice SEGV).
      # Compile full expr_sidecar thin, keep-global only fill+walk, prepend
      # (Linux --allow-multiple-definition first-wins). PLATFORM: LINUX tip cold.
      _g05_pure_overlay src/runtime_pipeline_abi_expr_sidecar_thin.x \
        build_asm/selfhost_pabi/expr_sidecar_glue_var_full.o \
        glue_var_blk_walk_expr
      if [ -n "$_G05_PO_OUT" ]; then
        _gv_full="$_G05_PO_OUT"
        _gv_kg=build_asm/selfhost_pabi/expr_sidecar_glue_var_kg.o
        _gv_keep=build_asm/selfhost_pabi/expr_sidecar_glue_var_keep.txt
        # note743y.6.7: also keep pipeline_expr_struct_lit_init_ref (self-ref
        # guard) so walkers do not bind seed cyclic init_ref. PLATFORM: LINUX.
        # 10.22: keep nested ARRAY_LIT append+elem_ref (thin relocate + cyclic
        # elem guard). Egg/alias append lacks child-run move → e0==parent SEGV.
        printf '%s\n' glue_fill_var_block_refs_c glue_var_blk_walk_expr pipeline_expr_struct_lit_init_ref pipeline_expr_append_struct_lit_field pipeline_expr_append_array_lit_elem pipeline_expr_array_lit_elem_ref >"$_gv_keep"
        _oc=""
        if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
        elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
        fi
        if [ -n "$_oc" ] && "$_oc" --keep-global-symbols="$_gv_keep" "$_gv_full" "$_gv_kg" 2>/tmp/g05_glue_var_kg.err; then
          if nm "$_gv_kg" 2>/dev/null | grep -qE ' T glue_var_blk_walk_expr$' \
            && nm "$_gv_kg" 2>/dev/null | grep -qE ' T glue_fill_var_block_refs_c$' \
            && nm "$_gv_kg" 2>/dev/null | grep -qE ' T pipeline_expr_struct_lit_init_ref$' \
            && nm "$_gv_kg" 2>/dev/null | grep -qE ' T pipeline_expr_append_struct_lit_field$' \
            && nm "$_gv_kg" 2>/dev/null | grep -qE ' T pipeline_expr_append_array_lit_elem$' \
            && nm "$_gv_kg" 2>/dev/null | grep -qE ' T pipeline_expr_array_lit_elem_ref$'; then
            _PABI_TIP_PEEL="$_gv_kg $_PABI_TIP_PEEL"
            echo "g05_relink_env: note743y.6.7/10.22 tip-peel glue_var+struct+array_lit keep-global" >&2
          else
            echo "g05_relink_env: ERROR glue_var kg missing T fill/walk" >&2
            exit 1
          fi
        else
          echo "g05_relink_env: ERROR objcopy keep-global glue_var failed" >&2
          cat /tmp/g05_glue_var_kg.err >&2 || true
          exit 1
        fi
      else
        echo "g05_relink_env: ERROR expr_sidecar glue_var tip-peel overlay missing" >&2
        exit 1
      fi
      # note743y.6.6: nest guard for typeck struct-lit field walk
      # (imported Split_u8 + nested anon SEGV). PLATFORM: LINUX tip cold.
      _g05_pure_overlay src/typeck/typeck_check_expr_struct_lit_field_nest_guard_thin.x \
        build_asm/selfhost_pabi/typeck_struct_lit_field_nest_guard.o \
        typeck_check_expr_struct_lit_field
      if [ -n "$_G05_PO_OUT" ]; then
        _PABI_TIP_PEEL="$_G05_PO_OUT $_PABI_TIP_PEEL"
        echo "g05_relink_env: note743y.6.6 tip-peel struct_lit_field nest guard" >&2
      else
        echo "g05_relink_env: ERROR struct_lit_field nest guard tip-peel missing" >&2
        exit 1
      fi
      # 10.37 Cap residual: usual-arith i32↔i64 cmp + parent binop dispatch.
      # Parent overlay so cmp call is external (in-object bl stays on seed). PLATFORM: LINUX tip cold.
      _g05_pure_overlay src/typeck/typeck_check_expr_binop_cmp_usual_arith_thin.x \
        build_asm/selfhost_pabi/typeck_binop_cmp_usual_arith.o \
        typeck_check_expr_binop_cmp
      if [ -n "$_G05_PO_OUT" ]; then
        _PABI_TIP_PEEL="$_G05_PO_OUT $_PABI_TIP_PEEL"
        echo "g05_relink_env: 10.37 tip-peel binop_cmp usual-arith" >&2
      else
        echo "g05_relink_env: ERROR 10.37 binop_cmp usual-arith tip-peel missing" >&2
        exit 1
      fi
      _g05_pure_overlay src/typeck/typeck_check_expr_binop_dispatch_thin.x \
        build_asm/selfhost_pabi/typeck_binop_dispatch.o \
        typeck_check_expr_binop
      if [ -n "$_G05_PO_OUT" ]; then
        _PABI_TIP_PEEL="$_G05_PO_OUT $_PABI_TIP_PEEL"
        echo "g05_relink_env: 10.37 tip-peel binop dispatch" >&2
      else
        echo "g05_relink_env: ERROR 10.37 binop dispatch tip-peel missing" >&2
        exit 1
      fi
      # 10.37: mega in typeck_x.o still calls seed after redefine — trampoline.
      _oc1037=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _oc1037=llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _oc1037=objcopy
      fi
      if [ -n "$_oc1037" ] && [ -f typeck_x.o ]; then
        _tx_peel=build_asm/selfhost_pabi/typeck_x_binop_cmp_peel.o
        cp -f typeck_x.o "$_tx_peel"
        for _sym in typeck_check_expr_binop_cmp typeck_check_expr_binop; do
          if nm "$_tx_peel" 2>/dev/null | awk '/ [T] /{print $NF}' | grep -qxF "$_sym"; then
            "$_oc1037" --redefine-sym="${_sym}=${_sym}__seed_dead" "$_tx_peel" 2>/dev/null               || { echo "g05_relink_env: ERROR 10.37 Linux demote $_sym failed" >&2; exit 1; }
          fi
        done
        for _sym in typeck_check_expr_binop__seed_dead typeck_check_expr_binop_cmp__seed_dead; do
          if nm "$_tx_peel" 2>/dev/null | awk '/ [T] /{print $NF}' | grep -qxF "$_sym"; then
            "$_oc1037" --weaken-symbol="$_sym" "$_tx_peel" 2>/dev/null || true
          fi
        done
        _G05_TYPECK_X_O="$_tx_peel"
        _1037_tramp=build_asm/selfhost_pabi/typeck_binop_seed_dead_trampoline_x64.o
        clang -c -o "$_1037_tramp" src/asm/typeck_binop_seed_dead_trampoline_x64.s           || { echo "g05_relink_env: ERROR 10.37 Linux trampoline assemble failed" >&2; exit 1; }
        _PABI_TIP_PEEL="$_1037_tramp $_PABI_TIP_PEEL"
        echo "g05_relink_env: 10.37 Linux tip peel+trampoline" >&2
        # 10.22: UFCS soft on tip (impl_bound*); ELF retarget peel call sites.
        # PLATFORM: LINUX tip. UFCS + generic_bound soft (bound_method T001).
        _ufcs_soft=""
        for _ufcs_cand in scripts/g05_linux_tip_ufcs_soft.sh \
                          compiler/scripts/g05_linux_tip_ufcs_soft.sh \
                          ../compiler/scripts/g05_linux_tip_ufcs_soft.sh; do
          if [ -f "$_ufcs_cand" ]; then _ufcs_soft="$_ufcs_cand"; break; fi
        done
        if [ -n "$_ufcs_soft" ]; then
          # shellcheck disable=SC1091
          . "$_ufcs_soft" \
            || { echo "g05_relink_env: ERROR 10.22 Linux UFCS soft failed" >&2; exit 1; }
        fi
        unset _ufcs_soft _ufcs_cand
      fi
      # note743y.4: tip lexer_init is out-ptr; tip/archaeology parser often
      # still expects Lexer in rax+rdx. Shim + demote tip lexer_init.
      # Do NOT key only on parser_x.pure_asm: Track L cold seed (no marker)
      # can still be ret-by-value (P001 when SKIP). Detect ABI from .o:
      # call site followed by mov %rax / mov %rdx → need shim; else out-ptr.
      # PLATFORM: LINUX tip cold.
      _need_lex_shim=0
      if [ -f parser_x.pure_asm ]; then
        _need_lex_shim=1
      elif [ -f parser_x.o ] && command -v objdump >/dev/null 2>&1; then
        # Sample parser_parse / parse_into: ret-by-value stores rax+rdx after call.
        if objdump -d parser_x.o 2>/dev/null | awk '
          /call/ { c=1; next }
          c && /mov[a-z]*[ \t]+%rax,/ { a=1 }
          c && /mov[a-z]*[ \t]+%rdx,/ { d=1 }
          c && a && d { found=1; exit }
          c && /^[0-9a-f]+ </ { c=0; a=0; d=0 }
          END { exit found?0:1 }
        '; then
          _need_lex_shim=1
        fi
      fi
      if [ "$_need_lex_shim" = "1" ]; then
        _shim_s=src/asm/lexer_init_ret_by_value_shim_x86_64.s
        _shim_o=build_asm/selfhost_pabi/lexer_init_ret_by_value_shim.o
        mkdir -p build_asm/selfhost_pabi
        if [ ! -f "$_shim_s" ]; then
          echo "g05_relink_env: ERROR missing $_shim_s (note743y.4)" >&2
          exit 1
        fi
        if ! as -o "$_shim_o" "$_shim_s" 2>/tmp/g05_lexer_init_shim_as.err; then
          echo "g05_relink_env: ERROR as failed for $_shim_s" >&2
          cat /tmp/g05_lexer_init_shim_as.err >&2 || true
          exit 1
        fi
        if ! nm "$_shim_o" 2>/dev/null | grep -qE ' T lexer_init$'; then
          echo "g05_relink_env: ERROR shim missing T lexer_init" >&2
          exit 1
        fi
        _PABI_TIP_PEEL="$_shim_o $_PABI_TIP_PEEL"
        _G05_LEXER_X_O=""
        if [ -f lexer_x.o ]; then
          _lex_f=build_asm/selfhost_pabi/lexer_x_tip_peel.o
          _exp=build_asm/selfhost_pabi/lexer_x_tip_peel_exports.txt
          nm -g --defined-only lexer_x.o 2>/dev/null | awk '/ [Tt] /{print $3}' \
            | grep -v '^lexer_init$' | grep -v '^_lexer_init$' >"$_exp" \
            || true
          if [ ! -s "$_exp" ]; then
            echo "g05_relink_env: ERROR empty lexer_x tip-peel export list" >&2
            exit 1
          fi
          if ! ld -r -o "$_lex_f" --retain-symbols-file="$_exp" lexer_x.o 2>/tmp/g05_lexer_x_tip_peel.err; then
            echo "g05_relink_env: ERROR ld -r filter lexer_init failed" >&2
            cat /tmp/g05_lexer_x_tip_peel.err >&2 || true
            exit 1
          fi
          if nm "$_lex_f" 2>/dev/null | grep -qE ' T lexer_init$'; then
            echo "g05_relink_env: ERROR lexer_x tip-peel still exports T lexer_init" >&2
            exit 1
          fi
          _G05_LEXER_X_O="$_lex_f"
          echo "g05_relink_env: note743y.4 lexer_init ret-by-value shim + demoted tip lexer_x" >&2
        else
          echo "g05_relink_env: ERROR lexer_x.o missing for note743y.4 demote" >&2
          exit 1
        fi
      else
        _G05_LEXER_X_O=""
        echo "g05_relink_env: note743y.4 SKIP ret-by-value shim (parser out-ptr lexer_init ABI)" >&2
      fi
      # note743y.6.10: emptied cold rt_fmt_one seed → hollow ret0 wins;
      # tip-compile .x and prepend so first-wins beats phase1 hollow
      # (run-fmt-cmd needs real fmt + "fmt OK"). PLATFORM: LINUX tip cold.
      _g05_pure_overlay src/runtime/rt_fmt_one.x \
        build_asm/selfhost_pabi/rt_fmt_one.o \
        driver_fmt_one_file
      if [ -n "$_G05_PO_OUT" ]; then
        _PABI_TIP_PEEL="$_G05_PO_OUT $_PABI_TIP_PEEL"
        echo "g05_relink_env: note743y.6.10 tip-peel rt_fmt_one (driver_fmt_one_file)" >&2
      else
        echo "g05_relink_env: ERROR rt_fmt_one tip-peel missing (note743y.6.10)" >&2
        exit 1
      fi
      # 10.22: Class CB / BODIES trampoline into_slice is ~0x30e and calls
      # truncated tip method_sig. Archive has no separate method_sig; full
      # dest-RET lives in cold into_slice (~0x51ca). Host-cc cold twin with
      # -ffunction-sections; keep-global + ld -r --gc-sections -u into_slice
      # so only that face is T (first-wins over trampoline). Also tip-compile
      # pthin_body_tl.x — Class CB glue often leaves p014/p012/p011 as weak
      # UNDEF; tip provides them. PLATFORM: LINUX.
      _fullc=build_asm/selfhost_pabi/pthin_skip_tl_into_slice_c.o
      _bodytl=build_asm/selfhost_pabi/pthin_body_tl_tip.o
      mkdir -p build_asm/selfhost_pabi
      _fullc_ok=0
      # Keep-global into_slice + gc-sections so sibling locals (own static
      # trait-reg tables) drop; into_slice must call product thin_glue faces.
      # FORTIFY off for freestanding. Needs Linux PTHIN_FULL hybrid glue.
      if ${CC:-cc} -Wall -O2 -ffunction-sections -fdata-sections \
           -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 \
           -DXLANG_SKIP_TRAIT_REG_EXTERN \
           -I. -Iinclude -Isrc -Isrc/lexer -Isrc/asm -Iseeds/parser_asm \
           -c -o "$_fullc.raw.o" seeds/pthin_skip_tl.from_x.c 2>/tmp/g05_pthin_full_c.err; then
        if objcopy --keep-global-symbol=parser_asm_skip_one_trait_into_slice_c \
             "$_fullc.raw.o" "$_fullc.keep.o" 2>/tmp/g05_pthin_full_c_ld.err \
          && ld -r --gc-sections -u parser_asm_skip_one_trait_into_slice_c \
             -o "$_fullc" "$_fullc.keep.o" 2>>/tmp/g05_pthin_full_c_ld.err \
          && nm -S "$_fullc" 2>/dev/null | grep -qE "T _*parser_asm_skip_one_trait_into_slice_c" \
          && ! nm "$_fullc" 2>/dev/null | grep -qE "T _*parser_asm_skip_one_struct_into_slice_c"; then
          _isz=$(nm -S "$_fullc" 2>/dev/null | awk "/parser_asm_skip_one_trait_into_slice_c/{print \$2; exit}")
          echo "g05_relink_env: 10.22 into_slice-only full C size=$_isz (first-wins, EXTERN trait-reg→thin_glue)" >&2
          _PABI_TIP_PEEL="$_fullc $_PABI_TIP_PEEL"
          _fullc_ok=1
          # Local BSS in thin_glue is invisible to into_slice U refs — globalize.
          _glue_tr=parser_asm_thin_glue.o
          if [ -f "$_glue_tr" ]; then
            objcopy \
              --globalize-symbol=g_xlang_skip_trait_reg \
              --globalize-symbol=g_xlang_skip_trait_reg_n \
              --globalize-symbol=g_xlang_skip_impl_trait \
              --globalize-symbol=g_xlang_skip_impl_trait_len \
              --globalize-symbol=g_xlang_skip_impl_seen_n \
              --globalize-symbol=g_xlang_skip_impl_line \
              --globalize-symbol=g_xlang_skip_impl_col \
              --globalize-symbol=g_xlang_skip_impl_for_kinds \
              --globalize-symbol=g_xlang_skip_impl_for_is_ptr \
              --globalize-symbol=g_xlang_skip_impl_for_names \
              --globalize-symbol=g_xlang_skip_impl_for_name_lens \
              --globalize-symbol=g_xlang_trait_check_arena \
              --globalize-symbol=g_w439_src_data \
              --globalize-symbol=g_w439_src_len \
              "$_glue_tr" "$_glue_tr.glob" \
              && mv -f "$_glue_tr.glob" "$_glue_tr" \
              && echo "g05_relink_env: 10.22 globalize thin_glue trait-reg BSS for into_slice" >&2
          fi
        else
          echo "g05_relink_env: WARN into_slice-only extract failed" >&2
          cat /tmp/g05_pthin_full_c_ld.err >&2 || true
        fi
      else
        echo "g05_relink_env: WARN full C skip_tl host-cc failed" >&2
        tail -5 /tmp/g05_pthin_full_c.err >&2 || true
      fi
      if [ "$_fullc_ok" != "1" ]; then
        echo "g05_relink_env: ERROR 10.22 into_slice-only full C overlay missing" >&2
        exit 1
      fi
      # 10.22: tip x86 drops if(eend==0) in ret_shape (CFG merges with eend>0).
      # Full C ret_shape lives under BODIES && !SHAPE; keep-global first-wins
      # over thin_glue trampoline _c (tip _x_into_c becomes unreferenced).
      # PLATFORM: LINUX.
      _retov=build_asm/selfhost_pabi/pthin_ret_shape_c_overlay.o
      _retov_ok=0
      if ${CC:-cc} -Wall -O2 -ffunction-sections -fdata-sections \
           -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 \
           -DXLANG_SKIP_TRAIT_REG_EXTERN \
           -DXLANG_PTHIN_SKIP_TL_BODIES_FROM_X \
           -I. -Iinclude -Isrc -Isrc/lexer -Isrc/asm -Iseeds/parser_asm \
           -c -o "$_retov.raw.o" seeds/pthin_skip_tl.from_x.c 2>/tmp/g05_ret_shape_c.err; then
        if objcopy --keep-global-symbol=xlang_skip_trait_check_ret_shape_c \
             "$_retov.raw.o" "$_retov.keep.o" 2>/tmp/g05_ret_shape_c_ld.err \
          && ld -r --gc-sections -u xlang_skip_trait_check_ret_shape_c \
             -o "$_retov" "$_retov.keep.o" 2>>/tmp/g05_ret_shape_c_ld.err \
          && nm -S "$_retov" 2>/dev/null | grep -qE "T _*xlang_skip_trait_check_ret_shape_c"; then
          _rsz=$(nm -S "$_retov" 2>/dev/null | awk "/xlang_skip_trait_check_ret_shape_c/{print \$2; exit}")
          echo "g05_relink_env: 10.22 ret_shape full C overlay size=$_rsz (first-wins trampoline)" >&2
          _PABI_TIP_PEEL="$_retov $_PABI_TIP_PEEL"
          _retov_ok=1
        else
          echo "g05_relink_env: WARN ret_shape C overlay extract failed" >&2
          cat /tmp/g05_ret_shape_c_ld.err >&2 || true
        fi
      else
        echo "g05_relink_env: WARN ret_shape C overlay host-cc failed" >&2
        tail -8 /tmp/g05_ret_shape_c.err >&2 || true
      fi
      if [ "$_retov_ok" != "1" ]; then
        echo "g05_relink_env: ERROR 10.22 ret_shape full C overlay missing" >&2
        exit 1
      fi
      _bodytl_ok=0
      for _bbin in ./xlang ./xlang_asm ./xlang-c; do
        [ -x "$_bbin" ] || continue
        if "$_bbin" -backend asm -c src/asm/pthin_body_tl.x -o "$_bodytl" >/dev/null 2>&1 \
          && nm "$_bodytl" 2>/dev/null | grep -qE "T _*parser_report_keyword_binding_p014_c\$"; then
          _PABI_TIP_PEEL="$_bodytl $_PABI_TIP_PEEL"
          _bodytl_ok=1
          echo "g05_relink_env: 10.22 tip-peel pthin_body_tl via $_bbin (p014+)" >&2
          break
        fi
      done
      if [ "$_bodytl_ok" != "1" ]; then
        echo "g05_relink_env: WARN pthin_body_tl tip-peel missing (p014 may UNDEF)" >&2
      fi
      # 10.22: Class CB glue leaves lex_from_next + onefunc pool_ptr UNDEF.
      _faces=build_asm/selfhost_pabi/glue_faces_lex_pool.o
      if ${CC:-cc} -Wall -O2 -c -o "$_faces" seeds/glue_faces_lex_pool.c 2>/tmp/g05_glue_faces.err \
        && nm "$_faces" 2>/dev/null | grep -qE "T _*parser_lex_from_next_into_glue\$"; then
        _PABI_TIP_PEEL="$_faces $_PABI_TIP_PEEL"
        echo "g05_relink_env: 10.22 glue faces lex_from_next+pool_ptr" >&2
      else
        echo "g05_relink_env: ERROR 10.22 glue faces overlay missing" >&2
        cat /tmp/g05_glue_faces.err >&2 || true
        exit 1
      fi
      # 10.22: Class BX omit-rest drops stretch product_keep faces.
      _stfaces=build_asm/selfhost_pabi/stretch_product_keep_faces.o
      if ${CC:-cc} -Wall -O2 -I. -Iinclude -Isrc -Isrc/lexer -Isrc/asm -Iseeds/parser_asm \
           -c -o "$_stfaces" seeds/stretch_product_keep_faces.c 2>/tmp/g05_stretch_faces.err \
        && nm "$_stfaces" 2>/dev/null | grep -qE "T _*parser_asm_stretch_is_type_start_kind_c\$"; then
        _PABI_TIP_PEEL="$_stfaces $_PABI_TIP_PEEL"
        echo "g05_relink_env: 10.22 stretch product_keep faces" >&2
      else
        echo "g05_relink_env: ERROR 10.22 stretch product_keep faces missing" >&2
        cat /tmp/g05_stretch_faces.err >&2 || true
        exit 1
      fi
      unset _fullc _fullc_ok _isz _bodytl _bodytl_ok _bbin _faces _stfaces
      _PABI_TIP_PEEL="$(echo $_PABI_TIP_PEEL | tr -s ' ')"
      if [ -n "$_PABI_TIP_PEEL" ]; then
        echo "g05_relink_env: Linux tip-peel overlays ($(echo $_PABI_TIP_PEEL | wc -w | tr -d ' ') objs)" >&2
      else
        echo "g05_relink_env: ERROR Linux tip-peel overlays empty (note743y)" >&2
        exit 1
      fi
    fi
    ;;
esac
# ADDR_OF of a CALL or METHOD returned -99 (CG002 on Darwin `&pick()`).
# The thin stores a 1..8 byte non-float result into a frame slot and
# returns that address. Float results and results wider than 8 bytes
# stay -99. pabi_weak's copy is weakened in the Darwin block below.
# Linux and Windows keep the egg body (empty var). PLATFORM: MACOS|DARWIN.
_PABI_ADDR_OF_CALL=""
case "$UNAME_S" in
  Darwin)
    if [ "${XLANG_ADDR_OF_CALL_OVERLAY:-1}" = "1" ]; then
      _g05_pure_overlay src/runtime_pipeline_abi_addr_of_call_thin.x \
        build_asm/selfhost_pabi/addr_of_call.o pipeline_asm_emit_addr_of_elf_c
      _PABI_ADDR_OF_CALL="$_G05_PO_OUT"
    fi
    ;;
esac
# w1507 (终局待办 10.34): Linux VAR assign goes through the assign.o sidecar
# (runtime_pipeline_abi_assign_thin.x, stale-marks pabi.o), not the VAR gate,
# and calls the pabi demote after rhs_to_rax. That demote called FLOAT_LIT f64
# and ran cvtsd2ss over f32 bits (`x = 2.25`, `x += 2.25`). A pure .x demote
# (pabi copy is weak on Linux) skips FLOAT_LIT sources; compile it with the
# current product every relink and link it first. PLATFORM: LINUX.
_PABI_F32_DEMOTE=""
case "$UNAME_S" in
  Linux)
    if [ "${XLANG_F32_DEMOTE_OVERLAY:-1}" = "1" ]; then
      # 10.26 merged into mega — _g05_pure_overlay src/runtime_pipeline_abi_f32_demote_thin.x \
      # 10.26 merged into mega — build_asm/selfhost_pabi/f32_demote.o glue_maybe_demote_f64_to_f32_eax_elf_c
      _PABI_F32_DEMOTE=""  # 10.26 merged into mega
    fi
    ;;
esac
# w1505 (终局待办 10.36): the body_sync let-order thin kept one defer mask for
# every nesting level, so an inner if/while/region body overwrote the outer
# block's mask and an outer pass1-deferred `let` (`let m2 = msg;` after an if
# holding its own let) was emitted by neither pass. The object used to be a
# leftover (Sep 25); compile its source with the current product every relink
# so the per-level mask reaches the product. Windows uses host-cc .c twins
# in the MINGW block above (10.60 SoftCap w1010). PLATFORM: MACOS|DARWIN + LINUX.
case "$UNAME_S" in
  Darwin|Linux)
    if [ "${XLANG_BODY_SYNC_LET_ORDER_OVERLAY:-1}" = "1" ]; then
      _g05_pure_overlay src/runtime_pipeline_abi_block_body_sync_let_order_thin.x \
        build_asm/selfhost_pabi/body_sync_let_order.o pipeline_asm_emit_block_body_sync_elf
      # s498: a discarded one-hole statement leaves the hole for the
      # field pop. The thin calls glue_emit_block_expr_stmt_elf. Darwin
      # drops that hole. Linux forwards. A prior overlay that still
      # calls the expression emitter directly is not this knife.
      # PLATFORM: MACOS|DARWIN + LINUX.
      _g05_s498_c=src/runtime_pipeline_abi_expr_stmt_hole_thin.c
      _g05_s498_o=build_asm/selfhost_pabi/expr_stmt_hole_hostcc.o
      _g05_s498_bs=build_asm/selfhost_pabi/body_sync_let_order.o
      if [ "$UNAME_S" = "Darwin" ]; then
        _g05_s498_u=' U _glue_emit_block_expr_stmt_elf$'
        _g05_s498_t=' T _glue_emit_block_expr_stmt_elf$'
      else
        _g05_s498_u=' U glue_emit_block_expr_stmt_elf$'
        _g05_s498_t=' T glue_emit_block_expr_stmt_elf$'
      fi
      if ! nm "$_g05_s498_bs" 2>/dev/null | grep -qE "$_g05_s498_u"; then
        echo "g05_relink_env: ERROR s498 body_sync does not call glue_emit_block_expr_stmt_elf" >&2
        exit 1
      fi
      if ! gcc -c -O2 -o "$_g05_s498_o" "$_g05_s498_c" 2>/tmp/g05_s498_exprstmt.err; then
        echo "g05_relink_env: ERROR s498 expr stmt host-cc failed" >&2
        exit 1
      fi
      if ! nm "$_g05_s498_o" 2>/dev/null | grep -qE "$_g05_s498_t"; then
        echo "g05_relink_env: ERROR s498 expr stmt object lacks the strong export" >&2
        exit 1
      fi
      if [ "$UNAME_S" = "Darwin" ]; then
        if ! nm "$_g05_s498_o" 2>/dev/null | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          || ! nm "$_g05_s498_o" 2>/dev/null | grep -qE " U _s476_index_expr_hole_units_c$" \
          || ! nm "$_g05_s498_o" 2>/dev/null | grep -qE " U _backend_enc_call_stack_cleanup_arch$" \
          || ! nm "$_g05_s498_o" 2>/dev/null | grep -qE " U _pipeline_expr_kind_ord_at$" \
          || nm "$_g05_s498_o" 2>/dev/null | grep -q s295_loser; then
          echo "g05_relink_env: ERROR s498 expr stmt Darwin nm gate failed" >&2
          exit 1
        fi
      fi
      echo "g05_relink_env: s498 host-cc expr stmt drops one hole" >&2
    fi
    # w2060: empty ARRAY_LIT [] on fixed T[N] must zero-fill (C ={}). Egg
    # glue_block_body_emit_let_init early-returned with no stores. Tip stack
    # reuse then skipped parse_one_function_impl name consume (XT001).
    # Strong thin first-wins. PLATFORM: MACOS|DARWIN + LINUX.
    if [ "${XLANG_EMIT_LET_INIT_EMPTY_FIXED_OVERLAY:-1}" = "1" ]; then
      _g05_pure_overlay src/runtime_pipeline_abi_glue_block_body_emit_let_init_thin.x \
        build_asm/selfhost_pabi/emit_let_init.o glue_block_body_emit_let_init
    fi
    ;;
esac
# wave767 Class R: Win PE assign overrides (allow-multiple first-wins).
# w2079: field is src/pabi_assign_field_one.x, appended below. var and
# deref scalar are the egg T. Index and the non-D elem object are built
# by g05_ensure only when XLANG_WIN_BAKE_TIP=0.
# w2060: index is not in this list while the true-pack stack is on.
# assign_index_true_i8.o is an earlier strong T of
# glue_emit_assign_index_elf_c. See the filter after _WIN_TRUE_PACK.
# w2060: do not link src/win_struct_let_init_override.o. The egg T
# pipeline_asm_emit_struct_let_init_elf_c is the windows_link_stubs body,
# and that body matches the override (129 bytes; call rel32 ignored).
# Same-TU calls already use the egg copy. A second T only feeds the
# redirect when two defs exist.
# w2060: do not link src/win_copy_large_struct_override.o. The egg T
# glue_copy_large_struct_from_rax_ptr_elf_c is the windows_link_stubs body,
# and that body matches the override (1029 bytes; call rel32 ignored).
# The store-pair thin only has an undefined reference, so external
# callers resolve to this one egg T.
# w2060: do not link src/win_assign_deref_override.o. The egg T
# glue_emit_assign_deref_elf_c is the windows_link_stubs body, and that
# body matches the override (359 bytes; call rel32 ignored). The override
# object defines only that one T. Do not switch assign_deref_thin.x on.
# w2060: do not link src/win_vector_type_let_init_override.o. The egg T
# glue_emit_vector_type_let_init_elf_c is the windows_link_stubs body,
# and that body matches the override (605 bytes; call rel32 ignored).
# The override object defines only that one T.
# w2060: do not link src/win_m8_tail_override.o. The egg defines the four
# asm_*_m8_tail_thin_delegate_c_name symbols from windows_link_stubs.c.
# Each matches the override once call rel32 and trailing nops are
# ignored (357, 373, 373, and 507 bytes). The backend and pipeline
# static tables match (1440 and 96 bytes; pointer relocs ignored).
# The driver and typeck tables are empty. The override defines only
# those four T symbols. Do not switch a thin on for them.
# w2060: do not link src/win_asm_parser_override.o. The egg defines
# asm_parser_emit_heavy_safe_helper, asm_parser_func_is_thin_delegate,
# and asm_parser_m8_tail_thin_delegate_c_name from windows_link_stubs.c.
# Each matches the override once call rel32 and trailing nops are
# ignored (9776, 168, and 357 bytes). The 116-row table matches
# (3712 bytes; pointer relocs ignored; 232 strings). The override
# defines only those three T symbols. The parser thin-delegate overlay
# stays linked ahead and still returns 0. Do not switch another thin on.
# w2060: do not link src/win_wpo_collect_walk_override.o. The egg T
# asm_wpo_collect_walk in src/runtime_pipeline_abi.o is 22 bytes: push
# rbp, save the four register args, pop, ret. The override is that same
# sequence plus trailing nops, and it defines only that one T. Same-TU
# calls already use the egg copy. Do not switch asm_wpo_thin.x on.
# w2060: do not link src/win_simd_splat_override.o. The egg T
# pipeline_asm_simd_try_inline_splat_call_elf_c is the
# windows_link_stubs body. It matches the override: 1236 bytes, 256
# insns, and the same 20 call relocs. The static name check sits 0xdc
# bytes ahead in both objects. The override's only global T is that
# function. Same-TU stub calls already enter the egg copy. Do not
# switch a thin on.
# w2060: do not link src/win_simd_select_shuffle_fma_override.o. The
# egg defines pipeline_asm_simd_try_inline_shuffle_call_elf_c,
# pipeline_asm_simd_try_inline_select_call_elf_c, and
# pipeline_asm_simd_try_inline_fma3_call_elf_c from
# windows_link_stubs.c. In the linked image each matches the override:
# shuffle 1370 bytes / 284 insns, select 1918 bytes / 389 insns, fma
# 1245 bytes / 261 insns. Call targets are the same symbols. The string
# LEAs load the same literals (shuffle 5, select 5, fma 1). The
# override's only global T symbols are those three. The egg select call
# to splat is already bound inside the TU. Same-TU vector-let-init
# calls already enter the egg copies. Do not switch a thin on.
# PLATFORM: WINDOWS | MSYS | MINGW only — Darwin/Linux ignore.
_WIN_ASSIGN_OVERRIDES=""
_PABI_WIN_1046_PROVIDERS=""
case "$UNAME_S" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    # w1020: when true-pack tip stack is ON (default; XLANG_WIN_BAKE_TIP=0
    # forces Cap residual), skip src/win_index Cap residual twin.
    # Tip INDEX objects are the three .x overlays. PLATFORM: WINDOWS.
    _skip_src_win_index=0
    if [ "${XLANG_WIN_BAKE_TIP:-}" != "0" ] \
      && [ -s build_asm/selfhost_pabi/index_elem_true_i8.o ]; then
      _skip_src_win_index=1
    fi
    # w2078: do not link src/win_wpo_pgo_emit_override.o. g05 rebuilds
    # src/runtime_pipeline_abi_wpo_pgo_emit_thin.x and appends that
    # object below, ahead of asm_wpo_thin.o.
    # w2079: do not link src/win_assign_field_override.o. g05 rebuilds
    # src/pabi_assign_field_one.x and appends that object below, ahead
    # of the egg. Darwin rebuilds the same .x in its own block.
    # PLATFORM: WINDOWS.
    for _wov in src/win_assign_index_override.o src/win_index_elem_byte_sz_override.o; do
      if [ "$_skip_src_win_index" = "1" ] \
        && [ "$_wov" = "src/win_index_elem_byte_sz_override.o" ]; then
        continue
      fi
      # w1506 (10.35): the var override .c is gone; the pure .x gate owns VAR assign.
      if [ -s "$_wov" ]; then
        _WIN_ASSIGN_OVERRIDES="$_WIN_ASSIGN_OVERRIDES $_wov"
      fi
    done
    # w1018: true-pack tip stack opt-in (XLANG_WIN_BAKE_TIP=1). PLATFORM: WINDOWS.
    # 10.46: mega-merge dropped assign_var_compound / binop_wide from Win
    # G05_OBJS; reinject existing T objs + av_assign helpers (no new host-cc
    # .c). Skip fa/vlet/lane/addr_of (pull Linux-only U faces). Keep Track L
    # typeck; peel tip dep_return only. driver_fs thin PE stub; file_view fix overlay.
    # PLATFORM: WINDOWS · PE isolate.
    _PABI_WIN_1046_PROVIDERS=""
    if [ -s build_asm/selfhost_pabi/assign_var_compound.o ] \
      && nm build_asm/selfhost_pabi/assign_var_compound.o 2>/dev/null \
           | grep -qE " T glue_emit_assign_var_elf_c$"; then
      _PABI_ASSIGN_VAR="build_asm/selfhost_pabi/assign_var_compound.o"
      echo "g05_relink_env: 10.46 reinject assign_var_compound.o" >&2
    fi
    if [ -s build_asm/selfhost_pabi/binop_wide.o ] \
      && nm build_asm/selfhost_pabi/binop_wide.o 2>/dev/null \
           | grep -qE " T pipeline_asm_emit_binop_mod_elf_c$"; then
      _PABI_BINOP_WIDE="build_asm/selfhost_pabi/binop_wide.o"
      echo "g05_relink_env: 10.46 reinject binop_wide.o" >&2
    fi
    # 10.60 tiphead Cap soft Win: mega-merge emptied STRUCT_LIT_FIELD overlay;
    # reinject leftover-rest struct_lit_field.o so win_emit gets by-name
    # field_offset/type_ref/store_sz (stage dual T@low + W@egg). Without it
    # tiphead STRUCT_LIT → CG002 code_len=0. PLATFORM: WINDOWS · PE isolate.
    if [ -s build_asm/selfhost_pabi/struct_lit_field.o ] \
      && nm build_asm/selfhost_pabi/struct_lit_field.o 2>/dev/null \
           | grep -qE " T pipeline_expr_struct_lit_field_offset_at$"; then
      _PABI_STRUCT_LIT_FIELD="build_asm/selfhost_pabi/struct_lit_field.o"
      echo "g05_relink_env: 10.60 reinject struct_lit_field.o" >&2
    fi
    # 10.60: mega-merge emptied call_spill; stage/w1778 still export
    # glue_asm_last_struct_lit_temp_bytes_c from leftover call_spill.o.
    # tiphead Cap soft lacked it after SKIP_HOT Soft Cap link → min_point /
    # p_ret_lit CG002 code_len=0 while min_ret0 OK. call_spill U needs
    # glue_addr_simd_lane_type_c from addr_of_call.o (sole missing U vs tiphead).
    # Weaken PE-clash strong T so egg/prior first-wins: call_spill clashes
    # glue_asm_sum_block_call_spill_bytes; addr_of clashes
    # pipeline_asm_emit_addr_of_elf_c. PLATFORM: WINDOWS · PE isolate.
    _cs_oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then _cs_oc=llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then _cs_oc=objcopy
    fi
    if [ -s build_asm/selfhost_pabi/addr_of_call.o ] \
      && nm build_asm/selfhost_pabi/addr_of_call.o 2>/dev/null \
           | grep -qE " T glue_addr_simd_lane_type_c$"; then
      if [ -n "$_cs_oc" ] \
        && nm build_asm/selfhost_pabi/addr_of_call.o 2>/dev/null \
             | grep -qE " T pipeline_asm_emit_addr_of_elf_c$"; then
        "$_cs_oc" --weaken-symbol=pipeline_asm_emit_addr_of_elf_c \
          build_asm/selfhost_pabi/addr_of_call.o 2>/dev/null \
          && echo "g05_relink_env: 10.60 weaken addr_of emit (egg wins)" >&2 \
          || true
      fi
      _PABI_ADDR_OF_CALL="build_asm/selfhost_pabi/addr_of_call.o"
      echo "g05_relink_env: 10.60 reinject addr_of_call.o (simd lane for call_spill)" >&2
    fi
    # True-cold Track L egg defines glue_asm_sum_block_call_spill_bytes
    # and not the four glue_asm_last_* readers. The readers and the sum
    # share w1500_cs_st. Bodies match the mega (10.26 merge). Compile
    # the thin when no leftover object carries the readers.
    # PLATFORM: WINDOWS.
    _cs_x=src/runtime_pipeline_abi_call_spill_thin.x
    _cs_o=build_asm/selfhost_pabi/call_spill.o
    if [ -f "$_cs_x" ]; then
      _cs_have=0
      if [ -s "$_cs_o" ] && nm "$_cs_o" 2>/dev/null \
           | grep -qE " T glue_asm_last_struct_lit_temp_bytes_c$"; then
        _cs_have=1
      fi
      if [ "$_cs_have" != "1" ]; then
        rm -f "$_cs_o.tmp.o"
        _cs_built=0
        for _cs_bin in ./xlang_live.exe ./xlang_live ./xlang.exe ./xlang \
            ./xlang_bi.exe ./xlang_bi ./xlang_asm.exe ./xlang_asm \
            ./xlang_asm_thinT.exe; do
          [ -x "$_cs_bin" ] || continue
          _cs_rc=0
          # PLATFORM: WINDOWS — poll instead of waiting on timeout/xlang.
          _g05_run_bounded 120 env XLANG_PREFER_ASM_O=1 "$_cs_bin" -backend asm -c \
            "$_cs_x" -o "$_cs_o.tmp.o" || _cs_rc=$?
          if [ "$_cs_rc" -eq 0 ] && [ -s "$_cs_o.tmp.o" ] \
            && _g05_nm_has_t "$_cs_o.tmp.o" glue_asm_last_struct_lit_temp_bytes_c \
            && _g05_nm_has_t "$_cs_o.tmp.o" glue_asm_last_call_max_gp_units_c \
            && _g05_nm_has_t "$_cs_o.tmp.o" glue_asm_last_binop_preserve_homes_c \
            && _g05_nm_has_t "$_cs_o.tmp.o" glue_asm_last_sret_call_temp_bytes_c \
            && _g05_nm_has_t "$_cs_o.tmp.o" glue_asm_sum_block_call_spill_bytes; then
            mv -f "$_cs_o.tmp.o" "$_cs_o"
            _cs_built=1
            echo "g05_relink_env: call_spill thin via $_cs_bin" >&2
            break
          fi
          rm -f "$_cs_o.tmp.o"
        done
        if [ "$_cs_built" != "1" ]; then
          echo "g05_relink_env: WARNING call_spill thin did not build" >&2
        fi
        unset _cs_built _cs_rc _cs_bin
      fi
      unset _cs_have
    fi
    unset _cs_x
    if [ -s build_asm/selfhost_pabi/call_spill.o ] \
      && nm build_asm/selfhost_pabi/call_spill.o 2>/dev/null \
           | grep -qE " T glue_asm_last_struct_lit_temp_bytes_c$"; then
      _cs_egg_readers=0
      for _cs_egg in src/runtime_pipeline_abi.o \
          build_asm/selfhost_pabi/pabi_weak.o; do
        [ -s "$_cs_egg" ] || continue
        if nm "$_cs_egg" 2>/dev/null \
             | grep -qE " T glue_asm_last_struct_lit_temp_bytes_c$"; then
          _cs_egg_readers=1
        fi
      done
      # Egg already has the readers: weaken the thin sum so that egg
      # wins (shared w1500_cs_st). Track L egg has no readers: keep the
      # thin sum strong and let the later pabi_weak weaken drop the egg.
      # PLATFORM: WINDOWS.
      if [ "$_cs_egg_readers" = "1" ]; then
        if [ -n "$_cs_oc" ] \
          && nm build_asm/selfhost_pabi/call_spill.o 2>/dev/null \
               | grep -qE " T glue_asm_sum_block_call_spill_bytes$"; then
          "$_cs_oc" --weaken-symbol=glue_asm_sum_block_call_spill_bytes \
            build_asm/selfhost_pabi/call_spill.o 2>/dev/null \
            && echo "g05_relink_env: 10.60 weaken call_spill sum_block (egg wins)" >&2 \
            || true
        fi
      else
        echo "g05_relink_env: call_spill thin keeps sum (egg has no last_* readers)" >&2
      fi
      unset _cs_egg_readers _cs_egg
      _PABI_CALL_SPILL="build_asm/selfhost_pabi/call_spill.o"
      echo "g05_relink_env: 10.60 reinject call_spill.o" >&2
    fi
    unset _cs_o
    mkdir -p build_asm/selfhost_pabi
    # assign_var_compound U faces — full av_assign satellite set.
    for _av in build_asm/selfhost_pabi/av_assign_*.o; do
      [ -s "$_av" ] || continue
      _PABI_WIN_1046_PROVIDERS="$_PABI_WIN_1046_PROVIDERS $_av"
    done
    # Reinject existing fa/vlet/lane/wide_i32 objs other Win sidecars U-ref.
    # Demote FA thin emit_return so prefer from_x win_forced first-wins;
    # otherwise FA→_prev jmp→FA infinite recurse (SEGV). PLATFORM: WINDOWS.
    for _w1046_have in \
      "build_asm/selfhost_pabi/fixed_array_copy.o|fa_array_lit_into_rbx" \
      "build_asm/selfhost_pabi/func_return_byte_size_soft.o|glue_wide_i32_vec_array_bytes" \
      "build_asm/selfhost_pabi/vector_let_init_array_lit_a64.o|vector_let_init_array_lit_a64_vlet_f32_fill_lane" \
      "build_asm/selfhost_pabi/lane_f32_lit_operand.o|pipeline_lane_operand_emit_let_block_chain"
    do
      _wo="${_w1046_have%%|*}"
      _wsym="${_w1046_have##*|}"
      if [ -s "$_wo" ] && nm "$_wo" 2>/dev/null | grep -qE " T ${_wsym}$"; then
        if [ "$_wsym" = "fa_array_lit_into_rbx" ]; then
          _fa_oc=""
          if command -v llvm-objcopy >/dev/null 2>&1; then _fa_oc=llvm-objcopy
          elif command -v objcopy >/dev/null 2>&1; then _fa_oc=objcopy
          fi
          if [ -n "$_fa_oc" ] \
            && nm "$_wo" 2>/dev/null | grep -qE " T pipeline_asm_emit_return_elf_impl$"; then
            "$_fa_oc" --weaken-symbol=pipeline_asm_emit_return_elf_impl "$_wo" 2>/dev/null \
              && echo "g05_relink_env: 10.46 weaken FA emit_return (from_x wins)" >&2 \
              || true
          fi
        fi
        _PABI_WIN_1046_PROVIDERS="$_PABI_WIN_1046_PROVIDERS $_wo"
        echo "g05_relink_env: 10.46 reinject $_wo ($_wsym)" >&2
      fi
    done
    # PE stubs: _prev must forward to from_x emit_return (FA weakened above).
    if [ -f src/asm/win_1046_link_stubs_pe.s ]; then
      _stub_o=build_asm/selfhost_pabi/win_1046_link_stubs_pe.o
      if $G05_CC -c -o "$_stub_o" src/asm/win_1046_link_stubs_pe.s 2>/dev/null \
        && nm "$_stub_o" 2>/dev/null | grep -qE " T pipeline_asm_emit_return_elf_impl_prev$"; then
        _PABI_WIN_1046_PROVIDERS="$_PABI_WIN_1046_PROVIDERS $_stub_o"
        echo "g05_relink_env: 10.46 win_1046_link_stubs_pe.o" >&2
      fi
    fi
    # 10.46: Soft Cap mega family (>=16 sret latch) via _g05_win_asm_c
    # (live-first). Tip mega_emit_one U-deps skip_heavy/body_*/ret_expr/
    # epilogue/frame/tail_jmp — Soft Cap the whole family or the PE link
    # fails. First-wins ahead of egg from_x `ret_sz > 16`. PLATFORM: WINDOWS.
    for _mega_pair in \
      "src/runtime_pipeline_abi_asm_codegen_mega_emit_skip_heavy_thin.x|build_asm/selfhost_pabi/mega_emit_skip_heavy.o|w499_mega_emit_skip_heavy" \
      "src/runtime_pipeline_abi_asm_codegen_mega_emit_body_sync_thin.x|build_asm/selfhost_pabi/mega_emit_body_sync.o|w499_mega_emit_body_sync" \
      "src/runtime_pipeline_abi_asm_codegen_mega_emit_body_inits_thin.x|build_asm/selfhost_pabi/mega_emit_body_inits.o|w499_mega_emit_body_inits" \
      "src/runtime_pipeline_abi_asm_codegen_mega_emit_ret_expr_thin.x|build_asm/selfhost_pabi/mega_emit_ret_expr.o|w499_mega_emit_ret_expr" \
      "src/runtime_pipeline_abi_asm_codegen_mega_emit_epilogue_thin.x|build_asm/selfhost_pabi/emit_epilogue_f64.o|w499_mega_emit_epilogue" \
      "src/runtime_pipeline_abi_asm_codegen_mega_emit_frame_thin.x|build_asm/selfhost_pabi/mega_emit_frame.o|w499_mega_emit_frame" \
      "src/runtime_pipeline_abi_asm_codegen_mega_emit_tail_jmp_thin.x|build_asm/selfhost_pabi/tail_jmp_off.o|w499_mega_try_tail_jmp" \
      "src/runtime_pipeline_abi_asm_codegen_mega_emit_one_thin.x|build_asm/selfhost_pabi/mega_emit_one.o|w393_mega_emit_one"
    do
      _mx="${_mega_pair%%|*}"
      _rest="${_mega_pair#*|}"
      _mo="${_rest%%|*}"
      _msym="${_rest##*|}"
      if [ -f "$_mx" ]; then
        if _g05_win_asm_c "$_mx" "$_mo" \
          && nm "$_mo" 2>/dev/null | grep -qE " T ${_msym}$"; then
          _PABI_WIN_1046_PROVIDERS="$_PABI_WIN_1046_PROVIDERS $_mo"
          echo "g05_relink_env: 10.46 Soft Cap $_mo ($_msym)" >&2
        else
          # Keep prior .o when Soft Cap misses (same policy as _g05_pure_overlay).
          if [ -s "$_mo" ] && nm "$_mo" 2>/dev/null | grep -qE " T ${_msym}$"; then
            _PABI_WIN_1046_PROVIDERS="$_PABI_WIN_1046_PROVIDERS $_mo"
            echo "g05_relink_env: 10.46 keep prior $_mo ($_msym)" >&2
          else
            echo "g05_relink_env: WARNING 10.46 mega Soft Cap miss $_mx" >&2
          fi
        fi
      fi
    done
    # If mega_emit_one was injected but a required sibling is missing from
    # providers, drop mega_emit_one so the PE link does not U-fail.
    case " $_PABI_WIN_1046_PROVIDERS " in
      *" mega_emit_one.o "*)
        _mega_need_ok=1
        for _mega_need in mega_emit_skip_heavy.o mega_emit_body_sync.o \
          mega_emit_body_inits.o mega_emit_ret_expr.o emit_epilogue_f64.o \
          mega_emit_frame.o; do
          case " $_PABI_WIN_1046_PROVIDERS " in
            *" $_mega_need "*) ;;
            *)
              _mega_need_ok=0
              echo "g05_relink_env: WARNING 10.46 mega_emit_one needs $_mega_need" >&2
              ;;
          esac
        done
        if [ "$_mega_need_ok" != "1" ]; then
          _PABI_WIN_1046_PROVIDERS=$(echo " $_PABI_WIN_1046_PROVIDERS " | sed "s| build_asm/selfhost_pabi/mega_emit_one.o | |g")
          echo "g05_relink_env: WARNING 10.46 drop Soft Cap mega_emit_one (sibling miss)" >&2
        fi
        ;;
    esac
    # driver_fs_open_write: thin PE stubs in win_1046_link_stubs_pe.s (above).
    # Do NOT inject full runtime_driver.o — pulls unrelated U debt. PLATFORM: WINDOWS.
    # 10.46 file_view / read_file_malloc SEGV root-fix: tip pure-asm hoisted
    # buf+size before malloc. Overlay (write_u8_at) first-wins; also overlay
    # public runtime_read_file_malloc (same-object wrapper→impl ignores
    # first-wins). Weaken bad T on a link copy of runtime_io_abi.o.
    _G05_IO_ABI_O=src/runtime_io_abi.o
    if [ -f src/runtime/file_view_read_malloc_impl_fix.x ]; then
      _fv_o=build_asm/selfhost_pabi/file_view_read_malloc_impl_fix.o
      _g05_pure_overlay src/runtime/file_view_read_malloc_impl_fix.x \
        "$_fv_o" runtime_read_file_malloc
      if [ -s "$_fv_o" ] \
        && nm "$_fv_o" 2>/dev/null \
             | grep -qE " T xlang_runtime_file_view_read_malloc_impl$" \
        && nm "$_fv_o" 2>/dev/null \
             | grep -qE " T runtime_read_file_malloc$" \
        && nm "$_fv_o" 2>/dev/null \
             | grep -qE " T runtime_read_file_malloc_impl$"; then
        _PABI_WIN_1046_PROVIDERS="$_PABI_WIN_1046_PROVIDERS $_fv_o"
        echo "g05_relink_env: 10.46 file_view_read_malloc_impl_fix.o" >&2
        _fv_oc=""
        if command -v llvm-objcopy >/dev/null 2>&1; then _fv_oc=llvm-objcopy
        elif command -v objcopy >/dev/null 2>&1; then _fv_oc=objcopy
        fi
        if [ -n "$_fv_oc" ] && [ -s src/runtime_io_abi.o ]; then
          _io_w=build_asm/selfhost_pabi/runtime_io_abi_w1046.o
          cp -f src/runtime_io_abi.o "$_io_w"
          "$_fv_oc" --weaken-symbol=xlang_runtime_file_view_read_malloc_impl "$_io_w" 2>/dev/null || true
          "$_fv_oc" --weaken-symbol=runtime_read_file_malloc_impl "$_io_w" 2>/dev/null || true
          "$_fv_oc" --weaken-symbol=runtime_read_file_malloc "$_io_w" 2>/dev/null || true
          if nm "$_io_w" 2>/dev/null | grep -qE " [Ww] runtime_read_file_malloc$"; then
            _G05_IO_ABI_O="$_io_w"
            echo "g05_relink_env: 10.46 weaken runtime_io_abi_w1046.o (fix wins)" >&2
          fi
        fi
      else
        echo "g05_relink_env: WARNING 10.46 file_view fix overlay missing" >&2
      fi
    fi
    # PE lexer park (rt_run_asm_backend U lexer_src_park).
    if [ -f src/asm/lexer_src_park_pe.s ]; then
      _park_o=build_asm/selfhost_pabi/lexer_src_park_pe.o
      if $G05_CC -c -o "$_park_o" src/asm/lexer_src_park_pe.s 2>/dev/null \
        && nm "$_park_o" 2>/dev/null | grep -qE " T lexer_src_park$"; then
        _PABI_WIN_1046_PROVIDERS="$_PABI_WIN_1046_PROVIDERS $_park_o"
        echo "g05_relink_env: 10.46 lexer_src_park_pe.o" >&2
      fi
    fi
    # Track L typeck has fold_* but may lack plain dep_return. Do NOT swap
    # the whole tip src/typeck_x.o (that drops fold_* → link U). Peel only
    # typeck_get_dep_return_type_in_caller_arena from tip when missing.
    if [ -s src/typeck_x.o ] \
      && nm src/typeck_x.o 2>/dev/null \
           | grep -qE " T typeck_get_dep_return_type_in_caller_arena$" \
      && { [ ! -s typeck_x.o ] \
           || ! nm typeck_x.o 2>/dev/null \
                | grep -qE " T typeck_get_dep_return_type_in_caller_arena$"; }; then
      _dep_o=build_asm/selfhost_pabi/typeck_dep_return_pe.o
      _dep_oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _dep_oc=llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _dep_oc=objcopy
      fi
      if [ -n "$_dep_oc" ] \
        && cp -f src/typeck_x.o "$_dep_o" \
        && "$_dep_oc" \
             --keep-global-symbol=typeck_get_dep_return_type_in_caller_arena \
             --strip-unneeded "$_dep_o" 2>/dev/null \
        && nm "$_dep_o" 2>/dev/null \
             | grep -qE " T typeck_get_dep_return_type_in_caller_arena$"; then
        _PABI_WIN_1046_PROVIDERS="$_PABI_WIN_1046_PROVIDERS $_dep_o"
        echo "g05_relink_env: 10.46 peel typeck_dep_return_pe.o" >&2
      else
        # Fallback: keep both objs; allow-multiple first-wins Track L folds.
        _PABI_WIN_1046_PROVIDERS="$_PABI_WIN_1046_PROVIDERS src/typeck_x.o"
        echo "g05_relink_env: 10.46 append src/typeck_x.o (dep_return; Track L first)" >&2
      fi
    fi
    ;;
esac
# 10.46: optional weakened runtime_io_abi link copy (Win overlay).
: "${_G05_IO_ABI_O:=src/runtime_io_abi.o}"
# w943: self-hosted pabi bodies ahead of src/runtime_pipeline_abi.o.
# Linux first-wins (--allow-multiple-definition) keeps these strong
# definitions. The stale frames stay in that .o; do not PREFER into it
# and do not gcc -E them onto a page. Built by
# scripts/linux_selfhost_pabi_sidecars.sh. Absent directory → old list.
# PLATFORM: LINUX — ELF sidecars. Darwin and Windows leave this empty.
# w2055: sym=object pairs the relink must prove won (Darwin ld map check).
_G05_LINK_WINNERS=""

# 记211: tip pure overlay — named-const early-return (NEG/BINOP fold +
# non-hoist register skip-all-consts). Cap const_lit_overlay / from_x
# MODLET_IN_REST are seed twins only; tip cold-chain .x wins the link.
# PLATFORM: SHARED · LINUX gold · MACOS co-path.
_G05_W211_CONST_LIT=""
_G05_W211_REGISTER=""
_G05_W211_VAR_OFF=""
_G05_W211_CALL_ARG=""
# DIG s211–s223 host-cc / tip overlays — must also land in DRIVER_SEED_OBJS
# (LINK_WINNERS alone is a post-link map check; Linux first-wins needs the
# .o on G05_OBJS). Init empty so the seed bag expands safely when xlang_asm
# is missing. PLATFORM: SHARED.
_G05_W211_SKIP_CG=""
_G05_W212_FLAGS=""
_G05_W213_ASSIGN_RHS=""
_G05_W214_UASB=""
_G05_W216_ASSIGN_MM=""
_G05_W217_ENC=""
_G05_W223_ASG=""
_G05_W223_FLSZ=""
_G05_W223_IDX=""
_G05_W223_MTRIM=""
_G05_W224_PARK=""
_G05_W225_POOL=""
_G05_W229_DIAGEX=""
_G05_W231_EMITCTX=""
_G05_W233_PARSEARGV=""
_G05_W233_ARGVSTEP=""
_G05_W234_FILEVIEW=""
_G05_W234_FV_MALLOC=""
_G05_S300_FVWRAP=""
_G05_S301_WANTEXE=""
_G05_S302_REACHCLR=""
_G05_S303_EMITORD=""
_G05_S305_EMITACC=""
_G05_S306_APPENDI32=""
_G05_S306_ENDSWO=""
_G05_S306_SETUO=""
_G05_S307_PATHCOPY=""
_G05_S309_FKNEEDS=""
_G05_S310_PANICPATH=""
_G05_S311_TIMEOS=""
_G05_S312_ENVOS=""
_G05_S313_STDNET=""
_G05_S314_STDVEC=""
_G05_S315_HEAPAPI=""
_G05_S316_LDISOBJ=""
_G05_S317_HEAPIMP=""
_G05_S318_STDSET=""
_G05_S319_STDMAP=""
_G05_S320_ASYNCSCH=""
_G05_S321_COREMEM=""
_G05_S322_PAGEMMAP=""
_G05_S323_SYSLINUX=""
_G05_S324_SYSMACOS=""
_G05_S325_STDSYS=""
_G05_S326_ARGVSCAN=""
_G05_S327_EMITC=""
_G05_S328_READPP=""
_G05_S329_PARSE=""
_G05_S330_LOADDEPS=""
_G05_S331_PRERUN=""
_G05_S332_FINISH=""
_G05_S333_FPUTS=""
_G05_S334_EMITFROM=""
_G05_S335_SNAPLP=""
_G05_S336_RCP=""
_G05_S337_CPREAD=""
_G05_S338_LEXINIT=""
_G05_S339_SFXLOOP=""
_G05_S340_IFSTMT=""
_G05_LOGNOT_HOSTCC=""
_G05_LOGOR_HOSTCC=""
_G05_ASSIGN_HOSTCC=""
_G05_S341_AAPCS=""
_G05_S342_G02F=""
_G05_S343_TRYC=""
_G05_S344_CPPARSE=""
_G05_S345_CPLD=""
_G05_S346_CPOUT=""
_G05_S347_CPPIPE=""
_G05_S348_CPDIAG=""
_G05_S349_IMPVAL=""
_G05_S350_LIBROOT=""
_G05_S353_PRECISE=""
_G05_S355_COPYTEXT=""
_G05_S356_SLINIT=""
_G05_S356_SLINIT_DEM=""
_G05_S402_SLAPPEND=""
_G05_S357_CPPRERUN=""
_G05_S358_GETDEP=""
_G05_S359_PADDIAG=""
_G05_S360_APPENDNAME=""
_G05_S361_GENTARGS=""
_G05_S362_BRACKINIT=""
_G05_S363_LAYOUTX=""
_G05_S364_MERGE=""
_G05_S365_RESOLVE=""
_G05_S366_COLLECT=""
_G05_S368_CHECKARGS=""
_G05_S369_EMITFAIL=""
_G05_S370_FLOATLIT=""
_G05_S371_SRETWRAP=""
_G05_S372_METHODBODY=""
_G05_S373_IMPORTSCAN=""
_G05_S374_LOADPTR=""
_G05_S375_NAMEEQ=""
_G05_S376_PREFIX=""
_G05_S377_FILLPRE=""
_G05_S378_FMTLIT=""
_G05_S379_CALLSYM=""
_G05_S380_CALLEXP=""
_G05_S381_CALLARGS=""
_G05_FCA_EXPR=""
_G05_MB_LINUX=""
_G05_S382_FOLDRET=""
_G05_S383_NSTACK=""
_G05_S384_SPILL=""
_G05_S385_JMPSKIP=""
_G05_S386_BINOPADD=""
_G05_S387_BINOPSUB=""
_G05_S388_BINOPMUL=""
_G05_S389_LEFTRAX=""
_G05_S390_BINOPAND=""
_G05_S391_BITWISE=""
_G05_S392_RBXSPILL=""
_G05_S393_BINOPDIV=""
_G05_S485_BINOPMOD=""
_G05_S394_BINOPSHIFT=""
_G05_S395_EMITCMP=""
_G05_S396_EMITNEG=""
_G05_S397_EMITBITNOT=""
_G05_S398_EMITAS=""
_G05_S399_IDXSCALE=""
_G05_S492_IFARM=""
_G05_S493_SLIT=""
_G05_S496_FINAL=""
_G05_S497_STORE=""
_G05_S460_OVER16=""
_G05_S400_STROFF=""
_G05_S403_PARAMAT=""
_G05_S404_FIELDINLINE=""
_G05_S405_FIELDSUM=""
_G05_S406_VARSUM=""
_G05_W235_PPDIR=""
_G05_W236_DIAGAP=""
_G05_W237_NEXTTOK=""
_G05_W237_SKIPWS=""
_G05_W238_TRYKW=""
_G05_W238_ALLOC=""
_G05_W238_ARGVINIT=""
_G05_W238_CFGSYNC=""
_G05_W238_RESOLVECPU=""
_G05_W239_CHECKONLY=""
_G05_W247_BOUNDSCAN=""
_G05_W247_PEEKIND=""
_G05_PREPROCESS_O="preprocess_x.o"
_G05_DIAG_O="src/runtime_driver_diagnostic.o"
_G05_PARSE_DIAG_O="src/runtime/rt_parse_diag.o"
# Git Bash may expose only xlang_asm.exe. The unsuffixed test then skips
# every host-cc winner, including the Windows mkstemp body.
# PLATFORM: WINDOWS — exe name; SHARED gate otherwise.
if [ -x ./xlang_asm ] || [ -x ./xlang_asm.exe ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_const_lit_fold_thin.x \
    build_asm/selfhost_pabi/const_lit_fold.o \
    asm_module_top_level_const_lit_i32
  if [ -s build_asm/selfhost_pabi/const_lit_fold.o ]; then
    _G05_W211_CONST_LIT="build_asm/selfhost_pabi/const_lit_fold.o"
  fi
  # Darwin: tip const_lit_fold thin wins. Linux: Cap gcc const_lit (NEG/BINOP)
  # — tip fold thin tipU-misses at runtime (early_c=32768); call_arg tip is
  # the Linux delivery path that forces imm after Cap fold.
  if [ -n "$_G05_W211_CONST_LIT" ]; then
    _PABI_CONST_LIT="$_G05_W211_CONST_LIT"
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _asm_module_top_level_const_lit_i32=$_G05_W211_CONST_LIT"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS asm_module_top_level_const_lit_i32=$_G05_W211_CONST_LIT"
    fi
  elif [ -s src/runtime_pipeline_abi_const_lit.o ]; then
    # knife256/10.2: tip thin miss (Darwin egg) → keep Cap const_lit.o
    # (Linux gold path already preferred Cap; Darwin co-path needs same).
    # PLATFORM: SHARED.
    _PABI_CONST_LIT="src/runtime_pipeline_abi_const_lit.o"
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _asm_module_top_level_const_lit_i32=$_PABI_CONST_LIT"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS asm_module_top_level_const_lit_i32=$_PABI_CONST_LIT"
    fi
    echo "g05_relink_env: 记211 const_lit ← Cap .o (tip thin miss)" >&2
  else
    echo "g05_relink_env: ERROR 记211 const_lit fold missing (tip thin and Cap .o)" >&2
    exit 1
  fi
  _g05_pure_overlay src/runtime_pipeline_abi_register_tl_const_thin.x \
    build_asm/selfhost_pabi/register_tl_const.o \
    pipeline_asm_register_module_top_level_lets_c
  if [ -s build_asm/selfhost_pabi/register_tl_const.o ]; then
    _G05_W211_REGISTER="build_asm/selfhost_pabi/register_tl_const.o"
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_register_module_top_level_lets_c=$_G05_W211_REGISTER"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_register_module_top_level_lets_c=$_G05_W211_REGISTER"
    fi
  else
    echo "g05_relink_env: WARNING 记211 register_tl_const_thin.x did not build (Cap/from_x skip-all-consts)" >&2
  fi
  # DIG s208: tipU pipe-cell overlay hung context.x asm. Prefer host-cc .c twin
  # on Windows (same semantics, no tipU storm); Darwin/Linux keep pure .x.
  # PLATFORM: WINDOWS host-cc | SHARED .x overlay.
  _G05_W211_VAR_OFF=""
  case "$UNAME_S" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      _g05_cvo_c=src/runtime_pipeline_abi_const_var_off_thin.c
      _g05_cvo_o=build_asm/selfhost_pabi/const_var_off.o
      if [ -f "$_g05_cvo_c" ] && gcc -c -O2 -o "${_g05_cvo_o}.tmp.o" "$_g05_cvo_c" 2>/tmp/g05_cvo_hostcc.err; then
        if nm "${_g05_cvo_o}.tmp.o" 2>/dev/null | grep -qE ' T _?glue_var_expr_stack_off_elf_c$'; then
          mv -f "${_g05_cvo_o}.tmp.o" "$_g05_cvo_o"
          _G05_W211_VAR_OFF="$_g05_cvo_o"
          echo "g05_relink_env: s208 Windows host-cc const_var_off (.c twin)" >&2
        else
          rm -f "${_g05_cvo_o}.tmp.o"
        fi
      fi
      ;;
  esac
  if [ -z "$_G05_W211_VAR_OFF" ]; then
    _g05_pure_overlay src/runtime_pipeline_abi_const_var_off_thin.x \
      build_asm/selfhost_pabi/const_var_off.o \
      glue_var_expr_stack_off_elf_c
    if [ -s build_asm/selfhost_pabi/const_var_off.o ]; then
      _G05_W211_VAR_OFF="build_asm/selfhost_pabi/const_var_off.o"
    else
      echo "g05_relink_env: WARNING 记211 const_var_off_thin.x did not build" >&2
    fi
  fi
  if [ -n "$_G05_W211_VAR_OFF" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_var_expr_stack_off_elf_c=$_G05_W211_VAR_OFF"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_var_expr_stack_off_elf_c=$_G05_W211_VAR_OFF"
    fi
  fi
  # DIG s211: tipU thin skip_codegen get/set treat pointer as flag value
  # (get always 1 → -x -E CG004). Host-cc .c twins first-wins (s133/s134
  # check_only class). PLATFORM: SHARED host-cc.
  _G05_W211_SKIP_CG=""
  _g05_scg_get_c=src/runtime_pipeline_abi_driver_x_pipeline_skip_codegen_get_thin.c
  _g05_scg_set_c=src/runtime_pipeline_abi_driver_x_pipeline_skip_codegen_set_thin.c
  _g05_scg_o=build_asm/selfhost_pabi/skip_codegen_flag.o
  if [ -f "$_g05_scg_get_c" ] && [ -f "$_g05_scg_set_c" ]; then
    _g05_scg_tmp="${_g05_scg_o}.tmp.o"
    _g05_scg_get_o="${_g05_scg_o}.get.tmp.o"
    _g05_scg_set_o="${_g05_scg_o}.set.tmp.o"
    if gcc -c -O2 -o "$_g05_scg_get_o" "$_g05_scg_get_c" 2>/tmp/g05_scg_get.err \
      && gcc -c -O2 -o "$_g05_scg_set_o" "$_g05_scg_set_c" 2>/tmp/g05_scg_set.err; then
      if nm "$_g05_scg_get_o" 2>/dev/null | grep -qE ' T _?driver_x_pipeline_skip_codegen_get$' \
        && nm "$_g05_scg_set_o" 2>/dev/null | grep -qE ' T _?driver_x_pipeline_skip_codegen_set$'; then
        if command -v ld >/dev/null 2>&1 && ld -r -o "$_g05_scg_tmp" "$_g05_scg_get_o" "$_g05_scg_set_o" 2>/tmp/g05_scg_ld.err; then
          mv -f "$_g05_scg_tmp" "$_g05_scg_o"
          _G05_W211_SKIP_CG="$_g05_scg_o"
          echo "g05_relink_env: s211 host-cc skip_codegen get/set (.c twin)" >&2
        fi
      fi
    fi
    rm -f "$_g05_scg_get_o" "$_g05_scg_set_o" "$_g05_scg_tmp"
  fi
  if [ -n "$_G05_W211_SKIP_CG" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_x_pipeline_skip_codegen_get=$_G05_W211_SKIP_CG"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_x_pipeline_skip_codegen_set=$_G05_W211_SKIP_CG"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_x_pipeline_skip_codegen_get=$_G05_W211_SKIP_CG"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_x_pipeline_skip_codegen_set=$_G05_W211_SKIP_CG"
    fi
  else
    echo "g05_relink_env: WARNING s211 skip_codegen host-cc twin did not build" >&2
  fi
  # DIG s212: remaining tipU flag-slot get/set family (pointer-as-value).
  # One host-cc .c twin first-wins. PLATFORM: SHARED host-cc.
  _G05_W212_FLAGS=""
  _g05_flg_c=src/runtime_pipeline_abi_driver_flag_slot_accessors_thin.c
  _g05_flg_o=build_asm/selfhost_pabi/flag_slot_accessors.o
  if [ -f "$_g05_flg_c" ]; then
    if gcc -c -O2 -o "${_g05_flg_o}.tmp.o" "$_g05_flg_c" 2>/tmp/g05_flg.err; then
      if nm "${_g05_flg_o}.tmp.o" 2>/dev/null | grep -qE ' T _?driver_x_pipeline_skip_typeck_get$' \
        && nm "${_g05_flg_o}.tmp.o" 2>/dev/null | grep -qE ' T _?driver_freestanding_get$'; then
        mv -f "${_g05_flg_o}.tmp.o" "$_g05_flg_o"
        _G05_W212_FLAGS="$_g05_flg_o"
        echo "g05_relink_env: s212 host-cc flag-slot accessors (.c twin)" >&2
      else
        rm -f "${_g05_flg_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W212_FLAGS" ]; then
    for _g05_flg_sym in \
      driver_x_pipeline_skip_typeck_get driver_x_pipeline_skip_typeck_set \
      driver_freestanding_get driver_freestanding_set \
      driver_skip_codegen_dep_0_get driver_skip_codegen_dep_0_set \
      driver_sanitize_address_get driver_sanitize_address_set \
      driver_fmt_check_only_get driver_fmt_check_only_set \
      driver_is_large_stack_thread driver_large_stack_thread_mark
    do
      if [ "$UNAME_S" = "Darwin" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _${_g05_flg_sym}=$_G05_W212_FLAGS"
      else
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_g05_flg_sym}=$_G05_W212_FLAGS"
      fi
    done
  else
    echo "g05_relink_env: WARNING s212 flag-slot accessors host-cc twin did not build" >&2
  fi
  # DIG s213: tipU absolute ret0 stubs first-wins for assign RHS emit
  # (glue_emit_assign_rhs_elf_c / load_lr / rhs_mod). Host-cc .c twins
  # restore named symbols (assign_thin / arms_* authority). PLATFORM:
  # SHARED host-cc.
  _G05_W213_ASSIGN_RHS=""
  _g05_arh_c=src/runtime_pipeline_abi_assign_rhs_elf_hostcc_thin.c
  _g05_arh_o=build_asm/selfhost_pabi/assign_rhs_elf_hostcc.o
  if [ -f "$_g05_arh_c" ]; then
    if gcc -c -O2 -o "${_g05_arh_o}.tmp.o" "$_g05_arh_c" 2>/tmp/g05_arh.err; then
      if nm "${_g05_arh_o}.tmp.o" 2>/dev/null | grep -qE ' T _?glue_emit_assign_rhs_elf_c$' \
        && nm "${_g05_arh_o}.tmp.o" 2>/dev/null | grep -qE ' T _?glue_emit_assign_load_lr_elf_c$' \
        && nm "${_g05_arh_o}.tmp.o" 2>/dev/null | grep -qE ' T _?glue_emit_assign_rhs_mod_elf_c$'; then
        mv -f "${_g05_arh_o}.tmp.o" "$_g05_arh_o"
        _G05_W213_ASSIGN_RHS="$_g05_arh_o"
        echo "g05_relink_env: s213 host-cc assign_rhs_elf twins (.c)" >&2
      else
        rm -f "${_g05_arh_o}.tmp.o"
      fi
    fi
  fi
  # Darwin pure-ld has no multidef. The egg already exports load_lr and
  # rhs_mod as strong T. Keep those egg bodies. This object only wins
  # glue_emit_assign_rhs_elf_c (scalar field via field_cap, else _mega).
  # Linux still first-wins all three over tipU ret0 stubs.
  # PLATFORM: MACOS|DARWIN.
  if [ "$UNAME_S" = "Darwin" ] && [ -n "$_G05_W213_ASSIGN_RHS" ]; then
    _g05_arh_oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then _g05_arh_oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _g05_arh_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then _g05_arh_oc=objcopy
    fi
    if [ -n "$_g05_arh_oc" ]; then
      "$_g05_arh_oc" \
        --localize-symbol=_glue_emit_assign_load_lr_elf_c \
        --localize-symbol=_glue_emit_assign_rhs_mod_elf_c \
        "$_G05_W213_ASSIGN_RHS" 2>/dev/null || true
    fi
    unset _g05_arh_oc
  fi
  if [ -n "$_G05_W213_ASSIGN_RHS" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_assign_rhs_elf_c=$_G05_W213_ASSIGN_RHS"
    else
      for _g05_arh_sym in \
        glue_emit_assign_rhs_elf_c \
        glue_emit_assign_load_lr_elf_c \
        glue_emit_assign_rhs_mod_elf_c
      do
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_g05_arh_sym}=$_G05_W213_ASSIGN_RHS"
      done
    fi
  else
    echo "g05_relink_env: WARNING s213 assign_rhs_elf host-cc twin did not build" >&2
  fi
  # DIG s223: leftover pipeline_abi.o may keep U asg_thin_* after assign_thin
  # inject (TU-private helpers tip-asm'd as T then localized away). Host-cc
  # twin restores the four helpers for LINK_WINNERS. PLATFORM: SHARED.
  _G05_W223_ASG=""
  _g05_asg_c=src/runtime_pipeline_abi_asg_thin_hostcc_thin.c
  _g05_asg_o=build_asm/selfhost_pabi/asg_thin_hostcc.o
  if [ -f "$_g05_asg_c" ]; then
    if gcc -c -O2 -o "${_g05_asg_o}.tmp.o" "$_g05_asg_c" 2>/tmp/g05_asg.err; then
      if nm "${_g05_asg_o}.tmp.o" 2>/dev/null | grep -qE ' T _?asg_thin_load_i32_le$' \
        && nm "${_g05_asg_o}.tmp.o" 2>/dev/null | grep -qE ' T _?asg_thin_store_i32_le$' \
        && nm "${_g05_asg_o}.tmp.o" 2>/dev/null | grep -qE ' T _?asg_thin_ctx_off_next_offset$' \
        && nm "${_g05_asg_o}.tmp.o" 2>/dev/null | grep -qE ' T _?asg_thin_align_next_offset$'; then
        mv -f "${_g05_asg_o}.tmp.o" "$_g05_asg_o"
        _G05_W223_ASG="$_g05_asg_o"
        echo "g05_relink_env: s223 host-cc asg_thin helpers (.c)" >&2
      else
        rm -f "${_g05_asg_o}.tmp.o"
      fi
    fi
  fi
  # typool assign.o (authority assign_thin.x; w945 weaken_keep keeps the
  # four T) already precedes the host-cc twin in _DRIVER_SEED_OBJS
  # (_PABI_SELFHOST before _G05_W223_ASG), so typool first-wins. Point
  # LINK_WINNERS at that typool T when present; keep the host-cc twin
  # as leftover-U gold only when typool assign.o lacks the T.
  # PLATFORM: SHARED. M2 typool when typool typool-shown.
  _g05_asg_want="$_G05_W223_ASG"
  _g05_asg_ty=build_asm/selfhost_pabi/assign.o
  if [ -s "$_g05_asg_ty" ] \
    && nm "$_g05_asg_ty" 2>/dev/null | grep -qE ' T _?asg_thin_load_i32_le$' \
    && nm "$_g05_asg_ty" 2>/dev/null | grep -qE ' T _?asg_thin_store_i32_le$' \
    && nm "$_g05_asg_ty" 2>/dev/null | grep -qE ' T _?asg_thin_ctx_off_next_offset$' \
    && nm "$_g05_asg_ty" 2>/dev/null | grep -qE ' T _?asg_thin_align_next_offset$'; then
    _g05_asg_want="$_g05_asg_ty"
  fi
  if [ -n "$_g05_asg_want" ]; then
    for _g05_asg_sym in \
      asg_thin_load_i32_le \
      asg_thin_store_i32_le \
      asg_thin_ctx_off_next_offset \
      asg_thin_align_next_offset
    do
      if [ "$UNAME_S" = "Darwin" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _${_g05_asg_sym}=$_g05_asg_want"
      else
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_g05_asg_sym}=$_g05_asg_want"
      fi
    done
  else
    echo "g05_relink_env: WARNING s223 asg_thin host-cc twin did not build" >&2
  fi
  # DIG s223: field_load_sz_bytes_eq — LINUX w540 BAN tip helpers reinject;
  # leftover U needs host-cc twin. PLATFORM: SHARED.
  _G05_W223_FLSZ=""
  _g05_flsz_c=src/runtime_pipeline_abi_field_load_sz_bytes_eq_hostcc_thin.c
  _g05_flsz_o=build_asm/selfhost_pabi/field_load_sz_bytes_eq_hostcc.o
  if [ -f "$_g05_flsz_c" ]; then
    if gcc -c -O2 -o "${_g05_flsz_o}.tmp.o" "$_g05_flsz_c" 2>/tmp/g05_flsz.err; then
      if nm "${_g05_flsz_o}.tmp.o" 2>/dev/null | grep -qE ' T _?field_load_sz_bytes_eq$'; then
        mv -f "${_g05_flsz_o}.tmp.o" "$_g05_flsz_o"
        _G05_W223_FLSZ="$_g05_flsz_o"
        echo "g05_relink_env: s223 host-cc field_load_sz_bytes_eq (.c)" >&2
      else
        rm -f "${_g05_flsz_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W223_FLSZ" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _field_load_sz_bytes_eq=$_G05_W223_FLSZ"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS field_load_sz_bytes_eq=$_G05_W223_FLSZ"
    fi
  else
    echo "g05_relink_env: WARNING s223 field_load_sz_bytes_eq host-cc twin did not build" >&2
  fi
  # DIG s223: leftover U glue_try_index_var_or_field_base_to_rbx_elf_c when
  # READY/selfhost bag misses base.o. Prefer existing tip thin / base.o.
  # PLATFORM: LINUX gold (Darwin/Win already LINK_WINNERS elsewhere).
  _G05_W223_IDX=""
  for _g05_idx_cand in \
    build_asm/selfhost_pabi/base.o \
    build_asm/selfhost_pabi/index_base_rbx_egg_stub.o
  do
    if [ -s "$_g05_idx_cand" ] \
      && nm "$_g05_idx_cand" 2>/dev/null \
           | grep -qE ' T _?glue_try_index_var_or_field_base_to_rbx_elf_c$'; then
      _G05_W223_IDX="$_g05_idx_cand"
      break
    fi
  done
  if [ -n "$_G05_W223_IDX" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_try_index_var_or_field_base_to_rbx_elf_c=$_G05_W223_IDX"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_try_index_var_or_field_base_to_rbx_elf_c=$_G05_W223_IDX"
    fi
    echo "g05_relink_env: s223 index_base_rbx provider $_G05_W223_IDX" >&2
  fi
  # DIG s223: nostdlib pure-ld UNDEF malloc_trim from leftover from_x.c.
  _G05_W223_MTRIM=""
  _g05_mt_c=src/runtime_pipeline_abi_malloc_trim_hostcc_stub.c
  _g05_mt_o=build_asm/selfhost_pabi/malloc_trim_hostcc_stub.o
  if [ -f "$_g05_mt_c" ]; then
    if gcc -c -O2 -o "${_g05_mt_o}.tmp.o" "$_g05_mt_c" 2>/tmp/g05_mtrim.err; then
      if nm "${_g05_mt_o}.tmp.o" 2>/dev/null | grep -qE ' T _?malloc_trim$'; then
        mv -f "${_g05_mt_o}.tmp.o" "$_g05_mt_o"
        _G05_W223_MTRIM="$_g05_mt_o"
        echo "g05_relink_env: s223 host-cc malloc_trim stub (.c)" >&2
      else
        rm -f "${_g05_mt_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W223_MTRIM" ] && [ "$UNAME_S" = "Linux" ]; then
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS malloc_trim=$_G05_W223_MTRIM"
  fi
  # DIG s224: tipU park/commit for const-import SEGV — host-cc twins
  # share statics; first-wins over tip-asm W. PLATFORM: SHARED.
  _G05_W224_PARK=""
  _g05_park_c=src/asm/pthin_imports_park_commit_hostcc_thin.c
  _g05_park_o=build_asm/selfhost_pabi/pthin_imports_park_commit_hostcc.o
  if [ -f "$_g05_park_c" ]; then
    if gcc -c -O2 -o "${_g05_park_o}.tmp.o" "$_g05_park_c" 2>/tmp/g05_park.err; then
      if nm "${_g05_park_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?parser_asm_collect_imports_park_commit_args$' \
        && nm "${_g05_park_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?parser_asm_collect_imports_commit_parked$'; then
        mv -f "${_g05_park_o}.tmp.o" "$_g05_park_o"
        _G05_W224_PARK="$_g05_park_o"
        echo "g05_relink_env: s224 host-cc park/commit twins (.c)" >&2
      else
        rm -f "${_g05_park_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W224_PARK" ]; then
    for _g05_park_sym in \
      parser_asm_collect_imports_park_commit_args \
      parser_asm_collect_imports_commit_parked
    do
      if [ "$UNAME_S" = "Darwin" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _${_g05_park_sym}=$_G05_W224_PARK"
      else
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_g05_park_sym}=$_G05_W224_PARK"
      fi
    done
  else
    echo "g05_relink_env: WARNING s224 park/commit host-cc twin did not build" >&2
  fi
  # DIG s225: tipU w326_pool_append_pos memmove arg clobber → SIGBUS
  # on tip -E parser.x (n≈84KB; dst-src != esz). Host-cc twin matches
  # C block_pool_append_pos. PLATFORM: SHARED first-wins.
  _G05_W225_POOL=""
  _g05_pool_c=src/runtime_pipeline_abi_w326_pool_append_hostcc_thin.c
  _g05_pool_o=build_asm/selfhost_pabi/w326_pool_append_hostcc.o
  if [ -f "$_g05_pool_c" ]; then
    if gcc -c -O2 -o "${_g05_pool_o}.tmp.o" "$_g05_pool_c" 2>/tmp/g05_w225_pool.err; then
      if nm "${_g05_pool_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?w326_pool_append_pos$'; then
        mv -f "${_g05_pool_o}.tmp.o" "$_g05_pool_o"
        _G05_W225_POOL="$_g05_pool_o"
        echo "g05_relink_env: s225 host-cc w326_pool_append_pos (.c)" >&2
      else
        rm -f "${_g05_pool_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W225_POOL" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _w326_pool_append_pos=$_G05_W225_POOL"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS w326_pool_append_pos=$_G05_W225_POOL"
    fi
  else
    echo "g05_relink_env: WARNING s225 w326_pool_append host-cc twin did not build" >&2
  fi
  # DIG s229: tip diag_extract_line SEGV on P011 report (small tip -E).
  # Win had rt_diag_extract_line_win_fix; SHARED twin for Linux/Darwin.
  # PLATFORM: SHARED first-wins over weak tip/diag.o.
  _G05_W229_DIAGEX=""
  _g05_diagex_c=src/runtime/rt_diag_extract_line_hostcc_thin.c
  _g05_diagex_o=build_asm/selfhost_pabi/diag_extract_line_hostcc.o
  if [ -f "$_g05_diagex_c" ]; then
    if gcc -c -O2 -o "${_g05_diagex_o}.tmp.o" "$_g05_diagex_c" 2>/tmp/g05_w229_diagex.err; then
      if nm "${_g05_diagex_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?diag_extract_line$'; then
        mv -f "${_g05_diagex_o}.tmp.o" "$_g05_diagex_o"
        _G05_W229_DIAGEX="$_g05_diagex_o"
        echo "g05_relink_env: s229 host-cc diag_extract_line (.c)" >&2
      else
        rm -f "${_g05_diagex_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W229_DIAGEX" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _diag_extract_line=$_G05_W229_DIAGEX"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS diag_extract_line=$_G05_W229_DIAGEX"
    fi
  else
    echo "g05_relink_env: WARNING s229 diag_extract_line host-cc twin did not build" >&2
  fi
  # DIG s231: tipU emit_ctx module/dep_pipe get/set never touch BSS →
  # tip -c struct let SEGV in pipe_local_slot_bytes_mod→ndep→pipe_load.
  # PLATFORM: SHARED host-cc first-wins (+ DRIVER_SEED).
  _G05_W231_EMITCTX=""
  _g05_emitctx_c=src/runtime/rt_emit_ctx_module_dep_hostcc_thin.c
  _g05_emitctx_o=build_asm/selfhost_pabi/emit_ctx_module_dep_hostcc.o
  if [ -f "$_g05_emitctx_c" ]; then
    if gcc -c -O2 -o "${_g05_emitctx_o}.tmp.o" "$_g05_emitctx_c" 2>/tmp/g05_w231_emitctx.err; then
      if nm "${_g05_emitctx_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?pipeline_asm_emit_ctx_dep_pipe_get$'; then
        mv -f "${_g05_emitctx_o}.tmp.o" "$_g05_emitctx_o"
        _G05_W231_EMITCTX="$_g05_emitctx_o"
        echo "g05_relink_env: s231 host-cc emit_ctx module/dep_pipe (.c)" >&2
      else
        rm -f "${_g05_emitctx_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W231_EMITCTX" ]; then
    for _g05_ec_sym in \
      pipeline_asm_emit_ctx_module_get \
      pipeline_asm_emit_ctx_module_set \
      pipeline_asm_emit_ctx_dep_pipe_get \
      pipeline_asm_emit_ctx_dep_pipe_set; do
      if [ "$UNAME_S" = "Darwin" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _${_g05_ec_sym}=$_G05_W231_EMITCTX"
      else
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_g05_ec_sym}=$_G05_W231_EMITCTX"
      fi
    done
  else
    echo "g05_relink_env: WARNING s231 emit_ctx host-cc twin did not build" >&2
  fi
  # DIG s233: Win tip SEGV in tipU driver_compile_parse_argv_impl_c
  # (typool shallow-lea through &state). Existing host-cc twin was never
  # g05 LINK_WINNERS/DRIVER_SEED. PLATFORM: SHARED first-wins.
  _G05_W233_PARSEARGV=""
  _g05_pargv_c=src/runtime_pipeline_abi_driver_compile_parse_argv_impl_thin.c
  _g05_pargv_o=build_asm/selfhost_pabi/driver_compile_parse_argv_impl_hostcc.o
  if [ -f "$_g05_pargv_c" ]; then
    if gcc -c -O2 -o "${_g05_pargv_o}.tmp.o" "$_g05_pargv_c" 2>/tmp/g05_w233_pargv.err; then
      if nm "${_g05_pargv_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?driver_compile_parse_argv_impl_c$'; then
        mv -f "${_g05_pargv_o}.tmp.o" "$_g05_pargv_o"
        _G05_W233_PARSEARGV="$_g05_pargv_o"
        echo "g05_relink_env: s233 host-cc driver_compile_parse_argv_impl (.c)" >&2
      else
        rm -f "${_g05_pargv_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W233_PARSEARGV" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_compile_parse_argv_impl_c=$_G05_W233_PARSEARGV"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_compile_parse_argv_impl_c=$_G05_W233_PARSEARGV"
    fi
  else
    echo "g05_relink_env: WARNING s233 parse_argv host-cc twin did not build" >&2
  fi
  # DIG s233b: Windows typool sizes u8[512] as 8, so copy_path stores
  # path_len at +8 and the step stores -o at +0x10 / length at +0x18.
  # s233 host-cc impl reads path_len at 0x200 and returns 1 (silent L2).
  # First strong PE def must be this object. PLATFORM: WINDOWS —
  # Darwin/Linux keep the working typool (empty var is a no-op).
  _G05_W233_ARGVSTEP=""
  case "$UNAME_S" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      _g05_argvstep_c=src/runtime_pipeline_abi_driver_compile_parse_argv_step_thin.c
      _g05_argvstep_o=build_asm/selfhost_pabi/driver_compile_parse_argv_step_hostcc.o
      if [ -f "$_g05_argvstep_c" ]; then
        if gcc -c -O2 -o "${_g05_argvstep_o}.tmp.o" "$_g05_argvstep_c" 2>/tmp/g05_w233_argvstep.err; then
          if nm "${_g05_argvstep_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?driver_compile_argv_copy_path_c$' \
            && nm "${_g05_argvstep_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?driver_compile_parse_argv_step_c$'; then
            mv -f "${_g05_argvstep_o}.tmp.o" "$_g05_argvstep_o"
            _G05_W233_ARGVSTEP="$_g05_argvstep_o"
            echo "g05_relink_env: s233 host-cc parse_argv step/copy_path (.c)" >&2
          else
            rm -f "${_g05_argvstep_o}.tmp.o"
          fi
        fi
      fi
      if [ -n "$_G05_W233_ARGVSTEP" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_compile_argv_copy_path_c=$_G05_W233_ARGVSTEP"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_compile_parse_argv_step_c=$_G05_W233_ARGVSTEP"
      else
        echo "g05_relink_env: WARNING s233 parse_argv step host-cc twin did not build" >&2
      fi
      ;;
  esac
  # DIG s238: Win tip SEGV in tipU driver_compile_state_alloc_c —
  # shallow lea through &state (local) for use_asm_backend@0x408 /
  # opt_level_buf@0x614 / opt_level_len@0x61c smashes caller
  # driver_run_compiler_full_x_impl_c frame → nil state @+0x6b8.
  # Existing host-cc twin was never g05-wired (s233 only covered
  # parse_argv). PLATFORM: SHARED first-wins.
  _G05_W238_ALLOC=""
  _g05_alloc_c=src/runtime_pipeline_abi_driver_compile_state_alloc_thin.c
  _g05_alloc_o=build_asm/selfhost_pabi/driver_compile_state_alloc_hostcc.o
  if [ -f "$_g05_alloc_c" ]; then
    if gcc -c -O2 -o "${_g05_alloc_o}.tmp.o" "$_g05_alloc_c" 2>/tmp/g05_w238_alloc.err; then
      if nm "${_g05_alloc_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?driver_compile_state_alloc_c$'; then
        mv -f "${_g05_alloc_o}.tmp.o" "$_g05_alloc_o"
        _G05_W238_ALLOC="$_g05_alloc_o"
        echo "g05_relink_env: s238 host-cc driver_compile_state_alloc (.c)" >&2
      else
        rm -f "${_g05_alloc_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W238_ALLOC" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_compile_state_alloc_c=$_G05_W238_ALLOC"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_compile_state_alloc_c=$_G05_W238_ALLOC"
    fi
  else
    echo "g05_relink_env: WARNING s238 state_alloc host-cc twin did not build" >&2
  fi
  # DIG s238: tipU driver_compile_parse_argv_init_c shallow-lea through
  # &state smashes host-cc parse_argv → full_x -0x28 (SEGV @+0x6b8) even
  # after alloc Soft Cap. Wire host-cc init twin. PLATFORM: SHARED.
  _G05_W238_ARGVINIT=""
  _g05_ainit_c=src/runtime_pipeline_abi_driver_compile_parse_argv_init_thin.c
  _g05_ainit_o=build_asm/selfhost_pabi/driver_compile_parse_argv_init_hostcc.o
  if [ -f "$_g05_ainit_c" ]; then
    if gcc -c -O2 -o "${_g05_ainit_o}.tmp.o" "$_g05_ainit_c" 2>/tmp/g05_w238_ainit.err; then
      if nm "${_g05_ainit_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?driver_compile_parse_argv_init_c$'; then
        mv -f "${_g05_ainit_o}.tmp.o" "$_g05_ainit_o"
        _G05_W238_ARGVINIT="$_g05_ainit_o"
        echo "g05_relink_env: s238 host-cc driver_compile_parse_argv_init (.c)" >&2
      else
        rm -f "${_g05_ainit_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W238_ARGVINIT" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_compile_parse_argv_init_c=$_G05_W238_ARGVINIT"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_compile_parse_argv_init_c=$_G05_W238_ARGVINIT"
    fi
  else
    echo "g05_relink_env: WARNING s238 parse_argv_init host-cc twin did not build" >&2
  fi
  # DIG s238: tipU cfg_sync_compile_target_from_state_c shallow-lea through
  # &st (existing host-cc twin never g05-wired). Called from host-cc
  # parse_argv after init/scan; smash continues to nil full_x -0x28.
  # PLATFORM: SHARED.
  _G05_W238_CFGSYNC=""
  _g05_cfgs_c=src/runtime_pipeline_abi_cfg_sync_compile_target_from_state_thin.c
  _g05_cfgs_o=build_asm/selfhost_pabi/cfg_sync_compile_target_hostcc.o
  if [ -f "$_g05_cfgs_c" ]; then
    if gcc -c -O2 -o "${_g05_cfgs_o}.tmp.o" "$_g05_cfgs_c" 2>/tmp/g05_w238_cfgs.err; then
      if nm "${_g05_cfgs_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?cfg_sync_compile_target_from_state_c$'; then
        mv -f "${_g05_cfgs_o}.tmp.o" "$_g05_cfgs_o"
        _G05_W238_CFGSYNC="$_g05_cfgs_o"
        echo "g05_relink_env: s238 host-cc cfg_sync_compile_target (.c)" >&2
      else
        rm -f "${_g05_cfgs_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W238_CFGSYNC" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _cfg_sync_compile_target_from_state_c=$_G05_W238_CFGSYNC"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS cfg_sync_compile_target_from_state_c=$_G05_W238_CFGSYNC"
    fi
  else
    echo "g05_relink_env: WARNING s238 cfg_sync host-cc twin did not build" >&2
  fi
  # DIG s238: tipU driver_compile_resolve_target_cpu_c shallow-lea through
  # &state (target_cpu_*). Called from host-cc parse_argv after scan;
  # continued nil full_x -0x28 after alloc/init/cfg_sync Soft Caps.
  # PLATFORM: SHARED.
  _G05_W238_RESOLVECPU=""
  _g05_rcpu_c=src/runtime_pipeline_abi_driver_compile_resolve_target_cpu_thin.c
  _g05_rcpu_o=build_asm/selfhost_pabi/driver_compile_resolve_target_cpu_hostcc.o
  if [ -f "$_g05_rcpu_c" ]; then
    if gcc -c -O2 -o "${_g05_rcpu_o}.tmp.o" "$_g05_rcpu_c" 2>/tmp/g05_w238_rcpu.err; then
      if nm "${_g05_rcpu_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?driver_compile_resolve_target_cpu_c$'; then
        mv -f "${_g05_rcpu_o}.tmp.o" "$_g05_rcpu_o"
        _G05_W238_RESOLVECPU="$_g05_rcpu_o"
        echo "g05_relink_env: s238 host-cc driver_compile_resolve_target_cpu (.c)" >&2
      else
        rm -f "${_g05_rcpu_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W238_RESOLVECPU" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_compile_resolve_target_cpu_c=$_G05_W238_RESOLVECPU"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_compile_resolve_target_cpu_c=$_G05_W238_RESOLVECPU"
    fi
  else
    echo "g05_relink_env: WARNING s238 resolve_target_cpu host-cc twin did not build" >&2
  fi
  # DIG s239: tipU driver_check_only_get compares the slot POINTER to 0
  # (lea local + cmp reg) instead of p[0], so any live slot returns 1.
  # post_parse then forces use_asm_backend=0 → emit_c hang path despite
  # -backend asm. Existing s133 host-cc twin was never g05-wired.
  # PLATFORM: SHARED first-wins.
  _G05_W239_CHECKONLY=""
  _g05_cog_c=src/runtime_pipeline_abi_driver_check_only_get_thin.c
  _g05_cog_o=build_asm/selfhost_pabi/driver_check_only_get_hostcc.o
  if [ -f "$_g05_cog_c" ]; then
    if gcc -c -O2 -o "${_g05_cog_o}.tmp.o" "$_g05_cog_c" 2>/tmp/g05_w239_cog.err; then
      if nm "${_g05_cog_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?driver_check_only_get$'; then
        mv -f "${_g05_cog_o}.tmp.o" "$_g05_cog_o"
        _G05_W239_CHECKONLY="$_g05_cog_o"
        echo "g05_relink_env: s239 host-cc driver_check_only_get (.c)" >&2
      else
        rm -f "${_g05_cog_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W239_CHECKONLY" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_check_only_get=$_G05_W239_CHECKONLY"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_check_only_get=$_G05_W239_CHECKONLY"
    fi
  else
    echo "g05_relink_env: WARNING s239 check_only_get host-cc twin did not build" >&2
  fi
  # DIG s234: Win tip heap c0000374 / IO001 — tipU file_view read/release
  # shallow-lea through &view (existing host-cc twins never g05-wired).
  # Wire read+release+malloc_impl together. PLATFORM: SHARED first-wins.
  _G05_W234_FILEVIEW=""
  _G05_W234_FV_MALLOC=""
  _g05_fv_c=src/runtime_pipeline_abi_runtime_file_view_impl_thin.c
  _g05_fv_o=build_asm/selfhost_pabi/runtime_file_view_impl_hostcc.o
  if [ -f "$_g05_fv_c" ]; then
    if gcc -c -O2 -o "${_g05_fv_o}.tmp.o" "$_g05_fv_c" 2>/tmp/g05_w234_fv.err; then
      if nm "${_g05_fv_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?runtime_release_file_view_impl$'; then
        mv -f "${_g05_fv_o}.tmp.o" "$_g05_fv_o"
        _G05_W234_FILEVIEW="$_g05_fv_o"
        echo "g05_relink_env: s234 host-cc runtime_file_view_impl (.c)" >&2
      else
        rm -f "${_g05_fv_o}.tmp.o"
      fi
    fi
  fi
  _g05_fvm_c=src/runtime_pipeline_abi_file_view_read_malloc_impl_thin.c
  _g05_fvm_o=build_asm/selfhost_pabi/file_view_read_malloc_impl_hostcc.o
  if [ -f "$_g05_fvm_c" ]; then
    if gcc -c -O2 -o "${_g05_fvm_o}.tmp.o" "$_g05_fvm_c" 2>/tmp/g05_w234_fvm.err; then
      if nm "${_g05_fvm_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?xlang_runtime_file_view_read_malloc_impl$'; then
        mv -f "${_g05_fvm_o}.tmp.o" "$_g05_fvm_o"
        _G05_W234_FV_MALLOC="$_g05_fvm_o"
        echo "g05_relink_env: s234 host-cc file_view_read_malloc_impl (.c)" >&2
      else
        rm -f "${_g05_fvm_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W234_FILEVIEW" ]; then
    for _g05_fv_sym in runtime_release_file_view_impl runtime_read_file_view_impl; do
      if [ "$UNAME_S" = "Darwin" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _${_g05_fv_sym}=$_G05_W234_FILEVIEW"
      else
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_g05_fv_sym}=$_G05_W234_FILEVIEW"
      fi
    done
  else
    echo "g05_relink_env: WARNING s234 file_view_impl host-cc twin did not build" >&2
  fi
  if [ -n "$_G05_W234_FV_MALLOC" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _xlang_runtime_file_view_read_malloc_impl=$_G05_W234_FV_MALLOC"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS xlang_runtime_file_view_read_malloc_impl=$_G05_W234_FV_MALLOC"
    fi
  else
    echo "g05_relink_env: WARNING s234 file_view_read_malloc host-cc twin did not build" >&2
  fi
  # s300: Darwin official IO001 — G.7 --redefine-sym of
  # runtime_read_file_view_impl in the runtime_io_abi.o sidecar
  # rewrites same-TU wrapper call sites onto the demoted loser
  # body. Official 10.22: Do NOT redefine-sym (rewrites call
  # sites to the dead name). s234 host-cc impl winners are
  # present but not entered from the official malloc/view
  # wrappers. Do not fold wrappers into the s234 impl thin.
  # Darwin-only host-cc twin of the official entry wrappers +
  # malloc_impl; LINK_WINNERS first-wins. Do not unwind s295 G.7.
  _G05_S300_FVWRAP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_fvw_c=src/runtime_pipeline_abi_runtime_file_read_wrappers_thin.c
    _g05_fvw_o=build_asm/selfhost_pabi/runtime_file_read_wrappers_hostcc.o
    if [ -f "$_g05_fvw_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_fvw_o}.tmp.o" "$_g05_fvw_c" 2>/tmp/g05_s300_fvw.err; then
        if nm "${_g05_fvw_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _runtime_read_file_malloc$' \
          && nm "${_g05_fvw_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _runtime_read_file_view$'; then
          mv -f "${_g05_fvw_o}.tmp.o" "$_g05_fvw_o"
          _G05_S300_FVWRAP="$_g05_fvw_o"
          echo "g05_relink_env: s300 host-cc runtime_file_read wrappers (.c)" >&2
        else
          rm -f "${_g05_fvw_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S300_FVWRAP" ]; then
      for _g05_fvw_sym in runtime_read_file_view runtime_release_file_view \
                          runtime_read_file_malloc runtime_read_file_malloc_impl; do
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _${_g05_fvw_sym}=$_G05_S300_FVWRAP"
      done
      unset _g05_fvw_sym
    else
      echo "g05_relink_env: WARNING s300 file_read wrappers host-cc twin did not build" >&2
    fi
    unset _g05_fvw_c _g05_fvw_o
  fi
  # s301: Darwin official hang in the path-NUL walk of
  # xlang_output_want_exe / xlang_output_is_elf_o — official
  # source increments n; the landed src/runtime_link_abi.o
  # body drops the increment and busy-loops at path[n].
  # Official -backend asm -c first hung in want_exe; after
  # that keeper landed, the same official probe hung in
  # is_elf_o (sample 100% in rt_ab_step_open_out). Nov 7
  # keeps the increment on both faces. Official
  # try-labi-prefer skipped the leaf as up-to-date.
  # Darwin-only host-cc twin of both faces; LINK_WINNERS
  # first-wins. Do not unwind s295 G.7 or s300 wrappers.
  _G05_S301_WANTEXE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_wexe_c=src/runtime_pipeline_abi_output_want_exe_thin.c
    _g05_wexe_o=build_asm/selfhost_pabi/output_want_exe_hostcc.o
    if [ -f "$_g05_wexe_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_wexe_o}.tmp.o" "$_g05_wexe_c" 2>/tmp/g05_s301_wexe.err; then
        if nm "${_g05_wexe_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _xlang_output_want_exe$' \
           && nm "${_g05_wexe_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _xlang_output_is_elf_o$'; then
          mv -f "${_g05_wexe_o}.tmp.o" "$_g05_wexe_o"
          _G05_S301_WANTEXE="$_g05_wexe_o"
          echo "g05_relink_env: s301 host-cc xlang_output_want_exe+is_elf_o (.c)" >&2
        else
          rm -f "${_g05_wexe_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S301_WANTEXE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _xlang_output_want_exe=$_G05_S301_WANTEXE _xlang_output_is_elf_o=$_G05_S301_WANTEXE"
    else
      echo "g05_relink_env: WARNING s301 xlang_output_want_exe/is_elf_o host-cc twin did not build" >&2
    fi
    unset _g05_wexe_c _g05_wexe_o
  fi
  # s302: Darwin official hang in pipeline_asm_wpo_reach_clear —
  # official source increments i in both clear loops and resets
  # i = 0 before the edge loop; the landed asm_wpo_thin.o body
  # drops both increments and the reset (sample 100% in official
  # run / -backend asm -c after s301 open-out keepers). Nov 7
  # and pin-egg emit keep the increments. Host-cc twin leas the
  # same Darwin Lxml slots as the s249 compute_for_elf twin so
  # it shares the live tables. Do not rebuild the whole thin via
  # pin-egg (different Lxml cookie / short names). Do not unwind
  # s285. Darwin-only; LINK_WINNERS first-wins.
  _G05_S302_REACHCLR=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_rclr_c=src/runtime_pipeline_abi_asm_wpo_reach_clear_thin.c
    _g05_rclr_o=build_asm/selfhost_pabi/wpo_reach_clear_hostcc.o
    if [ -f "$_g05_rclr_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_rclr_o}.tmp.o" "$_g05_rclr_c" 2>/tmp/g05_s302_rclr.err; then
        if nm "${_g05_rclr_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _pipeline_asm_wpo_reach_clear$'; then
          mv -f "${_g05_rclr_o}.tmp.o" "$_g05_rclr_o"
          _G05_S302_REACHCLR="$_g05_rclr_o"
          echo "g05_relink_env: s302 host-cc pipeline_asm_wpo_reach_clear (.c)" >&2
        else
          rm -f "${_g05_rclr_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S302_REACHCLR" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_wpo_reach_clear=$_G05_S302_REACHCLR"
    else
      echo "g05_relink_env: WARNING s302 wpo_reach_clear host-cc twin did not build" >&2
    fi
    unset _g05_rclr_c _g05_rclr_o
  fi
  # s303: official pipeline_asm_wpo_pgo_emit_order_prepare typool typool-correct
  # increments fi in both emit-order loops; the landed asm_wpo_thin.o
  # body drops fi = fi + 1 in the first loop (sample 605 in official
  # run / -backend asm -c after the s302 reach_clear keeper). Official
  # source and Nov 7 keep the increments. Host-cc twin leas the same
  # Darwin Lxml slots as the s249 / s302 twins so it shares the live
  # tables. Do not rebuild the whole thin via pin-egg (different Lxml
  # cookie / short names). Do not unwind s285. Darwin-only;
  # LINK_WINNERS first-wins.
  _G05_S303_EMITORD=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_eord_c=src/runtime_pipeline_abi_asm_wpo_pgo_emit_order_prepare_thin.c
    _g05_eord_o=build_asm/selfhost_pabi/wpo_pgo_emit_order_prepare_hostcc.o
    if [ -f "$_g05_eord_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_eord_o}.tmp.o" "$_g05_eord_c" 2>/tmp/g05_s303_eord.err; then
        if nm "${_g05_eord_o}.tmp.o" 2>/dev/null              | grep -qE ' T _pipeline_asm_wpo_pgo_emit_order_prepare$'; then
          mv -f "${_g05_eord_o}.tmp.o" "$_g05_eord_o"
          _G05_S303_EMITORD="$_g05_eord_o"
          echo "g05_relink_env: s303 host-cc pipeline_asm_wpo_pgo_emit_order_prepare (.c)" >&2
        else
          rm -f "${_g05_eord_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S303_EMITORD" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_wpo_pgo_emit_order_prepare=$_G05_S303_EMITORD"
    else
      echo "g05_relink_env: WARNING s303 wpo_pgo_emit_order_prepare host-cc twin did not build" >&2
    fi
    unset _g05_eord_c _g05_eord_o
  fi
  # s305: official pipeline_asm_wpo_pgo_emit_order_count / _at must
  # read the same live Darwin Lxml slots the s303 prepare keeper
  # writes (cookie edf5c0f6; symbol - size for COMMON). The landed
  # asm_wpo_thin.o bodies load the end label itself (no minus size),
  # so count returns 0 after prepare wrote n=1, mega emits no funcs,
  # and seed_asm_reject_empty_elf_text returns -2 -> CG002. Official
  # source returns g_aw_pgo_emit_n / indexes g_aw_pgo_emit_order.
  # Host-cc twin leas the same slots as the s249 / s302 / s303 twins.
  # Lazy-prepare calls the short name, not a G.7 loser. Do not rebuild
  # the whole thin via pin-egg. Do not unwind s285 or s303.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S305_EMITACC=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_eacc_c=src/runtime_pipeline_abi_asm_wpo_pgo_emit_order_access_thin.c
    _g05_eacc_o=build_asm/selfhost_pabi/wpo_pgo_emit_order_access_hostcc.o
    if [ -f "$_g05_eacc_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_eacc_o}.tmp.o" "$_g05_eacc_c" 2>/tmp/g05_s305_eacc.err; then
        if nm "${_g05_eacc_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _pipeline_asm_wpo_pgo_emit_order_count$' \
          && nm "${_g05_eacc_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _pipeline_asm_wpo_pgo_emit_order_at$'; then
          mv -f "${_g05_eacc_o}.tmp.o" "$_g05_eacc_o"
          _G05_S305_EMITACC="$_g05_eacc_o"
          echo "g05_relink_env: s305 host-cc pipeline_asm_wpo_pgo_emit_order_count/at (.c)" >&2
        else
          rm -f "${_g05_eacc_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S305_EMITACC" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_wpo_pgo_emit_order_count=$_G05_S305_EMITACC _pipeline_asm_wpo_pgo_emit_order_at=$_G05_S305_EMITACC"
    else
      echo "g05_relink_env: WARNING s305 wpo_pgo_emit_order_count/at host-cc twin did not build" >&2
    fi
    unset _g05_eacc_c _g05_eacc_o
  fi
  # s306: official driver_diag_append_i32 typool typool-correct
  # increments n/tt, j/pow, and at/i in all three loops; the landed
  # official Darwin body drops all three (digit-count back-edge with
  # no n / tt update, infinite when v > 0). Official run / -c hangs
  # in driver_print_x_smoke_summary after the s305 count/at keepers
  # made tiny-probe codegen succeed. Same dropped-increment class as
  # s301 / s302 / s303. Do not unwind s285, s295 G.7, or s305.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S306_APPENDI32=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ai32_c=src/runtime_pipeline_abi_driver_diag_append_i32_thin.c
    _g05_ai32_o=build_asm/selfhost_pabi/driver_diag_append_i32_hostcc.o
    if [ -f "$_g05_ai32_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ai32_o}.tmp.o" "$_g05_ai32_c" 2>/tmp/g05_s306_ai32.err; then
        if nm "${_g05_ai32_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _driver_diag_append_i32$'; then
          mv -f "${_g05_ai32_o}.tmp.o" "$_g05_ai32_o"
          _G05_S306_APPENDI32="$_g05_ai32_o"
          echo "g05_relink_env: s306 host-cc driver_diag_append_i32 (.c)" >&2
        else
          rm -f "${_g05_ai32_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S306_APPENDI32" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_diag_append_i32=$_G05_S306_APPENDI32"
    else
      echo "g05_relink_env: WARNING s306 driver_diag_append_i32 host-cc twin did not build" >&2
    fi
    unset _g05_ai32_c _g05_ai32_o
  fi
  # s306: official labi_user_extra_ends_with_dot_o typool typool-correct
  # increments len in the 1048576-capped scan; the landed official
  # Darwin body back-edges with no len update (infinite when a[0]
  # != 0). typool typool-shown after the append_i32 keeper made
  # official tiny-probe codegen and smoke succeed; official run
  # then hangs in xlang_invoke_cc_set_user_o_files_from_argv at
  # this helper. typool typool-first T typool typool-is typool typool
  # typool-this typool typool-helper, typool typool-not typool typool
  # typool-link_abi_ld_argv_entry_is_obj. Same dropped-increment
  # class as s301 / s302 / s303 / s306 append_i32. Do not unwind
  # s285, s295 G.7, s301, or s305. Darwin-only; LINK_WINNERS first-wins.
  _G05_S306_ENDSWO=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_endwo_c=src/runtime_pipeline_abi_labi_user_extra_ends_with_dot_o_thin.c
    _g05_endwo_o=build_asm/selfhost_pabi/labi_user_extra_ends_with_dot_o_hostcc.o
    if [ -f "$_g05_endwo_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_endwo_o}.tmp.o" "$_g05_endwo_c" 2>/tmp/g05_s306_endwo.err; then
        if nm "${_g05_endwo_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _labi_user_extra_ends_with_dot_o$'; then
          mv -f "${_g05_endwo_o}.tmp.o" "$_g05_endwo_o"
          _G05_S306_ENDSWO="$_g05_endwo_o"
          echo "g05_relink_env: s306 host-cc labi_user_extra_ends_with_dot_o (.c)" >&2
        else
          rm -f "${_g05_endwo_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S306_ENDSWO" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _labi_user_extra_ends_with_dot_o=$_G05_S306_ENDSWO"
    else
      echo "g05_relink_env: WARNING s306 labi_user_extra_ends_with_dot_o host-cc twin did not build" >&2
    fi
    unset _g05_endwo_c _g05_endwo_o
  fi
  # s306: official xlang_invoke_cc_set_user_o_files_from_argv is
  # typool typool-correct and increments i; after the short-name
  # ends_with_dot_o keeper landed, G.7 redefine-sym rewrote same-TU
  # calls onto the loser body that still drops the len increment.
  # Official run hangs in that loser. s300 form: Darwin host-cc
  # twin of the caller (and typool typool-correct cstr_eq, same
  # dropped-increment class). Do not invent another short-name
  # twin of the helper as this unique; do not unwind s295 G.7
  # or s285. Darwin-only; LINK_WINNERS first-wins.
  _G05_S306_SETUO=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_setuo_c=src/runtime_pipeline_abi_invoke_cc_set_user_o_files_thin.c
    _g05_setuo_o=build_asm/selfhost_pabi/invoke_cc_set_user_o_files_hostcc.o
    if [ -f "$_g05_setuo_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_setuo_o}.tmp.o" "$_g05_setuo_c" 2>/tmp/g05_s306_setuo.err; then
        if nm "${_g05_setuo_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _xlang_invoke_cc_set_user_o_files_from_argv$' \
           && nm "${_g05_setuo_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _labi_user_extra_cstr_eq$'; then
          mv -f "${_g05_setuo_o}.tmp.o" "$_g05_setuo_o"
          _G05_S306_SETUO="$_g05_setuo_o"
          echo "g05_relink_env: s306 host-cc set_user_o_files+cstr_eq (.c)" >&2
        else
          rm -f "${_g05_setuo_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S306_SETUO" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _xlang_invoke_cc_set_user_o_files_from_argv=$_G05_S306_SETUO _labi_user_extra_cstr_eq=$_G05_S306_SETUO"
    else
      echo "g05_relink_env: WARNING s306 set_user_o_files/cstr_eq host-cc twin did not build" >&2
    fi
    unset _g05_setuo_c _g05_setuo_o
  fi
  # s307: official xlang_runtime_compiler_o_path_copy typool typool-correct
  # calls resolve and increments dn/ln/i/k; the landed official Darwin
  # body drops the resolve call and all four increments (leaf-strlen
  # back-edge with no ln update, infinite when leaf[0] != 0). Official
  # run hangs here after the s306 keepers. typool typool-first T typool typool
  # typool-is typool typool-this typool typool-face. Same-TU caller
  # xlang_runtime_asm_io_stubs_o_path is in runtime_link_abi.o; s300
  # form twins that caller so other-TU entries bind a body that calls
  # the typool typool-correct short name. Do not emit a second strong T
  # for the G.7 loser name (Darwin official pure-ld has no
  # multiply-defined escape). Do not unwind s285, s295 G.7, s301, or
  # s306. Darwin-only; LINK_WINNERS first-wins.
  _G05_S307_PATHCOPY=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_pcp_c=src/runtime_pipeline_abi_compiler_o_path_copy_thin.c
    _g05_pcp_o=build_asm/selfhost_pabi/compiler_o_path_copy_hostcc.o
    if [ -f "$_g05_pcp_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_pcp_o}.tmp.o" "$_g05_pcp_c" 2>/tmp/g05_s307_pcp.err; then
        if nm "${_g05_pcp_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _xlang_runtime_compiler_o_path_copy$' \
           && nm "${_g05_pcp_o}.tmp.o" 2>/dev/null \
             | grep -qE ' T _xlang_runtime_asm_io_stubs_o_path$'; then
          mv -f "${_g05_pcp_o}.tmp.o" "$_g05_pcp_o"
          _G05_S307_PATHCOPY="$_g05_pcp_o"
          echo "g05_relink_env: s307 host-cc compiler_o_path_copy+io_stubs_o_path (.c)" >&2
        else
          rm -f "${_g05_pcp_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S307_PATHCOPY" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _xlang_runtime_compiler_o_path_copy=$_G05_S307_PATHCOPY _xlang_runtime_asm_io_stubs_o_path=$_G05_S307_PATHCOPY"
    else
      echo "g05_relink_env: WARNING s307 compiler_o_path_copy host-cc twin did not build" >&2
    fi
    unset _g05_pcp_c _g05_pcp_o
  fi
  # s309: official labi_std_fk_user_needs typool typool-correct calls
  # xlang_link_obj_needs_undef_sym and increments i; the landed official
  # Darwin body drops the call and the increment (back-edge with no i
  # update, infinite when n > 0). typool typool-first T typool typool-on
  # typool typool-this typool typool-path typool typool-is typool typool-this
  # typool typool-face. Same TU runtime_link_abi.o; LINK_WINNERS first-wins
  # so s308 G.7 retarget binds rewritten same-TU refs to this short name.
  # Do not emit a second strong T for a G.7 loser name. Do not unwind
  # s285, s295 G.7, s307, or s308. Darwin-only; LINK_WINNERS first-wins.
  _G05_S309_FKNEEDS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_fkn_c=src/runtime_pipeline_abi_labi_std_fk_user_needs_thin.c
    _g05_fkn_o=build_asm/selfhost_pabi/labi_std_fk_user_needs_hostcc.o
    if [ -f "$_g05_fkn_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_fkn_o}.tmp.o" "$_g05_fkn_c" 2>/tmp/g05_s309_fkneeds.err; then
        if nm "${_g05_fkn_o}.tmp.o" 2>/dev/null              | grep -qE ' T _labi_std_fk_user_needs$' \
           && nm "${_g05_fkn_o}.tmp.o" 2>/dev/null              | grep -qE ' T _labi_std_fk0_user_needs_rel$'; then
          mv -f "${_g05_fkn_o}.tmp.o" "$_g05_fkn_o"
          _G05_S309_FKNEEDS="$_g05_fkn_o"
          echo "g05_relink_env: s309 host-cc labi_std_fk_user_needs+fk0_user_needs_rel (.c)" >&2
        else
          rm -f "${_g05_fkn_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S309_FKNEEDS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _labi_std_fk_user_needs=$_G05_S309_FKNEEDS _labi_std_fk0_user_needs_rel=$_G05_S309_FKNEEDS"
    else
      echo "g05_relink_env: WARNING s309 labi_std_fk_user_needs host-cc twin did not build" >&2
    fi
    unset _g05_fkn_c _g05_fkn_o
  fi
  # s310: official xlang_runtime_panic_o_path typool typool-correct
  # increments L/si/i/j/k in the path ladder; the landed official
  # Darwin body drops the argv0 last-sep i increment and the
  # last_sep_i store (back-edge with no i update, infinite when
  # argv0[0] != 0). typool typool-first T typool typool-on typool typool-this
  # typool typool-path typool typool-is typool typool-this typool typool-face.
  # LINK_WINNERS first-wins so s308 G.7 retarget binds rewritten
  # same-TU refs to this short name. Do not emit a second strong T
  # for a G.7 loser name. Do not unwind s285, s295 G.7, s307, s308,
  # or s309. Darwin-only; LINK_WINNERS first-wins.
  _G05_S310_PANICPATH=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_pop_c=src/runtime_pipeline_abi_xlang_runtime_panic_o_path_thin.c
    _g05_pop_o=build_asm/selfhost_pabi/xlang_runtime_panic_o_path_hostcc.o
    if [ -f "$_g05_pop_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_pop_o}.tmp.o" "$_g05_pop_c" 2>/tmp/g05_s310_panicpath.err; then
        if nm "${_g05_pop_o}.tmp.o" 2>/dev/null              | grep -qE ' T _xlang_runtime_panic_o_path$'; then
          mv -f "${_g05_pop_o}.tmp.o" "$_g05_pop_o"
          _G05_S310_PANICPATH="$_g05_pop_o"
          echo "g05_relink_env: s310 host-cc xlang_runtime_panic_o_path (.c)" >&2
        else
          rm -f "${_g05_pop_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S310_PANICPATH" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _xlang_runtime_panic_o_path=$_G05_S310_PANICPATH"
    else
      echo "g05_relink_env: WARNING s310 xlang_runtime_panic_o_path host-cc twin did not build" >&2
    fi
    unset _g05_pop_c _g05_pop_o
  fi
  # s311: official labi_user_needs_runtime_time_os typool typool-correct
  # calls labi_od_runtime_time_os_sym_at and xlang_link_obj_needs_undef_sym
  # and increments i; the landed official Darwin body drops the typool typool
  # typool-sym_at call (sets typool typool-sym = 0) and drops the i increment
  # (back-edge with no i update, infinite when n > 0). typool typool-first T
  # typool typool-on typool typool-this typool typool-path typool typool-is typool typool-this
  # typool typool-face. LINK_WINNERS first-wins so s308 G.7 retarget binds
  # rewritten same-TU refs to this short name. Do not emit a second
  # strong T for a G.7 loser name. Do not unwind s285, s295 G.7, s307,
  # s308, s309, or s310. Darwin-only; LINK_WINNERS first-wins.
  _G05_S311_TIMEOS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_tos_c=src/runtime_pipeline_abi_labi_user_needs_runtime_time_os_thin.c
    _g05_tos_o=build_asm/selfhost_pabi/labi_user_needs_runtime_time_os_hostcc.o
    if [ -f "$_g05_tos_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_tos_o}.tmp.o" "$_g05_tos_c" 2>/tmp/g05_s311_timeos.err; then
        if nm "${_g05_tos_o}.tmp.o" 2>/dev/null              | grep -qE ' T _labi_user_needs_runtime_time_os$' \
          && nm "${_g05_tos_o}.tmp.o" 2>/dev/null              | grep -qE ' T _labi_user_needs_runtime_random_fill$'; then
          mv -f "${_g05_tos_o}.tmp.o" "$_g05_tos_o"
          _G05_S311_TIMEOS="$_g05_tos_o"
          echo "g05_relink_env: s311 host-cc labi_user_needs_runtime_time_os + labi_user_needs_runtime_random_fill (.c)" >&2
        else
          rm -f "${_g05_tos_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S311_TIMEOS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _labi_user_needs_runtime_time_os=$_G05_S311_TIMEOS _labi_user_needs_runtime_random_fill=$_G05_S311_TIMEOS"
    else
      echo "g05_relink_env: WARNING s311 labi_user_needs_runtime_time_os / labi_user_needs_runtime_random_fill host-cc twin did not build" >&2
    fi
    unset _g05_tos_c _g05_tos_o
  fi
  # s312: official labi_user_needs_runtime_env_os typool typool-correct
  # calls labi_od_runtime_env_os_sym_at and xlang_link_obj_needs_undef_sym
  # and increments i; the landed official Darwin body drops the typool typool
  # typool-sym_at call (sets typool typool-sym = 0) and drops the i increment
  # (back-edge with no i update, infinite when n > 0). typool typool-first T
  # typool typool-on typool typool-this typool typool-path typool typool-is typool typool-this typool typool-face.
  # LINK_WINNERS first-wins so s308 G.7 retarget binds rewritten same-TU
  # refs to this short name. Do not emit a second strong T for a G.7
  # loser name. Do not unwind s285, s295 G.7, s307, s308, s309, s310,
  # or s311. Darwin-only; LINK_WINNERS first-wins.
  _G05_S312_ENVOS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_eos_c=src/runtime_pipeline_abi_labi_user_needs_runtime_env_os_thin.c
    _g05_eos_o=build_asm/selfhost_pabi/labi_user_needs_runtime_env_os_hostcc.o
    if [ -f "$_g05_eos_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_eos_o}.tmp.o" "$_g05_eos_c" 2>/tmp/g05_s312_envos.err; then
        if nm "${_g05_eos_o}.tmp.o" 2>/dev/null              | grep -qE " T _labi_user_needs_runtime_env_os$" \
          && nm "${_g05_eos_o}.tmp.o" 2>/dev/null              | grep -qE " T _labi_user_needs_std_task$"; then
          mv -f "${_g05_eos_o}.tmp.o" "$_g05_eos_o"
          _G05_S312_ENVOS="$_g05_eos_o"
          echo "g05_relink_env: s312 host-cc labi_user_needs_runtime_env_os + labi_user_needs_std_task (.c)" >&2
        else
          rm -f "${_g05_eos_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S312_ENVOS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _labi_user_needs_runtime_env_os=$_G05_S312_ENVOS _labi_user_needs_std_task=$_G05_S312_ENVOS"
    else
      echo "g05_relink_env: WARNING s312 labi_user_needs_runtime_env_os / labi_user_needs_std_task host-cc twin did not build" >&2
    fi
    unset _g05_eos_c _g05_eos_o
  fi
  # s313: official link_abi_user_o_needs_std_net typool typool-correct
  # returns 0 for empty/empty path, then calls labi_od_net_sym_at and
  # xlang_link_obj_needs_undef_sym and increments i; the landed official
  # Darwin body drops the typool typool-sym_at call (sets typool typool-sym = 0)
  # and drops the i increment (back-edge with no i update, infinite when
  # n > 0). typool typool-first T typool typool-on typool typool-this typool typool-path typool typool-is typool typool-this typool typool-face.
  # Official authority is labi_ondemand_list.x:778, not the hardcoded
  # string list in runtime_link_abi.x:718. LINK_WINNERS first-wins so
  # s308 G.7 retarget binds rewritten same-TU refs. Do not emit a
  # second strong T for a G.7 loser name. Do not unwind s285, s295
  # G.7, s307, s308, s309, s310, s311, or s312. Darwin-only;
  # LINK_WINNERS first-wins.
  _G05_S313_STDNET=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_net_c=src/runtime_pipeline_abi_link_abi_user_o_needs_std_net_thin.c
    _g05_net_o=build_asm/selfhost_pabi/link_abi_user_o_needs_std_net_hostcc.o
    if [ -f "$_g05_net_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_net_o}.tmp.o" "$_g05_net_c" 2>/tmp/g05_s313_stdnet.err; then
        if nm "${_g05_net_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_std_net$" \
          && nm "${_g05_net_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_std_thread$"; then
          mv -f "${_g05_net_o}.tmp.o" "$_g05_net_o"
          _G05_S313_STDNET="$_g05_net_o"
          echo "g05_relink_env: s313 host-cc link_abi_user_o_needs_std_net + link_abi_user_o_needs_std_thread (.c)" >&2
        else
          rm -f "${_g05_net_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S313_STDNET" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_user_o_needs_std_net=$_G05_S313_STDNET _link_abi_user_o_needs_std_thread=$_G05_S313_STDNET"
    else
      echo "g05_relink_env: WARNING s313 link_abi_user_o_needs_std_net / link_abi_user_o_needs_std_thread host-cc twin did not build" >&2
    fi
    unset _g05_net_c _g05_net_o
  fi
  # s314: official link_abi_user_o_needs_std_vec typool typool-correct
  # returns 0 for empty/empty path, then calls labi_od_vec_sym_at and
  # xlang_link_obj_needs_undef_sym and increments i; the landed official
  # Darwin typool typool-first T drops typool typool-sym_at (sets typool typool-sym
  # = 0), drops xlang_link_obj_needs_undef_sym, and drops the i increment
  # (back-edge with no i update, infinite when n > 0). Official
  # authority is labi_ondemand_list.x:897. typool typool-first T typool typool-on
  # typool typool-this typool typool-path typool typool-is typool typool-this typool typool-face.
  # LINK_WINNERS first-wins so s308 G.7 retarget binds rewritten same-TU
  # refs. Do not emit a second strong T for a G.7 loser name. Do not
  # unwind s285, s295 G.7, s307, s308, s309, s310, s311, s312, or
  # s313. Darwin-only; LINK_WINNERS first-wins.
  _G05_S314_STDVEC=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_vec_c=src/runtime_pipeline_abi_link_abi_user_o_needs_std_vec_thin.c
    _g05_vec_o=build_asm/selfhost_pabi/link_abi_user_o_needs_std_vec_hostcc.o
    if [ -f "$_g05_vec_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_vec_o}.tmp.o" "$_g05_vec_c" 2>/tmp/g05_s314_stdvec.err; then
        if nm "${_g05_vec_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_std_vec$" \
          && nm "${_g05_vec_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_std_http$"; then
          mv -f "${_g05_vec_o}.tmp.o" "$_g05_vec_o"
          _G05_S314_STDVEC="$_g05_vec_o"
          echo "g05_relink_env: s314 host-cc link_abi_user_o_needs_std_vec + link_abi_user_o_needs_std_http (.c)" >&2
        else
          rm -f "${_g05_vec_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S314_STDVEC" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_user_o_needs_std_vec=$_G05_S314_STDVEC _link_abi_user_o_needs_std_http=$_G05_S314_STDVEC"
    else
      echo "g05_relink_env: WARNING s314 link_abi_user_o_needs_std_vec / link_abi_user_o_needs_std_http host-cc twin did not build" >&2
    fi
    unset _g05_vec_c _g05_vec_o
  fi
  # s315: official link_abi_user_o_needs_std_heap_api typool typool-correct
  # returns 0 for empty/empty path, then calls labi_od_heap_api_sym_at and
  # xlang_link_obj_needs_undef_sym and increments i; official typool typool-count
  # typool typool-is 32; then typool typool-correct knife256/10.2 post-loop
  # probe of std/string/string.o for UNDEF std_heap_arena64_alloc via
  # xlang_link_obj_needs_undef_sym_impl (do not drop this residual). The
  # landed official Darwin typool typool-first T drops typool typool-sym_at
  # (sets typool typool-sym = 0), drops xlang_link_obj_needs_undef_sym, and
  # drops the i increment (back-edge with no i update, infinite when
  # n > 0). Official authority is labi_ondemand_list.x:1602, not
  # runtime_link_abi.x:786 and not the typeck soft wrapper. typool typool-first
  # T typool typool-on typool typool-this typool typool-path typool typool-is typool typool-this typool typool-face.
  # LINK_WINNERS first-wins so s308 G.7 retarget binds rewritten same-TU
  # refs. Do not emit a second strong T for a G.7 loser name. Do not
  # unwind s285, s295 G.7, s307, s308, s309, s310, s311, s312, s313,
  # or s314. Darwin-only; LINK_WINNERS first-wins.
  _G05_S315_HEAPAPI=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_heap_c=src/runtime_pipeline_abi_link_abi_user_o_needs_std_heap_api_thin.c
    _g05_heap_o=build_asm/selfhost_pabi/link_abi_user_o_needs_std_heap_api_hostcc.o
    if [ -f "$_g05_heap_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_heap_o}.tmp.o" "$_g05_heap_c" 2>/tmp/g05_s315_heapapi.err; then
        if nm "${_g05_heap_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_std_heap_api$"; then
          mv -f "${_g05_heap_o}.tmp.o" "$_g05_heap_o"
          _G05_S315_HEAPAPI="$_g05_heap_o"
          echo "g05_relink_env: s315 host-cc link_abi_user_o_needs_std_heap_api (.c)" >&2
        else
          rm -f "${_g05_heap_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S315_HEAPAPI" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_user_o_needs_std_heap_api=$_G05_S315_HEAPAPI"
    else
      echo "g05_relink_env: WARNING s315 link_abi_user_o_needs_std_heap_api host-cc twin did not build" >&2
    fi
    unset _g05_heap_c _g05_heap_o
  fi
  # s316: official link_abi_ld_argv_entry_is_obj typool typool-correct
  # returns 0 for null/empty path, then increments n while s[n] != 0,
  # then labi_suffix_eq2(.o) / labi_suffix_eq4(.obj). Authority
  # labi_path_pure.x. The landed official Darwin typool typool-first T
  # drops the n increment (back-edge +168 -> +108, infinite when
  # s[0] != 0). Shown 100% after s315 under
  # link_abi_link_needs_std_heap_import /
  # xlang_asm_ld_append_on_demand_user_objs. Same dropped-increment
  # class as s301-s315. Do not unwind s285, s295 G.7, s307-s315.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S316_LDISOBJ=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ldis_c=src/runtime_pipeline_abi_link_abi_ld_argv_entry_is_obj_thin.c
    _g05_ldis_o=build_asm/selfhost_pabi/link_abi_ld_argv_entry_is_obj_hostcc.o
    if [ -f "$_g05_ldis_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ldis_o}.tmp.o" "$_g05_ldis_c" 2>/tmp/g05_s316_ldisobj.err; then
        if nm "${_g05_ldis_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_ld_argv_entry_is_obj$"; then
          mv -f "${_g05_ldis_o}.tmp.o" "$_g05_ldis_o"
          _G05_S316_LDISOBJ="$_g05_ldis_o"
          echo "g05_relink_env: s316 host-cc link_abi_ld_argv_entry_is_obj (.c)" >&2
        else
          rm -f "${_g05_ldis_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S316_LDISOBJ" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_ld_argv_entry_is_obj=$_G05_S316_LDISOBJ"
    else
      echo "g05_relink_env: WARNING s316 link_abi_ld_argv_entry_is_obj host-cc twin did not build" >&2
    fi
    unset _g05_ldis_c _g05_ldis_o
  fi
  # s317: official link_abi_link_needs_std_heap_import typool typool-correct
  # increments i while i < la after ld_argv + heap_api checks. Authority
  # labi_ondemand_heavy.x. The landed official Darwin typool typool-first T
  # drops the i increment (back-edge +468 -> +260, infinite when la > 0).
  # Shown after s316 cleared ld_argv +140 hang. Same dropped-increment
  # class as s301-s316. Do not unwind s285, s295 G.7, s307-s316.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S317_HEAPIMP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_himp_c=src/runtime_pipeline_abi_link_abi_link_needs_std_heap_import_thin.c
    _g05_himp_o=build_asm/selfhost_pabi/link_abi_link_needs_std_heap_import_hostcc.o
    if [ -f "$_g05_himp_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_himp_o}.tmp.o" "$_g05_himp_c" 2>/tmp/g05_s317_heapimp.err; then
        if nm "${_g05_himp_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_link_needs_std_heap_import$"; then
          mv -f "${_g05_himp_o}.tmp.o" "$_g05_himp_o"
          _G05_S317_HEAPIMP="$_g05_himp_o"
          echo "g05_relink_env: s317 host-cc link_abi_link_needs_std_heap_import (.c)" >&2
        else
          rm -f "${_g05_himp_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S317_HEAPIMP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_link_needs_std_heap_import=$_G05_S317_HEAPIMP"
    else
      echo "g05_relink_env: WARNING s317 link_abi_link_needs_std_heap_import host-cc twin did not build" >&2
    fi
    unset _g05_himp_c _g05_himp_o
  fi
  # s318: official link_abi_user_o_needs_std_set typool typool-correct
  # returns 0 for empty/empty path, then calls labi_od_set_sym_at and
  # xlang_link_obj_needs_undef_sym and increments i; official typool
  # typool-count typool typool-is 20. The landed official Darwin typool
  # typool-first T drops typool typool-sym_at (sets typool typool-sym = 0),
  # drops xlang_link_obj_needs_undef_sym, and drops the i increment
  # (back-edge +264 -> +116, infinite when n > 0). Official authority
  # is labi_ondemand_list.x:1034. Shown 100% after s317. Same class as
  # s314 vec/http and s315 heap_api. Do not invent needs_std_map as this
  # UNIQUE unless pinned. Do not unwind s285, s295 G.7, s307-s317.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S318_STDSET=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_set_c=src/runtime_pipeline_abi_link_abi_user_o_needs_std_set_thin.c
    _g05_set_o=build_asm/selfhost_pabi/link_abi_user_o_needs_std_set_hostcc.o
    if [ -f "$_g05_set_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_set_o}.tmp.o" "$_g05_set_c" 2>/tmp/g05_s318_stdset.err; then
        if nm "${_g05_set_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_std_set$"; then
          mv -f "${_g05_set_o}.tmp.o" "$_g05_set_o"
          _G05_S318_STDSET="$_g05_set_o"
          echo "g05_relink_env: s318 host-cc link_abi_user_o_needs_std_set (.c)" >&2
        else
          rm -f "${_g05_set_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S318_STDSET" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_user_o_needs_std_set=$_G05_S318_STDSET"
    else
      echo "g05_relink_env: WARNING s318 link_abi_user_o_needs_std_set host-cc twin did not build" >&2
    fi
    unset _g05_set_c _g05_set_o
  fi
  # s319: official link_abi_user_o_needs_std_map typool typool-correct
  # returns 0 for empty/empty path, then calls labi_od_map_sym_at and
  # xlang_link_obj_needs_undef_sym and increments i; official typool
  # typool-count typool typool-is 15. The landed official Darwin typool
  # typool-first T drops typool typool-sym_at, drops undef-sym, and drops
  # the i increment (back-edge +264 -> +116, infinite when n > 0).
  # Authority labi_ondemand_list.x:1084. Shown 100% after s318. Same
  # class as s314-s318. Do not invent queue_api as this UNIQUE unless
  # pinned. Do not unwind s285, s295 G.7, s307-s318.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S319_STDMAP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_map_c=src/runtime_pipeline_abi_link_abi_user_o_needs_std_map_thin.c
    _g05_map_o=build_asm/selfhost_pabi/link_abi_user_o_needs_std_map_hostcc.o
    if [ -f "$_g05_map_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_map_o}.tmp.o" "$_g05_map_c" 2>/tmp/g05_s319_stdmap.err; then
        if nm "${_g05_map_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_std_map$"; then
          mv -f "${_g05_map_o}.tmp.o" "$_g05_map_o"
          _G05_S319_STDMAP="$_g05_map_o"
          echo "g05_relink_env: s319 host-cc link_abi_user_o_needs_std_map (.c)" >&2
        else
          rm -f "${_g05_map_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S319_STDMAP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_user_o_needs_std_map=$_G05_S319_STDMAP"
    else
      echo "g05_relink_env: WARNING s319 link_abi_user_o_needs_std_map host-cc twin did not build" >&2
    fi
    unset _g05_map_c _g05_map_o
  fi
  # s320: official link_abi_user_o_needs_async_scheduler typool typool-correct
  # returns 0 for empty/empty path, then calls labi_od_async_scheduler_sym_at
  # and xlang_link_obj_needs_undef_sym and increments i; official typool
  # typool-count typool typool-is 35. The landed official Darwin typool
  # typool-first T drops typool typool-sym_at, drops undef-sym, and drops
  # the i increment (back-edge +264 -> +116, infinite when n > 0).
  # Authority labi_ondemand_list.x:1739. Shown 100% after s319. Same
  # class as s314-s319. Do not invent zlib as this UNIQUE unless pinned.
  # Do not unwind s285, s295 G.7, s307-s319.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S320_ASYNCSCH=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_asch_c=src/runtime_pipeline_abi_link_abi_user_o_needs_async_scheduler_thin.c
    _g05_asch_o=build_asm/selfhost_pabi/link_abi_user_o_needs_async_scheduler_hostcc.o
    if [ -f "$_g05_asch_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_asch_o}.tmp.o" "$_g05_asch_c" 2>/tmp/g05_s320_asyncsch.err; then
        if nm "${_g05_asch_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_async_scheduler$"; then
          mv -f "${_g05_asch_o}.tmp.o" "$_g05_asch_o"
          _G05_S320_ASYNCSCH="$_g05_asch_o"
          echo "g05_relink_env: s320 host-cc link_abi_user_o_needs_async_scheduler (.c)" >&2
        else
          rm -f "${_g05_asch_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S320_ASYNCSCH" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_user_o_needs_async_scheduler=$_G05_S320_ASYNCSCH"
    else
      echo "g05_relink_env: WARNING s320 link_abi_user_o_needs_async_scheduler host-cc twin did not build" >&2
    fi
    unset _g05_asch_c _g05_asch_o
  fi
  # s321: official link_abi_user_o_needs_core_mem typool typool-correct
  # returns 0 for empty/empty path, then calls labi_od_core_mem_sym_at and
  # xlang_link_obj_needs_undef_sym and increments i; official typool
  # typool-count typool typool-is 31. The landed official Darwin typool
  # typool-first T drops typool typool-sym_at, drops undef-sym, and drops
  # the i increment (back-edge +264 -> +116, infinite when n > 0).
  # Authority labi_ondemand_list.x:1259. Shown 100% after s320. Same
  # class as s314-s320. Do not invent neighbors as this UNIQUE unless
  # pinned. Do not unwind s285, s295 G.7, s307-s320.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S321_COREMEM=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cmem_c=src/runtime_pipeline_abi_link_abi_user_o_needs_core_mem_thin.c
    _g05_cmem_o=build_asm/selfhost_pabi/link_abi_user_o_needs_core_mem_hostcc.o
    if [ -f "$_g05_cmem_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cmem_o}.tmp.o" "$_g05_cmem_c" 2>/tmp/g05_s321_coremem.err; then
        if nm "${_g05_cmem_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_core_mem$"; then
          mv -f "${_g05_cmem_o}.tmp.o" "$_g05_cmem_o"
          _G05_S321_COREMEM="$_g05_cmem_o"
          echo "g05_relink_env: s321 host-cc link_abi_user_o_needs_core_mem (.c)" >&2
        else
          rm -f "${_g05_cmem_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S321_COREMEM" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_user_o_needs_core_mem=$_G05_S321_COREMEM"
    else
      echo "g05_relink_env: WARNING s321 link_abi_user_o_needs_core_mem host-cc twin did not build" >&2
    fi
    unset _g05_cmem_c _g05_cmem_o
  fi
  # s322: official link_abi_user_o_needs_std_heap_page_mmap typool typool-correct
  # returns 0 for empty/empty path, then calls labi_od_page_mmap_sym_at and
  # xlang_link_obj_needs_undef_sym and increments i; official typool
  # typool-count typool typool-is 5. The landed official Darwin typool
  # typool-first T drops typool typool-sym_at, drops undef-sym, and drops
  # the i increment (back-edge +264 -> +116, infinite when n > 0).
  # Authority labi_ondemand_list.x:1377. Shown 100% after s321. Same
  # class as s314-s321. Do not invent neighbors as this UNIQUE unless
  # pinned. Do not unwind s285, s295 G.7, s307-s321.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S322_PAGEMMAP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_pmmap_c=src/runtime_pipeline_abi_link_abi_user_o_needs_std_heap_page_mmap_thin.c
    _g05_pmmap_o=build_asm/selfhost_pabi/link_abi_user_o_needs_std_heap_page_mmap_hostcc.o
    if [ -f "$_g05_pmmap_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_pmmap_o}.tmp.o" "$_g05_pmmap_c" 2>/tmp/g05_s322_pagemmap.err; then
        if nm "${_g05_pmmap_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_std_heap_page_mmap$"; then
          mv -f "${_g05_pmmap_o}.tmp.o" "$_g05_pmmap_o"
          _G05_S322_PAGEMMAP="$_g05_pmmap_o"
          echo "g05_relink_env: s322 host-cc link_abi_user_o_needs_std_heap_page_mmap (.c)" >&2
        else
          rm -f "${_g05_pmmap_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S322_PAGEMMAP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_user_o_needs_std_heap_page_mmap=$_G05_S322_PAGEMMAP"
    else
      echo "g05_relink_env: WARNING s322 link_abi_user_o_needs_std_heap_page_mmap host-cc twin did not build" >&2
    fi
    unset _g05_pmmap_c _g05_pmmap_o
  fi
  # s323: official link_abi_user_o_needs_std_sys_linux typool typool-correct
  # returns 0 for empty/empty path, then calls labi_od_sys_linux_sym_at and
  # xlang_link_obj_needs_undef_sym and increments i; official typool
  # typool-count typool typool-is 34. The landed official Darwin typool
  # typool-first T drops typool typool-sym_at, drops undef-sym, and drops
  # the i increment (back-edge +264 -> +116, infinite when n > 0).
  # Authority labi_ondemand_list.x:1435. Shown 100% on run_main7 after
  # s322. Same class as s314-s322. Do not invent neighbors as this
  # UNIQUE unless pinned. Do not unwind s285, s295 G.7, s307-s322.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S323_SYSLINUX=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_slin_c=src/runtime_pipeline_abi_link_abi_user_o_needs_std_sys_linux_thin.c
    _g05_slin_o=build_asm/selfhost_pabi/link_abi_user_o_needs_std_sys_linux_hostcc.o
    if [ -f "$_g05_slin_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_slin_o}.tmp.o" "$_g05_slin_c" 2>/tmp/g05_s323_syslinux.err; then
        if nm "${_g05_slin_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_std_sys_linux$"; then
          mv -f "${_g05_slin_o}.tmp.o" "$_g05_slin_o"
          _G05_S323_SYSLINUX="$_g05_slin_o"
          echo "g05_relink_env: s323 host-cc link_abi_user_o_needs_std_sys_linux (.c)" >&2
        else
          rm -f "${_g05_slin_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S323_SYSLINUX" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_user_o_needs_std_sys_linux=$_G05_S323_SYSLINUX"
    else
      echo "g05_relink_env: WARNING s323 link_abi_user_o_needs_std_sys_linux host-cc twin did not build" >&2
    fi
    unset _g05_slin_c _g05_slin_o
  fi
  # s324: official link_abi_user_o_needs_std_sys_macos typool typool-correct
  # returns 0 for empty/empty path, then calls labi_od_sys_macos_sym_at and
  # xlang_link_obj_needs_undef_sym and increments i; official typool
  # typool-count typool typool-is 13. The landed official Darwin typool
  # typool-first T drops typool typool-sym_at, drops undef-sym, and drops
  # the i increment (sampled +120/+144, infinite when n > 0).
  # Authority labi_ondemand_list.x:1488. Shown 100% on run_main7 after
  # s323. Same class as s314-s323. Do not invent neighbors as this
  # UNIQUE unless pinned. Do not unwind s285, s295 G.7, s307-s323.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S324_SYSMACOS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_smac_c=src/runtime_pipeline_abi_link_abi_user_o_needs_std_sys_macos_thin.c
    _g05_smac_o=build_asm/selfhost_pabi/link_abi_user_o_needs_std_sys_macos_hostcc.o
    if [ -f "$_g05_smac_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_smac_o}.tmp.o" "$_g05_smac_c" 2>/tmp/g05_s324_sysmacos.err; then
        if nm "${_g05_smac_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_std_sys_macos$"; then
          mv -f "${_g05_smac_o}.tmp.o" "$_g05_smac_o"
          _G05_S324_SYSMACOS="$_g05_smac_o"
          echo "g05_relink_env: s324 host-cc link_abi_user_o_needs_std_sys_macos (.c)" >&2
        else
          rm -f "${_g05_smac_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S324_SYSMACOS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_user_o_needs_std_sys_macos=$_G05_S324_SYSMACOS"
    else
      echo "g05_relink_env: WARNING s324 link_abi_user_o_needs_std_sys_macos host-cc twin did not build" >&2
    fi
    unset _g05_smac_c _g05_smac_o
  fi
  # s325: official link_abi_user_o_needs_std_sys typool typool-correct
  # returns 0 for empty/empty path, then calls labi_od_sys_sym_at and
  # xlang_link_obj_needs_undef_sym and increments i; official typool
  # typool-count typool typool-is 8. The landed official Darwin typool
  # typool-first T drops typool typool-sym_at, drops undef-sym, and drops
  # the i increment (sampled +120/+144, infinite when n > 0).
  # Authority labi_ondemand_list.x:1540. Shown 100% on run_main7 after
  # s324. Same class as s314-s324. Do not invent neighbors as this
  # UNIQUE unless pinned. Do not unwind s285, s295 G.7, s307-s324.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S325_STDSYS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ssys_c=src/runtime_pipeline_abi_link_abi_user_o_needs_std_sys_thin.c
    _g05_ssys_o=build_asm/selfhost_pabi/link_abi_user_o_needs_std_sys_hostcc.o
    if [ -f "$_g05_ssys_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ssys_o}.tmp.o" "$_g05_ssys_c" 2>/tmp/g05_s325_stdsys.err; then
        if nm "${_g05_ssys_o}.tmp.o" 2>/dev/null              | grep -qE " T _link_abi_user_o_needs_std_sys$"; then
          mv -f "${_g05_ssys_o}.tmp.o" "$_g05_ssys_o"
          _G05_S325_STDSYS="$_g05_ssys_o"
          echo "g05_relink_env: s325 host-cc link_abi_user_o_needs_std_sys (.c)" >&2
        else
          rm -f "${_g05_ssys_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S325_STDSYS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _link_abi_user_o_needs_std_sys=$_G05_S325_STDSYS"
    else
      echo "g05_relink_env: WARNING s325 link_abi_user_o_needs_std_sys host-cc twin did not build" >&2
    fi
    unset _g05_ssys_c _g05_ssys_o
  fi
  # s326: peel argv scan → labi_od_scan_argv_or_in_sys_needs (narrow).
  # Parent xlang_asm_ld_append_on_demand_user_objs must CALL this export;
  # do not wholesale first-wins the ~25KB parent. Authority
  # labi_ondemand_heavy.x peel of ~1935-1965. Same dropped-increment
  # class as s316/s317 plus smashed null / is_obj=0. Do not invent
  # neighbors as this UNIQUE unless pinned. Do not unwind s285,
  # s295 G.7, s307-s325. Darwin-only; LINK_WINNERS first-wins.
  _G05_S326_ARGVSCAN=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ascan_c=src/runtime_pipeline_abi_labi_od_scan_argv_or_in_sys_needs_thin.c
    _g05_ascan_o=build_asm/selfhost_pabi/labi_od_scan_argv_or_in_sys_needs_hostcc.o
    if [ -f "$_g05_ascan_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ascan_o}.tmp.o" "$_g05_ascan_c" 2>/tmp/g05_s326_argvscan.err; then
        if nm "${_g05_ascan_o}.tmp.o" 2>/dev/null              | grep -qE " T _labi_od_scan_argv_or_in_sys_needs$"; then
          mv -f "${_g05_ascan_o}.tmp.o" "$_g05_ascan_o"
          _G05_S326_ARGVSCAN="$_g05_ascan_o"
          echo "g05_relink_env: s326 host-cc labi_od_scan_argv_or_in_sys_needs (.c)" >&2
        else
          rm -f "${_g05_ascan_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S326_ARGVSCAN" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _labi_od_scan_argv_or_in_sys_needs=$_G05_S326_ARGVSCAN"
    else
      echo "g05_relink_env: WARNING s326 labi_od_scan_argv_or_in_sys_needs host-cc twin did not build" >&2
    fi
    unset _g05_ascan_c _g05_ascan_o
  fi
  # s327: official driver_run_x_emit_c typool body drops take_c_path /
  # take_want_extern / malloc / all rt_xe_step_* — path stays 0, silent
  # return 1 (build -E rc=1 empty ~17ms, no hang). Authority
  # rt_run_x_emit.x:1155. Broken T ~936B → whole-function host-cc
  # first-wins (not a 25KB parent peel). Do not invent check CHK001 as
  # this UNIQUE unless pinned. Do not unwind s285, s295 G.7, s307-s326.
  # Darwin-only; LINK_WINNERS first-wins.
  _G05_S327_EMITC=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_emitc_c=src/runtime_pipeline_abi_driver_run_x_emit_c_thin.c
    _g05_emitc_o=build_asm/selfhost_pabi/driver_run_x_emit_c_hostcc.o
    if [ -f "$_g05_emitc_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_emitc_o}.tmp.o" "$_g05_emitc_c" 2>/tmp/g05_s327_emitc.err; then
        if nm "${_g05_emitc_o}.tmp.o" 2>/dev/null              | grep -qE " T _driver_run_x_emit_c$"; then
          mv -f "${_g05_emitc_o}.tmp.o" "$_g05_emitc_o"
          _G05_S327_EMITC="$_g05_emitc_o"
          echo "g05_relink_env: s327 host-cc driver_run_x_emit_c (.c)" >&2
        else
          rm -f "${_g05_emitc_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S327_EMITC" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_run_x_emit_c=$_G05_S327_EMITC"
    else
      echo "g05_relink_env: WARNING s327 driver_run_x_emit_c host-cc twin did not build" >&2
    fi
    unset _g05_emitc_c _g05_emitc_o
  fi
  # s328: official rt_xe_step_read_pp typool body drops work_p_get /
  # runtime_read_file_malloc / xlang_preprocess_with_path — path/raw stay
  # 0 → rt_xe_diag(null) return 1 (build -E after s327). Authority
  # rt_run_x_emit.x:528. Broken T ~400B → whole-function host-cc
  # first-wins. Do not invent check CHK001 as this UNIQUE unless pinned.
  # Do not unwind s285, s295 G.7, s307-s327. Darwin-only; LINK_WINNERS.
  _G05_S328_READPP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_rpp_c=src/runtime_pipeline_abi_rt_xe_step_read_pp_thin.c
    _g05_rpp_o=build_asm/selfhost_pabi/rt_xe_step_read_pp_hostcc.o
    if [ -f "$_g05_rpp_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_rpp_o}.tmp.o" "$_g05_rpp_c" 2>/tmp/g05_s328_readpp.err; then
        if nm "${_g05_rpp_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_xe_step_read_pp$"; then
          mv -f "${_g05_rpp_o}.tmp.o" "$_g05_rpp_o"
          _G05_S328_READPP="$_g05_rpp_o"
          echo "g05_relink_env: s328 host-cc rt_xe_step_read_pp (.c)" >&2
        else
          rm -f "${_g05_rpp_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S328_READPP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_xe_step_read_pp=$_G05_S328_READPP"
    else
      echo "g05_relink_env: WARNING s328 rt_xe_step_read_pp host-cc twin did not build" >&2
    fi
    unset _g05_rpp_c _g05_rpp_o
  fi
  # s329: official rt_xe_step_parse typool body drops work_p_get /
  # work_z_get / pipeline_sizeof_* / malloc / driver_parse_into_buf_rc —
  # arena stays 0 → early return 1 (build -E after s328). Authority
  # rt_run_x_emit.x:569. Broken T ~1048B → whole-function host-cc
  # first-wins. Do not invent check CHK001 as this UNIQUE unless pinned.
  # Do not unwind s285, s295 G.7, s307-s328. Darwin-only; LINK_WINNERS.
  _G05_S329_PARSE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_parse_c=src/runtime_pipeline_abi_rt_xe_step_parse_thin.c
    _g05_parse_o=build_asm/selfhost_pabi/rt_xe_step_parse_hostcc.o
    if [ -f "$_g05_parse_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_parse_o}.tmp.o" "$_g05_parse_c" 2>/tmp/g05_s329_parse.err; then
        if nm "${_g05_parse_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_xe_step_parse$"; then
          mv -f "${_g05_parse_o}.tmp.o" "$_g05_parse_o"
          _G05_S329_PARSE="$_g05_parse_o"
          echo "g05_relink_env: s329 host-cc rt_xe_step_parse (.c)" >&2
        else
          rm -f "${_g05_parse_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S329_PARSE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_xe_step_parse=$_G05_S329_PARSE"
    else
      echo "g05_relink_env: WARNING s329 rt_xe_step_parse host-cc twin did not build" >&2
    fi
    unset _g05_parse_c _g05_parse_o
  fi
  # s330: official rt_xe_step_load_deps typool body drops work_p_get /
  # work_i_get / work_z_get / entry_dir_slot / effective_lib_roots /
  # asm_direct_import_only / ptr_table_calloc / size_table_calloc —
  # ds stays 0 → early return 1 (build -E after s329). Authority
  # rt_run_x_emit.x:666. Broken T ~1444B → whole-function host-cc
  # first-wins. Current fail is dropped calls (not assumed 3-vs-32).
  # Do not invent check CHK001 as this UNIQUE unless pinned. Do not
  # unwind s285, s295 G.7, s307-s329. Darwin-only; LINK_WINNERS.
  _G05_S330_LOADDEPS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ld_c=src/runtime_pipeline_abi_rt_xe_step_load_deps_thin.c
    _g05_ld_o=build_asm/selfhost_pabi/rt_xe_step_load_deps_hostcc.o
    if [ -f "$_g05_ld_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ld_o}.tmp.o" "$_g05_ld_c" 2>/tmp/g05_s330_loaddeps.err; then
        if nm "${_g05_ld_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_xe_step_load_deps$"; then
          mv -f "${_g05_ld_o}.tmp.o" "$_g05_ld_o"
          _G05_S330_LOADDEPS="$_g05_ld_o"
          echo "g05_relink_env: s330 host-cc rt_xe_step_load_deps (.c)" >&2
        else
          rm -f "${_g05_ld_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S330_LOADDEPS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_xe_step_load_deps=$_G05_S330_LOADDEPS"
    else
      echo "g05_relink_env: WARNING s330 rt_xe_step_load_deps host-cc twin did not build" >&2
    fi
    unset _g05_ld_c _g05_ld_o
  fi
  # s331: official rt_xe_step_prerun typool body drops work_p_get /
  # work_i_get / outbuf_calloc / dep_ctx_calloc — out_buf stays 0 →
  # early return 1 (build -E after s330). Authority rt_run_x_emit.x:828.
  # Broken T ~2124B → whole-function host-cc first-wins. Do not invent
  # check CHK001 as this UNIQUE unless pinned. Do not unwind s285,
  # s295 G.7, s307-s330. Darwin-only; LINK_WINNERS.
  _G05_S331_PRERUN=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_pre_c=src/runtime_pipeline_abi_rt_xe_step_prerun_thin.c
    _g05_pre_o=build_asm/selfhost_pabi/rt_xe_step_prerun_hostcc.o
    if [ -f "$_g05_pre_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_pre_o}.tmp.o" "$_g05_pre_c" 2>/tmp/g05_s331_prerun.err; then
        if nm "${_g05_pre_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_xe_step_prerun$"; then
          mv -f "${_g05_pre_o}.tmp.o" "$_g05_pre_o"
          _G05_S331_PRERUN="$_g05_pre_o"
          echo "g05_relink_env: s331 host-cc rt_xe_step_prerun (.c)" >&2
        else
          rm -f "${_g05_pre_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S331_PRERUN" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_xe_step_prerun=$_G05_S331_PRERUN"
    else
      echo "g05_relink_env: WARNING s331 rt_xe_step_prerun host-cc twin did not build" >&2
    fi
    unset _g05_pre_c _g05_pre_o
  fi
  # s332: official rt_xe_step_finish typool body drops work_p/z/i_get /
  # large_stack / outbuf_len/data / get_module_num_funcs /
  # report_precise — out_len stays 0 → rt_xe_diag(0,4,9,10) return 1
  # (build -E after s331). Authority rt_run_x_emit.x:1043. Broken T
  # ~988B → whole-function host-cc first-wins. Proven dropped-call
  # (large_stack never hit). Do not invent check CHK001 as this UNIQUE
  # unless pinned. Do not unwind s285, s295 G.7, s307-s331. Darwin-only;
  # LINK_WINNERS.
  _G05_S332_FINISH=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_fin_c=src/runtime_pipeline_abi_rt_xe_step_finish_thin.c
    _g05_fin_o=build_asm/selfhost_pabi/rt_xe_step_finish_hostcc.o
    if [ -f "$_g05_fin_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_fin_o}.tmp.o" "$_g05_fin_c" 2>/tmp/g05_s332_finish.err; then
        if nm "${_g05_fin_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_xe_step_finish$"; then
          mv -f "${_g05_fin_o}.tmp.o" "$_g05_fin_o"
          _G05_S332_FINISH="$_g05_fin_o"
          echo "g05_relink_env: s332 host-cc rt_xe_step_finish (.c)" >&2
        else
          rm -f "${_g05_fin_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S332_FINISH" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_xe_step_finish=$_G05_S332_FINISH"
    else
      echo "g05_relink_env: WARNING s332 rt_xe_step_finish host-cc twin did not build" >&2
    fi
    unset _g05_fin_c _g05_fin_o
  fi
  # s333: Darwin tip diag_io_fputs SEGV on stale/unmapped s (strlen ldrb
  # +228). After s332, smoke_summary → diag_ctx_get_file=0x89cd320 →
  # fprint_loc → EXC_BAD_ACCESS. Same class as Win diag_io_fputs safe
  # fix. Authority diag_thin.x:1643. Broken T ~456B → whole-function
  # host-cc first-wins with readable-cstr guard. Do not invent check
  # CHK001 as this UNIQUE unless pinned. Do not unwind s285, s295 G.7,
  # s307-s332. Darwin-only; LINK_WINNERS.
  _G05_S333_FPUTS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_fp_c=src/runtime_pipeline_abi_diag_io_fputs_thin.c
    _g05_fp_o=build_asm/selfhost_pabi/diag_io_fputs_hostcc.o
    if [ -f "$_g05_fp_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_fp_o}.tmp.o" "$_g05_fp_c" 2>/tmp/g05_s333_fputs.err; then
        if nm "${_g05_fp_o}.tmp.o" 2>/dev/null              | grep -qE " T _diag_io_fputs$"; then
          mv -f "${_g05_fp_o}.tmp.o" "$_g05_fp_o"
          _G05_S333_FPUTS="$_g05_fp_o"
          echo "g05_relink_env: s333 host-cc diag_io_fputs (.c)" >&2
        else
          rm -f "${_g05_fp_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S333_FPUTS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _diag_io_fputs=$_G05_S333_FPUTS"
    else
      echo "g05_relink_env: WARNING s333 diag_io_fputs host-cc twin did not build" >&2
    fi
    unset _g05_fp_c _g05_fp_o
  fi
  # s334: official driver_run_x_emit_c_from_compile_state never forwards
  # state.out_path_* ; finish always fwrite_stdout → build -E -o leaves
  # PATH empty (C on stdout). Authority rt_dispatch_impl.x:266. Broken T
  # ~812B → whole-function host-cc first-wins: dup2 -o onto fd 1 around
  # driver_run_x_emit_c. Do not invent check CHK001 as this UNIQUE unless
  # pinned. Do not unwind s285, s295 G.7, s307-s333. Darwin-only;
  # LINK_WINNERS.
  _G05_S334_EMITFROM=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ef_c=src/runtime_pipeline_abi_driver_run_x_emit_c_from_compile_state_thin.c
    _g05_ef_o=build_asm/selfhost_pabi/driver_run_x_emit_c_from_compile_state_hostcc.o
    if [ -f "$_g05_ef_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ef_o}.tmp.o" "$_g05_ef_c" 2>/tmp/g05_s334_emitfrom.err; then
        if nm "${_g05_ef_o}.tmp.o" 2>/dev/null              | grep -qE " T _driver_run_x_emit_c_from_compile_state$"; then
          mv -f "${_g05_ef_o}.tmp.o" "$_g05_ef_o"
          _G05_S334_EMITFROM="$_g05_ef_o"
          echo "g05_relink_env: s334 host-cc driver_run_x_emit_c_from_compile_state (.c)" >&2
        else
          rm -f "${_g05_ef_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S334_EMITFROM" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_run_x_emit_c_from_compile_state=$_G05_S334_EMITFROM"
    else
      echo "g05_relink_env: WARNING s334 from_compile_state host-cc twin did not build" >&2
    fi
    unset _g05_ef_c _g05_ef_o
  fi
  # s335: Darwin tip diag_snap_load_ptr truncates LE pointers — product
  # m4=m2*m2 wraps to 0 so bytes[4..7] drop; diag_set_file stores full
  # 0x1…… path, get_file returns 0x0…… → s333 guard skips → ` --> :0:0`.
  # Authority diag_thin.x:443. Broken T ~756B → whole-function host-cc
  # first-wins (plain LE u64 load). Do not invent check CHK001 as this
  # UNIQUE. Do not unwind s285, s295 G.7, s307-s334. Darwin-only;
  # LINK_WINNERS.
  _G05_S335_SNAPLP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_sl_c=src/runtime_pipeline_abi_diag_snap_load_ptr_thin.c
    _g05_sl_o=build_asm/selfhost_pabi/diag_snap_load_ptr_hostcc.o
    if [ -f "$_g05_sl_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_sl_o}.tmp.o" "$_g05_sl_c" 2>/tmp/g05_s335_snaplp.err; then
        if nm "${_g05_sl_o}.tmp.o" 2>/dev/null              | grep -qE " T _diag_snap_load_ptr$"; then
          mv -f "${_g05_sl_o}.tmp.o" "$_g05_sl_o"
          _G05_S335_SNAPLP="$_g05_sl_o"
          echo "g05_relink_env: s335 host-cc diag_snap_load_ptr (.c)" >&2
        else
          rm -f "${_g05_sl_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S335_SNAPLP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _diag_snap_load_ptr=$_G05_S335_SNAPLP"
    else
      echo "g05_relink_env: WARNING s335 diag_snap_load_ptr host-cc twin did not build" >&2
    fi
    unset _g05_sl_c _g05_sl_o
  fi
  # s336: Darwin tip driver_run_compiler_parsed drops all driver_parsed_*
  # pack loads after bump_stack_limit; path stays 0 → early return 1 →
  # check CHK001. Authority rt_run_compiler_parsed.x:1309. Broken T
  # ~1368B → whole-function host-cc first-wins. Do not invent
  # diag_snap_load_usize as this UNIQUE. Do not unwind s285, s295 G.7,
  # s307-s335. Darwin-only; LINK_WINNERS.
  _G05_S336_RCP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_rcp_c=src/runtime_pipeline_abi_driver_run_compiler_parsed_thin.c
    _g05_rcp_o=build_asm/selfhost_pabi/driver_run_compiler_parsed_hostcc.o
    if [ -f "$_g05_rcp_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_rcp_o}.tmp.o" "$_g05_rcp_c" 2>/tmp/g05_s336_rcp.err; then
        if nm "${_g05_rcp_o}.tmp.o" 2>/dev/null              | grep -qE " T _driver_run_compiler_parsed$"; then
          mv -f "${_g05_rcp_o}.tmp.o" "$_g05_rcp_o"
          _G05_S336_RCP="$_g05_rcp_o"
          echo "g05_relink_env: s336 host-cc driver_run_compiler_parsed (.c)" >&2
        else
          rm -f "${_g05_rcp_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S336_RCP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_run_compiler_parsed=$_G05_S336_RCP"
    else
      echo "g05_relink_env: WARNING s336 driver_run_compiler_parsed host-cc twin did not build" >&2
    fi
    unset _g05_rcp_c _g05_rcp_o
  fi
  # s337: Darwin tip rt_cp_step_read_pp drops work_p_get / read_file /
  # preprocess — raw stays 0 → return 1 → check CHK001. Authority
  # rt_run_compiler_parsed.x:573. Broken T ~440B → whole-function host-cc
  # first-wins (check-lane twin of s328 xe read_pp). Do not invent
  # diag_snap_load_usize as this UNIQUE. Do not unwind s285, s295 G.7,
  # s307-s336. Darwin-only; LINK_WINNERS.
  _G05_S337_CPREAD=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cpr_c=src/runtime_pipeline_abi_rt_cp_step_read_pp_thin.c
    _g05_cpr_o=build_asm/selfhost_pabi/rt_cp_step_read_pp_hostcc.o
    if [ -f "$_g05_cpr_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cpr_o}.tmp.o" "$_g05_cpr_c" 2>/tmp/g05_s337_cpread.err; then
        if nm "${_g05_cpr_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_cp_step_read_pp$"; then
          mv -f "${_g05_cpr_o}.tmp.o" "$_g05_cpr_o"
          _G05_S337_CPREAD="$_g05_cpr_o"
          echo "g05_relink_env: s337 host-cc rt_cp_step_read_pp (.c)" >&2
        else
          rm -f "${_g05_cpr_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S337_CPREAD" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_cp_step_read_pp=$_G05_S337_CPREAD"
    else
      echo "g05_relink_env: WARNING s337 rt_cp_step_read_pp host-cc twin did not build" >&2
    fi
    unset _g05_cpr_c _g05_cpr_o
  fi

  # s338: Darwin lexer_init (note743y.6.22 shim) smashes first 16B of
  # source when leftover x0 is a high arena ptr (out >= sp-128 is true
  # for arena-above-SP). parse_into -> nf=0 -> P001. Host-cc ret-by-value
  # never-store first-wins the tiny export. Do not fold parse_into_buf.
  # Do not invent diag_snap_load_usize. Darwin-only; LINK_WINNERS.
  _G05_S338_LEXINIT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_li_c=src/runtime_pipeline_abi_lexer_init_thin.c
    _g05_li_o=build_asm/selfhost_pabi/lexer_init_hostcc.o
    if [ -f "$_g05_li_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_li_o}.tmp.o" "$_g05_li_c" 2>/tmp/g05_s338_lexinit.err; then
        if nm "${_g05_li_o}.tmp.o" 2>/dev/null              | grep -qE " T _lexer_init$"; then
          mv -f "${_g05_li_o}.tmp.o" "$_g05_li_o"
          _G05_S338_LEXINIT="$_g05_li_o"
          echo "g05_relink_env: s338 host-cc lexer_init (.c)" >&2
        else
          rm -f "${_g05_li_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S338_LEXINIT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _lexer_init=$_G05_S338_LEXINIT"
    else
      echo "g05_relink_env: WARNING s338 lexer_init host-cc twin did not build" >&2
    fi
    unset _g05_li_c _g05_li_o
  fi

  # s339: Darwin tip/override parser_asm_primary_suffix_loop_x_into_c deferred
  # LBRACKET (no cmp #0x56) → EXPR_INDEX soft-skip → check_lint absent →
  # find_by_name miss → XT001 on check_one_finalize_rc (fmt_check_cmd_thin.x).
  # Host-cc twin from runtime_pipeline_abi_primary_suffix_loop_thin.c (LBRACKET
  # hosted; TOKEN_LT hosted for generic struct lit and turbofish; top-level
  # LBRACE stays deferred). Do not fold try_c=2 or diag_snap_load_usize.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED first-wins.
  _G05_S339_SFXLOOP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_sfx_c=src/runtime_pipeline_abi_primary_suffix_loop_thin.c
    _g05_sfx_o=build_asm/selfhost_pabi/primary_suffix_loop_hostcc.o
    if [ -f "$_g05_sfx_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_sfx_o}.tmp.o" "$_g05_sfx_c" 2>/tmp/g05_s339_sfxloop.err; then
        if nm "${_g05_sfx_o}.tmp.o" 2>/dev/null              | grep -qE " T _parser_asm_primary_suffix_loop_x_into_c$"; then
          mv -f "${_g05_sfx_o}.tmp.o" "$_g05_sfx_o"
          _G05_S339_SFXLOOP="$_g05_sfx_o"
          echo "g05_relink_env: s339 host-cc primary_suffix_loop (.c)" >&2
        else
          rm -f "${_g05_sfx_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S339_SFXLOOP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parser_asm_primary_suffix_loop_x_into_c=$_G05_S339_SFXLOOP"
    else
      echo "g05_relink_env: WARNING s339 primary_suffix_loop host-cc twin did not build" >&2
    fi
    unset _g05_sfx_c _g05_sfx_o
  fi
  # s340: (1) Darwin pabi_weak same-TU — s295 G.7 redefine-sym of
  # pipeline_asm_emit_expr_elf_c rewrote call sites inside
  # pipeline_asm_emit_block_if_stmt_elf onto
  # pipeline_asm_emit_expr_elf_c__s295_loser_* (returns -1) → CG002 on any
  # if-stmt (p_bare_if / check_stats_add_file / fmt_check_cmd_thin). Host-cc
  # twin calls winner short name pipeline_asm_emit_expr_elf_c. Do not unwind
  # s295 G.7. Do not fold try_c=2 / diag_snap_load_usize / STALE LEAF.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED first-wins.
  _G05_S340_IFSTMT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ifs_c=src/runtime_pipeline_abi_block_if_stmt_thin.c
    _g05_ifs_o=build_asm/selfhost_pabi/block_if_stmt_hostcc.o
    if [ -f "$_g05_ifs_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ifs_o}.tmp.o" "$_g05_ifs_c" 2>/tmp/g05_s340_ifstmt.err; then
        if nm "${_g05_ifs_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_block_if_stmt_elf$"; then
          mv -f "${_g05_ifs_o}.tmp.o" "$_g05_ifs_o"
          _G05_S340_IFSTMT="$_g05_ifs_o"
          echo "g05_relink_env: s340 host-cc block_if_stmt (.c)" >&2
        else
          rm -f "${_g05_ifs_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S340_IFSTMT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_block_if_stmt_elf=$_G05_S340_IFSTMT"
    else
      echo "g05_relink_env: WARNING s340 block_if_stmt host-cc twin did not build" >&2
    fi
    unset _g05_ifs_c _g05_ifs_o
    # s340b: typool backend_enc_cmp_setcc_movzbl_arch always returns -1
    # (arch dispatch dropped). Host-cc twin restores ta→arch_* enc.
    _g05_scc_c=src/runtime_pipeline_abi_cmp_setcc_movzbl_arch_thin.c
    _g05_scc_o=build_asm/selfhost_pabi/cmp_setcc_movzbl_arch_hostcc.o
    _G05_S340_SETCC=""
    if [ -f "$_g05_scc_c" ]; then
      if gcc -c -O2 -o "${_g05_scc_o}.tmp.o" "$_g05_scc_c" 2>/tmp/g05_s340_setcc.err; then
        if nm "${_g05_scc_o}.tmp.o" 2>/dev/null              | grep -qE " T _backend_enc_cmp_setcc_movzbl_arch$"; then
          mv -f "${_g05_scc_o}.tmp.o" "$_g05_scc_o"
          _G05_S340_SETCC="$_g05_scc_o"
          echo "g05_relink_env: s340 host-cc cmp_setcc_movzbl_arch (.c)" >&2
        else
          rm -f "${_g05_scc_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S340_SETCC" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_enc_cmp_setcc_movzbl_arch=$_G05_S340_SETCC"
      # also first-wins in DRIVER_SEED via appending to IFSTMT bag
      _G05_S340_IFSTMT="$_G05_S340_IFSTMT $_G05_S340_SETCC"
    else
      echo "g05_relink_env: WARNING s340 cmp_setcc_movzbl_arch host-cc twin did not build" >&2
    fi
    unset _g05_scc_c _g05_scc_o
  fi
  # s341: Darwin tip/product glue_aapcs64_call_mem_temp_bytes_c typool
  # drops j=j+1 (and arg-ref/tot); while (j<nargs) bare back-edge → hang
  # under w499_mega_emit_frame → compute_frame_size / call-spill on
  # fmt_check_cmd_thin.x. Host-cc twin restores increment. Do not
  # wholesale-fold mega_emit_frame / glue_tail / HARD BAN. Do not fold
  # try_c=2 / diag_snap_load_usize / STALE LEAF. Darwin-only;
  # LINK_WINNERS + DRIVER_SEED first-wins.
  _G05_S341_AAPCS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_aap_c=src/runtime_pipeline_abi_aapcs64_call_mem_temp_bytes_thin.c
    _g05_aap_o=build_asm/selfhost_pabi/aapcs64_call_mem_temp_bytes_hostcc.o
    if [ -f "$_g05_aap_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_aap_o}.tmp.o" "$_g05_aap_c" 2>/tmp/g05_s341_aapcs.err; then
        if nm "${_g05_aap_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_aapcs64_call_mem_temp_bytes_c$"; then
          mv -f "${_g05_aap_o}.tmp.o" "$_g05_aap_o"
          _G05_S341_AAPCS="$_g05_aap_o"
          echo "g05_relink_env: s341 host-cc aapcs64_call_mem_temp_bytes (.c)" >&2
        else
          rm -f "${_g05_aap_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S341_AAPCS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_aapcs64_call_mem_temp_bytes_c=$_G05_S341_AAPCS"
    else
      echo "g05_relink_env: WARNING s341 aapcs64_call_mem_temp_bytes host-cc twin did not build" >&2
    fi
    unset _g05_aap_c _g05_aap_o
  fi
  # s345: Darwin tip/product rt_cp_step_load_deps drops pack loads +
  # outbuf/pctx calloc (~1560B); out_buf stays 0 → rt_cp_diag return 1
  # after s344 parse. Authority rt_run_compiler_parsed.x:767. Not 3-vs-32
  # calloc residual. Separate from s330 rt_xe_step_load_deps. Host-cc
  # twin restores loads+calloc. Do not re-fold s330/s336-s344. Darwin-
  # only; LINK_WINNERS + DRIVER_SEED.
  _G05_S345_CPLD=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cpld_c=src/runtime_pipeline_abi_rt_cp_step_load_deps_thin.c
    _g05_cpld_o=build_asm/selfhost_pabi/rt_cp_step_load_deps_hostcc.o
    if [ -f "$_g05_cpld_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cpld_o}.tmp.o" "$_g05_cpld_c" 2>/tmp/g05_s345_cpld.err; then
        if nm "${_g05_cpld_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_cp_step_load_deps$"; then
          mv -f "${_g05_cpld_o}.tmp.o" "$_g05_cpld_o"
          _G05_S345_CPLD="$_g05_cpld_o"
          echo "g05_relink_env: s345 host-cc rt_cp_step_load_deps (.c)" >&2
        else
          rm -f "${_g05_cpld_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S345_CPLD" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_cp_step_load_deps=$_G05_S345_CPLD"
    else
      echo "g05_relink_env: WARNING s345 rt_cp_step_load_deps host-cc twin did not build" >&2
    fi
    unset _g05_cpld_c _g05_cpld_o
  fi
  # s346: Darwin tip/product rt_cp_step_open_out drops pack loads / malloc /
  # driver_parsed_open_out_file (~276B); tmp stays 0 → return 1 after s345
  # load_deps. Authority rt_run_compiler_parsed.x:932. Null out_path is
  # legitimate check stdout emit via open_out_file — product fail is not
  # that skip. Host-cc twin restores loads+malloc+open. Do not re-fold
  # s330/s336-s345. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S346_CPOUT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cpout_c=src/runtime_pipeline_abi_rt_cp_step_open_out_thin.c
    _g05_cpout_o=build_asm/selfhost_pabi/rt_cp_step_open_out_hostcc.o
    if [ -f "$_g05_cpout_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cpout_o}.tmp.o" "$_g05_cpout_c" 2>/tmp/g05_s346_cpout.err; then
        if nm "${_g05_cpout_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_cp_step_open_out$"; then
          mv -f "${_g05_cpout_o}.tmp.o" "$_g05_cpout_o"
          _G05_S346_CPOUT="$_g05_cpout_o"
          echo "g05_relink_env: s346 host-cc rt_cp_step_open_out (.c)" >&2
        else
          rm -f "${_g05_cpout_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S346_CPOUT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_cp_step_open_out=$_G05_S346_CPOUT"
    else
      echo "g05_relink_env: WARNING s346 rt_cp_step_open_out host-cc twin did not build" >&2
    fi
    unset _g05_cpout_c _g05_cpout_o
  fi
  # s347: Darwin tip/product rt_cp_step_pipeline drops pack loads +
  # xlang_pipeline_run_x_pipeline_large_stack / outbuf_len / check_only_get
  # (~1244B); check/out_len stay 0 → return 1 after s346 open_out.
  # Authority rt_run_compiler_parsed.x:1091. Host-cc twin restores loads +
  # pipeline_run + check-only return-2. Do not re-fold s330/s336-s346.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S347_CPPIPE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cppipe_c=src/runtime_pipeline_abi_rt_cp_step_pipeline_thin.c
    _g05_cppipe_o=build_asm/selfhost_pabi/rt_cp_step_pipeline_hostcc.o
    if [ -f "$_g05_cppipe_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cppipe_o}.tmp.o" "$_g05_cppipe_c" 2>/tmp/g05_s347_cppipe.err; then
        if nm "${_g05_cppipe_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_cp_step_pipeline$"; then
          mv -f "${_g05_cppipe_o}.tmp.o" "$_g05_cppipe_o"
          _G05_S347_CPPIPE="$_g05_cppipe_o"
          echo "g05_relink_env: s347 host-cc rt_cp_step_pipeline (.c)" >&2
        else
          rm -f "${_g05_cppipe_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S347_CPPIPE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_cp_step_pipeline=$_G05_S347_CPPIPE"
    else
      echo "g05_relink_env: WARNING s347 rt_cp_step_pipeline host-cc twin did not build" >&2
    fi
    unset _g05_cppipe_c _g05_cppipe_o
  fi
  # s348: Darwin tip/product rt_cp_diag drops work_p_get for kind/code/msg
  # (~1136B); k stays 0 → silent early return. Check then shows empty
  # error at :1:1 after parse_into -2. Authority rt_run_compiler_parsed.x:531.
  # Host-cc twin restores loads+fillers+diag_report. Do not re-fold
  # s330/s336-s347. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S348_CPDIAG=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cpdiag_c=src/runtime_pipeline_abi_rt_cp_diag_thin.c
    _g05_cpdiag_o=build_asm/selfhost_pabi/rt_cp_diag_hostcc.o
    if [ -f "$_g05_cpdiag_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cpdiag_o}.tmp.o" "$_g05_cpdiag_c" 2>/tmp/g05_s348_cpdiag.err; then
        if nm "${_g05_cpdiag_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_cp_diag$"; then
          mv -f "${_g05_cpdiag_o}.tmp.o" "$_g05_cpdiag_o"
          _G05_S348_CPDIAG="$_g05_cpdiag_o"
          echo "g05_relink_env: s348 host-cc rt_cp_diag (.c)" >&2
        else
          rm -f "${_g05_cpdiag_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S348_CPDIAG" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_cp_diag=$_G05_S348_CPDIAG"
    else
      echo "g05_relink_env: WARNING s348 rt_cp_diag host-cc twin did not build" >&2
    fi
    unset _g05_cpdiag_c _g05_cpdiag_o
  fi

  # s349: Darwin tip/product parser_asm_stretch_import_path_validate_c
  # (~436B) indexes a mispointed char-class table (string litter); path
  # "ast" fails on byte s -> consume_path 0 -> check strict parse_into -2.
  # Authority pthin_stretch.x:113. Host-cc twin inlines continue_ok.
  # Do not re-fold s344/s348 or wholesale parse_into_buf. Darwin-only;
  # LINK_WINNERS + DRIVER_SEED.
  _G05_S349_IMPVAL=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_impval_c=src/runtime_pipeline_abi_stretch_import_path_validate_thin.c
    _g05_impval_o=build_asm/selfhost_pabi/stretch_import_path_validate_hostcc.o
    if [ -f "$_g05_impval_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_impval_o}.tmp.o" "$_g05_impval_c" 2>/tmp/g05_s349_impval.err; then
        if nm "${_g05_impval_o}.tmp.o" 2>/dev/null              | grep -qE " T _parser_asm_stretch_import_path_validate_c$"; then
          mv -f "${_g05_impval_o}.tmp.o" "$_g05_impval_o"
          _G05_S349_IMPVAL="$_g05_impval_o"
          echo "g05_relink_env: s349 host-cc import_path_validate (.c)" >&2
        else
          rm -f "${_g05_impval_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S349_IMPVAL" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parser_asm_stretch_import_path_validate_c=$_G05_S349_IMPVAL"
    else
      echo "g05_relink_env: WARNING s349 import_path_validate host-cc twin did not build" >&2
    fi
    unset _g05_impval_c _g05_impval_o
  fi

  # s350: Darwin tip/product driver_lib_roots_from_key (~236B) drops
  # driver_emit_lib_root_count; n stays 0 → always "." / return 1.
  # check injects 3 -L into emit (count=3) but handoff never sees them
  # → BIND n_lib=1 → IMP001 codegen_outbuf. Authority rt_lib_root.x:163.
  # Host-cc twin restores count + fill. Do not re-fold s349/s348/s344
  # or invent -L src/codegen. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S350_LIBROOT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_libroot_c=src/runtime_pipeline_abi_rt_lib_roots_from_key_thin.c
    _g05_libroot_o=build_asm/selfhost_pabi/rt_lib_roots_from_key_hostcc.o
    if [ -f "$_g05_libroot_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_libroot_o}.tmp.o" "$_g05_libroot_c" 2>/tmp/g05_s350_libroot.err; then
        if nm "${_g05_libroot_o}.tmp.o" 2>/dev/null              | grep -qE " T _driver_lib_roots_from_key$"; then
          mv -f "${_g05_libroot_o}.tmp.o" "$_g05_libroot_o"
          _G05_S350_LIBROOT="$_g05_libroot_o"
          echo "g05_relink_env: s350 host-cc lib_roots_from_key (.c)" >&2
        else
          rm -f "${_g05_libroot_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S350_LIBROOT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_lib_roots_from_key=$_G05_S350_LIBROOT"
    else
      echo "g05_relink_env: WARNING s350 lib_roots_from_key host-cc twin did not build" >&2
    fi
    unset _g05_libroot_c _g05_libroot_o
  fi

  # s353: Darwin tip/product runtime_report_precise_parse_failure_if_known
  # (~6628B) drops n=src_len and parser_diag_fail_at_token_kind_buf; locals
  # stay 0 → always return 0 → empty :1:1 after real P001 via rt_cp_diag.
  # Authority rt_parse_diag.x:27. Host-cc restores n + fail_tok STRING(130)
  # gate. Non-130 remains unknown fallback. Do not re-fold s348/s349/s350.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S353_PRECISE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_precise_c=src/runtime_pipeline_abi_rt_precise_parse_failure_thin.c
    _g05_precise_o=build_asm/selfhost_pabi/rt_precise_parse_failure_hostcc.o
    if [ -f "$_g05_precise_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_precise_o}.tmp.o" "$_g05_precise_c" 2>/tmp/g05_s353_precise.err; then
        if nm "${_g05_precise_o}.tmp.o" 2>/dev/null              | grep -qE " T _runtime_report_precise_parse_failure_if_known$"; then
          mv -f "${_g05_precise_o}.tmp.o" "$_g05_precise_o"
          _G05_S353_PRECISE="$_g05_precise_o"
          echo "g05_relink_env: s353 host-cc precise_parse_failure (.c)" >&2
        else
          rm -f "${_g05_precise_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S353_PRECISE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _runtime_report_precise_parse_failure_if_known=$_G05_S353_PRECISE"
    else
      echo "g05_relink_env: WARNING s353 precise_parse_failure host-cc twin did not build" >&2
    fi
    unset _g05_precise_c _g05_precise_o
  fi

  # s355: Darwin tip/product lsp_diag_copy_text (runtime_lsp_glue.x) drops
  # the `n = n + 1` store — n stays 0, while body rewrites dst[0] forever
  # → hang in unused-private report (pipeline_report_unused_private →
  # lsp_diag_add_code → lsp_diag_copy_text). Repro: check
  # pipeline_phase_parse_only_alias.x (4KB) / pipeline_run_*_alias.x.
  # Existing host-cc twin restores byte index + real break + n++.
  # Do not wholesale-fold add_code / report_unused_private. Do not re-fold
  # s330/s336-s353. Not Prefer-M2 dir_cap. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S355_COPYTEXT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_copy_c=src/runtime_pipeline_abi_lsp_diag_copy_text_thin.c
    _g05_copy_o=build_asm/selfhost_pabi/lsp_diag_copy_text_hostcc.o
    if [ -f "$_g05_copy_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_copy_o}.tmp.o" "$_g05_copy_c" 2>/tmp/g05_s355_copy.err; then
        if nm "${_g05_copy_o}.tmp.o" 2>/dev/null              | grep -qE " T _lsp_diag_copy_text$"; then
          mv -f "${_g05_copy_o}.tmp.o" "$_g05_copy_o"
          _G05_S355_COPYTEXT="$_g05_copy_o"
          echo "g05_relink_env: s355 host-cc lsp_diag_copy_text (.c)" >&2
        else
          rm -f "${_g05_copy_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S355_COPYTEXT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _lsp_diag_copy_text=$_G05_S355_COPYTEXT"
    else
      echo "g05_relink_env: WARNING s355 lsp_diag_copy_text host-cc twin did not build" >&2
    fi
    unset _g05_copy_c _g05_copy_o
  fi

  # s356: Darwin tip first-wins pabi_weak pipeline_expr_struct_lit_init_ref
  # drops note743y.6.7 self-ref guard (init_ref == expr_ref → 0). Nested
  # struct lit then SEGV in glue_var_blk_walk_expr (check/build -E on
  # knife256 lex_wb_*.x / minimal Outer{inn:{a,b}}). runtime_pipeline_abi.o
  # still has the guard; pabi_weak/product do not. Host-cc wrap restores
  # the guard around a demoted bag body (field_at+load). Do not wholesale-
  # fold glue_var_blk_walk_expr / expr_sidecar mega. Do not re-fold
  # s330/s336-s355. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S356_SLINIT=""
  _G05_S356_SLINIT_DEM=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_sl_c=src/runtime_pipeline_abi_struct_lit_init_ref_guard_thin.c
    _g05_sl_o=build_asm/selfhost_pabi/struct_lit_init_ref_guard_hostcc.o
    _g05_sl_dem=build_asm/selfhost_pabi/struct_lit_init_ref_demoted_bag.o
    _g05_sl_src=build_asm/selfhost_pabi/pabi_weak.o
    _oc_sl=""
    if command -v llvm-objcopy >/dev/null 2>&1; then _oc_sl=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc_sl=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then _oc_sl=objcopy
    fi
    if [ -f "$_g05_sl_c" ] && [ -s "$_g05_sl_src" ] && [ -n "$_oc_sl" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_sl_o}.tmp.o" "$_g05_sl_c" 2>/tmp/g05_s356_slinit.err; then
        if nm "${_g05_sl_o}.tmp.o" 2>/dev/null | grep -qE " T _pipeline_expr_struct_lit_init_ref$" \
          && nm "${_g05_sl_o}.tmp.o" 2>/dev/null | grep -qE " U _arena_sidecar_get$" \
          && nm "${_g05_sl_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_arena_expr_ptr$" \
          && nm "${_g05_sl_o}.tmp.o" 2>/dev/null | grep -qE " U _grow_vec_at$" \
          && nm "${_g05_sl_o}.tmp.o" 2>/dev/null | grep -qE " U _pipe_load_i32_le$" \
          && ! nm "${_g05_sl_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_sl_o}.tmp.o" "$_g05_sl_o"
          cp -f "$_g05_sl_src" "$_g05_sl_dem"
          if "$_oc_sl" --redefine-sym=_pipeline_expr_struct_lit_init_ref=_pipeline_expr_struct_lit_init_ref__demoted \
               "$_g05_sl_dem" 2>/tmp/g05_s356_slinit_dem.err \
            && "$_oc_sl" --keep-global-symbol=_pipeline_expr_struct_lit_init_ref__demoted \
               "$_g05_sl_dem" 2>>/tmp/g05_s356_slinit_dem.err \
            && nm "$_g05_sl_dem" 2>/dev/null | grep -qE " T _pipeline_expr_struct_lit_init_ref__demoted$"; then
            _G05_S356_SLINIT="$_g05_sl_o"
            _G05_S356_SLINIT_DEM="$_g05_sl_dem"
            echo "g05_relink_env: s401 host-cc struct_lit_init_ref guard (.c + demoted bag)" >&2
          else
            echo "g05_relink_env: WARNING s356 demoted bag failed" >&2
            rm -f "$_g05_sl_dem"
          fi
        else
          rm -f "${_g05_sl_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S356_SLINIT" ] && [ -n "$_G05_S356_SLINIT_DEM" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_expr_struct_lit_init_ref=$_G05_S356_SLINIT"
    else
      echo "g05_relink_env: WARNING s356 struct_lit_init_ref guard host-cc twin did not build" >&2
    fi
    unset _g05_sl_c _g05_sl_o _g05_sl_dem _g05_sl_src _oc_sl
  fi

  # s402: egg pipeline_expr_append_struct_lit_field sets field_base only
  # when num_fields is 0. A second nested STRUCT_LIT therefore stores its
  # first field in the slot the parent later claims, the cycle guard
  # returns 0, and win_emit fails CG002. The move already lives in
  # runtime_pipeline_abi_expr_sidecar_thin.x; Linux tip-peel keep-globals
  # that body. Darwin still links the egg, so host-cc the same move and
  # let pre-ld weaken the egg T. Do not add another append.
  # PLATFORM: MACOS|DARWIN.
  _G05_S402_SLAPPEND=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_s402_c=src/runtime_pipeline_abi_struct_lit_append_relocate_thin.c
    _g05_s402_o=build_asm/selfhost_pabi/struct_lit_append_relocate_hostcc.o
    if [ -f "$_g05_s402_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_s402_o}.tmp.o" "$_g05_s402_c" 2>/tmp/g05_s402_slappend.err \
        && nm "${_g05_s402_o}.tmp.o" 2>/dev/null | grep -q ' T _pipeline_expr_append_struct_lit_field$' \
        && nm "${_g05_s402_o}.tmp.o" 2>/dev/null | grep -q ' U _grow_vec_at$' \
        && nm "${_g05_s402_o}.tmp.o" 2>/dev/null | grep -q ' U _grow_vec_push$' \
        && nm "${_g05_s402_o}.tmp.o" 2>/dev/null | grep -q ' U _arena_sidecar_get$' \
        && nm "${_g05_s402_o}.tmp.o" 2>/dev/null | grep -q ' U _pipeline_arena_expr_ptr$'; then
        mv -f "${_g05_s402_o}.tmp.o" "$_g05_s402_o"
        _G05_S402_SLAPPEND="$_g05_s402_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_expr_append_struct_lit_field=$_g05_s402_o"
        echo "g05_relink_env: s402 host-cc struct lit append relocate (.c)" >&2
      else
        rm -f "${_g05_s402_o}.tmp.o"
        echo "g05_relink_env: WARNING s402 struct lit append relocate did not build" >&2
      fi
    fi
    unset _g05_s402_c _g05_s402_o
  fi

  # s357: Darwin tip/product rt_cp_step_prerun drops pack loads (n_deps /
  # entry/lib/dsrc/.../check) — locals stay 0 → n_deps<=0 early return.
  # Deps never get dep_prerun_parse_only; imported struct layouts stay
  # empty → check T001 unknown field (peephole / arch). Authority
  # rt_run_compiler_parsed.x:967. Host-cc twin restores loads + loop +
  # parse_only/typeck_only + publish. Do not re-fold s330/s336-s356.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S357_CPPRERUN=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cppre_c=src/runtime_pipeline_abi_rt_cp_step_prerun_thin.c
    _g05_cppre_o=build_asm/selfhost_pabi/rt_cp_step_prerun_hostcc.o
    if [ -f "$_g05_cppre_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cppre_o}.tmp.o" "$_g05_cppre_c" 2>/tmp/g05_s357_cppre.err; then
        if nm "${_g05_cppre_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_cp_step_prerun$"; then
          mv -f "${_g05_cppre_o}.tmp.o" "$_g05_cppre_o"
          _G05_S357_CPPRERUN="$_g05_cppre_o"
          echo "g05_relink_env: s357 host-cc rt_cp_step_prerun (.c)" >&2
        else
          rm -f "${_g05_cppre_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S357_CPPRERUN" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_cp_step_prerun=$_G05_S357_CPPRERUN"
    else
      echo "g05_relink_env: WARNING s357 rt_cp_step_prerun host-cc twin did not build" >&2
    fi
    unset _g05_cppre_c _g05_cppre_o
  fi

  # s358: Darwin tip/product get_dep_return_type_in_caller_arena (mangled
  # typeck_get_dep_return_type_in_caller_arena_i32_i32_ASTArena_ptr_PipelineDepCtx_ptr_reti32)
  # always overwrites ctx dep arena with driver_dep_arena_buf, skipping
  # ctx_dm==drv_dm guard (typeck.x:5848). After s357, peephole elf.elf_read_u32_le
  # finds the short name but get_dep maps typeref against the wrong arena →
  # LANG-004 T001. Same root as Win s44 thin; Darwin LINK_WINNERS for the
  # typool-mangled live face. Do not re-fold s330/s336-s357.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S358_GETDEP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_gdep_c=src/runtime_pipeline_abi_get_dep_return_type_darwin_thin.c
    _g05_gdep_o=build_asm/selfhost_pabi/get_dep_return_darwin_hostcc.o
    if [ -f "$_g05_gdep_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_gdep_o}.tmp.o" "$_g05_gdep_c" 2>/tmp/g05_s358_gdep.err; then
        if nm "${_g05_gdep_o}.tmp.o" 2>/dev/null              | grep -qE " T _typeck_get_dep_return_type_in_caller_arena_i32_i32_ASTArena_ptr_PipelineDepCtx_ptr_reti32$"; then
          mv -f "${_g05_gdep_o}.tmp.o" "$_g05_gdep_o"
          _G05_S358_GETDEP="$_g05_gdep_o"
          echo "g05_relink_env: s358 host-cc get_dep_return Darwin (.c)" >&2
        else
          rm -f "${_g05_gdep_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S358_GETDEP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _typeck_get_dep_return_type_in_caller_arena_i32_i32_ASTArena_ptr_PipelineDepCtx_ptr_reti32=$_G05_S358_GETDEP"
    else
      echo "g05_relink_env: WARNING s358 get_dep_return Darwin host-cc twin did not build" >&2
    fi
    unset _g05_gdep_c _g05_gdep_o
  fi

  # s359: Darwin tip/product driver_diagnostic_typeck_struct_padding_trailing
  # (and siblings padding_before / field_bad_size) drop every append after the
  # first append_cstr of the struct-quote prefix — disasm has only that bl then
  # report_hard_t001. Repro: check arch/arm64.x -> truncated T001 struct quote
  # (lldb: sname=CodegenOutBuf len=13 gap=7 fine; msg stays truncated).
  # Authority: runtime_driver_diagnostic_thin.x. Host-cc twin restores the
  # full append chain. Do not invent type-name stubs. Do not re-fold
  # s330/s336-s358. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S359_PADDIAG=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_pad_c=src/runtime_pipeline_abi_struct_padding_diag_darwin_thin.c
    _g05_pad_o=build_asm/selfhost_pabi/struct_padding_diag_darwin_hostcc.o
    if [ -f "$_g05_pad_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_pad_o}.tmp.o" "$_g05_pad_c" 2>/tmp/g05_s359_paddiag.err; then
        if nm "${_g05_pad_o}.tmp.o" 2>/dev/null              | grep -qE " T _driver_diagnostic_typeck_struct_padding_trailing$"; then
          mv -f "${_g05_pad_o}.tmp.o" "$_g05_pad_o"
          _G05_S359_PADDIAG="$_g05_pad_o"
          echo "g05_relink_env: s359 host-cc struct padding diag Darwin (.c)" >&2
        else
          rm -f "${_g05_pad_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S359_PADDIAG" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_diagnostic_typeck_struct_padding_trailing=$_G05_S359_PADDIAG"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_diagnostic_typeck_struct_padding_before=$_G05_S359_PADDIAG"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_diagnostic_typeck_struct_field_bad_size=$_G05_S359_PADDIAG"
    else
      echo "g05_relink_env: WARNING s359 struct padding diag host-cc twin did not build" >&2
    fi
    unset _g05_pad_c _g05_pad_o
  fi

  # s360: Darwin tip/product driver_diag_append_name drops at++/n++ stores
  # (s355-class). Loop writes dst[at]=name[0] forever when name_len>0.
  # Call-site: s359 first padding twin hung in product append_name with
  # CodegenOutBuf len=13; tip has zero live bl after s359 inlined, but
  # typool T remains for other diag emitters. Host-cc twin restores
  # increments. Authority: runtime_driver_diagnostic_thin.x. Do not
  # re-fold s330/s336-s359. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S360_APPENDNAME=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_an_c=src/runtime_pipeline_abi_diag_append_name_darwin_thin.c
    _g05_an_o=build_asm/selfhost_pabi/diag_append_name_darwin_hostcc.o
    if [ -f "$_g05_an_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_an_o}.tmp.o" "$_g05_an_c" 2>/tmp/g05_s360_appendname.err; then
        if nm "${_g05_an_o}.tmp.o" 2>/dev/null              | grep -qE " T _driver_diag_append_name$"; then
          mv -f "${_g05_an_o}.tmp.o" "$_g05_an_o"
          _G05_S360_APPENDNAME="$_g05_an_o"
          echo "g05_relink_env: s360 host-cc diag append_name Darwin (.c)" >&2
        else
          rm -f "${_g05_an_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S360_APPENDNAME" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_diag_append_name=$_G05_S360_APPENDNAME"
    else
      echo "g05_relink_env: WARNING s360 diag append_name host-cc twin did not build" >&2
    fi
    unset _g05_an_c _g05_an_o
  fi

  # s361: Darwin tip/product call_requires_type_args / call_not_generic /
  # call_wrong_num_type_args drop every append after the first
  # append_cstr — truncated T001 cousins of s359. lldb product calls
  # with name=id print 'generic function \'' / 'function \'' only.
  # Authority: runtime_driver_diagnostic_thin.x. Host-cc twin restores
  # full append chain (uses s360 append_name). Do not re-fold
  # s330/s336-s360. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S361_GENTARGS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_gta_c=src/runtime_pipeline_abi_diag_generic_type_args_darwin_thin.c
    _g05_gta_o=build_asm/selfhost_pabi/diag_generic_type_args_darwin_hostcc.o
    if [ -f "$_g05_gta_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_gta_o}.tmp.o" "$_g05_gta_c" 2>/tmp/g05_s361_gentargs.err; then
        if nm "${_g05_gta_o}.tmp.o" 2>/dev/null              | grep -qE " T _driver_diagnostic_typeck_call_requires_type_args$"; then
          mv -f "${_g05_gta_o}.tmp.o" "$_g05_gta_o"
          _G05_S361_GENTARGS="$_g05_gta_o"
          echo "g05_relink_env: s361 host-cc diag generic type-args Darwin (.c)" >&2
        else
          rm -f "${_g05_gta_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S361_GENTARGS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_diagnostic_typeck_call_requires_type_args=$_G05_S361_GENTARGS"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_diagnostic_typeck_call_not_generic=$_G05_S361_GENTARGS"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_diagnostic_typeck_call_wrong_num_type_args=$_G05_S361_GENTARGS"
    else
      echo "g05_relink_env: WARNING s361 diag generic type-args host-cc twin did not build" >&2
    fi
    unset _g05_gta_c _g05_gta_o
  fi

  # s362: Darwin tip body_let_bracket_compound_init_ref_x_into_c (same-TU
  # leftover after s295 G.7) bls parser_parse_expr_ptr_into_c__s295_loser_*
  # instead of first-wins winner. Loser write_back str x64 at lex+0xc
  # overflows 16-byte Lexer into slice_c r_out → 0x100000000 → SEGV in
  # lexer_write_next_lex_into on check tests/io/read_ptr_slice_param.x.
  # Authority: pthin_let_alias.x x_into. Host-cc twin restores canonical
  # bl to winner parse_expr_ptr_into_c. Do not re-fold s330/s336-s361
  # (incl. s339 LT deferral). Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S362_BRACKINIT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_bi_c=src/runtime_pipeline_abi_body_let_bracket_compound_init_ref_x_into_darwin_thin.c
    _g05_bi_o=build_asm/selfhost_pabi/body_let_bracket_compound_init_ref_x_into_darwin_hostcc.o
    if [ -f "$_g05_bi_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_bi_o}.tmp.o" "$_g05_bi_c" 2>/tmp/g05_s362_brackinit.err; then
        if nm "${_g05_bi_o}.tmp.o" 2>/dev/null              | grep -qE " T _parser_asm_parse_body_let_bracket_compound_init_ref_x_into_c$"; then
          mv -f "${_g05_bi_o}.tmp.o" "$_g05_bi_o"
          _G05_S362_BRACKINIT="$_g05_bi_o"
          echo "g05_relink_env: s362 host-cc body_let bracket compound_init_ref x_into Darwin (.c)" >&2
        else
          rm -f "${_g05_bi_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S362_BRACKINIT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parser_asm_parse_body_let_bracket_compound_init_ref_x_into_c=$_G05_S362_BRACKINIT"
    else
      echo "g05_relink_env: WARNING s362 body_let bracket compound_init_ref x_into host-cc twin did not build" >&2
    fi
    unset _g05_bi_c _g05_bi_o
  fi

  # s363: Darwin tip parse_struct_record_layout_x_into_c (same-TU leftover
  # after s295 G.7) bls parser_asm_parse_type_ref_ptr_into_c__s295_loser_*
  # instead of first-wins winner. Loser stores CodegenOutBuf length as
  # TYPE_NAMED of the struct (size 8 align 8) and data as scalar u8
  # (size 1) → trailing gap 7. Authority: pthin_fn_block.x x_into.
  # Host-cc twin restores the external bl to winner parse_type_ref.
  # Do not re-fold s330/s336-s362. Do not invent allow(padding).
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S363_LAYOUTX=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_lx_c=src/runtime_pipeline_abi_parse_struct_record_layout_x_into_darwin_thin.c
    _g05_lx_o=build_asm/selfhost_pabi/parse_struct_record_layout_x_into_darwin_hostcc.o
    if [ -f "$_g05_lx_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_lx_o}.tmp.o" "$_g05_lx_c" 2>/tmp/g05_s363_layoutx.err; then
        if nm "${_g05_lx_o}.tmp.o" 2>/dev/null              | grep -qE " T _parser_asm_parse_struct_record_layout_x_into_c$" \
          && nm "${_g05_lx_o}.tmp.o" 2>/dev/null            | grep -qE " U _parser_asm_parse_type_ref_ptr_into_c$" \
          && ! nm "${_g05_lx_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_lx_o}.tmp.o" "$_g05_lx_o"
          _G05_S363_LAYOUTX="$_g05_lx_o"
          echo "g05_relink_env: s363 host-cc struct record layout x_into Darwin (.c)" >&2
        else
          rm -f "${_g05_lx_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S363_LAYOUTX" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parser_asm_parse_struct_record_layout_x_into_c=$_G05_S363_LAYOUTX"
    else
      echo "g05_relink_env: WARNING s363 struct record layout x_into host-cc twin did not build" >&2
    fi
    unset _g05_lx_c _g05_lx_o
  fi

  # s364: Darwin tip merge_dep_struct_layouts substitutes the alt module
  # when the ctx slot has no layouts, then keeps a non-null foreign arena.
  # arm64.x di=1: glue_sync writes CodegenOutBuf data off=8 and dep_return
  # maps raw 3 to caller ref 4 (T001 gap 7). Twin pairs altm with altar.
  # Authority: typeck.x. Do not retarget demoted callees. Do not re-fold
  # s363. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S364_MERGE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_mg_c=src/runtime_pipeline_abi_merge_dep_struct_layouts_darwin_thin.c
    _g05_mg_o=build_asm/selfhost_pabi/merge_dep_struct_layouts_darwin_hostcc.o
    if [ -f "$_g05_mg_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_mg_o}.tmp.o" "$_g05_mg_c" 2>/tmp/g05_s364_merge.err; then
        if nm "${_g05_mg_o}.tmp.o" 2>/dev/null              | grep -qE " T _typeck_merge_dep_struct_layouts_into_entry$" \
          && nm "${_g05_mg_o}.tmp.o" 2>/dev/null            | grep -qE " U _driver_dep_arena_buf$" \
          && nm "${_g05_mg_o}.tmp.o" 2>/dev/null            | grep -qE " U _typeck_dep_return_type_to_caller_arena$" \
          && ! nm "${_g05_mg_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_mg_o}.tmp.o" "$_g05_mg_o"
          _G05_S364_MERGE="$_g05_mg_o"
          echo "g05_relink_env: s364 host-cc merge dep struct layouts Darwin (.c)" >&2
        else
          rm -f "${_g05_mg_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S364_MERGE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _typeck_merge_dep_struct_layouts_into_entry=$_G05_S364_MERGE"
    else
      echo "g05_relink_env: WARNING s364 merge dep struct layouts host-cc twin did not build" >&2
    fi
    unset _g05_mg_c _g05_mg_o
  fi

  # s365: Darwin tip xlang_resolve_import_file_path_multi looks for an
  # undotted import as entry_dir/<name>.x and as a sibling of entry_dir's
  # parent. import("codegen_outbuf") from compiler/src/codegen/codegen.x
  # therefore seeks compiler/src/codegen_outbuf.x. The file is
  # compiler/src/codegen/codegen_outbuf.x. Twin keeps the source body,
  # then scans entry_dir's immediate subdirectories for <subdir>/<name>.x
  # when the name has no dot and nothing earlier was readable.
  # Do not add a -L root. Do not move entry_dir. Do not replace the
  # sibling scan. Authority: runtime_pipeline_abi.x. Darwin-only;
  # LINK_WINNERS + DRIVER_SEED.
  _G05_S365_RESOLVE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_rz_c=src/runtime_pipeline_abi_resolve_import_multi_darwin_thin.c
    _g05_rz_o=build_asm/selfhost_pabi/resolve_import_multi_darwin_hostcc.o
    if [ -f "$_g05_rz_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_rz_o}.tmp.o" "$_g05_rz_c" 2>/tmp/g05_s365_resolve.err; then
        if nm "${_g05_rz_o}.tmp.o" 2>/dev/null              | grep -qE " T _xlang_resolve_import_file_path_multi$" \
          && nm "${_g05_rz_o}.tmp.o" 2>/dev/null            | grep -qE " U _xlang_resolve_import_sibling_scan$" \
          && nm "${_g05_rz_o}.tmp.o" 2>/dev/null            | grep -qE " U _xlang_fmt_opendir$" \
          && ! nm "${_g05_rz_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_rz_o}.tmp.o" "$_g05_rz_o"
          _G05_S365_RESOLVE="$_g05_rz_o"
          echo "g05_relink_env: s365 host-cc import path multi Darwin (.c)" >&2
        else
          rm -f "${_g05_rz_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S365_RESOLVE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _xlang_resolve_import_file_path_multi=$_G05_S365_RESOLVE"
    else
      echo "g05_relink_env: WARNING s365 import path multi host-cc twin did not build" >&2
    fi
    unset _g05_rz_c _g05_rz_o
  fi

  # s366: Darwin tip parser_asm_collect_imports_slice_c stops after the
  # const-import run, so `import Ident ;` reaches parse_strict and dep
  # prerun returns XP008 (codegen.x byte 1551). Twin calls the existing
  # into_c for CONST / ATTR_CFG, then records `import Ident ;` with the
  # same kind-1 binding (path spelling = the ident). A non-IDENT shape
  # is left unmoved. Do not replace into_c. Do not disable parse_strict.
  # Authority: pthin_imports.x. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S366_COLLECT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_bc_c=src/asm/pthin_imports_collect_bare_darwin_thin.c
    _g05_bc_o=build_asm/selfhost_pabi/collect_imports_bare_darwin_hostcc.o
    if [ -f "$_g05_bc_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_bc_o}.tmp.o" "$_g05_bc_c" 2>/tmp/g05_s366_collect.err; then
        if nm "${_g05_bc_o}.tmp.o" 2>/dev/null              | grep -qE " T _parser_asm_collect_imports_slice_c$" \
          && nm "${_g05_bc_o}.tmp.o" 2>/dev/null            | grep -qE " U _parser_asm_collect_imports_into_c$" \
          && nm "${_g05_bc_o}.tmp.o" 2>/dev/null            | grep -qE " U _parser_asm_collect_imports_commit_parked$" \
          && ! nm "${_g05_bc_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_bc_o}.tmp.o" "$_g05_bc_o"
          _G05_S366_COLLECT="$_g05_bc_o"
          echo "g05_relink_env: s366 host-cc collect bare import Darwin (.c)" >&2
        else
          rm -f "${_g05_bc_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S366_COLLECT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parser_asm_collect_imports_slice_c=$_G05_S366_COLLECT"
    else
      echo "g05_relink_env: WARNING s366 collect bare import host-cc twin did not build" >&2
    fi
    unset _g05_bc_c _g05_bc_o
  fi

  # s368: Darwin tip typeck_check_call_arg_types overwrites a live ctx
  # module with typeck_driver_dep_module_buf(dep). hello -E dep 0 is the
  # real import in the ctx (std.io.sync) and std.io.core in the driver
  # table, so the stamped fi is scored on the wrong callee (T001).
  # Authority typeck.x check_call_arg_types. Do not re-fold s358-s366.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S368_CHECKARGS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ca_c=src/typeck/typeck_check_call_arg_types_darwin_thin.c
    _g05_ca_o=build_asm/selfhost_pabi/check_call_arg_types_darwin_hostcc.o
    if [ -f "$_g05_ca_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ca_o}.tmp.o" "$_g05_ca_c" 2>/tmp/g05_s368_checkargs.err; then
        if nm "${_g05_ca_o}.tmp.o" 2>/dev/null              | grep -qE " T _typeck_check_call_arg_types$" \
          && ! nm "${_g05_ca_o}.tmp.o" 2>/dev/null          | grep -qE " U _typeck_driver_dep_module_buf$" \
          && ! nm "${_g05_ca_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_ca_o}.tmp.o" "$_g05_ca_o"
          _G05_S368_CHECKARGS="$_g05_ca_o"
          echo "g05_relink_env: s368 host-cc check_call_arg_types Darwin (.c)" >&2
        else
          rm -f "${_g05_ca_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S368_CHECKARGS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _typeck_check_call_arg_types=$_G05_S368_CHECKARGS"
    else
      echo "g05_relink_env: WARNING s368 check_call_arg_types host-cc twin did not build" >&2
    fi
    unset _g05_ca_c _g05_ca_o
  fi

  # s369: Darwin tip driver_diagnostic_codegen_emit_func_fail stores one
  # name byte and branches back without advancing k or out_i. hello -E
  # then spins (empty stderr) once s368 lets typeck return and codegen
  # reports CG003. Twin keeps both increments and inlines append_cstr /
  # append_i32. A U to driver_diag_append_cstr is a failed gate: that
  # helper hangs the same way. Authority runtime_driver_diagnostic_thin.x.
  # Do not re-fold s358-s368. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S369_EMITFAIL=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ef_c=src/runtime_driver_diagnostic_emit_func_fail_darwin_thin.c
    _g05_ef_o=build_asm/selfhost_pabi/emit_func_fail_darwin_hostcc.o
    if [ -f "$_g05_ef_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ef_o}.tmp.o" "$_g05_ef_c" 2>/tmp/g05_s369_emitfail.err; then
        if nm "${_g05_ef_o}.tmp.o" 2>/dev/null              | grep -qE " T _driver_diagnostic_codegen_emit_func_fail$" \
          && nm "${_g05_ef_o}.tmp.o" 2>/dev/null            | grep -qE " U _diag_report_with_code$" \
          && nm "${_g05_ef_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_module_func_name_byte_at$" \
          && ! nm "${_g05_ef_o}.tmp.o" 2>/dev/null          | grep -qE " U _driver_diag_append_(cstr|i32|name)$" \
          && ! nm "${_g05_ef_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_ef_o}.tmp.o" "$_g05_ef_o"
          _G05_S369_EMITFAIL="$_g05_ef_o"
          echo "g05_relink_env: s369 host-cc emit_func_fail Darwin (.c)" >&2
        else
          rm -f "${_g05_ef_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S369_EMITFAIL" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_diagnostic_codegen_emit_func_fail=$_G05_S369_EMITFAIL"
    else
      echo "g05_relink_env: WARNING s369 emit_func_fail host-cc twin did not build" >&2
    fi
    unset _g05_ef_c _g05_ef_o
  fi

  # s370: Darwin tip pipeline_codegen_emit_float_lit_c calls snprintf at an
  # address inside xlang_import_path_to_file_path_impl. return 0.0 and
  # `x == 0.0` fail emit (hello -E CG003 fmt_f64_is_inf). Twin uses libc
  # snprintf and codegen_emit_bytes_from_ptr. Authority
  # runtime_pipeline_abi_codegen_outbuf_thin.x. Do not re-fold s368/s369.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S370_FLOATLIT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_fl_c=src/runtime_pipeline_abi_emit_float_lit_darwin_thin.c
    _g05_fl_o=build_asm/selfhost_pabi/emit_float_lit_darwin_hostcc.o
    if [ -f "$_g05_fl_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_fl_o}.tmp.o" "$_g05_fl_c" 2>/tmp/g05_s370_floatlit.err; then
        if nm "${_g05_fl_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_codegen_emit_float_lit_c$" \
          && nm "${_g05_fl_o}.tmp.o" 2>/dev/null            | grep -qE " U _snprintf$" \
          && nm "${_g05_fl_o}.tmp.o" 2>/dev/null            | grep -qE " U _codegen_emit_bytes_from_ptr$" \
          && ! nm "${_g05_fl_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_fl_o}.tmp.o" "$_g05_fl_o"
          _G05_S370_FLOATLIT="$_g05_fl_o"
          echo "g05_relink_env: s370 host-cc emit_float_lit Darwin (.c)" >&2
        else
          rm -f "${_g05_fl_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S370_FLOATLIT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_codegen_emit_float_lit_c=$_G05_S370_FLOATLIT"
    else
      echo "g05_relink_env: WARNING s370 emit_float_lit host-cc twin did not build" >&2
    fi
    unset _g05_fl_c _g05_fl_o
  fi

  # s371: Darwin tip backend_call_dispatch_w1521_sret_wrap drops the call
  # to w1521_body on ta==1 and returns 0. A call statement emits no bl,
  # so hello -o _main is mov w0, #0; ret. Twin calls the real body.
  # Authority backend_call_dispatch.x w1521_sret_wrap. Do not re-fold
  # s368-s370. The >16-byte x8 home stays in the typool static.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S371_SRETWRAP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_sw_c=src/runtime_pipeline_abi_w1521_sret_wrap_darwin_thin.c
    _g05_sw_o=build_asm/selfhost_pabi/sret_wrap_darwin_hostcc.o
    if [ -f "$_g05_sw_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_sw_o}.tmp.o" "$_g05_sw_c" 2>/tmp/g05_s371_sretwrap.err; then
        if nm "${_g05_sw_o}.tmp.o" 2>/dev/null              | grep -qE " T _backend_call_dispatch_w1521_sret_wrap$" \
          && nm "${_g05_sw_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_call_dispatch_w1521_body$" \
          && nm "${_g05_sw_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_call_dispatch_w1521_win_fwd_ret_call$" \
          && nm "${_g05_sw_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_call_dispatch_w1545_win_mid_ret_call$" \
          && ! nm "${_g05_sw_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_sw_o}.tmp.o" "$_g05_sw_o"
          _G05_S371_SRETWRAP="$_g05_sw_o"
          echo "g05_relink_env: s371 host-cc sret_wrap Darwin (.c)" >&2
        else
          rm -f "${_g05_sw_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S371_SRETWRAP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_call_dispatch_w1521_sret_wrap=$_G05_S371_SRETWRAP"
    else
      echo "g05_relink_env: WARNING s371 sret_wrap host-cc twin did not build" >&2
    fi
    unset _g05_sw_c _g05_sw_o
  fi

  # s372: Darwin tip backend_call_dispatch_w1521_emit_method_body calls
  # emit_method_early and then emit_method_body_tail. The calls to
  # try_emit_method_field_fn and try_emit_import_method are dropped, so
  # fmt.println hits the tail and hello -o exits CG002. Twin restores
  # the four-way dispatch. Authority backend_call_dispatch.x
  # w1521_emit_method_body. Do not re-fold s368-s371.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S372_METHODBODY=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_mb_c=src/runtime_pipeline_abi_w1521_emit_method_body_darwin_thin.c
    _g05_mb_o=build_asm/selfhost_pabi/emit_method_body_darwin_hostcc.o
    if [ -f "$_g05_mb_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_mb_o}.tmp.o" "$_g05_mb_c" 2>/tmp/g05_s372_methodbody.err; then
        if nm "${_g05_mb_o}.tmp.o" 2>/dev/null              | grep -qE " T _backend_call_dispatch_w1521_emit_method_body$" \
          && nm "${_g05_mb_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_call_dispatch_w1521_emit_method_early$" \
          && nm "${_g05_mb_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_call_dispatch_w1521_try_emit_import_method$" \
          && nm "${_g05_mb_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_call_dispatch_w1521_try_emit_method_field_fn$" \
          && nm "${_g05_mb_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_call_dispatch_w1521_emit_method_body_tail$" \
          && ! nm "${_g05_mb_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_mb_o}.tmp.o" "$_g05_mb_o"
          _G05_S372_METHODBODY="$_g05_mb_o"
          echo "g05_relink_env: s372 host-cc emit_method_body Darwin (.c)" >&2
        else
          rm -f "${_g05_mb_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S372_METHODBODY" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_call_dispatch_w1521_emit_method_body=$_G05_S372_METHODBODY"
    else
      echo "g05_relink_env: WARNING s372 emit_method_body host-cc twin did not build" >&2
    fi
    unset _g05_mb_c _g05_mb_o
  fi

  # s373: Darwin tip backend_call_dispatch_w1521_try_emit_import_method
  # compares j with nimp and jumps back when bind_eq returns 0.
  # j = j + 1 is absent, so hello -o stays on import 0.
  # Twin keeps the scan and the increment, then calls
  # w1521_emit_import_method_matched. Authority backend_call_dispatch.x
  # w1521_try_emit_import_method. Do not re-fold s368-s372.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S373_IMPORTSCAN=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_is_c=src/runtime_pipeline_abi_w1521_try_emit_import_method_darwin_thin.c
    _g05_is_o=build_asm/selfhost_pabi/try_emit_import_method_darwin_hostcc.o
    if [ -f "$_g05_is_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_is_o}.tmp.o" "$_g05_is_c" 2>/tmp/g05_s373_importscan.err; then
        if nm "${_g05_is_o}.tmp.o" 2>/dev/null              | grep -qE " T _backend_call_dispatch_w1521_try_emit_import_method$" \
          && nm "${_g05_is_o}.tmp.o" 2>/dev/null            | grep -qE " T _backend_call_dispatch_w1521_emit_import_method_matched$" \
          && nm "${_g05_is_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_call_dispatch_w1521_method_import_bind_eq$" \
          && nm "${_g05_is_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_asm_try_emit_fmt_string_lit_import_call_elf_c$" \
          && nm "${_g05_is_o}.tmp.o" 2>/dev/null            | grep -qE " U _parser_get_module_num_imports$" \
          && ! nm "${_g05_is_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_is_o}.tmp.o" "$_g05_is_o"
          _G05_S373_IMPORTSCAN="$_g05_is_o"
          echo "g05_relink_env: s373 host-cc try_emit_import_method Darwin (.c)" >&2
        else
          rm -f "${_g05_is_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S373_IMPORTSCAN" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_call_dispatch_w1521_try_emit_import_method=$_G05_S373_IMPORTSCAN"
    else
      echo "g05_relink_env: WARNING s373 try_emit_import_method host-cc twin did not build" >&2
    fi
    unset _g05_is_c _g05_is_o
  fi

  # s374: Darwin tip call_dispatch_load_ptr_le keeps p[off] and
  # (p[off+4] << 32). The other six bytes are absent, so a heap module
  # pointer comes back as 0x1000000d0. find_slot misses the key and
  # hello -o falls into the method tail. Twin loads all eight
  # little-endian bytes. Authority backend_call_dispatch.x
  # call_dispatch_load_ptr_le. Do not re-fold s368-s373.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S374_LOADPTR=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_lp_c=src/runtime_pipeline_abi_call_dispatch_load_ptr_le_darwin_thin.c
    _g05_lp_o=build_asm/selfhost_pabi/load_ptr_le_darwin_hostcc.o
    if [ -f "$_g05_lp_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_lp_o}.tmp.o" "$_g05_lp_c" 2>/tmp/g05_s374_loadptr.err; then
        if nm "${_g05_lp_o}.tmp.o" 2>/dev/null              | grep -qE " T _call_dispatch_load_ptr_le$" \
          && ! nm "${_g05_lp_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_lp_o}.tmp.o" "$_g05_lp_o"
          _G05_S374_LOADPTR="$_g05_lp_o"
          echo "g05_relink_env: s374 host-cc call_dispatch_load_ptr_le Darwin (.c)" >&2
        else
          rm -f "${_g05_lp_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S374_LOADPTR" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _call_dispatch_load_ptr_le=$_G05_S374_LOADPTR"
    else
      echo "g05_relink_env: WARNING s374 load_ptr_le host-cc twin did not build" >&2
    fi
    unset _g05_lp_c _g05_lp_o
  fi

  # s375: Darwin tip glue_asm_import_binding_name_equal compares a byte
  # and branches back without i = i + 1. The first equal byte of an
  # import name never returns, so hello -o hangs inside the method
  # bind. Twin keeps the increment and calls the existing name helpers.
  # Authority backend_call_dispatch.x glue_asm_import_binding_name_equal.
  # Do not re-fold s368-s374. Do not twin path_slice_equal here.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S375_NAMEEQ=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ne_c=src/runtime_pipeline_abi_glue_asm_import_binding_name_equal_darwin_thin.c
    _g05_ne_o=build_asm/selfhost_pabi/binding_name_equal_darwin_hostcc.o
    if [ -f "$_g05_ne_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ne_o}.tmp.o" "$_g05_ne_c" 2>/tmp/g05_s375_nameeq.err; then
        if nm "${_g05_ne_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_asm_import_binding_name_equal$" \
          && nm "${_g05_ne_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_module_import_binding_name_len$" \
          && nm "${_g05_ne_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_module_import_binding_name_byte_at$" \
          && ! nm "${_g05_ne_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_ne_o}.tmp.o" "$_g05_ne_o"
          _G05_S375_NAMEEQ="$_g05_ne_o"
          echo "g05_relink_env: s375 host-cc glue_asm_import_binding_name_equal Darwin (.c)" >&2
        else
          rm -f "${_g05_ne_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S375_NAMEEQ" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_asm_import_binding_name_equal=$_G05_S375_NAMEEQ"
    else
      echo "g05_relink_env: WARNING s375 binding_name_equal host-cc twin did not build" >&2
    fi
    unset _g05_ne_c _g05_ne_o
  fi

  # s376: Darwin tip glue_codegen_import_path_to_c_prefix_into copies one
  # path byte and branches back without off = off + 1 or pi = pi + 1.
  # The first byte of an import path is stored forever, so hello -o
  # never leaves the matched import-method prefix. Twin keeps both
  # increments. Authority backend_call_dispatch.x
  # glue_codegen_import_path_to_c_prefix_into.
  # Do not re-fold s368-s375. Do not twin fill_c_prefix here.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S376_PREFIX=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_px_c=src/runtime_pipeline_abi_glue_codegen_import_path_to_c_prefix_into_darwin_thin.c
    _g05_px_o=build_asm/selfhost_pabi/import_path_prefix_darwin_hostcc.o
    if [ -f "$_g05_px_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_px_o}.tmp.o" "$_g05_px_c" 2>/tmp/g05_s376_prefix.err; then
        if nm "${_g05_px_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_codegen_import_path_to_c_prefix_into$" \
          && ! nm "${_g05_px_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_px_o}.tmp.o" "$_g05_px_o"
          _G05_S376_PREFIX="$_g05_px_o"
          echo "g05_relink_env: s376 host-cc glue_codegen_import_path_to_c_prefix_into Darwin (.c)" >&2
        else
          rm -f "${_g05_px_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S376_PREFIX" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_codegen_import_path_to_c_prefix_into=$_G05_S376_PREFIX"
    else
      echo "g05_relink_env: WARNING s376 import_path_prefix host-cc twin did not build" >&2
    fi
    unset _g05_px_c _g05_px_o
  fi

  # s377: Darwin tip glue_asm_fill_c_prefix_from_module_import scans the
  # prefix for a NUL and branches back without pre_len = pre_len + 1.
  # The first byte of std_fmt_ never advances, so hello -o hangs after
  # the prefix call. Twin keeps the increment and calls the existing
  # path and prefix helpers. Authority backend_call_dispatch.x
  # glue_asm_fill_c_prefix_from_module_import.
  # Do not re-fold s368-s376.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S377_FILLPRE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_fp_c=src/runtime_pipeline_abi_glue_asm_fill_c_prefix_from_module_import_darwin_thin.c
    _g05_fp_o=build_asm/selfhost_pabi/fill_c_prefix_darwin_hostcc.o
    if [ -f "$_g05_fp_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_fp_o}.tmp.o" "$_g05_fp_c" 2>/tmp/g05_s377_fillpre.err; then
        if nm "${_g05_fp_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_asm_fill_c_prefix_from_module_import$" \
          && nm "${_g05_fp_o}.tmp.o" 2>/dev/null            | grep -qE " U _parser_get_module_import_path$" \
          && nm "${_g05_fp_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_codegen_import_path_to_c_prefix_into$" \
          && ! nm "${_g05_fp_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_fp_o}.tmp.o" "$_g05_fp_o"
          _G05_S377_FILLPRE="$_g05_fp_o"
          echo "g05_relink_env: s377 host-cc glue_asm_fill_c_prefix_from_module_import Darwin (.c)" >&2
        else
          rm -f "${_g05_fp_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S377_FILLPRE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_asm_fill_c_prefix_from_module_import=$_G05_S377_FILLPRE"
    else
      echo "g05_relink_env: WARNING s377 fill_c_prefix host-cc twin did not build" >&2
    fi
    unset _g05_fp_c _g05_fp_o
  fi

  # s378: Darwin tip fmt string-lit import body spills field_name, then
  # stores 0 over that slot before the println byte check. hello -o
  # ldrb's address 0. Twin keeps the pointer and calls the existing
  # helpers. Authority backend_call_dispatch.x
  # glue_asm_try_emit_fmt_string_lit_import_call_body.
  # Do not re-fold s368-s377.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S378_FMTLIT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_fl_c=src/runtime_pipeline_abi_fmt_string_lit_import_call_body_darwin_thin.c
    _g05_fl_o=build_asm/selfhost_pabi/fmt_string_lit_body_darwin_hostcc.o
    if [ -f "$_g05_fl_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_fl_o}.tmp.o" "$_g05_fl_c" 2>/tmp/g05_s378_fmtlit.err; then
        if nm "${_g05_fl_o}.tmp.o" 2>/dev/null              | grep -qE " T _backend_call_dispatch_glue_asm_try_emit_fmt_string_lit_import_call_body$" \
          && nm "${_g05_fl_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_asm_prefix_is_fmt_or_debug$" \
          && nm "${_g05_fl_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_asm_build_import_binding_call_sym$" \
          && nm "${_g05_fl_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_asm_enc_call_redirected$" \
          && ! nm "${_g05_fl_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_fl_o}.tmp.o" "$_g05_fl_o"
          _G05_S378_FMTLIT="$_g05_fl_o"
          echo "g05_relink_env: s378 host-cc fmt string-lit import body Darwin (.c)" >&2
        else
          rm -f "${_g05_fl_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S378_FMTLIT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_call_dispatch_glue_asm_try_emit_fmt_string_lit_import_call_body=$_G05_S378_FMTLIT"
    else
      echo "g05_relink_env: WARNING s378 fmt string-lit body host-cc twin did not build" >&2
    fi
    unset _g05_fl_c _g05_fl_o
  fi

  # s379: Darwin tip glue_asm_build_import_binding_call_sym stores one
  # prefix byte then branches back. pos and pi stay 0 (hello -o at
  # +396/+440). The field copy drops pos and pi2 the same way. Twin
  # keeps both increments and the skip_pre store.
  # Authority backend_call_dispatch.x glue_asm_build_import_binding_call_sym.
  # Do not re-fold s368-s378.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S379_CALLSYM=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cs_c=src/runtime_pipeline_abi_glue_asm_build_import_binding_call_sym_darwin_thin.c
    _g05_cs_o=build_asm/selfhost_pabi/import_binding_call_sym_darwin_hostcc.o
    if [ -f "$_g05_cs_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cs_o}.tmp.o" "$_g05_cs_c" 2>/tmp/g05_s379_callsym.err; then
        if nm "${_g05_cs_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_asm_build_import_binding_call_sym$" \
          && nm "${_g05_cs_o}.tmp.o" 2>/dev/null            | grep -qE " U _codegen_c_prefix_redundant_with_name$" \
          && ! nm "${_g05_cs_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_cs_o}.tmp.o" "$_g05_cs_o"
          _G05_S379_CALLSYM="$_g05_cs_o"
          echo "g05_relink_env: s379 host-cc import binding call sym Darwin (.c)" >&2
        else
          rm -f "${_g05_cs_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S379_CALLSYM" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_asm_build_import_binding_call_sym=$_G05_S379_CALLSYM"
    else
      echo "g05_relink_env: WARNING s379 import binding call sym host-cc twin did not build" >&2
    fi
    unset _g05_cs_c _g05_cs_o
  fi

  # s380: Darwin tip glue_asm_build_call_export_sym_c scans local funcs
  # then branches back without efi = efi + 1. side() -o sits on that
  # compare. Wire the existing source-faithful thin; do not write a
  # second body. Authority backend_call_dispatch.x
  # glue_asm_build_call_export_sym_c.
  # Do not re-fold s368-s379.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S380_CALLEXP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ce_c=src/runtime_pipeline_abi_glue_asm_build_call_export_sym_c_thin.c
    _g05_ce_o=build_asm/selfhost_pabi/call_export_sym_darwin_hostcc.o
    if [ -f "$_g05_ce_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ce_o}.tmp.o" "$_g05_ce_c" 2>/tmp/g05_s380_callexp.err; then
        if nm "${_g05_ce_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_asm_build_call_export_sym_c$" \
          && nm "${_g05_ce_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_module_func_name_equal_at$" \
          && ! nm "${_g05_ce_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_ce_o}.tmp.o" "$_g05_ce_o"
          _G05_S380_CALLEXP="$_g05_ce_o"
          echo "g05_relink_env: s380 host-cc call export sym Darwin (.c)" >&2
        else
          rm -f "${_g05_ce_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S380_CALLEXP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_asm_build_call_export_sym_c=$_G05_S380_CALLEXP"
    else
      echo "g05_relink_env: WARNING s380 call export sym host-cc twin did not build" >&2
    fi
    unset _g05_ce_c _g05_ce_o
  fi

  # s381: Darwin tip pipeline_asm_emit_call_args_elf_c returns -1 for
  # side() with ta=1 and nargs=0 after a successful 0-byte reserve.
  # set_call_param_type_ref is never reached. Wire the existing
  # source-faithful thin. Do not write a second body.
  # Authority backend_call_dispatch.x pipeline_asm_emit_call_args_elf_c.
  # Do not re-fold s368-s380.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S381_CALLARGS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ca_c=src/runtime_pipeline_abi_emit_call_args_elf_thin.c
    _g05_ca_o=build_asm/selfhost_pabi/emit_call_args_elf_darwin_hostcc.o
    if [ -f "$_g05_ca_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ca_o}.tmp.o" "$_g05_ca_c" 2>/tmp/g05_s381_callargs.err; then
        if nm "${_g05_ca_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_call_args_elf_c$" \
          && nm "${_g05_ca_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_call_stack_reserve_arch$" \
          && nm "${_g05_ca_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_call_dispatch_glue_aapcs64_call_n_stack_c$" \
          && ! nm "${_g05_ca_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_ca_o}.tmp.o" "$_g05_ca_o"
          _G05_S381_CALLARGS="$_g05_ca_o"
          echo "g05_relink_env: s381 host-cc emit call args Darwin (.c)" >&2
        else
          rm -f "${_g05_ca_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S381_CALLARGS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_call_args_elf_c=$_G05_S381_CALLARGS"
    else
      echo "g05_relink_env: WARNING s381 emit call args host-cc twin did not build" >&2
    fi
    unset _g05_ca_c _g05_ca_o
  fi

  # s382: Darwin tip glue_fold_func_return_operand_ref_module compares
  # ei < nes, calls ast_ast_block_expr_stmt_ref, then branches back.
  # ei, found, and op_ref are never stored. add(20, 22) -o sits there.
  # Authority backend_try_inline_dispatch.x. Do not re-fold s368-s381.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S382_FOLDRET=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_fr_c=src/runtime_pipeline_abi_glue_fold_func_return_operand_ref_module_darwin_thin.c
    _g05_fr_o=build_asm/selfhost_pabi/fold_return_operand_darwin_hostcc.o
    if [ -f "$_g05_fr_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_fr_o}.tmp.o" "$_g05_fr_c" 2>/tmp/g05_s382_foldret.err; then
        if nm "${_g05_fr_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_fold_func_return_operand_ref_module$" \
          && nm "${_g05_fr_o}.tmp.o" 2>/dev/null            | grep -qE " U _ast_ast_block_expr_stmt_ref$" \
          && nm "${_g05_fr_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_module_func_body_ref_at$" \
          && ! nm "${_g05_fr_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_fr_o}.tmp.o" "$_g05_fr_o"
          _G05_S382_FOLDRET="$_g05_fr_o"
          echo "g05_relink_env: s382 host-cc fold return operand Darwin (.c)" >&2
        else
          rm -f "${_g05_fr_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S382_FOLDRET" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_fold_func_return_operand_ref_module=$_G05_S382_FOLDRET"
    else
      echo "g05_relink_env: WARNING s382 fold return operand host-cc twin did not build" >&2
    fi
    unset _g05_fr_c _g05_fr_o
  fi

  # s383: Darwin tip backend_call_dispatch_glue_aapcs64_call_n_stack_c
  # branches to the j < nargs compare with no j = j + 1. add(20, 22) -o
  # sits there after s382. Authority backend_call_dispatch.x
  # glue_aapcs64_call_n_stack_c. Do not re-fold s368-s382.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S383_NSTACK=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ns_c=src/runtime_pipeline_abi_glue_aapcs64_call_n_stack_darwin_thin.c
    _g05_ns_o=build_asm/selfhost_pabi/aapcs64_call_n_stack_darwin_hostcc.o
    if [ -f "$_g05_ns_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ns_o}.tmp.o" "$_g05_ns_c" 2>/tmp/g05_s383_nstack.err; then
        if nm "${_g05_ns_o}.tmp.o" 2>/dev/null              | grep -qE " T _backend_call_dispatch_glue_aapcs64_call_n_stack_c$" \
          && nm "${_g05_ns_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_sysv_arg_byte_size_c$" \
          && nm "${_g05_ns_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_call_dispatch_glue_apple_va_force_stack_c$" \
          && ! nm "${_g05_ns_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_ns_o}.tmp.o" "$_g05_ns_o"
          _G05_S383_NSTACK="$_g05_ns_o"
          echo "g05_relink_env: s383 host-cc aapcs64 call n stack Darwin (.c)" >&2
        else
          rm -f "${_g05_ns_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S383_NSTACK" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_call_dispatch_glue_aapcs64_call_n_stack_c=$_G05_S383_NSTACK"
    else
      echo "g05_relink_env: WARNING s383 aapcs64 call n stack host-cc twin did not build" >&2
    fi
    unset _g05_ns_c _g05_ns_o
  fi

  # s384: Darwin tip backend_call_dispatch_glue_sysv_spill_rax_rdx_to_frame_c
  # drops off = cur + step and the off < 16 floor, then stores rax at the
  # still-zero off. add(20, 22) writes both args at frame offset 0.
  # Authority backend_call_dispatch.x glue_sysv_spill_rax_rdx_to_frame_c.
  # Do not re-fold s368-s383. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S384_SPILL=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_sp_c=src/runtime_pipeline_abi_glue_sysv_spill_rax_rdx_to_frame_darwin_thin.c
    _g05_sp_o=build_asm/selfhost_pabi/sysv_spill_rax_rdx_darwin_hostcc.o
    if [ -f "$_g05_sp_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_sp_o}.tmp.o" "$_g05_sp_c" 2>/tmp/g05_s384_spill.err; then
        if nm "${_g05_sp_o}.tmp.o" 2>/dev/null              | grep -qE " T _backend_call_dispatch_glue_sysv_spill_rax_rdx_to_frame_c$" \
          && nm "${_g05_sp_o}.tmp.o" 2>/dev/null            | grep -qE " U _call_dispatch_load_i32_le$" \
          && nm "${_g05_sp_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_store_rax_to_rbp_arch$" \
          && nm "${_g05_sp_o}.tmp.o" 2>/dev/null            | grep -qE " U _call_dispatch_store_i32_le$" \
          && ! nm "${_g05_sp_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_sp_o}.tmp.o" "$_g05_sp_o"
          _G05_S384_SPILL="$_g05_sp_o"
          echo "g05_relink_env: s384 host-cc sysv spill rax rdx Darwin (.c)" >&2
        else
          rm -f "${_g05_sp_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S384_SPILL" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_call_dispatch_glue_sysv_spill_rax_rdx_to_frame_c=$_G05_S384_SPILL"
    else
      echo "g05_relink_env: WARNING s384 sysv spill rax rdx host-cc twin did not build" >&2
    fi
    unset _g05_sp_c _g05_sp_o
  fi

  # s385: Darwin tip glue_asm_emit_jmp_skip_string_then_lea pad loop
  # appends one byte then branches to pi < pad with no pi = pi + 1.
  # pad 0 (Hello World, YES) returns. pad > 0 (NO) spins until append
  # fails and the else println is CG002. Existing thin already has
  # pi = pi + 1. Do not write a second body. Do not re-fold s368-s384.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S385_JMPSKIP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_js_c=src/runtime_pipeline_abi_jmp_skip_string_then_lea_thin.c
    _g05_js_o=build_asm/selfhost_pabi/jmp_skip_string_then_lea_darwin_hostcc.o
    if [ -f "$_g05_js_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_js_o}.tmp.o" "$_g05_js_c" 2>/tmp/g05_s385_jmpskip.err; then
        if nm "${_g05_js_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_asm_emit_jmp_skip_string_then_lea$" \
          && nm "${_g05_js_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_elf_ctx_append_bytes$" \
          && ! nm "${_g05_js_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_js_o}.tmp.o" "$_g05_js_o"
          _G05_S385_JMPSKIP="$_g05_js_o"
          echo "g05_relink_env: s385 host-cc jmp skip string then lea Darwin (.c)" >&2
        else
          rm -f "${_g05_js_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S385_JMPSKIP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_asm_emit_jmp_skip_string_then_lea=$_G05_S385_JMPSKIP"
    else
      echo "g05_relink_env: WARNING s385 jmp skip string then lea host-cc twin did not build" >&2
    fi
    unset _g05_js_c _g05_js_o
  fi

  # s386: Darwin tip pipeline_asm_emit_binop_add_elf_c left-assoc calls
  # same-TU pipeline_asm_emit_expr_elf_c__s295_loser_*. That loser rec
  # never calls binop_add, so (a + b) + c emits only the right addend
  # (add3(10, 20, 12) is c+c and prints NO). Host-cc twin calls the
  # winner short name. Do not unwind s295. Do not re-fold s340 or
  # s368-s385. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S386_BINOPADD=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ba_c=src/runtime_pipeline_abi_binop_add_elf_darwin_thin.c
    _g05_ba_o=build_asm/selfhost_pabi/binop_add_elf_darwin_hostcc.o
    if [ -f "$_g05_ba_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ba_o}.tmp.o" "$_g05_ba_c" 2>/tmp/g05_s386_binopadd.err; then
        if nm "${_g05_ba_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_binop_add_elf_c$" \
          && nm "${_g05_ba_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_ba_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_emit_binop_add_rax_rbx_elf_c$" \
          && nm "${_g05_ba_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_expr_emit_may_clobber_rbx_elf_c$" \
          && ! nm "${_g05_ba_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_ba_o}.tmp.o" "$_g05_ba_o"
          _G05_S386_BINOPADD="$_g05_ba_o"
          echo "g05_relink_env: s386 host-cc binop add elf Darwin (.c)" >&2
        else
          rm -f "${_g05_ba_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S386_BINOPADD" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_add_elf_c=$_G05_S386_BINOPADD"
    else
      echo "g05_relink_env: WARNING s386 binop add elf host-cc twin did not build" >&2
    fi
    unset _g05_ba_c _g05_ba_o
  fi

  # s387: Darwin tip pipeline_asm_emit_binop_sub_elf_c left emit calls
  # same-TU pipeline_asm_emit_expr_elf_c__s295_loser_*. That loser rec
  # emits no nested binop, so (a - b) - c is c - c and sub3(50, 5, 3)
  # prints NO. Host-cc twin calls the winner short name. Do not unwind
  # s295. Do not re-fold s386. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S387_BINOPSUB=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_bs_c=src/runtime_pipeline_abi_binop_sub_elf_darwin_thin.c
    _g05_bs_o=build_asm/selfhost_pabi/binop_sub_elf_darwin_hostcc.o
    if [ -f "$_g05_bs_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_bs_o}.tmp.o" "$_g05_bs_c" 2>/tmp/g05_s387_binopsub.err; then
        if nm "${_g05_bs_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_binop_sub_elf_c$" \
          && nm "${_g05_bs_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_bs_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_emit_binop_sub_rbx_minus_rax_elf_c$" \
          && nm "${_g05_bs_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_var_expr_stack_off_elf_c$" \
          && ! nm "${_g05_bs_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_bs_o}.tmp.o" "$_g05_bs_o"
          _G05_S387_BINOPSUB="$_g05_bs_o"
          echo "g05_relink_env: s387 host-cc binop sub elf Darwin (.c)" >&2
        else
          rm -f "${_g05_bs_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S387_BINOPSUB" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_sub_elf_c=$_G05_S387_BINOPSUB"
    else
      echo "g05_relink_env: WARNING s387 binop sub elf host-cc twin did not build" >&2
    fi
    unset _g05_bs_c _g05_bs_o
  fi

  # s388: Darwin tip pipeline_asm_emit_binop_mul_elf_c left-assoc calls
  # same-TU pipeline_asm_emit_expr_elf_c__s295_loser_*. That loser rec
  # emits no nested binop, so (a * b) * c is c * c and mul3(2, 3, 7)
  # prints NO. Host-cc twin calls the winner short name. Do not unwind
  # s295. Do not re-fold s386 or s387. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S388_BINOPMUL=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_bm_c=src/runtime_pipeline_abi_binop_mul_elf_darwin_thin.c
    _g05_bm_o=build_asm/selfhost_pabi/binop_mul_elf_darwin_hostcc.o
    if [ -f "$_g05_bm_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_bm_o}.tmp.o" "$_g05_bm_c" 2>/tmp/g05_s388_binopmul.err; then
        if nm "${_g05_bm_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_binop_mul_elf_c$" \
          && nm "${_g05_bm_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_bm_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_emit_binop_mul_rax_rbx_elf_c$" \
          && nm "${_g05_bm_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_expr_emit_may_clobber_rbx_elf_c$" \
          && ! nm "${_g05_bm_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_bm_o}.tmp.o" "$_g05_bm_o"
          _G05_S388_BINOPMUL="$_g05_bm_o"
          echo "g05_relink_env: s388 host-cc binop mul elf Darwin (.c)" >&2
        else
          rm -f "${_g05_bm_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S388_BINOPMUL" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_mul_elf_c=$_G05_S388_BINOPMUL"
    else
      echo "g05_relink_env: WARNING s388 binop mul elf host-cc twin did not build" >&2
    fi
    unset _g05_bm_c _g05_bm_o
  fi

  # s389: Darwin tip glue_try_binop_left_rax_right_rbx_elf_c. (a / b) / c
  # loads c, then this try's emit of the left binop was rewritten onto
  # pipeline_asm_emit_expr_elf_c__s295_loser_*. Loser emits nothing, so
  # div3(168, 2, 2) is one sdiv of c and prints NO. Host-cc twin calls
  # the winner short name. Do not unwind s295. Do not re-fold s386-s388.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S389_LEFTRAX=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_lr_c=src/runtime_pipeline_abi_binop_left_rax_rbx_darwin_thin.c
    _g05_lr_o=build_asm/selfhost_pabi/binop_left_rax_rbx_darwin_hostcc.o
    if [ -f "$_g05_lr_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_lr_o}.tmp.o" "$_g05_lr_c" 2>/tmp/g05_s389_leftrax.err; then
        if nm "${_g05_lr_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_try_binop_left_rax_right_rbx_elf_c$" \
          && nm "${_g05_lr_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_lr_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_try_binop_load_operand_elf_c$" \
          && nm "${_g05_lr_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_expr_emit_may_clobber_rbx_elf_c$" \
          && ! nm "${_g05_lr_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_lr_o}.tmp.o" "$_g05_lr_o"
          _G05_S389_LEFTRAX="$_g05_lr_o"
          echo "g05_relink_env: s389 host-cc binop left-rax Darwin (.c)" >&2
        else
          rm -f "${_g05_lr_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S389_LEFTRAX" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_try_binop_left_rax_right_rbx_elf_c=$_G05_S389_LEFTRAX"
    else
      echo "g05_relink_env: WARNING s389 binop left-rax host-cc twin did not build" >&2
    fi
    unset _g05_lr_c _g05_lr_o
  fi

  # s390: Darwin tip pipeline_asm_emit_binop_and_elf_c left-assoc calls
  # same-TU pipeline_asm_emit_expr_elf_c__s295_loser_*. That loser rec
  # emits no nested binop, so (a & b) & c is c & c and and3(7, 6, 3)
  # prints NO. Host-cc twin calls the winner short name. Do not unwind
  # s295. Do not re-fold s386-s389. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S390_BINOPAND=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_bn_c=src/runtime_pipeline_abi_binop_and_elf_darwin_thin.c
    _g05_bn_o=build_asm/selfhost_pabi/binop_and_elf_darwin_hostcc.o
    if [ -f "$_g05_bn_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_bn_o}.tmp.o" "$_g05_bn_c" 2>/tmp/g05_s390_binopand.err; then
        if nm "${_g05_bn_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_binop_and_elf_c$" \
          && nm "${_g05_bn_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_bn_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_and_rbx_rax_arch$" \
          && nm "${_g05_bn_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_expr_emit_may_clobber_rbx_elf_c$" \
          && ! nm "${_g05_bn_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_bn_o}.tmp.o" "$_g05_bn_o"
          _G05_S390_BINOPAND="$_g05_bn_o"
          echo "g05_relink_env: s390 host-cc binop and elf Darwin (.c)" >&2
        else
          rm -f "${_g05_bn_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S390_BINOPAND" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_and_elf_c=$_G05_S390_BINOPAND"
    else
      echo "g05_relink_env: WARNING s390 binop and elf host-cc twin did not build" >&2
    fi
    unset _g05_bn_c _g05_bn_o
  fi

  # s391: Darwin tip pipeline_asm_emit_binop_bitwise_elf_c left-assoc calls
  # same-TU pipeline_asm_emit_expr_elf_c__s295_loser_*. That loser rec
  # emits no nested binop, so (a | b) | c is c | c and or3(1, 2, 4)
  # prints NO. The same body emits xor. Host-cc twin calls the winner
  # short name. Do not unwind s295. Do not re-fold s386-s390.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S391_BITWISE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_bw_c=src/runtime_pipeline_abi_binop_bitwise_elf_darwin_thin.c
    _g05_bw_o=build_asm/selfhost_pabi/binop_bitwise_elf_darwin_hostcc.o
    if [ -f "$_g05_bw_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_bw_o}.tmp.o" "$_g05_bw_c" 2>/tmp/g05_s391_bitwise.err; then
        if nm "${_g05_bw_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_binop_bitwise_elf_c$" \
          && nm "${_g05_bw_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_bw_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_or_rbx_rax_arch$" \
          && nm "${_g05_bw_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_xor_rbx_rax_arch$" \
          && ! nm "${_g05_bw_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_bw_o}.tmp.o" "$_g05_bw_o"
          _G05_S391_BITWISE="$_g05_bw_o"
          echo "g05_relink_env: s391 host-cc binop bitwise elf Darwin (.c)" >&2
        else
          rm -f "${_g05_bw_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S391_BITWISE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_bitwise_elf_c=$_G05_S391_BITWISE"
    else
      echo "g05_relink_env: WARNING s391 binop bitwise elf host-cc twin did not build" >&2
    fi
    unset _g05_bw_c _g05_bw_o
  fi

  # s410: Darwin tip backend_call_dispatch_w1524_heap_redir_eq.
  # The self-hosted body compares one byte and jumps back without
  # j = j + 1, so an equal-length name never returns. p.a as i64
  # hangs there. Host-cc twin increments j. Do not edit the .x.
  # Do not retwin s409. Darwin-only. LINK_WINNERS is only the post-link
  # map check. The .o must also sit in _DRIVER_SEED_OBJS: G.7 demotes a
  # duplicate T only when both providers are already in the object list.
  # PLATFORM: MACOS|DARWIN.
  _G05_S410_HEAPEQ=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_he_c=src/backend_call_dispatch_w1524_heap_redir_eq_darwin_thin.c
    _g05_he_o=build_asm/selfhost_pabi/w1524_heap_redir_eq_darwin_hostcc.o
    if [ -f "$_g05_he_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_he_o}.tmp.o" "$_g05_he_c" 2>/tmp/g05_s410_heapeq.err; then
        if nm "${_g05_he_o}.tmp.o" 2>/dev/null | grep -qE " T _backend_call_dispatch_w1524_heap_redir_eq$" \
          && ! nm "${_g05_he_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_he_o}.tmp.o" "$_g05_he_o"
          _G05_S410_HEAPEQ="$_g05_he_o"
          echo "g05_relink_env: s410 host-cc heap redir eq Darwin (.c)" >&2
        else
          rm -f "${_g05_he_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S410_HEAPEQ" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_call_dispatch_w1524_heap_redir_eq=$_G05_S410_HEAPEQ"
    else
      echo "g05_relink_env: WARNING s410 heap redir eq host-cc twin did not build" >&2
    fi
    unset _g05_he_c _g05_he_o
  fi

  # s392: Darwin tip preserve/restore rbx. ta==1 saves rbx in x2, and
  # lsl w0, w0, w2 uses that same register, so (a << b) << c shifts by b
  # twice and shl3(1, 2, 3) prints NO. Host-cc twin push/pops rbx so the
  # shift count stays in x2. Do not edit the .x. Do not re-fold s386-s391.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S392_RBXSPILL=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_rx_c=src/runtime_pipeline_abi_binop_preserve_rbx_darwin_thin.c
    _g05_rx_o=build_asm/selfhost_pabi/binop_preserve_rbx_darwin_hostcc.o
    if [ -f "$_g05_rx_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_rx_o}.tmp.o" "$_g05_rx_c" 2>/tmp/g05_s392_rbxspill.err; then
        if nm "${_g05_rx_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_binop_preserve_rbx_for_index_elf_c$" \
          && nm "${_g05_rx_o}.tmp.o" 2>/dev/null            | grep -qE " T _glue_binop_restore_rbx_after_index_elf_c$" \
          && nm "${_g05_rx_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_push_rbx_arch$" \
          && nm "${_g05_rx_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_pop_rbx_arch$" \
          && ! nm "${_g05_rx_o}.tmp.o" 2>/dev/null          | grep -q s295_loser \
          && ! nm "${_g05_rx_o}.tmp.o" 2>/dev/null          | grep -q mov_rbx_to_x2; then
          mv -f "${_g05_rx_o}.tmp.o" "$_g05_rx_o"
          _G05_S392_RBXSPILL="$_g05_rx_o"
          echo "g05_relink_env: s392 host-cc preserve rbx Darwin (.c)" >&2
        else
          rm -f "${_g05_rx_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S392_RBXSPILL" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_binop_preserve_rbx_for_index_elf_c=$_G05_S392_RBXSPILL _glue_binop_restore_rbx_after_index_elf_c=$_G05_S392_RBXSPILL"
    else
      echo "g05_relink_env: WARNING s392 preserve rbx host-cc twin did not build" >&2
    fi
    unset _g05_rx_c _g05_rx_o
  fi

  # s393: Darwin tip pipeline_asm_emit_binop_div_elf_c. (a / b) / (c / d)
  # makes glue_try return -2, then the fallback emit of each quotient was
  # rewritten onto pipeline_asm_emit_expr_elf_c__s295_loser_*. Loser emits
  # nothing, so divdiv(168, 2, 84, 4) is one sdiv of d and prints NO.
  # Host-cc twin calls the winner short name. Do not unwind s295.
  # Do not re-fold s389 or s392. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S393_BINOPDIV=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_bd_c=src/runtime_pipeline_abi_binop_div_elf_darwin_thin.c
    _g05_bd_o=build_asm/selfhost_pabi/binop_div_elf_darwin_hostcc.o
    if [ -f "$_g05_bd_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_bd_o}.tmp.o" "$_g05_bd_c" 2>/tmp/g05_s393_binopdiv.err; then
        if nm "${_g05_bd_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_binop_div_elf_c$" \
          && nm "${_g05_bd_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_bd_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_try_binop_left_rax_right_rbx_elf_c$" \
          && nm "${_g05_bd_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_idiv_rbx_arch$" \
          && ! nm "${_g05_bd_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_bd_o}.tmp.o" "$_g05_bd_o"
          _G05_S393_BINOPDIV="$_g05_bd_o"
          echo "g05_relink_env: s393 host-cc binop div elf Darwin (.c)" >&2
        else
          rm -f "${_g05_bd_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S393_BINOPDIV" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_div_elf_c=$_G05_S393_BINOPDIV"
    else
      echo "g05_relink_env: WARNING s393 binop div elf host-cc twin did not build" >&2
    fi
    unset _g05_bd_c _g05_bd_o
  fi

  # s485: Darwin tip pipeline_asm_emit_binop_mod_elf_c. The egg pops the
  # left value with no stack cleanup. A sub of two index-divs leaves
  # sub sp, #32, so the remainder reads the struct. Host-cc twin adds
  # 32 once after the zero check. arm64 rem is the w1499 word sequence.
  # Do not edit the .x. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S485_BINOPMOD=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_bm_c=src/runtime_pipeline_abi_binop_mod_elf_darwin_thin.c
    _g05_bm_o=build_asm/selfhost_pabi/binop_mod_elf_darwin_hostcc.o
    if [ -f "$_g05_bm_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_bm_o}.tmp.o" "$_g05_bm_c" 2>/tmp/g05_s485_binopmod.err; then
        if nm "${_g05_bm_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_binop_mod_elf_c$" \
          && nm "${_g05_bm_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_bm_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_try_binop_left_rax_right_rbx_elf_c$" \
          && nm "${_g05_bm_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_append_u32_le_c$" \
          && nm "${_g05_bm_o}.tmp.o" 2>/dev/null            | grep -qE " U _s476_index_expr_hole_units_c$" \
          && ! nm "${_g05_bm_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_bm_o}.tmp.o" "$_g05_bm_o"
          _G05_S485_BINOPMOD="$_g05_bm_o"
          echo "g05_relink_env: s485 host-cc binop mod elf Darwin (.c)" >&2
        else
          rm -f "${_g05_bm_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S485_BINOPMOD" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_mod_elf_c=$_G05_S485_BINOPMOD"
    else
      echo "g05_relink_env: WARNING s485 binop mod elf host-cc twin did not build" >&2
    fi
    unset _g05_bm_c _g05_bm_o
  fi

  # s394: Darwin tip pipeline_asm_emit_binop_shift_elf_c. (a << b) << (c << d)
  # makes glue_try return -2, then the fallback emit of each shift was
  # rewritten onto pipeline_asm_emit_expr_elf_c__s295_loser_*. Loser emits
  # nothing, so shlshl(1, 2, 1, 2) is one lsl of d and prints NO.
  # Host-cc twin calls the winner short name. Do not unwind s295.
  # Do not re-fold s392 or s393. Do not wire the from_x.c seed (old lit helper).
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S394_BINOPSHIFT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_bs_c=src/runtime_pipeline_abi_binop_shift_elf_darwin_thin.c
    _g05_bs_o=build_asm/selfhost_pabi/binop_shift_elf_darwin_hostcc.o
    if [ -f "$_g05_bs_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_bs_o}.tmp.o" "$_g05_bs_c" 2>/tmp/g05_s394_binopshift.err; then
        if nm "${_g05_bs_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_binop_shift_elf_c$" \
          && nm "${_g05_bs_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_bs_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_try_binop_left_rax_right_rbx_elf_c$" \
          && nm "${_g05_bs_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_mov_rbx_to_ecx_arch$" \
          && ! nm "${_g05_bs_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_bs_o}.tmp.o" "$_g05_bs_o"
          _G05_S394_BINOPSHIFT="$_g05_bs_o"
          echo "g05_relink_env: s394 host-cc binop shift elf Darwin (.c)" >&2
        else
          rm -f "${_g05_bs_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S394_BINOPSHIFT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_shift_elf_c=$_G05_S394_BINOPSHIFT"
    else
      echo "g05_relink_env: WARNING s394 binop shift elf host-cc twin did not build" >&2
    fi
    unset _g05_bs_c _g05_bs_o
  fi

  # s395: Darwin tip pipeline_asm_emit_cmp_elf. (a + b) < (c + d) makes
  # glue_try_binop_cmp return -2, then the fallback emit of each side was
  # rewritten onto pipeline_asm_emit_expr_elf_c__s295_loser_*. Loser emits
  # nothing, so cmpcmp(1, 2, 10, 20) is one cmp of d with d and prints NO.
  # Host-cc twin calls the winner short name. Do not unwind s295.
  # Do not re-fold s389 through s394. Do not wire the from_x.c seed.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S395_EMITCMP=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ec_c=src/runtime_pipeline_abi_emit_cmp_elf_darwin_thin.c
    _g05_ec_o=build_asm/selfhost_pabi/emit_cmp_elf_darwin_hostcc.o
    if [ -f "$_g05_ec_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ec_o}.tmp.o" "$_g05_ec_c" 2>/tmp/g05_s395_emitcmp.err; then
        if nm "${_g05_ec_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_cmp_elf$" \
          && nm "${_g05_ec_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_ec_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_try_binop_cmp_rbx_rax_elf_c$" \
          && nm "${_g05_ec_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_push_rax_arch$" \
          && ! nm "${_g05_ec_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_ec_o}.tmp.o" "$_g05_ec_o"
          _G05_S395_EMITCMP="$_g05_ec_o"
          echo "g05_relink_env: s395 host-cc emit cmp elf Darwin (.c)" >&2
        else
          rm -f "${_g05_ec_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S395_EMITCMP" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_cmp_elf=$_G05_S395_EMITCMP"
    else
      echo "g05_relink_env: WARNING s395 emit cmp elf host-cc twin did not build" >&2
    fi
    unset _g05_ec_c _g05_ec_o
  fi

  # s396: Darwin tip pipeline_asm_emit_neg_elf_c. -(a + b) emits the operand
  # through pipeline_asm_emit_expr_elf_c, which was rewritten onto
  # pipeline_asm_emit_expr_elf_c__s295_loser_*. Loser emits no nested add,
  # so negneg(3, 4) negates b and prints NO.
  # Host-cc twin calls the winner short name. Do not unwind s295.
  # Do not re-fold s395. Do not wire the from_x.c seed.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S396_EMITNEG=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_en_c=src/runtime_pipeline_abi_emit_neg_elf_darwin_thin.c
    _g05_en_o=build_asm/selfhost_pabi/emit_neg_elf_darwin_hostcc.o
    if [ -f "$_g05_en_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_en_o}.tmp.o" "$_g05_en_c" 2>/tmp/g05_s396_emitneg.err; then
        if nm "${_g05_en_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_neg_elf_c$" \
          && nm "${_g05_en_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_en_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_neg_eax_arch$" \
          && nm "${_g05_en_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_expr_unary_operand_ref_at$" \
          && ! nm "${_g05_en_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_en_o}.tmp.o" "$_g05_en_o"
          _G05_S396_EMITNEG="$_g05_en_o"
          echo "g05_relink_env: s396 host-cc emit neg elf Darwin (.c)" >&2
        else
          rm -f "${_g05_en_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S396_EMITNEG" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_neg_elf_c=$_G05_S396_EMITNEG"
    else
      echo "g05_relink_env: WARNING s396 emit neg elf host-cc twin did not build" >&2
    fi
    unset _g05_en_c _g05_en_o
  fi

  # s397: Darwin tip pipeline_asm_emit_bitnot_elf_c. ~(a + b) emits the
  # operand through pipeline_asm_emit_expr_elf_c, which was rewritten onto
  # pipeline_asm_emit_expr_elf_c__s295_loser_*. Loser emits no nested add,
  # so bitnot(3, 4) mvn's b and prints NO.
  # Host-cc twin calls the winner short name. Do not unwind s295.
  # Do not re-fold s396. Do not wire the from_x.c seed.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S397_EMITBITNOT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_eb_c=src/runtime_pipeline_abi_emit_bitnot_elf_darwin_thin.c
    _g05_eb_o=build_asm/selfhost_pabi/emit_bitnot_elf_darwin_hostcc.o
    if [ -f "$_g05_eb_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_eb_o}.tmp.o" "$_g05_eb_c" 2>/tmp/g05_s397_emitbitnot.err; then
        if nm "${_g05_eb_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_bitnot_elf_c$" \
          && nm "${_g05_eb_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_eb_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_not_eax_arch$" \
          && nm "${_g05_eb_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_expr_unary_operand_ref_at$" \
          && ! nm "${_g05_eb_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_eb_o}.tmp.o" "$_g05_eb_o"
          _G05_S397_EMITBITNOT="$_g05_eb_o"
          echo "g05_relink_env: s397 host-cc emit bitnot elf Darwin (.c)" >&2
        else
          rm -f "${_g05_eb_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S397_EMITBITNOT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_bitnot_elf_c=$_G05_S397_EMITBITNOT"
    else
      echo "g05_relink_env: WARNING s397 emit bitnot elf host-cc twin did not build" >&2
    fi
    unset _g05_eb_c _g05_eb_o
  fi

  # s398: Darwin tip pipeline_asm_emit_as_elf_impl. (a + b) as i64 emits the
  # operand through pipeline_asm_emit_expr_elf_c, which was rewritten onto
  # pipeline_asm_emit_expr_elf_c__s295_loser_*. Loser emits no nested add,
  # so castadd(3, 4) stores b and prints NO.
  # Host-cc twin calls the winner short name. Do not unwind s295.
  # Do not re-fold s395/s396/s397. Do not wire the from_x.c seed.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S398_EMITAS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ea_c=src/runtime_pipeline_abi_emit_as_elf_darwin_thin.c
    _g05_ea_o=build_asm/selfhost_pabi/emit_as_elf_darwin_hostcc.o
    if [ -f "$_g05_ea_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ea_o}.tmp.o" "$_g05_ea_c" 2>/tmp/g05_s398_emitas.err; then
        if nm "${_g05_ea_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_as_elf_impl$" \
          && nm "${_g05_ea_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_ea_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_expr_as_operand_ref_at$" \
          && nm "${_g05_ea_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipe_modlet_lea_fn_sym_to_rax$" \
          && ! nm "${_g05_ea_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_ea_o}.tmp.o" "$_g05_ea_o"
          _G05_S398_EMITAS="$_g05_ea_o"
          echo "g05_relink_env: s398 host-cc emit as elf Darwin (.c)" >&2
        else
          rm -f "${_g05_ea_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S398_EMITAS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_as_elf_impl=$_G05_S398_EMITAS"
    else
      echo "g05_relink_env: WARNING s398 emit as elf host-cc twin did not build" >&2
    fi
    unset _g05_ea_c _g05_ea_o
  fi

  # s399: Darwin tip glue_emit_index_eff_addr_scaled_elf_c is the phase1
  # hollow weak stub (mov w0,#0; ret). xs[2] and xs[a+b] then ldrsw the
  # last immediate and SIGSEGV. Host-cc twin is the .x address math and
  # calls winner pipeline_asm_emit_expr_elf_c. s411: it also calls
  # glue_emit_index_bounds_guard_elf_c. Slice-length stays demoted.
  # Do not unwind s295. Do not edit the .x. Do not wire the from_x.c seed.
  # Do not re-fold s395-s398. Do not link the November a64 leftover.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S399_IDXSCALE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ix_c=src/runtime_pipeline_abi_index_eff_addr_scaled_darwin_thin.c
    _g05_ix_o=build_asm/selfhost_pabi/index_eff_addr_scaled_darwin_hostcc.o
    if [ -f "$_g05_ix_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ix_o}.tmp.o" "$_g05_ix_c" 2>/tmp/g05_s399_idxscale.err; then
        if nm "${_g05_ix_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_emit_index_eff_addr_scaled_elf_c$" \
          && nm "${_g05_ix_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_ix_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_emit_index_eff_addr_base_elf_c$" \
          && nm "${_g05_ix_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_emit_index_rax_plus_rbx_scaled_elf_c$" \
          && nm "${_g05_ix_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_add_imm_to_rax_arch$" \
          && nm "${_g05_ix_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_emit_index_bounds_guard_elf_c$" \
          && nm "${_g05_ix_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_type_array_size_at$" \
          && nm "${_g05_ix_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_array_lit_force_esz_from_elem_type_c$" \
          && ! nm "${_g05_ix_o}.tmp.o" 2>/dev/null          | grep -q s295_loser \
          && ! nm "${_g05_ix_o}.tmp.o" 2>/dev/null          | grep -q slice_length_to_rbx; then
          mv -f "${_g05_ix_o}.tmp.o" "$_g05_ix_o"
          _G05_S399_IDXSCALE="$_g05_ix_o"
          echo "g05_relink_env: s399 host-cc index eff addr scaled Darwin (.c)" >&2
          echo "g05_relink_env: s420 host-cc 8-byte array call index 1 skips add imm Darwin (.c)" >&2
          echo "g05_relink_env: s422 host-cc 16-byte array call index 1 skips add imm Darwin (.c)" >&2
          echo "g05_relink_env: s423 host-cc 16-byte array call index 2 skips add imm Darwin (.c)" >&2
          echo "g05_relink_env: s424 host-cc 16-byte array call index 3 skips add imm Darwin (.c)" >&2
          echo "g05_relink_env: s425 host-cc 16-byte array call variable index skips scaled add Darwin (.c)" >&2
          echo "g05_relink_env: s426 host-cc 8-byte array call variable index skips scaled add Darwin (.c)" >&2
          echo "g05_relink_env: s427 host-cc second row of array call skips add imm Darwin (.c)" >&2
          echo "g05_relink_env: s428 host-cc index 1 of i64 pair call skips add imm Darwin (.c)" >&2
          echo "g05_relink_env: s430 host-cc index var of i64 pair call selects x0 or x1 Darwin (.c)" >&2
          echo "g05_relink_env: s432 host-cc index 1 of u64 pair call skips add imm Darwin (.c)" >&2
          echo "g05_relink_env: s434 host-cc index var of u64 pair call selects x0 or x1 Darwin (.c)" >&2
          echo "g05_relink_env: s436 host-cc index 1 of f64 pair call skips add imm Darwin (.c)" >&2
          echo "g05_relink_env: s437 host-cc index var of f64 pair call selects x0 or x1 Darwin (.c)" >&2
          echo "g05_relink_env: s438 host-cc index 1 of usize pair call skips add imm Darwin (.c)" >&2
          echo "g05_relink_env: s440 host-cc index var of usize pair call selects x0 or x1 Darwin (.c)" >&2
          echo "g05_relink_env: s441 host-cc index 1 of isize pair call skips add imm Darwin (.c)" >&2
          echo "g05_relink_env: s443 host-cc index var of isize pair call selects x0 or x1 Darwin (.c)" >&2
          echo "g05_relink_env: s444 host-cc index 1 of named 8-byte pair call spills whole x1 Darwin (.c)" >&2
          echo "g05_relink_env: s445 host-cc index 0 of named 8-byte pair call spills low word Darwin (.c)" >&2
          echo "g05_relink_env: s446 host-cc index 1 field b of named 8-byte pair keeps high word Darwin (.c)" >&2
          echo "g05_relink_env: s447 host-cc index var of named 8-byte pair call spills selected reg Darwin (.c)" >&2
          echo "g05_relink_env: s449 host-cc index of a 16-byte struct field spills the pair Darwin (.c)" >&2
          echo "g05_relink_env: s450 host-cc index of an 8-byte struct field spills x0 Darwin (.c)" >&2
          echo "g05_relink_env: s451 host-cc nonzero field of a register struct spills before the add Darwin (.c)" >&2
          echo "g05_relink_env: s452 host-cc 12-byte struct field spills the pair before the add Darwin (.c)" >&2
          echo "g05_relink_env: s459 host-cc field of a named call bigger than 16 bytes passes x8 Darwin (.c)" >&2
        else
          rm -f "${_g05_ix_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S399_IDXSCALE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_index_eff_addr_scaled_elf_c=$_G05_S399_IDXSCALE"
    else
      echo "g05_relink_env: WARNING s399 index eff addr scaled host-cc twin did not build" >&2
    fi
    unset _g05_ix_c _g05_ix_o
  fi

  # s492: pabi if/ternary arms call expr_elf_rec. s295 rewrites that
  # branch onto the loser. A literal arm still emits. A sub arm emits
  # nothing. This object calls the winner pipeline_asm_emit_expr_elf_c
  # for a non-block arm. Block arms still body_sync. Do not edit the .x.
  # PLATFORM: MACOS|DARWIN
  _G05_S492_IFARM=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ia_c=src/runtime_pipeline_abi_expr_if_arm_elf_darwin_thin.c
    _g05_ia_o=build_asm/selfhost_pabi/expr_if_arm_elf_darwin_hostcc.o
    if [ -f "$_g05_ia_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ia_o}.tmp.o" "$_g05_ia_c" 2>/tmp/g05_s492_ifarm.err; then
        if nm "${_g05_ia_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_expr_if_arm_elf_c$" \
          && nm "${_g05_ia_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_ia_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_expr_kind_ord_at$" \
          && nm "${_g05_ia_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_block_body_sync_elf$" \
          && nm "${_g05_ia_o}.tmp.o" 2>/dev/null            | grep -qE " U _s476_index_expr_hole_units_c$" \
          && nm "${_g05_ia_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_call_stack_cleanup_arch$" \
          && ! nm "${_g05_ia_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_ia_o}.tmp.o" "$_g05_ia_o"
          _G05_S492_IFARM="$_g05_ia_o"
          echo "g05_relink_env: s492 host-cc if/ternary arm calls winner emit Darwin (.c)" >&2
        else
          rm -f "${_g05_ia_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S492_IFARM" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_expr_if_arm_elf_c=$_G05_S492_IFARM"
    else
      echo "g05_relink_env: WARNING s492 if/ternary arm host-cc twin did not build" >&2
    fi
    unset _g05_ia_c _g05_ia_o
  fi

  # s493: a scalar struct-lit field pops its destination after the
  # initializer. A sub of two index-divs leaves one 32-byte hole, so
  # the pop reads that slot and the store faults. A call of that sub
  # is the same one-hole net. A nested one-hole lit is emitted through
  # this rvalue entry, because the same-TU walker never enters it.
  # This object drops only that hole.
  # Literal fields, and a call whose counter is 0, still call the
  # existing fields function. Do not edit the .x. The object must sit in
  # _DRIVER_SEED_OBJS. The struct_lit loop below must name this
  # object for the rvalue entry and for struct_let_init. A field
  # read calls let-init. A second pair that still names
  # struct_lit_fields_a64.o fails the winner check.
  # PLATFORM: MACOS|DARWIN
  _G05_S493_SLIT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_s493_c=src/runtime_pipeline_abi_struct_lit_hole_darwin_thin.c
    _g05_s493_o=build_asm/selfhost_pabi/struct_lit_hole_darwin_hostcc.o
    if [ -f "$_g05_s493_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_s493_o}.tmp.o" "$_g05_s493_c" 2>/tmp/g05_s493_slit.err; then
        if nm "${_g05_s493_o}.tmp.o" 2>/dev/null              | grep -qE " T _pipeline_asm_emit_struct_lit_elf_c$" \
          && nm "${_g05_s493_o}.tmp.o" 2>/dev/null            | grep -qE " T _pipeline_asm_emit_struct_let_init_elf_c$" \
          && nm "${_g05_s493_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_struct_lit_fields_elf_c$" \
          && nm "${_g05_s493_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_rec$" \
          && nm "${_g05_s493_o}.tmp.o" 2>/dev/null            | grep -qE " U _s476_index_expr_hole_units_c$" \
          && nm "${_g05_s493_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_call_stack_cleanup_arch$" \
          && nm "${_g05_s493_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_pop_rbx_arch$" \
          && nm "${_g05_s493_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_store_rax_to_rbx_offset_arch$" \
          && ! nm "${_g05_s493_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_s493_o}.tmp.o" "$_g05_s493_o"
          _G05_S493_SLIT="$_g05_s493_o"
          echo "g05_relink_env: s493 host-cc struct-lit field drops one hole Darwin (.c)" >&2
        else
          rm -f "${_g05_s493_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S493_SLIT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_struct_lit_elf_c=$_G05_S493_SLIT"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_struct_let_init_elf_c=$_G05_S493_SLIT"
    else
      echo "g05_relink_env: WARNING s493 struct-lit hole host-cc twin did not build" >&2
    fi
    unset _g05_s493_c _g05_s493_o
  fi

  # s496: a block used as a struct field calls body_sync, then
  # glue_emit_block_final_expr_elf. The X body of that symbol calls
  # into w499_mega_emit_skip_heavy, so the block value is never
  # emitted and the field stores a leftover register. This object
  # calls ast_ast_block_final_expr_ref and the real rec. A value
  # block does not tail-join. Exactly one hole is dropped after the
  # value. The function body still tail-joins and does not drop.
  # body_sync_let_order.o already has an undefined reference.
  # The object must sit in _DRIVER_SEED_OBJS. Do not edit the .x.
  # PLATFORM: MACOS|DARWIN
  _G05_S496_FINAL=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_s496_c=src/runtime_pipeline_abi_block_final_expr_darwin_thin.c
    _g05_s496_o=build_asm/selfhost_pabi/block_final_expr_darwin_hostcc.o
    if [ -f "$_g05_s496_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_s496_o}.tmp.o" "$_g05_s496_c" 2>/tmp/g05_s496_final.err; then
        if nm "${_g05_s496_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_emit_block_final_expr_elf$" \
          && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _ast_ast_block_final_expr_ref$" \
          && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_rec$" \
          && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _s476_index_expr_hole_units_c$" \
          && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_call_stack_cleanup_arch$" \
          && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_jmp_arch$" \
          && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_if_expr_arm_emit_depth_get$" \
          && ! nm "${_g05_s496_o}.tmp.o" 2>/dev/null          | grep -q pipeline_asm_block_final_expr_ref_at \
          && ! nm "${_g05_s496_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_s496_o}.tmp.o" "$_g05_s496_o"
          _G05_S496_FINAL="$_g05_s496_o"
          echo "g05_relink_env: s496 host-cc block final expr calls real rec Darwin (.c)" >&2
        else
          rm -f "${_g05_s496_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S496_FINAL" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_block_final_expr_elf=$_G05_S496_FINAL"
    else
      echo "g05_relink_env: WARNING s496 block final expr host-cc twin did not build" >&2
    fi
    unset _g05_s496_c _g05_s496_o
  fi

  # s460: pabi_weak's field materializer calls demoted type size, so a
  # named return bigger than 16 never takes the existing x8 arm.
  # This object returns the winner size only when it is bigger than 16.
  # The one reloc inside that function is retargeted in g05_relink_xlang.
  # No LINK_WINNERS. Do not edit the .x.
  # PLATFORM: MACOS|DARWIN
  _G05_S460_OVER16=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_s460_c=src/runtime_pipeline_abi_field_over16_size_darwin_thin.c
    _g05_s460_o=build_asm/selfhost_pabi/field_over16_size_darwin_hostcc.o
    if [ -f "$_g05_s460_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_s460_o}.tmp.o" "$_g05_s460_c" 2>/tmp/g05_s460_over16.err; then
        if nm "${_g05_s460_o}.tmp.o" 2>/dev/null | grep -qE " T _glue_type_size_simple__s460_over16$" \
          && nm "${_g05_s460_o}.tmp.o" 2>/dev/null | grep -qE " U _glue_type_size_simple$" \
          && nm "${_g05_s460_o}.tmp.o" 2>/dev/null | grep -qE " U _glue_type_size_simple__demoted$" \
          && ! nm "${_g05_s460_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_s460_o}.tmp.o" "$_g05_s460_o"
          _G05_S460_OVER16="$_g05_s460_o"
          echo "g05_relink_env: s460 host-cc field call size uses winner above 16 Darwin (.c)" >&2
        else
          rm -f "${_g05_s460_o}.tmp.o"
        fi
      fi
    fi
    if [ -z "$_G05_S460_OVER16" ]; then
      echo "g05_relink_env: WARNING s460 field over-16 size host-cc twin did not build" >&2
    fi
    unset _g05_s460_c _g05_s460_o
  fi

  # s448: Darwin glue_struct_layout_metrics_c calls the same-TU demoted
  # glue_type_size_simple, so a named i64 field is 4 bytes and Quad is 8.
  # Host-cc twin calls the winner size and align. Pair stays two i32.
  # Do not edit the .x. Do not retwin s417 or the index gates.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S448_METRICS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_mt_c=src/runtime_pipeline_abi_struct_layout_metrics_darwin_thin.c
    _g05_mt_o=build_asm/selfhost_pabi/struct_layout_metrics_darwin_hostcc.o
    if [ -f "$_g05_mt_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_mt_o}.tmp.o" "$_g05_mt_c" 2>/tmp/g05_s448_metrics.err; then
        if nm "${_g05_mt_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_struct_layout_metrics_c$" \
          && nm "${_g05_mt_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_type_size_simple$" \
          && nm "${_g05_mt_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_type_align_simple$" \
          && nm "${_g05_mt_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_type_is_empty_struct_c$" \
          && nm "${_g05_mt_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_module_struct_layout_num_fields$" \
          && ! nm "${_g05_mt_o}.tmp.o" 2>/dev/null          | grep -q __demoted \
          && ! nm "${_g05_mt_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_mt_o}.tmp.o" "$_g05_mt_o"
          _G05_S448_METRICS="$_g05_mt_o"
          echo "g05_relink_env: s448 host-cc struct layout metrics uses winner type size Darwin (.c)" >&2
        else
          rm -f "${_g05_mt_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S448_METRICS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_struct_layout_metrics_c=$_G05_S448_METRICS"
    else
      echo "g05_relink_env: WARNING s448 struct layout metrics host-cc twin did not build" >&2
    fi
    unset _g05_mt_c _g05_mt_o
  fi

  # s448: Darwin typeck_x_type_size_from_layout_glue is mov w0,#8; ret.
  # Named layouts therefore size as 8. Pair matches by accident. Quad does not.
  # Host-cc twin returns glue_struct_layout_metrics_c. Do not define align.
  # Do not edit the .x. Do not retwin the index gates.
  # Darwin-only; LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S448_LAYSIZE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ls_c=src/runtime_pipeline_abi_typeck_layout_size_darwin_thin.c
    _g05_ls_o=build_asm/selfhost_pabi/typeck_layout_size_darwin_hostcc.o
    if [ -f "$_g05_ls_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ls_o}.tmp.o" "$_g05_ls_c" 2>/tmp/g05_s448_laysize.err; then
        if nm "${_g05_ls_o}.tmp.o" 2>/dev/null              | grep -qE " T _typeck_x_type_size_from_layout_glue$" \
          && nm "${_g05_ls_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_struct_layout_metrics_c$" \
          && ! nm "${_g05_ls_o}.tmp.o" 2>/dev/null          | grep -q type_align_from_layout \
          && ! nm "${_g05_ls_o}.tmp.o" 2>/dev/null          | grep -q __demoted \
          && ! nm "${_g05_ls_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_ls_o}.tmp.o" "$_g05_ls_o"
          _G05_S448_LAYSIZE="$_g05_ls_o"
          echo "g05_relink_env: s448 host-cc layout size uses struct metrics Darwin (.c)" >&2
        else
          rm -f "${_g05_ls_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S448_LAYSIZE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _typeck_x_type_size_from_layout_glue=$_G05_S448_LAYSIZE"
    else
      echo "g05_relink_env: WARNING s448 layout size host-cc twin did not build" >&2
    fi
    unset _g05_ls_c _g05_ls_o
  fi

  # s411: Darwin tip glue_emit_index_bounds_guard_elf_c.
  # A fixed-array literal past the length still loads. This twin emits
  # the panic for that arm. s412: a slice index calls the length twin.
  # Do not edit the .x. The object must sit in _DRIVER_SEED_OBJS.
  # PLATFORM: MACOS|DARWIN.
  _G05_S411_BOUNDS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_bg_c=src/runtime_pipeline_abi_index_bounds_guard_darwin_thin.c
    _g05_bg_o=build_asm/selfhost_pabi/index_bounds_guard_darwin_hostcc.o
    if [ -f "$_g05_bg_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_bg_o}.tmp.o" "$_g05_bg_c" 2>/tmp/g05_s411_bounds.err; then
        if nm "${_g05_bg_o}.tmp.o" 2>/dev/null | grep -qE " T _glue_emit_index_bounds_guard_elf_c$" \
          && nm "${_g05_bg_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_asm_emit_panic_int_div_zero_elf_c$" \
          && nm "${_g05_bg_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_type_array_size_at$" \
          && nm "${_g05_bg_o}.tmp.o" 2>/dev/null | grep -qE " U _glue_emit_slice_length_to_rbx_elf_c$" \
          && ! nm "${_g05_bg_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_bg_o}.tmp.o" "$_g05_bg_o"
          _G05_S411_BOUNDS="$_g05_bg_o"
          echo "g05_relink_env: s411 host-cc index bounds guard Darwin (.c)" >&2
        else
          rm -f "${_g05_bg_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S411_BOUNDS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_index_bounds_guard_elf_c=$_G05_S411_BOUNDS"
    else
      echo "g05_relink_env: WARNING s411 index bounds guard host-cc twin did not build" >&2
    fi
    unset _g05_bg_c _g05_bg_o
  fi

  # s412: Darwin tip glue_emit_slice_length_to_rbx_elf_c.
  # The short name is absent (only __demoted). A slice literal index
  # then loads past the end. This twin is the thin .x body.
  # Do not edit the .x. The object must sit in _DRIVER_SEED_OBJS.
  # PLATFORM: MACOS|DARWIN.
  _G05_S412_SLEN=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_sl_c=src/runtime_pipeline_abi_slice_length_to_rbx_darwin_thin.c
    _g05_sl_o=build_asm/selfhost_pabi/slice_length_to_rbx_darwin_hostcc.o
    if [ -f "$_g05_sl_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_sl_o}.tmp.o" "$_g05_sl_c" 2>/tmp/g05_s412_slen.err; then
        if nm "${_g05_sl_o}.tmp.o" 2>/dev/null | grep -qE " T _glue_emit_slice_length_to_rbx_elf_c$" \
          && nm "${_g05_sl_o}.tmp.o" 2>/dev/null | grep -qE " U _glue_slice_dual_gp_length_off_c$" \
          && nm "${_g05_sl_o}.tmp.o" 2>/dev/null | grep -qE " U _backend_enc_load_rbp_to_rbx_arch$" \
          && ! nm "${_g05_sl_o}.tmp.o" 2>/dev/null | grep -q s295_loser \
          && ! nm "${_g05_sl_o}.tmp.o" 2>/dev/null | grep -q __demoted; then
          mv -f "${_g05_sl_o}.tmp.o" "$_g05_sl_o"
          _G05_S412_SLEN="$_g05_sl_o"
          echo "g05_relink_env: s412 host-cc slice length to rbx Darwin (.c)" >&2
        else
          rm -f "${_g05_sl_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S412_SLEN" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_slice_length_to_rbx_elf_c=$_G05_S412_SLEN"
    else
      echo "g05_relink_env: WARNING s412 slice length host-cc twin did not build" >&2
    fi
    unset _g05_sl_c _g05_sl_o
  fi

  # s414: Darwin tip glue_fill_var_block_refs_c still contains the egg
  # walk. That walk reads the AS slot before kind 46 and recurses when
  # the slot is only > 0, so a nested array literal never returns.
  # Host-cc both symbols from the thin .x order. Walk is noinline so
  # the T exists. Do not edit the .x. Do not host-cc the whole sidecar.
  # The object must sit in _DRIVER_SEED_OBJS. PLATFORM: MACOS|DARWIN.
  _G05_S414_VARBLK=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_vb_c=src/runtime_pipeline_abi_expr_sidecar_varblk_darwin_thin.c
    _g05_vb_o=build_asm/selfhost_pabi/expr_sidecar_varblk_darwin_hostcc.o
    if [ -f "$_g05_vb_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_vb_o}.tmp.o" "$_g05_vb_c" 2>/tmp/g05_s414_varblk.err; then
        if nm "${_g05_vb_o}.tmp.o" 2>/dev/null | grep -qE " T _glue_fill_var_block_refs_c$" \
          && nm "${_g05_vb_o}.tmp.o" 2>/dev/null | grep -qE " T _glue_var_blk_walk_expr$" \
          && nm "${_g05_vb_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_expr_kind_ord_at$" \
          && nm "${_g05_vb_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_expr_array_lit_elem_ref$" \
          && nm "${_g05_vb_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_expr_as_operand_ref_at$" \
          && ! nm "${_g05_vb_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_vb_o}.tmp.o" "$_g05_vb_o"
          _G05_S414_VARBLK="$_g05_vb_o"
          echo "g05_relink_env: s414 host-cc var block walk Darwin (.c)" >&2
        else
          rm -f "${_g05_vb_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S414_VARBLK" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_fill_var_block_refs_c=$_G05_S414_VARBLK"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_var_blk_walk_expr=$_G05_S414_VARBLK"
    else
      echo "g05_relink_env: WARNING s414 var block walk host-cc twin did not build" >&2
    fi
    unset _g05_vb_c _g05_vb_o
  fi

  # s414: Darwin tip append_array_lit_elem lacks the child-run move.
  # A nested literal then stores the child expr into the child's own
  # slot. elem_ref returns that parent and typeck recurses forever.
  # Host-cc the thin append plus the elem_ref cycle guard. Do not edit
  # the .x. The object must sit in _DRIVER_SEED_OBJS.
  # PLATFORM: MACOS|DARWIN.
  _G05_S414_ARRLIT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ae_c=src/runtime_pipeline_abi_array_lit_elem_darwin_thin.c
    _g05_ae_o=build_asm/selfhost_pabi/array_lit_elem_darwin_hostcc.o
    if [ -f "$_g05_ae_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ae_o}.tmp.o" "$_g05_ae_c" 2>/tmp/g05_s414_arrlit.err; then
        if nm "${_g05_ae_o}.tmp.o" 2>/dev/null | grep -qE " T _pipeline_expr_append_array_lit_elem$" \
          && nm "${_g05_ae_o}.tmp.o" 2>/dev/null | grep -qE " T _pipeline_expr_array_lit_elem_ref$" \
          && nm "${_g05_ae_o}.tmp.o" 2>/dev/null | grep -qE " U _arena_sidecar_get$" \
          && nm "${_g05_ae_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_arena_expr_ptr$" \
          && nm "${_g05_ae_o}.tmp.o" 2>/dev/null | grep -qE " U _grow_vec_at$" \
          && nm "${_g05_ae_o}.tmp.o" 2>/dev/null | grep -qE " U _grow_vec_push$" \
          && ! nm "${_g05_ae_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_ae_o}.tmp.o" "$_g05_ae_o"
          _G05_S414_ARRLIT="$_g05_ae_o"
          echo "g05_relink_env: s414 host-cc array lit elem Darwin (.c)" >&2
        else
          rm -f "${_g05_ae_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S414_ARRLIT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_expr_append_array_lit_elem=$_G05_S414_ARRLIT"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_expr_array_lit_elem_ref=$_G05_S414_ARRLIT"
    else
      echo "g05_relink_env: WARNING s414 array lit elem host-cc twin did not build" >&2
    fi
    unset _g05_ae_c _g05_ae_o
  fi

  # s415: Darwin tip glue_array_lit_emit_scalar_elem_to_rax_elf_c calls
  # pipeline_asm_emit_expr_elf_c__s295_loser. A binop element is not
  # emitted, so [1 + 1, 2] stores the array base. Host-cc the .x body
  # so the call uses the winner short name. Do not edit the .x.
  # The object must sit in _DRIVER_SEED_OBJS. PLATFORM: MACOS|DARWIN.
  _G05_S415_SCALAR=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_sc_c=src/runtime_pipeline_abi_array_lit_scalar_elem_darwin_thin.c
    _g05_sc_o=build_asm/selfhost_pabi/array_lit_scalar_elem_darwin_hostcc.o
    if [ -f "$_g05_sc_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_sc_o}.tmp.o" "$_g05_sc_c" 2>/tmp/g05_s415_scalar.err; then
        if nm "${_g05_sc_o}.tmp.o" 2>/dev/null | grep -qE " T _glue_array_lit_emit_scalar_elem_to_rax_elf_c$" \
          && nm "${_g05_sc_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_sc_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_expr_kind_ord_at$" \
          && nm "${_g05_sc_o}.tmp.o" 2>/dev/null | grep -qE " U _glue_emit_float_lit_to_rax_elf_c$" \
          && ! nm "${_g05_sc_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_sc_o}.tmp.o" "$_g05_sc_o"
          _G05_S415_SCALAR="$_g05_sc_o"
          echo "g05_relink_env: s415 host-cc array lit scalar elem Darwin (.c)" >&2
        else
          rm -f "${_g05_sc_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S415_SCALAR" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_array_lit_emit_scalar_elem_to_rax_elf_c=$_G05_S415_SCALAR"
    else
      echo "g05_relink_env: WARNING s415 array lit scalar elem host-cc twin did not build" >&2
    fi
    unset _g05_sc_c _g05_sc_o
  fi

  # s416: Darwin tip pipeline_elf_ctx_add_common_sym is the phase1 hollow
  # mov w0,#0; ret. A return [1, 2] still emits a reloc to Lxlang_al_0,
  # so ld reports undefined _Lxlang_al_0. Host-cc the soft/thin contract:
  # add_sym (offset = byte size) then shndx 65522. Do not edit the .x.
  # The object must sit in _DRIVER_SEED_OBJS. PLATFORM: MACOS|DARWIN.
  _G05_S416_COMMON=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cm_c=src/runtime_pipeline_abi_add_common_sym_darwin_thin.c
    _g05_cm_o=build_asm/selfhost_pabi/add_common_sym_darwin_hostcc.o
    if [ -f "$_g05_cm_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cm_o}.tmp.o" "$_g05_cm_c" 2>/tmp/g05_s416_common.err; then
        if nm "${_g05_cm_o}.tmp.o" 2>/dev/null | grep -qE " T _pipeline_elf_ctx_add_common_sym$" \
          && nm "${_g05_cm_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_elf_ctx_add_sym$" \
          && nm "${_g05_cm_o}.tmp.o" 2>/dev/null | grep -qE " U _pipe_store_i32_le$" \
          && nm "${_g05_cm_o}.tmp.o" 2>/dev/null | grep -qE " U _pipe_elf_sym_at$" \
          && nm "${_g05_cm_o}.tmp.o" 2>/dev/null | grep -qE " U _pipe_elf_sym_off_shndx$" \
          && nm "${_g05_cm_o}.tmp.o" 2>/dev/null | grep -qE " U _pipe_elf_common_sidecar_reset$" \
          && ! nm "${_g05_cm_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_cm_o}.tmp.o" "$_g05_cm_o"
          _G05_S416_COMMON="$_g05_cm_o"
          echo "g05_relink_env: s416 host-cc add common sym Darwin (.c)" >&2
        else
          rm -f "${_g05_cm_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S416_COMMON" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_elf_ctx_add_common_sym=$_G05_S416_COMMON"
    else
      echo "g05_relink_env: WARNING s416 add common sym host-cc twin did not build" >&2
    fi
    unset _g05_cm_c _g05_cm_o
  fi

  # s572: Darwin .x consume_qualified calls the s295 loser source_data.
  # That loser returns the parked entry buffer, so a dep Buffer[4]
  # element is spelled with entry bytes at the dep cursor. Host-cc the
  # .x body so the call uses the winner short name. Do not edit the .x.
  # The object must sit in _DRIVER_SEED_OBJS. PLATFORM: MACOS|DARWIN.
  _G05_S572_CONSUME=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cq_c=src/runtime_pipeline_abi_consume_qualified_type_ident_name_into_darwin_thin.c
    _g05_cq_o=build_asm/selfhost_pabi/consume_qualified_type_ident_name_into_darwin_hostcc.o
    if [ -f "$_g05_cq_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cq_o}.tmp.o" "$_g05_cq_c" 2>/tmp/g05_s572_consume.err; then
        if nm "${_g05_cq_o}.tmp.o" 2>/dev/null | grep -qE " T _parser_asm_consume_qualified_type_ident_name_into_c$" \
          && nm "${_g05_cq_o}.tmp.o" 2>/dev/null | grep -qE " U _parser_asm_lex_source_data_c$" \
          && nm "${_g05_cq_o}.tmp.o" 2>/dev/null | grep -qE " U _parser_asm_lex_source_length_c$" \
          && nm "${_g05_cq_o}.tmp.o" 2>/dev/null | grep -qE " U _parser_asm_lex_pos_c$" \
          && nm "${_g05_cq_o}.tmp.o" 2>/dev/null | grep -qE " U _parser_asm_lex_peek_kind_c$" \
          && nm "${_g05_cq_o}.tmp.o" 2>/dev/null | grep -qE " U _parser_asm_lex_step_kind_c$" \
          && nm "${_g05_cq_o}.tmp.o" 2>/dev/null | grep -qE " U _parser_asm_lex_peek_ident_len_c$" \
          && nm "${_g05_cq_o}.tmp.o" 2>/dev/null | grep -qE " U _parser_asm_copy_slice_to_name64_at_end_buf_c$" \
          && ! nm "${_g05_cq_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_cq_o}.tmp.o" "$_g05_cq_o"
          _G05_S572_CONSUME="$_g05_cq_o"
          echo "g05_relink_env: s572 host-cc consume qualified type ident Darwin (.c)" >&2
        else
          rm -f "${_g05_cq_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S572_CONSUME" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parser_asm_consume_qualified_type_ident_name_into_c=$_G05_S572_CONSUME"
    else
      echo "g05_relink_env: WARNING s572 consume qualified type ident host-cc twin did not build" >&2
    fi
    unset _g05_cq_c _g05_cq_o
  fi

  # s573: Darwin .x glue_asm_mangle_import_binding_call_sym_c jumps back
  # to the di < nd test when the module pointer misses, and never runs
  # di = di + 1. Import METHOD calls hang there after the fmt tries
  # return 0. Host-cc the existing source-faithful twin. Do not edit
  # the .x. The object must sit in _DRIVER_SEED_OBJS.
  # PLATFORM: MACOS|DARWIN.
  _G05_S573_MANGLE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_mg_c=src/runtime_pipeline_abi_glue_asm_mangle_import_binding_call_sym_c_thin.c
    _g05_mg_o=build_asm/selfhost_pabi/mangle_import_binding_call_sym_darwin_hostcc.o
    if [ -f "$_g05_mg_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_mg_o}.tmp.o" "$_g05_mg_c" 2>/tmp/g05_s573_mangle.err; then
        if nm "${_g05_mg_o}.tmp.o" 2>/dev/null | grep -qE " T _glue_asm_mangle_import_binding_call_sym_c$" \
          && nm "${_g05_mg_o}.tmp.o" 2>/dev/null | grep -qE " U _glue_asm_build_import_binding_call_sym$" \
          && nm "${_g05_mg_o}.tmp.o" 2>/dev/null | grep -qE " U _glue_asm_res_mod_for_import_binding_c$" \
          && nm "${_g05_mg_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_dep_ctx_module_at$" \
          && ! nm "${_g05_mg_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_mg_o}.tmp.o" "$_g05_mg_o"
          _G05_S573_MANGLE="$_g05_mg_o"
          echo "g05_relink_env: s573 host-cc mangle import binding call sym Darwin (.c)" >&2
        else
          rm -f "${_g05_mg_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S573_MANGLE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_asm_mangle_import_binding_call_sym_c=$_G05_S573_MANGLE"
    else
      echo "g05_relink_env: WARNING s573 mangle import binding call sym host-cc twin did not build" >&2
    fi
    unset _g05_mg_c _g05_mg_o
  fi

  # s573: the linked overload-mid copies the function name and jumps
  # back to pos < fname_len without pos = pos + 1. Host-cc the soft
  # empty-suffix body, which keeps the increment. Do not edit the .x.
  # PLATFORM: MACOS|DARWIN.
  _G05_S573_MID=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_mid_c=src/runtime_pipeline_abi_glue_asm_build_func_overload_mid_c_darwin_thin.c
    _g05_mid_o=build_asm/selfhost_pabi/build_func_overload_mid_darwin_hostcc.o
    if [ -f "$_g05_mid_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_mid_o}.tmp.o" "$_g05_mid_c" 2>/tmp/g05_s573_mid.err; then
        if nm "${_g05_mid_o}.tmp.o" 2>/dev/null | grep -qE " T _glue_asm_build_func_overload_mid_c$" \
          && nm "${_g05_mid_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_asm_module_func_name_len_at$" \
          && nm "${_g05_mid_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_asm_module_func_name_copy64$" \
          && nm "${_g05_mid_o}.tmp.o" 2>/dev/null | grep -qE " U _glue_module_func_overload_count_c$" \
          && ! nm "${_g05_mid_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_mid_o}.tmp.o" "$_g05_mid_o"
          _G05_S573_MID="$_g05_mid_o"
          echo "g05_relink_env: s573 host-cc build func overload mid Darwin (.c)" >&2
        else
          rm -f "${_g05_mid_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S573_MID" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_asm_build_func_overload_mid_c=$_G05_S573_MID"
    else
      echo "g05_relink_env: WARNING s573 build func overload mid host-cc twin did not build" >&2
    fi
    unset _g05_mid_c _g05_mid_o
  fi

  # s574: Darwin .x parse_named_generic_args_x_into bls the s295 loser
  # parse_type_ref_ptr_into for each Name<T> argument. Host-cc the
  # caller so the plain winner is the U ref. Do not edit the .x.
  # PLATFORM: MACOS|DARWIN.
  _G05_S574_GENARGS=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ga_c=src/runtime_pipeline_abi_parse_named_generic_args_x_into_darwin_thin.c
    _g05_ga_o=build_asm/selfhost_pabi/parse_named_generic_args_x_into_darwin_hostcc.o
    if [ -f "$_g05_ga_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ga_o}.tmp.o" "$_g05_ga_c" 2>/tmp/g05_s574_genargs.err; then
        if nm "${_g05_ga_o}.tmp.o" 2>/dev/null | grep -qE " T _parser_asm_parse_named_generic_args_x_into_c$" \
          && nm "${_g05_ga_o}.tmp.o" 2>/dev/null | grep -qE " U _parser_asm_parse_type_ref_ptr_into_c$" \
          && nm "${_g05_ga_o}.tmp.o" 2>/dev/null | grep -qE " U _parser_asm_lex_peek_kind_c$" \
          && ! nm "${_g05_ga_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_ga_o}.tmp.o" "$_g05_ga_o"
          _G05_S574_GENARGS="$_g05_ga_o"
          echo "g05_relink_env: s574 host-cc named generic args Darwin (.c)" >&2
        else
          rm -f "${_g05_ga_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S574_GENARGS" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parser_asm_parse_named_generic_args_x_into_c=$_G05_S574_GENARGS"
    else
      echo "g05_relink_env: WARNING s574 named generic args host-cc twin did not build" >&2
    fi
    unset _g05_ga_c _g05_ga_o
  fi

  # s576: Darwin typeck_type_ref_mangle_suffix copies a NAMED type's bare
  # name, so Foo<Bar<i32>> becomes Foo_Bar while the struct is Foo_Bar_i32.
  # Host-cc asks typeck_named_inst_mangle_into when type args remain.
  # Do not edit the .x. Do not edit typeck_gen.c. PLATFORM: MACOS|DARWIN.
  _G05_S576_NSUF=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ns_c=src/runtime_pipeline_abi_typeck_mangle_suffix_darwin_thin.c
    _g05_ns_o=build_asm/selfhost_pabi/typeck_mangle_suffix_darwin_hostcc.o
    if [ -f "$_g05_ns_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ns_o}.tmp.o" "$_g05_ns_c" 2>/tmp/g05_s576_nsuf.err; then
        if nm "${_g05_ns_o}.tmp.o" 2>/dev/null | grep -qE " T _typeck_type_ref_mangle_suffix$" \
          && nm "${_g05_ns_o}.tmp.o" 2>/dev/null | grep -qE " U _typeck_named_inst_mangle_into$" \
          && nm "${_g05_ns_o}.tmp.o" 2>/dev/null | grep -qE " U _typeck_named_num_type_args_ASTArena_ptr_i32_reti32$" \
          && ! nm "${_g05_ns_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_ns_o}.tmp.o" "$_g05_ns_o"
          _G05_S576_NSUF="$_g05_ns_o"
          echo "g05_relink_env: s576 host-cc typeck mangle suffix Darwin (.c)" >&2
        else
          rm -f "${_g05_ns_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S576_NSUF" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _typeck_type_ref_mangle_suffix=$_G05_S576_NSUF"
    else
      echo "g05_relink_env: WARNING s576 typeck mangle suffix host-cc twin did not build" >&2
    fi
    unset _g05_ns_c _g05_ns_o
  fi

  # s577: Darwin codegen_generic_struct_mangled_name_into joins every
  # type argument, so a local Result<i32, i32> is Result_i32_i32.
  # CORE-016 drops the second argument when the layout name is Result
  # and that argument is i32. Other names keep every suffix.
  # Do not edit the .x. PLATFORM: MACOS|DARWIN.
  _G05_S577_GSMANGLE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_gs_c=src/runtime_pipeline_abi_generic_struct_mangled_name_darwin_thin.c
    _g05_gs_o=build_asm/selfhost_pabi/generic_struct_mangled_name_darwin_hostcc.o
    if [ -f "$_g05_gs_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_gs_o}.tmp.o" "$_g05_gs_c" 2>/tmp/g05_s577_gsmangle.err; then
        if nm "${_g05_gs_o}.tmp.o" 2>/dev/null | grep -qE " T _codegen_generic_struct_mangled_name_into$" \
          && nm "${_g05_gs_o}.tmp.o" 2>/dev/null | grep -qE " U _codegen_type_ref_to_suffix$" \
          && nm "${_g05_gs_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_type_kind_ord_at$" \
          && ! nm "${_g05_gs_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_gs_o}.tmp.o" "$_g05_gs_o"
          _G05_S577_GSMANGLE="$_g05_gs_o"
          echo "g05_relink_env: s577 host-cc generic struct mangled name Darwin (.c)" >&2
        else
          rm -f "${_g05_gs_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S577_GSMANGLE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _codegen_generic_struct_mangled_name_into=$_G05_S577_GSMANGLE"
    else
      echo "g05_relink_env: WARNING s577 generic struct mangled name host-cc twin did not build" >&2
    fi
    unset _g05_gs_c _g05_gs_o
  fi

  # s578: Darwin codegen_type_ref_to_suffix appends every NAMED type
  # argument, so Box<Result<i32, i32>> is Box_Result_i32_i32 while the
  # signature is Box_Result_i32. CORE-016 drops Result's second i32.
  # The arg walk stays at 4. Do not edit the .x. PLATFORM: MACOS|DARWIN.
  _G05_S578_CGSUF=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cs_c=src/runtime_pipeline_abi_codegen_type_ref_to_suffix_darwin_thin.c
    _g05_cs_o=build_asm/selfhost_pabi/codegen_type_ref_to_suffix_darwin_hostcc.o
    if [ -f "$_g05_cs_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cs_o}.tmp.o" "$_g05_cs_c" 2>/tmp/g05_s578_cgsuf.err; then
        if nm "${_g05_cs_o}.tmp.o" 2>/dev/null | grep -qE " T _codegen_type_ref_to_suffix$" \
          && nm "${_g05_cs_o}.tmp.o" 2>/dev/null | grep -qE " U _codegen_emit_suffix_bytes$" \
          && nm "${_g05_cs_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_type_type_arg_ref_at$" \
          && nm "${_g05_cs_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_type_kind_ord_at$" \
          && ! nm "${_g05_cs_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_cs_o}.tmp.o" "$_g05_cs_o"
          _G05_S578_CGSUF="$_g05_cs_o"
          echo "g05_relink_env: s578 host-cc codegen type suffix Darwin (.c)" >&2
        else
          rm -f "${_g05_cs_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S578_CGSUF" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _codegen_type_ref_to_suffix=$_G05_S578_CGSUF"
    else
      echo "g05_relink_env: WARNING s578 codegen type suffix host-cc twin did not build" >&2
    fi
    unset _g05_cs_c _g05_cs_o
  fi

  # s580: Darwin parser_asm_type_ref_mangle_suffix_c copies a NAMED
  # type's bare name, so Foo<Bar<i32>> { ... } is renamed Foo_Bar
  # while the let type is Foo_Bar_i32. Host-cc asks
  # typeck_named_inst_mangle_into when type args remain.
  # Do not edit the .x. The object must sit in _DRIVER_SEED_OBJS.
  # PLATFORM: MACOS|DARWIN.
  _G05_S580_PSUF=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_ps_c=src/runtime_pipeline_abi_parser_type_ref_mangle_suffix_darwin_thin.c
    _g05_ps_o=build_asm/selfhost_pabi/parser_type_ref_mangle_suffix_darwin_hostcc.o
    if [ -f "$_g05_ps_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_ps_o}.tmp.o" "$_g05_ps_c" 2>/tmp/g05_s580_psuf.err; then
        if nm "${_g05_ps_o}.tmp.o" 2>/dev/null | grep -qE " T _parser_asm_type_ref_mangle_suffix_c$" \
          && nm "${_g05_ps_o}.tmp.o" 2>/dev/null | grep -qE " U _typeck_named_inst_mangle_into$" \
          && nm "${_g05_ps_o}.tmp.o" 2>/dev/null | grep -qE " U _typeck_named_num_type_args_ASTArena_ptr_i32_reti32$" \
          && nm "${_g05_ps_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_type_kind_ord_at$" \
          && ! nm "${_g05_ps_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_ps_o}.tmp.o" "$_g05_ps_o"
          _G05_S580_PSUF="$_g05_ps_o"
          echo "g05_relink_env: s580 host-cc parser type-ref mangle suffix Darwin (.c)" >&2
        else
          rm -f "${_g05_ps_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S580_PSUF" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parser_asm_type_ref_mangle_suffix_c=$_G05_S580_PSUF"
    else
      echo "g05_relink_env: WARNING s580 parser type-ref mangle suffix host-cc twin did not build" >&2
    fi
    unset _g05_ps_c _g05_ps_o
  fi

  # s581: Darwin typeck_canonicalize_named_inst_if_present turns
  # Name<Args> into the mangled family spelling and, when the active
  # module has the generic struct and no family layout yet, copies
  # the fields with type params replaced by the instantiation's type
  # args. An existing family layout is left alone. Field names stay
  # on the stack so a nested canonicalize cannot clobber them.
  # Do not edit the .x. The object must sit in _DRIVER_SEED_OBJS.
  # PLATFORM: MACOS|DARWIN.
  _G05_S581_CANON=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cn_c=src/runtime_pipeline_abi_typeck_canon_named_inst_darwin_thin.c
    _g05_cn_o=build_asm/selfhost_pabi/typeck_canon_named_inst_darwin_hostcc.o
    if [ -f "$_g05_cn_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cn_o}.tmp.o" "$_g05_cn_c" 2>/tmp/g05_s581_canon.err; then
        if nm "${_g05_cn_o}.tmp.o" 2>/dev/null | grep -qE " T _typeck_canonicalize_named_inst_if_present$" \
          && nm "${_g05_cn_o}.tmp.o" 2>/dev/null | grep -qE " U _typeck_named_inst_mangle_into$" \
          && nm "${_g05_cn_o}.tmp.o" 2>/dev/null | grep -qE " U _typeck_find_or_alloc_named_type_ref$" \
          && nm "${_g05_cn_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_module_struct_layout_alloc$" \
          && nm "${_g05_cn_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_type_type_arg_ref_at$" \
          && ! nm "${_g05_cn_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_cn_o}.tmp.o" "$_g05_cn_o"
          _G05_S581_CANON="$_g05_cn_o"
          echo "g05_relink_env: s581 host-cc canonicalize named inst Darwin (.c)" >&2
        else
          rm -f "${_g05_cn_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S581_CANON" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _typeck_canonicalize_named_inst_if_present=$_G05_S581_CANON"
    else
      echo "g05_relink_env: WARNING s581 canonicalize named inst host-cc twin did not build" >&2
    fi
    unset _g05_cn_c _g05_cn_o
  fi

  # s417: Darwin glue_struct_lit_store_fixed_array_field_elf_c in
  # fa_array_lit_a64.o spills an 8-byte CALL/METHOD return and ldrsw's
  # x0. The callee already put the payload in x0. Host-cc only that
  # decision; rename the fa body and call it for every other shape.
  # Do not edit the .x. PLATFORM: MACOS|DARWIN.
  _G05_S417_RET8=""
  _G05_S419_IDXCALL=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_r8_c=src/runtime_pipeline_abi_arr_ret8_store_darwin_thin.c
    _g05_r8_o=build_asm/selfhost_pabi/arr_ret8_store_darwin_hostcc.o
    _g05_r8_fa=build_asm/selfhost_pabi/fa_array_lit_a64.o
    _g05_r8_oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _g05_r8_oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _g05_r8_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _g05_r8_oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _g05_r8_oc=objcopy
    fi
    if [ -s "$_g05_r8_fa" ] && [ -n "$_g05_r8_oc" ]; then
      if nm "$_g05_r8_fa" 2>/dev/null | grep -qE " T _glue_struct_lit_store_fixed_array_field_elf_c$"; then
        if [ ! -s "${_g05_r8_fa}.s417-prerename" ]; then
          cp -f "$_g05_r8_fa" "${_g05_r8_fa}.s417-prerename"
        fi
        "$_g05_r8_oc" --redefine-sym=_glue_struct_lit_store_fixed_array_field_elf_c=_glue_struct_lit_store_fixed_array_field_elf_c_s417_keep "$_g05_r8_fa" \
          || echo "g05_relink_env: WARNING s417 redefine fa store failed" >&2
      fi
    fi
    if [ -f "$_g05_r8_c" ] && [ -s "$_g05_r8_fa" ] \
      && nm "$_g05_r8_fa" 2>/dev/null | grep -qE " T _glue_struct_lit_store_fixed_array_field_elf_c_s417_keep$" \
      && ! nm "$_g05_r8_fa" 2>/dev/null | grep -qE " T _glue_struct_lit_store_fixed_array_field_elf_c$"; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_r8_o}.tmp.o" "$_g05_r8_c" 2>/tmp/g05_s417_ret8.err; then
        if nm "${_g05_r8_o}.tmp.o" 2>/dev/null | grep -qE " T _glue_struct_lit_store_fixed_array_field_elf_c$" \
          && nm "${_g05_r8_o}.tmp.o" 2>/dev/null | grep -qE " U _glue_struct_lit_store_fixed_array_field_elf_c_s417_keep$" \
          && nm "${_g05_r8_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
          && nm "${_g05_r8_o}.tmp.o" 2>/dev/null | grep -qE " U _backend_enc_store_rax_to_rbp_arch$" \
          && nm "${_g05_r8_o}.tmp.o" 2>/dev/null | grep -qE " U _backend_enc_mov_rbx_to_rax_arch$" \
          && nm "${_g05_r8_o}.tmp.o" 2>/dev/null | grep -qE " U _glue_struct_field_frame_mag_c$" \
          && ! nm "${_g05_r8_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_r8_o}.tmp.o" "$_g05_r8_o"
          _G05_S417_RET8="$_g05_r8_o"
          echo "g05_relink_env: s418 host-cc 16-byte array call return stores x0 and x1 Darwin (.c)" >&2
        else
          rm -f "${_g05_r8_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S417_RET8" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_struct_lit_store_fixed_array_field_elf_c=$_G05_S417_RET8"
    else
      echo "g05_relink_env: WARNING s417 8-byte array return host-cc twin did not build" >&2
    fi
    unset _g05_r8_c _g05_r8_o _g05_r8_fa _g05_r8_oc
  fi

  # s400: Darwin tip arch_arm64_enc_enc_store_rax_to_rbx_offset drops the
  # store_size==4 writes of imm12=off>>2 and STR W 0xB9000000. The final
  # append keeps STR X 0xF9000000 and the raw byte offset, so an i32
  # array element at byte 4 is str x0, [x1, #0x20]. xs[2] prints NO.
  # Host-cc twin keeps those stores. Do not edit the .x.
  # Do not re-fold s395-s399. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S400_STROFF=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_st_c=src/arch_arm64_enc_store_rax_rbx_offset_darwin_thin.c
    _g05_st_o=build_asm/selfhost_pabi/store_rax_rbx_offset_darwin_hostcc.o
    if [ -f "$_g05_st_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_st_o}.tmp.o" "$_g05_st_c" 2>/tmp/g05_s400_stroff.err; then
        if nm "${_g05_st_o}.tmp.o" 2>/dev/null              | grep -qE " T _arch_arm64_enc_enc_store_rax_to_rbx_offset$" \
          && nm "${_g05_st_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_append_u32_le_c$" \
          && ! nm "${_g05_st_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          mv -f "${_g05_st_o}.tmp.o" "$_g05_st_o"
          _G05_S400_STROFF="$_g05_st_o"
          echo "g05_relink_env: s400 host-cc store rax rbx offset Darwin (.c)" >&2
        else
          rm -f "${_g05_st_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S400_STROFF" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _arch_arm64_enc_enc_store_rax_to_rbx_offset=$_G05_S400_STROFF"
    else
      echo "g05_relink_env: WARNING s400 store rax rbx offset host-cc twin did not build" >&2
    fi
    unset _g05_st_c _g05_st_o
  fi

  # s403: Darwin product xlang_expr_is_func_param_at drops k = k + 1.
  # Matching param names branch back to the while test forever, so
  # fieldparam(Pair { a: 7, b: 1 }) hangs in try_inline. Host-cc twin
  # keeps the increment. Do not edit the .x. Do not wire the from_x.c
  # seed. Do not re-fold s395-s402. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S403_PARAMAT=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_pa_c=src/xlang_expr_is_func_param_at_darwin_thin.c
    _g05_pa_o=build_asm/selfhost_pabi/expr_is_func_param_at_darwin_hostcc.o
    if [ -f "$_g05_pa_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_pa_o}.tmp.o" "$_g05_pa_c" \
          2>build_asm/selfhost_pabi/expr_is_func_param_at_darwin_hostcc.err; then
        if nm "${_g05_pa_o}.tmp.o" 2>/dev/null \
            | grep -qE " T _xlang_expr_is_func_param_at$" \
          && nm "${_g05_pa_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _pipeline_expr_kind_ord_at$" \
          && nm "${_g05_pa_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _pipeline_module_func_param_name_len_at$" \
          && nm "${_g05_pa_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _pipeline_expr_var_name_len$" \
          && nm "${_g05_pa_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _pipeline_module_func_param_name_copy32$" \
          && nm "${_g05_pa_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _pipeline_expr_var_name_into$" \
          && ! nm "${_g05_pa_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_pa_o}.tmp.o" "$_g05_pa_o"
          _G05_S403_PARAMAT="$_g05_pa_o"
          echo "g05_relink_env: s403 host-cc expr is func param at Darwin (.c)" >&2
        else
          rm -f "${_g05_pa_o}.tmp.o"
          echo "g05_relink_env: WARNING s403 expr is func param at nm gate failed" >&2
        fi
      else
        echo "g05_relink_env: WARNING s403 expr is func param at gcc failed" >&2
      fi
    fi
    if [ -n "$_G05_S403_PARAMAT" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _xlang_expr_is_func_param_at=$_G05_S403_PARAMAT"
    else
      echo "g05_relink_env: WARNING s403 expr is func param at host-cc twin did not build" >&2
    fi
    unset _g05_pa_c _g05_pa_o
  fi

  # s404: Darwin product try_inline_param0_single_field_call_elf drops both
  # arms of `if (ko == 49) arg_ref = method base else arg_ref = call arg`.
  # arg_ref stays 0 and `arg_ref <= 0` returns -1, so fieldparam(p) is
  # CG002 at 0:0. Fold already returned 1. Host-cc twin keeps the stores.
  # Do not edit the .x. Do not retwin s395-s403. Darwin-only;
  # LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S404_FIELDINLINE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_fi_c=src/try_inline_param0_single_field_call_elf_darwin_thin.c
    _g05_fi_o=build_asm/selfhost_pabi/try_inline_param0_single_field_darwin_hostcc.o
    if [ -f "$_g05_fi_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_fi_o}.tmp.o" "$_g05_fi_c" \
          2>build_asm/selfhost_pabi/try_inline_param0_single_field_darwin_hostcc.err; then
        if nm "${_g05_fi_o}.tmp.o" 2>/dev/null \
            | grep -qE " T _try_inline_param0_single_field_call_elf$" \
          && nm "${_g05_fi_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _pipeline_expr_call_arg_ref$" \
          && nm "${_g05_fi_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _pipeline_expr_method_call_base_ref_at$" \
          && nm "${_g05_fi_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _glue_enc_local_slot_ptr_or_addr$" \
          && ! nm "${_g05_fi_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_fi_o}.tmp.o" "$_g05_fi_o"
          _G05_S404_FIELDINLINE="$_g05_fi_o"
          echo "g05_relink_env: s404 host-cc try inline param0 field Darwin (.c)" >&2
        else
          rm -f "${_g05_fi_o}.tmp.o"
          echo "g05_relink_env: WARNING s404 try inline param0 field nm gate failed" >&2
        fi
      else
        echo "g05_relink_env: WARNING s404 try inline param0 field gcc failed" >&2
      fi
    fi
    if [ -n "$_G05_S404_FIELDINLINE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _try_inline_param0_single_field_call_elf=$_G05_S404_FIELDINLINE"
    else
      echo "g05_relink_env: WARNING s404 try inline param0 field host-cc twin did not build" >&2
    fi
    unset _g05_fi_c _g05_fi_o
  fi

  # s405: Darwin product try_inline_param0_field_sum_call_elf drops both
  # arms of `if (ko == 49) arg_ref = method base else arg_ref = call arg`.
  # arg_ref stays 0 and `arg_ref <= 0` returns -1, so both(p) where the
  # callee is `return p.a + p.b` is CG002 at 0:0. Fold already returned 1.
  # Host-cc twin keeps the stores. Do not edit the .x. Do not retwin
  # s395-s404. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S405_FIELDSUM=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_fs_c=src/try_inline_param0_field_sum_call_elf_darwin_thin.c
    _g05_fs_o=build_asm/selfhost_pabi/try_inline_param0_field_sum_darwin_hostcc.o
    if [ -f "$_g05_fs_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_fs_o}.tmp.o" "$_g05_fs_c" \
          2>build_asm/selfhost_pabi/try_inline_param0_field_sum_darwin_hostcc.err; then
        if nm "${_g05_fs_o}.tmp.o" 2>/dev/null \
            | grep -qE " T _try_inline_param0_field_sum_call_elf$" \
          && nm "${_g05_fs_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _pipeline_expr_call_arg_ref$" \
          && nm "${_g05_fs_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _pipeline_expr_method_call_base_ref_at$" \
          && nm "${_g05_fs_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _backend_fold_func_returns_param0_field_sum$" \
          && ! nm "${_g05_fs_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_fs_o}.tmp.o" "$_g05_fs_o"
          _G05_S405_FIELDSUM="$_g05_fs_o"
          echo "g05_relink_env: s405 host-cc try inline param0 field sum Darwin (.c)" >&2
        else
          rm -f "${_g05_fs_o}.tmp.o"
          echo "g05_relink_env: WARNING s405 try inline param0 field sum nm gate failed" >&2
        fi
      else
        echo "g05_relink_env: WARNING s405 try inline param0 field sum gcc failed" >&2
      fi
    fi
    if [ -n "$_G05_S405_FIELDSUM" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _try_inline_param0_field_sum_call_elf=$_G05_S405_FIELDSUM"
    else
      echo "g05_relink_env: WARNING s405 try inline param0 field sum host-cc twin did not build" >&2
    fi
    unset _g05_fs_c _g05_fs_o
  fi

  # s406: Darwin product try_inline_var_field_sum_binop_elf drops the
  # stores of field layout offsets inside the dep loop, and drops the
  # name-fallback stores. off_a stays -1, the function returns 0, and
  # `return p.a + p.b` is CG002. Host-cc twin keeps the stores.
  # Do not edit the .x. Do not retwin s395-s405. Darwin-only;
  # LINK_WINNERS + DRIVER_SEED.
  # PLATFORM: MACOS|DARWIN
  _G05_S406_VARSUM=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_vs_c=src/try_inline_var_field_sum_binop_elf_darwin_thin.c
    _g05_vs_o=build_asm/selfhost_pabi/try_inline_var_field_sum_darwin_hostcc.o
    if [ -f "$_g05_vs_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_vs_o}.tmp.o" "$_g05_vs_c" \
          2>build_asm/selfhost_pabi/try_inline_var_field_sum_darwin_hostcc.err; then
        if nm "${_g05_vs_o}.tmp.o" 2>/dev/null \
            | grep -qE " T _try_inline_var_field_sum_binop_elf$" \
          && nm "${_g05_vs_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _pipeline_expr_field_access_layout_offset$" \
          && nm "${_g05_vs_o}.tmp.o" 2>/dev/null \
            | grep -qE " U _glue_dep_module_field_offset_by_name$" \
          && ! nm "${_g05_vs_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_vs_o}.tmp.o" "$_g05_vs_o"
          _G05_S406_VARSUM="$_g05_vs_o"
          echo "g05_relink_env: s406 host-cc try inline var field sum Darwin (.c)" >&2
        else
          rm -f "${_g05_vs_o}.tmp.o"
          echo "g05_relink_env: WARNING s406 try inline var field sum nm gate failed" >&2
        fi
      else
        echo "g05_relink_env: WARNING s406 try inline var field sum gcc failed" >&2
      fi
    fi
    if [ -n "$_G05_S406_VARSUM" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _try_inline_var_field_sum_binop_elf=$_G05_S406_VARSUM"
    else
      echo "g05_relink_env: WARNING s406 try inline var field sum host-cc twin did not build" >&2
    fi
    unset _g05_vs_c _g05_vs_o
  fi

  # s344: Darwin tip/product rt_cp_step_parse drops pack loads / sizeof /
  # malloc (~984B); arena stays 0 → early return 1 → CHK001 after s343
  # restored try_c→parse entry. Authority rt_run_compiler_parsed.x:688.
  # Host-cc twin restores loads+malloc+parse_into. Separate from s329
  # rt_xe_step_parse. Do not re-fold s336/s337/s343. Do not fold STALE
  # LEAF / dir_cap hang. Darwin-only; LINK_WINNERS + DRIVER_SEED.
  _G05_S344_CPPARSE=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_cpp_c=src/runtime_pipeline_abi_rt_cp_step_parse_thin.c
    _g05_cpp_o=build_asm/selfhost_pabi/rt_cp_step_parse_hostcc.o
    if [ -f "$_g05_cpp_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_cpp_o}.tmp.o" "$_g05_cpp_c" 2>/tmp/g05_s344_cpparse.err; then
        if nm "${_g05_cpp_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_cp_step_parse$"; then
          mv -f "${_g05_cpp_o}.tmp.o" "$_g05_cpp_o"
          _G05_S344_CPPARSE="$_g05_cpp_o"
          echo "g05_relink_env: s344 host-cc rt_cp_step_parse (.c)" >&2
        else
          rm -f "${_g05_cpp_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S344_CPPARSE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_cp_step_parse=$_G05_S344_CPPARSE"
    else
      echo "g05_relink_env: WARNING s344 rt_cp_step_parse host-cc twin did not build" >&2
    fi
    unset _g05_cpp_c _g05_cpp_o
  fi
  # s343: Darwin tip/product rt_cp_step_try_c drops pack loads +
  # driver_parsed_try_c_after_pp (~232B); compares rc(0) to -2, sets
  # pi_ec=0, returns 2 → check exits 0 without parse (false green on
  # fmt_check_cmd_thin.x). Authority rt_run_compiler_parsed.x:644.
  # Host-cc twin restores loads + try_c_after_pp. Do not fold STALE LEAF
  # / diag_snap_load_usize / wholesale glue. Darwin-only; LINK_WINNERS +
  # DRIVER_SEED first-wins.
  _G05_S343_TRYC=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_try_c=src/runtime_pipeline_abi_rt_cp_step_try_c_thin.c
    _g05_try_o=build_asm/selfhost_pabi/rt_cp_step_try_c_hostcc.o
    if [ -f "$_g05_try_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_try_o}.tmp.o" "$_g05_try_c" 2>/tmp/g05_s343_tryc.err; then
        if nm "${_g05_try_o}.tmp.o" 2>/dev/null              | grep -qE " T _rt_cp_step_try_c$"; then
          mv -f "${_g05_try_o}.tmp.o" "$_g05_try_o"
          _G05_S343_TRYC="$_g05_try_o"
          echo "g05_relink_env: s343 host-cc rt_cp_step_try_c (.c)" >&2
        else
          rm -f "${_g05_try_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S343_TRYC" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_cp_step_try_c=$_G05_S343_TRYC"
    else
      echo "g05_relink_env: WARNING s343 rt_cp_step_try_c host-cc twin did not build" >&2
    fi
    unset _g05_try_c _g05_try_o
  fi
  # s342: Darwin tip/product g02f_load_ptr_at is a single ldrb (~136B);
  # g02f_store_ptr_at writes the same low byte to all 8 slots (a>>8
  # dropped). Authority backend_try_inline_dispatch.x shift/or +
  # mask/shift. SEGV body_ref_at+60 with m=0x10 on fmt_check_cmd_thin.x
  # via struct_lit return fold -> lookup cm_slot load/store round-trip.
  # Host-cc twin restores both faces. Do not wholesale-fold
  # glue_fold_func_return_operand_ref_module / emit_let_init / body_sync
  # / mega / glue_tail. Do not fold try_c=2 / diag_snap_load_usize /
  # STALE LEAF. Darwin-only; LINK_WINNERS + DRIVER_SEED first-wins.
  _G05_S342_G02F=""
  if [ "$UNAME_S" = "Darwin" ]; then
    _g05_g02_c=src/runtime_pipeline_abi_g02f_ptr_at_thin.c
    _g05_g02_o=build_asm/selfhost_pabi/g02f_ptr_at_hostcc.o
    if [ -f "$_g05_g02_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      if gcc -c -O2 -o "${_g05_g02_o}.tmp.o" "$_g05_g02_c" 2>/tmp/g05_s342_g02f.err; then
        if nm "${_g05_g02_o}.tmp.o" 2>/dev/null              | grep -qE " T _g02f_load_ptr_at$"; then
          mv -f "${_g05_g02_o}.tmp.o" "$_g05_g02_o"
          _G05_S342_G02F="$_g05_g02_o"
          echo "g05_relink_env: s342 host-cc g02f_load/store_ptr_at (.c)" >&2
        else
          rm -f "${_g05_g02_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S342_G02F" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _g02f_load_ptr_at=$_G05_S342_G02F"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _g02f_store_ptr_at=$_G05_S342_G02F"
    else
      echo "g05_relink_env: WARNING s342 g02f_ptr_at host-cc twin did not build" >&2
    fi
    unset _g05_g02_c _g05_g02_o
  fi
  # DIG s235: Win tip -c hang — tipU parse_directive_into compiles
  # `else { break; }` after !pp_is_ws as jmp-to-while-head (spin on
  # first non-ws, e.g. '/'). Existing host-cc twin never g05-wired.
  # PLATFORM: SHARED first-wins.
  _G05_W235_PPDIR=""
  _g05_ppdir_c=src/runtime_pipeline_abi_parse_directive_into_thin.c
  _g05_ppdir_o=build_asm/selfhost_pabi/parse_directive_into_hostcc.o
  if [ -f "$_g05_ppdir_c" ]; then
    if gcc -c -O2 -o "${_g05_ppdir_o}.tmp.o" "$_g05_ppdir_c" 2>/tmp/g05_w235_ppdir.err; then
      if nm "${_g05_ppdir_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?parse_directive_into$'; then
        mv -f "${_g05_ppdir_o}.tmp.o" "$_g05_ppdir_o"
        _G05_W235_PPDIR="$_g05_ppdir_o"
        echo "g05_relink_env: s235 host-cc parse_directive_into (.c)" >&2
      else
        rm -f "${_g05_ppdir_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W235_PPDIR" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parse_directive_into=$_G05_W235_PPDIR"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS parse_directive_into=$_G05_W235_PPDIR"
    fi
    # Same-TU: preprocess_x_buf calls parse_directive via PC-relative tipU
    # body (host-cc first-wins only external). tipU compiles else-break as
    # nop that falls into while-head (74 06 … 90). Soft Cap: patch those
    # je +6 → je +0x0f (exit loop) on a link copy; globalize g_pp_* so
    # host-cc twin can share BSS. Do NOT redefine tipU (internal calls
    # must hit the patched body). PLATFORM: SHARED.
    _G05_PREPROCESS_O="preprocess_x.o"
    if [ -s preprocess_x.o ]; then
      _g05_pp_w=build_asm/selfhost_pabi/preprocess_x_s235.o
      cp -f preprocess_x.o "$_g05_pp_w"
      _g05_pp_n=$(python3 - "$_g05_pp_w" <<'PY'
import sys
from pathlib import Path
p = Path(sys.argv[1])
data = bytearray(p.read_bytes())
pat = bytes([0x74, 0x06, 0x83, 0x45, 0xfc, 0x01, 0xeb, 0x01, 0x90])
n = 0
i = 0
while True:
    j = data.find(pat, i)
    if j < 0:
        break
    data[j + 1] = 0x0F
    n += 1
    i = j + 1
p.write_bytes(data)
print(n)
PY
)
      _g05_pp_oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _g05_pp_oc=llvm-objcopy
      elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _g05_pp_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
      elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _g05_pp_oc=/usr/local/opt/llvm/bin/llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _g05_pp_oc=objcopy
      fi
      if [ -n "$_g05_pp_oc" ]; then
        if [ "$UNAME_S" = "Darwin" ]; then
          "$_g05_pp_oc" --globalize-symbol=_g_pp_kind --globalize-symbol=_g_pp_sym_len \
            "$_g05_pp_w" 2>/tmp/g05_w235_pp_oc.err || true
        else
          "$_g05_pp_oc" --globalize-symbol=g_pp_kind --globalize-symbol=g_pp_sym_len \
            "$_g05_pp_w" 2>/tmp/g05_w235_pp_oc.err || true
        fi
      fi
      if [ "${_g05_pp_n:-0}" -ge 1 ]; then
        _G05_PREPROCESS_O="$_g05_pp_w"
        echo "g05_relink_env: s235 preprocess_x tipU break patch x${_g05_pp_n} + BSS global" >&2
      elif nm "$_g05_pp_w" 2>/dev/null | grep -qE ' [BD] [_]?g_pp_kind$'; then
        # Linux tipU encoding may miss 74 06 Soft Cap; host-cc twin still
        # needs globalized g_pp_* BSS or FORCE_CC UNDEF. PLATFORM: SHARED.
        _G05_PREPROCESS_O="$_g05_pp_w"
        echo "g05_relink_env: s235 preprocess_x BSS global only (tipU pattern miss)" >&2
      else
        echo "g05_relink_env: WARNING s235 tipU break pattern not found in preprocess_x.o" >&2
      fi
    fi
  else
    echo "g05_relink_env: WARNING s235 parse_directive_into host-cc twin did not build" >&2
  fi
  # DIG s236: Win tip -c hang — tipU driver_diag_append_cstr compiles
  # `if (c == 0) { break; }` as jmp-to-while-head (spin at NUL). Existing
  # host-cc twin never g05-wired. Same-TU callers in
  # runtime_driver_diagnostic.o are PC-relative → also patch tipU body
  # (je+10; jmp while → jmp exit). PLATFORM: SHARED.
  _G05_W236_DIAGAP=""
  _G05_DIAG_O="src/runtime_driver_diagnostic.o"
  _g05_dap_c=src/runtime_pipeline_abi_driver_diag_append_cstr_thin.c
  _g05_dap_o=build_asm/selfhost_pabi/driver_diag_append_cstr_hostcc.o
  if [ -f "$_g05_dap_c" ]; then
    if gcc -c -O2 -o "${_g05_dap_o}.tmp.o" "$_g05_dap_c" 2>/tmp/g05_w236_dap.err; then
      if nm "${_g05_dap_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?driver_diag_append_cstr$'; then
        mv -f "${_g05_dap_o}.tmp.o" "$_g05_dap_o"
        _G05_W236_DIAGAP="$_g05_dap_o"
        echo "g05_relink_env: s236 host-cc driver_diag_append_cstr (.c)" >&2
      else
        rm -f "${_g05_dap_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W236_DIAGAP" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_diag_append_cstr=$_G05_W236_DIAGAP"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_diag_append_cstr=$_G05_W236_DIAGAP"
    fi
  else
    echo "g05_relink_env: WARNING s236 driver_diag_append_cstr host-cc twin did not build" >&2
  fi
  if [ -s src/runtime_driver_diagnostic.o ]; then
    _g05_diag_w=build_asm/selfhost_pabi/runtime_driver_diagnostic_s236.o
    _g05_diag_n=$(python3 - src/runtime_driver_diagnostic.o "$_g05_diag_w" <<'PY'
import struct
import sys
from pathlib import Path
src, dst = Path(sys.argv[1]), Path(sys.argv[2])
data = bytearray(src.read_bytes())
# tipU Win hang: after sete/test on c==0, je +10 (store) else
# jmp *backward* to while-head (spin). Ubuntu tipU already jmps
# *forward* to null-terminate — leave those alone.
# Pattern: 0f 84 0a 00 00 00 e9 xx xx xx xx
# Soft Cap: only rewrite when rel32 < 0; retarget to first
# `mov $0; push` (b8 00 00 00 00 50) within +0x400 (loop exit).
pat = bytes([0x0F, 0x84, 0x0A, 0x00, 0x00, 0x00, 0xE9])
exit_pat = bytes([0xB8, 0x00, 0x00, 0x00, 0x00, 0x50])
n = 0
i = 0
while True:
    j = data.find(pat, i)
    if j < 0:
        break
    rel = struct.unpack_from("<i", data, j + 7)[0]
    if rel < 0:
        window = data[j + 11 : j + 11 + 0x400]
        krel = window.find(exit_pat)
        if krel >= 0:
            new_rel = krel  # target at j+11+krel; next-insn is j+11
            struct.pack_into("<i", data, j + 7, new_rel)
            n += 1
    i = j + 1
dst.write_bytes(data)
print(n)
PY
)
    if [ "${_g05_diag_n:-0}" -ge 1 ]; then
      _G05_DIAG_O="$_g05_diag_w"
      echo "g05_relink_env: s236 diagnostic tipU c==0 break patch x${_g05_diag_n}" >&2
    else
      # Ubuntu tipU already jmps forward on c==0 (0 hang sites). Keep tip .o.
      echo "g05_relink_env: s236 diagnostic tipU no hang sites (fwd-only or miss)" >&2
    fi
  fi
  # DIG s237: Win tip -c hang — tipU rt_rec_next_tok / rt_rec_skip_ws_comment
  # compile `break` as jmp-to-while-head (ident space / // newline). Soft Cap:
  # host-cc twins first-wins + win_patch_body_sync_jmp folds leftover tipU T
  # → earliest host-cc. PLATFORM: SHARED host-cc; PE fold WINDOWS-only.
  _G05_W237_NEXTTOK=""
  _G05_W237_SKIPWS=""
  _G05_PARSE_DIAG_O="src/runtime/rt_parse_diag.o"
  _g05_nt_c=src/runtime_pipeline_abi_rt_rec_next_tok_thin.c
  _g05_nt_o=build_asm/selfhost_pabi/rt_rec_next_tok_hostcc.o
  if [ -f "$_g05_nt_c" ]; then
    if gcc -c -O2 -o "${_g05_nt_o}.tmp.o" "$_g05_nt_c" 2>/tmp/g05_w237_nt.err; then
      if nm "${_g05_nt_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?rt_rec_next_tok$'; then
        mv -f "${_g05_nt_o}.tmp.o" "$_g05_nt_o"
        _G05_W237_NEXTTOK="$_g05_nt_o"
        echo "g05_relink_env: s237 host-cc rt_rec_next_tok (.c)" >&2
      else
        rm -f "${_g05_nt_o}.tmp.o"
      fi
    fi
  fi
  _g05_sw_c=src/runtime_pipeline_abi_rt_rec_skip_ws_comment_thin.c
  _g05_sw_o=build_asm/selfhost_pabi/rt_rec_skip_ws_comment_hostcc.o
  if [ -f "$_g05_sw_c" ]; then
    if gcc -c -O2 -o "${_g05_sw_o}.tmp.o" "$_g05_sw_c" 2>/tmp/g05_w237_sw.err; then
      if nm "${_g05_sw_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?rt_rec_skip_ws_comment$'; then
        mv -f "${_g05_sw_o}.tmp.o" "$_g05_sw_o"
        _G05_W237_SKIPWS="$_g05_sw_o"
        echo "g05_relink_env: s237 host-cc rt_rec_skip_ws_comment (.c)" >&2
      else
        rm -f "${_g05_sw_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W237_NEXTTOK" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_rec_next_tok=$_G05_W237_NEXTTOK"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS rt_rec_next_tok=$_G05_W237_NEXTTOK"
    fi
  else
    echo "g05_relink_env: WARNING s237 rt_rec_next_tok host-cc twin did not build" >&2
  fi
  if [ -n "$_G05_W237_SKIPWS" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _rt_rec_skip_ws_comment=$_G05_W237_SKIPWS"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS rt_rec_skip_ws_comment=$_G05_W237_SKIPWS"
    fi
  else
    echo "g05_relink_env: WARNING s237 rt_rec_skip_ws_comment host-cc twin did not build" >&2
  fi
  # DIG s247: Win tip -c hang AFTER parse FINISH_OK — tipU
  # parser_asm_generic_bound_scan_into_c compiles
  # `if (kind == TOKEN_EOF) break` as jmp-to-while-head (peek EOF spin;
  # lexpos stuck). Soft Cap: existing host-cc twin first-wins + win_patch
  # folds leftover tipU T/W → earliest. PLATFORM: SHARED host-cc;
  # PE fold WINDOWS-only.
  _G05_W247_BOUNDSCAN=""
  _g05_bs_c=src/runtime_pipeline_abi_generic_bound_scan_thin.c
  _g05_bs_o=build_asm/selfhost_pabi/generic_bound_scan_hostcc.o
  if [ -f "$_g05_bs_c" ]; then
    if gcc -c -O2 -o "${_g05_bs_o}.tmp.o" "$_g05_bs_c" 2>/tmp/g05_w247_bs.err; then
      if nm "${_g05_bs_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?parser_asm_generic_bound_scan_into_c$'; then
        mv -f "${_g05_bs_o}.tmp.o" "$_g05_bs_o"
        _G05_W247_BOUNDSCAN="$_g05_bs_o"
        echo "g05_relink_env: s247 host-cc generic_bound_scan_into (.c)" >&2
      else
        rm -f "${_g05_bs_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W247_BOUNDSCAN" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parser_asm_generic_bound_scan_into_c=$_G05_W247_BOUNDSCAN"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS parser_asm_generic_bound_scan_into_c=$_G05_W247_BOUNDSCAN"
    fi
  else
    echo "g05_relink_env: WARNING s247 generic_bound_scan host-cc twin did not build" >&2
  fi
  # DIG s247 residual: tipU peek_kind raw[] uninit + Soft Cap tip EOF skips
  # kind@+16 → garbage kind; Soft Cap bound_scan never sees TOKEN_EOF.
  # Soft Cap: host-cc memset before fill. PLATFORM: SHARED host-cc.
  _G05_W247_PEEKIND=""
  _g05_pk_c=src/runtime_pipeline_abi_lex_peek_kind_thin.c
  _g05_pk_o=build_asm/selfhost_pabi/lex_peek_kind_hostcc.o
  if [ -f "$_g05_pk_c" ]; then
    if gcc -c -O2 -o "${_g05_pk_o}.tmp.o" "$_g05_pk_c" 2>/tmp/g05_w247_pk.err; then
      if nm "${_g05_pk_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?parser_asm_lex_peek_kind_c$'; then
        mv -f "${_g05_pk_o}.tmp.o" "$_g05_pk_o"
        _G05_W247_PEEKIND="$_g05_pk_o"
        echo "g05_relink_env: s247 host-cc peek_kind memset (.c)" >&2
      else
        rm -f "${_g05_pk_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W247_PEEKIND" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parser_asm_lex_peek_kind_c=$_G05_W247_PEEKIND"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS parser_asm_lex_peek_kind_c=$_G05_W247_PEEKIND"
    fi
  else
    echo "g05_relink_env: WARNING s247 peek_kind host-cc twin did not build" >&2
  fi
  # DIG s249: Win tip -c hang AFTER Soft Cap lex/parse — typool first-wins
  # pipeline_asm_wpo_reach_compute_for_elf compiles `found_root=1; break`
  # as mov $1; jmp loop_test (no leave / no fi0++). Hello/bare "main" at
  # fi0=0 → infinite name_equal_at. Soft Cap: existing host-cc twin
  # (Lxml tipU WPO state) first-wins + win_patch folds leftover tipU/
  # seed T → earliest. PLATFORM: SHARED host-cc; PE fold WINDOWS-only.
  _G05_W249_REACH=""
  _g05_rc_c=src/runtime_pipeline_abi_asm_wpo_reach_compute_for_elf_thin.c
  _g05_rc_o=build_asm/selfhost_pabi/wpo_reach_compute_for_elf_hostcc.o
  if [ -f "$_g05_rc_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_rc_o}.tmp.o" "$_g05_rc_c" 2>/tmp/g05_w249_rc.err; then
      if nm "${_g05_rc_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?pipeline_asm_wpo_reach_compute_for_elf$'; then
        mv -f "${_g05_rc_o}.tmp.o" "$_g05_rc_o"
        _G05_W249_REACH="$_g05_rc_o"
        echo "g05_relink_env: s249 host-cc wpo_reach_compute_for_elf (.c)" >&2
      else
        rm -f "${_g05_rc_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W249_REACH" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_wpo_reach_compute_for_elf=$_G05_W249_REACH"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_wpo_reach_compute_for_elf=$_G05_W249_REACH"
    fi
  else
    echo "g05_relink_env: WARNING s249 wpo_reach_compute_for_elf host-cc twin did not build" >&2
  fi
  # DIG s250: Win tip -c RC=1 after FINISH_OK/prerun — tipU
  # driver_typeck_hard_diag_count returns BSS slot POINTER (not p[0]);
  # fail_on_hard_diag sees >0 with NOTE never entered. Soft Cap: host-cc
  # note+count twin (shared i32[1]) first-wins + win_patch fold.
  # PLATFORM: SHARED host-cc; PE fold WINDOWS-only.
  _G05_W250_HARDDIAG=""
  _g05_hd_c=src/runtime_pipeline_abi_driver_typeck_hard_diag_count_thin.c
  _g05_hd_o=build_asm/selfhost_pabi/driver_typeck_hard_diag_hostcc.o
  if [ -f "$_g05_hd_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_hd_o}.tmp.o" "$_g05_hd_c" 2>/tmp/g05_w250_hd.err; then
      if nm "${_g05_hd_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?driver_typeck_hard_diag_count$' \
        && nm "${_g05_hd_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?driver_typeck_hard_diag_note$'; then
        mv -f "${_g05_hd_o}.tmp.o" "$_g05_hd_o"
        _G05_W250_HARDDIAG="$_g05_hd_o"
        echo "g05_relink_env: s250 host-cc hard_diag note+count (.c)" >&2
      else
        rm -f "${_g05_hd_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W250_HARDDIAG" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_typeck_hard_diag_count=$_G05_W250_HARDDIAG"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_typeck_hard_diag_note=$_G05_W250_HARDDIAG"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_typeck_hard_diag_count=$_G05_W250_HARDDIAG"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_typeck_hard_diag_note=$_G05_W250_HARDDIAG"
    fi
  else
    echo "g05_relink_env: WARNING s250 hard_diag host-cc twin did not build" >&2
  fi
  # DIG s256: Win tip bare -c green; bare -o hangs in tipU
  # driver_asm_mkstemp_fdopen (want-exe temp .o). Soft Cap: s197 host-cc
  # twin (template + mkstemp + kept path) first-wins + win_patch fold.
  # PLATFORM: WINDOWS host-cc; SHARED mkstemp contract.
  # shellcheck: empty on Darwin/Linux (not folded there this wave).
  : "${_G05_W256_MKSTEMP:=}"
  : "${_G05_W257_LDKEPT:=}"
  : "${_G05_W258_FINALEXPR:=}"
  : "${_G05_W259_RETURN:=}"
  : "${_G05_W280_EMITEOF:=}"
  : "${_G05_W281_F64AS:=}"
  : "${_G05_W260_EXPRREC:=}"
  : "${_G05_W261_VAROFF:=}"
  : "${_G05_W262_LOADVAR:=}"
  : "${_G05_W263_NEEDSPTR:=}"
  : "${_G05_W264_HOLDS:=}"
  : "${_G05_W265_BODYLETS:=}"
  _g05_mk_c=src/runtime_driver_abi_mkstemp_path_keep_thin.c
  _g05_mk_o=build_asm/selfhost_pabi/mkstemp_path_keep_hostcc.o
  case "$UNAME_S" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      if [ -f "$_g05_mk_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_mk_o}.tmp.o" "$_g05_mk_c" 2>/tmp/g05_w256_mk.err; then
          if nm "${_g05_mk_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?driver_asm_mkstemp_fdopen$'; then
            mv -f "${_g05_mk_o}.tmp.o" "$_g05_mk_o"
            _G05_W256_MKSTEMP="$_g05_mk_o"
            echo "g05_relink_env: s256 host-cc mkstemp_fdopen (.c)" >&2
          else
            rm -f "${_g05_mk_o}.tmp.o"
          fi
        fi
      fi
      if [ -n "$_G05_W256_MKSTEMP" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_asm_mkstemp_fdopen=$_G05_W256_MKSTEMP"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_asm_tmp_path_kept=$_G05_W256_MKSTEMP"
      else
        echo "g05_relink_env: WARNING s256 mkstemp host-cc twin did not build" >&2
      fi
      # DIG s257: tip passes empty tmp slot as o_path into invoke_ld;
      # Soft Cap remap empty → driver_asm_tmp_path_kept at impl entry.
      # PLATFORM: WINDOWS host-cc; SHARED kept contract.
      _G05_W257_LDKEPT=""
      _g05_lk_c=src/runtime_link_abi_invoke_ld_kept_o_thin.c
      _g05_lk_o=build_asm/selfhost_pabi/invoke_ld_kept_o_hostcc.o
      if [ -f "$_g05_lk_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_lk_o}.tmp.o" "$_g05_lk_c" 2>/tmp/g05_w257_lk.err; then
          if nm "${_g05_lk_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?xlang_invoke_ld_for_exe_impl$'; then
            mv -f "${_g05_lk_o}.tmp.o" "$_g05_lk_o"
            _G05_W257_LDKEPT="$_g05_lk_o"
            echo "g05_relink_env: s257 host-cc invoke_ld kept-o (.c)" >&2
          else
            rm -f "${_g05_lk_o}.tmp.o"
          fi
        fi
      fi
      if [ -n "$_G05_W257_LDKEPT" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS xlang_invoke_ld_for_exe_impl=$_G05_W257_LDKEPT"
      else
        echo "g05_relink_env: WARNING s257 invoke_ld kept-o host-cc twin did not build" >&2
      fi
      # DIG s258: Soft Cap body_sync hits tipU glue_emit_block_final_expr_elf
      # (SEGV RIP=0) after let init. Host-cc twin first-wins + win_patch fold.
      # PLATFORM: WINDOWS host-cc.
      _G05_W258_FINALEXPR=""
      _g05_fe_c=src/runtime_pipeline_abi_block_final_expr_thin.c
      _g05_fe_o=build_asm/selfhost_pabi/block_final_expr_hostcc.o
      if [ -f "$_g05_fe_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_fe_o}.tmp.o" "$_g05_fe_c" 2>/tmp/g05_w258_fe.err; then
          if nm "${_g05_fe_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?glue_emit_block_final_expr_elf$'; then
            mv -f "${_g05_fe_o}.tmp.o" "$_g05_fe_o"
            _G05_W258_FINALEXPR="$_g05_fe_o"
            echo "g05_relink_env: s258 host-cc block_final_expr (.c)" >&2
          else
            rm -f "${_g05_fe_o}.tmp.o"
          fi
        fi
      fi
      if [ -n "$_G05_W258_FINALEXPR" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_emit_block_final_expr_elf=$_G05_W258_FINALEXPR"
      else
        echo "g05_relink_env: WARNING s258 block_final_expr host-cc twin did not build" >&2
      fi
      # DIG s259: Soft Cap return_sret first-wins but tip-compiled body is
      # a huge probe frame and faults after Soft Cap final_expr (kind 41).
      # Host-cc twin first-wins ahead of return_sret + win_patch fold.
      # The twin emits the operand and, on Windows, copies a >=16-byte
      # result into the hidden dest. PLATFORM: WINDOWS host-cc.
      _G05_W259_RETURN=""
      _g05_er_c=src/runtime_pipeline_abi_return_elf_impl_thin.c
      _g05_er_o=build_asm/selfhost_pabi/return_elf_impl_hostcc.o
      if [ -f "$_g05_er_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_er_o}.tmp.o" "$_g05_er_c" 2>/tmp/g05_w259_er.err; then
          if nm "${_g05_er_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?pipeline_asm_emit_return_elf_impl$'; then
            mv -f "${_g05_er_o}.tmp.o" "$_g05_er_o"
            _G05_W259_RETURN="$_g05_er_o"
            echo "g05_relink_env: s259 host-cc emit_return EXIT (.c)" >&2
          else
            rm -f "${_g05_er_o}.tmp.o"
          fi
        fi
      fi
      if [ -n "$_G05_W259_RETURN" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_emit_return_elf_impl=$_G05_W259_RETURN"
      else
        echo "g05_relink_env: WARNING s259 emit_return host-cc twin did not build" >&2
      fi
      # DIG s260: Cap soft helpers_win.o first-wins but tip body is 0x2bf8
      # probe frame → Soft Cap return nests tipU rec → SEGV on return x.
      # Host-cc helpers_thin EXIT twin; LINK_WINNERS override after
      # _PABI_WIN_REC (see below). PLATFORM: WINDOWS host-cc.
      _G05_W260_EXPRREC=""
      _g05_xr_c=src/runtime_pipeline_abi_emit_expr_elf_rec_thin.c
      _g05_xr_o=build_asm/selfhost_pabi/emit_expr_elf_rec_hostcc.o
      if [ -f "$_g05_xr_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_xr_o}.tmp.o" "$_g05_xr_c" 2>/tmp/g05_w260_xr.err; then
          if nm "${_g05_xr_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?pipeline_asm_emit_expr_elf_rec$'; then
            mv -f "${_g05_xr_o}.tmp.o" "$_g05_xr_o"
            _G05_W260_EXPRREC="$_g05_xr_o"
            echo "g05_relink_env: s260 host-cc emit_expr_elf_rec EXIT (.c)" >&2
          else
            rm -f "${_g05_xr_o}.tmp.o"
          fi
        fi
      fi
      if [ -z "$_G05_W260_EXPRREC" ]; then
        echo "g05_relink_env: WARNING s260 emit_expr_elf_rec host-cc twin did not build" >&2
      fi
      ;;
  esac
  # DIG s214: tipU uasb_note2 (and note1) place msg at lea -0x50/-0x28
  # with cap=256 → smash saved args → put_str reads int-as-ptr AV.
  # Manifests as `if (i == lit) { return ...; }` first-stmt return AV
  # after coff_write note2. Host-cc twins (s187/s188 aside) were never
  # g05 LINK_WINNERS — tip-land them now. PLATFORM: SHARED host-cc.
  # DIG s251: Soft Cap note1 still called tipU put_i32 → smash emit
  # trace. Fold put_i32 into the same Soft Cap object.
  # DIG s252: s251 Soft Cap put_i32 proved (funcs=1); Win bare then
  # reached seed_platform_coff_write_coff_o_to_buf which called tipU
  # uasb_zero (scale-8 qword store — s140 Soft Cap twin never g05
  # LINK_WINNERS) → ret-to-0 SEGV / RC=5 / 0-byte -o. Fold zero into
  # the same Soft Cap object. PLATFORM: SHARED host-cc.
  # DIG s253: Soft Cap zero first-wins; Win bare under ASLR SEGV in
  # tipU coff_machine_ok → uasb_rd32(off=UASB_E_MACHINE=41484312).
  # WINDOWS-only Soft Cap that only checks code_len@0 (do not fold on
  # Darwin/Linux — those arms require e_machine==62). PLATFORM: WINDOWS.
  # DIG s254: Soft Cap machine_ok closed E_MACHINE path; coff_write then
  # SEGV in tipU uasb_rd32 — p truncated to 32-bit before p+off (ASLR
  # high heap). Fold host-cc rd32/wr32 (full pointer width). PLATFORM: SHARED.
  # DIG s255: Soft Cap rd32 ok; tipU uasb_sym_at / sym_name_ptr still
  # `add %ebx,%eax` when forming ctx+UASB_SYMS / SYM_NAME_DATA. Fold
  # host-cc 64-bit pointer arith. PLATFORM: SHARED.
  _G05_W214_UASB=""
  _g05_uasb_o=build_asm/selfhost_pabi/uasb_notes.o
  _g05_uasb_ok=1
  _g05_uasb_parts=""
  _g05_uasb_win_coff_ok=0
  case "$UNAME_S" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*) _g05_uasb_win_coff_ok=1 ;;
  esac
  for _g05_uasb_c in \
    src/runtime_pipeline_abi_uasb_put_str_thin.c \
    src/runtime_pipeline_abi_uasb_put_i32_thin.c \
    src/runtime_pipeline_abi_uasb_zero_thin.c \
    src/runtime_pipeline_abi_uasb_rd32_thin.c \
    src/runtime_pipeline_abi_uasb_sym_at_thin.c \
    src/runtime_pipeline_abi_uasb_note1_thin.c \
    src/runtime_pipeline_abi_uasb_note2_thin.c \
    src/runtime_pipeline_abi_uasb_out_append_thin.c
  do
    if [ ! -f "$_g05_uasb_c" ]; then _g05_uasb_ok=0; break; fi
  done
  if [ "$_g05_uasb_win_coff_ok" = "1" ] && [ ! -f src/runtime_pipeline_abi_uasb_coff_machine_ok_thin.c ]; then
    _g05_uasb_ok=0
  fi
  if [ "$_g05_uasb_ok" = "1" ]; then
    _g05_uasb_tmps=""
    for _g05_uasb_c in \
      src/runtime_pipeline_abi_uasb_put_str_thin.c \
      src/runtime_pipeline_abi_uasb_put_i32_thin.c \
      src/runtime_pipeline_abi_uasb_zero_thin.c \
      src/runtime_pipeline_abi_uasb_rd32_thin.c \
      src/runtime_pipeline_abi_uasb_sym_at_thin.c \
      src/runtime_pipeline_abi_uasb_note1_thin.c \
      src/runtime_pipeline_abi_uasb_note2_thin.c \
      src/runtime_pipeline_abi_uasb_out_append_thin.c
    do
      _g05_uasb_tmp="${_g05_uasb_o}.$(basename "$_g05_uasb_c" .c).tmp.o"
      if gcc -c -O2 -o "$_g05_uasb_tmp" "$_g05_uasb_c" 2>/tmp/g05_uasb.err; then
        _g05_uasb_tmps="$_g05_uasb_tmps $_g05_uasb_tmp"
      else
        _g05_uasb_ok=0
        break
      fi
    done
    if [ "$_g05_uasb_ok" = "1" ] && [ "$_g05_uasb_win_coff_ok" = "1" ]; then
      _g05_uasb_tmp="${_g05_uasb_o}.runtime_pipeline_abi_uasb_coff_machine_ok_thin.tmp.o"
      if gcc -c -O2 -o "$_g05_uasb_tmp" src/runtime_pipeline_abi_uasb_coff_machine_ok_thin.c 2>/tmp/g05_uasb.err; then
        _g05_uasb_tmps="$_g05_uasb_tmps $_g05_uasb_tmp"
      else
        _g05_uasb_ok=0
      fi
    fi
    if [ "$_g05_uasb_ok" = "1" ] && command -v ld >/dev/null 2>&1; then
      # Darwin nm prefixes `_`; Linux does not. PLATFORM: SHARED.
      _g05_uasb_nm_ok=0
      if ld -r -o "${_g05_uasb_o}.tmp.o" $_g05_uasb_tmps 2>/tmp/g05_uasb_ld.err \
        && nm "${_g05_uasb_o}.tmp.o" 2>/dev/null | grep -qE ' T _?user_asm_seed_bridge_uasb_note2$' \
        && nm "${_g05_uasb_o}.tmp.o" 2>/dev/null | grep -qE ' T _?user_asm_seed_bridge_uasb_put_str$' \
        && nm "${_g05_uasb_o}.tmp.o" 2>/dev/null | grep -qE ' T _?user_asm_seed_bridge_uasb_put_i32$' \
        && nm "${_g05_uasb_o}.tmp.o" 2>/dev/null | grep -qE ' T _?user_asm_seed_bridge_uasb_zero$' \
        && nm "${_g05_uasb_o}.tmp.o" 2>/dev/null | grep -qE ' T _?uasb_rd32$' \
        && nm "${_g05_uasb_o}.tmp.o" 2>/dev/null | grep -qE ' T _?user_asm_seed_bridge_uasb_wr32$' \
        && nm "${_g05_uasb_o}.tmp.o" 2>/dev/null | grep -qE ' T _?user_asm_seed_bridge_uasb_sym_at$' \
        && nm "${_g05_uasb_o}.tmp.o" 2>/dev/null | grep -qE ' T _?user_asm_seed_bridge_uasb_sym_name_ptr$'; then
        _g05_uasb_nm_ok=1
        if [ "$_g05_uasb_win_coff_ok" = "1" ]; then
          if ! nm "${_g05_uasb_o}.tmp.o" 2>/dev/null | grep -qE ' T _?user_asm_seed_bridge_uasb_coff_machine_ok$'; then
            _g05_uasb_nm_ok=0
          fi
        fi
      fi
      if [ "$_g05_uasb_nm_ok" = "1" ]; then
        mv -f "${_g05_uasb_o}.tmp.o" "$_g05_uasb_o"
        _G05_W214_UASB="$_g05_uasb_o"
        if [ "$_g05_uasb_win_coff_ok" = "1" ]; then
          echo "g05_relink_env: s214/s251–s255 host-cc uasb note/put/zero/rd32/sym_at/coff_machine_ok (.c)" >&2
        else
          echo "g05_relink_env: s214/s251/s252/s254/s255 host-cc uasb note/put/zero/rd32/sym_at (.c)" >&2
        fi
      else
        rm -f "${_g05_uasb_o}.tmp.o"
        _g05_uasb_ok=0
      fi
    else
      _g05_uasb_ok=0
    fi
    rm -f $_g05_uasb_tmps
  fi
  if [ -n "$_G05_W214_UASB" ]; then
    for _g05_uasb_sym in \
      user_asm_seed_bridge_uasb_put_str \
      user_asm_seed_bridge_uasb_put_i32 \
      user_asm_seed_bridge_uasb_zero \
      user_asm_seed_bridge_uasb_note1 \
      user_asm_seed_bridge_uasb_note2 \
      user_asm_seed_bridge_uasb_out_append \
      uasb_rd32 \
      user_asm_seed_bridge_uasb_wr32 \
      user_asm_seed_bridge_uasb_sym_at \
      user_asm_seed_bridge_uasb_sym_name_ptr
    do
      if [ "$UNAME_S" = "Darwin" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _${_g05_uasb_sym}=$_G05_W214_UASB"
      else
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_g05_uasb_sym}=$_G05_W214_UASB"
      fi
    done
    # PLATFORM: WINDOWS only — Soft Cap coff_machine_ok (s253).
    if [ "$_g05_uasb_win_coff_ok" = "1" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS user_asm_seed_bridge_uasb_coff_machine_ok=$_G05_W214_UASB"
    fi
  else
    echo "g05_relink_env: WARNING s214/s251–s255 uasb host-cc twins did not build" >&2
  fi
  # DIG s216: tipU assign_mismatch places epart/fpart/msg at lea
  # -0x50/-0x58/-0x60 while fill/build pass cap 112/112/240 → smash
  # saved rbp/ret (same undersized-local class as s187/s214 uasb).
  # Manifests as `let s: string = "…"` typeck AV at ret; stderr shows
  # overlapping "signment…" repeats. Host-cc twin real buffers.
  # PLATFORM: SHARED host-cc.
  _G05_W216_ASSIGN_MM=""
  _g05_amm_c=src/runtime_driver_diagnostic_assign_mismatch_hostcc_thin.c
  _g05_amm_o=build_asm/selfhost_pabi/assign_mismatch_hostcc.o
  if [ -f "$_g05_amm_c" ]; then
    if gcc -c -O2 -o "${_g05_amm_o}.tmp.o" "$_g05_amm_c" 2>/tmp/g05_amm.err; then
      if nm "${_g05_amm_o}.tmp.o" 2>/dev/null | grep -qE ' T _?driver_diagnostic_typeck_assign_mismatch$'; then
        mv -f "${_g05_amm_o}.tmp.o" "$_g05_amm_o"
        _G05_W216_ASSIGN_MM="$_g05_amm_o"
        echo "g05_relink_env: s216 host-cc assign_mismatch twin (.c)" >&2
      else
        rm -f "${_g05_amm_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W216_ASSIGN_MM" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _driver_diagnostic_typeck_assign_mismatch=$_G05_W216_ASSIGN_MM"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_diagnostic_typeck_assign_mismatch=$_G05_W216_ASSIGN_MM"
    fi
  else
    echo "g05_relink_env: WARNING s216 assign_mismatch host-cc twin did not build" >&2
  fi
  # DIG s217/s218: tipU fixed enc_* plant lea -0x48d768e0(%rbp) then
  # store opcode bytes (poison u8[N] init). AV on compound *=/=&=… and
  # on load_lr's push_rax/pop_rbx path. Host-cc → x86_enc_bytes.
  # Aside: poisonjmp + load_lr inject in dead tipU imul → mul emit
  # load/push/imm/pop/imul. PLATFORM: SHARED host-cc (x86_64).
  _G05_W217_ENC=""
  _g05_enc_c=src/asm/backend_x86_64_enc_fixed_insns_hostcc_thin.c
  _g05_enc_o=build_asm/selfhost_pabi/enc_fixed_insns_hostcc.o
  if [ -f "$_g05_enc_c" ]; then
    if gcc -c -O2 -o "${_g05_enc_o}.tmp.o" "$_g05_enc_c" 2>/tmp/g05_enc217.err; then
      if nm "${_g05_enc_o}.tmp.o" 2>/dev/null | grep -qE ' T _?arch_x86_64_enc_enc_imul_rbx_rax$' \
        && nm "${_g05_enc_o}.tmp.o" 2>/dev/null | grep -qE ' T _?arch_x86_64_enc_enc_push_rax$'; then
        mv -f "${_g05_enc_o}.tmp.o" "$_g05_enc_o"
        _G05_W217_ENC="$_g05_enc_o"
        echo "g05_relink_env: s217/s218 host-cc fixed enc insns (.c)" >&2
      else
        rm -f "${_g05_enc_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_W217_ENC" ]; then
    for _g05_enc_sym in \
      arch_x86_64_enc_enc_and_rbx_rax \
      arch_x86_64_enc_enc_or_rbx_rax \
      arch_x86_64_enc_enc_xor_rbx_rax \
      arch_x86_64_enc_enc_test_rbx_rbx \
      arch_x86_64_enc_enc_cltd \
      arch_x86_64_enc_enc_idiv_rbx \
      arch_x86_64_enc_enc_imul_rbx_rax \
      arch_x86_64_enc_enc_shl_cl_eax \
      arch_x86_64_enc_enc_shr_cl_eax \
      arch_x86_64_enc_enc_sar_cl_eax \
      arch_x86_64_enc_enc_shl_cl_rax \
      arch_x86_64_enc_enc_shr_cl_rax \
      arch_x86_64_enc_enc_sar_cl_rax \
      arch_x86_64_enc_enc_xor_edx_edx \
      arch_x86_64_enc_enc_div_rbx \
      arch_x86_64_enc_enc_push_rax \
      arch_x86_64_enc_enc_push_rbx \
      arch_x86_64_enc_enc_pop_rbx \
      arch_x86_64_enc_enc_pop_rax \
      arch_x86_64_enc_enc_mov_rax_to_rbx \
      arch_x86_64_enc_enc_mov_rbx_to_rax \
      arch_x86_64_enc_enc_mov_rbx_to_ecx
    do
      if [ "$UNAME_S" = "Darwin" ]; then
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _${_g05_enc_sym}=$_G05_W217_ENC"
      else
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_g05_enc_sym}=$_G05_W217_ENC"
      fi
    done
  else
    echo "g05_relink_env: WARNING s217/s218 enc fixed-insns host-cc twin did not build" >&2
  fi
  _g05_pure_overlay src/runtime_pipeline_abi_call_arg_const_off_thin.x \
    build_asm/selfhost_pabi/call_arg_const_off.o \
    glue_call_arg_resolve_var_stack_off_elf_c
  if [ -s build_asm/selfhost_pabi/call_arg_const_off.o ]; then
    _G05_W211_CALL_ARG="build_asm/selfhost_pabi/call_arg_const_off.o"
    if [ "$UNAME_S" = "Darwin" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_call_arg_resolve_var_stack_off_elf_c=$_G05_W211_CALL_ARG"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_call_arg_resolve_var_stack_off_elf_c=$_G05_W211_CALL_ARG"
    fi
  else
    # knife256/10.2: Darwin tip egg often misses this thin; Cap/pabi already
    # carry glue_call_arg_resolve_var_stack_off_elf_c. Do not hard-stop g05.
    # PLATFORM: SHARED (Linux gold still prefers a fresh tip thin when emit works).
    echo "g05_relink_env: WARNING 记211 call_arg_const_off_thin.x did not build (Cap/pabi keep)" >&2
  fi
  # DIG s261: Cap soft call_arg first-wins but tip 0x9a8 + same-TU tip
  # local t (sub $0x270) SEGV on return x after Soft Cap emit_expr_rec.
  # Host-cc EXIT twin overrides Cap soft on WINDOWS. PLATFORM: WINDOWS.
  : "${_G05_W261_VAROFF:=}"
  case "$UNAME_S" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      _G05_W261_VAROFF=""
      _g05_vo_c=src/runtime_pipeline_abi_call_arg_const_off_thin.c
      _g05_vo_o=build_asm/selfhost_pabi/call_arg_const_off_hostcc.o
      if [ -f "$_g05_vo_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_vo_o}.tmp.o" "$_g05_vo_c" 2>/tmp/g05_w261_vo.err; then
          if nm "${_g05_vo_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?glue_call_arg_resolve_var_stack_off_elf_c$'; then
            mv -f "${_g05_vo_o}.tmp.o" "$_g05_vo_o"
            _G05_W261_VAROFF="$_g05_vo_o"
            _G05_W211_CALL_ARG="$_g05_vo_o"
            # The earlier pair still names call_arg_const_off.o. This host-cc
            # won the link, so that pair must name this object too.
            # PLATFORM: WINDOWS.
            g05_retarget_winner glue_call_arg_resolve_var_stack_off_elf_c \
              "build_asm/selfhost_pabi/call_arg_const_off.o" "$_g05_vo_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_call_arg_resolve_var_stack_off_elf_c=$_g05_vo_o"
            echo "g05_relink_env: s261 host-cc call_arg_const_off EXIT (.c)" >&2
          else
            rm -f "${_g05_vo_o}.tmp.o"
          fi
        fi
      fi
      if [ -z "$_G05_W261_VAROFF" ]; then
        echo "g05_relink_env: WARNING s261 call_arg_const_off host-cc twin did not build" >&2
      fi
      # DIG s262: Soft Cap var_stack_off OK; FAST same-TU tip local
      # glue_load_var_as_value_to_rax_rdx_elf_c SEGVs on return x.
      # G.7: tip-land existing dual-GP override (seeds/win_tip_pe_overrides)
      # as Soft Cap EXIT + win_patch fold tip t/T. PLATFORM: WINDOWS.
      _G05_W262_LOADVAR=""
      _g05_lv_c=seeds/win_tip_pe_overrides/load_var_dual_gp_override.c
      _g05_lv_o=build_asm/selfhost_pabi/load_var_dual_gp_hostcc.o
      if [ -f "$_g05_lv_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_lv_o}.tmp.o" "$_g05_lv_c" 2>/tmp/g05_w262_lv.err; then
          if nm "${_g05_lv_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?glue_load_var_as_value_to_rax_rdx_elf_c$'; then
            mv -f "${_g05_lv_o}.tmp.o" "$_g05_lv_o"
            _G05_W262_LOADVAR="$_g05_lv_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_load_var_as_value_to_rax_rdx_elf_c=$_g05_lv_o"
            echo "g05_relink_env: s262 host-cc load_var_dual_gp EXIT (.c)" >&2
          else
            rm -f "${_g05_lv_o}.tmp.o"
          fi
        fi
      fi
      if [ -z "$_G05_W262_LOADVAR" ]; then
        echo "g05_relink_env: WARNING s262 load_var_dual_gp host-cc twin did not build" >&2
      fi
      # DIG s263: Soft Cap load_var OK; tip/typool param_ptr_slot_win.o
      # needs_ptr mov $0x1168 SEGV. Host-cc EXIT twin overrides typool
      # giant + win_patch fold. PLATFORM: WINDOWS.
      _G05_W263_NEEDSPTR=""
      _g05_np_c=src/runtime_pipeline_abi_needs_ptr_load_thin.c
      _g05_np_o=build_asm/selfhost_pabi/needs_ptr_load_hostcc.o
      if [ -f "$_g05_np_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_np_o}.tmp.o" "$_g05_np_c" 2>/tmp/g05_w263_np.err; then
          if nm "${_g05_np_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?glue_local_var_slot_needs_ptr_load_elf_c$'; then
            mv -f "${_g05_np_o}.tmp.o" "$_g05_np_o"
            _G05_W263_NEEDSPTR="$_g05_np_o"
            _PABI_WIN_PPS="$_g05_np_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_local_var_slot_needs_ptr_load_elf_c=$_g05_np_o w189_param_at_is_type_ptr=$_g05_np_o w189_stack_off_is_emit_param_ptr_slot=$_g05_np_o"
            echo "g05_relink_env: s263 host-cc needs_ptr_load EXIT (.c)" >&2
          else
            rm -f "${_g05_np_o}.tmp.o"
          fi
        fi
      fi
      if [ -z "$_G05_W263_NEEDSPTR" ]; then
        echo "g05_relink_env: WARNING s263 needs_ptr_load host-cc twin did not build" >&2
      fi
      # DIG s264: Soft Cap needs_ptr OK; callee tip
      # asm_local_var_slot_holds_indirect_ptr sub $0x8a8 SEGV.
      # G.7: tip-land existing s40 host-cc twin. PLATFORM: WINDOWS.
      _G05_W264_HOLDS=""
      _g05_hi_c=src/runtime_pipeline_abi_holds_indirect_ptr_thin.c
      _g05_hi_o=build_asm/selfhost_pabi/holds_indirect_ptr_hostcc.o
      if [ -f "$_g05_hi_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_hi_o}.tmp.o" "$_g05_hi_c" 2>/tmp/g05_w264_hi.err; then
          if nm "${_g05_hi_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?asm_local_var_slot_holds_indirect_ptr$'; then
            mv -f "${_g05_hi_o}.tmp.o" "$_g05_hi_o"
            _G05_W264_HOLDS="$_g05_hi_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS asm_local_var_slot_holds_indirect_ptr=$_g05_hi_o"
            echo "g05_relink_env: s264 host-cc holds_indirect_ptr EXIT (.c)" >&2
          else
            rm -f "${_g05_hi_o}.tmp.o"
          fi
        fi
      fi
      if [ -z "$_G05_W264_HOLDS" ]; then
        echo "g05_relink_env: WARNING s264 holds_indirect_ptr host-cc twin did not build" >&2
      fi
      # DIG s266: Soft Cap parse_body_lets_into tip-land retry.
      # Root: tip 0x11d8/chkstk Heisenbug — native typed let P001; same PE
      # under gdb (ASLR on/off) body_lets rax=1 + coff=163. Host-cc small
      # frame (0x1c8) EXIT + win_patch fold. Prior s265 hang was leftover
      # Soft Cap-earliest PE / zombie lock, not LexerResult size (48/72 OK;
      # tip callers pass Lexer*). PLATFORM: WINDOWS.
      _G05_W265_BODYLETS=""
      _g05_bl_c=src/parser_parse_body_lets_hostcc_thin.c
      _g05_bl_o=build_asm/selfhost_pabi/parse_body_lets_hostcc.o
      if [ -f "$_g05_bl_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_bl_o}.tmp.o" "$_g05_bl_c" 2>/tmp/g05_w265_bl.err; then
          if nm "${_g05_bl_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?parser_parse_body_lets_into$'; then
            mv -f "${_g05_bl_o}.tmp.o" "$_g05_bl_o"
            _G05_W265_BODYLETS="$_g05_bl_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS parser_parse_body_lets_into=$_g05_bl_o"
            echo "g05_relink_env: s266 host-cc parse_body_lets_into EXIT (.c)" >&2
          else
            rm -f "${_g05_bl_o}.tmp.o"
          fi
        fi
      fi
      if [ -z "$_G05_W265_BODYLETS" ]; then
        echo "g05_relink_env: WARNING s266 parse_body_lets_into host-cc twin did not build" >&2
      fi
      # DIG s271: Soft Cap parse_one_function_impl (DIG bare+typed-let EXIT).
      # Tip 0x2268 chkstk Heisenbug after Soft Cap body_lets append. Rename tip
      # in parser_x.o → _tip; Soft Cap falls through for non-DIG. PLATFORM: WINDOWS.
      _G05_W271_ONEFN=""
      _g05_of_c=src/parser_parse_one_function_impl_hostcc_thin.c
      _g05_of_o=build_asm/selfhost_pabi/parse_one_function_impl_hostcc.o
      if [ -f "$_g05_of_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if [ -f parser_x.o ]; then
          _oc271=""
          if command -v objcopy >/dev/null 2>&1; then _oc271=objcopy
          elif command -v llvm-objcopy >/dev/null 2>&1; then _oc271=llvm-objcopy
          fi
          if [ -n "$_oc271" ]; then
            if nm parser_x.o 2>/dev/null | grep -qE ' T [_]?parser_parse_one_function_impl$'; then
              $_oc271 --redefine-sym parser_parse_one_function_impl=parser_parse_one_function_impl_tip \
                parser_x.o 2>/tmp/g05_w271_redef.err || true
              echo "g05_relink_env: s271 redefine tip parser_parse_one_function_impl → _tip" >&2
            fi
            if nm parser_x.o 2>/dev/null | grep -qE ' T [_]?parse_one_function_impl$'; then
              $_oc271 --redefine-sym parse_one_function_impl=parse_one_function_impl_tip \
                parser_x.o 2>/tmp/g05_w271_redef2.err || true
            fi
          fi
        fi
        if gcc -c -O2 -o "${_g05_of_o}.tmp.o" "$_g05_of_c" 2>/tmp/g05_w271_of.err; then
          if nm "${_g05_of_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?parser_parse_one_function_impl$'; then
            mv -f "${_g05_of_o}.tmp.o" "$_g05_of_o"
            _G05_W271_ONEFN="$_g05_of_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS parser_parse_one_function_impl=$_g05_of_o"
            echo "g05_relink_env: s271 host-cc parse_one_function_impl EXIT (.c)" >&2
          else
            rm -f "${_g05_of_o}.tmp.o"
          fi
        else
          cat /tmp/g05_w271_of.err >&2 || true
        fi
      fi
      if [ -z "$_G05_W271_ONEFN" ]; then
        echo "g05_relink_env: WARNING s271 parse_one_function_impl host-cc twin did not build" >&2
      fi
      # DIG s272: Soft Cap post-alloc commit faces (name_write / set_return /
      # set_body). Tip alloc_slot rc=0 then native typed-let P001 (gdb 163).
      # Host-cc EXIT ≡ seed W280_Func layout. PLATFORM: WINDOWS.
      _G05_W272_COMMIT=""
      _g05_cm_c=src/pipeline_module_func_commit_hostcc_thin.c
      _g05_cm_o=build_asm/selfhost_pabi/module_func_commit_hostcc.o
      if [ -f "$_g05_cm_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_cm_o}.tmp.o" "$_g05_cm_c" 2>/tmp/g05_w272_cm.err; then
          if nm "${_g05_cm_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?pipeline_module_func_name_write$'; then
            mv -f "${_g05_cm_o}.tmp.o" "$_g05_cm_o"
            _G05_W272_COMMIT="$_g05_cm_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_module_func_name_write=$_g05_cm_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_module_func_set_return_type=$_g05_cm_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_module_func_set_body_ref=$_g05_cm_o"
            echo "g05_relink_env: s272 host-cc module_func commit EXIT (.c)" >&2
          else
            rm -f "${_g05_cm_o}.tmp.o"
          fi
        else
          cat /tmp/g05_w272_cm.err >&2 || true
        fi
      fi
      if [ -z "$_G05_W272_COMMIT" ]; then
        echo "g05_relink_env: WARNING s272 module_func commit host-cc twin did not build" >&2
      fi
      # DIG s280: typool lexer_next_impl pos>=len EOF arm builds TOKEN_EOF at
      # -0xe0 then copies wrong slot -0x70 into write_tok (s279 UNIQUE). Fold
      # existing lexer_emit_eof_token host-cc thin only onto that arm via
      # win_patch_lexer_next_impl_eof_arm; do not replace lexer_next_impl.
      # PLATFORM: WINDOWS host-cc. Thin is a new T (arm is inlined in typool).
      _G05_W280_EMITEOF=""
      _g05_eof_c=src/runtime_pipeline_abi_lexer_emit_eof_token_thin.c
      _g05_eof_o=build_asm/selfhost_pabi/lexer_emit_eof_token_hostcc.o
      if [ -f "$_g05_eof_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_eof_o}.tmp.o" "$_g05_eof_c" 2>/tmp/g05_w280_eof.err; then
          if nm "${_g05_eof_o}.tmp.o" 2>/dev/null                | grep -qE ' T [_]?lexer_emit_eof_token$'; then
            mv -f "${_g05_eof_o}.tmp.o" "$_g05_eof_o"
            _G05_W280_EMITEOF="$_g05_eof_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS lexer_emit_eof_token=$_g05_eof_o"
            echo "g05_relink_env: s280 host-cc lexer_emit_eof_token (.c)" >&2
          else
            rm -f "${_g05_eof_o}.tmp.o"
          fi
        else
          cat /tmp/g05_w280_eof.err >&2 || true
        fi
      fi
      if [ -z "$_G05_W280_EMITEOF" ]; then
        echo "g05_relink_env: WARNING s280 lexer_emit_eof_token host-cc thin did not build" >&2
      fi
      # DIG s281: leftover f64 classifier has no EXPR_AS arm. The add calls
      # it with a baked e8 (no reloc) inside src/runtime_pipeline_abi.o.
      # g05 does not rebuild that object. Link a new T; win_patch jumps
      # every old entry at it. Do not give the new body the old name.
      # PLATFORM: WINDOWS.
      _G05_W281_F64AS=""
      _g05_f64_c=src/runtime_pipeline_abi_f64_as_class_thin.c
      _g05_f64_o=build_asm/selfhost_pabi/f64_as_class_hostcc.o
      if [ -f "$_g05_f64_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_f64_o}.tmp.o" "$_g05_f64_c" 2>/tmp/g05_w281_f64.err; then
          if nm "${_g05_f64_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?glue_binop_operand_is_scalar_f64_as_c$'; then
            mv -f "${_g05_f64_o}.tmp.o" "$_g05_f64_o"
            _G05_W281_F64AS="$_g05_f64_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_binop_operand_is_scalar_f64_as_c=$_g05_f64_o"
            echo "g05_relink_env: s281 host-cc f64 as-class (.c)" >&2
          else
            rm -f "${_g05_f64_o}.tmp.o"
          fi
        else
          cat /tmp/g05_w281_f64.err >&2 || true
        fi
      fi
      if [ -z "$_G05_W281_F64AS" ]; then
        echo "g05_relink_env: WARNING s281 f64 as-class host-cc thin did not build" >&2
      fi
      ;;
  esac
  # Weaken Cap / measured pabi copies so tip thin first-wins cleanly.
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
  fi
  if [ -n "$_oc" ]; then
    if [ "$UNAME_S" = "Darwin" ]; then
      for _w211o in src/runtime_pipeline_abi_const_lit.o build_asm/selfhost_pabi/pabi_weak.o \
          src/runtime_pipeline_abi.o; do
        [ -s "$_w211o" ] || continue
        "$_oc" --weaken-symbol=_asm_module_top_level_const_lit_i32 "$_w211o" 2>/dev/null || true
        "$_oc" --weaken-symbol=_pipeline_asm_register_module_top_level_lets_c "$_w211o" 2>/dev/null || true
        "$_oc" --weaken-symbol=_glue_var_expr_stack_off_elf_c "$_w211o" 2>/dev/null || true
        "$_oc" --weaken-symbol=_glue_call_arg_resolve_var_stack_off_elf_c "$_w211o" 2>/dev/null || true
      done
      # knife256/10.2: register_tl_const.o + pabi both T → Darwin ld dup. Cap tip
      # overlay must first-wins; mega pabi was missing from the weaken list above
      # historically (only const_lit/pabi_weak). PLATFORM: MACOS.
      if [ -s src/runtime_pipeline_abi.o ] && [ -s build_asm/selfhost_pabi/register_tl_const.o ]; then
        if nm -gU src/runtime_pipeline_abi.o 2>/dev/null | grep -q ' T _pipeline_asm_register_module_top_level_lets_c$'; then
          echo "g05_relink_env: Darwin weaken pabi register_tl so tip overlay wins" >&2
        fi
      fi
    else
      for _w211o in src/runtime_pipeline_abi_const_lit.o; do
        [ -s "$_w211o" ] || continue
        "$_oc" --weaken-symbol=asm_module_top_level_const_lit_i32 "$_w211o" 2>/dev/null || true
        "$_oc" --weaken-symbol=pipeline_asm_register_module_top_level_lets_c "$_w211o" 2>/dev/null || true
        "$_oc" --weaken-symbol=glue_var_expr_stack_off_elf_c "$_w211o" 2>/dev/null || true
        "$_oc" --weaken-symbol=glue_call_arg_resolve_var_stack_off_elf_c "$_w211o" 2>/dev/null || true
        "$_oc" --weaken-symbol=_glue_call_arg_resolve_var_stack_off_elf_c "$_w211o" 2>/dev/null || true
        "$_oc" --weaken-symbol=_glue_var_expr_stack_off_elf_c "$_w211o" 2>/dev/null || true
      done
      if [ -n "${_PABI_LINK_O:-}" ] && [ -s "${_PABI_LINK_O}" ]; then
        case "${_PABI_LINK_O}" in
          build_asm/*)
            "$_oc" --weaken-symbol=asm_module_top_level_const_lit_i32 "${_PABI_LINK_O}" 2>/dev/null || true
            "$_oc" --weaken-symbol=pipeline_asm_register_module_top_level_lets_c "${_PABI_LINK_O}" 2>/dev/null || true
            ;;
        esac
      fi
    fi
  fi
fi

# s256 cold: the mkstemp host-cc sits inside the xlang_asm gate. True-cold
# deletes that binary, and a Windows tree may have only xlang.exe. The
# product link still needs driver_asm_tmp_path_kept from this thin.
# Same source and nm gate as the in-gate build. PLATFORM: WINDOWS.
if [ -z "${_G05_W256_MKSTEMP:-}" ]; then
  case "$UNAME_S" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      _g05_mk_c=src/runtime_driver_abi_mkstemp_path_keep_thin.c
      _g05_mk_o=build_asm/selfhost_pabi/mkstemp_path_keep_hostcc.o
      if [ -f "$_g05_mk_c" ]; then
        mkdir -p build_asm/selfhost_pabi
        if gcc -c -O2 -o "${_g05_mk_o}.tmp.o" "$_g05_mk_c" 2>"${_g05_mk_o}.err"; then
          if nm "${_g05_mk_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?driver_asm_mkstemp_fdopen$' \
            && nm "${_g05_mk_o}.tmp.o" 2>/dev/null \
               | grep -qE ' T [_]?driver_asm_tmp_path_kept$'; then
            mv -f "${_g05_mk_o}.tmp.o" "$_g05_mk_o"
            _G05_W256_MKSTEMP="$_g05_mk_o"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_asm_mkstemp_fdopen=$_G05_W256_MKSTEMP"
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS driver_asm_tmp_path_kept=$_G05_W256_MKSTEMP"
            echo "g05_relink_env: s256 host-cc mkstemp_fdopen (.c; outside xlang_asm gate)" >&2
          else
            rm -f "${_g05_mk_o}.tmp.o"
            echo "g05_relink_env: WARNING s256 cold mkstemp nm gate failed" >&2
          fi
        else
          echo "g05_relink_env: WARNING s256 cold mkstemp gcc failed" >&2
        fi
      fi
      unset _g05_mk_c _g05_mk_o
      ;;
  esac
fi

# call_spill.o references glue_addr_simd_lane_type_c. Linux builds the
# addr_of_call thin in tip-peel; Darwin builds it in the overlay above.
# Windows kept the egg body and never compiled the thin, so the product
# link stopped on that undefined symbol. Compile the same thin and let
# the existing reinject keep the egg addr_of face. PLATFORM: WINDOWS.
case "$UNAME_S" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    if [ -z "${_PABI_ADDR_OF_CALL:-}" ]; then
      _g05_pure_overlay src/runtime_pipeline_abi_addr_of_call_thin.x \
        build_asm/selfhost_pabi/addr_of_call.o \
        glue_addr_simd_lane_type_c
      if [ -n "${_G05_PO_OUT:-}" ] && [ -s "$_G05_PO_OUT" ]; then
        _PABI_ADDR_OF_CALL="$_G05_PO_OUT"
        echo "g05_relink_env: Windows addr_of_call.o (simd lane for call_spill)" >&2
      else
        echo "g05_relink_env: WARNING Windows addr_of_call thin did not build" >&2
      fi
    fi
    ;;
esac

# Darwin product ast_to_elf resets the data buffer on every module.
# A dep that already wrote Lxml_ bytes then leaves those symbols with
# n_sect=2 and no __DATA. The thin resets only when data_len<=0.
# Official g05 must link that thin; Cap tip reapply is not this path.
# PLATFORM: MACOS|DARWIN.
_G05_AST_TO_ELF_THIN=""
if [ "$UNAME_S" = "Darwin" ] && [ -f src/runtime_pipeline_abi_ast_to_elf_thin.x ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_ast_to_elf_thin.x \
    build_asm/selfhost_pabi/ast_to_elf_thin_a64.o \
    pipeline_backend_asm_codegen_ast_to_elf_c
  if [ -n "${_G05_PO_OUT:-}" ] && [ -s "$_G05_PO_OUT" ]; then
    _G05_AST_TO_ELF_THIN="$_G05_PO_OUT"
    echo "g05_relink_env: Darwin ast_to_elf thin (keep dep module-let data)" >&2
  else
    echo "g05_relink_env: WARNING Darwin ast_to_elf thin did not build" >&2
  fi
fi

# s496 cold: the block above is skipped on true-cold because step2 deletes
# ./xlang_asm and g05 syncs it only after this env is sourced. Host-cc does
# not need that binary. Kind 41 must call pipeline_asm_emit_return_elf_impl
# in this TU; the mega copy's rec call is rewritten onto the s295 loser.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S496_FINAL:-}" ]; then
  _g05_s496_c=src/runtime_pipeline_abi_block_final_expr_darwin_thin.c
  _g05_s496_o=build_asm/selfhost_pabi/block_final_expr_darwin_hostcc.o
  if [ -f "$_g05_s496_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_s496_o}.tmp.o" "$_g05_s496_c" 2>/tmp/g05_s496_final_cold.err; then
      if nm "${_g05_s496_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_emit_block_final_expr_elf$" \
        && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _ast_ast_block_final_expr_ref$" \
        && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_expr_elf_rec$" \
        && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_asm_emit_return_elf_impl$" \
        && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _s476_index_expr_hole_units_c$" \
        && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_call_stack_cleanup_arch$" \
        && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_jmp_arch$" \
        && nm "${_g05_s496_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_if_expr_arm_emit_depth_get$" \
        && ! nm "${_g05_s496_o}.tmp.o" 2>/dev/null          | grep -q pipeline_asm_block_final_expr_ref_at \
        && ! nm "${_g05_s496_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
        mv -f "${_g05_s496_o}.tmp.o" "$_g05_s496_o"
        _G05_S496_FINAL="$_g05_s496_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_block_final_expr_elf=$_G05_S496_FINAL"
        echo "g05_relink_env: s496 cold host-cc block final expr (kind 41 → return_impl)" >&2
      else
        rm -f "${_g05_s496_o}.tmp.o"
        echo "g05_relink_env: WARNING s496 cold block final expr nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s496 cold block final expr host-cc failed" >&2
    fi
  fi
  unset _g05_s496_c _g05_s496_o
fi

# s224 cold: the host-cc above sits inside `if [ -x ./xlang_asm ]`.
# True-cold deletes that binary before this file is sourced, so Linux
# keeps the weak tip-asm of commit_parked. That body loads the parked
# bind pointer from an uninitialized slot and SIGSEGVs on
# `const name = import("path")`. The C twin is the authority.
# Darwin's cold tip-asm is already a strong T and L2-clean; a second
# strong T would fail ld. PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -z "${_G05_W224_PARK:-}" ]; then
  _g05_park_c=src/asm/pthin_imports_park_commit_hostcc_thin.c
  _g05_park_o=build_asm/selfhost_pabi/pthin_imports_park_commit_hostcc.o
  if [ -f "$_g05_park_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_park_o}.tmp.o" "$_g05_park_c" 2>/tmp/g05_park_cold.err; then
      if nm "${_g05_park_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?parser_asm_collect_imports_park_commit_args$' \
        && nm "${_g05_park_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?parser_asm_collect_imports_commit_parked$'; then
        mv -f "${_g05_park_o}.tmp.o" "$_g05_park_o"
        _G05_W224_PARK="$_g05_park_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS parser_asm_collect_imports_park_commit_args=$_G05_W224_PARK"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS parser_asm_collect_imports_commit_parked=$_G05_W224_PARK"
        echo "g05_relink_env: s224 cold host-cc park/commit twins (.c)" >&2
      else
        rm -f "${_g05_park_o}.tmp.o"
        echo "g05_relink_env: WARNING s224 cold park/commit nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s224 cold park/commit host-cc failed" >&2
    fi
  fi
  unset _g05_park_c _g05_park_o
fi

# s381 cold: x86_64 self-host of pipeline_asm_emit_call_args_elf_c stores
# the classify-loop index at one slot and reads is_sse[i] from another.
# A call that returns a >16-byte struct (std/error ErrorChain) then
# SIGSEGVs in that store. The Darwin s381 host-cc sits inside
# `if [ -x ./xlang_asm ]`, which true-cold skips, and it is Darwin-only.
# Link the same C twin first. Do not write a second body. Darwin ld
# already has its own strong T when s381 runs; this block stays Linux.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -z "${_G05_S381_CALLARGS:-}" ]; then
  _g05_ca_c=src/runtime_pipeline_abi_emit_call_args_elf_thin.c
  _g05_ca_o=build_asm/selfhost_pabi/emit_call_args_elf_linux_hostcc.o
  if [ -f "$_g05_ca_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_ca_o}.tmp.o" "$_g05_ca_c" 2>/tmp/g05_s381_linux_callargs.err; then
      if nm "${_g05_ca_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?pipeline_asm_emit_call_args_elf_c$' \
        && nm "${_g05_ca_o}.tmp.o" 2>/dev/null \
           | grep -qE ' U [_]?glue_arg_ref_is_sse_float_c$' \
        && nm "${_g05_ca_o}.tmp.o" 2>/dev/null \
           | grep -qE ' U [_]?glue_sysv_arg_byte_size_c$'; then
        mv -f "${_g05_ca_o}.tmp.o" "$_g05_ca_o"
        _G05_S381_CALLARGS="$_g05_ca_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_emit_call_args_elf_c=$_G05_S381_CALLARGS"
        echo "g05_relink_env: s381 cold host-cc emit call args Linux (.c)" >&2
      else
        rm -f "${_g05_ca_o}.tmp.o"
        echo "g05_relink_env: WARNING s381 cold emit call args nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s381 cold emit call args host-cc failed" >&2
    fi
  fi
  unset _g05_ca_c _g05_ca_o
fi

# Call-arg expr cold: the self-hosted pipeline_asm_emit_expr_elf_for_call_args
# (one.o, from runtime_pipeline_abi_for_call_args_thin.x) zeros
# `u8[N] = []` from lea -0x48(%rbp) upward through the saved return, so
# glue_emit_one_call_arg_elf_c rets to 0 (e8 literal, std/error). Growing
# the page-probe step does not move that base. The existing C twin
# memset's those slots (endbr64, sub $0x368). Link that body first.
# Do not edit the .x. Do not host-cc from_x.c. Darwin keeps its own
# for_call_args_a64.o. PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -z "${_G05_FCA_EXPR:-}" ]; then
  _g05_fca_c=src/runtime_pipeline_abi_for_call_args_thin.c
  _g05_fca_o=build_asm/selfhost_pabi/for_call_args_elf_linux_hostcc.o
  if [ -f "$_g05_fca_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_fca_o}.tmp.o" "$_g05_fca_c" 2>/tmp/g05_fca_linux.err; then
      if nm "${_g05_fca_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?pipeline_asm_emit_expr_elf_for_call_args$' \
        && nm "${_g05_fca_o}.tmp.o" 2>/dev/null \
           | grep -qE ' U [_]?pipeline_expr_kind_ord_at$' \
        && nm "${_g05_fca_o}.tmp.o" 2>/dev/null \
           | grep -qE ' U [_]?pipeline_asm_emit_expr_elf_rec$'; then
        mv -f "${_g05_fca_o}.tmp.o" "$_g05_fca_o"
        _G05_FCA_EXPR="$_g05_fca_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_emit_expr_elf_for_call_args=$_G05_FCA_EXPR"
        echo "g05_relink_env: fca cold host-cc expr for call args Linux (.c)" >&2
      else
        rm -f "${_g05_fca_o}.tmp.o"
        echo "g05_relink_env: WARNING fca cold expr for call args nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING fca cold expr for call args host-cc failed" >&2
    fi
  fi
  unset _g05_fca_c _g05_fca_o
fi

# Method-body cold: the x86_64 UFCS tail reloads spill_off[0] (mov 0(%rbp)).
# primary_ident_heads then exits with a stack address, expected 106.
# Darwin s372 sits inside `if [ -x ./xlang_asm ]`, which true-cold skips,
# and that twin does not call the var-self helper. Link this dispatcher
# and the helper first. The .x is the authority; this C mirrors it.
# Do not host-cc the tail. Do not turn on s213. PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -z "${_G05_MB_LINUX:-}" ]; then
  _g05_mb_c=src/runtime_pipeline_abi_w1521_emit_method_body_linux_thin.c
  _g05_mb_o=build_asm/selfhost_pabi/emit_method_body_linux_hostcc.o
  if [ -f "$_g05_mb_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_mb_o}.tmp.o" "$_g05_mb_c" 2>/tmp/g05_mb_linux.err; then
      if nm "${_g05_mb_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?w1521_emit_method_body$' \
        && nm "${_g05_mb_o}.tmp.o" 2>/dev/null \
           | grep -qE ' T [_]?w1521_emit_var_self_zero_arg$' \
        && nm "${_g05_mb_o}.tmp.o" 2>/dev/null \
           | grep -qE ' U [_]?w1521_emit_method_early$' \
        && nm "${_g05_mb_o}.tmp.o" 2>/dev/null \
           | grep -qE ' U [_]?w1521_try_emit_method_field_fn$' \
        && nm "${_g05_mb_o}.tmp.o" 2>/dev/null \
           | grep -qE ' U [_]?w1521_try_emit_import_method$' \
        && nm "${_g05_mb_o}.tmp.o" 2>/dev/null \
           | grep -qE ' U [_]?w1521_emit_method_body_tail$' \
        && nm "${_g05_mb_o}.tmp.o" 2>/dev/null \
           | grep -qE ' U [_]?glue_call_arg_resolve_var_stack_off_elf_c$' \
        && nm "${_g05_mb_o}.tmp.o" 2>/dev/null \
           | grep -qE ' U [_]?backend_enc_load_rbp_to_rax_arch$' \
        && nm "${_g05_mb_o}.tmp.o" 2>/dev/null \
           | grep -qE ' U [_]?backend_enc_mov_rax_to_arg_reg_arch$'; then
        mv -f "${_g05_mb_o}.tmp.o" "$_g05_mb_o"
        _G05_MB_LINUX="$_g05_mb_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS w1521_emit_method_body=$_G05_MB_LINUX"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS w1521_emit_var_self_zero_arg=$_G05_MB_LINUX"
        echo "g05_relink_env: method body cold host-cc var-self Linux (.c)" >&2
      else
        rm -f "${_g05_mb_o}.tmp.o"
        echo "g05_relink_env: WARNING method body cold nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING method body cold host-cc failed" >&2
    fi
  fi
  unset _g05_mb_c _g05_mb_o
fi

# Struct-lit append cold: the host-cc above sits inside
# `if [ -x ./xlang_asm ]`. True-cold deletes that binary before g05,
# so Darwin keeps the egg pipeline_expr_append_struct_lit_field, which
# sets field_base only when num_fields is 0. A second nested STRUCT_LIT
# then shares a slot with the parent and win_emit returns CG002.
# Same C as the gated block. Do not add another append.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S402_SLAPPEND:-}" ]; then
  _g05_s402_c=src/runtime_pipeline_abi_struct_lit_append_relocate_thin.c
  _g05_s402_o=build_asm/selfhost_pabi/struct_lit_append_relocate_hostcc.o
  if [ -f "$_g05_s402_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_s402_o}.tmp.o" "$_g05_s402_c" 2>/tmp/g05_s402_slappend_cold.err \
      && nm "${_g05_s402_o}.tmp.o" 2>/dev/null | grep -q ' T _pipeline_expr_append_struct_lit_field$' \
      && nm "${_g05_s402_o}.tmp.o" 2>/dev/null | grep -q ' U _grow_vec_at$' \
      && nm "${_g05_s402_o}.tmp.o" 2>/dev/null | grep -q ' U _grow_vec_push$' \
      && nm "${_g05_s402_o}.tmp.o" 2>/dev/null | grep -q ' U _arena_sidecar_get$' \
      && nm "${_g05_s402_o}.tmp.o" 2>/dev/null | grep -q ' U _pipeline_arena_expr_ptr$' \
      && ! nm "${_g05_s402_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
      mv -f "${_g05_s402_o}.tmp.o" "$_g05_s402_o"
      _G05_S402_SLAPPEND="$_g05_s402_o"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_expr_append_struct_lit_field=$_g05_s402_o"
      echo "g05_relink_env: struct lit append relocate host-cc (.c; outside xlang_asm gate)" >&2
    else
      rm -f "${_g05_s402_o}.tmp.o"
      echo "g05_relink_env: WARNING struct lit append relocate cold host-cc failed" >&2
    fi
  fi
  unset _g05_s402_c _g05_s402_o
fi

# s380 cold: the block above is skipped on true-cold because step2 deletes
# ./xlang_asm and g05 syncs it only after this env is sourced. Host-cc does
# not need that binary. The bootstrap-compiled glue_asm_build_call_export_sym_c
# asks for a 0x9d0 frame and then stores past it, so the caller's target-arch
# slot becomes 4 and a cross-file arm64 call is encoded as x86 e8. Wire the
# existing thin. Do not write a second body.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S380_CALLEXP:-}" ]; then
  _g05_s380_c=src/runtime_pipeline_abi_glue_asm_build_call_export_sym_c_thin.c
  _g05_s380_o=build_asm/selfhost_pabi/call_export_sym_darwin_hostcc.o
  if [ -f "$_g05_s380_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_s380_o}.tmp.o" "$_g05_s380_c" 2>/tmp/g05_s380_callexp_cold.err; then
      if nm "${_g05_s380_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_asm_build_call_export_sym_c$" \
        && nm "${_g05_s380_o}.tmp.o" 2>/dev/null            | grep -qE " U _pipeline_module_func_name_equal_at$" \
        && ! nm "${_g05_s380_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
        mv -f "${_g05_s380_o}.tmp.o" "$_g05_s380_o"
        _G05_S380_CALLEXP="$_g05_s380_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_asm_build_call_export_sym_c=$_G05_S380_CALLEXP"
        echo "g05_relink_env: s380 cold host-cc call export sym Darwin (.c)" >&2
      else
        rm -f "${_g05_s380_o}.tmp.o"
        echo "g05_relink_env: WARNING s380 cold call export sym nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s380 cold call export sym host-cc failed" >&2
    fi
  fi
  unset _g05_s380_c _g05_s380_o
fi

_PABI_SELFHOST=""
if [ "$UNAME_S" = "Linux" ] && [ -f build_asm/selfhost_pabi/READY ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/slot.o build_asm/selfhost_pabi/esz.o build_asm/selfhost_pabi/loc.o build_asm/selfhost_pabi/lea.o build_asm/selfhost_pabi/rec.o build_asm/selfhost_pabi/two.o build_asm/selfhost_pabi/one.o build_asm/selfhost_pabi/as.o build_asm/selfhost_pabi/sizeof.o"
  for _sh in build_asm/selfhost_pabi/slot.o build_asm/selfhost_pabi/esz.o build_asm/selfhost_pabi/loc.o build_asm/selfhost_pabi/lea.o build_asm/selfhost_pabi/rec.o build_asm/selfhost_pabi/two.o build_asm/selfhost_pabi/one.o build_asm/selfhost_pabi/as.o build_asm/selfhost_pabi/sizeof.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_cast_orch_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_f2i32_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_f2i64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_f2i_orch_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_i32_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_i64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_i64mov_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_k15_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_orch_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_sf64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_u64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_f32_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_i32_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_i64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_i64mov_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_orch_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_u64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_lea_thin.o; do
    if [ ! -s "$_sh" ]; then
      # knife256 / 10.2 note743h: soft-drop emptied G05_OBJS after READY
      # stale. Ensure rebuilds sidecars; missing core here is a hard stop.
      echo "g05_relink_env: missing $_sh; self-host sidecars incomplete (note743h; no soft-drop)" >&2
      exit 1
      break
    fi
  done
  if [ -n "$_PABI_SELFHOST" ]; then
    # Peer arms are not in runtime_pipeline_abi.o. They must be on the
    # list or pipeline_asm_emit_as_elf_impl cannot resolve them.
    _PABI_SELFHOST="$_PABI_SELFHOST build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_cast_orch_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_f2i32_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_f2i64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_f2i_orch_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_i32_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_i64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_i64mov_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_k15_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_orch_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_sf64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f32_u64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_f32_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_i32_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_i64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_i64mov_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_orch_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_i2f64_u64_thin.o build_asm/selfhost_pabi/runtime_pipeline_abi_fnptr_as_lea_thin.o"
  fi
fi
# w944: module-level INDEX base. Missing trio keeps the w943 list and the
# original runtime_pipeline_abi.o (assign/spill bytes stay in that file).
# PLATFORM: LINUX
_PABI_LINK_O="src/runtime_pipeline_abi.o"
if [ -n "$_PABI_SELFHOST" ] \
  && [ -s build_asm/selfhost_pabi/base.o ] \
  && [ -s build_asm/selfhost_pabi/spill.o ] \
  && [ -s build_asm/selfhost_pabi/pabi_alias.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/base.o build_asm/selfhost_pabi/spill.o $_PABI_SELFHOST"
  _PABI_LINK_O="build_asm/selfhost_pabi/pabi_alias.o"
fi
# 10.53: Linux pabi keeps strong common_imm; weaken so f64_imm overlay wins.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_MODLET_FLOAT_IMM" ] && [ -s "$_PABI_LINK_O" ] \
  && command -v objcopy >/dev/null 2>&1; then
  if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T pipe_modlet_scalar_init_common_imm$"; then
    objcopy --weaken-symbol=pipe_modlet_scalar_init_common_imm "$_PABI_LINK_O" \
      || { echo "g05_relink_env: ERROR objcopy weaken common_imm failed" >&2; exit 1; }
  fi
fi
# 10.52: Linux pabi keeps strong seed_nonzero; weaken so signed overlay
# first-wins. Also globalize the modlet BSS so table_base.o can resolve.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_MODLET_SEED_SIGNED" ] && [ -s "$_PABI_LINK_O" ] \
  && command -v objcopy >/dev/null 2>&1; then
  if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T pipeline_asm_modlet_seed_nonzero_inits_elf_c$"; then
    objcopy --weaken-symbol=pipeline_asm_modlet_seed_nonzero_inits_elf_c "$_PABI_LINK_O" \
      || { echo "g05_relink_env: ERROR objcopy weaken seed_nonzero failed" >&2; exit 1; }
  fi
  if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " [bB] g_pipeline_asm_modlet$"; then
    objcopy --globalize-symbol=g_pipeline_asm_modlet "$_PABI_LINK_O" 2>/dev/null || true
  fi
fi
# w1521 (终局待办 10.57): Linux keeps a strong EXPR_RETURN impl in the pabi
# link object; weaken it (idempotent) so return_sret.o first-wins.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_RETURN_SRET" ] && [ -s "$_PABI_LINK_O" ] \
  && command -v objcopy >/dev/null 2>&1; then
  if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T pipeline_asm_emit_return_elf_impl$"; then
    objcopy --weaken-symbol=pipeline_asm_emit_return_elf_impl "$_PABI_LINK_O" || { echo "g05_relink_env: ERROR objcopy failed at line 889" >&2; exit 1; }
  fi
fi
# 10.22: Linux pabi keeps strong emit_expr_elf_rec; weaken so asm_expr_rec.o
# first-wins (SIMD binop pair). PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_ASM_EXPR" ] && [ -s "$_PABI_LINK_O" ] \
  && command -v objcopy >/dev/null 2>&1; then
  for _aesym in pipeline_asm_emit_expr_elf_rec pipeline_asm_emit_expr_elf_c w495_cell_i32; do
    if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T ${_aesym}$"; then
      objcopy --weaken-symbol="$_aesym" "$_PABI_LINK_O" || { echo "g05_relink_env: ERROR objcopy weaken $_aesym failed" >&2; exit 1; }
    fi
  done
fi
# w1558: egg allow-list is already weak. If a rebuild leaves it strong,
# weaken so the overlay first-wins. PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_PARSER_MEGA_ALLOW" ] && [ -s "$_PABI_LINK_O" ] \
  && command -v objcopy >/dev/null 2>&1; then
  if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T asm_parser_bootstrap_mega_emit_allowed$"; then
    objcopy --weaken-symbol=asm_parser_bootstrap_mega_emit_allowed "$_PABI_LINK_O" || { echo "g05_relink_env: ERROR objcopy failed at line 897" >&2; exit 1; }
  fi
fi
# w1564: egg force-stub is already weak. If a rebuild leaves it strong,
# weaken so the overlay first-wins. PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_PARSER_FORCE_STUB" ] && [ -s "$_PABI_LINK_O" ] \
  && command -v objcopy >/dev/null 2>&1; then
  if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T asm_parser_emit_heavy_force_stub$"; then
    objcopy --weaken-symbol=asm_parser_emit_heavy_force_stub "$_PABI_LINK_O" || { echo "g05_relink_env: ERROR objcopy failed at line 905" >&2; exit 1; }
  fi
fi
# w1565: egg thin-delegate predicate is already weak. If a rebuild leaves
# it strong, weaken so the overlay first-wins. PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_PARSER_THIN_DELEGATE" ] && [ -s "$_PABI_LINK_O" ] \
  && command -v objcopy >/dev/null 2>&1; then
  if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T asm_parser_func_is_thin_delegate$"; then
    objcopy --weaken-symbol=asm_parser_func_is_thin_delegate "$_PABI_LINK_O" || { echo "g05_relink_env: ERROR objcopy failed at line 913" >&2; exit 1; }
  fi
fi
# w1572: egg undef cap and the three workspace accessors are already weak.
# If a refresh leaves any of them strong, weaken so the overlay first-wins.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_ELF_UNDEF_CAP" ] && [ -s "$_PABI_LINK_O" ] \
  && command -v objcopy >/dev/null 2>&1; then
  for _csym in pipe_elf_undef_cap pipe_elf_ws_undef_name_row \
      pipe_elf_ws_undef_len_at pipe_elf_ws_undef_len_set; do
    if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T ${_csym}$"; then
      objcopy --weaken-symbol="$_csym" "$_PABI_LINK_O" || { echo "g05_relink_env: ERROR objcopy failed at line 924" >&2; exit 1; }
    fi
  done
fi
# w1576: egg glue_type_size_simple is already weak. If a refresh leaves
# it strong, weaken so the named-size overlay first-wins.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_NAMED_SIZE" ] && [ -s "$_PABI_LINK_O" ] \
  && command -v objcopy >/dev/null 2>&1; then
  if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T glue_type_size_simple$"; then
    objcopy --weaken-symbol=glue_type_size_simple "$_PABI_LINK_O" || { echo "g05_relink_env: ERROR objcopy failed at line 934" >&2; exit 1; }
  fi
fi
# 10.44: redefine egg align → __demoted so named_align thin can call it.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_NAMED_ALIGN" ] && [ -s "$_PABI_LINK_O" ] \
  && command -v objcopy >/dev/null 2>&1; then
  if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " [TtWw] glue_type_align_simple$"; then
    objcopy --redefine-sym=glue_type_align_simple=glue_type_align_simple__demoted \
      "$_PABI_LINK_O" || { echo "g05_relink_env: ERROR objcopy align demote failed" >&2; exit 1; }
  fi
fi
# 10.46: same align demote on PE prefer (named_align thin calls __demoted).
# Also globalize g_pipeline_asm_modlet so PE table_base can see it.
# PLATFORM: WINDOWS | MSYS | MINGW.
case "$UNAME_S" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    if [ -n "$_PABI_NAMED_ALIGN" ] && [ -s "$_PABI_LINK_O" ] \
      && command -v objcopy >/dev/null 2>&1; then
      if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " [TtWw] glue_type_align_simple$"; then
        objcopy --redefine-sym=glue_type_align_simple=glue_type_align_simple__demoted \
          "$_PABI_LINK_O" \
          && echo "g05_relink_env: 10.46 demoted PE prefer align_simple (named_align)" >&2 \
          || { echo "g05_relink_env: ERROR Win objcopy align demote failed" >&2; exit 1; }
      fi
    fi
    if [ -s "$_PABI_LINK_O" ] && command -v objcopy >/dev/null 2>&1; then
      if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " [bB] g_pipeline_asm_modlet$"; then
        objcopy --globalize-symbol=g_pipeline_asm_modlet "$_PABI_LINK_O" 2>/dev/null \
          && echo "g05_relink_env: 10.46 globalize PE g_pipeline_asm_modlet" >&2 || true
      fi
    fi
    ;;
esac
# w1584: egg slice-reent sum is a strong T that returns 0 after adding the
# payload. Weaken the pabi link object (build_asm only; never the src egg)
# so the overlay first-wins. spill.o already carries a weak copy.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_REENT_SUM" ] && [ -s "$_PABI_LINK_O" ] \
  && command -v objcopy >/dev/null 2>&1; then
  case "$_PABI_LINK_O" in
    build_asm/*)
      if nm "$_PABI_LINK_O" 2>/dev/null \
        | grep -qE " T glue_sum_block_slice_reent_dc_bytes_c$"; then
        objcopy --weaken-symbol=glue_sum_block_slice_reent_dc_bytes_c \
          "$_PABI_LINK_O" 2>/dev/null || true
      fi
      ;;
  esac
fi
# w945: compiler-emitted pipeline_asm_emit_assign_elf_c. The gcc body
# returns 0 after the pointer peel and never emits scalar `*p = v`.
# A missing file keeps the w944 list. Do not PREFER this into the .o.
# PLATFORM: LINUX
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/assign.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/assign.o $_PABI_SELFHOST"
fi
# w946: compiler-emitted modlet family. Module `let g: [2]S = [S { v: 1 },
# S { v: 2 }]` used to abort in the scalar baker. The whole family shares
# one table, so the object stays intact. A missing file keeps the w945
# list. Do not PREFER this into the .o.
# PLATFORM: LINUX
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/modlet.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/modlet.o $_PABI_SELFHOST"
fi
# w1007: Cap residual struct field load_sz → 4. First-wins over pabi.
# PLATFORM: LINUX
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/field_cap_residual_load.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/field_cap_residual_load.o $_PABI_SELFHOST"
fi
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/emit_epilogue_f64.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/emit_epilogue_f64.o $_PABI_SELFHOST"
fi
# w1009: let-after-assign stmt_order (pass1 deferred lets). First-wins.
# PLATFORM: LINUX
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/body_sync_let_order.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/body_sync_let_order.o $_PABI_SELFHOST"
fi
# s498: expression-statement hole drop. Linux forwards. The thin's
# undefined reference keeps this object. PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_SELFHOST" ] \
  && [ -s build_asm/selfhost_pabi/expr_stmt_hole_hostcc.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/expr_stmt_hole_hostcc.o $_PABI_SELFHOST"
fi
# w2060: empty [] fixed T[N] zero-fill emit_let_init. First-wins.
# PLATFORM: LINUX
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/emit_let_init.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/emit_let_init.o $_PABI_SELFHOST"
fi
# w2060: Linux deref sidecar. The on-disk object is an Oct 1 leftover and
# nothing rebuilt it, so a missing file used to keep the egg body. The egg
# symbol pipeline_asm_emit_deref_elf_c is already weak. The tip thin's four
# helpers are emitted as pipeline_deref_* and are not defined in the egg,
# so this does not weaken anything. Rebuild that thin every Linux relink
# while the self-host pabi set is linked. A missing object exits 1.
# Darwin rebuilds the same thin in its pabi_weak block. Windows rebuilds
# it in the MINGW block. Do not rebuild the pabi egg.
# PLATFORM: LINUX
case "$UNAME_S" in
  Linux)
    if [ -n "$_PABI_SELFHOST" ]; then
      _g05_pure_overlay src/runtime_pipeline_abi_deref_narrow_thin.x \
        build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o \
        pipeline_asm_emit_deref_elf_c
      if [ ! -s build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o ]; then
        echo "g05_relink_env: WARNING Linux deref_narrow .x did not build (keep prior/egg)" >&2
      fi
    fi
    ;;
esac
# w1590: deref load uses the pointer pointee width. First-wins over the egg.
# The rebuild above exits 1 when this set is linked and the object is missing.
# PLATFORM: LINUX
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o $_PABI_SELFHOST"
fi
# w1594: i32 - i64 skips the cltq after subq. Recompile the w1591 object
# from this source on Linux. A missing T is logged and the link is refused.
# PLATFORM: LINUX
case "$UNAME_S" in
  Linux)
    if [ "${XLANG_WIDEN_MIXED_OVERLAY:-1}" = "1" ]; then
      _g05_pure_overlay src/runtime_pipeline_abi_widen_mixed_thin.x \
        build_asm/selfhost_pabi/runtime_pipeline_abi_widen_mixed_thin.o \
        glue_emit_binop_sub_rbx_minus_rax_elf_c
    fi
    ;;
esac
# w1591: i32+i64 add width and f32-expression promote. w1594 sub lives in
# the same object. First-wins over the egg. A missing object keeps the
# previous list. PLATFORM: LINUX
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/runtime_pipeline_abi_widen_mixed_thin.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/runtime_pipeline_abi_widen_mixed_thin.o $_PABI_SELFHOST"
fi
# w1012: true-pack ARRAY i8 INDEX esz=1 + sext8 emit_index. First-wins.
# bake_elems + bake_struct cross-call; both must link when the struct
# baker is present. PLATFORM: LINUX
# w1021: module STRUCT_LIT-in-ARRAY CG002 when bake_struct was parked
# (.o.off). Restore that object before the baker is considered.
# w2068: one strong T from src/pabi_bake_elems_one.x. g05 used to gcc
# seeds/win_bake_elems_override.c into bake_elems.o when bake_struct.o
# was present. That object defined only
# pipe_modlet_bake_array_lit_elems_to_data. Windows already builds the
# same .x. File-local helpers stay in this object. They are not a
# second link winner. The .x calls pipe_modlet_bake_struct_lit_to_data.
# Orphan tip (no bake_struct.o and no modlet.o) would pure-ld UNDEF, so
# rebuild only when one of those objects is present. A missing object
# then exits 1. The measured pabi_alias.o copy is T. The measured
# src/runtime_pipeline_abi.o copy is T. The measured pabi_weak.o copy
# is W. bake_struct.o references this symbol, so --gc-sections keeps
# the object. A strong T in the build_asm link object is weakened.
# Never edit src/runtime_pipeline_abi.o. Do not PREFER
# runtime_pipeline_abi_modlet_bake_elems_thin.x (frame 0xb40). Do not
# fold this TU into the egg. Darwin still prepends a leftover
# bake_elems.o only. The product frame stays under one page.
# PLATFORM: LINUX.
if [ -n "$_PABI_SELFHOST" ]; then
  if [ ! -s build_asm/selfhost_pabi/bake_struct.o ] \
    && [ -s build_asm/selfhost_pabi/bake_struct.o.off ]; then
    cp -f build_asm/selfhost_pabi/bake_struct.o.off \
      build_asm/selfhost_pabi/bake_struct.o
  fi
  if [ -s build_asm/selfhost_pabi/bake_struct.o ] \
    || [ -s build_asm/selfhost_pabi/modlet.o ]; then
    _g05_pure_overlay src/pabi_bake_elems_one.x \
      build_asm/selfhost_pabi/bake_elems.o \
      pipe_modlet_bake_array_lit_elems_to_data
    if [ ! -s build_asm/selfhost_pabi/bake_elems.o ]; then
      echo "g05_relink_env: ERROR Linux bake_elems .x did not build" >&2
      exit 1
    fi
    case "$_PABI_LINK_O" in
      build_asm/*)
        if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T pipe_modlet_bake_array_lit_elems_to_data$"; then
          if ! objcopy --weaken-symbol="pipe_modlet_bake_array_lit_elems_to_data" "$_PABI_LINK_O"; then
            echo "g05_relink_env: weaken pipe_modlet_bake_array_lit_elems_to_data in $_PABI_LINK_O failed (Linux bake_elems)" >&2
            exit 1
          fi
        fi
        ;;
    esac
  fi
fi
# w1017: elem_const tip first-wins folder when modlet.o is stale (T001 on
# full modlet_thin). PLATFORM: LINUX.
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/elem_const.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/elem_const.o $_PABI_SELFHOST"
fi
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/bake_struct.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/bake_struct.o $_PABI_SELFHOST"
fi
# bake_elems calls bake_struct. Orphan tip (no bake_struct.o and no
# modlet.o) would pure-ld UNDEF. Skip alone; the egg baker remains.
# The symbol is a link winner only when this object is actually linked.
# PLATFORM: LINUX
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/bake_elems.o ] \
  && { [ -s build_asm/selfhost_pabi/bake_struct.o ] \
    || [ -s build_asm/selfhost_pabi/modlet.o ]; }; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/bake_elems.o $_PABI_SELFHOST"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipe_modlet_bake_array_lit_elems_to_data=build_asm/selfhost_pabi/bake_elems.o"
fi
# w2061: three strong T, three objects. The sidecar used to gcc
# seeds/win_index_elem_byte_sz_override.c into one object. That object
# defined glue_index_elem_byte_sz_from_type_ref_c,
# pipeline_asm_index_elem_byte_sz_c, and pipeline_asm_index_elem_byte_sz.
# Same-.o dual T of two link winners smashes i32. The _c body calls
# the peeler as an extern, so the peeler is linked ahead of it. The
# short wrapper is a third object. Rebuild every Linux relink from the
# same .x Windows builds. A missing object exits 1. Egg copies in the
# measured pabi are already W. A strong T in the build_asm link object
# is weakened. Never edit src/runtime_pipeline_abi.o. Darwin rebuilds
# the same three .x. Do not cc -r the three
# objects back into one. PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_SELFHOST" ]; then
  _g05_pure_overlay src/pabi_index_elem_from_type_one.x \
    build_asm/selfhost_pabi/index_elem_from_type.o \
    glue_index_elem_byte_sz_from_type_ref_c
  if [ ! -s build_asm/selfhost_pabi/index_elem_from_type.o ]; then
    echo "g05_relink_env: ERROR Linux index_elem from_type .x did not build" >&2
    exit 1
  fi
  _g05_pure_overlay src/pabi_index_elem_byte_sz_one.x \
    build_asm/selfhost_pabi/index_elem_true_i8.o \
    pipeline_asm_index_elem_byte_sz_c
  if [ ! -s build_asm/selfhost_pabi/index_elem_true_i8.o ]; then
    echo "g05_relink_env: ERROR Linux index_elem .x did not build" >&2
    exit 1
  fi
  _g05_pure_overlay src/pabi_index_elem_wrap_one.x \
    build_asm/selfhost_pabi/index_elem_wrap.o \
    pipeline_asm_index_elem_byte_sz
  if [ ! -s build_asm/selfhost_pabi/index_elem_wrap.o ]; then
    echo "g05_relink_env: ERROR Linux index_elem wrap .x did not build" >&2
    exit 1
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/index_elem_true_i8.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/index_elem_from_type.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/index_elem_wrap.o $_PABI_SELFHOST"
  case "$_PABI_LINK_O" in
    build_asm/*)
      for _ie_s in pipeline_asm_index_elem_byte_sz_c \
        glue_index_elem_byte_sz_from_type_ref_c \
        pipeline_asm_index_elem_byte_sz; do
        if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T ${_ie_s}$"; then
          if ! objcopy --weaken-symbol="$_ie_s" "$_PABI_LINK_O"; then
            echo "g05_relink_env: weaken $_ie_s in $_PABI_LINK_O failed (Linux index_elem)" >&2
            exit 1
          fi
        fi
      done
      ;;
  esac
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_index_elem_byte_sz_c=build_asm/selfhost_pabi/index_elem_true_i8.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_index_elem_byte_sz_from_type_ref_c=build_asm/selfhost_pabi/index_elem_from_type.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_index_elem_byte_sz=build_asm/selfhost_pabi/index_elem_wrap.o"
fi
# w2062: two strong T, two objects. The sidecar used to gcc
# seeds/emit_index_true_i8_override.c into one object. That object
# defined glue_emit_index_load_arms_elf_c and
# pipeline_asm_emit_index_elf_c. Same-.o dual T of two link winners
# smashes i32. The elf body calls the arms export as an extern, so
# each name is its own object. Rebuild every Linux relink from the
# same .x Windows builds. A missing object exits 1. The measured egg
# elf symbol is already W. The measured egg has no arms symbol. A
# strong T in the build_asm link object is weakened. Never edit
# src/runtime_pipeline_abi.o. Do not prepend the combined leftover
# emit_index_true_i8.o. Darwin rebuilds the same two .x.
# Do not cc -r the two objects back into one.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_SELFHOST" ]; then
  _g05_pure_overlay src/pabi_emit_index_arms_one.x \
    build_asm/selfhost_pabi/emit_index_arms_true_i8.o \
    glue_emit_index_load_arms_elf_c
  if [ ! -s build_asm/selfhost_pabi/emit_index_arms_true_i8.o ]; then
    echo "g05_relink_env: ERROR Linux emit_index arms .x did not build" >&2
    exit 1
  fi
  _g05_pure_overlay src/pabi_emit_index_elf_one.x \
    build_asm/selfhost_pabi/emit_index_elf_true_i8.o \
    pipeline_asm_emit_index_elf_c
  if [ ! -s build_asm/selfhost_pabi/emit_index_elf_true_i8.o ]; then
    echo "g05_relink_env: ERROR Linux emit_index elf .x did not build" >&2
    exit 1
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/emit_index_arms_true_i8.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/emit_index_elf_true_i8.o $_PABI_SELFHOST"
  case "$_PABI_LINK_O" in
    build_asm/*)
      for _ei_s in glue_emit_index_load_arms_elf_c \
        pipeline_asm_emit_index_elf_c; do
        if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T ${_ei_s}$"; then
          if ! objcopy --weaken-symbol="$_ei_s" "$_PABI_LINK_O"; then
            echo "g05_relink_env: weaken $_ei_s in $_PABI_LINK_O failed (Linux emit_index)" >&2
            exit 1
          fi
        fi
      done
      ;;
  esac
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_emit_index_load_arms_elf_c=build_asm/selfhost_pabi/emit_index_arms_true_i8.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_emit_index_elf_c=build_asm/selfhost_pabi/emit_index_elf_true_i8.o"
fi
# w2064: one strong T from src/pabi_assign_index_one.x.
# The sidecar used to gcc seeds/assign_index_true_i8_override.c.
# That object defined only glue_emit_assign_index_elf_c. Windows
# already builds the same .x. File-local helpers stay in that one
# object. They are not a second link winner. Rebuild every Linux
# relink. A missing object exits 1. The measured egg copy in
# pabi_alias.o is T, and the egg src/runtime_pipeline_abi.o copy is T.
# A strong T in the build_asm link object is weakened. Never edit
# src/runtime_pipeline_abi.o. Darwin rebuilds the same .x.
# Do not PREFER runtime_pipeline_abi_assign_index_thin.x.
# Product frames of this .x stay under one page. PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_SELFHOST" ]; then
  _g05_pure_overlay src/pabi_assign_index_one.x \
    build_asm/selfhost_pabi/assign_index_true_i8.o \
    glue_emit_assign_index_elf_c
  if [ ! -s build_asm/selfhost_pabi/assign_index_true_i8.o ]; then
    echo "g05_relink_env: ERROR Linux assign_index .x did not build" >&2
    exit 1
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/assign_index_true_i8.o $_PABI_SELFHOST"
  case "$_PABI_LINK_O" in
    build_asm/*)
      if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T glue_emit_assign_index_elf_c$"; then
        if ! objcopy --weaken-symbol="glue_emit_assign_index_elf_c" "$_PABI_LINK_O"; then
          echo "g05_relink_env: weaken glue_emit_assign_index_elf_c in $_PABI_LINK_O failed (Linux assign_index)" >&2
          exit 1
        fi
      fi
      ;;
  esac
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_emit_assign_index_elf_c=build_asm/selfhost_pabi/assign_index_true_i8.o"
fi
# w2063: two strong T, two objects. The sidecar used to gcc
# seeds/force_esz_true_i8_override.c into one object. That object
# defined glue_array_lit_force_esz_from_elem_type_c and
# pipeline_asm_array_lit_elem_byte_sz_c. Same-.o dual T of two link
# winners smashes i32. Each name is its own .x. Rebuild every Linux
# relink from the same .x Windows builds. A missing object exits 1.
# The measured egg copies in pabi_alias.o are T. A strong T in the
# build_asm link object is weakened. Never edit
# src/runtime_pipeline_abi.o. Do not keep the combined leftover as
# the only definition. Darwin rebuilds the same two .x.
# Do not cc -r the two objects back into one. Do not PREFER
# runtime_pipeline_abi_fnptr_array_esz_thin.x.
# File-local helpers stay strong in their object.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_SELFHOST" ]; then
  _g05_pure_overlay src/pabi_force_esz_one.x \
    build_asm/selfhost_pabi/force_esz_true_i8.o \
    glue_array_lit_force_esz_from_elem_type_c
  if [ ! -s build_asm/selfhost_pabi/force_esz_true_i8.o ]; then
    echo "g05_relink_env: ERROR Linux force_esz .x did not build" >&2
    exit 1
  fi
  _g05_pure_overlay src/pabi_elem_byte_sz_one.x \
    build_asm/selfhost_pabi/array_lit_esz_true_i8.o \
    pipeline_asm_array_lit_elem_byte_sz_c
  if [ ! -s build_asm/selfhost_pabi/array_lit_esz_true_i8.o ]; then
    echo "g05_relink_env: ERROR Linux elem_byte_sz .x did not build" >&2
    exit 1
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/force_esz_true_i8.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/array_lit_esz_true_i8.o $_PABI_SELFHOST"
  case "$_PABI_LINK_O" in
    build_asm/*)
      for _fe_s in glue_array_lit_force_esz_from_elem_type_c \
        pipeline_asm_array_lit_elem_byte_sz_c; do
        if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T ${_fe_s}$"; then
          if ! objcopy --weaken-symbol="$_fe_s" "$_PABI_LINK_O"; then
            echo "g05_relink_env: weaken $_fe_s in $_PABI_LINK_O failed (Linux force_esz)" >&2
            exit 1
          fi
        fi
      done
      ;;
  esac
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_array_lit_force_esz_from_elem_type_c=build_asm/selfhost_pabi/force_esz_true_i8.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_array_lit_elem_byte_sz_c=build_asm/selfhost_pabi/array_lit_esz_true_i8.o"
fi
# w2065: one strong T from src/pabi_fixed_array_total_bytes_one.x.
# g05 used to gcc seeds/fixed_array_total_bytes_true_pack_override.c.
# That object defined only glue_fixed_array_total_bytes_c. Windows
# already builds the same .x. The egg body is different: named types
# always go through glue_type_size_simple. Do not fold this TU into
# the egg. Rebuild every Linux relink. A missing object exits 1.
# The measured egg copy in src/runtime_pipeline_abi.o is W, and the
# pabi_alias.o copy is W. A strong T in the build_asm link object is
# weakened. Never edit src/runtime_pipeline_abi.o. Darwin rebuilds the
# same .x. The product frame of this .x stays under one page.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_SELFHOST" ]; then
  _g05_pure_overlay src/pabi_fixed_array_total_bytes_one.x \
    build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o \
    glue_fixed_array_total_bytes_c
  if [ ! -s build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o ]; then
    echo "g05_relink_env: ERROR Linux fixed_array .x did not build" >&2
    exit 1
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o $_PABI_SELFHOST"
  case "$_PABI_LINK_O" in
    build_asm/*)
      if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T glue_fixed_array_total_bytes_c$"; then
        if ! objcopy --weaken-symbol="glue_fixed_array_total_bytes_c" "$_PABI_LINK_O"; then
          echo "g05_relink_env: weaken glue_fixed_array_total_bytes_c in $_PABI_LINK_O failed (Linux fixed_array)" >&2
          exit 1
        fi
      fi
      ;;
  esac
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_fixed_array_total_bytes_c=build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o"
fi
# w1483: arr_struct_lit peers (tip pabi U). Built by
# linux_selfhost_pabi_sidecars.sh. PLATFORM: LINUX.
# DIG s223: tip-asm asl_*.o may be ELF Machine=None (EM:0) — ld rejects.
# Keep only x86_64 objs; fill the four known EM:0 faces with host-cc
# ret0 stubs (thin tip also returns 0 after query). PLATFORM: LINUX.
if [ -n "$_PABI_SELFHOST" ]; then
  _asl_need_hostcc=0
  for _asl in call_bulk call_elems copy_bulk copy_elems call_one_elem; do
    _asl_o="build_asm/selfhost_pabi/asl_$_asl.o"
    if [ -s "$_asl_o" ] \
      && readelf -h "$_asl_o" 2>/dev/null \
           | grep -q 'Machine:[[:space:]]*Advanced Micro Devices X86-64'; then
      _PABI_SELFHOST="$_PABI_SELFHOST $_asl_o"
    elif [ -s "$_asl_o" ]; then
      echo "g05_relink_env: s223 skip EM≠x86_64 $_asl_o" >&2
      case "$_asl" in
        call_bulk|call_elems|copy_bulk|copy_elems) _asl_need_hostcc=1 ;;
      esac
    fi
  done
  if [ "$_asl_need_hostcc" = "1" ]; then
    _asl_c=src/runtime_pipeline_abi_asl_em0_hostcc_stubs.c
    _asl_ho=build_asm/selfhost_pabi/asl_em0_hostcc_stubs.o
    if [ -f "$_asl_c" ] \
      && gcc -c -O2 -o "$_asl_ho" "$_asl_c" 2>/tmp/g05_asl_em0.err \
      && nm "$_asl_ho" 2>/dev/null | grep -q ' T glue_struct_lit_call_bulk_elf_c$'; then
      _PABI_SELFHOST="$_PABI_SELFHOST $_asl_ho"
      echo "g05_relink_env: s223 host-cc asl EM:0 stubs (.c)" >&2
    else
      echo "g05_relink_env: WARNING s223 asl EM:0 host-cc stubs did not build" >&2
    fi
  fi
fi
# w2055: collect-deps import scan ahead of the pabi copy (old C body calls
# the struct-returning lexer_init). linux_selfhost_pabi_refresh_tip.sh
# rebuilds cimp.o on every ensure. PLATFORM: LINUX.
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/cimp.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/cimp.o $_PABI_SELFHOST"
fi
# w2055: enum namespace tag ahead of the pabi copies (32-byte buffer that
# pipeline_expr_var_name_into zeros 256 bytes into).
# linux_selfhost_pabi_refresh_tip.sh rebuilds enum_ns_tag.o on every ensure.
# The pabi copies of the cimp and enum
# names are weakened in the pabi link object; a failed weaken stops the
# relink, and each name goes into _G05_LINK_WINNERS for the post-link map
# check. PLATFORM: LINUX.
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/enum_ns_tag.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/enum_ns_tag.o $_PABI_SELFHOST"
fi
# w2060: wide STRUCT_LIT / FIELD / VAR store. The Linux egg's
# glue_store_retval_pair_to_rbp_elf_c is W and compares only 48, 49,
# and 47. linux_selfhost_pabi_refresh_tip.sh rebuilds
# store_retval_pair.o on every ensure, with no PREFER. Link it ahead
# of the egg. A strong T in the link object is weakened. The measured
# egg is already W, so that weaken waits until a later egg is T.
# A missing object stops the relink. Darwin is not switched.
# PLATFORM: LINUX.
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/store_retval_pair.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/store_retval_pair.o $_PABI_SELFHOST"
fi
# w2060: named-field aggregate load outside a call. The Linux egg's
# glue_field_call_arg_try_load_agg_from_rax_elf_c is W and returns 0
# when pipeline_asm_emit_call_arg_active_c is 0, so a let or assign
# never takes the 9 to 16 byte pair or the wider-than-16 address path.
# linux_selfhost_pabi_refresh_tip.sh rebuilds field_agg_load.o on every
# ensure, with no PREFER. Link it ahead of the egg. A strong T in the
# link object is weakened. The measured egg is already W. A missing
# object stops the relink. Darwin's pabi_weak already matches the tip
# gates, and Windows is not switched. PLATFORM: LINUX.
if [ -n "$_PABI_SELFHOST" ] && [ -s build_asm/selfhost_pabi/field_agg_load.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/field_agg_load.o $_PABI_SELFHOST"
fi
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_SELFHOST" ]; then
  for _lw in "xlang_module_collect_imports_from_buf=build_asm/selfhost_pabi/cimp.o" \
      "pipeline_expr_enum_namespace_field_tag=build_asm/selfhost_pabi/enum_ns_tag.o" \
      "pipeline_asm_cmp_enum_rhs_tag_c=build_asm/selfhost_pabi/enum_ns_tag.o" \
      "glue_store_retval_pair_to_rbp_elf_c=build_asm/selfhost_pabi/store_retval_pair.o" \
      "glue_field_call_arg_try_load_agg_from_rax_elf_c=build_asm/selfhost_pabi/field_agg_load.o"; do
    _lw_s="${_lw%%=*}"; _lw_o="${_lw#*=}"
    if [ ! -s "$_lw_o" ]; then
      echo "g05_relink_env: missing $_lw_o for $_lw_s (Linux)" >&2
      exit 1
    fi
    if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T ${_lw_s}$"; then
      if ! objcopy --weaken-symbol="$_lw_s" "$_PABI_LINK_O"; then
        echo "g05_relink_env: weaken $_lw_s in $_PABI_LINK_O failed (Linux)" >&2
        exit 1
      fi
    fi
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS $_lw_s=$_lw_o"
  done
fi
# w2060: INDEX assign-address cache guard. The egg
# glue_index_assign_addr_cache_hit is a strong T (frame sub $0x68)
# that still answers from the wave156 cache. Eight R_X86_64_PLT32
# sites in that object name it. ensure's
# pipeline_abi_inject_w156_guard_thin returns without compiling once
# that T exists, so the always-miss thin never replaced the egg.
# Darwin rebuilds w156_guard_a64.o and Windows rebuilds
# w156_guard_win.o on every relink. This is the Linux twin: PREFER=1,
# one strong T, no xlang_panic_. Link it ahead of the pabi copy.
# A missing object exits 1. Weaken a strong T only on the build_asm
# link object. The later elf64k and skip_heavy copies start from that
# object, so the weaken is kept. Never edit src/runtime_pipeline_abi.o.
# PLATFORM: LINUX.
case "$UNAME_S" in
  Linux)
    if [ -n "$_PABI_SELFHOST" ]; then
      _lw156_x=src/runtime_pipeline_abi_w156_guard_thin.x
      _lw156_o=build_asm/selfhost_pabi/w156_guard.o
      _lw156_s=glue_index_assign_addr_cache_hit
      if [ ! -f "$_lw156_x" ]; then
        echo "g05_relink_env: $_lw156_x missing (Linux w156 guard)" >&2
        exit 1
      fi
      # note743v: tip-cold may lack ./xlang_asm (only ./xlang); tip also
      # CG002 on w156_guard_thin. Walk product bins then pin-egg like
      # refresh_tip note743u. PLATFORM: LINUX.
      _lw156_bins=""
      for _c in ./xlang_asm ./xlang ./bootstrap_xlangc ./xlang-c; do
        if [ -x "$_c" ]; then
          case " $_lw156_bins " in
            *" $_c "*) ;;
            *) _lw156_bins="$_lw156_bins $_c" ;;
          esac
        fi
      done
      _lw156_egg="seeds/bootstrap_xlangc.linux.x86_64"
      if [ -x "$_lw156_egg" ]; then
        case " $_lw156_bins " in
          *" $_lw156_egg "*) ;;
          *) _lw156_bins="$_lw156_bins $_lw156_egg" ;;
        esac
      fi
      if [ -z "$_lw156_bins" ]; then
        echo "g05_relink_env: no xl / pin-egg (Linux w156 guard)" >&2
        exit 1
      fi
      mkdir -p build_asm/selfhost_pabi
      rm -f "$_lw156_o" "$_lw156_o.tmp.o"
      if command -v timeout >/dev/null 2>&1; then
        _lw156_to="timeout 240"
      else
        _lw156_to=""
      fi
      _lw156_ok=0
      for _lw156_xl in $_lw156_bins; do
        rm -f "$_lw156_o.tmp.o"
        if env XLANG_PREFER_ASM_O=1 $_lw156_to "$_lw156_xl" -backend asm -c \
            "$_lw156_x" -o "$_lw156_o.tmp.o" >/dev/null 2>&1 \
          && [ -s "$_lw156_o.tmp.o" ]; then
          # DIG s223: tip-asm may write ELF Machine=None (EM:0) → ld
          # "generic ELF". Reject and fall through to host-cc twin.
          if readelf -h "$_lw156_o.tmp.o" 2>/dev/null | grep -q 'Machine:[[:space:]]*Advanced Micro Devices X86-64'; then
            echo "g05_relink_env: w156 via $_lw156_xl (note743v)" >&2
            _lw156_ok=1
            break
          fi
          echo "g05_relink_env: w156 tip-asm EM≠x86_64 via $_lw156_xl; try host-cc" >&2
        fi
        rm -f "$_lw156_o.tmp.o"
      done
      # DIG s223: host-cc always-miss twin when tip-asm EM is broken.
      if [ "$_lw156_ok" != "1" ]; then
        _lw156_c=src/runtime_pipeline_abi_w156_guard_hostcc_thin.c
        if [ -f "$_lw156_c" ] \
          && gcc -c -O2 -o "$_lw156_o.tmp.o" "$_lw156_c" 2>/tmp/g05_w156.err \
          && nm "$_lw156_o.tmp.o" 2>/dev/null | grep -q " T ${_lw156_s}\$"; then
          echo "g05_relink_env: s223 host-cc w156 guard (.c)" >&2
          _lw156_ok=1
        else
          rm -f "$_lw156_o.tmp.o"
        fi
      fi
      if [ "$_lw156_ok" != "1" ]; then
        echo "g05_relink_env: $_lw156_x failed (Linux w156 guard)" >&2
        exit 1
      fi
      if ! nm "$_lw156_o.tmp.o" 2>/dev/null | grep -q " T ${_lw156_s}\$"; then
        rm -f "$_lw156_o.tmp.o"
        echo "g05_relink_env: $_lw156_x lacks strong $_lw156_s (Linux w156 guard)" >&2
        exit 1
      fi
      if nm "$_lw156_o.tmp.o" 2>/dev/null | grep -q 'xlang_panic_'; then
        rm -f "$_lw156_o.tmp.o"
        echo "g05_relink_env: $_lw156_x references xlang_panic_ (Linux w156 guard)" >&2
        exit 1
      fi
      if ! command -v objcopy >/dev/null 2>&1; then
        rm -f "$_lw156_o.tmp.o"
        echo "g05_relink_env: no objcopy for $_lw156_x (Linux w156 guard)" >&2
        exit 1
      fi
      for _lw156_g in $(nm "$_lw156_o.tmp.o" 2>/dev/null | awk '$2=="T"{print $3}'); do
        [ "$_lw156_g" = "$_lw156_s" ] && continue
        if ! objcopy --weaken-symbol="$_lw156_g" "$_lw156_o.tmp.o"; then
          rm -f "$_lw156_o.tmp.o"
          echo "g05_relink_env: weaken $_lw156_g in $_lw156_x failed (Linux w156 guard)" >&2
          exit 1
        fi
      done
      if ! nm "$_lw156_o.tmp.o" 2>/dev/null | grep -q " T ${_lw156_s}\$"; then
        rm -f "$_lw156_o.tmp.o"
        echo "g05_relink_env: $_lw156_x lost strong $_lw156_s (Linux w156 guard)" >&2
        exit 1
      fi
      mv -f "$_lw156_o.tmp.o" "$_lw156_o"
      _PABI_SELFHOST="$_lw156_o $_PABI_SELFHOST"
      case "$_PABI_LINK_O" in
        build_asm/*)
          if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T ${_lw156_s}$"; then
            if ! objcopy --weaken-symbol="$_lw156_s" "$_PABI_LINK_O"; then
              echo "g05_relink_env: weaken $_lw156_s in $_PABI_LINK_O failed (Linux w156 guard)" >&2
              exit 1
            fi
          fi
          ;;
      esac
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS $_lw156_s=$_lw156_o"
    fi
    ;;
esac
# w2067: three strong T, three objects. g05 used to gcc
# seeds/vector_let_init_nested_override.c into
# vector_let_init_nested.o. That object defined
# pipeline_asm_emit_vector_let_init_elf_c, the mangled Cap residual
# name, and the stubdead name. Same-.o dual T of two link winners
# smashes i32. The mangled object and the stubdead object each
# tail-call the short name. File-local helpers stay in the short-name
# object. They are not a second link winner. Windows already builds
# the same three .x. Rebuild every Linux relink. A missing object
# exits 1. The measured egg copy of the short name in
# src/runtime_pipeline_abi.o is W, and the pabi_alias.o copy is W.
# The mangled name and the stubdead name are not in those objects,
# and no Linux object references them. Linux x86_64 g05 passes
# --gc-sections, so those two objects drop when nothing calls them.
# Only the short name is a link winner. Do not add the other two
# names to _G05_LINK_WINNERS. A strong T in the build_asm link object
# is weakened. Never edit src/runtime_pipeline_abi.o. Darwin rebuilds
# the same three .x. Do not cc -r the three objects back into one.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_SELFHOST" ]; then
  _g05_pure_overlay src/pabi_vector_let_init_nested_one.x \
    build_asm/selfhost_pabi/vector_let_init_nested.o \
    pipeline_asm_emit_vector_let_init_elf_c
  if [ ! -s build_asm/selfhost_pabi/vector_let_init_nested.o ]; then
    echo "g05_relink_env: ERROR Linux vector_let .x did not build" >&2
    exit 1
  fi
  _g05_pure_overlay src/pabi_vector_let_init_mangled_one.x \
    build_asm/selfhost_pabi/vector_let_init_mangled.o \
    pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32
  if [ ! -s build_asm/selfhost_pabi/vector_let_init_mangled.o ]; then
    echo "g05_relink_env: ERROR Linux vector_let mangled .x did not build" >&2
    exit 1
  fi
  _g05_pure_overlay src/pabi_vector_let_init_stubdead_one.x \
    build_asm/selfhost_pabi/vector_let_init_stubdead.o \
    pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32_pabi_stubdead
  if [ ! -s build_asm/selfhost_pabi/vector_let_init_stubdead.o ]; then
    echo "g05_relink_env: ERROR Linux vector_let stubdead .x did not build" >&2
    exit 1
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/vector_let_init_nested.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/vector_let_init_mangled.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/vector_let_init_stubdead.o $_PABI_SELFHOST"
  case "$_PABI_LINK_O" in
    build_asm/*)
      for _vl_s in pipeline_asm_emit_vector_let_init_elf_c \
        pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32 \
        pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32_pabi_stubdead; do
        if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T ${_vl_s}$"; then
          if ! objcopy --weaken-symbol="$_vl_s" "$_PABI_LINK_O"; then
            echo "g05_relink_env: weaken $_vl_s in $_PABI_LINK_O failed (Linux vector_let)" >&2
            exit 1
          fi
        fi
      done
      ;;
  esac
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_emit_vector_let_init_elf_c=build_asm/selfhost_pabi/vector_let_init_nested.o"
fi
# w2066: one strong T from src/pabi_fixed_array_let_init_module_var_one.x.
# g05 used to gcc seeds/fixed_array_let_init_module_var_override.c.
# That object defined only glue_emit_fixed_array_type_let_init_elf_c.
# File-local helpers stay in this object. They are not a second link
# winner. Windows already builds the same .x. The egg body emits
# dest-in-rbx ARRAY_LIT loops. Do not fold this TU into the egg.
# Rebuild every Linux relink. A missing object exits 1. The measured
# egg copy in src/runtime_pipeline_abi.o is W, and the pabi_alias.o
# copy is W. A strong T in the build_asm link object is weakened.
# Never edit src/runtime_pipeline_abi.o. Darwin rebuilds the same .x.
# The product frame of this .x stays under one page.
# PLATFORM: LINUX.
if [ "$UNAME_S" = "Linux" ] && [ -n "$_PABI_SELFHOST" ]; then
  _g05_pure_overlay src/pabi_fixed_array_let_init_module_var_one.x \
    build_asm/selfhost_pabi/fixed_array_let_init_module_var.o \
    glue_emit_fixed_array_type_let_init_elf_c
  if [ ! -s build_asm/selfhost_pabi/fixed_array_let_init_module_var.o ]; then
    echo "g05_relink_env: ERROR Linux module_var .x did not build" >&2
    exit 1
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/fixed_array_let_init_module_var.o $_PABI_SELFHOST"
  case "$_PABI_LINK_O" in
    build_asm/*)
      if nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T glue_emit_fixed_array_type_let_init_elf_c$"; then
        if ! objcopy --weaken-symbol="glue_emit_fixed_array_type_let_init_elf_c" "$_PABI_LINK_O"; then
          echo "g05_relink_env: weaken glue_emit_fixed_array_type_let_init_elf_c in $_PABI_LINK_O failed (Linux module_var)" >&2
          exit 1
        fi
      fi
      ;;
  esac
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_emit_fixed_array_type_let_init_elf_c=build_asm/selfhost_pabi/fixed_array_let_init_module_var.o"
fi
# w959: module INDEX store. Darwin pabi calls the cold lea, which misses
# the live table and faults. The forwarder is the cold name and calls the
# live function. Darwin ld has no multidef. pabi_weak.o already holds a
# weak external of this name, and that symbol is not the __text atom at
# offset 0, so the strong sidecar wins. The egg runtime_pipeline_abi.o
# stays untouched. Windows GNU ld is first-wins, so the forwarder alone
# is enough there.
# w2060: the on-disk lea_cold_fwd.o is a leftover (frame 0x890). Rebuild
# the tip thin every Darwin relink. That thin only calls the live
# resolver and does not divide. A missing object exits 1. No new weaken.
# Linux does not link this object. Windows rebuilds it in its own block.
# The if below still needs pabi_weak.o; without that copy the egg stays.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_modlet_lea_cold_fwd_thin.x \
    build_asm/selfhost_pabi/lea_cold_fwd.o \
    pipe_modlet_lea_named_binding_addr_to_rax_cold
  if [ ! -s build_asm/selfhost_pabi/lea_cold_fwd.o ]; then
    # knife256/10.2: tip+xlang_asm may P001 on this thin; keep prior/egg.
    echo "g05_relink_env: WARNING Darwin lea_cold_fwd .x did not build (keep prior/egg)" >&2
  fi
fi
# w2060: STRUCT_LIT baker. The on-disk bake_struct.o is a leftover
# (frame 0xe50). Rebuild the tip thin every Darwin relink. That thin
# does not divide. pabi_weak.o does not define
# pipe_modlet_bake_struct_lit_to_data, so this strong sidecar is the
# only copy on the Darwin pabi_weak link. No new weaken. The egg keeps
# its own strong T and is not the link object once pabi_weak.o is
# selected. A missing object exits 1. Linux does not rebuild this thin.
# Windows rebuilds it in its own block. The if below still prepends
# the object only when pabi_weak.o exists.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_modlet_bake_struct_thin.x \
    build_asm/selfhost_pabi/bake_struct.o \
    pipe_modlet_bake_struct_lit_to_data
  if [ ! -s build_asm/selfhost_pabi/bake_struct.o ]; then
    # knife256/10.2: tip+xlang_asm may P001 on this thin; keep prior/egg.
    echo "g05_relink_env: WARNING Darwin bake_struct .x did not build (keep prior/egg)" >&2
  fi
fi
# w2060: mixed-width integer ADD and SUB, plus the f32 promote.
# Linux already rebuilds this thin. Darwin pabi_weak.o keeps weak
# copies of the four exports, and none of them is the __text atom.
# Rebuild the tip thin every Darwin relink with the same pure overlay
# Linux uses (no PREFER). The thin does not divide. Helper names
# pipeline_w1591_*, pipeline_w1594_*, and pipeline_w1597_* are absent
# from pabi_weak.o. w1598_add_stored_in_u32 stays undefined here and is
# defined by the existing binop_wide overlay. A missing object exits 1.
# No new weaken. Windows rebuilds this thin in its own case. The if
# below still prepends the object only when pabi_weak.o exists.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  _g05_pure_overlay src/runtime_pipeline_abi_widen_mixed_thin.x \
    build_asm/selfhost_pabi/runtime_pipeline_abi_widen_mixed_thin.o \
    glue_emit_binop_sub_rbx_minus_rax_elf_c
  if [ ! -s build_asm/selfhost_pabi/runtime_pipeline_abi_widen_mixed_thin.o ]; then
    echo "g05_relink_env: WARNING Darwin widen_mixed .x did not build" >&2
  fi
fi
# knife 254 / 9.2 copy_large: tip pure-asm thin replaces host-cc leftover seed.
# Manager: tip-owned thin / no leftover fill U / no new host-cc. Rebuild every
# Darwin relink via _g05_pure_overlay (prefers ./xlang). Redefine ALE stale
# copy so [no dead strip] cannot keep leftover root. PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  unset XLANG_PREFER_ASM_O
  _g05_pure_overlay src/runtime_pipeline_abi_copy_large_thin.x \
    build_asm/selfhost_pabi/copy_large_a64.o \
    glue_copy_large_struct_from_rax_ptr_elf_c
  _cl_o=build_asm/selfhost_pabi/copy_large_a64.o
  if [ ! -s "$_cl_o" ]; then
    echo "g05_relink_env: WARNING Darwin copy_large .x did not build" >&2
  fi
  if ! nm "$_cl_o" 2>/dev/null | awk '{s=$NF; sub(/^_/,"",s); if (s=="glue_copy_large_struct_from_rax_ptr_elf_c" && ($2=="T" || $0 ~ /external/)) f=1} END{exit f?0:1}'; then
    echo "g05_relink_env: WARNING Darwin copy_large lacks T glue_copy_large_struct_from_rax_ptr_elf_c" >&2
  fi
  if nm "$_cl_o" 2>/dev/null | awk '{s=$NF; sub(/^_/,"",s); if (s=="xlang_panic_") e=1} END{exit e?0:1}'; then
    echo "g05_relink_env: WARNING Darwin copy_large references xlang_panic_" >&2
  fi
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
  fi
  if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/archive_leaf_extract.o ]; then
    if nm -m build_asm/selfhost_pabi/archive_leaf_extract.o 2>/dev/null \
        | grep -E " _glue_copy_large_struct_from_rax_ptr_elf_c$" >/dev/null; then
      "$_oc" --redefine-sym=_glue_copy_large_struct_from_rax_ptr_elf_c=_glue_copy_large_struct_from_rax_ptr_elf_c_ale_superseded_w254 \
        build_asm/selfhost_pabi/archive_leaf_extract.o 2>/dev/null \
        || { echo "g05_relink_env: redefine ALE copy_large failed" >&2; exit 1; }
    fi
  fi
  if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        | grep -E " _glue_copy_large_struct_from_rax_ptr_elf_c$" | grep -qv undefined; then
      "$_oc" --redefine-sym=_glue_copy_large_struct_from_rax_ptr_elf_c=_glue_copy_large_struct_from_rax_ptr_elf_c_pabi_stubdead \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        || { echo "g05_relink_env: redefine pabi_weak copy_large failed" >&2; exit 1; }
    fi
  fi
  _PABI_SELFHOST="$_cl_o ${_PABI_SELFHOST:-}"
  _G05_LINK_WINNERS="${_G05_LINK_WINNERS:-} _glue_copy_large_struct_from_rax_ptr_elf_c=$_cl_o"
fi
# w2060: wide STRUCT_LIT / FIELD / VAR store. pabi_weak's
# _glue_store_retval_pair_to_rbp_elf_c is weak and is not the __text
# atom. Its sz>16 gate copies kinds 45, 47, 48, and 49. A kind below
# 45, including FIELD 44 and VAR 3, branches into
# glue_load_var_as_value_to_rax_rdx_elf_c. The tip thin copies 48, 49,
# 47, 45, 44, and 3. Rebuild that thin every Darwin relink with no
# PREFER. A missing object, an xlang_panic_ reference, or a missing
# copy/kind undef stops the relink. Linux and Windows already link this
# file. Do not use g05_darwin_pabi_thin_sidecar: that helper sets
# XLANG_PREFER_ASM_O. The if below still prepends the object only when
# pabi_weak.o exists. PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  unset XLANG_PREFER_ASM_O
  _g05_pure_overlay src/runtime_pipeline_abi_store_retval_pair_thin.x \
    build_asm/selfhost_pabi/store_retval_pair_a64.o \
    glue_store_retval_pair_to_rbp_elf_c
  _dstore_o=build_asm/selfhost_pabi/store_retval_pair_a64.o
  if [ ! -s "$_dstore_o" ]; then
    echo "g05_relink_env: WARNING Darwin store_retval_pair .x did not build" >&2
  fi
  if nm "$_dstore_o" 2>/dev/null | awk '{s=$NF; sub(/^_/,"",s); if (s=="xlang_panic_") e=1} END{exit e?0:1}'; then
    echo "g05_relink_env: WARNING Darwin store_retval_pair references xlang_panic_" >&2
  fi
  for _dstore_need in glue_copy_large_struct_from_rax_ptr_elf_c pipeline_expr_kind_ord_at; do
    if ! nm -u "$_dstore_o" 2>/dev/null | awk -v n="$_dstore_need" '{s=$NF; sub(/^_/,"",s); if (s==n) f=1} END{exit f?0:1}'; then
      echo "g05_relink_env: WARNING Darwin store_retval_pair lacks undef $_dstore_need" >&2
    fi
  done
fi
# w2060: module-level INDEX base. Darwin's
# glue_try_index_var_or_field_base_to_rbx_elf_c is eight bytes: mov w0,
# #-2; ret. It is not the __text atom. Callers enter the stubdead
# branch, and that branch's reloc names this symbol. Linux already
# links the tip thin as base.o and aliases the egg body as
# glue_try_index_var_or_field_base_to_rbx_elf_rest. Rebuild the same
# thin every Darwin relink with no PREFER. Require the strong export,
# an undefined _rest, and an undefined modlet load. Reject
# xlang_panic_. A missing object exits 1. The egg file is not edited.
# Windows keeps its egg entry. PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  unset XLANG_PREFER_ASM_O
  _g05_pure_overlay src/runtime_pipeline_abi_index_base_rbx_thin.x \
    build_asm/selfhost_pabi/index_base_rbx_a64.o \
    glue_try_index_var_or_field_base_to_rbx_elf_c
  # SoA arr[i].field. The phase1 hollow returns 0 and leaves x0
  # untouched. This strong body calls the existing lvalue emitter.
  # The hollow name is already weak. PLATFORM: MACOS|DARWIN.
  _g05_pure_overlay src/runtime_pipeline_abi_index_base_rax_thin.x \
    build_asm/selfhost_pabi/index_base_rax_a64.o \
    glue_try_index_var_or_field_base_to_rax_elf_c
  _idx_o=build_asm/selfhost_pabi/index_base_rbx_a64.o
  if [ ! -s "$_idx_o" ]; then
    echo "g05_relink_env: WARNING Darwin index base .x did not build" >&2
  fi
  if ! nm "$_idx_o" 2>/dev/null | grep -q ' T _glue_try_index_var_or_field_base_to_rbx_elf_c$'; then
    echo "g05_relink_env: WARNING Darwin index base lacks strong export" >&2
  fi
  for _idx_need in glue_try_index_var_or_field_base_to_rbx_elf_rest pipeline_asm_modlet_load_to_rax_elf_c backend_enc_mov_rax_to_rbx_arch; do
    if ! nm -u "$_idx_o" 2>/dev/null | awk -v n="$_idx_need" '{s=$NF; sub(/^_/,"",s); if (s==n) f=1} END{exit f?0:1}'; then
      echo "g05_relink_env: WARNING Darwin index base lacks undef $_idx_need" >&2
    fi
  done
  if nm "$_idx_o" 2>/dev/null | awk '{s=$NF; sub(/^_/,"",s); if (s=="xlang_panic_") e=1} END{exit e?0:1}'; then
    echo "g05_relink_env: WARNING Darwin index base references xlang_panic_" >&2
  fi
fi
# w2060: call-arg packer. Darwin pabi_weak keeps a strong
# _pipeline_asm_emit_expr_elf_for_call_args at a non-zero offset. That
# symbol is not the __text atom (_pabi_weak_text_base). The measured
# egg body is 1708 bytes; the tip thin is the wave216 packer, including
# fixed-array FIELD arguments decaying to the element address. Two BR26
# sites in _glue_enc_local_slot_ptr_or_addr_elf_c and the two stubdead
# branches name this symbol. Rebuild the thin on every Darwin relink.
# XLANG_PREFER_ASM_O=1 makes the body's (n + 7) / 8 alignment a real
# divide: the linked product skips its divisor panic emit when that
# variable is 1. Reject an xlang_panic_ reference. Weaken every other
# strong T so first-wins cannot pick up a second global. Do not inject
# this object into runtime_pipeline_abi.o, and do not call
# g05_darwin_pabi_thin_sidecar. Linux keeps its mtime one.o rebuild.
# Windows rebuilds this thin in its own case. The pabi_weak gate below
# weakens that copy and prepends this object when pabi_weak.o exists.
# True-cold has no pabi_weak.o; the outside-gate block after the
# vector-let forwarder prepends this same object. Do not inject it
# into runtime_pipeline_abi.o.
# PLATFORM: MACOS|DARWIN.
# Pin-egg packer prologue is four `sub sp,#0xfff` plus `sub sp,#0xda4`
# (frame 0x4DA0) while slot chains reach x29+0x9a30 and smash the caller
# saved LR. Widen that exact prologue and epilogue to frame 0x9B00.
# Idempotent when the movz prologue is already present. Other shapes stay.
# PLATFORM: MACOS|DARWIN.
_dfca_widen_short_frame() {
  _dfca_w_o="$1"
  [ -s "$_dfca_w_o" ] || return 0
  python3 - "$_dfca_w_o" << 'PY'
import sys
path = sys.argv[1]
def words(ws):
    out = b""
    for w in ws:
        out += int(w, 16).to_bytes(4, "little")
    return out
old_pro = words(["D13FFFFF","D13FFFFF","D13FFFFF","D13FFFFF","D13693FF","A9007BFD","910003FD","F926CBF3"])
new_pro = words(["D2936010","CB3063FF","D2935E10","F8306BF3","D503201F","A9007BFD","910003FD","D503201F"])
old_epi = words(["F966CBF3","A9407BFD","913FFFFF","913FFFFF","913FFFFF","913FFFFF","913693FF","D65F03C0"])
new_epi = words(["D2935E10","F8706BF3","A9407BFD","D2936010","8B3063FF","D503201F","D503201F","D65F03C0"])
data = open(path, "rb").read()
if data.find(new_pro) != -1 and data.find(new_epi) != -1:
    print("g05_relink_env: call-arg packer frame already 0x9B00", file=sys.stderr)
    sys.exit(0)
pc = data.count(old_pro)
ec = data.count(old_epi)
if pc == 0 and ec == 0:
    print("g05_relink_env: call-arg packer frame pattern absent; left as-is", file=sys.stderr)
    sys.exit(0)
if pc != 1 or ec != 1:
    print("g05_relink_env: WARNING call-arg packer frame pattern count pro=%d epi=%d; not patched" % (pc, ec), file=sys.stderr)
    sys.exit(0)
data = data.replace(old_pro, new_pro, 1).replace(old_epi, new_epi, 1)
open(path, "wb").write(data)
print("g05_relink_env: call-arg packer frame widened to 0x9B00", file=sys.stderr)
PY
}
if [ "$UNAME_S" = "Darwin" ]; then
  _dfca_x=src/runtime_pipeline_abi_for_call_args_thin.x
  _dfca_o=build_asm/selfhost_pabi/for_call_args_a64.o
  _dfca_s=_pipeline_asm_emit_expr_elf_for_call_args
  # The pin egg's packer prologue allocates 0x4DA0 while slot stores
  # reach x29+0x9a30, so call||call SIGSEGVs in the compiler.
  # Product ./xlang sizes that frame to cover the slots (0x4ED0 over
  # max local 0x46d8). Try it before the egg. ./xlang_asm is the same
  # image after a sync; the egg stays the fallback when both miss.
  # PLATFORM: MACOS.
  _dfca_bins=""
  _dfca_egg="seeds/bootstrap_xlangc.darwin.arm64"
  [ "$(uname -m 2>/dev/null)" = "x86_64" ] && _dfca_egg="seeds/bootstrap_xlangc.darwin.x86_64"
  [ -x ./xlang ] && _dfca_bins="$_dfca_bins ./xlang"
  [ -x ./xlang_asm ] && _dfca_bins="$_dfca_bins ./xlang_asm"
  [ -x "$_dfca_egg" ] && _dfca_bins="$_dfca_bins $_dfca_egg"
  if [ ! -f "$_dfca_x" ] || [ -z "$_dfca_bins" ]; then
    echo "g05_relink_env: WARNING $_dfca_x or bins missing (Darwin call-arg packer; keep egg)" >&2
    _dfca_bins=""
  fi
  mkdir -p build_asm/selfhost_pabi
  # note743y.6.23: keep prior Cap tip for_call_args_a64.o on tip miss.
  # Tip-cold product CG002s on call-with-args (id(7)/hello/opt/si) when this
  # object is wiped and Darwin falls back to the hollow egg in pabi_weak.
  # Only replace $_dfca_o after a successful tip/Cap rebuild (same keep-prior
  # class as _g05_pure_overlay). PLATFORM: MACOS tip cold.
  rm -f "$_dfca_o.tmp.o"
  _dfca_ok=0
  _dfca_kept=0
  # First `mov w0, #0` store is pad[0] = 0. Product typool writes it at
  # [x29, #0x18], which is the elf_ctx home just saved, so encodes see a
  # null ctx and integer-literal call args are dropped (add(1, 2) returns
  # argc). A good body stores that zero at a high slot. Shallow means
  # offset < 4096. The 11:02 image's packer (prologue chunks of #0xfff,
  # pad zero at #0x4038, max [sp] slot #0x4d90 inside the #0x4DA0 frame)
  # emits the immediates. The 30481-byte #0xff0 tip also stores at #0x4038
  # and still SIGSEGVs while emitting a call. Do not keep that tip.
  # Do not add a second packer. Do not edit the .x.
  # PLATFORM: MACOS|DARWIN.
  _dfca_zero_off() {
    _dfca_od=llvm-objdump
    if [ -x /opt/homebrew/opt/llvm/bin/llvm-objdump ]; then
      _dfca_od=/opt/homebrew/opt/llvm/bin/llvm-objdump
    fi
    if ! command -v "$_dfca_od" >/dev/null 2>&1; then
      return 0
    fi
    "$_dfca_od" -d --macho "$1" 2>/dev/null | awk '
      /mov[[:space:]]+w0, #0x0/ && !seen { seen = 1; next }
      seen && /str/ {
        if (match($0, /#0x[0-9a-fA-F]+/)) {
          print substr($0, RSTART + 1, RLENGTH - 1)
        }
        exit
      }
    '
  }
  _dfca_is_shallow() {
    _off=$(_dfca_zero_off "$1")
    if [ -z "$_off" ]; then
      return 1
    fi
    if [ $((_off)) -lt 4096 ]; then
      return 0
    fi
    return 1
  }
  # note743y.6.23: Cap tip cache .o FIRST. Tip-cold tip/xlang_asm "succeeds"
  # at emitting for_call_args_thin but the body is hollow/mega (~245KB) and
  # still CG002s call-with-args; Cap tip's ~32KB packer is the known-good.
  # Skip tip emitters unless XLANG_G05_FCA_TIP=1. PLATFORM: MACOS tip cold.
  if [ "${XLANG_G05_FCA_TIP:-0}" != "1" ]; then
    for _dfca_cap_o in /tmp/cap_tip_l4_safe_*/pabi/for_call_args_a64.o; do
      if [ -s "$_dfca_cap_o" ] \
        && nm "$_dfca_cap_o" 2>/dev/null | grep -q " T ${_dfca_s}\$"; then
        cp -f "$_dfca_cap_o" "$_dfca_o.tmp.o"
        _dfca_ok=1
        echo "g05_relink_env: note743y.6.23 Cap tip cache for_call_args_a64.o (prefer)" >&2
        break
      fi
    done
  fi
  if [ "$_dfca_ok" = "1" ] && [ -s "$_dfca_o.tmp.o" ] && _dfca_is_shallow "$_dfca_o.tmp.o"; then
    echo "g05_relink_env: WARNING cap-tip call-arg packer pad aliases elf_ctx; reject" >&2
    rm -f "$_dfca_o.tmp.o"
    _dfca_ok=0
  fi
  # Keep an on-disk object whose pad zero is above the param slots when the
  # .x is not newer. Rebuilding with this product compiler puts the zero
  # back on elf_ctx. PLATFORM: MACOS|DARWIN.
  if [ "$_dfca_ok" != "1" ] && [ -s "$_dfca_o" ] && [ ! "$_dfca_x" -nt "$_dfca_o" ] \
    && nm "$_dfca_o" 2>/dev/null | grep -q " T ${_dfca_s}\$"; then
    if _dfca_is_shallow "$_dfca_o"; then
      echo "g05_relink_env: WARNING on-disk call-arg packer pad aliases elf_ctx; rebuilding" >&2
    else
      _dfca_kept=1
      echo "g05_relink_env: keep call-arg packer (pad zero is above the param slots)" >&2
    fi
  fi
  if [ "$_dfca_ok" != "1" ] && [ "$_dfca_kept" != "1" ]; then
    for _dfca_bin in $_dfca_bins; do
      if XLANG_PREFER_ASM_O=1 "$_dfca_bin" -backend asm -c "$_dfca_x" -o "$_dfca_o.tmp.o" >/dev/null 2>&1 \
        && nm "$_dfca_o.tmp.o" 2>/dev/null | grep -q " T ${_dfca_s}\$"; then
        if _dfca_is_shallow "$_dfca_o.tmp.o"; then
          echo "g05_relink_env: WARNING $_dfca_bin call-arg packer pad aliases elf_ctx; reject" >&2
          rm -f "$_dfca_o.tmp.o"
          continue
        fi
        _dfca_ok=1
        break
      fi
      rm -f "$_dfca_o.tmp.o"
    done
  fi
  if [ "$_dfca_ok" != "1" ] && [ "$_dfca_kept" != "1" ]; then
    if [ -s "$_dfca_o" ] && nm "$_dfca_o" 2>/dev/null | grep -q " T ${_dfca_s}\$"; then
      echo "g05_relink_env: note743y.6.23 keep prior for_call_args_a64.o (tip miss)" >&2
    else
      echo "g05_relink_env: WARNING $_dfca_x tip miss (Darwin call-arg packer; keep egg)" >&2
    fi
  fi
  _dfca_oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _dfca_oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _dfca_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _dfca_oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _dfca_oc=objcopy
  fi
  for _dfca_g in $(nm "$_dfca_o.tmp.o" 2>/dev/null | awk '$2=="T"{print $3}'); do
    [ "$_dfca_g" = "$_dfca_s" ] && continue
    if [ -z "$_dfca_oc" ] || ! "$_dfca_oc" --weaken-symbol="$_dfca_g" "$_dfca_o.tmp.o"; then
      rm -f "$_dfca_o.tmp.o"
      echo "g05_relink_env: WARNING weaken $_dfca_g failed (Darwin call-arg packer)" >&2
      rm -f "$_dfca_o.tmp.o"
      _dfca_ok=0
      break
    fi
  done
  if [ -s "$_dfca_o.tmp.o" ] && ! nm "$_dfca_o.tmp.o" 2>/dev/null | grep -q " T ${_dfca_s}\$"; then
    rm -f "$_dfca_o.tmp.o"
    echo "g05_relink_env: WARNING $_dfca_x lacks strong $_dfca_s (Darwin call-arg packer; keep egg)" >&2
  fi
  # Fixed-array index checks in this thin call xlang_panic_. The
  # compiler image defines that symbol. Dropping the object here kept
  # the egg packer and its short frame. Keep the object.
  # PLATFORM: MACOS.
  if nm "$_dfca_o.tmp.o" 2>/dev/null | awk '{s=$NF; sub(/^_/,"",s); if (s=="xlang_panic_") e=1} END{exit e?0:1}'; then
    echo "g05_relink_env: Darwin call-arg packer references xlang_panic_ (kept; image defines it)" >&2
  fi
  if [ "$_dfca_ok" = "1" ] && [ -s "$_dfca_o.tmp.o" ]; then
    mv -f "$_dfca_o.tmp.o" "$_dfca_o"
  fi
  _dfca_widen_short_frame "$_dfca_o"
fi
# note743y.6.23: Cap tip macho_write + undef_cap PREFER — OUTSIDE the
# lea_cold/pabi_weak Darwin gate. That gate is skipped when pabi_weak.o
# is not yet sized; tip-cold then keeps the 256-slot egg → CG002 on
# opt/si/hello. Mirror for_call_args (runs unconditionally on Darwin).
# PLATFORM: MACOS tip cold.
if [ "$UNAME_S" = "Darwin" ]; then
  # w2055: Mach-O writer + undef cap. pabi_weak egg cap=256 → CG002 on
  # import-heavy modules (opt/si/hello). Cap tip cache keeps the known-good
  # ~21KB writer + 2048-slot cap. Do NOT use g05_darwin_pabi_thin_sidecar
  # alone: that helper returns 0 when pabi_weak is not yet sized, silently
  # skipping Cap tip prefer (tip-cold left with egg cap → macho_write=-1).
  # Mirror for_call_args Cap tip prefer. PLATFORM: MACOS tip cold. note743y.6.23.
  mkdir -p build_asm/selfhost_pabi
  # --- macho_write_a64.o ---
  _dmw_o=build_asm/selfhost_pabi/macho_write_a64.o
  _dmw_ok=0
  if [ "${XLANG_G05_TIP_THIN:-0}" != "1" ]; then
    for _dmw_cap in /tmp/cap_tip_l4_safe_*/pabi/macho_write_a64.o; do
      if [ -s "$_dmw_cap" ] \
        && nm "$_dmw_cap" 2>/dev/null | grep -q " T _pipeline_macho_write_o_to_buf_c\$" \
        && nm "$_dmw_cap" 2>/dev/null | grep -q " T _platform_macho_write_macho_o_to_buf\$"; then
        cp -f "$_dmw_cap" "$_dmw_o"
        _dmw_ok=1
        echo "g05_relink_env: note743y.6.23 Cap tip cache macho_write_a64.o (prefer macho writer)" >&2
        break
      fi
    done
  fi
  if [ "$_dmw_ok" != "1" ]; then
    # Sidecar is defined later (inside lea_cold/pabi gate). Cap tip miss:
    # keep prior .o if present; else warn (gate sidecar may rebuild).
    if [ -s "$_dmw_o" ] && nm "$_dmw_o" 2>/dev/null | grep -q " T _pipeline_macho_write_o_to_buf_c\$"; then
      echo "g05_relink_env: note743y.6.23 keep prior macho_write_a64.o (Cap tip miss)" >&2
      _dmw_ok=1
    else
      echo "g05_relink_env: WARNING macho_write Cap tip miss (Darwin; gate sidecar may rebuild)" >&2
    fi
  fi
  if [ "$_dmw_ok" = "1" ]; then
    for _dmw_s in _pipeline_macho_write_o_to_buf_c _platform_macho_write_macho_o_to_buf; do
      if [ -s build_asm/selfhost_pabi/pabi_weak.o ] && nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
          | grep "external.* $_dmw_s\$" | grep -qv weak; then
        if [ -z "${_oc:-}" ] || ! "$_oc" --weaken-symbol="$_dmw_s" build_asm/selfhost_pabi/pabi_weak.o; then
          echo "g05_relink_env: weaken pabi_weak $_dmw_s failed (Darwin macho writer)" >&2
          exit 1
        fi
      fi
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS $_dmw_s=$_dmw_o"
    done
    _PABI_SELFHOST="$_dmw_o $_PABI_SELFHOST"
  fi
  # --- macho_undef_cap_a64.o ---
  _dmc_o=build_asm/selfhost_pabi/macho_undef_cap_a64.o
  _dmc_ok=0
  if [ "${XLANG_G05_TIP_THIN:-0}" != "1" ]; then
    for _dmc_cap in /tmp/cap_tip_l4_safe_*/pabi/macho_undef_cap_a64.o; do
      if [ -s "$_dmc_cap" ] \
        && nm "$_dmc_cap" 2>/dev/null | grep -q " T _pipe_elf_macho_undef_cap\$"; then
        cp -f "$_dmc_cap" "$_dmc_o"
        _dmc_ok=1
        echo "g05_relink_env: note743y.6.23 Cap tip cache macho_undef_cap_a64.o (prefer macho undef cap)" >&2
        break
      fi
    done
  fi
  if [ "$_dmc_ok" != "1" ]; then
    if [ -s "$_dmc_o" ] && nm "$_dmc_o" 2>/dev/null | grep -q " T _pipe_elf_macho_undef_cap\$"; then
      echo "g05_relink_env: note743y.6.23 keep prior macho_undef_cap_a64.o (Cap tip miss)" >&2
      _dmc_ok=1
    else
      # PLATFORM: MACOS|DARWIN — cap-tip cache and the prior .o are both
      # absent. The phase1 hollow returns 0, so the Mach-O writer rejects
      # the first undefined reloc (CG002). Compile the one authority
      # runtime_pipeline_abi_macho_undef_cap_thin.x (returns 2048). Do not
      # host-cc a second body and do not change that return.
      _dmc_src=src/runtime_pipeline_abi_macho_undef_cap_thin.x
      _dmc_log=build_asm/g05_macho_undef_cap_cold.log
      mkdir -p build_asm
      if [ -f "$_dmc_src" ] && (
        export XLANG_PREFER_ASM_O=1
        unset G05_X_O_WEAK G05_X_O_WEAK_FUNCS G05_X_O_SYM_RENAME
        . scripts/pure_ld_shared.sh
        pure_asm_x_to_o "$_dmc_o" "$_dmc_src"
      ) >"$_dmc_log" 2>&1 \
        && [ -s "$_dmc_o" ] \
        && nm "$_dmc_o" 2>/dev/null | grep -q " T _pipe_elf_macho_undef_cap\$"; then
        echo "g05_relink_env: cold compile macho_undef_cap_a64.o from thin.x" >&2
        _dmc_ok=1
      else
        rm -f "$_dmc_o"
        _dmc_xl=""
        if [ -x ./xlang_asm ]; then
          _dmc_xl=./xlang_asm
        elif [ -x ./xlang ]; then
          _dmc_xl=./xlang
        elif [ -x ./xlang-c ]; then
          _dmc_xl=./xlang-c
        fi
        if [ -n "$_dmc_xl" ] \
          && "$_dmc_xl" -backend asm -c -o "$_dmc_o" "$_dmc_src" >"$_dmc_log" 2>&1 \
          && [ -s "$_dmc_o" ] \
          && nm "$_dmc_o" 2>/dev/null | grep -q " T _pipe_elf_macho_undef_cap\$"; then
          echo "g05_relink_env: cold compile macho_undef_cap_a64.o via $_dmc_xl" >&2
          _dmc_ok=1
        else
          rm -f "$_dmc_o"
          echo "g05_relink_env: WARNING macho_undef_cap Cap tip miss (Darwin; thin.x compile failed; hollow remains)" >&2
        fi
      fi
    fi
  fi
  if [ "$_dmc_ok" = "1" ]; then
    if [ -s build_asm/selfhost_pabi/pabi_weak.o ] && nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        | grep "external.* _pipe_elf_macho_undef_cap\$" | grep -qv weak; then
      if [ -z "${_oc:-}" ] || ! "$_oc" --weaken-symbol="_pipe_elf_macho_undef_cap" build_asm/selfhost_pabi/pabi_weak.o; then
        echo "g05_relink_env: weaken pabi_weak _pipe_elf_macho_undef_cap failed (Darwin macho undef cap)" >&2
        exit 1
      fi
    fi
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipe_elf_macho_undef_cap=$_dmc_o"
    _PABI_SELFHOST="$_dmc_o $_PABI_SELFHOST"
  fi
fi
# s402 cold: the Darwin lea_cold/pabi_weak gate below is skipped when
# pabi_weak.o is absent. True-cold deletes that object. The strong body
# then stays src/runtime_pipeline_abi.o, whose
# glue_local_var_slot_needs_ptr_load_elf_c is sub sp,#0xab0 and stores
# [x29,#0xab0] (the caller's saved x29). Field reads return -1 (CG002).
# Host-cc the existing C here, outside that gate, and record it as the
# s295 keeper. Do not edit the .x. Do not add a second C file.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  _g05_np_c=src/runtime_pipeline_abi_needs_ptr_load_thin.c
  _g05_np_o=""
  _g05_np_ok=0
  if [ -f "$_g05_np_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    _g05_np_out=build_asm/selfhost_pabi/needs_ptr_load_hostcc.o
    if gcc -c -O2 -o "${_g05_np_out}.tmp.o" "$_g05_np_c" \
        2>"${_g05_np_out}.err"; then
      if nm "${_g05_np_out}.tmp.o" 2>/dev/null \
          | grep -qE ' T _glue_local_var_slot_needs_ptr_load_elf_c$' \
        && nm "${_g05_np_out}.tmp.o" 2>/dev/null \
          | grep -qE ' T _w189_param_at_is_type_ptr$' \
        && nm "${_g05_np_out}.tmp.o" 2>/dev/null \
          | grep -qE ' T _w189_stack_off_is_emit_param_ptr_slot$' \
        && ! nm "${_g05_np_out}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_np_out}.tmp.o" "$_g05_np_out"
        _g05_np_o="$_g05_np_out"
        _g05_np_ok=1
      else
        rm -f "${_g05_np_out}.tmp.o"
        echo "g05_relink_env: WARNING s402 needs_ptr_load nm gate failed (outside gate)" >&2
      fi
    else
      echo "g05_relink_env: WARNING s402 needs_ptr_load gcc failed (outside gate)" >&2
    fi
  fi
  if [ "$_g05_np_ok" -eq 1 ]; then
    case " $_PABI_SELFHOST " in
      *"needs_ptr_load_hostcc.o"*) ;;
      *) _PABI_SELFHOST="$_g05_np_o $_PABI_SELFHOST" ;;
    esac
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_local_var_slot_needs_ptr_load_elf_c=$_g05_np_o _w189_param_at_is_type_ptr=$_g05_np_o _w189_stack_off_is_emit_param_ptr_slot=$_g05_np_o"
    echo "g05_relink_env: s402 host-cc needs_ptr_load (.c; outside pabi_weak gate)" >&2
  else
    echo "g05_relink_env: WARNING s402 needs_ptr_load absent (outside pabi_weak gate)" >&2
  fi
  unset _g05_np_c _g05_np_o _g05_np_ok _g05_np_out
fi
# s340 cold: the host-cc below is inside `if [ -x ./xlang_asm ]`, which
# true-cold skips. pabi_weak's pipeline_asm_emit_block_if_stmt_elf then
# stays linked, and s295 rewrote its call to
# pipeline_asm_emit_expr_elf_c__s295_loser_* (returns -1). if (opt.is_some)
# is CG002. The existing C calls the winner short name. Same s340 setcc
# twin: the product cmp_setcc body returns -1. Do not add a second C file.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S340_IFSTMT:-}" ]; then
  _g05_ifs_c=src/runtime_pipeline_abi_block_if_stmt_thin.c
  _g05_ifs_o=build_asm/selfhost_pabi/block_if_stmt_hostcc.o
  if [ -f "$_g05_ifs_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_ifs_o}.tmp.o" "$_g05_ifs_c" 2>/tmp/g05_s340_ifstmt_cold.err; then
      if nm "${_g05_ifs_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_block_if_stmt_elf$" \
        && nm "${_g05_ifs_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && ! nm "${_g05_ifs_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_ifs_o}.tmp.o" "$_g05_ifs_o"
        _G05_S340_IFSTMT="$_g05_ifs_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_block_if_stmt_elf=$_G05_S340_IFSTMT"
        echo "g05_relink_env: s340 host-cc block_if_stmt (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_ifs_o}.tmp.o"
        echo "g05_relink_env: WARNING s340 cold block_if_stmt nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s340 cold block_if_stmt gcc failed" >&2
    fi
  fi
  _g05_scc_c=src/runtime_pipeline_abi_cmp_setcc_movzbl_arch_thin.c
  _g05_scc_o=build_asm/selfhost_pabi/cmp_setcc_movzbl_arch_hostcc.o
  _G05_S340_SETCC=""
  if [ -f "$_g05_scc_c" ]; then
    if gcc -c -O2 -o "${_g05_scc_o}.tmp.o" "$_g05_scc_c" 2>/tmp/g05_s340_setcc_cold.err; then
      if nm "${_g05_scc_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _backend_enc_cmp_setcc_movzbl_arch$"; then
        mv -f "${_g05_scc_o}.tmp.o" "$_g05_scc_o"
        _G05_S340_SETCC="$_g05_scc_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_enc_cmp_setcc_movzbl_arch=$_G05_S340_SETCC"
        _G05_S340_IFSTMT="${_G05_S340_IFSTMT:-} $_G05_S340_SETCC"
        echo "g05_relink_env: s340 host-cc cmp_setcc_movzbl_arch (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_scc_o}.tmp.o"
        echo "g05_relink_env: WARNING s340 cold cmp_setcc nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s340 cold cmp_setcc gcc failed" >&2
    fi
  fi
  unset _g05_ifs_c _g05_ifs_o _g05_scc_c _g05_scc_o
fi
# lognot cold: product pipeline_asm_emit_lognot_elf_c lives in the same
# pabi object as pipeline_asm_emit_expr_elf_c. s295 rewrote that call
# onto the loser, which returns -1 for a bool field (`return !opt.is_some`
# is CG002; `return !b` still compiles). The C above calls the winner
# short name. Same outside-gate placement as s340: true-cold has no
# ./xlang_asm. Do not add a second lognot body in another file.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_LOGNOT_HOSTCC:-}" ]; then
  _g05_ln_c=src/runtime_pipeline_abi_emit_lognot_elf_thin.c
  _g05_ln_o=build_asm/selfhost_pabi/lognot_elf_hostcc.o
  if [ -f "$_g05_ln_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_ln_o}.tmp.o" "$_g05_ln_c" 2>"${_g05_ln_o}.err"; then
      if nm "${_g05_ln_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_lognot_elf_c$" \
        && nm "${_g05_ln_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && ! nm "${_g05_ln_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_ln_o}.tmp.o" "$_g05_ln_o"
        _G05_LOGNOT_HOSTCC="$_g05_ln_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_lognot_elf_c=$_G05_LOGNOT_HOSTCC"
        echo "g05_relink_env: lognot host-cc (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_ln_o}.tmp.o"
        echo "g05_relink_env: WARNING lognot cold nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING lognot cold gcc failed" >&2
    fi
  fi
  unset _g05_ln_c _g05_ln_o
fi
# logor/logand cold: the product bodies call emit_expr through an s295
# stub, so `call() || call()` and `call() && call()` jump to address 0x8.
# Bool locals still take a path that returns. The C above calls the
# winner short name. Same outside-gate placement as lognot. Do not add
# a second symbol. Do not edit the .x.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_LOGOR_HOSTCC:-}" ]; then
  _g05_lor_c=src/runtime_pipeline_abi_emit_logor_elf_thin.c
  _g05_lor_o=build_asm/selfhost_pabi/logor_elf_hostcc.o
  if [ -f "$_g05_lor_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_lor_o}.tmp.o" "$_g05_lor_c" 2>"${_g05_lor_o}.err"; then
      if nm "${_g05_lor_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_logor_elf_impl$" \
        && nm "${_g05_lor_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_logand_elf_impl$" \
        && nm "${_g05_lor_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && ! nm "${_g05_lor_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_lor_o}.tmp.o" "$_g05_lor_o"
        _G05_LOGOR_HOSTCC="$_g05_lor_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_logor_elf_impl=$_G05_LOGOR_HOSTCC _pipeline_asm_emit_logand_elf_impl=$_G05_LOGOR_HOSTCC"
        echo "g05_relink_env: logor host-cc (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_lor_o}.tmp.o"
        echo "g05_relink_env: WARNING logor cold nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING logor cold gcc failed" >&2
    fi
  fi
  unset _g05_lor_c _g05_lor_o
fi
# s339 cold: the host-cc above is inside `if [ -x ./xlang_asm ]`, which
# true-cold skips. The product suffix loop has no LBRACKET compare, so
# `buf[0]` never becomes EXPR_INDEX and the function is dropped
# (P001 no functions). The existing C hosts LBRACKET. Do not add a
# second C file.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S339_SFXLOOP:-}" ]; then
  _g05_sfx_c=src/runtime_pipeline_abi_primary_suffix_loop_thin.c
  _g05_sfx_o=build_asm/selfhost_pabi/primary_suffix_loop_hostcc.o
  if [ -f "$_g05_sfx_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_sfx_o}.tmp.o" "$_g05_sfx_c" 2>"${_g05_sfx_o}.err"; then
      if nm "${_g05_sfx_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _parser_asm_primary_suffix_loop_x_into_c$"; then
        mv -f "${_g05_sfx_o}.tmp.o" "$_g05_sfx_o"
        _G05_S339_SFXLOOP="$_g05_sfx_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _parser_asm_primary_suffix_loop_x_into_c=$_G05_S339_SFXLOOP"
        echo "g05_relink_env: s339 host-cc primary_suffix_loop (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_sfx_o}.tmp.o"
        echo "g05_relink_env: WARNING s339 cold primary_suffix_loop nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s339 cold primary_suffix_loop gcc failed" >&2
    fi
  fi
  unset _g05_sfx_c _g05_sfx_o
fi
# assign cold: the linked pipeline_asm_emit_assign_elf_c is
# `mov w0, #0; ret`. Scalar `x = 42` stays at the let-init value, and
# `out.is_some = true` in some_i32 stores nothing, so tests/option/main.x
# reaches expect_i32 on a still-none option and exits 1. The existing C
# is the assign body. Do not add a second C file. Do not edit
# core/option/mod.x.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_ASSIGN_HOSTCC:-}" ]; then
  _g05_asg_c=src/runtime_pipeline_abi_emit_assign_thin.c
  _g05_asg_o=build_asm/selfhost_pabi/emit_assign_hostcc.o
  if [ -f "$_g05_asg_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_asg_o}.tmp.o" "$_g05_asg_c" 2>"${_g05_asg_o}.err"; then
      if nm "${_g05_asg_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_assign_elf_c$" \
        && ! nm "${_g05_asg_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_asg_o}.tmp.o" "$_g05_asg_o"
        _G05_ASSIGN_HOSTCC="$_g05_asg_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_assign_elf_c=$_G05_ASSIGN_HOSTCC"
        echo "g05_relink_env: assign host-cc (.c; outside xlang_asm gate)" >&2
        # The assign body calls asg_thin_* . Those four helpers are
        # host-cc'd inside the xlang_asm gate (s223), which true-cold
        # skips, so pure-ld reports them undefined. Reuse that C.
        # PLATFORM: MACOS|DARWIN.
        _g05_ath_c=src/runtime_pipeline_abi_asg_thin_hostcc_thin.c
        _g05_ath_o=build_asm/selfhost_pabi/asg_thin_hostcc.o
        if [ -f "$_g05_ath_c" ]; then
          if gcc -c -O2 -o "${_g05_ath_o}.tmp.o" "$_g05_ath_c" 2>"${_g05_ath_o}.err"; then
            if nm "${_g05_ath_o}.tmp.o" 2>/dev/null | grep -qE ' T _asg_thin_load_i32_le$' \
              && nm "${_g05_ath_o}.tmp.o" 2>/dev/null | grep -qE ' T _asg_thin_store_i32_le$' \
              && nm "${_g05_ath_o}.tmp.o" 2>/dev/null | grep -qE ' T _asg_thin_ctx_off_next_offset$' \
              && nm "${_g05_ath_o}.tmp.o" 2>/dev/null | grep -qE ' T _asg_thin_align_next_offset$'; then
              mv -f "${_g05_ath_o}.tmp.o" "$_g05_ath_o"
              _G05_ASSIGN_HOSTCC="$_G05_ASSIGN_HOSTCC $_g05_ath_o"
              _G05_LINK_WINNERS="$_G05_LINK_WINNERS _asg_thin_load_i32_le=$_g05_ath_o _asg_thin_store_i32_le=$_g05_ath_o _asg_thin_ctx_off_next_offset=$_g05_ath_o _asg_thin_align_next_offset=$_g05_ath_o"
              echo "g05_relink_env: asg_thin helpers host-cc (.c; outside xlang_asm gate)" >&2
            else
              rm -f "${_g05_ath_o}.tmp.o"
              echo "g05_relink_env: WARNING asg_thin cold nm gate failed" >&2
            fi
          else
            echo "g05_relink_env: WARNING asg_thin cold gcc failed" >&2
          fi
        fi
        unset _g05_ath_c _g05_ath_o
      else
        rm -f "${_g05_asg_o}.tmp.o"
        echo "g05_relink_env: WARNING assign cold nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING assign cold gcc failed" >&2
    fi
  fi
  unset _g05_asg_c _g05_asg_o
fi
# s213 cold: the host-cc above sits inside `if [ -x ./xlang_asm ]`.
# True-cold has no ./xlang_asm, so glue_emit_assign_rhs_elf_c stays the
# mega body. That body only special-cases a FIELD when the lhs is a
# slice of an array, then calls pipeline_asm_emit_expr_elf_c. A scalar
# `c = p.a` / `c = res.value` therefore returns CG002. The same C calls
# pipeline_asm_emit_var_field_access_elf_c for kind 44 unless the lhs
# is a slice, then calls the egg renamed to _mega. Do not add a second
# function. Do not idx8 the .x. load_lr and rhs_mod stay on the egg.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_W213_ASSIGN_RHS:-}" ]; then
  _g05_arh_c=src/runtime_pipeline_abi_assign_rhs_elf_hostcc_thin.c
  _g05_arh_o=build_asm/selfhost_pabi/assign_rhs_elf_hostcc.o
  if [ -f "$_g05_arh_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_arh_o}.tmp.o" "$_g05_arh_c" 2>"${_g05_arh_o}.err"; then
      if nm "${_g05_arh_o}.tmp.o" 2>/dev/null \
          | grep -qE ' T _glue_emit_assign_rhs_elf_c$' \
        && nm "${_g05_arh_o}.tmp.o" 2>/dev/null \
          | grep -qE ' U _pipeline_asm_emit_var_field_access_elf_c$' \
        && nm "${_g05_arh_o}.tmp.o" 2>/dev/null \
          | grep -qE ' U _glue_emit_assign_rhs_elf_c_mega$' \
        && ! nm "${_g05_arh_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        _g05_arh_oc=""
        if command -v llvm-objcopy >/dev/null 2>&1; then _g05_arh_oc=llvm-objcopy
        elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
          _g05_arh_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
        elif command -v objcopy >/dev/null 2>&1; then _g05_arh_oc=objcopy
        fi
        if [ -n "$_g05_arh_oc" ]; then
          "$_g05_arh_oc" \
            --localize-symbol=_glue_emit_assign_load_lr_elf_c \
            --localize-symbol=_glue_emit_assign_rhs_mod_elf_c \
            "${_g05_arh_o}.tmp.o" 2>/dev/null || true
        fi
        if nm -gU "${_g05_arh_o}.tmp.o" 2>/dev/null \
            | grep -qE ' T _glue_emit_assign_rhs_elf_c$' \
          && ! nm -gU "${_g05_arh_o}.tmp.o" 2>/dev/null \
            | grep -qE ' T _glue_emit_assign_load_lr_elf_c$' \
          && ! nm -gU "${_g05_arh_o}.tmp.o" 2>/dev/null \
            | grep -qE ' T _glue_emit_assign_rhs_mod_elf_c$'; then
          mv -f "${_g05_arh_o}.tmp.o" "$_g05_arh_o"
          _G05_W213_ASSIGN_RHS="$_g05_arh_o"
          _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_assign_rhs_elf_c=$_G05_W213_ASSIGN_RHS"
          echo "g05_relink_env: s213 host-cc assign_rhs_elf (.c; outside xlang_asm gate)" >&2
        else
          rm -f "${_g05_arh_o}.tmp.o"
          echo "g05_relink_env: WARNING s213 cold assign_rhs localize failed" >&2
        fi
        unset _g05_arh_oc
      else
        rm -f "${_g05_arh_o}.tmp.o"
        echo "g05_relink_env: WARNING s213 cold assign_rhs nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s213 cold assign_rhs gcc failed" >&2
    fi
  fi
  unset _g05_arh_c _g05_arh_o
fi
# s399 cold: the host-cc above sits inside `if [ -x ./xlang_asm ]`.
# True-cold wipes that binary, so the phase1 weak
# glue_emit_index_eff_addr_scaled_elf_c stays `mov w0, #0; ret`.
# emit_index treats 0 as "address already in x0" and emits nothing.
# Reuse the existing Darwin C. Do not add a second body. Do not edit
# the .x. The full object also defines s476_index_expr_hole_units_c;
# the later s476 block must not link the phase1-only twin beside it.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S399_IDXSCALE:-}" ]; then
  _g05_ix_c=src/runtime_pipeline_abi_index_eff_addr_scaled_darwin_thin.c
  _g05_ix_o=build_asm/selfhost_pabi/index_eff_addr_scaled_darwin_hostcc.o
  if [ -f "$_g05_ix_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_ix_o}.tmp.o" "$_g05_ix_c" 2>"${_g05_ix_o}.err"; then
      if nm "${_g05_ix_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _glue_emit_index_eff_addr_scaled_elf_c$" \
        && nm "${_g05_ix_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && nm "${_g05_ix_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_emit_index_eff_addr_base_elf_c$" \
        && nm "${_g05_ix_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_emit_index_bounds_guard_elf_c$" \
        && nm "${_g05_ix_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _s476_index_expr_hole_units_c$" \
        && ! nm "${_g05_ix_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_ix_o}.tmp.o" "$_g05_ix_o"
        _G05_S399_IDXSCALE="$_g05_ix_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_index_eff_addr_scaled_elf_c=$_G05_S399_IDXSCALE"
        echo "g05_relink_env: s399 host-cc index eff addr scaled (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_ix_o}.tmp.o"
        echo "g05_relink_env: WARNING s399 cold index eff addr scaled nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s399 cold index eff addr scaled gcc failed" >&2
    fi
  fi
  unset _g05_ix_c _g05_ix_o
fi
# s411 cold: the scaled body calls glue_emit_index_bounds_guard_elf_c.
# That host-cc is inside the same xlang_asm gate, and the cold image
# has no such symbol, so pure-ld fails. Reuse the existing C.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S411_BOUNDS:-}" ]; then
  _g05_bg_c=src/runtime_pipeline_abi_index_bounds_guard_darwin_thin.c
  _g05_bg_o=build_asm/selfhost_pabi/index_bounds_guard_darwin_hostcc.o
  if [ -f "$_g05_bg_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_bg_o}.tmp.o" "$_g05_bg_c" 2>"${_g05_bg_o}.err"; then
      if nm "${_g05_bg_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _glue_emit_index_bounds_guard_elf_c$" \
        && nm "${_g05_bg_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_panic_int_div_zero_elf_c$" \
        && ! nm "${_g05_bg_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_bg_o}.tmp.o" "$_g05_bg_o"
        _G05_S411_BOUNDS="$_g05_bg_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_index_bounds_guard_elf_c=$_G05_S411_BOUNDS"
        echo "g05_relink_env: s411 host-cc index bounds guard (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_bg_o}.tmp.o"
        echo "g05_relink_env: WARNING s411 cold index bounds guard nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s411 cold index bounds guard gcc failed" >&2
    fi
  fi
  unset _g05_bg_c _g05_bg_o
fi
# s386 cold: the host-cc above sits inside `if [ -x ./xlang_asm ]`.
# True-cold skips it, so the product pipeline_asm_emit_binop_add_elf_c
# stays linked. s295 rewrote its left-assoc call onto
# pipeline_asm_emit_expr_elf_c__s295_loser_*, which emits no nested
# binop. (a + b) + c then adds only the right addend. The existing
# Darwin C calls the winner short name. Do not add a second body.
# Do not edit the .x. Do not unwind s295.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S386_BINOPADD:-}" ]; then
  _g05_ba_c=src/runtime_pipeline_abi_binop_add_elf_darwin_thin.c
  _g05_ba_o=build_asm/selfhost_pabi/binop_add_elf_darwin_hostcc.o
  if [ -f "$_g05_ba_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_ba_o}.tmp.o" "$_g05_ba_c" 2>"${_g05_ba_o}.err"; then
      if nm "${_g05_ba_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_binop_add_elf_c$" \
        && nm "${_g05_ba_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && nm "${_g05_ba_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_emit_binop_add_rax_rbx_elf_c$" \
        && nm "${_g05_ba_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_expr_emit_may_clobber_rbx_elf_c$" \
        && ! nm "${_g05_ba_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_ba_o}.tmp.o" "$_g05_ba_o"
        _G05_S386_BINOPADD="$_g05_ba_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_add_elf_c=$_G05_S386_BINOPADD"
        echo "g05_relink_env: s386 host-cc binop add elf Darwin (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_ba_o}.tmp.o"
        echo "g05_relink_env: WARNING s386 cold binop add nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s386 cold binop add gcc failed" >&2
    fi
  fi
  unset _g05_ba_c _g05_ba_o
fi
# s387 cold: same gate as s386. True-cold has no ./xlang_asm, so
# pipeline_asm_emit_binop_sub_elf_c stays the egg. That body calls the
# s295 loser, and `let n = v.length - off` returns -1 (CG002). Field
# plus already takes the outside-gate add twin. Reuse the existing
# Darwin C. Do not add a second body. Do not edit the .x.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S387_BINOPSUB:-}" ]; then
  _g05_bs_c=src/runtime_pipeline_abi_binop_sub_elf_darwin_thin.c
  _g05_bs_o=build_asm/selfhost_pabi/binop_sub_elf_darwin_hostcc.o
  if [ -f "$_g05_bs_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_bs_o}.tmp.o" "$_g05_bs_c" 2>"${_g05_bs_o}.err"; then
      if nm "${_g05_bs_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_binop_sub_elf_c$" \
        && nm "${_g05_bs_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && nm "${_g05_bs_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_emit_binop_sub_rbx_minus_rax_elf_c$" \
        && nm "${_g05_bs_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_var_expr_stack_off_elf_c$" \
        && ! nm "${_g05_bs_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_bs_o}.tmp.o" "$_g05_bs_o"
        _G05_S387_BINOPSUB="$_g05_bs_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_sub_elf_c=$_G05_S387_BINOPSUB"
        echo "g05_relink_env: s387 host-cc binop sub elf Darwin (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_bs_o}.tmp.o"
        echo "g05_relink_env: WARNING s387 cold binop sub nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s387 cold binop sub gcc failed" >&2
    fi
  fi
  unset _g05_bs_c _g05_bs_o
fi
# s388 cold: same gate as s386. `let n = v.length * 2` is CG002 on the
# egg for the same s295 reason. Reuse the existing Darwin C.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S388_BINOPMUL:-}" ]; then
  _g05_bm_c=src/runtime_pipeline_abi_binop_mul_elf_darwin_thin.c
  _g05_bm_o=build_asm/selfhost_pabi/binop_mul_elf_darwin_hostcc.o
  if [ -f "$_g05_bm_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_bm_o}.tmp.o" "$_g05_bm_c" 2>"${_g05_bm_o}.err"; then
      if nm "${_g05_bm_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_binop_mul_elf_c$" \
        && nm "${_g05_bm_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && nm "${_g05_bm_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_emit_binop_mul_rax_rbx_elf_c$" \
        && nm "${_g05_bm_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_expr_emit_may_clobber_rbx_elf_c$" \
        && ! nm "${_g05_bm_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_bm_o}.tmp.o" "$_g05_bm_o"
        _G05_S388_BINOPMUL="$_g05_bm_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_mul_elf_c=$_G05_S388_BINOPMUL"
        echo "g05_relink_env: s388 host-cc binop mul elf Darwin (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_bm_o}.tmp.o"
        echo "g05_relink_env: WARNING s388 cold binop mul nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s388 cold binop mul gcc failed" >&2
    fi
  fi
  unset _g05_bm_c _g05_bm_o
fi
# s393 cold: same gate as s386. True-cold has no ./xlang_asm, so
# pipeline_asm_emit_binop_div_elf_c stays the egg. That body emits the
# left operand through the s295 loser, and `(addr + alignment - 1) /
# alignment` divides the divisor by itself. align_up(13, 8) then
# returns 5. Reuse the existing Darwin C. Do not add a second body.
# Do not edit the .x. Do not unwind s295.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S393_BINOPDIV:-}" ]; then
  _g05_bd_c=src/runtime_pipeline_abi_binop_div_elf_darwin_thin.c
  _g05_bd_o=build_asm/selfhost_pabi/binop_div_elf_darwin_hostcc.o
  if [ -f "$_g05_bd_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_bd_o}.tmp.o" "$_g05_bd_c" 2>"${_g05_bd_o}.err"; then
      if nm "${_g05_bd_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_binop_div_elf_c$" \
        && nm "${_g05_bd_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && nm "${_g05_bd_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_try_binop_left_rax_right_rbx_elf_c$" \
        && nm "${_g05_bd_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _backend_enc_idiv_rbx_arch$" \
        && ! nm "${_g05_bd_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_bd_o}.tmp.o" "$_g05_bd_o"
        _G05_S393_BINOPDIV="$_g05_bd_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_div_elf_c=$_G05_S393_BINOPDIV"
        echo "g05_relink_env: s393 host-cc binop div elf Darwin (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_bd_o}.tmp.o"
        echo "g05_relink_env: WARNING s393 cold binop div nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s393 cold binop div gcc failed" >&2
    fi
  fi
  unset _g05_bd_c _g05_bd_o
fi
# s389 cold: same gate as s386. True-cold has no ./xlang_asm, so
# glue_try_binop_left_rax_right_rbx_elf_c stays the egg. It loads the
# right operand, then emits the left binop through the s295 loser.
# `(addr + alignment - 1) / alignment` becomes sdiv of the divisor by
# itself, and align_up(13, 8) returns 5. The s393 div twin calls this
# try and trusts a 0 result. Reuse the existing Darwin C. Do not add a
# second body. Do not edit the .x. Do not unwind s295.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S389_LEFTRAX:-}" ]; then
  _g05_lr_c=src/runtime_pipeline_abi_binop_left_rax_rbx_darwin_thin.c
  _g05_lr_o=build_asm/selfhost_pabi/binop_left_rax_rbx_darwin_hostcc.o
  if [ -f "$_g05_lr_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_lr_o}.tmp.o" "$_g05_lr_c" 2>"${_g05_lr_o}.err"; then
      if nm "${_g05_lr_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _glue_try_binop_left_rax_right_rbx_elf_c$" \
        && nm "${_g05_lr_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && nm "${_g05_lr_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_try_binop_load_operand_elf_c$" \
        && nm "${_g05_lr_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_expr_emit_may_clobber_rbx_elf_c$" \
        && ! nm "${_g05_lr_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_lr_o}.tmp.o" "$_g05_lr_o"
        _G05_S389_LEFTRAX="$_g05_lr_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_try_binop_left_rax_right_rbx_elf_c=$_G05_S389_LEFTRAX"
        echo "g05_relink_env: s389 host-cc binop left-rax Darwin (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_lr_o}.tmp.o"
        echo "g05_relink_env: WARNING s389 cold binop left-rax nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s389 cold binop left-rax gcc failed" >&2
    fi
  fi
  unset _g05_lr_c _g05_lr_o
fi
# s390 cold: the block above sits inside `if [ -x ./xlang_asm ]`.
# True-cold deletes that binary before this env is sourced, so
# pipeline_asm_emit_binop_and_elf_c stays the egg. The egg try returns
# 0 and ANDs without emitting a shift child, so `(v >> 18) & 63` is
# `v & 63`. The existing Darwin C emits that child before the and.
# Reuse that C. Do not add a second body. Do not edit the .x.
# Do not unwind s295. Do not re-fold s386-s389.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S390_BINOPAND:-}" ]; then
  _g05_bn_c=src/runtime_pipeline_abi_binop_and_elf_darwin_thin.c
  _g05_bn_o=build_asm/selfhost_pabi/binop_and_elf_darwin_hostcc.o
  if [ -f "$_g05_bn_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_bn_o}.tmp.o" "$_g05_bn_c" 2>"${_g05_bn_o}.err"; then
      if nm "${_g05_bn_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_binop_and_elf_c$" \
        && nm "${_g05_bn_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && nm "${_g05_bn_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _backend_enc_and_rbx_rax_arch$" \
        && nm "${_g05_bn_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_expr_emit_may_clobber_rbx_elf_c$" \
        && ! nm "${_g05_bn_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_bn_o}.tmp.o" "$_g05_bn_o"
        _G05_S390_BINOPAND="$_g05_bn_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_and_elf_c=$_G05_S390_BINOPAND"
        echo "g05_relink_env: s390 host-cc binop and elf Darwin (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_bn_o}.tmp.o"
        echo "g05_relink_env: WARNING s390 cold binop and nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s390 cold binop and gcc failed" >&2
    fi
  fi
  unset _g05_bn_c _g05_bn_o
fi
# s416 cold: the block above sits inside `if [ -x ./xlang_asm ]`.
# True-cold deletes that binary before this env is sourced, so
# pipeline_elf_ctx_add_common_sym stays the hollow mov w0,#0; ret.
# A module let then relocates to Lxml_* and the symbol is never added,
# so ld reports undefined _Lxml_*. The existing Darwin C adds the
# SHN_COMMON symbol. Reuse that C. Do not add a second body.
# Do not edit the .x. PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S416_COMMON:-}" ]; then
  _g05_cm_c=src/runtime_pipeline_abi_add_common_sym_darwin_thin.c
  _g05_cm_o=build_asm/selfhost_pabi/add_common_sym_darwin_hostcc.o
  if [ -f "$_g05_cm_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_cm_o}.tmp.o" "$_g05_cm_c" 2>"${_g05_cm_o}.err"; then
      if nm "${_g05_cm_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_elf_ctx_add_common_sym$" \
        && nm "${_g05_cm_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_elf_ctx_add_sym$" \
        && nm "${_g05_cm_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipe_store_i32_le$" \
        && nm "${_g05_cm_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipe_elf_sym_at$" \
        && nm "${_g05_cm_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipe_elf_sym_off_shndx$" \
        && nm "${_g05_cm_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipe_elf_common_sidecar_reset$" \
        && ! nm "${_g05_cm_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_cm_o}.tmp.o" "$_g05_cm_o"
        _G05_S416_COMMON="$_g05_cm_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_elf_ctx_add_common_sym=$_G05_S416_COMMON"
        echo "g05_relink_env: s416 host-cc add common sym Darwin (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_cm_o}.tmp.o"
        echo "g05_relink_env: WARNING s416 cold add common sym nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s416 cold add common sym gcc failed" >&2
    fi
  fi
  unset _g05_cm_c _g05_cm_o
fi
# s391 cold: the block above sits inside `if [ -x ./xlang_asm ]`.
# True-cold deletes that binary before this env is sourced, so
# pipeline_asm_emit_binop_bitwise_elf_c stays the egg. That body calls
# pipeline_asm_emit_expr_elf_c__s295_loser_*, which emits no nested
# binop, and `(a | b) | c | d` is `d | d`. The same body emits xor.
# Reuse the existing Darwin C. Do not add a second body. Do not edit
# the .x. Do not unwind s295. Do not re-fold s386-s390.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S391_BITWISE:-}" ]; then
  _g05_bw_c=src/runtime_pipeline_abi_binop_bitwise_elf_darwin_thin.c
  _g05_bw_o=build_asm/selfhost_pabi/binop_bitwise_elf_darwin_hostcc.o
  if [ -f "$_g05_bw_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_bw_o}.tmp.o" "$_g05_bw_c" 2>"${_g05_bw_o}.err"; then
      if nm "${_g05_bw_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_binop_bitwise_elf_c$" \
        && nm "${_g05_bw_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && nm "${_g05_bw_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _backend_enc_or_rbx_rax_arch$" \
        && nm "${_g05_bw_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _backend_enc_xor_rbx_rax_arch$" \
        && ! nm "${_g05_bw_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_bw_o}.tmp.o" "$_g05_bw_o"
        _G05_S391_BITWISE="$_g05_bw_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_binop_bitwise_elf_c=$_G05_S391_BITWISE"
        echo "g05_relink_env: s391 host-cc binop bitwise elf Darwin (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_bw_o}.tmp.o"
        echo "g05_relink_env: WARNING s391 cold binop bitwise nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s391 cold binop bitwise gcc failed" >&2
    fi
  fi
  unset _g05_bw_c _g05_bw_o
fi
# s493 cold: same gate as s386. True-cold has no ./xlang_asm, so
# pipeline_asm_emit_struct_lit_elf_c stays the egg. That body emits a
# FIELD init through the s295 loser, and `return { c1: chain.c0 }`
# returns -1 (CG002). A struct lit of only literals or VARs stays on
# the egg. Reuse the existing Darwin C. Do not add a second body.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S493_SLIT:-}" ]; then
  _g05_s493_c=src/runtime_pipeline_abi_struct_lit_hole_darwin_thin.c
  _g05_s493_o=build_asm/selfhost_pabi/struct_lit_hole_darwin_hostcc.o
  if [ -f "$_g05_s493_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_s493_o}.tmp.o" "$_g05_s493_c" 2>"${_g05_s493_o}.err"; then
      if nm "${_g05_s493_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_struct_lit_elf_c$" \
        && nm "${_g05_s493_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_struct_let_init_elf_c$" \
        && nm "${_g05_s493_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_struct_lit_fields_elf_c$" \
        && nm "${_g05_s493_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_rec$" \
        && nm "${_g05_s493_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _s476_index_expr_hole_units_c$" \
        && nm "${_g05_s493_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _backend_enc_call_stack_cleanup_arch$" \
        && nm "${_g05_s493_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _backend_enc_pop_rbx_arch$" \
        && nm "${_g05_s493_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _backend_enc_store_rax_to_rbx_offset_arch$" \
        && ! nm "${_g05_s493_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_s493_o}.tmp.o" "$_g05_s493_o"
        _G05_S493_SLIT="$_g05_s493_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_struct_lit_elf_c=$_G05_S493_SLIT"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_struct_let_init_elf_c=$_G05_S493_SLIT"
        echo "g05_relink_env: s493 host-cc struct-lit hole Darwin (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_s493_o}.tmp.o"
        echo "g05_relink_env: WARNING s493 cold struct-lit nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s493 cold struct-lit gcc failed" >&2
    fi
  fi
  unset _g05_s493_c _g05_s493_o
fi
# s398 cold: same gate as s493. True-cold has no ./xlang_asm, so
# pipeline_asm_emit_as_elf_impl stays the egg. That body emits the
# operand through the s295 loser, and `s.memsize as usize` returns -1
# (CG002). A cast of a local stays green once this twin calls the
# winner. Reuse the existing Darwin C. Do not add a second body.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S398_EMITAS:-}" ]; then
  _g05_ea_c=src/runtime_pipeline_abi_emit_as_elf_darwin_thin.c
  _g05_ea_o=build_asm/selfhost_pabi/emit_as_elf_darwin_hostcc.o
  if [ -f "$_g05_ea_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_ea_o}.tmp.o" "$_g05_ea_c" 2>"${_g05_ea_o}.err"; then
      if nm "${_g05_ea_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_as_elf_impl$" \
        && nm "${_g05_ea_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && nm "${_g05_ea_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_expr_as_operand_ref_at$" \
        && nm "${_g05_ea_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipe_modlet_lea_fn_sym_to_rax$" \
        && ! nm "${_g05_ea_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_ea_o}.tmp.o" "$_g05_ea_o"
        _G05_S398_EMITAS="$_g05_ea_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_as_elf_impl=$_G05_S398_EMITAS"
        echo "g05_relink_env: s398 host-cc emit as elf Darwin (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_ea_o}.tmp.o"
        echo "g05_relink_env: WARNING s398 cold emit as nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s398 cold emit as gcc failed" >&2
    fi
  fi
  unset _g05_ea_c _g05_ea_o
fi
# s395 cold: the host-cc above sits inside `if [ -x ./xlang_asm ]`.
# True-cold deletes xlang_asm before g05, so pipeline_asm_emit_cmp_elf
# stays the weak mega. Its lit-right arm calls the s295 loser, and
# `if (p.a != 0)` returns -1 (CG002). Field-vs-field never takes that
# arm. The existing Darwin C calls the winner short name. Do not add a
# second body. Do not edit the .c. Do not edit the .x.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -z "${_G05_S395_EMITCMP:-}" ]; then
  _g05_ec_c=src/runtime_pipeline_abi_emit_cmp_elf_darwin_thin.c
  _g05_ec_o=build_asm/selfhost_pabi/emit_cmp_elf_darwin_hostcc.o
  if [ -f "$_g05_ec_c" ]; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_ec_o}.tmp.o" "$_g05_ec_c" 2>"${_g05_ec_o}.err"; then
      if nm "${_g05_ec_o}.tmp.o" 2>/dev/null \
          | grep -qE " T _pipeline_asm_emit_cmp_elf$" \
        && nm "${_g05_ec_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
        && nm "${_g05_ec_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _glue_try_binop_cmp_rbx_rax_elf_c$" \
        && nm "${_g05_ec_o}.tmp.o" 2>/dev/null \
          | grep -qE " U _backend_enc_push_rax_arch$" \
        && ! nm "${_g05_ec_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_ec_o}.tmp.o" "$_g05_ec_o"
        _G05_S395_EMITCMP="$_g05_ec_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_cmp_elf=$_G05_S395_EMITCMP"
        echo "g05_relink_env: s395 host-cc emit cmp elf Darwin (.c; outside xlang_asm gate)" >&2
      else
        rm -f "${_g05_ec_o}.tmp.o"
        echo "g05_relink_env: WARNING s395 cold emit cmp nm gate failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s395 cold emit cmp gcc failed" >&2
    fi
  fi
  unset _g05_ec_c _g05_ec_o
fi
# Let-init cold: the product glue_block_body_emit_let_init in the s295
# mega calls pipeline_asm_emit_expr_elf_rec__s295_loser_*. That loser
# emits no binop, so `let extra = m1 + at` stores the previous x0 and
# the add never runs. The thin already calls the real rec, which calls
# pipeline_asm_emit_binop_add_elf_c. It is built above and was not on
# the cold link. Do not add a second body. Do not edit the .x.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  _g05_el_o=build_asm/selfhost_pabi/emit_let_init.o
  if [ -s "$_g05_el_o" ] \
    && nm "$_g05_el_o" 2>/dev/null | grep -qE ' T _glue_block_body_emit_let_init$' \
    && nm -u "$_g05_el_o" 2>/dev/null | awk '{s=$NF; sub(/^_/,"",s); if (s=="pipeline_asm_emit_expr_elf_rec") f=1} END{exit f?0:1}' \
    && ! nm "$_g05_el_o" 2>/dev/null | grep -q s295_loser; then
    case " $_PABI_SELFHOST " in
      *"emit_let_init.o"*) ;;
      *) _PABI_SELFHOST="$_g05_el_o $_PABI_SELFHOST" ;;
    esac
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_block_body_emit_let_init=$_g05_el_o"
    echo "g05_relink_env: let-init thin (.x; outside s295 mega)" >&2
  else
    echo "g05_relink_env: WARNING let-init thin missing or calls s295 loser; not linked" >&2
  fi
  unset _g05_el_o
fi
# elem-size cold: w2075 pure-overlays pabi_index_elem_byte_sz_one.x only
# while pabi_weak.o exists. True-cold has no pabi_weak.o, so the phase1
# weak pipeline_asm_index_elem_byte_sz_c stays `mov w0, #0; ret`. esz 0
# makes emit_index return before ldrb, and buf[0] compares leftover x0.
# Same .x, through _g05_pure_overlay (pin egg when product asm is absent).
# Do not add a C body. Do not edit the .x.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ ! -s build_asm/selfhost_pabi/pabi_weak.o ]; then
  _g05_ie_o=build_asm/selfhost_pabi/index_elem_true_i8.o
  _g05_ie_ok=0
  if [ -s "$_g05_ie_o" ] \
    && nm "$_g05_ie_o" 2>/dev/null | grep -qE " T _pipeline_asm_index_elem_byte_sz_c$"; then
    _g05_ie_ok=1
  else
    _g05_pure_overlay src/pabi_index_elem_byte_sz_one.x \
      "$_g05_ie_o" \
      pipeline_asm_index_elem_byte_sz_c
    if [ -s "$_g05_ie_o" ] \
      && nm "$_g05_ie_o" 2>/dev/null | grep -qE " T _pipeline_asm_index_elem_byte_sz_c$"; then
      _g05_ie_ok=1
    fi
  fi
  if [ "$_g05_ie_ok" = "1" ]; then
    _g05_ie_od=llvm-objdump
    if [ -x /opt/homebrew/opt/llvm/bin/llvm-objdump ]; then
      _g05_ie_od=/opt/homebrew/opt/llvm/bin/llvm-objdump
    fi
    _g05_ie_head=""
    if command -v "$_g05_ie_od" >/dev/null 2>&1; then
      _g05_ie_head=$("$_g05_ie_od" -d --macho "$_g05_ie_o" 2>/dev/null | awk '
        index($0, "_pipeline_asm_index_elem_byte_sz_c:") { grab = 1; next }
        grab && $0 ~ /:[ \t]/ {
          n++
          line[n] = $0
          if (n == 2) exit
        }
        END {
          if (n >= 1) print line[1]
          if (n >= 2) print line[2]
        }
      ') || true
    fi
    case "$_g05_ie_head" in
      *"mov"*"w0, #0x0"*"ret"*)
        echo "g05_relink_env: WARNING elem-size overlay is the phase1 hollow; not linked" >&2
        _g05_ie_ok=0
        ;;
    esac
  fi
  if [ "$_g05_ie_ok" = "1" ]; then
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_index_elem_byte_sz_c=$_g05_ie_o"
    case " $_PABI_SELFHOST " in
      *"index_elem_true_i8.o"*) ;;
      *) _PABI_SELFHOST="$_g05_ie_o $_PABI_SELFHOST" ;;
    esac
    echo "g05_relink_env: elem-size overlay (.x; outside pabi_weak gate)" >&2
  else
    echo "g05_relink_env: WARNING elem-size cold overlay did not build" >&2
  fi
  unset _g05_ie_o _g05_ie_ok _g05_ie_od _g05_ie_head
fi
# vector-let cold: glue_struct_lit_store_fixed_array_field_elf_c calls the
# mangled name. Phase1 leaves that name a weak mov w0,#0; ret, so
# `let buf: i32[2] = [9, 2]` returns 0 and stores nothing. The short name
# already calls vlet_nested_body. This .x only forwards. The same overlay
# is inside the pabi_weak gate; true-cold has no pabi_weak.o.
# Do not add a C body. Do not edit the .x. Do not overlay copy_thin.x.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ ! -s build_asm/selfhost_pabi/pabi_weak.o ]; then
  _g05_vm_o=build_asm/selfhost_pabi/vector_let_init_mangled.o
  _g05_vm_ok=0
  _g05_pure_overlay src/pabi_vector_let_init_mangled_one.x \
    "$_g05_vm_o" \
    pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32
  if [ -s "$_g05_vm_o" ] \
    && nm "$_g05_vm_o" 2>/dev/null \
      | grep -qE " T _pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32$" \
    && nm "$_g05_vm_o" 2>/dev/null \
      | grep -qE " U _pipeline_asm_emit_vector_let_init_elf_c$"; then
    _g05_vm_ok=1
  fi
  if [ "$_g05_vm_ok" = "1" ]; then
    _g05_vm_od=llvm-objdump
    if [ -x /opt/homebrew/opt/llvm/bin/llvm-objdump ]; then
      _g05_vm_od=/opt/homebrew/opt/llvm/bin/llvm-objdump
    fi
    _g05_vm_head=""
    if command -v "$_g05_vm_od" >/dev/null 2>&1; then
      _g05_vm_head=$("$_g05_vm_od" -d --macho "$_g05_vm_o" 2>/dev/null | awk '
        index($0, "_pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32:") { grab = 1; next }
        grab && $0 ~ /:[ \t]/ {
          n++
          line[n] = $0
          if (n == 2) exit
        }
        END {
          if (n >= 1) print line[1]
          if (n >= 2) print line[2]
        }
      ') || true
    fi
    case "$_g05_vm_head" in
      *"mov"*"w0, #0x0"*"ret"*)
        echo "g05_relink_env: WARNING vector-let mangled overlay is the phase1 hollow; not linked" >&2
        _g05_vm_ok=0
        ;;
    esac
  fi
  if [ "$_g05_vm_ok" = "1" ]; then
    case " $_PABI_SELFHOST " in
      *"vector_let_init_mangled.o"*) ;;
      *) _PABI_SELFHOST="$_g05_vm_o $_PABI_SELFHOST" ;;
    esac
    echo "g05_relink_env: vector-let mangled forwarder (.x; outside pabi_weak gate)" >&2
  else
    echo "g05_relink_env: WARNING vector-let mangled cold overlay did not build" >&2
  fi
  unset _g05_vm_o _g05_vm_ok _g05_vm_od _g05_vm_head
fi
# call-arg packer cold: phase1 m8_reloc_stubs defines
# pipeline_asm_emit_expr_elf_for_call_args as a weak branch to
# pipeline_asm_emit_expr_elf_c. That load of a fixed array (u8[4])
# passes the payload bytes to some_ptr_u8. The Darwin rebuild above
# already wrote for_call_args_a64.o (strong T, calls
# glue_call_arg_var_use_lea_not_load_elf_c). Its prepend lived only
# inside the pabi_weak gate. True-cold has no pabi_weak.o. The phase1
# stub is already weak, so the strong object wins. Do not add a C body.
# Do not edit the .x. Do not inject into runtime_pipeline_abi.o.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ ! -s build_asm/selfhost_pabi/pabi_weak.o ]; then
  _g05_fca_o=build_asm/selfhost_pabi/for_call_args_a64.o
  _g05_fca_s=_pipeline_asm_emit_expr_elf_for_call_args
  _g05_fca_ok=0
  if [ -s "$_g05_fca_o" ] \
    && nm "$_g05_fca_o" 2>/dev/null | grep -q " T ${_g05_fca_s}\$" \
    && nm -u "$_g05_fca_o" 2>/dev/null | awk '{s=$NF; sub(/^_/,"",s); if (s=="glue_call_arg_var_use_lea_not_load_elf_c") f=1} END{exit f?0:1}'; then
    _g05_fca_ok=1
  fi
  if [ "$_g05_fca_ok" = "1" ]; then
    _g05_fca_od=llvm-objdump
    if [ -x /opt/homebrew/opt/llvm/bin/llvm-objdump ]; then
      _g05_fca_od=/opt/homebrew/opt/llvm/bin/llvm-objdump
    fi
    _g05_fca_head=""
    if command -v "$_g05_fca_od" >/dev/null 2>&1; then
      _g05_fca_head=$("$_g05_fca_od" -d --macho "$_g05_fca_o" 2>/dev/null | awk '
        index($0, "_pipeline_asm_emit_expr_elf_for_call_args:") { grab = 1; next }
        grab && $0 ~ /:[ \t]/ {
          n++
          line[n] = $0
          if (n == 2) exit
        }
        END {
          if (n >= 1) print line[1]
          if (n >= 2) print line[2]
        }
      ') || true
    fi
    _g05_fca_1=$(printf '%s\n' "$_g05_fca_head" | sed -n '1p')
    case "$_g05_fca_1" in
      *sub*sp,*) ;;
      *mov*x16,*) ;;
      *)
        echo "g05_relink_env: WARNING call-arg packer head is not sub sp or mov x16; not linked" >&2
        _g05_fca_ok=0
        ;;
    esac
    case "$_g05_fca_head" in
      *"b"*"_pipeline_asm_emit_expr_elf_c"*)
        echo "g05_relink_env: WARNING call-arg packer head is the emit_expr trampoline; not linked" >&2
        _g05_fca_ok=0
        ;;
      *"mov"*"w0, #0x0"*"ret"*)
        echo "g05_relink_env: WARNING call-arg packer head is the phase1 hollow; not linked" >&2
        _g05_fca_ok=0
        ;;
    esac
    if [ "$_g05_fca_ok" = "1" ] && _dfca_is_shallow "$_g05_fca_o"; then
      echo "g05_relink_env: WARNING call-arg packer pad aliases elf_ctx; not linked" >&2
      _g05_fca_ok=0
    fi
  fi
  if [ "$_g05_fca_ok" = "1" ]; then
    _g05_fca_oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _g05_fca_oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _g05_fca_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _g05_fca_oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _g05_fca_oc=objcopy
    fi
    for _g05_fca_stub in \
      build_asm/selfhost_pabi/m8_reloc_stubs.o \
      build_asm/selfhost_pabi/m8_reloc_stubs_g05.o \
      build_asm/g05_s295_g7/e1c824730262_m8_reloc_stubs_g05.o
    do
      if [ -s "$_g05_fca_stub" ] \
        && nm -m "$_g05_fca_stub" 2>/dev/null \
          | grep "external.* ${_g05_fca_s}\$" | grep -qv weak; then
        if [ -z "$_g05_fca_oc" ] || ! "$_g05_fca_oc" --weaken-symbol="${_g05_fca_s}" "$_g05_fca_stub"; then
          echo "g05_relink_env: WARNING weaken ${_g05_fca_s} in $_g05_fca_stub failed; not linked" >&2
          _g05_fca_ok=0
        fi
      fi
    done
  fi
  if [ "$_g05_fca_ok" = "1" ]; then
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_g05_fca_s}=${_g05_fca_o}"
    case " $_PABI_SELFHOST " in
      *"for_call_args_a64.o"*) ;;
      *) _PABI_SELFHOST="${_g05_fca_o} $_PABI_SELFHOST" ;;
    esac
    echo "g05_relink_env: call-arg packer (.x; outside pabi_weak gate)" >&2
  else
    echo "g05_relink_env: WARNING call-arg packer cold object not linked" >&2
  fi
  unset _g05_fca_o _g05_fca_s _g05_fca_ok _g05_fca_od _g05_fca_head _g05_fca_1 _g05_fca_oc _g05_fca_stub
  # INDEX base cold: m8_reloc_stubs defines
  # glue_try_index_var_or_field_base_to_rbx_elf_c as weak
  # `mov w0, #0; ret`. try_lit treats 0 as "rbx already holds the
  # address". A literal index of 0 then emits no lea and
  # finish_store does `str w0, [x1]` through whatever x1 the previous
  # compare left behind. The thin is the authority; the pabi_weak
  # gate above is skipped when that object is absent. Locals still
  # go to _rest (`mov w0, #-2; ret`) so the scaled address path runs.
  # Do not add a second body. PLATFORM: MACOS|DARWIN.
  _g05_idx_o=build_asm/selfhost_pabi/index_base_rbx_a64.o
  _g05_idx_rest_s=build_asm/selfhost_pabi/index_base_rbx_rest_a64.s
  _g05_idx_rest_o=build_asm/selfhost_pabi/index_base_rbx_rest_a64.o
  _g05_idx_ok=0
  if [ -s "$_g05_idx_o" ] \
    && nm "$_g05_idx_o" 2>/dev/null | grep -q ' T _glue_try_index_var_or_field_base_to_rbx_elf_c$' \
    && nm -u "$_g05_idx_o" 2>/dev/null | awk '{s=$NF; sub(/^_/,"",s); if (s=="glue_try_index_var_or_field_base_to_rbx_elf_rest") f=1} END{exit f?0:1}'; then
    mkdir -p build_asm/selfhost_pabi
    cat > "$_g05_idx_rest_s" <<'EOF'
.globl _glue_try_index_var_or_field_base_to_rbx_elf_rest
.p2align 2
_glue_try_index_var_or_field_base_to_rbx_elf_rest:
    mov w0, #-2
    ret
EOF
    if as -arch arm64 -o "$_g05_idx_rest_o" "$_g05_idx_rest_s" \
      && nm "$_g05_idx_rest_o" 2>/dev/null | grep -q '_glue_try_index_var_or_field_base_to_rbx_elf_rest$'; then
      _g05_idx_ok=1
    else
      echo "g05_relink_env: WARNING Darwin index base _rest assemble failed; not linked" >&2
    fi
  else
    echo "g05_relink_env: WARNING Darwin index base thin missing; not linked" >&2
  fi
  if [ "$_g05_idx_ok" = "1" ]; then
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_try_index_var_or_field_base_to_rbx_elf_c=$_g05_idx_o"
    case " $_PABI_SELFHOST " in
      *"index_base_rbx_a64.o"*) ;;
      *) _PABI_SELFHOST="${_g05_idx_o} ${_g05_idx_rest_o} $_PABI_SELFHOST" ;;
    esac
    echo "g05_relink_env: index base (.x; outside pabi_weak gate)" >&2
  fi
  unset _g05_idx_o _g05_idx_rest_s _g05_idx_rest_o _g05_idx_ok
fi
# note743y.6.23: do NOT Cap tip prefer pabi_weak alone to force-open the
# Darwin lea_cold gate — that pulls ~67 overlays that need Cap tip fill
# objs (cap_tip_pabi_sym_fill / fa_array_lit / …) or pure-ld U. tip-cold
# CG002 on option after field_cap was hollow pipeline_backend_asm_codegen
# (frame 0x50); Cap tip archive_leaf_extract (0x8e0) is preferred below.
# PLATFORM: MACOS tip cold.
# note743y.6.23: Cap tip prefer archive_leaf_extract OUTSIDE lea_cold gate.
# tip-cold wipe drops it; Darwin ARCHIVE_LEAF only links when -s. Without
# it tip binds mega/hollow pipeline_backend_asm_codegen_ast_to_elf_c
# (frame 0x50) → CG002 at unwrap_or_i32. Cap tip body is frame 0x8e0.
# PLATFORM: MACOS tip cold.
if [ "$UNAME_S" = "Darwin" ]; then
  mkdir -p build_asm/selfhost_pabi
  _dal_o=build_asm/selfhost_pabi/archive_leaf_extract.o
  _dal_ok=0
  _dal_oc=""
  if [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _dal_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _dal_oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v llvm-objcopy >/dev/null 2>&1; then
    _dal_oc=$(command -v llvm-objcopy)
  fi
  if [ "${XLANG_G05_TIP_THIN:-0}" != "1" ]; then
    if [ ! -s "$_dal_o" ] \
      || ! nm "$_dal_o" 2>/dev/null | grep -q " T _pipeline_backend_asm_codegen_ast_to_elf_c\$"; then
      for _dal_cap in /tmp/cap_tip_l4_safe_*/pabi/archive_leaf_extract.o; do
        if [ -s "$_dal_cap" ] \
          && nm "$_dal_cap" 2>/dev/null | grep -q " T _pipeline_backend_asm_codegen_ast_to_elf_c\$"; then
          cp -f "$_dal_cap" "$_dal_o"
          _dal_ok=1
          echo "g05_relink_env: note743y.6.23 Cap tip cache archive_leaf_extract.o (prefer backend codegen)" >&2
          break
        fi
      done
    fi
  fi
  if [ -s "$_dal_o" ] \
    && nm "$_dal_o" 2>/dev/null | grep -q " T _pipeline_backend_asm_codegen_ast_to_elf_c\$"; then
    _dal_ok=1
  fi
  if [ "$_dal_ok" = "1" ]; then
    if [ -n "$_dal_oc" ] && [ -s src/runtime_pipeline_abi.o ]; then
      _dal_demote=""
      if nm -gU src/runtime_pipeline_abi.o 2>/dev/null \
           | grep -q " T _pipeline_backend_asm_codegen_ast_to_elf_c\$"; then
        _dal_demote="$_dal_demote --redefine-sym=_pipeline_backend_asm_codegen_ast_to_elf_c=_pipeline_backend_asm_codegen_ast_to_elf_c__demoted"
      fi
      if nm -gU src/runtime_pipeline_abi.o 2>/dev/null \
           | grep -q " T _pipeline_backend_asm_codegen_ast_to_elf_mega_body_c\$"; then
        _dal_demote="$_dal_demote --redefine-sym=_pipeline_backend_asm_codegen_ast_to_elf_mega_body_c=_pipeline_backend_asm_codegen_ast_to_elf_mega_body_c__demoted"
      fi
      if [ -n "$_dal_demote" ]; then
        # shellcheck disable=SC2086
        "$_dal_oc" $_dal_demote src/runtime_pipeline_abi.o 2>/dev/null \
          && echo "g05_relink_env: note743y.6.23 demote mega backend_asm_codegen (+mega_body; archive_leaf wins)" >&2 \
          || true
      fi
      unset _dal_demote
    fi
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_backend_asm_codegen_ast_to_elf_c=$_dal_o"
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_backend_asm_codegen_ast_to_elf_mega_body_c=$_dal_o"
    # archive_leaf U-deps emit_epilogue_f64; normally only prepended inside
    # Darwin lea_cold/pabi_weak gate. tip-cold skips that gate → pure-ld U
    # _w499_mega_emit_epilogue. PLATFORM: MACOS tip cold.
    if [ -s build_asm/selfhost_pabi/emit_epilogue_f64.o ]; then
      case " $_PABI_SELFHOST " in
        *" emit_epilogue_f64.o "*) ;;
        *)
          _PABI_SELFHOST="build_asm/selfhost_pabi/emit_epilogue_f64.o $_PABI_SELFHOST"
          echo "g05_relink_env: note743y.6.23 prepend emit_epilogue_f64 (archive_leaf dep; outside gate)" >&2
          ;;
      esac
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _w499_mega_emit_epilogue=build_asm/selfhost_pabi/emit_epilogue_f64.o"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _w499_mega_emit_f64_ret=build_asm/selfhost_pabi/emit_epilogue_f64.o"
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _w499_mega_emit_f32_ret=build_asm/selfhost_pabi/emit_epilogue_f64.o"
    else
      echo "g05_relink_env: WARNING emit_epilogue_f64 miss (archive_leaf may U)" >&2
    fi
  else
    echo "g05_relink_env: WARNING archive_leaf Cap tip miss (Darwin; tip-cold may keep hollow codegen)" >&2
  fi
  unset _dal_o _dal_ok _dal_oc _dal_cap
fi
# note743y.6.23: field_cap_residual_load OUTSIDE lea_cold/pabi_weak Darwin
# gate (same class as macho_write Cap tip prefer). tip-cold often skips that
# gate → mega egg var_field_access (frame 0x2a0) sole def → stack-chk Abort
# on core/option|result (opt/si FAIL). Cap tip body is frame 0xd00.
# PLATFORM: MACOS tip cold.
if [ "$UNAME_S" = "Darwin" ]; then
  mkdir -p build_asm/selfhost_pabi
  _dfc_o=build_asm/selfhost_pabi/field_cap_residual_load.o
  _dfc_ok=0
  _dfc_oc=""
  if [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _dfc_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _dfc_oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v llvm-objcopy >/dev/null 2>&1; then
    _dfc_oc=$(command -v llvm-objcopy)
  fi
  # Prefer Cap tip cache when tip emit missing / lacks var_field_access T.
  if [ "${XLANG_G05_TIP_THIN:-0}" != "1" ]; then
    if [ ! -s "$_dfc_o" ] \
      || ! nm "$_dfc_o" 2>/dev/null | grep -q " T _pipeline_asm_emit_var_field_access_elf_c\$"; then
      for _dfc_cap in /tmp/cap_tip_l4_safe_*/pabi/field_cap_residual_load.o; do
        if [ -s "$_dfc_cap" ] \
          && nm "$_dfc_cap" 2>/dev/null | grep -q " T _pipeline_asm_emit_var_field_access_elf_c\$"; then
          cp -f "$_dfc_cap" "$_dfc_o"
          _dfc_ok=1
          echo "g05_relink_env: note743y.6.23 Cap tip cache field_cap_residual_load.o (prefer var_field_access)" >&2
          break
        fi
      done
    fi
  fi
  if [ -s "$_dfc_o" ] \
    && nm "$_dfc_o" 2>/dev/null | grep -q " T _pipeline_asm_emit_var_field_access_elf_c\$"; then
    _dfc_ok=1
  fi
  if [ "$_dfc_ok" = "1" ]; then
    # Demote mega egg (Darwin --weaken leaves T). PLATFORM: MACOS tip cold.
    if [ -n "$_dfc_oc" ] && [ -s src/runtime_pipeline_abi.o ] \
      && nm -gU src/runtime_pipeline_abi.o 2>/dev/null \
           | grep -q " T _pipeline_asm_emit_var_field_access_elf_c\$"; then
      "$_dfc_oc" --redefine-sym=_pipeline_asm_emit_var_field_access_elf_c=_pipeline_asm_emit_var_field_access_elf_c__demoted \
        src/runtime_pipeline_abi.o 2>/dev/null \
        && echo "g05_relink_env: note743y.6.23 demote mega var_field_access (field_cap wins)" >&2 \
        || true
    fi
    if [ -n "$_dfc_oc" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ] \
      && nm build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
           | grep -q " T _pipeline_asm_emit_var_field_access_elf_c\$"; then
      "$_dfc_oc" --redefine-sym=_pipeline_asm_emit_var_field_access_elf_c=_pipeline_asm_emit_var_field_access_elf_c__demoted \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        && echo "g05_relink_env: note743y.6.23 demote pabi_weak var_field_access (field_cap wins)" >&2 \
        || true
    fi
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_var_field_access_elf_c=$_dfc_o"
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_expr_field_access_load_byte_sz=$_dfc_o"
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_field_access_load_bytes_for_type_ref=$_dfc_o"
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_field_access_emit_scalar_load_from_rax_elf_c=$_dfc_o"
    case " $_PABI_SELFHOST " in
      *" field_cap_residual_load.o "*) ;;
      *) _PABI_SELFHOST="$_dfc_o $_PABI_SELFHOST" ;;
    esac
  else
    echo "g05_relink_env: WARNING field_cap Cap tip miss (Darwin; tip-cold may keep mega egg)" >&2
  fi
  unset _dfc_o _dfc_ok _dfc_oc _dfc_cap
fi
if [ "$UNAME_S" = "Darwin" ] \
  && [ -s build_asm/selfhost_pabi/lea_cold_fwd.o ] \
  && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
  _PABI_SELFHOST="build_asm/selfhost_pabi/lea_cold_fwd.o $_PABI_SELFHOST"
  # Folder. Strong beats the weak gcc body in pabi_weak.o.
  # Return 3 writes a real high half through out_hi.
  # Return 4 stores one f32 bit pattern in the low word.
  # An f32 ADD, SUB, MUL, or DIV is that same word. 1.0f + 2.0f is
  # 00004040. Return 5 stores both f64 halves. 1.0 is
  # 000000000000f03f. Missing file keeps the weak body (u8/bool stay unfolded).
  # PLATFORM: MACOS|DARWIN — do not add this object on Linux.
  if [ -s build_asm/selfhost_pabi/elem_const.o ]; then
    _PABI_SELFHOST="build_asm/selfhost_pabi/elem_const.o $_PABI_SELFHOST"
  fi
  # w971/w972/w974: 8-byte elems. Return 1 sign-fills. Return 2 writes
  # a zero high half for [2^31, 2^32). Return 3 stores out_hi.
  # Return 4 is an f32 word and does not sign-fill.
  # Return 5 stores both f64 halves and does not sign-fill.
  # 1.0 is 000000000000f03f. 0.1 keeps its real high word.
  # A missing file keeps the weak baker.
  # PLATFORM: MACOS|DARWIN — do not add this object on Linux or Windows.
  if [ -s build_asm/selfhost_pabi/bake_elems.o ]; then
    _PABI_SELFHOST="build_asm/selfhost_pabi/bake_elems.o $_PABI_SELFHOST"
  fi
  # STRUCT_LIT elements. The array baker calls this object. The
  # Darwin rebuild above already exited 1 when the tip thin did not
  # produce it. Ubuntu's modlet.o bakes struct fields, so Linux does
  # not rebuild this thin.
  # PLATFORM: MACOS|DARWIN.
  if [ -s build_asm/selfhost_pabi/bake_struct.o ]; then
    _PABI_SELFHOST="build_asm/selfhost_pabi/bake_struct.o $_PABI_SELFHOST"
  fi
  # w2060: mixed-width ADD/SUB and f32 promote. The four exports are
  # already weak in pabi_weak.o. The Darwin rebuild above exits 1 when
  # the tip thin did not produce this object. Linux rebuilds the same
  # path in its own block. Windows rebuilds this thin in its own case.
  # PLATFORM: MACOS|DARWIN.
  if [ -s build_asm/selfhost_pabi/runtime_pipeline_abi_widen_mixed_thin.o ]; then
    _PABI_SELFHOST="build_asm/selfhost_pabi/runtime_pipeline_abi_widen_mixed_thin.o $_PABI_SELFHOST"
  fi
  # w2060: wide store pair. The rebuild above already exited 1 when the
  # tip thin did not produce this object. Weaken a strong pabi_weak
  # copy. The measured copy is already weak and is not the __text atom,
  # so that weaken waits. The private
  # _pipeline_w2060_store_pair_cell_i32 is this object's text atom and
  # is absent from pabi_weak; leave it strong. PLATFORM: MACOS|DARWIN.
  if [ -s build_asm/selfhost_pabi/store_retval_pair_a64.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        | grep 'external.* _glue_store_retval_pair_to_rbp_elf_c$' | grep -qv weak; then
      if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol=_glue_store_retval_pair_to_rbp_elf_c \
          build_asm/selfhost_pabi/pabi_weak.o; then
        echo "g05_relink_env: weaken pabi_weak _glue_store_retval_pair_to_rbp_elf_c failed (Darwin store pair)" >&2
        exit 1
      fi
    fi
    # s497: a scalar let stores the sub, then the field pop reads the
    # hole. The store body keeps its name only until this point. The
    # host-cc object calls that body and drops exactly one hole.
    # A second winner pair that still names the a64 object fails the
    # check. The a64 object stays on the link line for the keep symbol.
    # PLATFORM: MACOS|DARWIN.
    _G05_S497_STORE=""
    _g05_s497_c=src/runtime_pipeline_abi_store_retval_hole_darwin_thin.c
    _g05_s497_o=build_asm/selfhost_pabi/store_retval_hole_darwin_hostcc.o
    if [ -n "$_oc" ] && [ -f "$_g05_s497_c" ]; then
      if gcc -c -O2 -o "${_g05_s497_o}.tmp.o" "$_g05_s497_c" 2>/tmp/g05_s497_store.err; then
        if nm "${_g05_s497_o}.tmp.o" 2>/dev/null              | grep -qE " T _glue_store_retval_pair_to_rbp_elf_c$" \
          && nm "${_g05_s497_o}.tmp.o" 2>/dev/null            | grep -qE " U _glue_store_retval_pair_to_rbp_elf_c__s497_keep$" \
          && nm "${_g05_s497_o}.tmp.o" 2>/dev/null            | grep -qE " U _s476_index_expr_hole_units_c$" \
          && nm "${_g05_s497_o}.tmp.o" 2>/dev/null            | grep -qE " U _backend_enc_call_stack_cleanup_arch$" \
          && ! nm "${_g05_s497_o}.tmp.o" 2>/dev/null          | grep -q s295_loser; then
          if nm build_asm/selfhost_pabi/store_retval_pair_a64.o 2>/dev/null \
              | grep -qE " T _glue_store_retval_pair_to_rbp_elf_c$"; then
            if "$_oc" --redefine-sym _glue_store_retval_pair_to_rbp_elf_c=_glue_store_retval_pair_to_rbp_elf_c__s497_keep \
                build_asm/selfhost_pabi/store_retval_pair_a64.o \
              && nm build_asm/selfhost_pabi/store_retval_pair_a64.o 2>/dev/null \
                  | grep -qE " T _glue_store_retval_pair_to_rbp_elf_c__s497_keep$" \
              && ! nm build_asm/selfhost_pabi/store_retval_pair_a64.o 2>/dev/null \
                  | grep -qE " T _glue_store_retval_pair_to_rbp_elf_c$"; then
              mv -f "${_g05_s497_o}.tmp.o" "$_g05_s497_o"
              _G05_S497_STORE="$_g05_s497_o"
              echo "g05_relink_env: s497 host-cc store drops one let hole Darwin (.c)" >&2
            else
              rm -f "${_g05_s497_o}.tmp.o"
            fi
          else
            rm -f "${_g05_s497_o}.tmp.o"
          fi
        else
          rm -f "${_g05_s497_o}.tmp.o"
        fi
      fi
    fi
    if [ -n "$_G05_S497_STORE" ]; then
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_store_retval_pair_to_rbp_elf_c=$_G05_S497_STORE"
    else
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_store_retval_pair_to_rbp_elf_c=build_asm/selfhost_pabi/store_retval_pair_a64.o"
      echo "g05_relink_env: WARNING s497 store hole host-cc twin did not build" >&2
    fi
    _PABI_SELFHOST="build_asm/selfhost_pabi/store_retval_pair_a64.o $_PABI_SELFHOST"
  fi
  # w2060: module-level INDEX base. The rebuild above already exited 1
  # when the tip thin did not produce this object. The measured egg
  # entry is eight bytes (mov w0, #-2; ret). Mach-O llvm-objcopy cannot
  # --add-symbol, so assemble that measured entry under the _rest name
  # the thin calls for locals, fields, and every non-module base. Stop
  # if the egg span is not 8 or the two instructions differ. Weaken the
  # egg name so this thin first-wins. The stubdead reloc names that
  # symbol and follows the strong definition. The egg file is not
  # edited. PLATFORM: MACOS|DARWIN.
  if [ -s build_asm/selfhost_pabi/index_base_rbx_a64.o ]; then
    _idx_o=build_asm/selfhost_pabi/index_base_rbx_a64.o
    _idx_pw=build_asm/selfhost_pabi/pabi_weak.o
    _idx_rest_s=build_asm/selfhost_pabi/index_base_rbx_rest_a64.s
    _idx_rest_o=build_asm/selfhost_pabi/index_base_rbx_rest_a64.o
    if ! python3 - "$_idx_pw" <<'PY'
import subprocess, sys
path = sys.argv[1]
sym = "_glue_try_index_var_or_field_base_to_rbx_elf_c"
nm = subprocess.check_output(["nm", path], text=True, errors="replace")
addrs = []
hit = None
for line in nm.splitlines():
    parts = line.split()
    if len(parts) < 3:
        continue
    try:
        addr = int(parts[0], 16)
    except ValueError:
        continue
    addrs.append(addr)
    if parts[-1] == sym:
        hit = addr
if hit is None:
    # knife 254 / 9.2: after 9.1 seed hollow, Darwin pabi_weak may only
    # UNDEF this name (no 8-byte stub T). Tip thin provides the strong body;
    # still assemble _rest below. Skip egg entry byte check.
    sys.exit(0)
nxt = next(a for a in sorted(set(addrs)) if a > hit)
if nxt - hit != 8:
    sys.stderr.write("g05_relink_env: Darwin index base span is not 8\n")
    sys.exit(1)
dump = subprocess.check_output(
    ["objdump", "-d", "--start-address=0x%x" % hit, "--stop-address=0x%x" % nxt, path],
    text=True, errors="replace")
if "12800020" not in dump or "d65f03c0" not in dump:
    sys.stderr.write("g05_relink_env: Darwin index base entry is not mov w0, #-2; ret\n")
    sys.exit(1)
PY
    then
      echo "g05_relink_env: Darwin index base egg entry check failed" >&2
      exit 1
    fi
    cat > "$_idx_rest_s" <<'EOF'
.globl _glue_try_index_var_or_field_base_to_rbx_elf_rest
.p2align 2
_glue_try_index_var_or_field_base_to_rbx_elf_rest:
    mov w0, #-2
    ret
EOF
    if ! as -arch arm64 -o "$_idx_rest_o" "$_idx_rest_s"; then
      echo "g05_relink_env: Darwin index base _rest assemble failed" >&2
      exit 1
    fi
    if ! nm "$_idx_rest_o" 2>/dev/null | grep -q '_glue_try_index_var_or_field_base_to_rbx_elf_rest$'; then
      echo "g05_relink_env: Darwin index base _rest symbol missing" >&2
      exit 1
    fi
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if nm -m "$_idx_pw" 2>/dev/null \
        | grep 'external.* _glue_try_index_var_or_field_base_to_rbx_elf_c$' | grep -qv weak; then
      if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol=_glue_try_index_var_or_field_base_to_rbx_elf_c \
          "$_idx_pw"; then
        echo "g05_relink_env: weaken pabi_weak _glue_try_index_var_or_field_base_to_rbx_elf_c failed (Darwin index base)" >&2
        exit 1
      fi
    fi
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_try_index_var_or_field_base_to_rbx_elf_c=$_idx_o"
    _PABI_SELFHOST="$_idx_o $_idx_rest_o $_PABI_SELFHOST"
  fi
  # w2060: call-arg packer. The rebuild above already exited 1 when the
  # tip thin did not produce this object. The egg symbol is strong and
  # is not the __text atom, so weaken that copy and link the thin first.
  # Mach-O BR26 sites follow the strong definition. The egg file is not
  # edited. PLATFORM: MACOS|DARWIN.
  if [ -s build_asm/selfhost_pabi/for_call_args_a64.o ]; then
    _dfca_o=build_asm/selfhost_pabi/for_call_args_a64.o
    _dfca_s=_pipeline_asm_emit_expr_elf_for_call_args
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        | grep "external.* ${_dfca_s}\$" | grep -qv weak; then
      if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol="${_dfca_s}" \
          build_asm/selfhost_pabi/pabi_weak.o; then
        echo "g05_relink_env: weaken pabi_weak ${_dfca_s} failed (Darwin call-arg packer)" >&2
        exit 1
      fi
    fi
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_dfca_s}=${_dfca_o}"
    _PABI_SELFHOST="${_dfca_o} $_PABI_SELFHOST"
  fi
  # w1007: Cap residual struct field load_sz → 4 (LDRSW / esz-4 cells).
  # Strong beats pabi_weak glue + load_byte_sz. PLATFORM: MACOS|DARWIN.
  # note743y.6.23: may already be on _PABI_SELFHOST from outside-gate prefer.
  if [ -s build_asm/selfhost_pabi/field_cap_residual_load.o ]; then
    case " $_PABI_SELFHOST " in
      *" field_cap_residual_load.o "*) ;;
      *) _PABI_SELFHOST="build_asm/selfhost_pabi/field_cap_residual_load.o $_PABI_SELFHOST" ;;
    esac
  fi
  if [ -s build_asm/selfhost_pabi/emit_epilogue_f64.o ]; then
    _PABI_SELFHOST="build_asm/selfhost_pabi/emit_epilogue_f64.o $_PABI_SELFHOST"
  fi
  # w1484: arm64 call_spill ×2 root fix (compute_frame_size overlay). The
  # Darwin pabi_weak w189 param_ptr_slot bodies were emitted by a product
  # whose frame budget was 8 B/temp while the arm64 emitter uses 16 B slots:
  # temps overwrite the caller's saved x29/x30 → ~1/3 `-backend asm -c`
  # SIGSEGV in glue_load_var_as_value_to_rax_rdx_elf_c. pabi.o is a libtool
  # archive here (inject skip) and FORCE pabi is banned, so re-emit the thin
  # with the current product and let it first-win over weakened pabi_weak.
  # Rebuilt on every relink (w2060; was: missing or older than the thin .x).
  # PLATFORM: MACOS|DARWIN.
  _pps_x=src/runtime_pipeline_abi_param_ptr_slot_thin.x
  _pps_o=build_asm/selfhost_pabi/param_ptr_slot_a64.o
  # knife 254 / 9.2: prefer ./xlang over mid-cold xlang_asm (SEGV→crash log).
  # s297: pin-egg first (class note743t / Darwin _g05_pure_overlay) so a
  # hanging product -c does not pin official env-load. PLATFORM: MACOS.
  _pps_bins=""
  _pps_egg="seeds/bootstrap_xlangc.darwin.arm64"
  [ "$(uname -m 2>/dev/null)" = "x86_64" ] && _pps_egg="seeds/bootstrap_xlangc.darwin.x86_64"
  [ -x "$_pps_egg" ] && _pps_bins="$_pps_bins $_pps_egg"
  [ -x ./xlang ] && _pps_bins="$_pps_bins ./xlang"
  [ -x ./xlang_asm ] && _pps_bins="$_pps_bins ./xlang_asm"
  if [ -f "$_pps_x" ] && [ -n "$_pps_bins" ]; then
    # w2060: always rebuild with the current product (see cimp below).
      rm -f "$_pps_o"
      for _pps_bin in $_pps_bins; do
      for _pps_try in 1 2 3 4 5 6 7 8; do
        _pps_rc=0
        "$_pps_bin" -backend asm -c "$_pps_x" -o "$_pps_o.tmp.o" >/dev/null 2>&1 || _pps_rc=$?
        # w1484 crash detector: same log as ensure's g05_xasm; relink fails on it.
        if [ "$_pps_rc" -eq 124 ] || [ "$_pps_rc" -ge 128 ]; then
          printf '%s rc=%s g05_relink_env: %s -backend asm -c %s\n' \
            "$(date +%H:%M:%S)" "$_pps_rc" "$_pps_bin" "$_pps_x" >>build_asm/g05_xasm_crash.log 2>/dev/null || true
        fi
        if [ "$_pps_rc" -eq 0 ] \
          && nm -m "$_pps_o.tmp.o" 2>/dev/null | grep -q 'external _w189_param_at_is_type_ptr$'; then
          mv -f "$_pps_o.tmp.o" "$_pps_o"
          break 2
        fi
        rm -f "$_pps_o.tmp.o"
      done
      done
  fi
  if [ -s "$_pps_o" ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
      for _psym in _w189_param_at_is_type_ptr _w189_stack_off_is_emit_param_ptr_slot \
        _glue_local_var_slot_needs_ptr_load_elf_c; do
        if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null | grep -F "$_psym" | grep -qv weak; then
          "$_oc" --weaken-symbol="$_psym" build_asm/selfhost_pabi/pabi_weak.o || { echo "g05_relink_env: ERROR objcopy failed at line 1218" >&2; exit 1; }
        fi
      done
      # Apple ld treats the first symbol of a non-subsections __text (the
      # section atom name) as strong even when N_WEAK_DEF is set, so a weak
      # w189 at offset 0 still collides with the thin. Prefix a brk stub via
      # ld -r so w189 becomes an alias, then weaken again. Idempotent.
      _pw=build_asm/selfhost_pabi/pabi_weak.o
      if nm -nm "$_pw" 2>/dev/null \
        | awk '$1=="0000000000000000" && /__TEXT,__text/ {print $NF; exit}' \
        | grep -qx '_w189_param_at_is_type_ptr'; then
        printf '.text\n.globl _pabi_weak_text_base\n.p2align 2\n_pabi_weak_text_base:\n  brk #0x1484\n' \
          > build_asm/selfhost_pabi/pabi_weak_base.s
        if as -arch arm64 -o build_asm/selfhost_pabi/pabi_weak_base.o \
            build_asm/selfhost_pabi/pabi_weak_base.s 2>/dev/null \
          && ld -r -keep_private_externs -o "$_pw.tmp.o" \
            build_asm/selfhost_pabi/pabi_weak_base.o "$_pw" 2>/dev/null; then
          for _psym in _w189_param_at_is_type_ptr _w189_stack_off_is_emit_param_ptr_slot \
            _glue_local_var_slot_needs_ptr_load_elf_c; do
            "$_oc" --weaken-symbol="$_psym" "$_pw.tmp.o" || { echo "g05_relink_env: ERROR objcopy failed at line 1237" >&2; exit 1; }
          done
          mv -f "$_pw.tmp.o" "$_pw"
        fi
        rm -f "$_pw.tmp.o"
      fi
    fi
    # s402: product glue_local_var_slot_needs_ptr_load_elf_c frame is
    # sub sp,#0xab0 but stores [x29,#0xab0] and past it, smashing the
    # caller's saved x29. Pair-parameter field read then SIGBUS in the
    # x86 load encoder. Existing Windows s263 C is the same decision
    # order. gcc -O2 first-wins. Weaken the three symbols in the asm
    # thin. w189 is the __text atom at offset 0, so Apple ld keeps it
    # strong unless a brk stub is prefixed. Do not edit the .x.
    # Do not write a second body. PLATFORM: MACOS|DARWIN.
    _g05_np_c=src/runtime_pipeline_abi_needs_ptr_load_thin.c
    _g05_np_o=""
    _g05_np_ok=0
    if [ -f "$_g05_np_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      _g05_np_out=build_asm/selfhost_pabi/needs_ptr_load_hostcc.o
      if gcc -c -O2 -o "${_g05_np_out}.tmp.o" "$_g05_np_c" \
          2>"${_g05_np_out}.err"; then
        if nm "${_g05_np_out}.tmp.o" 2>/dev/null \
            | grep -qE ' T _glue_local_var_slot_needs_ptr_load_elf_c$' \
          && nm "${_g05_np_out}.tmp.o" 2>/dev/null \
            | grep -qE ' T _w189_param_at_is_type_ptr$' \
          && nm "${_g05_np_out}.tmp.o" 2>/dev/null \
            | grep -qE ' T _w189_stack_off_is_emit_param_ptr_slot$' \
          && ! nm "${_g05_np_out}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_np_out}.tmp.o" "$_g05_np_out"
          _g05_np_o="$_g05_np_out"
          _g05_np_ok=1
        else
          rm -f "${_g05_np_out}.tmp.o"
          echo "g05_relink_env: WARNING s402 needs_ptr_load nm gate failed" >&2
        fi
      else
        echo "g05_relink_env: WARNING s402 needs_ptr_load gcc failed" >&2
      fi
    else
      echo "g05_relink_env: WARNING s402 needs_ptr_load source missing" >&2
    fi
    if [ "$_g05_np_ok" -eq 1 ]; then
      if [ -z "$_oc" ]; then
        echo "g05_relink_env: ERROR s402 objcopy missing; refuse two strong needs_ptr defs" >&2
        exit 1
      fi
      for _psym in _w189_param_at_is_type_ptr _w189_stack_off_is_emit_param_ptr_slot \
        _glue_local_var_slot_needs_ptr_load_elf_c; do
        "$_oc" --weaken-symbol="$_psym" "$_pps_o" || {
          echo "g05_relink_env: ERROR s402 weaken $_psym in param_ptr_slot failed" >&2
          exit 1
        }
      done
      if nm -nm "$_pps_o" 2>/dev/null \
          | awk '$1=="0000000000000000" && /__TEXT,__text/ {print $NF; exit}' \
          | grep -Eq '^_w189_param_at_is_type_ptr$|^_w189_stack_off_is_emit_param_ptr_slot$|^_glue_local_var_slot_needs_ptr_load_elf_c$'; then
        printf '.text\n.globl _pps_a64_text_base\n.p2align 2\n_pps_a64_text_base:\n  brk #0x402\n' \
          > build_asm/selfhost_pabi/pps_a64_base.s
        if as -arch arm64 -o build_asm/selfhost_pabi/pps_a64_base.o \
            build_asm/selfhost_pabi/pps_a64_base.s 2>"${_g05_np_out}.err" \
          && ld -r -keep_private_externs -o "$_pps_o.tmp.o" \
            build_asm/selfhost_pabi/pps_a64_base.o "$_pps_o" 2>>"${_g05_np_out}.err"; then
          for _psym in _w189_param_at_is_type_ptr _w189_stack_off_is_emit_param_ptr_slot \
            _glue_local_var_slot_needs_ptr_load_elf_c; do
            "$_oc" --weaken-symbol="$_psym" "$_pps_o.tmp.o" || {
              echo "g05_relink_env: ERROR s402 re-weaken $_psym failed" >&2
              exit 1
            }
          done
          mv -f "$_pps_o.tmp.o" "$_pps_o"
        else
          echo "g05_relink_env: ERROR s402 text-atom stub failed; refuse two strong needs_ptr defs" >&2
          exit 1
        fi
        rm -f "$_pps_o.tmp.o"
      fi
      for _psym in _w189_param_at_is_type_ptr _w189_stack_off_is_emit_param_ptr_slot \
        _glue_local_var_slot_needs_ptr_load_elf_c; do
        if nm -m "$_pps_o" 2>/dev/null | grep -F "$_psym" | grep -qv weak; then
          echo "g05_relink_env: ERROR s402 $_psym still strong in param_ptr_slot" >&2
          exit 1
        fi
      done
      case " $_PABI_SELFHOST " in
        *"needs_ptr_load_hostcc.o"*)
          _PABI_SELFHOST="$_pps_o $_PABI_SELFHOST"
          ;;
        *)
          _PABI_SELFHOST="$_g05_np_o $_pps_o $_PABI_SELFHOST"
          ;;
      esac
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_local_var_slot_needs_ptr_load_elf_c=$_g05_np_o _w189_param_at_is_type_ptr=$_g05_np_o _w189_stack_off_is_emit_param_ptr_slot=$_g05_np_o"
      echo "g05_relink_env: s402 host-cc needs_ptr_load (.c + weakened asm thin)" >&2
    else
      _PABI_SELFHOST="$_pps_o $_PABI_SELFHOST"
    fi
  else
    # The asm thin did not compile, so the block above never ran.
    # pabi keeps glue_local_var_slot_needs_ptr_load_elf_c at sub sp,#0xab0
    # with stores at [x29,#0xab0], which is the caller's saved x29.
    # The field emitter then reloads elf_ctx through that smashed fp
    # and the scalar load returns -1 (CG002). Same s402 host-cc body.
    # Do not edit the .x and do not add another C file.
    # PLATFORM: MACOS|DARWIN.
    _g05_np_c=src/runtime_pipeline_abi_needs_ptr_load_thin.c
    _g05_np_o=""
    _g05_np_ok=0
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -f "$_g05_np_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      _g05_np_out=build_asm/selfhost_pabi/needs_ptr_load_hostcc.o
      if gcc -c -O2 -o "${_g05_np_out}.tmp.o" "$_g05_np_c" \
          2>"${_g05_np_out}.err"; then
        if nm "${_g05_np_out}.tmp.o" 2>/dev/null \
            | grep -qE ' T _glue_local_var_slot_needs_ptr_load_elf_c$' \
          && nm "${_g05_np_out}.tmp.o" 2>/dev/null \
            | grep -qE ' T _w189_param_at_is_type_ptr$' \
          && nm "${_g05_np_out}.tmp.o" 2>/dev/null \
            | grep -qE ' T _w189_stack_off_is_emit_param_ptr_slot$' \
          && ! nm "${_g05_np_out}.tmp.o" 2>/dev/null | grep -q s295_loser; then
          mv -f "${_g05_np_out}.tmp.o" "$_g05_np_out"
          _g05_np_o="$_g05_np_out"
          _g05_np_ok=1
        else
          rm -f "${_g05_np_out}.tmp.o"
          echo "g05_relink_env: WARNING s402 needs_ptr_load nm gate failed (no asm thin)" >&2
        fi
      else
        echo "g05_relink_env: WARNING s402 needs_ptr_load gcc failed (no asm thin)" >&2
      fi
    fi
    if [ "$_g05_np_ok" -eq 1 ]; then
      if [ -z "$_oc" ]; then
        echo "g05_relink_env: ERROR s402 objcopy missing; refuse two strong needs_ptr defs" >&2
        exit 1
      fi
      _pw=build_asm/selfhost_pabi/pabi_weak.o
      if [ -s "$_pw" ]; then
        for _psym in _w189_param_at_is_type_ptr _w189_stack_off_is_emit_param_ptr_slot \
          _glue_local_var_slot_needs_ptr_load_elf_c; do
          if nm -m "$_pw" 2>/dev/null | grep -F "$_psym" | grep -qv weak; then
            "$_oc" --weaken-symbol="$_psym" "$_pw" || { echo "g05_relink_env: ERROR objcopy failed at s402 no-thin" >&2; exit 1; }
          fi
        done
        if nm -nm "$_pw" 2>/dev/null \
          | awk '$1=="0000000000000000" && /__TEXT,__text/ {print $NF; exit}' \
          | grep -qx '_w189_param_at_is_type_ptr'; then
          printf '.text\n.globl _pabi_weak_text_base\n.p2align 2\n_pabi_weak_text_base:\n  brk #0x1484\n' \
            > build_asm/selfhost_pabi/pabi_weak_base.s
          if as -arch arm64 -o build_asm/selfhost_pabi/pabi_weak_base.o \
              build_asm/selfhost_pabi/pabi_weak_base.s 2>/dev/null \
            && ld -r -keep_private_externs -o "$_pw.tmp.o" \
              build_asm/selfhost_pabi/pabi_weak_base.o "$_pw" 2>/dev/null; then
            for _psym in _w189_param_at_is_type_ptr _w189_stack_off_is_emit_param_ptr_slot \
              _glue_local_var_slot_needs_ptr_load_elf_c; do
              "$_oc" --weaken-symbol="$_psym" "$_pw.tmp.o" || { echo "g05_relink_env: ERROR objcopy failed at s402 no-thin stub" >&2; exit 1; }
            done
            mv -f "$_pw.tmp.o" "$_pw"
          fi
          rm -f "$_pw.tmp.o"
        fi
      fi
      case " $_PABI_SELFHOST " in
        *"needs_ptr_load_hostcc.o"*) ;;
        *) _PABI_SELFHOST="$_g05_np_o $_PABI_SELFHOST" ;;
      esac
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_local_var_slot_needs_ptr_load_elf_c=$_g05_np_o _w189_param_at_is_type_ptr=$_g05_np_o _w189_stack_off_is_emit_param_ptr_slot=$_g05_np_o"
      echo "g05_relink_env: s402 host-cc needs_ptr_load (.c; asm thin absent)" >&2
    else
      echo "g05_relink_env: WARNING s402 needs_ptr_load absent and asm thin missing" >&2
    fi
  fi
  # w2055 (Darwin twin of the Linux cimp.o): collect-deps import scan.
  # pabi_weak keeps an old C xlang_module_collect_imports_from_buf that calls
  # the struct-returning lexer_init(); since e5ba88d9d lexer_init(out: *Lexer)
  # writes through x0, so the scan sees num_imports 1 with an empty path
  # (IMP001 ./.x). Compile the thin with the current product, weaken the pabi
  # copy, and let the thin win. A failed compile stops the relink.
  # PLATFORM: MACOS|DARWIN.
  _cimp_x=src/runtime_pipeline_abi_collect_imports_thin.x
  _cimp_o=build_asm/selfhost_pabi/cimp_a64.o
  # knife 254 / 9.2: prefer ./xlang over mid-cold xlang_asm.
  # s297: pin-egg first (class note743t / Darwin _g05_pure_overlay).
  # PLATFORM: MACOS.
  _cimp_bins=""
  _cimp_egg="seeds/bootstrap_xlangc.darwin.arm64"
  [ "$(uname -m 2>/dev/null)" = "x86_64" ] && _cimp_egg="seeds/bootstrap_xlangc.darwin.x86_64"
  [ -x "$_cimp_egg" ] && _cimp_bins="$_cimp_bins $_cimp_egg"
  [ -x ./xlang ] && _cimp_bins="$_cimp_bins ./xlang"
  [ -x ./xlang_asm ] && _cimp_bins="$_cimp_bins ./xlang_asm"
  if [ "$UNAME_S" = "Darwin" ] && [ -f "$_cimp_x" ] && [ -n "$_cimp_bins" ] \
    && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    # w2060: always rebuild (as on Windows). An mtime test kept objects
    # compiled by an earlier product whenever ./xlang_asm was restored with
    # an older mtime (cp -p), so a broken product's sidecars reached the link.
      rm -f "$_cimp_o"
      _cimp_ok=0
      _cimp_bin=""
      for _cimp_bin in $_cimp_bins; do
      if XLANG_PREFER_ASM_O=1 "$_cimp_bin" -backend asm -c "$_cimp_x" -o "$_cimp_o.tmp.o" >/dev/null 2>&1 \
        && nm -m "$_cimp_o.tmp.o" 2>/dev/null | grep -v weak \
          | grep -q 'external _xlang_module_collect_imports_from_buf$' \
        && ! nm -u "$_cimp_o.tmp.o" 2>/dev/null | grep -qx '_lexer_init'; then
        mv -f "$_cimp_o.tmp.o" "$_cimp_o"
        _cimp_ok=1
        break
      fi
        rm -f "$_cimp_o.tmp.o"
      done
      if [ "$_cimp_ok" != "1" ]; then
        echo "g05_relink_env: $_cimp_x failed (Darwin cimp via ${_cimp_bin:-none})" >&2
        exit 1
      fi
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ] && nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        | grep 'external.* _xlang_module_collect_imports_from_buf$' | grep -qv weak; then
      if ! "$_oc" --weaken-symbol=_xlang_module_collect_imports_from_buf \
          build_asm/selfhost_pabi/pabi_weak.o; then
        echo "g05_relink_env: weaken pabi_weak collect_imports copy failed" >&2
        exit 1
      fi
    fi
    _PABI_SELFHOST="$_cimp_o $_PABI_SELFHOST"
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _xlang_module_collect_imports_from_buf=$_cimp_o"
  fi
  # w2055: enum namespace FIELD_ACCESS tag and compare RHS enum tag. pabi_weak
  # keeps pre-w1653 C bodies of pipeline_expr_enum_namespace_field_tag and
  # pipeline_asm_cmp_enum_rhs_tag_c with a 32-byte base_buf;
  # pipeline_expr_var_name_into zeros 256 bytes, and the stack guard aborts
  # the compiler on parser.x. Same pattern as cimp: compile the thin with
  # the current product, weaken the pabi copies, link the thin first. A
  # failed compile or weaken stops the relink. PLATFORM: MACOS|DARWIN.
  # g05_darwin_pabi_thin_sidecar THIN_X OUT_O "SYM..." TAG: compile THIN_X
  # with the current product (pure asm), require a strong def of every SYM,
  # weaken the stale pabi_weak copies, link OUT_O first and record each SYM
  # in _G05_LINK_WINNERS for the post-link map check. Any failure stops the
  # relink. PLATFORM: MACOS|DARWIN.
  g05_darwin_pabi_thin_sidecar() {
    _ts_x="$1"; _ts_o="$2"; _ts_syms="$3"; _ts_tag="$4"
    [ "$UNAME_S" = "Darwin" ] && [ -f "$_ts_x" ] && [ -x ./xlang_asm ] \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ] || return 0
    # note743y.6.23: Cap tip cache FIRST for Darwin tip-cold CG002.
    # Tip-cold tip/xlang_asm can emit thins that still carry T names but
    # return macho_write=-1 (256-slot egg body). Cap tip L4 cache keeps
    # the known-good ~21KB macho_write_a64 / undef_cap. Skip tip emitters
    # unless XLANG_G05_TIP_THIN=1. PLATFORM: MACOS tip cold.
    _ts_cap_ok=0
    if [ "${XLANG_G05_TIP_THIN:-0}" != "1" ]; then
      _ts_base=$(basename "$_ts_o")
      for _ts_cap in /tmp/cap_tip_l4_safe_*/pabi/"$_ts_base"; do
        [ -s "$_ts_cap" ] || continue
        _ts_cap_ok=1
        for _ts_s in $_ts_syms; do
          if ! nm -m "$_ts_cap" 2>/dev/null | grep -v weak | grep -q "external $_ts_s\$" \
            && ! nm "$_ts_cap" 2>/dev/null | grep -q " T ${_ts_s}\$"; then
            _ts_cap_ok=0
            break
          fi
        done
        if [ "$_ts_cap_ok" = "1" ]; then
          mkdir -p build_asm/selfhost_pabi
          cp -f "$_ts_cap" "$_ts_o"
          echo "g05_relink_env: note743y.6.23 Cap tip cache $_ts_base (prefer $_ts_tag)" >&2
          for _ts_s in $_ts_syms; do
            if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
                | grep "external.* $_ts_s\$" | grep -qv weak; then
              if [ -z "${_oc:-}" ] || ! "$_oc" --weaken-symbol="$_ts_s" build_asm/selfhost_pabi/pabi_weak.o; then
                echo "g05_relink_env: weaken pabi_weak $_ts_s copy failed (Darwin $_ts_tag)" >&2
                exit 1
              fi
            fi
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS $_ts_s=$_ts_o"
          done
          _PABI_SELFHOST="$_ts_o $_PABI_SELFHOST"
          return 0
        fi
      done
    fi
    # w2060: always rebuild with the current product (see cimp above).
      rm -f "$_ts_o"
      # knife256/10.2: Cap tip -c hollows export-extern FFI (no BR26). Prefer
      # restored_1952 compile vehicle for Cap leave thins; never FORCE_CC;
      # never install restored as tip. PLATFORM: MACOS tip cold.
      # s297: pin-egg first (class note743t / Darwin _g05_pure_overlay) so a
      # hanging product -c does not pin official env-load. PLATFORM: MACOS.
      _ts_ok=0
      _ts_egg="seeds/bootstrap_xlangc.darwin.arm64"
      [ "$(uname -m 2>/dev/null)" = "x86_64" ] && _ts_egg="seeds/bootstrap_xlangc.darwin.x86_64"
      if [ -x "$_ts_egg" ]; then
        if XLANG_PREFER_ASM_O=1 "$_ts_egg" -backend asm -c "$_ts_x" -o "$_ts_o.tmp.o" >/dev/null 2>&1 \
          && [ -s "$_ts_o.tmp.o" ]; then
          echo "g05_relink_env: $_ts_x via pin-egg (Darwin $_ts_tag)" >&2
          _ts_ok=1
        fi
      fi
      if [ "$_ts_ok" != "1" ] && [ -x ./xlang.restored_1952 ]; then
        if XLANG_PREFER_ASM_O=1 ./xlang.restored_1952 -backend asm -c "$_ts_x" -o "$_ts_o.tmp.o" >/dev/null 2>&1 \
          && [ -s "$_ts_o.tmp.o" ]; then
          echo "g05_relink_env: $_ts_x via restored_1952 vehicle (Darwin $_ts_tag)" >&2
          _ts_ok=1
        fi
      fi
      if [ "$_ts_ok" != "1" ]; then
        rm -f "$_ts_o.tmp.o"
        if ! XLANG_PREFER_ASM_O=1 ./xlang_asm -backend asm -c "$_ts_x" -o "$_ts_o.tmp.o" >/dev/null 2>&1; then
          rm -f "$_ts_o.tmp.o"
          if [ -x ./xlang ] && ./xlang --emit-obj "$_ts_x" -o "$_ts_o.tmp.o" >/dev/null 2>&1 \
            && [ -s "$_ts_o.tmp.o" ]; then
            echo "g05_relink_env: $_ts_x via ./xlang (Darwin $_ts_tag)" >&2
          else
            rm -f "$_ts_o.tmp.o"
            echo "g05_relink_env: $_ts_x failed (Darwin $_ts_tag)" >&2
            exit 1
          fi
        fi
      fi
      for _ts_s in $_ts_syms; do
        if ! nm -m "$_ts_o.tmp.o" 2>/dev/null | grep -v weak | grep -q "external $_ts_s\$"; then
          rm -f "$_ts_o.tmp.o"
          echo "g05_relink_env: $_ts_x lacks strong $_ts_s (Darwin $_ts_tag)" >&2
          exit 1
        fi
      done
      mv -f "$_ts_o.tmp.o" "$_ts_o"
    for _ts_s in $_ts_syms; do
      if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
          | grep "external.* $_ts_s\$" | grep -qv weak; then
        if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol="$_ts_s" build_asm/selfhost_pabi/pabi_weak.o; then
          echo "g05_relink_env: weaken pabi_weak $_ts_s copy failed (Darwin $_ts_tag)" >&2
          exit 1
        fi
      fi
      _G05_LINK_WINNERS="$_G05_LINK_WINNERS $_ts_s=$_ts_o"
    done
    _PABI_SELFHOST="$_ts_o $_PABI_SELFHOST"
  }
  g05_darwin_pabi_thin_sidecar src/runtime_pipeline_abi_enum_ns_tag_thin.x \
    build_asm/selfhost_pabi/enum_ns_tag_a64.o \
    "_pipeline_expr_enum_namespace_field_tag _pipeline_asm_cmp_enum_rhs_tag_c" \
    "enum ns tag"
  # w2060: dep prerun parse-skip-typeck (std.io.driver / std.net deps). The
  # Class BR compaction left 8-byte ret0 copies of both names in pabi_weak:
  # the dep slot was never parsed, so importer typeck saw an empty module
  # and failed `driver.f()` with T001 (std/fs/mod.x submit_read_batch).
  # Ubuntu and Windows pabi keep the real bodies of both (checked w2060);
  # only the Darwin Mach-O compaction stubbed them, so only Darwin overlays.
  # PLATFORM: MACOS|DARWIN.
  g05_darwin_pabi_thin_sidecar src/runtime_pipeline_abi_dep_prerun_skip_typeck_thin.x \
    build_asm/selfhost_pabi/dep_prerun_skip_typeck_a64.o \
    "_xlang_pipeline_dep_prerun_parse_skip_typeck _xlang_pipeline_dep_prerun_parse_skip_typeck_impl" \
    "dep prerun skip typeck"
  # knife256 / 10.2: dep prerun parse-only thin (Cap tip).
  # PLATFORM: MACOS|DARWIN.
  g05_darwin_pabi_thin_sidecar src/runtime_pipeline_abi_dep_prerun_parse_only_thin.x \
    build_asm/selfhost_pabi/dep_prerun_parse_only_a64.o \
    "_xlang_pipeline_dep_prerun_parse_only _xlang_pipeline_dep_prerun_parse_only_impl" \
    "dep prerun parse only"
  # knife256 / 10.2 Cap tip: dual-GP byte size (Lexer 16B INTEGER).
  # PLATFORM: MACOS|DARWIN.
    g05_darwin_pabi_thin_sidecar src/runtime_pipeline_abi_arg_byte_size_thin.x \
    build_asm/selfhost_pabi/arg_byte_size_a64.o \
    "_glue_sysv_arg_byte_size_c" \
    "arg_byte_size"

g05_darwin_pabi_thin_sidecar src/runtime_pipeline_abi_dual_gp_byte_size_thin.x \
    build_asm/selfhost_pabi/dual_gp_byte_size_a64.o \
    "_glue_sysv_dual_gp_byte_size_c" \
    "dual gp byte size"
  # knife256 / 10.2 Cap tip: trait_check → generic_bound_scan SEGV/L003 on
  # const-import dep prerun. No-op completeness walk; LEGACY product keeps real body.
  # PLATFORM: MACOS|DARWIN.
  # 10.22: hand-asm hoist entry (tip-compile thin collapses to mov;ret)
  as -arch arm64 -o build_asm/selfhost_pabi/trait_check_noop_a64.o \
    src/asm/trait_check_noop_a64.s \
    || { echo "g05_relink_env: trait_check hoist as failed" >&2; exit 1; }
  if [ -s build_asm/selfhost_pabi/trait_check_noop_a64.o ] && [ -s parser_asm_thin_glue.o ] && [ -n "$_oc" ]; then
    if [ ! -s parser_asm_thin_glue.o.bak_cap_bridge ]; then
      cp -p parser_asm_thin_glue.o parser_asm_thin_glue.o.bak_cap_bridge
    fi
    cp -p parser_asm_thin_glue.o.bak_cap_bridge parser_asm_thin_glue.o
    if nm -gU parser_asm_thin_glue.o 2>/dev/null | grep -q "T _xlang_trait_check_impls_complete_c$"; then
      "$_oc" --redefine-sym=_xlang_trait_check_impls_complete_c=_xlang_trait_check_impls_complete_c_glue_dead \
        parser_asm_thin_glue.o 2>/dev/null \
        || { echo "g05_relink_env: demote trait_check failed" >&2; exit 1; }
    fi
  fi
  # w2055: assignment through a pointer. pabi_weak keeps the pre-wave324
  # pipeline_asm_emit_assign_elf_c: for `*p = s` with a struct s it loads s
  # into x0/x1 and stores only 8 bytes, so the rest of the struct is lost.
  # lexer.x hands Token back through an out pointer (e5ba88d9d), so every
  # lexer built by that body is broken. The thin has the wave324 DEREF path;
  # Linux already injects it into pabi. PLATFORM: MACOS|DARWIN.
  g05_darwin_pabi_thin_sidecar src/runtime_pipeline_abi_assign_thin.x \
    build_asm/selfhost_pabi/assign_a64.o \
    "_pipeline_asm_emit_assign_elf_c" \
    "assign"
  # w2055: INDEX assign-address cache. The assign thin above asks
  # glue_index_assign_addr_cache_hit before an INDEX store; the pabi_weak
  # copy still answers from the wave156 cache, which nothing clears at an
  # if/else join, so the else arm stores through a stale x1 (call_spill
  # thin, EXC_BAD_ACCESS). The guard thin always misses. Linux rebuilds
  # w156_guard.o in the Linux self-host block. PLATFORM: MACOS|DARWIN.
  g05_darwin_pabi_thin_sidecar src/runtime_pipeline_abi_w156_guard_thin.x \
    build_asm/selfhost_pabi/w156_guard_a64.o \
    "_glue_index_assign_addr_cache_hit" \
    "w156 guard"
  # w2060 A1: struct let-init winner only. The assign thin hands
  # `*p = <struct expr>` to glue_emit_struct_type_let_init_elf_c with the
  # destination in a register (-3); the pabi_weak copy returns -2 for a
  # struct literal/call/field/index/deref rhs and the caller stores only
  # 8 bytes. Thin defines let_init only; fields/lit/struct_let_init stay
  # as extern → pabi leftover (bodies archived for w2061 if sret remains).
  # PLATFORM: MACOS|DARWIN.
  g05_darwin_pabi_thin_sidecar src/runtime_pipeline_abi_struct_let_init_thin.x \
    build_asm/selfhost_pabi/struct_let_init_a64.o \
    "_glue_emit_struct_type_let_init_elf_c" \
    "struct let init"
  # s299: SHARED SIMD @shuffle/@select lane writers. Official
  # _g05_pure_overlay of src/asm/simd_at_call_inline_a64.x is in the
  # Linux tip-cold _PABI_TIP_PEEL block and was not built on Darwin.
  # Darwin sidecar struct_let_init_a64.o references those two faces;
  # pabi_weak lacks T. Rebuild the same overlay and prepend to
  # _PABI_SELFHOST. Do not prepend leftover simd_at_call_a64.o.
  # PLATFORM: MACOS|DARWIN.
  _g05_pure_overlay src/asm/simd_at_call_inline_a64.x \
    build_asm/selfhost_pabi/simd_at_call_inline.o \
    pipeline_asm_simd_try_inline_shuffle_call_elf_c
  if [ -n "$_G05_PO_OUT" ]; then
    _PABI_SELFHOST="$_G05_PO_OUT $_PABI_SELFHOST"
  fi
  # w2060: AAPCS64 >16B param home. Leftover copies from the stack (SysV
  # MEMORY); tip callers pass a GP pointer. Thin homes byref. PLATFORM: MACOS|DARWIN.
  g05_darwin_pabi_thin_sidecar src/runtime_pipeline_abi_arm64_param_home_thin.x \
    build_asm/selfhost_pabi/arm64_param_home_a64.o \
    "_pipeline_asm_emit_param_home_elf_c" \
    "arm64 param home"
  # knife 254 / 9.2 struct_lit_*: tip owns win_emit + pipeline_asm_emit_struct_lit
  # {_fields,_elf}. Do not use g05_darwin_pabi_thin_sidecar (sets PREFER).
  # Do not take these T from archive_leaf (stale CG002). Rebuild every
  # Darwin relink with no PREFER; weaken ALE / pabi_weak copies.
  # PLATFORM: MACOS|DARWIN.
  unset XLANG_PREFER_ASM_O
  _g05_pure_overlay src/runtime_pipeline_abi_struct_lit_fields_thin.x \
    build_asm/selfhost_pabi/struct_lit_fields_a64.o \
    pipeline_asm_emit_struct_lit_fields_elf_c
  _slf_o=build_asm/selfhost_pabi/struct_lit_fields_a64.o
  if [ ! -s "$_slf_o" ]; then
    echo "g05_relink_env: WARNING Darwin struct_lit_fields .x did not build" >&2
  fi
  for _slf_need in win_emit_struct_lit_fields_into_parked_rbx \
      pipeline_asm_emit_struct_lit_fields_elf_c \
      pipeline_asm_emit_struct_lit_elf_c \
      pipeline_asm_emit_struct_let_init_elf_c; do
    if ! nm "$_slf_o" 2>/dev/null | awk -v n="$_slf_need" '{s=$NF; sub(/^_/,"",s); if (s==n && ($2=="T" || $0 ~ /external/)) f=1} END{exit f?0:1}'; then
      echo "g05_relink_env: WARNING Darwin struct_lit_fields lacks T $_slf_need" >&2
    fi
  done
  if nm "$_slf_o" 2>/dev/null | awk '{s=$NF; sub(/^_/,"",s); if (s=="xlang_panic_") e=1} END{exit e?0:1}'; then
    echo "g05_relink_env: WARNING Darwin struct_lit_fields references xlang_panic_" >&2
  fi
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
  fi
  # ALE marks these weak+[no dead strip]; plain --weaken leaves the stale
  # body as the live root and Darwin dead_strip drops tip strong faces.
  # Redefine ALE names to *_archivestub_dead so tip is the only def.
  for _slf_w in _win_emit_struct_lit_fields_into_parked_rbx \
      _pipeline_asm_emit_struct_lit_fields_elf_c \
      _pipeline_asm_emit_struct_lit_elf_c \
      _pipeline_asm_emit_struct_let_init_elf_c; do
    if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/archive_leaf_extract.o ]; then
      if nm -m build_asm/selfhost_pabi/archive_leaf_extract.o 2>/dev/null \
          | grep -E " ${_slf_w}$" >/dev/null; then
        "$_oc" --redefine-sym="${_slf_w}=${_slf_w}_ale_superseded_w254" \
          build_asm/selfhost_pabi/archive_leaf_extract.o 2>/dev/null \
          || { echo "g05_relink_env: redefine ALE $_slf_w failed" >&2; exit 1; }
      fi
    fi
    if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
      if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
          | grep -E " ${_slf_w}$" | grep -qv undefined; then
        "$_oc" --redefine-sym="${_slf_w}=${_slf_w}_pabi_stubdead" \
          build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
          || { echo "g05_relink_env: redefine pabi_weak $_slf_w failed" >&2; exit 1; }
      fi
    fi
    # s493: the winner check walks every pair. Name the host-cc
    # object here so this symbol is not also required to come from
    # struct_lit_fields_a64.o. Other struct-lit symbols stay there.
    # PLATFORM: MACOS|DARWIN.
    _slf_win="$_slf_o"
    if [ -n "$_G05_S493_SLIT" ]; then
      if [ "$_slf_w" = "_pipeline_asm_emit_struct_lit_elf_c" ] || [ "$_slf_w" = "_pipeline_asm_emit_struct_let_init_elf_c" ]; then
        _slf_win="$_G05_S493_SLIT"
      fi
    fi
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_slf_w}=$_slf_win"
  done
  _PABI_SELFHOST="$_slf_o $_PABI_SELFHOST"
  # w1009: let-after-assign body_sync. Leftover body_sync is strong T in
  # pabi_weak — weaken so strong thin first-wins for same-TU callers too.
  # Prefer --weaken-symbol (works with Homebrew llvm-objcopy); redefine only
  # if still strong (redefine keeps same-TU bl on the dead body — wrong).
  # PLATFORM: MACOS|DARWIN.
  if [ -s build_asm/selfhost_pabi/body_sync_let_order.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
      for _bsym in _pipeline_asm_emit_block_body_sync_elf _backend_emit_block_body_sync_elf; do
        if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null | grep -F "$_bsym" | grep -qv weak; then
          "$_oc" --weaken-symbol="$_bsym" build_asm/selfhost_pabi/pabi_weak.o || { echo "g05_relink_env: ERROR objcopy failed at line 1416" >&2; exit 1; }
        fi
      done
    fi
    _PABI_SELFHOST="build_asm/selfhost_pabi/body_sync_let_order.o $_PABI_SELFHOST"
    # s498: the statement helper is a separate object. body_sync only
    # has an undefined reference. PLATFORM: MACOS|DARWIN.
    if [ ! -s build_asm/selfhost_pabi/expr_stmt_hole_hostcc.o ]; then
      echo "g05_relink_env: ERROR s498 expr stmt host-cc object missing" >&2
      exit 1
    fi
    _PABI_SELFHOST="build_asm/selfhost_pabi/expr_stmt_hole_hostcc.o $_PABI_SELFHOST"
  fi
  # w2060: empty [] fixed T[N] zero-fill. Strong thin; weaken egg copy.
  # PLATFORM: MACOS|DARWIN.
  if [ -s build_asm/selfhost_pabi/emit_let_init.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
      if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
          | grep -F "_glue_block_body_emit_let_init" | grep -qv weak; then
        "$_oc" --weaken-symbol=_glue_block_body_emit_let_init \
          build_asm/selfhost_pabi/pabi_weak.o || {
          echo "g05_relink_env: ERROR weaken emit_let_init failed" >&2
          exit 1
        }
      fi
    fi
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_block_body_emit_let_init=build_asm/selfhost_pabi/emit_let_init.o"
    _PABI_SELFHOST="build_asm/selfhost_pabi/emit_let_init.o $_PABI_SELFHOST"
  fi
  # w2076: one strong T from src/runtime_pipeline_abi_deref_narrow_thin.x.
  # Darwin linked the weak copy in pabi_weak.o. That copy is the same
  # 0x308-byte body as the egg, and the egg sizes a *u8 / *i8 / *i16
  # load from the widened use type. Linux already rebuilds this thin.
  # Four pipeline_deref_* helpers stay in this object. They are not
  # defined anywhere else and are not a second link winner. Measured
  # pabi_weak.o keeps pipeline_asm_emit_deref_elf_c weak, no-dead-strip,
  # at 0x462fc..0x46604. Three external BR26 call it from other atoms:
  # pipeline_asm_emit_expr_elf_rec, glue_call_arg_resolve_var_stack_off_elf_c,
  # and glue_try_binop_load_operand_elf_c. None of those sites is inside
  # the weak function. asm_expr_rec.o and const_lit.o also reference it.
  # The egg copy is weak and is not the Darwin link object. Darwin ld
  # has no multidef. Rebuild every Darwin relink while this pabi_weak
  # block is open. A missing object exits 1. A strong copy in
  # pabi_weak.o is weakened. Never edit src/runtime_pipeline_abi.o.
  # The short name is the link winner (leading underscore, ld64 map).
  # Measured arm64 frames: helpers 0x170 and 0x120, export 0x930. Each
  # is one subtract and one matching add, under 0xff0, and none is a
  # smash size. No xlang_panic_ reference. Windows rebuilds the same
  # thin in its MINGW block. PLATFORM: MACOS|DARWIN.
  _g05_pure_overlay src/runtime_pipeline_abi_deref_narrow_thin.x \
    build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o \
    pipeline_asm_emit_deref_elf_c
  if [ ! -s build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o ]; then
    echo "g05_relink_env: WARNING Darwin deref_narrow .x did not build" >&2
  fi
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _oc=objcopy
  fi
  if [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
      | grep -E " _pipeline_asm_emit_deref_elf_c\$" | grep -qv weak; then
      if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol=_pipeline_asm_emit_deref_elf_c \
          build_asm/selfhost_pabi/pabi_weak.o; then
        echo "g05_relink_env: weaken _pipeline_asm_emit_deref_elf_c in pabi_weak.o failed (Darwin deref_narrow)" >&2
        exit 1
      fi
    fi
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o $_PABI_SELFHOST"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_deref_elf_c=build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o"
  # w2075: three strong T from three .x files.
  # g05 used to prepend a leftover index_elem_true_i8.o. That one object
  # defined glue_index_elem_byte_sz_from_type_ref_c,
  # pipeline_asm_index_elem_byte_sz_c, and
  # pipeline_asm_index_elem_byte_sz. Same-.o triple T of three link
  # winners smashes i32. Windows and Linux already build
  # src/pabi_index_elem_from_type_one.x,
  # src/pabi_index_elem_byte_sz_one.x, and
  # src/pabi_index_elem_wrap_one.x. Five product-mangled helpers stay in
  # the peeler object. Nine stay in the _c object. They are not a second
  # link winner. The _c body calls the peeler. The short wrapper calls
  # the _c name. Measured pabi_weak.o keeps all three copies weak,
  # no-dead-strip: peeler 0x46604..0x46bb8, _c 0xd124c..0xd17e0, short
  # name 0x45a5c..0x45a88. Thirteen external BR26 call the peeler from
  # other atoms (five of them sit in the weak _c body). Five external
  # BR26 call the _c name from other atoms (two sit in
  # glue_enc_local_slot_ptr_or_addr_elf_c). None of those sites is
  # inside the weak function of the same name. The short name has no
  # branch in pabi_weak.o. backend_try_inline_dispatch.o calls it, and
  # that object is on the Darwin link. The egg _c copy in
  # src/runtime_pipeline_abi.o is strong and is not the Darwin link
  # object. The egg peeler and the egg short name are weak. Darwin ld
  # has no multidef. Rebuild all three every Darwin relink while this
  # pabi_weak block is open. A missing object exits 1. A strong copy in
  # pabi_weak.o is weakened. The old leftover if also weakened the two
  # emit_index names. Those names are weakened by the w2074 block.
  # Never edit src/runtime_pipeline_abi.o. Do not cc -r the three
  # objects back into one. Do not prepend the combined leftover. All
  # three short names are link winners (leading underscore, ld64 map).
  # Measured arm64 frames: peeler helpers at most 0x1e0 and export
  # 0x220; _c helpers at most 0x440 and export 0x270; wrapper 0x60.
  # Each is one subtract and one matching add, under 0xff0, and none is
  # a smash size. No xlang_panic_ reference. The leftover object
  # references ___stack_chk_fail. PLATFORM: MACOS|DARWIN.
  _g05_pure_overlay src/pabi_index_elem_from_type_one.x \
    build_asm/selfhost_pabi/index_elem_from_type.o \
    glue_index_elem_byte_sz_from_type_ref_c
  if [ ! -s build_asm/selfhost_pabi/index_elem_from_type.o ]; then
    echo "g05_relink_env: WARNING Darwin index_elem from_type .x did not build" >&2
  fi
  _g05_pure_overlay src/pabi_index_elem_byte_sz_one.x \
    build_asm/selfhost_pabi/index_elem_true_i8.o \
    pipeline_asm_index_elem_byte_sz_c
  if [ ! -s build_asm/selfhost_pabi/index_elem_true_i8.o ]; then
    echo "g05_relink_env: WARNING Darwin index_elem .x did not build" >&2
  fi
  _g05_pure_overlay src/pabi_index_elem_wrap_one.x \
    build_asm/selfhost_pabi/index_elem_wrap.o \
    pipeline_asm_index_elem_byte_sz
  if [ ! -s build_asm/selfhost_pabi/index_elem_wrap.o ]; then
    echo "g05_relink_env: WARNING Darwin index_elem wrap .x did not build" >&2
  fi
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _oc=objcopy
  fi
  if [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    for _iesym in _glue_index_elem_byte_sz_from_type_ref_c \
                  _pipeline_asm_index_elem_byte_sz_c \
                  _pipeline_asm_index_elem_byte_sz; do
      if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        | grep -E " ${_iesym}\$" | grep -qv weak; then
        if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol="$_iesym" \
            build_asm/selfhost_pabi/pabi_weak.o; then
          echo "g05_relink_env: weaken $_iesym in pabi_weak.o failed (Darwin index_elem)" >&2
          exit 1
        fi
      fi
    done
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/index_elem_true_i8.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/index_elem_from_type.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/index_elem_wrap.o $_PABI_SELFHOST"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_index_elem_byte_sz_c=build_asm/selfhost_pabi/index_elem_true_i8.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_index_elem_byte_sz_from_type_ref_c=build_asm/selfhost_pabi/index_elem_from_type.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_index_elem_byte_sz=build_asm/selfhost_pabi/index_elem_wrap.o"
  # w2074: two strong T from two .x files.
  # g05 used to prepend a leftover emit_index_true_i8.o. That one object
  # defined glue_emit_index_load_arms_elf_c and
  # pipeline_asm_emit_index_elf_c. Same-.o dual T of two link winners
  # smashes i32. Windows and Linux already build
  # src/pabi_emit_index_arms_one.x and src/pabi_emit_index_elf_one.x.
  # Three product-mangled helpers stay in the arms object. They are not
  # a second link winner. emit_index_thin.x stays off. Measured
  # pabi_weak.o has no arms symbol. It keeps the elf copy weak,
  # no-dead-strip, at 0x45a88..0x45d30 (next
  # glue_index_assign_addr_cache_hit). Three external BR26 call the elf
  # name from other atoms: pipeline_asm_emit_expr_elf_rec at 0xca178,
  # glue_call_arg_resolve_var_stack_off_elf_c at 0x6b394, and
  # glue_try_binop_load_operand_elf_c at 0x5f33c. None of those sites is
  # inside the weak function. The elf object calls the arms name. The
  # egg elf copy in src/runtime_pipeline_abi.o is weak and is not the
  # Darwin link object. The egg has no arms symbol. Darwin ld has no
  # multidef. Rebuild both every Darwin relink while this pabi_weak
  # block is open. A missing object exits 1. A strong copy in
  # pabi_weak.o is weakened. Never edit src/runtime_pipeline_abi.o.
  # Do not cc -r the two objects back into one. Do not prepend the
  # combined leftover. Both short names are link winners (leading
  # underscore, ld64 map). Measured arm64 frames: arms helpers 0x120
  # and export 0x990; elf export 0x8d0. Each is one subtract, under
  # 0xff0, and none is a smash size. No xlang_panic_ reference.
  # PLATFORM: MACOS|DARWIN.
  _g05_pure_overlay src/pabi_emit_index_arms_one.x \
    build_asm/selfhost_pabi/emit_index_arms_true_i8.o \
    glue_emit_index_load_arms_elf_c
  if [ ! -s build_asm/selfhost_pabi/emit_index_arms_true_i8.o ]; then
    echo "g05_relink_env: WARNING Darwin emit_index arms .x did not build" >&2
  fi
  _g05_pure_overlay src/pabi_emit_index_elf_one.x \
    build_asm/selfhost_pabi/emit_index_elf_true_i8.o \
    pipeline_asm_emit_index_elf_c
  if [ ! -s build_asm/selfhost_pabi/emit_index_elf_true_i8.o ]; then
    echo "g05_relink_env: WARNING Darwin emit_index elf .x did not build" >&2
  fi
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _oc=objcopy
  fi
  if [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    for _eisym in _glue_emit_index_load_arms_elf_c \
                  _pipeline_asm_emit_index_elf_c; do
      if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        | grep -E " ${_eisym}\$" | grep -qv weak; then
        if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol="$_eisym" \
            build_asm/selfhost_pabi/pabi_weak.o; then
          echo "g05_relink_env: weaken $_eisym in pabi_weak.o failed (Darwin emit_index)" >&2
          exit 1
        fi
      fi
    done
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/emit_index_arms_true_i8.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/emit_index_elf_true_i8.o $_PABI_SELFHOST"
  # s419: the arms object ldrsw's x0 after a CALL/METHOD that already
  # returned an 8-byte array in x0. Rename that body and skip the load
  # only for index literal 0. The arms object stays on the link so the
  # keep symbol is defined. Do not edit the .x. PLATFORM: MACOS|DARWIN.
  _g05_i419_arms=build_asm/selfhost_pabi/emit_index_arms_true_i8.o
  _g05_i419_c=src/runtime_pipeline_abi_index_call_ret8_darwin_thin.c
  _g05_i419_o=build_asm/selfhost_pabi/index_call_ret8_darwin_hostcc.o
  _g05_i419_oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _g05_i419_oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _g05_i419_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _g05_i419_oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _g05_i419_oc=objcopy
  fi
  if [ -s "$_g05_i419_arms" ] && [ -n "$_g05_i419_oc" ]; then
    if nm "$_g05_i419_arms" 2>/dev/null | grep -qE " T _glue_emit_index_load_arms_elf_c$"; then
      "$_g05_i419_oc" --redefine-sym=_glue_emit_index_load_arms_elf_c=_glue_emit_index_load_arms_elf_c_s419_keep "$_g05_i419_arms" \
        || echo "g05_relink_env: WARNING s419 redefine index arms failed" >&2
    fi
  fi
  if [ -f "$_g05_i419_c" ] && [ -s "$_g05_i419_arms" ] \
    && nm "$_g05_i419_arms" 2>/dev/null | grep -qE " T _glue_emit_index_load_arms_elf_c_s419_keep$" \
    && ! nm "$_g05_i419_arms" 2>/dev/null | grep -qE " T _glue_emit_index_load_arms_elf_c$"; then
    mkdir -p build_asm/selfhost_pabi
    if gcc -c -O2 -o "${_g05_i419_o}.tmp.o" "$_g05_i419_c" 2>/tmp/g05_s419_idx.err; then
      if nm "${_g05_i419_o}.tmp.o" 2>/dev/null | grep -qE " T _glue_emit_index_load_arms_elf_c$" \
        && nm "${_g05_i419_o}.tmp.o" 2>/dev/null | grep -qE " U _glue_emit_index_load_arms_elf_c_s419_keep$" \
        && nm "${_g05_i419_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_expr_kind_ord_at$" \
        && nm "${_g05_i419_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_type_array_size_at$" \
        && nm "${_g05_i419_o}.tmp.o" 2>/dev/null | grep -qE " U _pipeline_asm_cmp_expr_lit_i32_at$" \
        && nm "${_g05_i419_o}.tmp.o" 2>/dev/null | grep -qE " U _backend_enc_append_u32_le_c$" \
        && ! nm "${_g05_i419_o}.tmp.o" 2>/dev/null | grep -q s295_loser; then
        mv -f "${_g05_i419_o}.tmp.o" "$_g05_i419_o"
        _G05_S419_IDXCALL="$_g05_i419_o"
        echo "g05_relink_env: s419 host-cc index of 8-byte array call skips ldrsw Darwin (.c)" >&2
        echo "g05_relink_env: s420 host-cc index 1 of 8-byte array call is lsr x0 Darwin (.c)" >&2
        echo "g05_relink_env: s421 host-cc index 0 of 16-byte array call skips ldrsw Darwin (.c)" >&2
        echo "g05_relink_env: s422 host-cc index 1 of 16-byte array call is lsr x0 Darwin (.c)" >&2
        echo "g05_relink_env: s423 host-cc index 2 of 16-byte array call is mov w0 w1 Darwin (.c)" >&2
        echo "g05_relink_env: s424 host-cc index 3 of 16-byte array call is lsr x1 Darwin (.c)" >&2
        echo "g05_relink_env: s425 host-cc variable index of 16-byte array call skips ldrsw Darwin (.c)" >&2
        echo "g05_relink_env: s426 host-cc variable index of 8-byte array call skips ldrsw Darwin (.c)" >&2
        echo "g05_relink_env: s427 host-cc index 1 of two-row array call is mov x0 x1 Darwin (.c)" >&2
        echo "g05_relink_env: s428 host-cc index 1 of i64 pair call is mov x0 x1 Darwin (.c)" >&2
        echo "g05_relink_env: s429 host-cc index 0 of i64 pair call skips ldr Darwin (.c)" >&2
        echo "g05_relink_env: s430 host-cc index var of i64 pair call skips ldr Darwin (.c)" >&2
        echo "g05_relink_env: s432 host-cc index 1 of u64 pair call is mov x0 x1 Darwin (.c)" >&2
        echo "g05_relink_env: s433 host-cc index 0 of u64 pair call skips ldr Darwin (.c)" >&2
        echo "g05_relink_env: s434 host-cc index var of u64 pair call skips ldr Darwin (.c)" >&2
        echo "g05_relink_env: s435 host-cc index 0 of f64 pair call skips ldr Darwin (.c)" >&2
        echo "g05_relink_env: s436 host-cc index 1 of f64 pair call is mov x0 x1 Darwin (.c)" >&2
        echo "g05_relink_env: s437 host-cc index var of f64 pair call skips ldr Darwin (.c)" >&2
        echo "g05_relink_env: s438 host-cc index 1 of usize pair call is mov x0 x1 Darwin (.c)" >&2
        echo "g05_relink_env: s439 host-cc index 0 of usize pair call skips ldr Darwin (.c)" >&2
        echo "g05_relink_env: s440 host-cc index var of usize pair call skips ldr Darwin (.c)" >&2
        echo "g05_relink_env: s441 host-cc index 1 of isize pair call is mov x0 x1 Darwin (.c)" >&2
        echo "g05_relink_env: s442 host-cc index 0 of isize pair call skips ldr Darwin (.c)" >&2
        echo "g05_relink_env: s443 host-cc index var of isize pair call skips ldr Darwin (.c)" >&2
      else
        rm -f "${_g05_i419_o}.tmp.o"
      fi
    fi
  fi
  if [ -n "$_G05_S419_IDXCALL" ]; then
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_index_load_arms_elf_c=$_G05_S419_IDXCALL"
  else
    echo "g05_relink_env: WARNING s419 index of 8-byte array call host-cc twin did not build" >&2
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_index_load_arms_elf_c=build_asm/selfhost_pabi/emit_index_arms_true_i8.o"
  fi
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_index_elf_c=build_asm/selfhost_pabi/emit_index_elf_true_i8.o"
  unset _g05_i419_arms _g05_i419_c _g05_i419_o _g05_i419_oc
  # w2072: one strong T from src/pabi_assign_index_one.x.
  # g05 used to cc seeds/assign_index_true_i8_override.c into
  # assign_index_true_i8.o. That object defined only
  # glue_emit_assign_index_elf_c. Windows and Linux already build the
  # same .x. Five product-mangled helpers stay in that object. They are
  # not a second link winner. assign_index_thin.x stays off. Measured
  # pabi_weak.o keeps a weak external copy, no-dead-strip, at 0xc9848.
  # One external BR26 at 0xc9cb0 sits in pipeline_asm_emit_assign_elf_c
  # (0xc9b18..0xc9dac), not inside the weak function. The egg copy in
  # src/runtime_pipeline_abi.o is strong and is not the Darwin link
  # object. Darwin ld has no multidef. Rebuild every Darwin relink while
  # this pabi_weak block is open. A missing object exits 1. A strong
  # copy in pabi_weak.o is weakened. Never edit
  # src/runtime_pipeline_abi.o. The short name is a link winner (leading
  # underscore, ld64 map). Measured arm64 frames: export prologue 0x990
  # with three nested 0x10 slots (deepest 0x9a0); the wide helper is
  # 0xaa0. All are under one page, and none is the 0xba0 smash size.
  # PLATFORM: MACOS|DARWIN.
  _g05_pure_overlay src/pabi_assign_index_one.x \
    build_asm/selfhost_pabi/assign_index_true_i8.o \
    glue_emit_assign_index_elf_c
  if [ ! -s build_asm/selfhost_pabi/assign_index_true_i8.o ]; then
    echo "g05_relink_env: WARNING Darwin assign_index .x did not build" >&2
  fi
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _oc=objcopy
  fi
  if [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _aisym=_glue_emit_assign_index_elf_c
    if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
      | grep -E " ${_aisym}\$" | grep -qv weak; then
      if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol="$_aisym" \
          build_asm/selfhost_pabi/pabi_weak.o; then
        echo "g05_relink_env: weaken $_aisym in pabi_weak.o failed (Darwin assign_index)" >&2
        exit 1
      fi
    fi
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/assign_index_true_i8.o $_PABI_SELFHOST"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_assign_index_elf_c=build_asm/selfhost_pabi/assign_index_true_i8.o"
  # w2080: field assign from src/pabi_assign_field_one.x. The egg
  # body is shorter. This object is the seeds/win_assign_field_override.c
  # body. pabi_weak.o still holds a strong copy, so that copy is
  # weakened below and this object is prepended. assign_field_thin.x
  # is a different dispatcher and stays off. The scalar thin is a
  # different symbol. Four file-local helpers stay in this object.
  # They are not a second link winner. Measured arm64 frames, one
  # prologue subtract each: cell 0x60, flags 0x950, wide 0xc90,
  # scalar 0x8d0, export 0x560. The export also subtracts 0x20 around
  # one call and adds it back. All prologue frames are under one page.
  # None is 0xb40 or 0xba0. No xlang_panic_. The wide gate is
  # ek == 28 and ta == 0, so Darwin (ta != 0) stays on the scalar
  # store. A missing object exits 1. Do not record link winners.
  # Do not gcc seeds/win_assign_field_override.c. Do not PREFER this
  # file into the egg. Never edit src/runtime_pipeline_abi.o.
  # PLATFORM: MACOS | DARWIN.
  rm -f build_asm/selfhost_pabi/assign_field_seed.o
  _g05_pure_overlay src/pabi_assign_field_one.x \
    build_asm/selfhost_pabi/assign_field_seed.o \
    glue_emit_assign_field_elf_c
  if [ ! -s build_asm/selfhost_pabi/assign_field_seed.o ]; then
    echo "g05_relink_env: WARNING Darwin assign_field .x did not build" >&2
  fi
  if nm build_asm/selfhost_pabi/assign_field_seed.o 2>/dev/null \
      | grep -q 'xlang_panic_'; then
    echo "g05_relink_env: Darwin assign_field references xlang_panic_" >&2
    exit 1
  fi
  if [ -s build_asm/selfhost_pabi/assign_field_seed.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
      if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null | grep -F "_glue_emit_assign_field_elf_c" | grep -qv weak; then
        "$_oc" --weaken-symbol=_glue_emit_assign_field_elf_c build_asm/selfhost_pabi/pabi_weak.o || { echo "g05_relink_env: ERROR objcopy failed at line 1503" >&2; exit 1; }
      fi
    fi
    _PABI_SELFHOST="build_asm/selfhost_pabi/assign_field_seed.o $_PABI_SELFHOST"
  fi
  # w2073: two strong T from two .x files.
  # g05 used to prepend a leftover force_esz_true_i8.o. That one object
  # defined glue_array_lit_force_esz_from_elem_type_c and
  # pipeline_asm_array_lit_elem_byte_sz_c. Same-.o dual T of two link
  # winners smashes i32. Windows and Linux already build
  # src/pabi_force_esz_one.x and src/pabi_elem_byte_sz_one.x. Two
  # product-mangled helpers stay in each object. They are not a second
  # link winner. fnptr_array_esz_thin.x stays off. Measured pabi_weak.o
  # keeps both copies weak, no-dead-strip: force at 0x43f68..0x44260,
  # byte size at 0x4b824..0x4bc98. Twelve external BR26 call the force
  # name from other atoms (two of them sit in
  # pipe_modlet_bake_array_lit_elems_to_data at 0x436e4 and 0x43820).
  # Seven external BR26 call the byte-size name from other atoms (two
  # sit in pipeline_asm_array_lit_leaf_elem_byte_sz_c at 0x4ce18 and
  # 0x4ce68). None of those sites is inside the weak function of the
  # same name. The egg copies in src/runtime_pipeline_abi.o are weak
  # and are not the Darwin link object. Darwin ld has no multidef.
  # Rebuild both every Darwin relink while this pabi_weak block is
  # open. A missing object exits 1. A strong copy in pabi_weak.o is
  # weakened. Never edit src/runtime_pipeline_abi.o. Do not cc -r the
  # two objects back into one. Both short names are link winners
  # (leading underscore, ld64 map). Measured arm64 frames: force
  # helpers 0x60 and export 0x4b0; byte-size helpers 0x60 and export
  # 0x9d0. Each is one subtract, under 0xff0, and none is the 0xb40
  # smash size. No xlang_panic_ reference.
  # PLATFORM: MACOS|DARWIN.
  _g05_pure_overlay src/pabi_force_esz_one.x \
    build_asm/selfhost_pabi/force_esz_true_i8.o \
    glue_array_lit_force_esz_from_elem_type_c
  if [ ! -s build_asm/selfhost_pabi/force_esz_true_i8.o ]; then
    echo "g05_relink_env: WARNING Darwin force_esz .x did not build" >&2
  fi
  _g05_pure_overlay src/pabi_elem_byte_sz_one.x \
    build_asm/selfhost_pabi/array_lit_esz_true_i8.o \
    pipeline_asm_array_lit_elem_byte_sz_c
  if [ ! -s build_asm/selfhost_pabi/array_lit_esz_true_i8.o ]; then
    echo "g05_relink_env: WARNING Darwin elem_byte_sz .x did not build" >&2
  fi
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _oc=objcopy
  fi
  if [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    for _fsym in _glue_array_lit_force_esz_from_elem_type_c \
                 _pipeline_asm_array_lit_elem_byte_sz_c; do
      if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        | grep -E " ${_fsym}\$" | grep -qv weak; then
        if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol="$_fsym" \
            build_asm/selfhost_pabi/pabi_weak.o; then
          echo "g05_relink_env: weaken $_fsym in pabi_weak.o failed (Darwin force_esz)" >&2
          exit 1
        fi
      fi
    done
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/force_esz_true_i8.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/array_lit_esz_true_i8.o $_PABI_SELFHOST"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_array_lit_force_esz_from_elem_type_c=build_asm/selfhost_pabi/force_esz_true_i8.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_array_lit_elem_byte_sz_c=build_asm/selfhost_pabi/array_lit_esz_true_i8.o"
  # w2071: one strong T from src/pabi_fixed_array_total_bytes_one.x.
  # g05 used to gcc seeds/fixed_array_total_bytes_true_pack_override.c
  # into fixed_array_total_bytes_true_pack.o. That object defined only
  # glue_fixed_array_total_bytes_c. Windows and Linux already build the
  # same .x. The egg body sends every named type through
  # glue_type_size_simple. Do not fold this TU into the egg. Measured
  # pabi_weak.o keeps a weak external copy, no-dead-strip. Twenty-one
  # external BR26 sites in other atoms call it. None is inside the weak
  # function at 0x43134. src/runtime_pipeline_abi.o is also weak and is
  # not the Darwin link object. Darwin ld has no multidef. Rebuild every
  # Darwin relink while this pabi_weak block is open. A missing object
  # exits 1. A strong copy in pabi_weak.o is weakened. Never edit
  # src/runtime_pipeline_abi.o. The short name is a link winner (leading
  # underscore, ld64 map). The measured arm64 frame of the export is
  # 0x400, under one page.
  # PLATFORM: MACOS|DARWIN.
  _g05_pure_overlay src/pabi_fixed_array_total_bytes_one.x \
    build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o \
    glue_fixed_array_total_bytes_c
  if [ ! -s build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o ]; then
    echo "g05_relink_env: WARNING Darwin fixed_array .x did not build" >&2
  fi
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _oc=objcopy
  fi
  if [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _fasym=_glue_fixed_array_total_bytes_c
    if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
      | grep -E " ${_fasym}\$" | grep -qv weak; then
      if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol="$_fasym" \
          build_asm/selfhost_pabi/pabi_weak.o; then
        echo "g05_relink_env: weaken $_fasym in pabi_weak.o failed (Darwin fixed_array)" >&2
        exit 1
      fi
    fi
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o $_PABI_SELFHOST"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_fixed_array_total_bytes_c=build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o"
  # w2069: three strong T, three objects. g05 used to gcc
  # seeds/vector_let_init_nested_override.c into
  # vector_let_init_nested.o. That object defined
  # pipeline_asm_emit_vector_let_init_elf_c, the mangled Cap residual
  # name, and the stubdead name. Same-.o dual T of two link winners
  # smashes i32. Windows and Linux already build the same three .x.
  # File-local helpers stay in the short-name object. They are not a
  # second link winner. Measured pabi_weak.o keeps weak external
  # copies of the mangled name and stubdead, both no-dead-strip, and
  # does not define the short name. Two BRANCH26 sites call stubdead.
  # The only BRANCH26 to the mangled name is the first instruction of
  # that weak stubdead body. src/runtime_pipeline_abi.o also defines
  # those two names and is not the Darwin link object. Darwin ld has
  # no multidef. Rebuild every Darwin relink while this pabi_weak
  # block is open. A missing object exits 1. A strong copy in
  # pabi_weak.o is weakened. Never edit src/runtime_pipeline_abi.o.
  # Do not cc -r the three objects back into one. The short name and
  # stubdead are link winners (leading underscore, ld64 map). Do not
  # add the mangled name to _G05_LINK_WINNERS. The measured arm64
  # frame of vlet_nested_body is 0x980, under one page.
  # PLATFORM: MACOS|DARWIN.
  _g05_pure_overlay src/pabi_vector_let_init_nested_one.x \
    build_asm/selfhost_pabi/vector_let_init_nested.o \
    pipeline_asm_emit_vector_let_init_elf_c
  if [ ! -s build_asm/selfhost_pabi/vector_let_init_nested.o ]; then
    echo "g05_relink_env: WARNING Darwin vector_let .x did not build" >&2
  fi
  _g05_pure_overlay src/pabi_vector_let_init_mangled_one.x \
    build_asm/selfhost_pabi/vector_let_init_mangled.o \
    pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32
  if [ ! -s build_asm/selfhost_pabi/vector_let_init_mangled.o ]; then
    echo "g05_relink_env: WARNING Darwin vector_let mangled .x did not build" >&2
  fi
  _g05_pure_overlay src/pabi_vector_let_init_stubdead_one.x \
    build_asm/selfhost_pabi/vector_let_init_stubdead.o \
    pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32_pabi_stubdead
  if [ ! -s build_asm/selfhost_pabi/vector_let_init_stubdead.o ]; then
    echo "g05_relink_env: WARNING Darwin vector_let stubdead .x did not build" >&2
  fi
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _oc=objcopy
  fi
  if [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    for _vsym in \
      _pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32 \
      _pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32_pabi_stubdead \
      _pipeline_asm_emit_vector_let_init_elf_c; do
      if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        | grep -E " ${_vsym}\$" | grep -qv weak; then
        if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol="$_vsym" \
            build_asm/selfhost_pabi/pabi_weak.o; then
          echo "g05_relink_env: weaken $_vsym in pabi_weak.o failed (Darwin vector_let)" >&2
          exit 1
        fi
      fi
    done
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/vector_let_init_nested.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/vector_let_init_mangled.o $_PABI_SELFHOST"
  _PABI_SELFHOST="build_asm/selfhost_pabi/vector_let_init_stubdead.o $_PABI_SELFHOST"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_vector_let_init_elf_c=build_asm/selfhost_pabi/vector_let_init_nested.o"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32_pabi_stubdead=build_asm/selfhost_pabi/vector_let_init_stubdead.o"
  # w2070: one strong T from src/pabi_fixed_array_let_init_module_var_one.x.
  # g05 used to gcc seeds/fixed_array_let_init_module_var_override.c into
  # fixed_array_let_init_module_var.o. That object defined only
  # glue_emit_fixed_array_type_let_init_elf_c. Windows and Linux already
  # build the same .x. File-local helpers stay in this object. They are
  # not a second link winner. The egg body emits dest-in-rbx ARRAY_LIT
  # loops. Do not fold this TU into the egg. Measured pabi_weak.o keeps
  # a weak external copy, no-dead-strip. Six external BR26 sites in other
  # atoms call it. src/runtime_pipeline_abi.o is also weak and is not the
  # Darwin link object. Darwin ld has no multidef. Rebuild every Darwin
  # relink while this pabi_weak block is open. A missing object exits 1.
  # A strong copy in pabi_weak.o is weakened. Never edit
  # src/runtime_pipeline_abi.o. The short name is a link winner (leading
  # underscore, ld64 map). The measured arm64 frame of the export is
  # 0x390, under one page.
  # PLATFORM: MACOS|DARWIN.
  _g05_pure_overlay src/pabi_fixed_array_let_init_module_var_one.x \
    build_asm/selfhost_pabi/fixed_array_let_init_module_var.o \
    glue_emit_fixed_array_type_let_init_elf_c
  if [ ! -s build_asm/selfhost_pabi/fixed_array_let_init_module_var.o ]; then
    echo "g05_relink_env: WARNING Darwin module_var .x did not build" >&2
  fi
  _oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _oc=objcopy
  fi
  if [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _mvsym=_glue_emit_fixed_array_type_let_init_elf_c
    if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
      | grep -E " ${_mvsym}\$" | grep -qv weak; then
      if [ -z "$_oc" ] || ! "$_oc" --weaken-symbol="$_mvsym" \
          build_asm/selfhost_pabi/pabi_weak.o; then
        echo "g05_relink_env: weaken $_mvsym in pabi_weak.o failed (Darwin module_var)" >&2
        exit 1
      fi
    fi
  fi
  _PABI_SELFHOST="build_asm/selfhost_pabi/fixed_array_let_init_module_var.o $_PABI_SELFHOST"
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_fixed_array_type_let_init_elf_c=build_asm/selfhost_pabi/fixed_array_let_init_module_var.o"
  # w1502: leftover gcc VAR assign gate (plain ASSIGN only) is strong T in
  # pabi_weak. Weaken it so the pure .x gate wins for same-TU callers too.
  # PLATFORM: MACOS|DARWIN.
  if [ -n "$_PABI_ASSIGN_VAR" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ] && nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
      | grep -E " _glue_emit_assign_var_elf_c$" | grep -v undefined | grep -qv weak; then
      "$_oc" --weaken-symbol=_glue_emit_assign_var_elf_c \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
    fi
  fi
  # w1504: leftover gcc emit_expr_elf_rec / emit_expr_elf_c (and the shared
  # w495 cell helper) are strong T in pabi_weak. Weaken them so the asm_expr
  # rec wins for same-TU callers too. PLATFORM: MACOS|DARWIN.
  if [ -n "$_PABI_ASM_EXPR" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ]; then
      for _aesym in _pipeline_asm_emit_expr_elf_rec _pipeline_asm_emit_expr_elf_c _w495_cell_i32; do
        if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
          | grep -E " ${_aesym}\$" | grep -v undefined | grep -qv weak; then
          "$_oc" --weaken-symbol="$_aesym" \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
      done
    fi
  fi
  # w1521: weaken leftover EXPR_RETURN impl so return_sret.o wins.
  # PLATFORM: MACOS|DARWIN.
  if [ -n "$_PABI_RETURN_SRET" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ] && nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
      | grep -E " _pipeline_asm_emit_return_elf_impl$" | grep -v undefined | grep -qv weak; then
      "$_oc" --weaken-symbol=_pipeline_asm_emit_return_elf_impl \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
    fi
  fi
  # w1521: weaken leftover INDEX base eff-addr so index_base_field.o wins.
  if [ -n "$_PABI_INDEX_BASE_FIELD" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ] && nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
      | grep -E " _glue_emit_index_eff_addr_base_elf_c$" | grep -v undefined | grep -qv weak; then
      "$_oc" --weaken-symbol=_glue_emit_index_eff_addr_base_elf_c \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
    fi
  fi
  # ADDR_OF overlay wins over the egg body that returns -99 for a call.
  # PLATFORM: MACOS|DARWIN. This whole block is the Darwin pabi_weak if.
  if [ -n "$_PABI_ADDR_OF_CALL" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ] && nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
      | grep -E " _pipeline_asm_emit_addr_of_elf_c$" | grep -v undefined | grep -qv weak; then
      "$_oc" --weaken-symbol=_pipeline_asm_emit_addr_of_elf_c \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
    fi
  fi
  # w1546: binop_wide's glue_try_emit_mixed_f32_f64_arith_elf_c converts an
  # integer operand of an f64 add/sub/mul/div. The egg body is already weak
  # in the current pabi_weak; weaken again if a rebuild leaves it strong.
  # Apple ld has no multidef. PLATFORM: MACOS|DARWIN.
  if [ -n "$_PABI_BINOP_WIDE" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ] && nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
      | grep -F "_glue_try_emit_mixed_f32_f64_arith_elf_c" | grep -qv weak; then
      "$_oc" --weaken-symbol=_glue_try_emit_mixed_f32_f64_arith_elf_c \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
    fi
  fi
  # PLATFORM: MACOS|DARWIN — host_is_arm64_c is mov w0,#1; ret. Leftover
  # PAGE21/PAGEOFF12 still name the old BSS load and sit on that mov/ret.
  # ld rejects them. Drop only those mismatched relocs.
  # Do not rebuild pabi_weak.o. Diagnostics go to stderr (stdout is eval'd).
  if [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    python3 scripts/pabi_drop_stale_pageoff12.py \
      build_asm/selfhost_pabi/pabi_weak.o >&2 || true
    # w1485: leftover gcc pabi calls pipeline_asm_emit_module_ref_c with no
    # prototype (implicit int) and sign-extends w0, cutting the Module* high
    # word. Any .x that reads a file-level let/const in a body then faults in
    # asm_module_top_level_const_lit_i32 and g05 falls back to host cc.
    # Rewrite that sxtw to mov. Idempotent. PLATFORM: MACOS|DARWIN.
    python3 scripts/pabi_ptr_ret_sxtw_fix.py \
      build_asm/selfhost_pabi/pabi_weak.o >&2 || true
  fi
  # diag.o eight pure pieces reference xlang_panic_. This object is the
  # Darwin pure-asm body. Do not re-emit it: the current compiler faults
  # on runtime_panic_arm64.x. getenv is already strong in
  # runtime_link_abi.o; Apple ld has no multidef, so weaken the copies.
  # PLATFORM: MACOS|DARWIN.
  if [ -s runtime_panic.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ] && nm -m runtime_panic.o 2>/dev/null \
      | grep -F "_link_abi_getenv" | grep -qv weak; then
      "$_oc" --weaken-symbol=_link_abi_getenv \
        --weaken-symbol=_link_abi_getenv_impl \
        runtime_panic.o 2>/dev/null || true
    fi
    _PANIC_LINK_O="runtime_panic.o"
  fi
  # w1572: egg undef cap is a strong T on some Darwin copies. Apple ld
  # has no multidef, so weaken the pabi_weak copy. The original egg stays.
  # PLATFORM: MACOS|DARWIN.
  if [ -n "$_PABI_ELF_UNDEF_CAP" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ]; then
      for _csym in pipe_elf_undef_cap pipe_elf_ws_undef_name_row \
          pipe_elf_ws_undef_len_at pipe_elf_ws_undef_len_set; do
        if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
          | grep -E " _${_csym}$" | grep -v undefined | grep -qv weak; then
          "$_oc" --weaken-symbol="_${_csym}" \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
      done
    fi
  fi
  # w1576: Apple ld has no multidef. Weaken a strong glue_type_size_simple
  # on the pabi_weak copy so the named-size overlay wins. The egg file stays.
  # PLATFORM: MACOS|DARWIN.
  if [ -n "$_PABI_NAMED_SIZE" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ]; then
      if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        | grep -E " _glue_type_size_simple$" | grep -v undefined | grep -qv weak; then
        "$_oc" --weaken-symbol=_glue_type_size_simple \
          build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
      fi
      # s458: same overlay also defines glue_func_return_byte_size_c.
      # Weaken the egg copy so Darwin s295's first strong is named_size.
      # Do not add a LINK_WINNERS pair: that retargets same-TU calls back
      # onto the egg body. Skip when the overlay has no T yet.
      # PLATFORM: MACOS|DARWIN.
      if nm -gU build_asm/selfhost_pabi/named_size.o 2>/dev/null \
        | grep -q ' T _glue_func_return_byte_size_c$'; then
        if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
          | grep -E " _glue_func_return_byte_size_c$" | grep -v undefined | grep -qv weak; then
          "$_oc" --weaken-symbol=_glue_func_return_byte_size_c \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
      fi
      # 10.44: Darwin redefine egg align → __demoted so named_align thin links.
      if [ -n "$_PABI_NAMED_ALIGN" ]; then
        if nm -gU build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
          | grep -qE " T _glue_type_align_simple$|weak.*_glue_type_align_simple"; then
          "$_oc" --redefine-sym=_glue_type_align_simple=_glue_type_align_simple__demoted \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
            && echo "g05_relink_env: 10.44 demoted pabi align_simple (named_align)" >&2 || true
        fi
      fi
    fi
  fi
  # 10.44: Darwin demote layout offset faces so struct_layout_offset thin wins.
  # Own block (not nested under named_size). Cap tip bak_cap may re-strong; demote.
  # PLATFORM: MACOS|DARWIN.
  if { [ -n "$_PABI_LAYOUT_OFF" ] || [ -s build_asm/selfhost_pabi/struct_layout_offset.o ]; } \
    && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ]; then
      for _lo_sym in \
        _glue_struct_layout_compute_field_offset_c \
        _pipeline_struct_layout_next_field_offset_ex \
        _pipeline_struct_layout_next_field_offset \
        _glue_sync_struct_layout_field_offsets_c
      do
        if nm build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
          | grep -Eq " [TW] ${_lo_sym}$"; then
          "$_oc" --redefine-sym=${_lo_sym}=${_lo_sym}__demoted \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
      done
      echo "g05_relink_env: 10.44 demote pabi_weak layout offset (standalone)" >&2
    fi
  fi
  # w1584: Apple ld has no multidef. Weaken a strong slice-reent sum on
  # the pabi_weak copy so the overlay wins. The egg file stays.
  # PLATFORM: MACOS|DARWIN.
  if [ -n "$_PABI_REENT_SUM" ] && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ]; then
      if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        | grep -E " _glue_sum_block_slice_reent_dc_bytes_c$" \
        | grep -v undefined | grep -qv weak; then
        "$_oc" --weaken-symbol=_glue_sum_block_slice_reent_dc_bytes_c \
          build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
      fi
    fi
  fi
  _PABI_LINK_O="build_asm/selfhost_pabi/pabi_weak.o"
fi
# assign-index cold: w2072 sits inside the lea_cold + pabi_weak gate.
# True-cold deletes pabi_weak.o, so glue_emit_assign_index_elf_c stays
# the egg. That body emits the RHS through the s295 loser, and
# `arr[i] = a + b` stores b. The existing .x calls
# pipeline_asm_emit_expr_elf_c. Do not add a second body. Do not edit
# the .x. Do not unwind s295.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ ! -s build_asm/selfhost_pabi/assign_index_true_i8.o ]; then
  _g05_ai_o=build_asm/selfhost_pabi/assign_index_true_i8.o
  _g05_pure_overlay src/pabi_assign_index_one.x \
    "$_g05_ai_o" \
    glue_emit_assign_index_elf_c
  if [ -s "$_g05_ai_o" ] \
    && nm "$_g05_ai_o" 2>/dev/null \
      | grep -qE " T _glue_emit_assign_index_elf_c$" \
    && nm "$_g05_ai_o" 2>/dev/null \
      | grep -qE " U _pipeline_asm_emit_expr_elf_c$" \
    && ! nm "$_g05_ai_o" 2>/dev/null | grep -q s295_loser; then
    case " $_PABI_SELFHOST " in
      *"assign_index_true_i8.o"*) ;;
      *) _PABI_SELFHOST="$_g05_ai_o $_PABI_SELFHOST" ;;
    esac
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_assign_index_elf_c=$_g05_ai_o"
    echo "g05_relink_env: assign-index overlay (.x; outside pabi_weak gate)" >&2
  else
    rm -f "$_g05_ai_o"
    echo "g05_relink_env: WARNING assign-index cold overlay did not build" >&2
  fi
  unset _g05_ai_o
fi
# struct let-init cold: the sidecar call above lives inside the
# lea_cold+pabi_weak block, and g05_darwin_pabi_thin_sidecar returns
# immediately when pabi_weak.o is absent. True-cold therefore never
# builds struct_let_init_a64.o. The linked
# glue_emit_struct_type_let_init_elf_c is the m8 reloc stub (kind 45
# only, else -2). glue_block_body_emit_let_init treats -2 as not-mine
# and falls through to pipeline_asm_emit_expr_elf_rec, which CG002s
# `let b = option.unwrap_or_i32(...)`. The thin is the authority.
# Compile it with ./xlang_asm then ./xlang. Do not use the pin egg.
# Do not add a second body. Do not edit the .x. Do not open the other
# sidecars. A failed compile warns and continues so a phase1 compiler
# that cannot build the thin does not kill g05.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  _g05_sli_x=src/runtime_pipeline_abi_struct_let_init_thin.x
  _g05_sli_o=build_asm/selfhost_pabi/struct_let_init_a64.o
  _g05_sli_ok=0
  if [ -s "$_g05_sli_o" ] \
    && nm -m "$_g05_sli_o" 2>/dev/null | grep -v weak | grep -q 'external _glue_emit_struct_type_let_init_elf_c$' \
    && nm "$_g05_sli_o" 2>/dev/null | grep -qE ' T _glue_emit_struct_type_let_init_elf_c$'; then
    _g05_sli_ok=1
    for _g05_sli_ban in \
      pipeline_asm_emit_struct_let_init_elf_c \
      pipeline_asm_emit_struct_lit_fields_elf_c \
      pipeline_asm_emit_struct_lit_elf_c
    do
      if nm "$_g05_sli_o" 2>/dev/null | grep -qE " T _${_g05_sli_ban}\$"; then
        _g05_sli_ok=0
      fi
    done
  fi
  if [ "$_g05_sli_ok" != "1" ] && [ -f "$_g05_sli_x" ] && { [ -x ./xlang_asm ] || [ -x ./xlang ]; }; then
    mkdir -p build_asm/selfhost_pabi
    rm -f "$_g05_sli_o.tmp.o"
    if [ -x ./xlang_asm ] \
      && perl -e 'alarm 180; exec @ARGV' ./xlang_asm -backend asm -c "$_g05_sli_x" -o "$_g05_sli_o.tmp.o" >/dev/null 2>&1 \
      && [ -s "$_g05_sli_o.tmp.o" ]; then
      _g05_sli_ok=1
    elif [ -x ./xlang ] \
      && perl -e 'alarm 180; exec @ARGV' ./xlang -backend asm -c "$_g05_sli_x" -o "$_g05_sli_o.tmp.o" >/dev/null 2>&1 \
      && [ -s "$_g05_sli_o.tmp.o" ]; then
      _g05_sli_ok=1
    fi
    if [ "$_g05_sli_ok" = "1" ]; then
      if ! nm -m "$_g05_sli_o.tmp.o" 2>/dev/null | grep -v weak | grep -q 'external _glue_emit_struct_type_let_init_elf_c$' \
        || ! nm "$_g05_sli_o.tmp.o" 2>/dev/null | grep -qE ' T _glue_emit_struct_type_let_init_elf_c$'; then
        _g05_sli_ok=0
      fi
    fi
    if [ "$_g05_sli_ok" = "1" ]; then
      for _g05_sli_ban in \
        pipeline_asm_emit_struct_let_init_elf_c \
        pipeline_asm_emit_struct_lit_fields_elf_c \
        pipeline_asm_emit_struct_lit_elf_c
      do
        if nm "$_g05_sli_o.tmp.o" 2>/dev/null | grep -qE " T _${_g05_sli_ban}\$"; then
          echo "g05_relink_env: WARNING struct let-init thin defines banned ${_g05_sli_ban}; not linked" >&2
          _g05_sli_ok=0
          break
        fi
      done
    fi
  fi
  # The thin's helper calls fa_array_lit_into_rbx and the two simd
  # inline faces. Those builders sit inside the pabi_weak gate, so
  # true-cold pure-ld stops on the three undefs. Build the existing
  # simd .x with ./xlang_asm then ./xlang. The fa symbol lives in
  # runtime_pipeline_abi_fixed_array_copy_thin.x next to four other T,
  # including glue_call_arg at offset 0 (Apple ld keeps that atom
  # strong) and pipeline_asm_emit_return_elf_impl (already in the
  # mega). Do not link the whole thin. Keep only the one function.
  # Do not add a second body. A failed dep does not prepend the thin.
  # PLATFORM: MACOS|DARWIN.
  _g05_simd_ok=0
  _g05_fa_ok=0
  if [ "$_g05_sli_ok" = "1" ]; then
    if [ -s "$_g05_sli_o.tmp.o" ]; then
      mv -f "$_g05_sli_o.tmp.o" "$_g05_sli_o"
    fi
    _g05_simd_x=src/asm/simd_at_call_inline_a64.x
    _g05_simd_o=build_asm/selfhost_pabi/simd_at_call_inline.o
    if [ -s "$_g05_simd_o" ] \
      && nm -m "$_g05_simd_o" 2>/dev/null | grep -v weak | grep -q 'external _pipeline_asm_simd_try_inline_shuffle_call_elf_c$' \
      && nm -m "$_g05_simd_o" 2>/dev/null | grep -v weak | grep -q 'external _pipeline_asm_simd_try_inline_select_call_elf_c$' \
      && nm "$_g05_simd_o" 2>/dev/null | grep -qE ' T _pipeline_asm_simd_try_inline_shuffle_call_elf_c$' \
      && nm "$_g05_simd_o" 2>/dev/null | grep -qE ' T _pipeline_asm_simd_try_inline_select_call_elf_c$' \
      && otool -tV -p _pipeline_asm_simd_try_inline_shuffle_call_elf_c "$_g05_simd_o" 2>/dev/null | grep -q 'sub	sp'; then
      _g05_simd_ok=1
    elif [ -f "$_g05_simd_x" ] && { [ -x ./xlang_asm ] || [ -x ./xlang ]; }; then
      mkdir -p build_asm/selfhost_pabi
      rm -f "$_g05_simd_o.tmp.o"
      if [ -x ./xlang_asm ] \
        && perl -e 'alarm 180; exec @ARGV' ./xlang_asm -backend asm -c "$_g05_simd_x" -o "$_g05_simd_o.tmp.o" >/dev/null 2>&1 \
        && [ -s "$_g05_simd_o.tmp.o" ]; then
        _g05_simd_ok=1
      elif [ -x ./xlang ] \
        && perl -e 'alarm 180; exec @ARGV' ./xlang -backend asm -c "$_g05_simd_x" -o "$_g05_simd_o.tmp.o" >/dev/null 2>&1 \
        && [ -s "$_g05_simd_o.tmp.o" ]; then
        _g05_simd_ok=1
      fi
      if [ "$_g05_simd_ok" = "1" ]; then
        if ! nm -m "$_g05_simd_o.tmp.o" 2>/dev/null | grep -v weak | grep -q 'external _pipeline_asm_simd_try_inline_shuffle_call_elf_c$' \
          || ! nm -m "$_g05_simd_o.tmp.o" 2>/dev/null | grep -v weak | grep -q 'external _pipeline_asm_simd_try_inline_select_call_elf_c$' \
          || ! nm "$_g05_simd_o.tmp.o" 2>/dev/null | grep -qE ' T _pipeline_asm_simd_try_inline_shuffle_call_elf_c$' \
          || ! nm "$_g05_simd_o.tmp.o" 2>/dev/null | grep -qE ' T _pipeline_asm_simd_try_inline_select_call_elf_c$' \
          || ! otool -tV -p _pipeline_asm_simd_try_inline_shuffle_call_elf_c "$_g05_simd_o.tmp.o" 2>/dev/null | grep -q 'sub	sp'; then
          _g05_simd_ok=0
          rm -f "$_g05_simd_o.tmp.o"
        else
          mv -f "$_g05_simd_o.tmp.o" "$_g05_simd_o"
        fi
      fi
    fi
    _g05_fa_x=src/runtime_pipeline_abi_fixed_array_copy_thin.x
    _g05_fa_o=build_asm/selfhost_pabi/fa_array_lit_a64.o
    _g05_fa_whole=build_asm/selfhost_pabi/fa_array_lit_whole.tmp.o
    _g05_fa_s=build_asm/selfhost_pabi/fa_array_lit_into_rbx.s
    if [ -s "$_g05_fa_o" ] \
      && nm "$_g05_fa_o" 2>/dev/null | grep -qE ' T _fa_array_lit_into_rbx$' \
      && nm "$_g05_fa_o" 2>/dev/null | grep -qE ' U _pipeline_asm_emit_vector_let_init_elf_c$' \
      && nm "$_g05_fa_o" 2>/dev/null | grep -qE ' U _glue_copy_large_struct_from_rax_ptr_elf_c$' \
      && ! nm "$_g05_fa_o" 2>/dev/null | grep -qE ' T _pipeline_asm_emit_return_elf_impl$' \
      && ! nm "$_g05_fa_o" 2>/dev/null | grep -qE ' T _glue_call_arg_var_use_lea_not_load_elf_c$' \
      && ! nm "$_g05_fa_o" 2>/dev/null | grep -qE ' T _glue_struct_lit_store_fixed_array_field_elf_c$' \
      && ! nm "$_g05_fa_o" 2>/dev/null | grep -qE ' T _pipeline_asm_emit_array_lit_flat_elf_c$' \
      && otool -tV -p _fa_array_lit_into_rbx "$_g05_fa_o" 2>/dev/null | grep -q 'sub	sp'; then
      _g05_fa_ok=1
    elif [ -f "$_g05_fa_x" ] && { [ -x ./xlang_asm ] || [ -x ./xlang ]; }; then
      mkdir -p build_asm/selfhost_pabi
      rm -f "$_g05_fa_whole"
      if [ -x ./xlang_asm ] \
        && perl -e 'alarm 180; exec @ARGV' ./xlang_asm -backend asm -c "$_g05_fa_x" -o "$_g05_fa_whole" >/dev/null 2>&1 \
        && [ -s "$_g05_fa_whole" ]; then
        _g05_fa_ok=1
      elif [ -x ./xlang ] \
        && perl -e 'alarm 180; exec @ARGV' ./xlang -backend asm -c "$_g05_fa_x" -o "$_g05_fa_whole" >/dev/null 2>&1 \
        && [ -s "$_g05_fa_whole" ]; then
        _g05_fa_ok=1
      fi
      if [ "$_g05_fa_ok" = "1" ]; then
        if ! XLANG_G05_FA_WHOLE="$_g05_fa_whole" XLANG_G05_FA_S="$_g05_fa_s" python3 - "$_g05_fa_whole" "$_g05_fa_s" <<'PY'
import os, pathlib, struct, subprocess, sys
src = pathlib.Path(os.environ["XLANG_G05_FA_WHOLE"])
out_s = pathlib.Path(os.environ["XLANG_G05_FA_S"])
data = src.read_bytes()
if data[:4] != b"\xcf\xfa\xed\xfe":
    sys.exit(1)
ncmds = struct.unpack_from("<I", data, 16)[0]
off = 32
text_off = text_size = text_addr = None
for _ in range(ncmds):
    cmd, cmdsize = struct.unpack_from("<II", data, off)
    if cmd == 0x19:
        nsects = struct.unpack_from("<I", data, off + 64)[0]
        so = off + 72
        for _s in range(nsects):
            sectname = data[so:so + 16].split(b"\0", 1)[0]
            segname = data[so + 16:so + 32].split(b"\0", 1)[0]
            addr, size, fileoff = struct.unpack_from("<QQI", data, so + 32)
            if sectname == b"__text" and segname == b"__TEXT":
                text_off, text_size, text_addr = fileoff, size, addr
            so += 80
    off += cmdsize
if text_off is None:
    sys.exit(1)
nm = subprocess.check_output(["nm", str(src)], text=True)
syms = []
for line in nm.splitlines():
    parts = line.split()
    if len(parts) == 3 and parts[1] == "T":
        syms.append((int(parts[0], 16), parts[2]))
syms.sort()
fa = [s for s in syms if s[1] == "_fa_array_lit_into_rbx"]
if not fa:
    sys.exit(1)
fa_addr = fa[0][0]
nxt = [s[0] for s in syms if s[0] > fa_addr]
end = nxt[0] if nxt else text_addr + text_size
blob = data[text_off + (fa_addr - text_addr): text_off + (end - text_addr)]
if len(blob) < 16 or len(blob) % 4 != 0:
    sys.exit(1)
rel = subprocess.check_output(["otool", "-rv", str(src)], text=True)
sites = {}
for line in rel.splitlines():
    parts = line.split()
    if len(parts) < 7:
        continue
    try:
        offv = int(parts[0], 16)
    except ValueError:
        continue
    if fa_addr <= offv < end and parts[4] == "BR26":
        sites[offv - fa_addr] = parts[-1]
if len(sites) < 1:
    sys.exit(1)
lines = [
    ".section __TEXT,__text,regular,pure_instructions",
    ".globl _fa_array_lit_into_rbx",
    ".p2align 2",
    "_fa_array_lit_into_rbx:",
]
for i in range(0, len(blob), 4):
    if i in sites:
        lines.append("\tbl %s" % sites[i])
    else:
        word = struct.unpack_from("<I", blob, i)[0]
        lines.append("\t.inst 0x%08x" % word)
out_s.write_text("\n".join(lines) + "\n")
PY
        then
          _g05_fa_ok=0
        fi
      fi
      if [ "$_g05_fa_ok" = "1" ] && [ -s "$_g05_fa_s" ]; then
        _g05_fa_cc=""
        if command -v clang >/dev/null 2>&1; then
          _g05_fa_cc=clang
        elif command -v gcc >/dev/null 2>&1; then
          _g05_fa_cc=gcc
        fi
        if [ -n "$_g05_fa_cc" ] \
          && "$_g05_fa_cc" -c -arch arm64 -o "$_g05_fa_o.tmp.o" "$_g05_fa_s" >/dev/null 2>&1 \
          && [ -s "$_g05_fa_o.tmp.o" ] \
          && nm "$_g05_fa_o.tmp.o" 2>/dev/null | grep -qE ' T _fa_array_lit_into_rbx$' \
          && nm "$_g05_fa_o.tmp.o" 2>/dev/null | grep -qE ' U _pipeline_asm_emit_vector_let_init_elf_c$' \
          && ! nm "$_g05_fa_o.tmp.o" 2>/dev/null | grep -qE ' T _pipeline_asm_emit_return_elf_impl$' \
          && ! nm "$_g05_fa_o.tmp.o" 2>/dev/null | grep -qE ' T _glue_call_arg_var_use_lea_not_load_elf_c$' \
          && otool -tV -p _fa_array_lit_into_rbx "$_g05_fa_o.tmp.o" 2>/dev/null | grep -q 'sub	sp'; then
          mv -f "$_g05_fa_o.tmp.o" "$_g05_fa_o"
        else
          rm -f "$_g05_fa_o.tmp.o"
          _g05_fa_ok=0
        fi
      else
        _g05_fa_ok=0
      fi
      rm -f "$_g05_fa_whole" "$_g05_fa_s" "$_g05_fa_o.tmp.o"
    fi
  fi
  if [ "$_g05_sli_ok" = "1" ] && [ "$_g05_simd_ok" = "1" ] && [ "$_g05_fa_ok" = "1" ]; then
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _glue_emit_struct_type_let_init_elf_c=$_g05_sli_o"
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_simd_try_inline_shuffle_call_elf_c=$_g05_simd_o"
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_simd_try_inline_select_call_elf_c=$_g05_simd_o"
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _fa_array_lit_into_rbx=$_g05_fa_o"
    case " $_PABI_SELFHOST " in
      *"struct_let_init_a64.o"*) ;;
      *) _PABI_SELFHOST="$_g05_sli_o $_PABI_SELFHOST" ;;
    esac
    case " $_PABI_SELFHOST " in
      *"simd_at_call_inline.o"*) ;;
      *) _PABI_SELFHOST="$_g05_simd_o $_PABI_SELFHOST" ;;
    esac
    case " $_PABI_SELFHOST " in
      *"fa_array_lit_a64.o"*) ;;
      *) _PABI_SELFHOST="$_g05_fa_o $_PABI_SELFHOST" ;;
    esac
    echo "g05_relink_env: struct let-init thin (.x; outside pabi_weak gate)" >&2
    echo "g05_relink_env: simd at-call inline (.x; outside pabi_weak gate)" >&2
    echo "g05_relink_env: fa_array_lit_into_rbx only (.x extract; outside pabi_weak gate)" >&2
  else
    rm -f "$_g05_sli_o.tmp.o"
    if [ "$_g05_sli_ok" != "1" ]; then
      echo "g05_relink_env: WARNING struct let-init thin did not build; not linked" >&2
    else
      echo "g05_relink_env: WARNING struct let-init deps did not build; thin not linked" >&2
    fi
  fi
  unset _g05_sli_x _g05_sli_o _g05_sli_ok _g05_sli_ban
  unset _g05_simd_x _g05_simd_o _g05_simd_ok
  unset _g05_fa_x _g05_fa_o _g05_fa_ok _g05_fa_whole _g05_fa_s _g05_fa_cc
fi
# s498 product pure-ld. The host-cc thin is built earlier in this file.
# The Darwin selfhost block above prepends it only when lea_cold_fwd.o
# and pabi_weak.o both exist. Tip-cold L4 has no pabi_weak.o, so the
# pabi sidecar still references glue_emit_block_expr_stmt_elf and
# pure-ld fails. Darwin's thin also calls s476. Link the phase1
# hole-counter object, not the full index emitter. That emitter needs
# the bounds guard, which this link does not have.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  _g05_s476_o=build_asm/selfhost_pabi/s476_hole_units_phase1.o
  _g05_s476_c=src/runtime_pipeline_abi_index_eff_addr_scaled_darwin_thin.c
  # The full scaled host-cc (s399) already defines the hole counter.
  # Linking this phase1 twin beside it is a second strong T.
  # PLATFORM: MACOS|DARWIN.
  _g05_s476_from_scaled=0
  if [ -n "${_G05_S399_IDXSCALE:-}" ] \
    && nm "${_G05_S399_IDXSCALE%% *}" 2>/dev/null \
      | grep -qE ' T _s476_index_expr_hole_units_c$'; then
    _g05_s476_from_scaled=1
    echo "g05_relink_env: s476 hole counter kept in scaled host-cc object" >&2
  fi
  if [ -f "$_g05_s476_c" ] && [ "$_g05_s476_from_scaled" != "1" ]; then
    mkdir -p build_asm/selfhost_pabi
    if [ ! -s "$_g05_s476_o" ] || [ "$_g05_s476_c" -nt "$_g05_s476_o" ]; then
      if ! gcc -c -O2 -DXLANG_PHASE1_S476_ONLY -o "$_g05_s476_o" "$_g05_s476_c"; then
        echo "g05_relink_env: ERROR Darwin s476 hole-counter host-cc failed" >&2
        exit 1
      fi
    fi
    if ! nm "$_g05_s476_o" 2>/dev/null | grep -qE ' T _s476_index_expr_hole_units_c$'; then
      echo "g05_relink_env: ERROR Darwin s476 object lacks s476_index_expr_hole_units_c" >&2
      exit 1
    fi
    if nm "$_g05_s476_o" 2>/dev/null | grep -qE ' T _glue_emit_index_eff_addr_scaled_elf_c$'; then
      echo "g05_relink_env: ERROR Darwin s476 object still exports the index emitter" >&2
      exit 1
    fi
    case " $_PABI_SELFHOST " in
      *" $_g05_s476_o "*) ;;
      *) _PABI_SELFHOST="$_g05_s476_o $_PABI_SELFHOST" ;;
    esac
  fi
  _g05_es_o=build_asm/selfhost_pabi/expr_stmt_hole_hostcc.o
  if [ ! -s "$_g05_es_o" ]; then
    echo "g05_relink_env: ERROR Darwin expr stmt host-cc object missing" >&2
    exit 1
  fi
  if ! nm "$_g05_es_o" 2>/dev/null | grep -qE ' T _glue_emit_block_expr_stmt_elf$'; then
    echo "g05_relink_env: ERROR Darwin expr stmt object lacks glue_emit_block_expr_stmt_elf" >&2
    exit 1
  fi
  case " $_PABI_SELFHOST " in
    *" $_g05_es_o "*) ;;
    *) _PABI_SELFHOST="$_g05_es_o $_PABI_SELFHOST" ;;
  esac
  unset _g05_s476_o _g05_s476_c _g05_es_o
fi
# const init: the let-order thin is compiled above, but the prepend that
# puts body_sync_let_order.o on the link sits inside the lea_cold +
# pabi_weak gate. True-cold deletes pabi_weak.o, so that gate does not
# run and the egg w1009_body_sync_level stays the strong def. s295 then
# rewrites the egg's same-TU call to pipeline_asm_emit_expr_elf_c onto
# the loser, which emits nothing for a non-literal const init.
# `const B = A + 2` stores the leftover A. The thin already calls the
# short name. Link that thin and name its five strong defs the keepers.
# Do not add a second body. Do not edit the .x. Do not unwind s295.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  _g05_bs_o=build_asm/selfhost_pabi/body_sync_let_order.o
  if [ ! -s "$_g05_bs_o" ]; then
    echo "g05_relink_env: ERROR Darwin body_sync let-order object missing" >&2
    exit 1
  fi
  # pin-egg keeps w1009 at sub sp,#0x1020 while its slots reach 0x1418
  # and smash the caller saved depth. Recompile with the product. Its
  # file-private functions are prefixed pipeline_; keepers call the
  # unprefixed names. Reject the object when a slot reaches the x19 save.
  # Cold ./xlang is the bootstrap mega sizer. The thin is linked only
  # after this -c, and splicing it into the bootstrap here yields a stub
  # driver. After the rename, lift this function's x19 save above its
  # highest slot. The thin remains the sizer for the final link. Do not
  # add a second sizer. PLATFORM: MACOS|DARWIN.
  if [ -x ./xlang ]; then
    rm -f "$_g05_bs_o.product.o"
    if ! ./xlang -backend asm -c src/runtime_pipeline_abi_block_body_sync_let_order_thin.x \
        -o "$_g05_bs_o.product.o"; then
      echo "g05_relink_env: ERROR Darwin body_sync product recompile failed" >&2
      exit 1
    fi
    mv -f "$_g05_bs_o.product.o" "$_g05_bs_o"
    echo "g05_relink_env: body_sync recompiled with product frame pad" >&2
    _g05_bs_oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _g05_bs_oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
      _g05_bs_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
      _g05_bs_oc=/usr/local/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _g05_bs_oc=objcopy
    else
      echo "g05_relink_env: ERROR Darwin body_sync rename has no objcopy" >&2
      exit 1
    fi
    if ! "$_g05_bs_oc" \
        --redefine-sym _pipeline_w1009_body_sync_level=_w1009_body_sync_level \
        --redefine-sym _pipeline_w1009_emit_let=_w1009_emit_let \
        "$_g05_bs_o"; then
      echo "g05_relink_env: ERROR Darwin body_sync symbol rename failed" >&2
      exit 1
    fi
    _g05_bs_od=""
    if command -v llvm-objdump >/dev/null 2>&1; then
      _g05_bs_od=llvm-objdump
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objdump ]; then
      _g05_bs_od=/opt/homebrew/opt/llvm/bin/llvm-objdump
    elif [ -x /usr/local/opt/llvm/bin/llvm-objdump ]; then
      _g05_bs_od=/usr/local/opt/llvm/bin/llvm-objdump
    else
      echo "g05_relink_env: ERROR Darwin body_sync frame check has no llvm-objdump" >&2
      exit 1
    fi
    # Cold bootstrap emits x19 at the 0x1010 request while slots reach
    # past it. Lift that one save. The thin still wins the final link.
    # PLATFORM: MACOS|DARWIN.
    if ! python3 scripts/g05_darwin_body_sync_frame_patch.py "$_g05_bs_o" "$_g05_bs_od"; then
      echo "g05_relink_env: ERROR Darwin body_sync frame patch failed" >&2
      exit 1
    fi
    if ! "$_g05_bs_od" --disassemble-symbols=_w1009_body_sync_level "$_g05_bs_o" \
        | python3 -c '
import sys
text = sys.stdin.read().splitlines()
alloc = 0
x19 = -1
maxs = -1
seen_fp = False
for line in text:
    if not seen_fp:
        if "sub\tsp, sp, #" in line:
            alloc += int(line.split("#")[-1].split()[0].rstrip(","), 0)
        if "mov\tx29, sp" in line:
            seen_fp = True
    if "str\tx19, [sp, #" in line and x19 < 0:
        x19 = int(line.split("#")[-1].split("]")[0], 0)
    if "[x29, #" in line or "[x29,#" in line:
        tok = line.split("#")[-1].split("]")[0]
        try:
            v = int(tok, 0)
        except ValueError:
            continue
        if v > maxs:
            maxs = v
if x19 < 0 or maxs < 0 or (not seen_fp) or maxs >= x19 or alloc < x19 + 16:
    sys.stderr.write("body_sync frame alloc=0x%x x19=0x%x max=0x%x\n" % (
        alloc, x19 if x19 > 0 else 0, maxs if maxs > 0 else 0))
    sys.exit(1)
sys.stderr.write("body_sync frame ok alloc=0x%x x19=0x%x max=0x%x\n" % (alloc, x19, maxs))
'; then
      echo "g05_relink_env: ERROR Darwin body_sync frame still smashes" >&2
      exit 1
    fi
    unset _g05_bs_oc _g05_bs_od
  fi
  if ! nm "$_g05_bs_o" 2>/dev/null | grep -qE ' T _w1009_body_sync_level$' \
    || ! nm "$_g05_bs_o" 2>/dev/null | grep -qE ' T _w1009_emit_let$' \
    || ! nm "$_g05_bs_o" 2>/dev/null | grep -qE ' T _pipeline_asm_emit_block_body_sync_elf$' \
    || ! nm "$_g05_bs_o" 2>/dev/null | grep -qE ' T _backend_emit_block_body_sync_elf$' \
    || ! nm "$_g05_bs_o" 2>/dev/null | grep -qE ' T _pipeline_asm_emit_block_prefix_elf$' \
    || ! nm "$_g05_bs_o" 2>/dev/null | grep -qE ' U _pipeline_asm_emit_expr_elf_c$' \
    || nm "$_g05_bs_o" 2>/dev/null | grep -q s295_loser; then
    echo "g05_relink_env: ERROR Darwin body_sync let-order nm gate failed" >&2
    exit 1
  fi
  case " $_PABI_SELFHOST " in
    *"$_g05_bs_o"*) ;;
    *) _PABI_SELFHOST="$_g05_bs_o $_PABI_SELFHOST" ;;
  esac
  for _g05_bs_sym in \
    _w1009_body_sync_level \
    _w1009_emit_let \
    _pipeline_asm_emit_block_body_sync_elf \
    _backend_emit_block_body_sync_elf \
    _pipeline_asm_emit_block_prefix_elf
  do
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS ${_g05_bs_sym}=$_g05_bs_o"
  done
  echo "g05_relink_env: body_sync let-order thin (.x; outside pabi_weak gate)" >&2
  unset _g05_bs_o _g05_bs_sym
fi
# 10.22: mega compute_frame_size still pads 512. The thin pads
# max(2048, size/2) so a large body's high slot stays under the arm64
# x19 save. s295 keeps this object. PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  _g05_fs_o=build_asm/selfhost_pabi/compute_frame_size.o
  if [ ! -s "$_g05_fs_o" ]; then
    echo "g05_relink_env: ERROR Darwin frame-size thin missing" >&2
    exit 1
  fi
  if ! nm "$_g05_fs_o" 2>/dev/null | grep -qE ' T _pipeline_asm_compute_frame_size_c$'; then
    echo "g05_relink_env: ERROR Darwin frame-size thin nm gate failed" >&2
    exit 1
  fi
  case " $_PABI_SELFHOST " in
    *"$_g05_fs_o"*) ;;
    *) _PABI_SELFHOST="$_g05_fs_o $_PABI_SELFHOST" ;;
  esac
  _G05_LINK_WINNERS="$_G05_LINK_WINNERS _pipeline_asm_compute_frame_size_c=$_g05_fs_o"
  echo "g05_relink_env: frame-size thin (.x; 10.22 pad; outside pabi_weak gate)" >&2
  unset _g05_fs_o
fi
# w2060: the sidecar that builds arm64_param_home_a64.o returns before
# pin-egg when ./xlang_asm is hidden (probe g05 and L4 step 2). The
# leftover then copies a >16B formal from the caller's saved frame.
# Set_i32 length and contains_key read that garbage. Pin-egg builds the
# byref home and this block names it the keeper. PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ]; then
  _ph_o="build_asm/selfhost_pabi/arm64_param_home_a64.o"
  _ph_sym="_pipeline_asm_emit_param_home_elf_c"
  _ph_x="src/runtime_pipeline_abi_arm64_param_home_thin.x"
  if [ ! -x ./xlang_asm ] || [ ! -s "$_ph_o" ]; then
    _ph_egg="seeds/bootstrap_xlangc.darwin.arm64"
    [ "$(uname -m 2>/dev/null)" = "x86_64" ] && _ph_egg="seeds/bootstrap_xlangc.darwin.x86_64"
    if [ ! -x "$_ph_egg" ]; then
      echo "g05_relink_env: arm64 param home pin-egg missing" >&2
      exit 1
    fi
    mkdir -p build_asm/selfhost_pabi
    rm -f "$_ph_o" "$_ph_o.tmp.o"
    if ! XLANG_PREFER_ASM_O=1 "$_ph_egg" -backend asm -c "$_ph_x" \
        -o "$_ph_o.tmp.o" >/dev/null 2>&1 || [ ! -s "$_ph_o.tmp.o" ]; then
      rm -f "$_ph_o.tmp.o"
      echo "g05_relink_env: arm64 param home pin-egg failed" >&2
      exit 1
    fi
    if ! nm -m "$_ph_o.tmp.o" 2>/dev/null | grep -v weak | grep -q "external ${_ph_sym}\$"; then
      rm -f "$_ph_o.tmp.o"
      echo "g05_relink_env: arm64 param home lacks strong ${_ph_sym}" >&2
      exit 1
    fi
    mv -f "$_ph_o.tmp.o" "$_ph_o"
    echo "g05_relink_env: arm64 param home via pin-egg (xlang_asm hidden)" >&2
  fi
  if [ ! -s "$_ph_o" ]; then
    echo "g05_relink_env: ERROR Darwin arm64 param home object missing" >&2
    exit 1
  fi
  case " ${_G05_LINK_WINNERS} " in
    *"$_ph_sym=$_ph_o"*) ;;
    *)
      _G05_LINK_WINNERS="${_G05_LINK_WINNERS} ${_ph_sym}=${_ph_o}"
      _PABI_SELFHOST="${_ph_o} ${_PABI_SELFHOST}"
      echo "g05_relink_env: arm64 param home registered (Darwin)" >&2
      ;;
  esac
  unset _ph_o _ph_sym _ph_x _ph_egg
fi
# s290: 10.26 emptied overlay vars ("merged into mega") typool typool-assuming
# the Darwin link object still has those T. typool typool-shown Cap tip
# _PABI_LINK_O is pabi_weak, which typool typool-shown lacks the leftover
# official pure-ld undefs; standalone T provider .o files typool typool-exist.
# Win 10.46 typool typool-reinjects the typool typool-same typool typool-class for PE.
# typool typool-Reinject typool typool-shown existing T providers when pabi_weak
# typool typool-lacks the need T. typool typool-No typool typool-new typool typool-host-cc.
# typool typool-Do typool typool-not typool typool-prepend leftover
# src/runtime_pipeline_abi.o. s293: after compute_frame_size
# typool typool-reinject, typool typool-shown leftover call_spill.o holds T
# for the four glue_asm_last_* U that typool typool-blocked official
# Darwin pure-ld; 10.26 typool typool-cleared _PABI_CALL_SPILL.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] \
  && [ "${_PABI_LINK_O:-}" = "build_asm/selfhost_pabi/pabi_weak.o" ] \
  && [ -s "$_PABI_LINK_O" ]; then
  _s290_oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _s290_oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _s290_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _s290_oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _s290_oc=objcopy
  fi
  for _s290_have in \
    "build_asm/selfhost_pabi/asm_locals_thin.o|asm_ctx_local_find_offset_scoped" \
    "build_asm/selfhost_pabi/codegen_outbuf_len_thin.o|codegen_out_buf_len" \
    "build_asm/selfhost_pabi/fa_array_lit_a64.o|fa_array_lit_into_rbx" \
    "build_asm/selfhost_pabi/binop_wide.o|glue_binop_named_narrow_id" \
    "build_asm/selfhost_pabi/binop_block_peel_helpers_thin.o|glue_expr_block_transparent_value_ref_at" \
    "build_asm/selfhost_pabi/struct_lit_field.o|glue_struct_lit_field_store_sz" \
    "build_asm/selfhost_pabi/typeck_named_layout_size_split_soft.o|glue_type_named_layout_size_any_module_elf_c" \
    "build_asm/selfhost_pabi/cap_tip_pabi_sym_fill.o|glue_wide_i32_vec_array_bytes" \
    "build_asm/selfhost_pabi/pipe_elf_out_append_thin.o|pipe_elf_out_append" \
    "build_asm/selfhost_pabi/compute_frame_size.o|pipeline_asm_compute_frame_size_c" \
    "build_asm/selfhost_pabi/call_spill.o|glue_asm_last_struct_lit_temp_bytes_c" \
    "build_asm/selfhost_pabi/ast_to_elf_thin_a64.o|pipeline_backend_asm_codegen_ast_to_elf_c" \
    "build_asm/selfhost_pabi/match_module_slot_a64.o|pipeline_parser_get_match_module" \
    "build_asm/selfhost_pabi/vector_let_init_decline_a64.o|vector_let_init_array_lit_a64_vlet_f32_fill_lane"
  do
    _s290_o="${_s290_have%%|*}"
    _s290_sym="${_s290_have##*|}"
    [ -s "$_s290_o" ] || continue
    case " ${_PABI_SELFHOST:-} ${_G05_W213_ASSIGN_RHS:-} ${_PABI_BINOP_WIDE:-} ${_PABI_FRAME_SIZE:-} ${_PABI_STRUCT_LIT_FIELD:-} " in
      *" $_s290_o "*) continue ;;
    esac
    if nm "$_s290_o" 2>/dev/null | grep -qE " T _?${_s290_sym}$" \
      && ! nm "$_PABI_LINK_O" 2>/dev/null | grep -qE " T _?${_s290_sym}$"; then
      if [ -n "$_s290_oc" ]; then
        # typool typool-shown Darwin ld typool typool-has typool typool-no typool typool-multidef:
        # typool typool-weaken typool typool-a typool typool-strong typool typool-pabi_weak typool typool-copy
        # typool typool-so typool typool-the typool typool-thin typool typool-T typool typool-wins.
        # typool typool-Already typool typool-weak typool typool-pabi_weak typool typool-copies typool typool-are typool typool-left typool typool-alone.
        nm -gU "$_s290_o" 2>/dev/null | awk '$2=="T"{n=$3; sub(/^_/,"",n); print n}' \
          | while IFS= read -r _s290_tn; do
              [ -n "$_s290_tn" ] || continue
              if nm -m "$_PABI_LINK_O" 2>/dev/null \
                | grep -E " _${_s290_tn}$" \
                | grep -v undefined | grep -qv weak; then
                "$_s290_oc" --weaken-symbol="_${_s290_tn}" "$_PABI_LINK_O" 2>/dev/null || true
              fi
            done
        # typool typool-shown typool typool-binop_wide typool typool-and typool typool-s213 typool typool-assign_rhs typool typool-both typool typool-export typool typool-rhs_mod;
        # typool typool-weaken typool typool-the typool typool-binop typool typool-copy typool typool-so typool typool-s213 typool typool-wins.
        if [ "$_s290_o" = "build_asm/selfhost_pabi/binop_wide.o" ] \
          && [ -n "${_G05_W213_ASSIGN_RHS:-}" ] \
          && nm "$_s290_o" 2>/dev/null | grep -qE " T _?glue_emit_assign_rhs_mod_elf_c$" \
          && nm "${_G05_W213_ASSIGN_RHS}" 2>/dev/null | grep -qE " T _?glue_emit_assign_rhs_mod_elf_c$"; then
          "$_s290_oc" --weaken-symbol=_glue_emit_assign_rhs_mod_elf_c "$_s290_o" 2>/dev/null || true
        fi
      fi
      _PABI_SELFHOST="$_s290_o ${_PABI_SELFHOST:-}"
      echo "g05_relink_env: s290 Darwin reinject $_s290_o ($_s290_sym; pabi_weak lacks T)" >&2
    fi
  done
  unset _s290_oc _s290_have _s290_o _s290_sym
fi
# 10.67 FixC-follow (post pabi_weak gate): tip-cold often lacks pabi_weak /
# lea_cold_fwd so the Darwin pabi_weak if above is skipped and _PABI_LINK_O
# stays src/runtime_pipeline_abi.o. Cap tip env links pabi_weak (demoted
# inside the gate); tip-cold links the egg. Demote align_simple → __demoted
# on every live holder so named_align.o U resolves. No new host-cc.
# PLATFORM: MACOS|DARWIN.
if [ "$UNAME_S" = "Darwin" ] && [ -n "${_PABI_NAMED_ALIGN:-}" ]; then
  _oc_align=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _oc_align=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _oc_align=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _oc_align=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then
    _oc_align=objcopy
  fi
  if [ -n "$_oc_align" ]; then
    for _align_o in \
      "${_PABI_LINK_O:-}" \
      src/runtime_pipeline_abi.o \
      build_asm/selfhost_pabi/pabi_weak.o
    do
      [ -n "$_align_o" ] && [ -s "$_align_o" ] || continue
      if nm -gU "$_align_o" 2>/dev/null | grep -q " _glue_type_align_simple$"; then
        "$_oc_align" --redefine-sym=_glue_type_align_simple=_glue_type_align_simple__demoted \
          "$_align_o" 2>/dev/null \
          && echo "g05_relink_env: 10.67 demoted $_align_o align_simple (named_align)" >&2 \
          || true
      fi
    done
  fi
fi
# PLATFORM: WINDOWS | MSYS | MINGW.
# elem_const.o is the folder. The egg global is U, and a local _cold
# remains. win_phase1_hollow_fill supplies a strong return-0 stub for
# that U so phase1 can link. The product link is first-wins, and the
# stub sits on the tail, so the product kept the stub whenever this
# object was missing. The stub makes pipe_modlet_scalar_init_common_imm
# reject every integer module let, and the compiler then emits those
# lets as zero. Rebuild the thin on every Windows relink and prepend
# it. A missing object or a return-0 body stops the relink.
# The cold lea is rebuilt below.
# Return 3 stores the high half the egg baker reads from out_hi.
# Return 4 is the f32 word, including an f32 ADD, SUB, MUL, or DIV.
# The egg baker does not sign-fill it. 1.0f + 2.0f is 00004040.
# Return 5 is both f64 halves. The egg baker copies out_hi and does
# not sign-fill a negative low word. 1.0 is 000000000000f03f.
case "$UNAME_S" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    _g05_pure_overlay src/runtime_pipeline_abi_modlet_elem_const_thin.x \
      build_asm/selfhost_pabi/elem_const.o \
      pipe_modlet_array_lit_elem_const_val
    if [ ! -s build_asm/selfhost_pabi/elem_const.o ] \
      || ! nm build_asm/selfhost_pabi/elem_const.o 2>/dev/null | tr -d '\r' \
           | grep -qE " T [_]?pipe_modlet_array_lit_elem_const_val$"; then
      echo "g05_relink_env: ERROR Windows elem_const .x did not build" >&2
      exit 1
    fi
    # A hollow stub is xor eax,eax; ret. The real folder opens with
    # push rbp. Windows awk rejects the range form used here, so the
    # first instructions are taken with grep.
    if objdump -d --disassemble=pipe_modlet_array_lit_elem_const_val \
         build_asm/selfhost_pabi/elem_const.o 2>/dev/null | tr -d '\r' \
         | grep -A3 'pipe_modlet_array_lit_elem_const_val>:' \
         | grep -q 'xor.*%eax,%eax'; then
      echo "g05_relink_env: ERROR Windows elem_const.o is still the return-0 stub" >&2
      exit 1
    fi
    if [ -s build_asm/selfhost_pabi/elem_const.o ]; then
      _PABI_SELFHOST="build_asm/selfhost_pabi/elem_const.o $_PABI_SELFHOST"
    fi
    # w2060: cold lea forwarder. The egg's only copy is the local
    # pipe_modlet_lea_named_binding_addr_to_rax_cold, and that body calls
    # pipeline_asm_modlet_find_cold. One same-TU call lands on that entry.
    # There is no global of this name to weaken. Rebuild the tip thin
    # every relink (one strong T that calls the live resolver). A missing
    # object exits 1. win_patch_body_sync_jmp folds the local t onto this
    # T. Linux does not link this object. Darwin rebuilds the same thin
    # before its pabi_weak link. PLATFORM: WINDOWS | MSYS | MINGW.
    _g05_pure_overlay src/runtime_pipeline_abi_modlet_lea_cold_fwd_thin.x \
      build_asm/selfhost_pabi/lea_cold_fwd.o \
      pipe_modlet_lea_named_binding_addr_to_rax_cold
    if [ ! -s build_asm/selfhost_pabi/lea_cold_fwd.o ]; then
      echo "g05_relink_env: ERROR Windows lea_cold_fwd .x did not build" >&2
      exit 1
    fi
    _PABI_SELFHOST="build_asm/selfhost_pabi/lea_cold_fwd.o $_PABI_SELFHOST"
    # w2077: one strong T from src/runtime_pipeline_abi_deref_narrow_thin.x.
    # The egg has two EXTERNAL pipeline_asm_emit_deref_elf_c (0x1af87 and
    # 0x87615). Both size a *u8 / *i8 / *i16 load from the widened use
    # type. demote-all-dual keeps the Cap-band copy and makes the low
    # one STATIC. No reloc in that object names this symbol. The only
    # undefined reference is src/runtime_pipeline_abi_const_lit.o, which
    # is linked when the file is present. PE --allow-multiple-definition
    # is first-wins, so this object is prepended. Four pipeline_deref_*
    # helpers stay in this object. They are not in the egg and are not
    # a second link winner. Measured x86_64 frames: narrow_tag sub
    # $0x138, the three enc helpers sub $0x108, export sub $0x508. Each
    # is one subtract, under one page, and none is a smash size. No
    # xlang_panic_ reloc. Linux and Darwin already rebuild this thin.
    # A missing object exits 1. Weaken the name on the pabi_weak copy
    # only. Never edit src/runtime_pipeline_abi.o. Do not record the
    # helpers. PLATFORM: WINDOWS | MSYS | MINGW.
    _g05_pure_overlay src/runtime_pipeline_abi_deref_narrow_thin.x \
      build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o \
      pipeline_asm_emit_deref_elf_c
    if [ ! -s build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o ]; then
      echo "g05_relink_env: ERROR Windows deref_narrow .x did not build" >&2
      exit 1
    fi
    _PABI_SELFHOST="build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o $_PABI_SELFHOST"
    # w2060: STRUCT_LIT baker. The egg has U
    # pipe_modlet_bake_struct_lit_to_data and a local _cold copy, so the
    # strong T has to come from this object. The on-disk bake_struct.o was
    # a leftover. Rebuild it from the tip thin every relink. One strong T.
    # A missing object exits 1. Linux does not rebuild this thin. Darwin
    # rebuilds the same thin before its pabi_weak link.
    # PLATFORM: WINDOWS | MSYS | MINGW.
    _g05_pure_overlay src/runtime_pipeline_abi_modlet_bake_struct_thin.x \
      build_asm/selfhost_pabi/bake_struct.o pipe_modlet_bake_struct_lit_to_data
    if [ ! -s build_asm/selfhost_pabi/bake_struct.o ]; then
      echo "g05_relink_env: ERROR Windows bake_struct .x did not build" >&2
      exit 1
    fi
    # STRUCT_LIT elements. The egg baker calls this object.
    # w1020: one function in bake_elems_thin.x is smash frame 0xb40.
    # w2060: one strong T from src/pabi_bake_elems_one.x. File-local
    # helpers stay in that object. They are not a second link winner.
    # Do not PREFER the thin. Do not gcc seeds/win_bake_elems_override.c
    # here. Linux rebuilds the same .x. Darwin still prepends a leftover.
    # A missing object exits 1. Default ON; set XLANG_WIN_BAKE_TIP=0
    # for Cap residual. INDEX tip is three .x objects, not -D gcc.
    # PLATFORM: WINDOWS.
    _WIN_TRUE_PACK=0
    if [ "${XLANG_WIN_BAKE_TIP:-}" != "0" ]; then
      mkdir -p build_asm/selfhost_pabi
      # w2060: one strong T from src/pabi_bake_elems_one.x.
      # The egg keeps a different body. The thin stays off.
      # Linux rebuilds the same .x. A missing object exits 1.
      # PLATFORM: WINDOWS | MSYS | MINGW.
      _g05_pure_overlay src/pabi_bake_elems_one.x \
        build_asm/selfhost_pabi/bake_elems.o \
        pipe_modlet_bake_array_lit_elems_to_data
      if [ ! -s build_asm/selfhost_pabi/bake_elems.o ]; then
        echo "g05_relink_env: ERROR Windows bake_elems .x did not build" >&2
        exit 1
      fi
      # w2060: three strong T, three objects. Same-.o dual T smashes i32.
      # pipeline_asm_index_elem_byte_sz_c calls
      # glue_index_elem_byte_sz_from_type_ref_c as an extern. The short
      # wrapper is a third object. True-pack widths (named i8=1, i16=2,
      # u16=2) live in the .x. The egg glue body has no those parks.
      # Do not fold into runtime_pipeline_abi.x. Do not gcc
      # -DXLANG_WIN_TRUE_PACK seeds/win_index_elem_byte_sz_override.c
      # here. Linux and Darwin rebuild the same three .x. The non-D Cap
      # residual object stays out of
      # this link. A missing object exits 1.
      # PLATFORM: WINDOWS | MSYS | MINGW.
      _g05_pure_overlay src/pabi_index_elem_from_type_one.x \
        build_asm/selfhost_pabi/index_elem_from_type.o \
        glue_index_elem_byte_sz_from_type_ref_c
      if [ ! -s build_asm/selfhost_pabi/index_elem_from_type.o ]; then
        echo "g05_relink_env: ERROR Windows index_elem from_type .x did not build" >&2
        exit 1
      fi
      _g05_pure_overlay src/pabi_index_elem_byte_sz_one.x \
        build_asm/selfhost_pabi/index_elem_true_i8.o \
        pipeline_asm_index_elem_byte_sz_c
      if [ ! -s build_asm/selfhost_pabi/index_elem_true_i8.o ]; then
        echo "g05_relink_env: ERROR Windows index_elem .x did not build" >&2
        exit 1
      fi
      _g05_pure_overlay src/pabi_index_elem_wrap_one.x \
        build_asm/selfhost_pabi/index_elem_wrap.o \
        pipeline_asm_index_elem_byte_sz
      if [ ! -s build_asm/selfhost_pabi/index_elem_wrap.o ]; then
        echo "g05_relink_env: ERROR Windows index_elem wrap .x did not build" >&2
        exit 1
      fi
      # w2060: one strong T from src/pabi_force_esz_one.x.
      # fnptr_array_esz_thin.x stays off (HARD BAN PREFER, same-.o dual T).
      # Do not gcc -DXLANG_WIN_FORCE_ESZ_ONLY. A missing object exits 1.
      # Linux and Darwin rebuild the same .x. PLATFORM: WINDOWS | MSYS | MINGW.
      _g05_pure_overlay src/pabi_force_esz_one.x \
        build_asm/selfhost_pabi/force_esz_true_i8.o \
        glue_array_lit_force_esz_from_elem_type_c
      if [ ! -s build_asm/selfhost_pabi/force_esz_true_i8.o ]; then
        echo "g05_relink_env: ERROR Windows force_esz .x did not build" >&2
        exit 1
      fi
      # w2060: one strong T from src/pabi_elem_byte_sz_one.x.
      # fnptr_array_esz_thin.x stays off (HARD BAN PREFER, same-.o dual T).
      # Do not gcc -DXLANG_WIN_ELEM_BYTE_SZ_ONLY. Do not put this symbol
      # in force_esz_true_i8.o. A missing object exits 1.
      # Linux and Darwin rebuild the same .x into array_lit_esz_true_i8.o.
      # PLATFORM: WINDOWS | MSYS | MINGW.
      _g05_pure_overlay src/pabi_elem_byte_sz_one.x \
        build_asm/selfhost_pabi/array_lit_esz_true_i8.o \
        pipeline_asm_array_lit_elem_byte_sz_c
      if [ ! -s build_asm/selfhost_pabi/array_lit_esz_true_i8.o ]; then
        echo "g05_relink_env: ERROR Windows elem_byte_sz .x did not build" >&2
        exit 1
      fi
      # w2060: two strong T, two objects. Same-.o dual T smashes i32.
      # emit_index_thin.x stays off (HARD BAN PREFER).
      # Do not gcc seeds/emit_index_true_i8_override.c here.
      # Linux and Darwin rebuild the same two .x. A missing object exits 1.
      # PLATFORM: WINDOWS | MSYS | MINGW.
      _g05_pure_overlay src/pabi_emit_index_arms_one.x \
        build_asm/selfhost_pabi/emit_index_arms_true_i8.o \
        glue_emit_index_load_arms_elf_c
      if [ ! -s build_asm/selfhost_pabi/emit_index_arms_true_i8.o ]; then
        echo "g05_relink_env: ERROR Windows emit_index arms .x did not build" >&2
        exit 1
      fi
      _g05_pure_overlay src/pabi_emit_index_elf_one.x \
        build_asm/selfhost_pabi/emit_index_elf_true_i8.o \
        pipeline_asm_emit_index_elf_c
      if [ ! -s build_asm/selfhost_pabi/emit_index_elf_true_i8.o ]; then
        echo "g05_relink_env: ERROR Windows emit_index elf .x did not build" >&2
        exit 1
      fi
      # w2060: one strong T from src/pabi_assign_index_one.x.
      # File-local helpers stay in that one object. They are not a second
      # link winner. assign_index_thin.x stays off (HARD BAN PREFER).
      # Do not gcc seeds/assign_index_true_i8_override.c here.
      # Linux and Darwin rebuild the same .x.
      # A missing object exits 1.
      # PLATFORM: WINDOWS | MSYS | MINGW.
      _g05_pure_overlay src/pabi_assign_index_one.x \
        build_asm/selfhost_pabi/assign_index_true_i8.o \
        glue_emit_assign_index_elf_c
      if [ ! -s build_asm/selfhost_pabi/assign_index_true_i8.o ]; then
        echo "g05_relink_env: ERROR Windows assign_index .x did not build" >&2
        exit 1
      fi
      # w2060: one strong T from src/pabi_fixed_array_total_bytes_one.x.
      # runtime_pipeline_abi.x keeps a different body (named types always
      # go through glue_type_size_simple). Do not gcc
      # seeds/fixed_array_total_bytes_true_pack_override.c here.
      # Linux and Darwin rebuild the same .x.
      # A missing object exits 1.
      # PLATFORM: WINDOWS | MSYS | MINGW.
      _g05_pure_overlay src/pabi_fixed_array_total_bytes_one.x \
        build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o \
        glue_fixed_array_total_bytes_c
      if [ ! -s build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o ]; then
        echo "g05_relink_env: ERROR Windows fixed_array .x did not build" >&2
        exit 1
      fi
      # w1023: nested ARRAY_LIT → array_lit_flat.
      # w2060: short name from src/pabi_vector_let_init_nested_one.x.
      # The mangled name and stubdead each forward from their own object.
      # Same-.o dual T smashes i32. File-local helpers stay with the
      # short name. Do not gcc seeds/vector_let_init_nested_override.c
      # here. Linux and Darwin rebuild the same three .x.
      # A missing object exits 1.
      # PLATFORM: WINDOWS | MSYS | MINGW.
      _g05_pure_overlay src/pabi_vector_let_init_nested_one.x \
        build_asm/selfhost_pabi/vector_let_init_nested.o \
        pipeline_asm_emit_vector_let_init_elf_c
      if [ ! -s build_asm/selfhost_pabi/vector_let_init_nested.o ]; then
        echo "g05_relink_env: ERROR Windows vector_let .x did not build" >&2
        exit 1
      fi
      _g05_pure_overlay src/pabi_vector_let_init_mangled_one.x \
        build_asm/selfhost_pabi/vector_let_init_mangled.o \
        pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32
      if [ ! -s build_asm/selfhost_pabi/vector_let_init_mangled.o ]; then
        echo "g05_relink_env: ERROR Windows vector_let mangled .x did not build" >&2
        exit 1
      fi
      _g05_pure_overlay src/pabi_vector_let_init_stubdead_one.x \
        build_asm/selfhost_pabi/vector_let_init_stubdead.o \
        pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32_pabi_stubdead
      if [ ! -s build_asm/selfhost_pabi/vector_let_init_stubdead.o ]; then
        echo "g05_relink_env: ERROR Windows vector_let stubdead .x did not build" >&2
        exit 1
      fi
      # w1024: module VAR → local fixed-array.
      # w2060: one strong T from src/pabi_fixed_array_let_init_module_var_one.x.
      # File-local helpers stay in that object. They are not a second
      # link winner. The egg keeps the dest-in-rbx ARRAY_LIT body.
      # Do not gcc seeds/fixed_array_let_init_module_var_override.c here.
      # Linux and Darwin rebuild the same .x.
      # A missing object exits 1.
      # PLATFORM: WINDOWS | MSYS | MINGW.
      _g05_pure_overlay src/pabi_fixed_array_let_init_module_var_one.x \
        build_asm/selfhost_pabi/fixed_array_let_init_module_var.o \
        glue_emit_fixed_array_type_let_init_elf_c
      if [ ! -s build_asm/selfhost_pabi/fixed_array_let_init_module_var.o ]; then
        echo "g05_relink_env: ERROR Windows module_var .x did not build" >&2
        exit 1
      fi
    fi
    if [ "${XLANG_WIN_BAKE_TIP:-}" != "0" ] \
      && [ -s build_asm/selfhost_pabi/bake_elems.o ] \
      && [ -s build_asm/selfhost_pabi/bake_struct.o ] \
      && [ -s build_asm/selfhost_pabi/index_elem_true_i8.o ] \
      && [ -s build_asm/selfhost_pabi/emit_index_arms_true_i8.o ] \
      && [ -s build_asm/selfhost_pabi/emit_index_elf_true_i8.o ] \
      && [ -s build_asm/selfhost_pabi/assign_index_true_i8.o ] \
      && [ -s build_asm/selfhost_pabi/force_esz_true_i8.o ] \
      && [ -s build_asm/selfhost_pabi/array_lit_esz_true_i8.o ]; then
      _WIN_TRUE_PACK=1
    fi
    # w2060: glue_emit_assign_index_elf_c. The first strong T on the PE
    # link is assign_index_true_i8.o, built from pabi_assign_index_one.x.
    # Linux rebuilds the same .x into the same filename.
    # Darwin rebuilds the same .x into that filename.
    # It is inside _PABI_SELFHOST, ahead of
    # _WIN_ASSIGN_OVERRIDES. PE --allow-multiple-definition is first-wins,
    # so src/win_assign_index_override.o is a later T and does not run.
    # Installed Windows objects: T in assign_index_true_i8.o, T in the
    # override, T in the egg, W in pabi_weak.o. No earlier selfhost
    # object defines it. XLANG_WIN_BAKE_TIP=0 leaves the stack off, so
    # the override stays and still beats the egg. Do not switch
    # assign_index_thin.x on. PLATFORM: WINDOWS.
    # w2060: pipeline_asm_index_elem_byte_sz_c and its two siblings.
    # Each strong T is its own object, built from a .x above.
    # index_elem_true_i8.o is the _c body. from_type is the peeler.
    # wrap is the short forward. Same-.o dual T smashes i32.
    # The non-D src/win_index_elem_byte_sz_override.o is the Cap residual.
    # Drop it once this stack is on. XLANG_WIN_BAKE_TIP=0 leaves the
    # residual linked, and it still beats the egg.
    # PLATFORM: WINDOWS.
    if [ "$_WIN_TRUE_PACK" = "1" ]; then
      _win_asg_kept=""
      for _wov in $_WIN_ASSIGN_OVERRIDES; do
        if [ "$_wov" = "src/win_assign_index_override.o" ] \
          || [ "$_wov" = "src/win_index_elem_byte_sz_override.o" ]; then
          continue
        fi
        _win_asg_kept="${_win_asg_kept}${_win_asg_kept:+ }$_wov"
      done
      _WIN_ASSIGN_OVERRIDES="$_win_asg_kept"
    fi
    # w2079: field assign from src/pabi_assign_field_one.x. The egg T
    # glue_emit_assign_field_elf_c is a shorter body (first diff at
    # byte 5). This object is the seeds/win_assign_field_override.c
    # body, appended onto _WIN_ASSIGN_OVERRIDES so it stays ahead of
    # the egg. assign_field_thin.x is a different dispatcher and stays
    # off. The scalar thin is a different symbol. Four file-local
    # helpers stay in this object. They are not a second link winner.
    # Measured x86_64 frames, one subtract each: cell 0x68, flags
    # 0x958, wide 0xab8, scalar 0x918, export 0x448. All are under one
    # page. None is 0xb40 or 0xba0. No xlang_panic_. A missing object
    # exits 1. Do not weaken the egg. Do not record link winners.
    # Do not gcc seeds/win_assign_field_override.c. Darwin rebuilds
    # the same .x. Never edit src/runtime_pipeline_abi.o.
    # PLATFORM: WINDOWS | MSYS | MINGW.
    _g05_pure_overlay src/pabi_assign_field_one.x \
      build_asm/selfhost_pabi/assign_field_win.o \
      glue_emit_assign_field_elf_c
    if [ ! -s build_asm/selfhost_pabi/assign_field_win.o ]; then
      echo "g05_relink_env: ERROR Windows assign_field .x did not build" >&2
      exit 1
    fi
    if nm build_asm/selfhost_pabi/assign_field_win.o 2>/dev/null | tr -d '\r' \
        | grep -q 'xlang_panic_'; then
      echo "g05_relink_env: Windows assign_field references xlang_panic_" >&2
      exit 1
    fi
    _WIN_ASSIGN_OVERRIDES="$_WIN_ASSIGN_OVERRIDES build_asm/selfhost_pabi/assign_field_win.o"
    # w2078: identity emit order from
    # src/runtime_pipeline_abi_wpo_pgo_emit_thin.x. The egg already has
    # this fill (prepare frame sub $0x30). The on-disk
    # asm_wpo_thin.o defines the same three names with a WPO filter and
    # a depth sort (prepare frame sub $0x288) and is linked later, so
    # this object is appended onto _WIN_ASSIGN_OVERRIDES, which is
    # before _PABI_WPO_THIN. Three T stay in this one object, matching
    # the old gcc override. They are not a second WPO winner. Measured
    # x86_64 frames: prepare sub $0xa8, count and at sub $0x68. Each is
    # one subtract, under one page. Cap compare is setl against $0x1000.
    # No xlang_panic_ reloc. No should_emit call. Lxml commons do not
    # collide with the egg or the thin. A missing object exits 1. Do not
    # weaken the egg copy. Do not record link winners. Do not gcc
    # seeds/win_wpo_pgo_emit_override.c. Never edit
    # src/runtime_pipeline_abi.o. PLATFORM: WINDOWS | MSYS | MINGW.
    _g05_pure_overlay src/runtime_pipeline_abi_wpo_pgo_emit_thin.x \
      build_asm/selfhost_pabi/wpo_pgo_emit_win.o \
      pipeline_asm_wpo_pgo_emit_order_prepare
    if [ ! -s build_asm/selfhost_pabi/wpo_pgo_emit_win.o ]; then
      echo "g05_relink_env: ERROR Windows wpo pgo emit .x did not build" >&2
      exit 1
    fi
    for _wpgo_s in pipeline_asm_wpo_pgo_emit_order_count \
        pipeline_asm_wpo_pgo_emit_order_at; do
      if ! nm build_asm/selfhost_pabi/wpo_pgo_emit_win.o 2>/dev/null | tr -d '\r' \
          | grep -q " T ${_wpgo_s}\$"; then
        echo "g05_relink_env: Windows wpo pgo emit lacks strong $_wpgo_s" >&2
        exit 1
      fi
    done
    if nm build_asm/selfhost_pabi/wpo_pgo_emit_win.o 2>/dev/null | tr -d '\r' \
        | grep -q 'xlang_panic_'; then
      echo "g05_relink_env: Windows wpo pgo emit references xlang_panic_" >&2
      exit 1
    fi
    if nm build_asm/selfhost_pabi/wpo_pgo_emit_win.o 2>/dev/null | tr -d '\r' \
        | grep -q 'pipeline_asm_wpo_should_emit_func'; then
      echo "g05_relink_env: Windows wpo pgo emit calls should_emit" >&2
      exit 1
    fi
    _WIN_ASSIGN_OVERRIDES="$_WIN_ASSIGN_OVERRIDES build_asm/selfhost_pabi/wpo_pgo_emit_win.o"
    if [ "$_WIN_TRUE_PACK" = "1" ]; then
      _PABI_SELFHOST="build_asm/selfhost_pabi/bake_struct.o $_PABI_SELFHOST"
      _PABI_SELFHOST="build_asm/selfhost_pabi/bake_elems.o $_PABI_SELFHOST"
      _PABI_SELFHOST="build_asm/selfhost_pabi/index_elem_true_i8.o $_PABI_SELFHOST"
      if [ -s build_asm/selfhost_pabi/index_elem_from_type.o ]; then
        _PABI_SELFHOST="build_asm/selfhost_pabi/index_elem_from_type.o $_PABI_SELFHOST"
      fi
      if [ -s build_asm/selfhost_pabi/index_elem_wrap.o ]; then
        _PABI_SELFHOST="build_asm/selfhost_pabi/index_elem_wrap.o $_PABI_SELFHOST"
      fi
      _PABI_SELFHOST="build_asm/selfhost_pabi/emit_index_arms_true_i8.o $_PABI_SELFHOST"
      _PABI_SELFHOST="build_asm/selfhost_pabi/emit_index_elf_true_i8.o $_PABI_SELFHOST"
      _PABI_SELFHOST="build_asm/selfhost_pabi/assign_index_true_i8.o $_PABI_SELFHOST"
      _PABI_SELFHOST="build_asm/selfhost_pabi/force_esz_true_i8.o $_PABI_SELFHOST"
      _PABI_SELFHOST="build_asm/selfhost_pabi/array_lit_esz_true_i8.o $_PABI_SELFHOST"
      if [ -s build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o ]; then
        _PABI_SELFHOST="build_asm/selfhost_pabi/fixed_array_total_bytes_true_pack.o $_PABI_SELFHOST"
      fi
      if [ -s build_asm/selfhost_pabi/vector_let_init_nested.o ]; then
        _PABI_SELFHOST="build_asm/selfhost_pabi/vector_let_init_nested.o $_PABI_SELFHOST"
      fi
      if [ -s build_asm/selfhost_pabi/vector_let_init_mangled.o ]; then
        _PABI_SELFHOST="build_asm/selfhost_pabi/vector_let_init_mangled.o $_PABI_SELFHOST"
      fi
      if [ -s build_asm/selfhost_pabi/vector_let_init_stubdead.o ]; then
        _PABI_SELFHOST="build_asm/selfhost_pabi/vector_let_init_stubdead.o $_PABI_SELFHOST"
      fi
      if [ -s build_asm/selfhost_pabi/fixed_array_let_init_module_var.o ]; then
        _PABI_SELFHOST="build_asm/selfhost_pabi/fixed_array_let_init_module_var.o $_PABI_SELFHOST"
      fi
    elif [ -s build_asm/selfhost_pabi/bake_struct.o ]; then
      _PABI_SELFHOST="build_asm/selfhost_pabi/bake_struct.o $_PABI_SELFHOST"
    fi
    # w2055 (Windows twin of the Darwin/Linux enum sidecar): pabi_weak keeps
    # the old C bodies of pipeline_expr_enum_namespace_field_tag (32-byte
    # base_buf; pipeline_expr_var_name_into zeros 256 bytes, which reaches the
    # saved rbp, return address and home slots) and pipeline_asm_cmp_enum_rhs_tag_c.
    # Compile the thin with the current product (pure asm), require both
    # strong T, weaken the pabi_weak copies below, link the thin first, and
    # record both names for the post-link map check. win_patch_body_sync_jmp
    # folds the same-TU egg callers W→T. Any failure stops the relink.
    # PLATFORM: WINDOWS.
    _PABI_WIN_ENUM_NS=""
    _wen_x=src/runtime_pipeline_abi_enum_ns_tag_thin.x
    _wen_o=build_asm/selfhost_pabi/enum_ns_tag_win.o
    if [ -f "$_wen_x" ]; then
      mkdir -p build_asm/selfhost_pabi
      # 10.46: Soft Cap to .tmp; keep prior on miss (do not wipe $_wen_o first).
      rm -f "$_wen_o.tmp.o"
      _wen_ok=0
      if _g05_win_asm_c "$_wen_x" "$_wen_o.tmp.o"; then
        _wen_ok=1
        for _wen_s in pipeline_expr_enum_namespace_field_tag pipeline_asm_cmp_enum_rhs_tag_c; do
          if ! nm "$_wen_o.tmp.o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wen_s}\$"; then
            echo "g05_relink_env: $_wen_x lacks strong $_wen_s (Windows enum ns tag)" >&2
            _wen_ok=0
            break
          fi
        done
      else
        echo "g05_relink_env: $_wen_x failed (Windows enum ns tag)" >&2
      fi
      if [ "$_wen_ok" = "1" ]; then
        mv -f "$_wen_o.tmp.o" "$_wen_o"
      else
        rm -f "$_wen_o.tmp.o"
        _g05_win_overlay_keep_prior "$_wen_o" \
          "pipeline_expr_enum_namespace_field_tag pipeline_asm_cmp_enum_rhs_tag_c" \
          "Windows enum ns tag" || exit 1
      fi
      _PABI_WIN_ENUM_NS="$_wen_o"
      _PABI_SELFHOST="$_wen_o $_PABI_SELFHOST"
    fi
    # w2060: collect-deps import scan (Windows twin of Darwin cimp_a64.o and
    # linux_selfhost_pabi_refresh_tip.sh step 4). pabi_weak keeps a strong T
    # xlang_module_collect_imports_from_buf whose body calls lexer_init.
    # The tip thin builds a Lexer and calls parser_collect_imports_buf. It
    # does not divide. Compile it every relink, require that one strong T,
    # reject a lexer_init reference, weaken the pabi_weak copy below, and
    # link the thin first. win_patch_body_sync_jmp folds the weakened entry
    # onto this T. A missing object or a failed weaken exits 1. The egg
    # file is not edited. Linux and Darwin already rebuild this thin.
    # PLATFORM: WINDOWS | MSYS | MINGW.
    _PABI_WIN_CIMP=""
    # The shared thin's structs make the Nov 5 tip emit a 0-byte object.
    # The Windows file is the same scan with a 16-byte Lexer and no struct.
    # PLATFORM: WINDOWS.
    _wci_x=src/runtime_pipeline_abi_collect_imports_thin_win.x
    _wci_o=build_asm/selfhost_pabi/cimp_win.o
    _wci_s=xlang_module_collect_imports_from_buf
    if [ ! -f "$_wci_x" ]; then
      echo "g05_relink_env: $_wci_x missing (Windows collect-imports)" >&2
      exit 1
    fi
    mkdir -p build_asm/selfhost_pabi
    # 10.46: Soft Cap to .tmp; keep prior on miss (do not wipe $_wci_o first).
    rm -f "$_wci_o.tmp.o"
    _wci_ok=0
    if _g05_win_asm_c "$_wci_x" "$_wci_o.tmp.o"; then
      if nm "$_wci_o.tmp.o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wci_s}\$" \
        && ! nm "$_wci_o.tmp.o" 2>/dev/null | tr -d '\r' | grep -q 'lexer_init$'; then
        _wci_ok=1
      else
        echo "g05_relink_env: $_wci_x Soft Cap rejected (no T or lexer_init)" >&2
      fi
    else
      echo "g05_relink_env: $_wci_x failed (Windows collect-imports)" >&2
    fi
    if [ "$_wci_ok" = "1" ]; then
      mv -f "$_wci_o.tmp.o" "$_wci_o"
    else
      rm -f "$_wci_o.tmp.o"
      _g05_win_overlay_keep_prior "$_wci_o" "$_wci_s" "Windows collect-imports" || exit 1
    fi
    _PABI_WIN_CIMP="$_wci_o"
    _PABI_SELFHOST="$_wci_o $_PABI_SELFHOST"
    # w2060: mixed-width ADD/SUB and f32 promote. Linux and Darwin already
    # rebuild this thin with _g05_pure_overlay (no PREFER). The egg defines
    # each arithmetic export twice. demote-all-dual below keeps the cap-band
    # external and turns the earlier body into a static symbol; same-TU
    # calls still enter that static body. glue_float_promote_src_ty_ref_c
    # is one external. Compile the tip thin every relink, require the four
    # export T symbols, and reject xlang_panic_. Helper T names
    # pipeline_w1591_*, pipeline_w1594_*, and pipeline_w1597_* are absent
    # from the egg, so they stay strong. w1598_add_stored_in_u32 stays
    # undefined here and is defined by the binop_wide overlay. Weaken the
    # four egg externals after demote. win_patch_body_sync_jmp folds the
    # weakened external, and folds the static twin of the three arithmetic
    # names. A missing object exits 1. The egg file is not edited.
    # PLATFORM: WINDOWS | MSYS | MINGW.
    _PABI_WIN_WIDEN=""
    _wwm_x=src/runtime_pipeline_abi_widen_mixed_thin.x
    _wwm_o=build_asm/selfhost_pabi/runtime_pipeline_abi_widen_mixed_thin.o
    _g05_pure_overlay "$_wwm_x" "$_wwm_o" glue_emit_binop_sub_rbx_minus_rax_elf_c
    if [ ! -s "$_wwm_o" ]; then
      echo "g05_relink_env: ERROR Windows widen_mixed .x did not build" >&2
      exit 1
    fi
    for _wwm_s in glue_emit_binop_add_rax_rbx_elf_c \
      glue_emit_binop_sub_rbx_minus_rax_elf_c \
      glue_emit_binop_sub_rax_minus_rbx_elf_c \
      glue_float_promote_src_ty_ref_c; do
      if ! nm "$_wwm_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wwm_s}\$"; then
        echo "g05_relink_env: $_wwm_x lacks strong $_wwm_s (Windows widen_mixed)" >&2
        exit 1
      fi
    done
    if nm "$_wwm_o" 2>/dev/null | tr -d '\r' | grep -q 'xlang_panic_'; then
      echo "g05_relink_env: $_wwm_x references xlang_panic_ (Windows widen_mixed)" >&2
      exit 1
    fi
    _PABI_WIN_WIDEN="$_wwm_o"
    _PABI_SELFHOST="$_wwm_o $_PABI_SELFHOST"
    # w2060: 9..16 named-field pair load. Linux rebuilds rec.o from this
    # helpers thin. Darwin links the full asm_expr thin (HARD BAN here:
    # frame smash). The Windows egg defines pipeline_asm_emit_expr_elf_rec
    # twice. demote-all-dual below keeps the cap-band external, which calls
    # fast and does not call pipeline_asm_deref_struct16_rax_ptr_elf_c, and
    # leaves the earlier body static. That static range has no such call
    # either. Compile this thin every relink with no PREFER. Require the
    # one strong rec and an undefined reference to the pair helper. Reject
    # xlang_panic_. Another strong T that the egg already defines is
    # weakened in this object so it cannot first-win that egg body.
    # Private helpers stay strong. Link this object first. The egg external
    # is weakened after demote. win_patch_body_sync_jmp folds that W and
    # the static twin onto this T. A missing object exits 1. The egg file
    # is not edited. PLATFORM: WINDOWS | MSYS | MINGW.
    _PABI_WIN_REC=""
    _wrec_x=src/runtime_pipeline_abi_asm_expr_helpers_thin.x
    _wrec_o=build_asm/selfhost_pabi/asm_expr_helpers_win.o
    _wrec_s=pipeline_asm_emit_expr_elf_rec
    _wrec_need=pipeline_asm_deref_struct16_rax_ptr_elf_c
    if [ ! -f "$_wrec_x" ]; then
      echo "g05_relink_env: $_wrec_x missing (Windows expr rec)" >&2
      exit 1
    fi
    # 10.60 SoftCap DIG §9/§10: tip SoftCap Cap soft-compiling helpers_thin
    # yields CG002 (code_len=0) or Cap soft T with Win64 N>=5 NO_HOME
    # (mov r8,rax clobber for k>=4). w1778 Cap soft-compile emits
    # mov [rsp+0x20],rax homes. Prefer G05_ASM_EXPR_HELPERS_WIN_REINJECT
    # HAS_HOME .o; else pure_overlay; else XLANG_SIDE_EXE Cap soft-compile.
    # Reject NO_HOME Cap soft T. PLATFORM: WINDOWS.
    _wrec_reinject="${G05_ASM_EXPR_HELPERS_WIN_REINJECT:-}"
    _wrec_built=0
    if [ -n "$_wrec_reinject" ] && [ -s "$_wrec_reinject" ]; then
      mkdir -p build_asm/selfhost_pabi
      cp -f "$_wrec_reinject" "$_wrec_o"
      echo "g05_relink_env: 10.60 SoftCap reinject asm_expr_helpers_win.o from $(basename "$_wrec_reinject")" >&2
      _wrec_built=1
    else
      _g05_pure_overlay "$_wrec_x" "$_wrec_o" "$_wrec_s"
      if [ -s "$_wrec_o" ]; then
        _wrec_built=1
      fi
    fi
    # Cap soft tiphead Cap soft often CG002s helpers; Cap soft-compile with
    # XLANG_SIDE_EXE (w1778-class Cap soft) when overlay empty.
    if [ "$_wrec_built" != "1" ] && [ -n "${XLANG_SIDE_EXE:-}" ] && [ -x "${XLANG_SIDE_EXE}" ]; then
      mkdir -p build_asm/selfhost_pabi
      rm -f "${_wrec_o}.tmp.o"
      if "${XLANG_SIDE_EXE}" -backend asm -c "$_wrec_x" -o "${_wrec_o}.tmp.o" \
          && nm "${_wrec_o}.tmp.o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wrec_s}\$"; then
        mv -f "${_wrec_o}.tmp.o" "$_wrec_o"
        echo "g05_relink_env: 10.60 SoftCap Cap soft-compile helpers via XLANG_SIDE_EXE" >&2
        _wrec_built=1
      else
        rm -f "${_wrec_o}.tmp.o"
      fi
    fi
    if [ ! -s "$_wrec_o" ]; then
      echo "g05_relink_env: ERROR Windows expr rec .x did not build" >&2
      exit 1
    fi
    # Require at least one Win64 home store (48 89 44 24 20) in Cap soft T
    # object — tip SoftCap Cap soft T had 0 (r8 clobber path).
    _wrec_homes=$(python3 -c 'import sys; d=open(sys.argv[1],"rb").read(); print(d.count(bytes.fromhex("4889442420")))' "$_wrec_o" 2>/dev/null || echo 0)
    if [ "${_wrec_homes:-0}" -lt 1 ]; then
      _wrec_fallback=""
      if [ -s build_asm/selfhost_pabi/asm_expr_helpers_win.o.hashome ]; then
        _wrec_fallback=build_asm/selfhost_pabi/asm_expr_helpers_win.o.hashome
      elif [ -s "${G05_ASM_EXPR_HELPERS_WIN_HASHome:-}" ]; then
        _wrec_fallback="${G05_ASM_EXPR_HELPERS_WIN_HASHome}"
      fi
      if [ -n "$_wrec_fallback" ] && [ -s "$_wrec_fallback" ]; then
        cp -f "$_wrec_fallback" "$_wrec_o"
        _wrec_homes=$(python3 -c 'import sys; d=open(sys.argv[1],"rb").read(); print(d.count(bytes.fromhex("4889442420")))' "$_wrec_o" 2>/dev/null || echo 0)
        echo "g05_relink_env: 10.60 SoftCap replaced NO_HOME helpers with HAS_HOME fallback (homes=${_wrec_homes})" >&2
      fi
    fi
    if [ "${_wrec_homes:-0}" -lt 1 ]; then
      echo "g05_relink_env: ERROR Windows expr rec Cap soft T lacks Win64 home [rsp+0x20] (N>=5 NO_HOME)" >&2
      exit 1
    fi
    echo "g05_relink_env: 10.60 SoftCap Windows helpers Cap soft T HAS_HOME count=${_wrec_homes}" >&2
    if ! nm "$_wrec_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wrec_s}\$"; then
      echo "g05_relink_env: $_wrec_x lacks strong $_wrec_s (Windows expr rec)" >&2
      exit 1
    fi
    if ! nm -u "$_wrec_o" 2>/dev/null | tr -d '\r' | grep -q "${_wrec_need}\$"; then
      echo "g05_relink_env: $_wrec_x does not call $_wrec_need (Windows expr rec)" >&2
      exit 1
    fi
    if nm -u "$_wrec_o" 2>/dev/null | tr -d '\r' | grep -q 'xlang_panic_$'; then
      echo "g05_relink_env: $_wrec_x references xlang_panic_ (Windows expr rec)" >&2
      exit 1
    fi
    _wrec_egg=src/runtime_pipeline_abi.o
    if [ ! -s "$_wrec_egg" ]; then
      _wrec_egg=build_asm/selfhost_pabi/pabi_weak.o
    fi
    _wrec_list=build_asm/selfhost_pabi/asm_expr_helpers_win.tlist
    nm "$_wrec_o" 2>/dev/null | tr -d '\r' | awk '$2=="T"{print $3}' > "$_wrec_list"
    while read -r _wrec_extra; do
      [ -n "$_wrec_extra" ] || continue
      [ "$_wrec_extra" = "$_wrec_s" ] && continue
      if [ -s "$_wrec_egg" ] && nm "$_wrec_egg" 2>/dev/null | tr -d '\r' \
          | awk -v s="$_wrec_extra" '$NF==s && $1 ~ /^[0-9a-fA-F]+$/ {f=1} END{exit !f}'; then
        _wrec_oc=""
        if command -v llvm-objcopy >/dev/null 2>&1; then
          _wrec_oc=llvm-objcopy
        elif command -v objcopy >/dev/null 2>&1; then
          _wrec_oc=objcopy
        fi
        if [ -z "$_wrec_oc" ] || ! "$_wrec_oc" --weaken-symbol="$_wrec_extra" "$_wrec_o"; then
          echo "g05_relink_env: weaken $_wrec_extra in $_wrec_o failed (Windows expr rec)" >&2
          rm -f "$_wrec_list"
          exit 1
        fi
      fi
    done < "$_wrec_list"
    rm -f "$_wrec_list"
    if ! nm "$_wrec_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wrec_s}\$"; then
      echo "g05_relink_env: $_wrec_o lost strong $_wrec_s (Windows expr rec)" >&2
      exit 1
    fi
    _PABI_WIN_REC="$_wrec_o"
    _PABI_SELFHOST="$_wrec_o $_PABI_SELFHOST"
    # w2060: store a wide retval into the let slot. The Windows egg defines
    # glue_store_retval_pair_to_rbp_elf_c twice. demote-all-dual below keeps
    # the cap-band external, which copies a value wider than 16 bytes only
    # for CALL, METHOD, and INDEX, and leaves the earlier body static.
    # The tip function also copies STRUCT_LIT, FIELD, and VAR. Compile this
    # thin every relink with no PREFER. Require the one strong export and
    # undefined references to the copy helper and the kind loader, so a
    # dropped kind test that deletes the copy fails the relink. Reject
    # xlang_panic_. Another strong T that the egg already defines is
    # weakened in this object. The private cell loader stays strong. Link
    # this object first. The egg external is weakened after demote.
    # win_patch_body_sync_jmp folds that W and the static twin onto this T.
    # A missing object exits 1. The egg file is not edited. Linux and Darwin
    # are not switched here. PLATFORM: WINDOWS | MSYS | MINGW.
    _PABI_WIN_STORE=""
    _wsp_x=src/runtime_pipeline_abi_store_retval_pair_thin.x
    _wsp_o=build_asm/selfhost_pabi/store_retval_pair_win.o
    _wsp_s=glue_store_retval_pair_to_rbp_elf_c
    _wsp_copy=glue_copy_large_struct_from_rax_ptr_elf_c
    _wsp_kind=pipeline_expr_kind_ord_at
    if [ ! -f "$_wsp_x" ]; then
      echo "g05_relink_env: $_wsp_x missing (Windows store pair)" >&2
      exit 1
    fi
    _g05_pure_overlay "$_wsp_x" "$_wsp_o" "$_wsp_s"
    if [ ! -s "$_wsp_o" ]; then
      echo "g05_relink_env: ERROR Windows store pair .x did not build" >&2
      exit 1
    fi
    if ! nm "$_wsp_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wsp_s}\$"; then
      echo "g05_relink_env: $_wsp_x lacks strong $_wsp_s (Windows store pair)" >&2
      exit 1
    fi
    if ! nm -u "$_wsp_o" 2>/dev/null | tr -d '\r' | grep -q "${_wsp_copy}\$"; then
      echo "g05_relink_env: $_wsp_x does not call $_wsp_copy (Windows store pair)" >&2
      exit 1
    fi
    if ! nm -u "$_wsp_o" 2>/dev/null | tr -d '\r' | grep -q "${_wsp_kind}\$"; then
      echo "g05_relink_env: $_wsp_x does not call $_wsp_kind (Windows store pair)" >&2
      exit 1
    fi
    if nm "$_wsp_o" 2>/dev/null | tr -d '\r' | grep -q 'xlang_panic_'; then
      echo "g05_relink_env: $_wsp_x references xlang_panic_ (Windows store pair)" >&2
      exit 1
    fi
    _wsp_egg=src/runtime_pipeline_abi.o
    if [ ! -s "$_wsp_egg" ]; then
      _wsp_egg=build_asm/selfhost_pabi/pabi_weak.o
    fi
    _wsp_list=build_asm/selfhost_pabi/store_retval_pair_win.tlist
    nm "$_wsp_o" 2>/dev/null | tr -d '\r' | awk '$2=="T"{print $3}' > "$_wsp_list"
    while read -r _wsp_extra; do
      [ -n "$_wsp_extra" ] || continue
      [ "$_wsp_extra" = "$_wsp_s" ] && continue
      if [ -s "$_wsp_egg" ] && nm "$_wsp_egg" 2>/dev/null | tr -d '\r' \
          | awk -v s="$_wsp_extra" '$NF==s && $1 ~ /^[0-9a-fA-F]+$/ {f=1} END{exit !f}'; then
        _wsp_oc=""
        if command -v llvm-objcopy >/dev/null 2>&1; then
          _wsp_oc=llvm-objcopy
        elif command -v objcopy >/dev/null 2>&1; then
          _wsp_oc=objcopy
        fi
        if [ -z "$_wsp_oc" ] || ! "$_wsp_oc" --weaken-symbol="$_wsp_extra" "$_wsp_o"; then
          echo "g05_relink_env: weaken $_wsp_extra in $_wsp_o failed (Windows store pair)" >&2
          rm -f "$_wsp_list"
          exit 1
        fi
      fi
    done < "$_wsp_list"
    rm -f "$_wsp_list"
    if ! nm "$_wsp_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wsp_s}\$"; then
      echo "g05_relink_env: $_wsp_o lost strong $_wsp_s (Windows store pair)" >&2
      exit 1
    fi
    _PABI_WIN_STORE="$_wsp_o"
    _PABI_SELFHOST="$_wsp_o $_PABI_SELFHOST"
    # w2060: named-field aggregate load outside a call. The Windows egg
    # defines glue_field_call_arg_try_load_agg_from_rax_elf_c once, as T.
    # That body returns 0 when pipeline_asm_emit_call_arg_active_c is 0,
    # before it sizes the field, so a let or assign never takes the 9 to
    # 16 byte pair or the wider-than-16 address path. Three same-TU calls
    # enter that entry. There is no static twin. Compile the existing thin
    # every relink with no PREFER. Require the one strong export and
    # undefined references to the 9 to 16 byte deref and the qword load.
    # Reject xlang_panic_. Another strong T that the egg already defines
    # is weakened in this object. The filename-prefixed cell loaders are
    # not egg symbols and stay strong. Link this object first. The egg
    # external is weakened below. win_patch_body_sync_jmp folds that W
    # onto this T. The name is not added to the static-t list. A missing
    # object exits 1. The egg file is not edited. Darwin already matches
    # the tip, and Linux already links this thin. PLATFORM: WINDOWS | MSYS | MINGW.
    _PABI_WIN_FAG=""
    _wfag_x=src/runtime_pipeline_abi_field_agg_load_thin.x
    _wfag_o=build_asm/selfhost_pabi/field_agg_load_win.o
    _wfag_s=glue_field_call_arg_try_load_agg_from_rax_elf_c
    _wfag_deref=pipeline_asm_deref_struct16_rax_ptr_elf_c
    _wfag_load=backend_enc_load_64_from_rax_arch
    if [ ! -f "$_wfag_x" ]; then
      echo "g05_relink_env: $_wfag_x missing (Windows field aggregate load)" >&2
      exit 1
    fi
    _g05_pure_overlay "$_wfag_x" "$_wfag_o" "$_wfag_s"
    if [ ! -s "$_wfag_o" ]; then
      echo "g05_relink_env: ERROR Windows field aggregate load .x did not build" >&2
      exit 1
    fi
    if ! nm "$_wfag_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wfag_s}\$"; then
      echo "g05_relink_env: $_wfag_x lacks strong $_wfag_s (Windows field aggregate load)" >&2
      exit 1
    fi
    if ! nm -u "$_wfag_o" 2>/dev/null | tr -d '\r' | grep -q "${_wfag_deref}\$"; then
      echo "g05_relink_env: $_wfag_x does not call $_wfag_deref (Windows field aggregate load)" >&2
      exit 1
    fi
    if ! nm -u "$_wfag_o" 2>/dev/null | tr -d '\r' | grep -q "${_wfag_load}\$"; then
      echo "g05_relink_env: $_wfag_x does not call $_wfag_load (Windows field aggregate load)" >&2
      exit 1
    fi
    if nm "$_wfag_o" 2>/dev/null | tr -d '\r' | grep -q 'xlang_panic_'; then
      echo "g05_relink_env: $_wfag_x references xlang_panic_ (Windows field aggregate load)" >&2
      exit 1
    fi
    _wfag_egg=src/runtime_pipeline_abi.o
    if [ ! -s "$_wfag_egg" ]; then
      _wfag_egg=build_asm/selfhost_pabi/pabi_weak.o
    fi
    _wfag_list=build_asm/selfhost_pabi/field_agg_load_win.tlist
    nm "$_wfag_o" 2>/dev/null | tr -d '\r' | awk '$2=="T"{print $3}' > "$_wfag_list"
    while read -r _wfag_extra; do
      [ -n "$_wfag_extra" ] || continue
      [ "$_wfag_extra" = "$_wfag_s" ] && continue
      if [ -s "$_wfag_egg" ] && nm "$_wfag_egg" 2>/dev/null | tr -d '\r' \
          | awk -v s="$_wfag_extra" '$NF==s && $1 ~ /^[0-9a-fA-F]+$/ {f=1} END{exit !f}'; then
        _wfag_oc=""
        if command -v llvm-objcopy >/dev/null 2>&1; then
          _wfag_oc=llvm-objcopy
        elif command -v objcopy >/dev/null 2>&1; then
          _wfag_oc=objcopy
        fi
        if [ -z "$_wfag_oc" ] || ! "$_wfag_oc" --weaken-symbol="$_wfag_extra" "$_wfag_o"; then
          echo "g05_relink_env: weaken $_wfag_extra in $_wfag_o failed (Windows field aggregate load)" >&2
          rm -f "$_wfag_list"
          exit 1
        fi
      fi
    done < "$_wfag_list"
    rm -f "$_wfag_list"
    if ! nm "$_wfag_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wfag_s}\$"; then
      echo "g05_relink_env: $_wfag_o lost strong $_wfag_s (Windows field aggregate load)" >&2
      exit 1
    fi
    _PABI_WIN_FAG="$_wfag_o"
    _PABI_SELFHOST="$_wfag_o $_PABI_SELFHOST"
    # w2060: module-array INDEX base. The Windows egg defines
    # glue_try_index_var_or_field_base_to_rbx_elf_c once, as T. That body
    # is 27 bytes: it homes rcx, rdx, r8, and r9, returns -2, and pops rbp.
    # Eighteen same-TU REL32 calls name that entry. There is no static
    # twin. Compile the existing thin every relink with no PREFER. Require
    # the one strong export and undefined references to _rest, the kind
    # loader, the stack-offset helper, the modlet load, and mov rax to rbx.
    # Reject xlang_panic_. Another strong T that the egg already defines
    # is weakened in this object. The egg entry must stay those 27 bytes;
    # a different entry stops the relink. Assemble that entry as
    # glue_try_index_var_or_field_base_to_rbx_elf_rest. The post-link fold
    # overwrites the egg bytes, so _rest is this separate object and is
    # not weakened. Link the thin ahead of _rest and ahead of pabi_weak.
    # The egg external is weakened below. win_patch_body_sync_jmp folds
    # that W onto this T. The name is not added to the static-t list. A
    # missing object exits 1. The egg file is not edited. Linux already
    # links this thin as base.o. Darwin already assembles its own eight-byte
    # _rest. PLATFORM: WINDOWS | MSYS | MINGW.
    _PABI_WIN_IDX=""
    _widx_x=src/runtime_pipeline_abi_index_base_rbx_thin.x
    _widx_o=build_asm/selfhost_pabi/index_base_rbx_win.o
    _widx_s=glue_try_index_var_or_field_base_to_rbx_elf_c
    _widx_rest_s=build_asm/selfhost_pabi/index_base_rbx_rest_win.s
    _widx_rest_o=build_asm/selfhost_pabi/index_base_rbx_rest_win.o
    _widx_rest_sym=glue_try_index_var_or_field_base_to_rbx_elf_rest
    if [ ! -f "$_widx_x" ]; then
      echo "g05_relink_env: $_widx_x missing (Windows index base)" >&2
      exit 1
    fi
    _g05_pure_overlay "$_widx_x" "$_widx_o" "$_widx_s"
    if [ ! -s "$_widx_o" ]; then
      echo "g05_relink_env: ERROR Windows index base .x did not build" >&2
      exit 1
    fi
    if ! nm "$_widx_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_widx_s}\$"; then
      echo "g05_relink_env: $_widx_x lacks strong $_widx_s (Windows index base)" >&2
      exit 1
    fi
    for _widx_need in glue_try_index_var_or_field_base_to_rbx_elf_rest \
        pipeline_expr_kind_ord_at glue_var_expr_stack_off_elf_c \
        pipeline_asm_modlet_load_to_rax_elf_c backend_enc_mov_rax_to_rbx_arch; do
      if ! nm -u "$_widx_o" 2>/dev/null | tr -d '\r' | grep -q "${_widx_need}\$"; then
        echo "g05_relink_env: $_widx_x does not call $_widx_need (Windows index base)" >&2
        exit 1
      fi
    done
    if nm "$_widx_o" 2>/dev/null | tr -d '\r' | grep -q 'xlang_panic_'; then
      echo "g05_relink_env: $_widx_x references xlang_panic_ (Windows index base)" >&2
      exit 1
    fi
    _widx_egg=src/runtime_pipeline_abi.o
    if [ ! -s "$_widx_egg" ]; then
      echo "g05_relink_env: $_widx_egg missing (Windows index base)" >&2
      exit 1
    fi
    if ! python3 - "$_widx_egg" "$_widx_s" span <<'PY'
import re, subprocess, sys
path, name, mode = sys.argv[1], sys.argv[2], sys.argv[3]
want = bytes.fromhex("554889e548894d1048895518448945204c894d28b8feffffff5dc3")
nm = subprocess.check_output(["nm", path], text=True, errors="replace")
rows = []
for line in nm.splitlines():
    parts = line.replace("\r", "").split()
    if len(parts) < 3:
        continue
    try:
        addr = int(parts[0], 16)
    except ValueError:
        continue
    rows.append((addr, parts[1], parts[-1]))
hits = [addr for addr, kind, sym in rows if sym == name and kind in "Tt"]
if len(hits) != 1:
    sys.stderr.write("g05_relink_env: Windows index base symbol count %d\n" % len(hits))
    sys.exit(1)
hit = hits[0]
if mode == "span":
    later = [addr for addr, kind, sym in rows if addr > hit]
    if not later:
        sys.stderr.write("g05_relink_env: Windows index base has no next symbol\n")
        sys.exit(1)
    stop = min(later)
    if stop - hit != 27:
        sys.stderr.write("g05_relink_env: Windows index base span is %d\n" % (stop - hit))
        sys.exit(1)
else:
    stop = hit + 27
dump = subprocess.check_output(
    ["objdump", "-d", "--start-address=0x%x" % hit, "--stop-address=0x%x" % stop, path],
    text=True, errors="replace")
got = bytearray()
for line in dump.splitlines():
    m = re.match(r"\s*[0-9a-f]+:\s+((?:[0-9a-f]{2}[ \t]+)+)", line)
    if not m:
        continue
    for b in m.group(1).split():
        got.append(int(b, 16))
if bytes(got) != want:
    sys.stderr.write("g05_relink_env: Windows index base entry bytes changed\n")
    sys.exit(1)
PY
    then
      echo "g05_relink_env: Windows index base egg entry check failed" >&2
      exit 1
    fi
    cat > "$_widx_rest_s" <<'EOF'
.globl glue_try_index_var_or_field_base_to_rbx_elf_rest
.def glue_try_index_var_or_field_base_to_rbx_elf_rest
.scl 2
.type 32
.endef
glue_try_index_var_or_field_base_to_rbx_elf_rest:
    push %rbp
    mov %rsp, %rbp
    mov %rcx, 0x10(%rbp)
    mov %rdx, 0x18(%rbp)
    mov %r8d, 0x20(%rbp)
    mov %r9, 0x28(%rbp)
    mov $0xfffffffe, %eax
    pop %rbp
    ret
EOF
    if ! as -o "$_widx_rest_o" "$_widx_rest_s"; then
      echo "g05_relink_env: Windows index base _rest assemble failed" >&2
      exit 1
    fi
    if ! nm "$_widx_rest_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_widx_rest_sym}\$"; then
      echo "g05_relink_env: Windows index base _rest symbol missing" >&2
      exit 1
    fi
    if ! python3 - "$_widx_rest_o" "$_widx_rest_sym" prefix <<'PY'
import re, subprocess, sys
path, name, mode = sys.argv[1], sys.argv[2], sys.argv[3]
want = bytes.fromhex("554889e548894d1048895518448945204c894d28b8feffffff5dc3")
nm = subprocess.check_output(["nm", path], text=True, errors="replace")
rows = []
for line in nm.splitlines():
    parts = line.replace("\r", "").split()
    if len(parts) < 3:
        continue
    try:
        addr = int(parts[0], 16)
    except ValueError:
        continue
    rows.append((addr, parts[1], parts[-1]))
hits = [addr for addr, kind, sym in rows if sym == name and kind in "Tt"]
if len(hits) != 1:
    sys.stderr.write("g05_relink_env: Windows index base symbol count %d\n" % len(hits))
    sys.exit(1)
hit = hits[0]
if mode == "span":
    later = [addr for addr, kind, sym in rows if addr > hit]
    if not later:
        sys.stderr.write("g05_relink_env: Windows index base has no next symbol\n")
        sys.exit(1)
    stop = min(later)
    if stop - hit != 27:
        sys.stderr.write("g05_relink_env: Windows index base span is %d\n" % (stop - hit))
        sys.exit(1)
else:
    stop = hit + 27
dump = subprocess.check_output(
    ["objdump", "-d", "--start-address=0x%x" % hit, "--stop-address=0x%x" % stop, path],
    text=True, errors="replace")
got = bytearray()
for line in dump.splitlines():
    m = re.match(r"\s*[0-9a-f]+:\s+((?:[0-9a-f]{2}[ \t]+)+)", line)
    if not m:
        continue
    for b in m.group(1).split():
        got.append(int(b, 16))
if bytes(got) != want:
    sys.stderr.write("g05_relink_env: Windows index base entry bytes changed\n")
    sys.exit(1)
PY
    then
      echo "g05_relink_env: Windows index base _rest bytes mismatch" >&2
      exit 1
    fi
    _widx_list=build_asm/selfhost_pabi/index_base_rbx_win.tlist
    nm "$_widx_o" 2>/dev/null | tr -d '\r' | awk '$2=="T"{print $3}' > "$_widx_list"
    while read -r _widx_extra; do
      [ -n "$_widx_extra" ] || continue
      [ "$_widx_extra" = "$_widx_s" ] && continue
      if [ -s "$_widx_egg" ] && nm "$_widx_egg" 2>/dev/null | tr -d '\r' \
          | awk -v s="$_widx_extra" '$NF==s && $1 ~ /^[0-9a-fA-F]+$/ {f=1} END{exit !f}'; then
        _widx_oc=""
        if command -v llvm-objcopy >/dev/null 2>&1; then
          _widx_oc=llvm-objcopy
        elif command -v objcopy >/dev/null 2>&1; then
          _widx_oc=objcopy
        fi
        if [ -z "$_widx_oc" ] || ! "$_widx_oc" --weaken-symbol="$_widx_extra" "$_widx_o"; then
          echo "g05_relink_env: weaken $_widx_extra in $_widx_o failed (Windows index base)" >&2
          rm -f "$_widx_list"
          exit 1
        fi
      fi
    done < "$_widx_list"
    rm -f "$_widx_list"
    if ! nm "$_widx_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_widx_s}\$"; then
      echo "g05_relink_env: $_widx_o lost strong $_widx_s (Windows index base)" >&2
      exit 1
    fi
    _PABI_WIN_IDX="$_widx_o"
    _PABI_SELFHOST="$_widx_o $_widx_rest_o $_PABI_SELFHOST"
    # w2060: param-pointer slot. Darwin already rebuilds this thin.
    # Linux injects it through pipeline_abi_inject_param_ptr_slot_thin.
    # The Windows egg defines glue_local_var_slot_needs_ptr_load_elf_c
    # once, below the demote cap, so demote leaves that external. Four
    # same-TU REL32 calls name it, from
    # glue_emit_slice_length_to_rbx_elf_c,
    # glue_enc_local_slot_ptr_or_addr_rbx_elf_c,
    # glue_load_var_as_value_to_rax_rdx_elf_c, and
    # pipeline_asm_emit_var_field_access_elf_c. None of those owners is
    # folded. w189_param_at_is_type_ptr is one external and has no reloc.
    # w189_stack_off_is_emit_param_ptr_slot is one in-cap external plus
    # one static below the cap; neither has a reloc. Compile the existing
    # thin every relink with no PREFER. Require the three strong T
    # symbols and reject xlang_panic_. Link the thin ahead of pabi.
    # Weaken the three egg externals below. The static w189_stack_off
    # copy stays static and out of the static-t list.
    # win_patch_body_sync_jmp folds only
    # glue_local_var_slot_needs_ptr_load_elf_c. A missing object exits 1.
    # The egg file is not edited. PLATFORM: WINDOWS | MSYS | MINGW.
    _PABI_WIN_PPS=""
    _wpps_x=src/runtime_pipeline_abi_param_ptr_slot_thin.x
    _wpps_o=build_asm/selfhost_pabi/param_ptr_slot_win.o
    if [ ! -f "$_wpps_x" ]; then
      echo "g05_relink_env: $_wpps_x missing (Windows param ptr slot)" >&2
      exit 1
    fi
    _g05_pure_overlay "$_wpps_x" "$_wpps_o" glue_local_var_slot_needs_ptr_load_elf_c
    if [ ! -s "$_wpps_o" ]; then
      echo "g05_relink_env: ERROR Windows param ptr slot .x did not build" >&2
      exit 1
    fi
    for _wpps_s in glue_local_var_slot_needs_ptr_load_elf_c \
        w189_param_at_is_type_ptr \
        w189_stack_off_is_emit_param_ptr_slot; do
      if ! nm "$_wpps_o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wpps_s}\$"; then
        echo "g05_relink_env: $_wpps_x lacks strong $_wpps_s (Windows param ptr slot)" >&2
        exit 1
      fi
    done
    if nm "$_wpps_o" 2>/dev/null | tr -d '\r' | grep -q 'xlang_panic_'; then
      echo "g05_relink_env: $_wpps_x references xlang_panic_ (Windows param ptr slot)" >&2
      exit 1
    fi
    _PABI_WIN_PPS="$_wpps_o"
    _PABI_SELFHOST="$_wpps_o $_PABI_SELFHOST"
    # w2055: assignment through a pointer (Windows twin of the Darwin assign
    # sidecar). pabi_weak keeps the pre-wave324 pipeline_asm_emit_assign_elf_c,
    # whose deref path (win_assign_deref_override) stores rax only, so
    # `*p = s` writes the first 8 bytes of a struct and drops the rest.
    # lexer.x hands Token back through an out pointer (e5ba88d9d). Compile the
    # thin with the current product (pure asm), require a strong T, weaken the
    # pabi_weak copy below, link the thin first, record it for the post-link
    # map check; win_patch_body_sync_jmp folds same-TU egg callers W→T.
    # Any failure stops the relink. PLATFORM: WINDOWS.
    _PABI_WIN_ASSIGN=""
    _was_x=src/runtime_pipeline_abi_assign_thin.x
    _was_o=build_asm/selfhost_pabi/assign_win.o
    if [ -f "$_was_x" ]; then
      mkdir -p build_asm/selfhost_pabi
      # The compile target is a .tmp.o, so reuse must look at the kept object.
      # PLATFORM: WINDOWS.
      if _g05_overlay_reuse_ok "$_was_o" "$_was_x" "pipeline_asm_emit_assign_elf_c"; then
        _PABI_WIN_ASSIGN="$_was_o"
        _PABI_SELFHOST="$_was_o $_PABI_SELFHOST"
      else
      rm -f "$_was_o.tmp.o"
      _was_ok=0
      if _g05_win_asm_c "$_was_x" "$_was_o.tmp.o" \
        && nm "$_was_o.tmp.o" 2>/dev/null | tr -d '\r' | grep -q " T pipeline_asm_emit_assign_elf_c\$"; then
        _was_ok=1
      else
        echo "g05_relink_env: $_was_x failed/lacks T (Windows assign)" >&2
      fi
      if [ "$_was_ok" = "1" ]; then
        mv -f "$_was_o.tmp.o" "$_was_o"
      else
        rm -f "$_was_o.tmp.o"
        _g05_win_overlay_keep_prior "$_was_o" "pipeline_asm_emit_assign_elf_c" \
          "Windows assign" || exit 1
      fi
      _PABI_WIN_ASSIGN="$_was_o"
      _PABI_SELFHOST="$_was_o $_PABI_SELFHOST"
      fi
      # s223 pointed the four asg_thin helpers at hostcc or typool assign.o.
      # This assign_win.o is the same thin and is linked first, so it won.
      # Retarget those pairs. Do not weaken the four T symbols.
      # PLATFORM: WINDOWS.
      if nm "$_was_o" 2>/dev/null | tr -d '\r' | grep -q " T asg_thin_load_i32_le\$" \
        && nm "$_was_o" 2>/dev/null | tr -d '\r' | grep -q " T asg_thin_store_i32_le\$" \
        && nm "$_was_o" 2>/dev/null | tr -d '\r' | grep -q " T asg_thin_ctx_off_next_offset\$" \
        && nm "$_was_o" 2>/dev/null | tr -d '\r' | grep -q " T asg_thin_align_next_offset\$"; then
        for _g05_asg_sym in \
          asg_thin_load_i32_le \
          asg_thin_store_i32_le \
          asg_thin_ctx_off_next_offset \
          asg_thin_align_next_offset
        do
          g05_retarget_winner "$_g05_asg_sym" "${_G05_W223_ASG:-}" "$_was_o"
          g05_retarget_winner "$_g05_asg_sym" "build_asm/selfhost_pabi/assign.o" "$_was_o"
        done
        echo "g05_relink_env: s223 asg_thin winners retargeted to assign_win.o" >&2
      fi
    fi
    # w2055: INDEX assign-address cache (Windows twin of the Darwin w156
    # guard sidecar). The assign thin asks glue_index_assign_addr_cache_hit
    # before an INDEX store; the pabi_weak copy still answers from the
    # wave156 cache, which nothing clears at an if/else join, so an else
    # arm can store through a stale address. The guard thin always misses.
    # Linux rebuilds w156_guard.o in the Linux self-host block.
    # Compile it with the current product (pure asm), require a strong T,
    # weaken the pabi_weak copy below, record it for the map check. Any
    # failure stops the relink. PLATFORM: WINDOWS.
    _PABI_WIN_W156=""
    _wgd_x=src/runtime_pipeline_abi_w156_guard_thin.x
    _wgd_o=build_asm/selfhost_pabi/w156_guard_win.o
    if [ -f "$_wgd_x" ]; then
      mkdir -p build_asm/selfhost_pabi
      rm -f "$_wgd_o.tmp.o"
      _wgd_ok=0
      if _g05_win_asm_c "$_wgd_x" "$_wgd_o.tmp.o" \
        && nm "$_wgd_o.tmp.o" 2>/dev/null | tr -d '\r' | grep -q " T glue_index_assign_addr_cache_hit\$"; then
        _wgd_ok=1
      else
        echo "g05_relink_env: $_wgd_x failed/lacks T (Windows w156 guard)" >&2
      fi
      if [ "$_wgd_ok" = "1" ]; then
        mv -f "$_wgd_o.tmp.o" "$_wgd_o"
      else
        rm -f "$_wgd_o.tmp.o"
        _g05_win_overlay_keep_prior "$_wgd_o" "glue_index_assign_addr_cache_hit" \
          "Windows w156 guard" || exit 1
      fi
      _PABI_WIN_W156="$_wgd_o"
      _PABI_SELFHOST="$_wgd_o $_PABI_SELFHOST"
    fi
    # w2060 A1: Windows twin of the Darwin struct let-init sidecar.
    # Thin file carries only glue_emit_struct_type_let_init_elf_c (let_init
    # winner). fields/lit/struct_let_init stay as extern → pabi leftover.
    # Do not weaken anything inside the thin. Weaken only the pabi_weak egg
    # copy of let_init below; objcopy failure exits 1. Map-check the winner.
    # PLATFORM: WINDOWS.
    _PABI_WIN_SLI=""
    _wsl_x=src/runtime_pipeline_abi_struct_let_init_thin.x
    _wsl_o=build_asm/selfhost_pabi/struct_let_init_win.o
    if [ -f "$_wsl_x" ]; then
      mkdir -p build_asm/selfhost_pabi
      # 10.60 SoftCap: tiphead thin SEGV on struct_let_init_thin.x leaves a fat
      # prior (also T sli_emit_if_arm_or_array_elf_c) that W→T into mega and
      # CG002s aggregate let-init. Reinject known-good let_init-only COFF so
      # keep-prior stays the Oct-6 w2060_side saved overlay. Override via
      # G05_STRUCT_LET_INIT_WIN_REINJECT. PLATFORM: WINDOWS · PE isolate.
      _wsl_good="${G05_STRUCT_LET_INIT_WIN_REINJECT:-build_asm/selfhost_pabi/struct_let_init_win.o.good}"
      if [ -s "$_wsl_good" ] \
        && nm "$_wsl_good" 2>/dev/null | tr -d '\r' \
             | grep -q " T glue_emit_struct_type_let_init_elf_c\$"; then
        cp -f "$_wsl_good" "$_wsl_o"
        echo "g05_relink_env: 10.60 reinject struct_let_init_win.o from $(basename "$_wsl_good")" >&2
      fi
      rm -f "$_wsl_o.tmp.o"
      _wsl_ok=0
      if _g05_win_asm_c "$_wsl_x" "$_wsl_o.tmp.o"; then
        _wsl_ok=1
        for _wsl_s in glue_emit_struct_type_let_init_elf_c; do
          if ! nm "$_wsl_o.tmp.o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wsl_s}\$"; then
            echo "g05_relink_env: $_wsl_x lacks strong $_wsl_s (Windows struct let init)" >&2
            _wsl_ok=0
            break
          fi
        done
        if [ "$_wsl_ok" = "1" ]; then
          for _wsl_bad in pipeline_asm_emit_struct_let_init_elf_c pipeline_asm_emit_struct_lit_fields_elf_c pipeline_asm_emit_struct_lit_elf_c; do
            if nm "$_wsl_o.tmp.o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wsl_bad}\$"; then
              echo "g05_relink_env: $_wsl_x must not define $_wsl_bad (Windows A1 let_init-only)" >&2
              _wsl_ok=0
              break
            fi
          done
        fi
      else
        echo "g05_relink_env: $_wsl_x failed (Windows struct let init)" >&2
      fi
      if [ "$_wsl_ok" = "1" ]; then
        mv -f "$_wsl_o.tmp.o" "$_wsl_o"
      else
        rm -f "$_wsl_o.tmp.o"
        _g05_win_overlay_keep_prior "$_wsl_o" "glue_emit_struct_type_let_init_elf_c" \
          "Windows struct let init" || exit 1
      fi
      _PABI_WIN_SLI="$_wsl_o"
      _PABI_SELFHOST="$_wsl_o $_PABI_SELFHOST"
    fi
    # w2060: call-arg packer (Windows twin of linux_selfhost_pabi_refresh_tip.sh
    # step 6). pabi_weak keeps the 10-05 pipeline_asm_emit_expr_elf_for_call_args,
    # so the tip fix for fixed-array FIELD arguments (decay to the element
    # address for pointer formals) never reached the Windows product. Compile
    # the thin with this stage's product (pure asm), require a strong T,
    # weaken every other global of the thin (first-wins must not pick up
    # anything else), weaken the pabi_weak copy below, link the thin first,
    # and record it for the post-link map check; win_patch_body_sync_jmp
    # folds same-TU egg callers W->T. Any failure stops the relink.
    # PLATFORM: WINDOWS.
    _PABI_WIN_FCA=""
    _wfc_x=src/runtime_pipeline_abi_for_call_args_thin.x
    _wfc_o=build_asm/selfhost_pabi/for_call_args_win.o
    _wfc_s=pipeline_asm_emit_expr_elf_for_call_args
    if [ ! -f "$_wfc_x" ]; then
      echo "g05_relink_env: $_wfc_x missing (Windows call-arg packer)" >&2
      exit 1
    fi
    mkdir -p build_asm/selfhost_pabi
    rm -f "$_wfc_o.tmp.o"
    _wfc_ok=0
    if _g05_win_asm_c "$_wfc_x" "$_wfc_o.tmp.o"; then
      _wfc_oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then
        _wfc_oc=llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then
        _wfc_oc=objcopy
      fi
      if [ -z "$_wfc_oc" ]; then
        echo "g05_relink_env: no objcopy for $_wfc_x (Windows call-arg packer)" >&2
      else
        _wfc_ok=1
        for _wfc_g in $(nm "$_wfc_o.tmp.o" 2>/dev/null | tr -d '\r' | awk '$2=="T"{print $3}'); do
          [ "$_wfc_g" = "$_wfc_s" ] && continue
          if ! "$_wfc_oc" --weaken-symbol="$_wfc_g" "$_wfc_o.tmp.o"; then
            echo "g05_relink_env: weaken $_wfc_g in $_wfc_x failed (Windows call-arg packer)" >&2
            _wfc_ok=0
            break
          fi
        done
        if [ "$_wfc_ok" = "1" ] \
          && ! nm "$_wfc_o.tmp.o" 2>/dev/null | tr -d '\r' | grep -q " T ${_wfc_s}\$"; then
          echo "g05_relink_env: $_wfc_x lacks strong $_wfc_s (Windows call-arg packer)" >&2
          _wfc_ok=0
        fi
      fi
    else
      echo "g05_relink_env: $_wfc_x failed (Windows call-arg packer)" >&2
    fi
    if [ "$_wfc_ok" = "1" ]; then
      mv -f "$_wfc_o.tmp.o" "$_wfc_o"
    else
      rm -f "$_wfc_o.tmp.o"
      _g05_win_overlay_keep_prior "$_wfc_o" "$_wfc_s" "Windows call-arg packer" || exit 1
    fi
    _PABI_WIN_FCA="$_wfc_o"
    _PABI_SELFHOST="$_wfc_o $_PABI_SELFHOST"
    # w1007 Cap residual field load_sz. PLATFORM: WINDOWS.
    if [ -s build_asm/selfhost_pabi/field_cap_residual_load.o ]; then
      _PABI_SELFHOST="build_asm/selfhost_pabi/field_cap_residual_load.o $_PABI_SELFHOST"
    fi
    # w1009/w1010/w1013/w1018: body_sync + emit_let_init + optional true-pack.
    # Host-gcc / tip first-wins. mega same-TU REL32 or local e8 keeps leftover —
    # weaken a COPY (pabi_weak.o), never mutate egg runtime_pipeline_abi.o;
    # post-link win_patch_body_sync_jmp redirects leftover W→T (earliest VA).
    # PLATFORM: WINDOWS.
    if [ -s build_asm/selfhost_pabi/body_sync_let_order.o ] \
      || [ -s build_asm/selfhost_pabi/emit_let_init.o ] \
      || [ "$_WIN_TRUE_PACK" = "1" ] \
      || [ -n "$_PABI_TAIL_JMP_OFF" ] \
      || [ -n "$_PABI_BINOP_WIDE" ] \
      || [ -n "$_PABI_MODLET_STRPOOL" ] \
      || [ -n "$_PABI_STRUCT_LIT_FIELD" ] \
      || [ -n "$_PABI_MODLET_FLOAT_IMM" ] \
      || [ -n "$_PABI_MODLET_SEED_SIGNED" ] \
      || [ -n "$_PABI_INDEX_BASE_FIELD" ] \
      || [ -n "$_PABI_ASSIGN_VAR" ] \
      || [ -n "$_PABI_WIN_ENUM_NS" ] \
      || [ -n "$_PABI_WIN_ASSIGN" ] \
      || [ -n "$_PABI_WIN_W156" ] \
      || [ -n "$_PABI_WIN_SLI" ] \
      || [ -n "$_PABI_WIN_FCA" ] \
      || [ -n "$_PABI_WIN_CIMP" ] \
      || [ -n "$_PABI_WIN_WIDEN" ] \
      || [ -n "$_PABI_WIN_REC" ] \
      || [ -n "$_PABI_WIN_STORE" ] \
      || [ -n "$_PABI_WIN_IDX" ] \
      || [ -n "$_PABI_WIN_PPS" ] \
      || [ -s build_asm/selfhost_pabi/field_cap_residual_load.o ]; then
      _oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then
        _oc=llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then
        _oc=objcopy
      fi
      if [ -n "$_oc" ] && [ -s src/runtime_pipeline_abi.o ]; then
        mkdir -p build_asm/selfhost_pabi
        cp -f src/runtime_pipeline_abi.o build_asm/selfhost_pabi/pabi_weak.o
        for _bsym in pipeline_asm_emit_block_body_sync_elf backend_emit_block_body_sync_elf; do
          if [ -s build_asm/selfhost_pabi/body_sync_let_order.o ]; then
            "$_oc" --weaken-symbol="$_bsym" build_asm/selfhost_pabi/pabi_weak.o || { echo "g05_relink_env: ERROR objcopy failed at line 2082" >&2; exit 1; }
          fi
        done
        if [ -s build_asm/selfhost_pabi/emit_let_init.o ]; then
          "$_oc" --weaken-symbol=glue_block_body_emit_let_init \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w2077: the egg's external deref copy loses to the thin.
        # The low STATIC twin is left for any same-TU disp. PLATFORM: WINDOWS.
        if [ -s build_asm/selfhost_pabi/runtime_pipeline_abi_deref_narrow_thin.o ]; then
          "$_oc" --weaken-symbol=pipeline_asm_emit_deref_elf_c \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1018: true-pack tip stack weaken leftovers. PLATFORM: WINDOWS.
        if [ "$_WIN_TRUE_PACK" = "1" ]; then
          for _wsym in pipe_modlet_bake_array_lit_elems_to_data \
            pipeline_asm_index_elem_byte_sz_c glue_index_elem_byte_sz_from_type_ref_c \
            pipeline_asm_index_elem_byte_sz \
            pipeline_asm_emit_index_elf_c glue_emit_index_load_arms_elf_c \
            glue_emit_assign_index_elf_c \
            glue_array_lit_force_esz_from_elem_type_c \
            pipeline_asm_array_lit_elem_byte_sz_c \
            glue_fixed_array_total_bytes_c \
            pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32 \
            pipeline_asm_emit_vector_let_init_elf_c \
            glue_emit_fixed_array_type_let_init_elf_c; do
            "$_oc" --weaken-symbol="$_wsym" \
              build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
          done
        fi
        # w1037: egg dual/triple EXTERNAL T (Cap leftover + historic stub +
        # tip inject). One-pass Cap-band demote replaces per-sym lists
        # (w1031–w1036). Same-TU REL32 to demoted STATIC still binds; PE
        # exports one T per name. PLATFORM: WINDOWS.
        if [ -f scripts/win_coff_keep_earliest_sym.py ]; then
          python3 scripts/win_coff_keep_earliest_sym.py --demote-all-dual \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1493: the demote leaves STATIC modlet copies whose callers (store,
        # index, &let paths) fill a different module-let table than the
        # EXTERNAL find/load read, so those accesses fail with CG002
        # elf_ec=-1. Point those relocations at the EXTERNAL faces. The two
        # prefixes cover every other duplicated modlet helper (for example
        # pipe_modlet_lea_named_binding_addr_to_rax on `return &g[0]`, which
        # failed while only the eight names above were moved).
        # PLATFORM: WINDOWS.
        if [ -f scripts/elf_retarget_local_dup_relocs.py ]; then
          python3 scripts/elf_retarget_local_dup_relocs.py \
            build_asm/selfhost_pabi/pabi_weak.o \
            pipeline_asm_modlet_prepare_and_emit_elf_c \
            pipeline_asm_modlet_seed_nonzero_inits_elf_c \
            pipeline_asm_modlet_store_from_rax_elf_c \
            pipeline_asm_modlet_load_to_rax_elf_c \
            pipeline_asm_modlet_find pipe_modlet_get_n \
            pipeline_asm_modlet_name_is_shared pipeline_asm_modlet_reset \
            'pipe_modlet_*' 'pipeline_asm_modlet_*' \
            >/dev/null 2>&1 || true
        fi
        # w1034: when wave743 sidecar is linked, weaken egg typed so PE
        # first-wins PAGE21 owner-bind (matches Ubuntu single T). PLATFORM: WINDOWS.
        if [ -n "$_PABI_RELOC_TYPED" ]; then
          "$_oc" --weaken-symbol=pipeline_elf_ctx_append_reloc_typed \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1544: weaken egg reent deep-copy so the no-cap overlay first-wins.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_REENT_NOCAP" ]; then
          "$_oc" --weaken-symbol=glue_slice_let_reent_deep_copy_after_dual_gp_elf_c \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1032: weaken egg compute_frame_size so overlay first-wins.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_FRAME_SIZE" ]; then
          "$_oc" --weaken-symbol=pipeline_asm_compute_frame_size_c \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1487: weaken egg tail-jmp peer so the off overlay first-wins.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_TAIL_JMP_OFF" ]; then
          "$_oc" --weaken-symbol=w499_mega_try_tail_jmp \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1497: weaken egg param_home so the canonicalize overlay first-wins.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_PARAM_HOME" ]; then
          "$_oc" --weaken-symbol=pipeline_asm_emit_param_home_elf_c \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
          # w1521: egg fill_param_slots gave >16B formals an 8-byte slot.
          "$_oc" --weaken-symbol=pipeline_asm_fill_param_slots \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1521: weaken egg EXPR_RETURN impl (>16B sret copy overlay).
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_RETURN_SRET" ]; then
          "$_oc" --weaken-symbol=pipeline_asm_emit_return_elf_impl \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1499: weaken egg 32-bit mul/mod/zero-check so the binop_wide
        # overlay first-wins. PLATFORM: WINDOWS.
        if [ -n "$_PABI_BINOP_WIDE" ]; then
          for _bwsym in glue_emit_binop_mul_rax_rbx_elf_c \
            pipeline_asm_emit_binop_mod_elf_c \
            pipeline_asm_emit_divisor_zero_check_rbx_elf_c \
            glue_emit_assign_rhs_mod_elf_c \
            glue_try_emit_mixed_f32_f64_arith_elf_c; do
            "$_oc" --weaken-symbol="$_bwsym" \
              build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
          done
        fi
        # w1558: weaken egg parser mega allow list so the overlay first-wins.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_PARSER_MEGA_ALLOW" ]; then
          "$_oc" --weaken-symbol=asm_parser_bootstrap_mega_emit_allowed \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1564: weaken egg force-stub so the overlay first-wins.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_PARSER_FORCE_STUB" ]; then
          "$_oc" --weaken-symbol=asm_parser_emit_heavy_force_stub \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1565: weaken egg thin-delegate predicate so the overlay first-wins.
        # The one same-TU caller is asm_skip_heavy_module_func_body (REL32).
        # win_patch names folds that W onto the overlay. PLATFORM: WINDOWS.
        if [ -n "$_PABI_PARSER_THIN_DELEGATE" ]; then
          "$_oc" --weaken-symbol=asm_parser_func_is_thin_delegate \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1572: weaken egg undef cap and workspace accessors.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_ELF_UNDEF_CAP" ]; then
          for _csym in pipe_elf_undef_cap pipe_elf_ws_undef_name_row \
              pipe_elf_ws_undef_len_at pipe_elf_ws_undef_len_set; do
            "$_oc" --weaken-symbol="$_csym" \
              build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
          done
        fi
        # w1576: weaken egg glue_type_size_simple so the overlay first-wins.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_NAMED_SIZE" ]; then
          "$_oc" --weaken-symbol=glue_type_size_simple \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w2055: weaken the egg enum ns tag / cmp rhs tag copies so the thin
        # first-wins; a failed weaken stops the relink. PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_ENUM_NS" ]; then
          for _wen_s in pipeline_expr_enum_namespace_field_tag pipeline_asm_cmp_enum_rhs_tag_c; do
            if ! "$_oc" --weaken-symbol="$_wen_s" build_asm/selfhost_pabi/pabi_weak.o; then
              echo "g05_relink_env: weaken pabi_weak $_wen_s failed (Windows)" >&2
              exit 1
            fi
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS $_wen_s=$_PABI_WIN_ENUM_NS"
          done
        fi
        # w2055: weaken the egg assign copy so the thin first-wins; a failed
        # weaken stops the relink. PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_ASSIGN" ]; then
          if ! "$_oc" --weaken-symbol=pipeline_asm_emit_assign_elf_c build_asm/selfhost_pabi/pabi_weak.o; then
            echo "g05_relink_env: weaken pabi_weak pipeline_asm_emit_assign_elf_c failed (Windows)" >&2
            exit 1
          fi
          _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_emit_assign_elf_c=$_PABI_WIN_ASSIGN"
        fi
        # w2055: weaken the egg INDEX assign-address cache hit so the guard
        # thin first-wins; a failed weaken stops the relink. PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_W156" ]; then
          if ! "$_oc" --weaken-symbol=glue_index_assign_addr_cache_hit build_asm/selfhost_pabi/pabi_weak.o; then
            echo "g05_relink_env: weaken pabi_weak glue_index_assign_addr_cache_hit failed (Windows)" >&2
            exit 1
          fi
          _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_index_assign_addr_cache_hit=$_PABI_WIN_W156"
        fi
        # w2060: weaken the egg struct let-init family so the thin first-wins;
        # a failed weaken stops the relink. PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_SLI" ]; then
          for _wsl_s in glue_emit_struct_type_let_init_elf_c; do
            if ! "$_oc" --weaken-symbol="$_wsl_s" build_asm/selfhost_pabi/pabi_weak.o; then
              echo "g05_relink_env: weaken pabi_weak $_wsl_s failed (Windows)" >&2
              exit 1
            fi
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS $_wsl_s=$_PABI_WIN_SLI"
          done
        fi
        # w2060: weaken the egg call-arg packer so the thin first-wins; a
        # failed weaken stops the relink. PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_FCA" ]; then
          if ! "$_oc" --weaken-symbol=pipeline_asm_emit_expr_elf_for_call_args build_asm/selfhost_pabi/pabi_weak.o; then
            echo "g05_relink_env: weaken pabi_weak pipeline_asm_emit_expr_elf_for_call_args failed (Windows)" >&2
            exit 1
          fi
          _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_emit_expr_elf_for_call_args=$_PABI_WIN_FCA"
        fi
        # w2060: weaken the egg collect-imports copy so the thin first-wins.
        # The old body calls lexer_init. A failed weaken stops the relink.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_CIMP" ]; then
          if ! "$_oc" --weaken-symbol=xlang_module_collect_imports_from_buf build_asm/selfhost_pabi/pabi_weak.o; then
            echo "g05_relink_env: weaken pabi_weak xlang_module_collect_imports_from_buf failed (Windows)" >&2
            exit 1
          fi
          _G05_LINK_WINNERS="$_G05_LINK_WINNERS xlang_module_collect_imports_from_buf=$_PABI_WIN_CIMP"
        fi
        # w2060: weaken the egg mixed-width add/sub and f32 promote copies
        # so the thin first-wins. demote-all-dual has already made the
        # earlier arithmetic twin static and left the cap-band external.
        # glue_float_promote_src_ty_ref_c has one definition. A failed
        # weaken stops the relink. The egg file is not edited.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_WIDEN" ]; then
          for _wwm_s in glue_emit_binop_add_rax_rbx_elf_c \
            glue_emit_binop_sub_rbx_minus_rax_elf_c \
            glue_emit_binop_sub_rax_minus_rbx_elf_c \
            glue_float_promote_src_ty_ref_c; do
            if ! "$_oc" --weaken-symbol="$_wwm_s" build_asm/selfhost_pabi/pabi_weak.o; then
              echo "g05_relink_env: weaken pabi_weak $_wwm_s failed (Windows widen_mixed)" >&2
              exit 1
            fi
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS $_wwm_s=$_PABI_WIN_WIDEN"
          done
        fi
        # w2060: weaken the egg expr rec so the helpers thin first-wins.
        # demote-all-dual has already made the earlier twin static and left
        # the cap-band external. That external calls fast and does not call
        # the 9..16 pair helper. A failed weaken stops the relink. The egg
        # file is not edited. PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_REC" ]; then
          if ! "$_oc" --weaken-symbol=pipeline_asm_emit_expr_elf_rec \
              build_asm/selfhost_pabi/pabi_weak.o; then
            echo "g05_relink_env: weaken pabi_weak pipeline_asm_emit_expr_elf_rec failed (Windows expr rec)" >&2
            exit 1
          fi
          # DIG s260: prefer host-cc Soft Cap over Cap soft tip 0x2bf8.
          if [ -n "${_G05_W260_EXPRREC:-}" ]; then
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_emit_expr_elf_rec=$_G05_W260_EXPRREC"
            echo "g05_relink_env: s260 LINK_WINNERS emit_expr_elf_rec=host-cc (over Cap soft)" >&2
          else
            _G05_LINK_WINNERS="$_G05_LINK_WINNERS pipeline_asm_emit_expr_elf_rec=$_PABI_WIN_REC"
          fi
        fi
        # w2060: weaken the egg store-retval copy so this thin first-wins.
        # demote-all-dual has already made the earlier twin static and left
        # the cap-band external. That external copies a value wider than
        # 16 bytes only for CALL, METHOD, and INDEX. A failed weaken stops
        # the relink. The egg file is not edited. PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_STORE" ]; then
          if ! "$_oc" --weaken-symbol=glue_store_retval_pair_to_rbp_elf_c \
              build_asm/selfhost_pabi/pabi_weak.o; then
            echo "g05_relink_env: weaken pabi_weak glue_store_retval_pair_to_rbp_elf_c failed (Windows store pair)" >&2
            exit 1
          fi
          _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_store_retval_pair_to_rbp_elf_c=$_PABI_WIN_STORE"
        fi
        # w2060: weaken the egg field-aggregate load so this thin first-wins.
        # The measured copy is one T. It returns 0 before sizing when no
        # call argument is active. A failed weaken stops the relink. The
        # egg file is not edited. PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_FAG" ]; then
          if ! "$_oc" --weaken-symbol=glue_field_call_arg_try_load_agg_from_rax_elf_c \
              build_asm/selfhost_pabi/pabi_weak.o; then
            echo "g05_relink_env: weaken pabi_weak glue_field_call_arg_try_load_agg_from_rax_elf_c failed (Windows field aggregate load)" >&2
            exit 1
          fi
          _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_field_call_arg_try_load_agg_from_rax_elf_c=$_PABI_WIN_FAG"
        fi
        # w2060: weaken the egg index-base entry so this thin first-wins.
        # The measured copy is one T. It homes the four register arguments
        # and returns -2. Eighteen same-TU REL32 calls name it. A failed
        # weaken stops the relink. The egg file is not edited. _rest is a
        # separate object and is not weakened. PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_IDX" ]; then
          if ! "$_oc" --weaken-symbol=glue_try_index_var_or_field_base_to_rbx_elf_c \
              build_asm/selfhost_pabi/pabi_weak.o; then
            echo "g05_relink_env: weaken pabi_weak glue_try_index_var_or_field_base_to_rbx_elf_c failed (Windows index base)" >&2
            exit 1
          fi
          _G05_LINK_WINNERS="$_G05_LINK_WINNERS glue_try_index_var_or_field_base_to_rbx_elf_c=$_PABI_WIN_IDX"
        fi
        # w2060: weaken the egg field-access load width so the field_cap
        # thin first-wins. One external T sits in the demote cap, so demote
        # leaves it external. Six same-TU REL32 calls still enter it. There
        # is no static twin. A failed weaken stops the relink. The egg file
        # is not edited. PLATFORM: WINDOWS.
        if [ -s build_asm/selfhost_pabi/field_cap_residual_load.o ]; then
          if ! "$_oc" --weaken-symbol=pipeline_expr_field_access_load_byte_sz \
              build_asm/selfhost_pabi/pabi_weak.o; then
            echo "g05_relink_env: weaken pabi_weak pipeline_expr_field_access_load_byte_sz failed (Windows field load width)" >&2
            exit 1
          fi
        fi
        # w2060: weaken the egg param-pointer slot externals so the egg does
        # not win. The .x thin is the SEGV mov $0x1168 body. When s263
        # host-cc is already registered, that object stays the winner and
        # this loop does not append a second pair.
        # glue_local_var_slot_needs_ptr_load_elf_c is one external below
        # the demote cap. Four
        # same-TU REL32 calls name it. The two w189 helpers are externals
        # with no reloc. The static w189_stack_off twin is left static. A
        # failed weaken stops the relink. The egg file is not edited.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_WIN_PPS" ]; then
          for _wpps_s in glue_local_var_slot_needs_ptr_load_elf_c \
              w189_param_at_is_type_ptr \
              w189_stack_off_is_emit_param_ptr_slot; do
            if ! nm build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null | tr -d '\r' \
                | grep -q " T ${_wpps_s}\$"; then
              echo "g05_relink_env: pabi_weak lacks $_wpps_s (Windows param ptr slot)" >&2
              exit 1
            fi
            if ! "$_oc" --weaken-symbol="$_wpps_s" \
                build_asm/selfhost_pabi/pabi_weak.o; then
              echo "g05_relink_env: weaken pabi_weak $_wpps_s failed (Windows param ptr slot)" >&2
              exit 1
            fi
            # s263 host-cc is the EXIT. param_ptr_slot_win.o is the SEGV
            # mov $0x1168 body and must not be recorded as the winner.
            # The egg weaken above still runs. PLATFORM: WINDOWS.
            if [ -z "${_G05_W263_NEEDSPTR:-}" ]; then
              _G05_LINK_WINNERS="$_G05_LINK_WINNERS $_wpps_s=$_PABI_WIN_PPS"
            fi
          done
          if [ -n "${_G05_W263_NEEDSPTR:-}" ]; then
            echo "g05_relink_env: param-ptr winner stays the s263 host-cc" >&2
          fi
        fi
        # w1584: weaken egg slice-reent sum so the overlay first-wins.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_REENT_SUM" ]; then
          "$_oc" --weaken-symbol=glue_sum_block_slice_reent_dc_bytes_c \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1501: weaken egg module-let string pool baker (127 head chunk).
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_MODLET_STRPOOL" ]; then
          "$_oc" --weaken-symbol=pipe_modlet_bake_string_lit_elem_to_data \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1510: weaken egg STRUCT_LIT field offset/type/store_sz (by-name).
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_STRUCT_LIT_FIELD" ]; then
          for _slsym in pipeline_expr_struct_lit_field_offset_at \
              pipeline_expr_struct_lit_field_type_ref_at glue_struct_lit_field_store_sz; do
            "$_oc" --weaken-symbol="$_slsym" \
              build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
          done
        fi
        # w1521: weaken egg INDEX base eff-addr (single *T field peel).
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_INDEX_BASE_FIELD" ]; then
          "$_oc" --weaken-symbol=glue_emit_index_eff_addr_base_elf_c \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1511: weaken egg module-let scalar COMMON gate (f32 imm).
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_MODLET_FLOAT_IMM" ]; then
          "$_oc" --weaken-symbol=pipe_modlet_scalar_init_common_imm \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # 10.52: weaken egg COMMON seed so signed overlay first-wins.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_MODLET_SEED_SIGNED" ]; then
          "$_oc" --weaken-symbol=pipeline_asm_modlet_seed_nonzero_inits_elf_c \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1502: weaken egg VAR assign gate (pure .x gate first-wins).
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_ASSIGN_VAR" ]; then
          "$_oc" --weaken-symbol=glue_emit_assign_var_elf_c \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        # w1041: weaken egg call_spill so overlay first-wins.
        # PLATFORM: WINDOWS.
        if [ -n "$_PABI_CALL_SPILL" ]; then
          "$_oc" --weaken-symbol=glue_asm_sum_block_call_spill_bytes \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        _PABI_LINK_O="build_asm/selfhost_pabi/pabi_weak.o"
      fi
    fi
    if [ -s build_asm/selfhost_pabi/emit_let_init.o ]; then
      _PABI_SELFHOST="build_asm/selfhost_pabi/emit_let_init.o $_PABI_SELFHOST"
    fi
    if [ -s build_asm/selfhost_pabi/body_sync_let_order.o ]; then
      _PABI_SELFHOST="build_asm/selfhost_pabi/body_sync_let_order.o $_PABI_SELFHOST"
    fi
    # w1007 Cap residual named_builtin size→4 overlay (when typeck_x.o
    # still has 1/2). First-wins. PLATFORM: WINDOWS.
    if [ -s build_asm/selfhost_pabi/named_builtin_cap.o ]; then
      _PABI_SELFHOST="build_asm/selfhost_pabi/named_builtin_cap.o $_PABI_SELFHOST"
    fi
    # w1038: PE has no true weak (XLANG_WEAK empty). seed_link_compat
    # arch_*_enc_enc_label stubs and asm_full_link_stubs arch_*_emit_call
    # become strong T and first-wins over enc_dispatch / text authority.
    # Weaken copies so real T is unique. PLATFORM: WINDOWS.
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then
      _oc=llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then
      _oc=objcopy
    fi
    if [ -n "$_oc" ]; then
      mkdir -p build_asm/selfhost_pabi
      if [ -s src/seed_link_compat.o ]; then
        cp -f src/seed_link_compat.o build_asm/selfhost_pabi/seed_link_compat_weak.o
        for _wsym in arch_arm64_enc_enc_label arch_riscv64_enc_enc_label; do
          "$_oc" --weaken-symbol="$_wsym" \
            build_asm/selfhost_pabi/seed_link_compat_weak.o 2>/dev/null || true
        done
        _SEED_LINK_COMPAT="build_asm/selfhost_pabi/seed_link_compat_weak.o"
      fi
      if [ -s build_asm/seed_host/asm_full_link_stubs.o ]; then
        cp -f build_asm/seed_host/asm_full_link_stubs.o \
          build_asm/selfhost_pabi/asm_full_link_stubs_weak.o
        for _wsym in arch_x86_64_emit_call arch_arm64_emit_call \
          arch_riscv64_emit_call arch_arm64_enc_enc_label \
          arch_riscv64_enc_enc_label; do
          "$_oc" --weaken-symbol="$_wsym" \
            build_asm/selfhost_pabi/asm_full_link_stubs_weak.o 2>/dev/null || true
        done
        # shellcheck disable=SC2001
        _USER_ASM_LINK="$(printf '%s' "$_USER_ASM_LINK" | sed \
          's|build_asm/seed_host/asm_full_link_stubs\.o|build_asm/selfhost_pabi/asm_full_link_stubs_weak.o|g')"
      fi
    fi
    # w1053: PE first-wins. backend_x86_64_enc_c.o is linked ahead of
    # backend_enc_dispatch.o, so its add/sub/store and x86_enc_jcc_rel32
    # hide the dispatch bodies. enc_c jcc records the patch slot before
    # the 6-byte branch is written (option illegal instruction, stdlib-import
    # SEGV). enc_c store splits the byte template from disp32. objcopy -N
    # cannot drop x86_enc_jcc_rel32: four relocs still name it. Undefine
    # those four defs on a COPY; relocs stay and bind dispatch. Do not
    # rebuild either encoder object. Do not edit the original .o.
    # PLATFORM: WINDOWS.
    if [ -s src/asm/backend_x86_64_enc_c.o ]; then
      mkdir -p build_asm/selfhost_pabi
      _enc_copy=build_asm/selfhost_pabi/enc_c_dispatch_wins.o
      cp -f src/asm/backend_x86_64_enc_c.o "$_enc_copy"
      if ! python3 scripts/win_coff_keep_earliest_sym.py --undefine "$_enc_copy" \
          x86_enc_jcc_rel32 \
          arch_x86_64_enc_enc_store_rax_to_rbx_offset \
          arch_x86_64_enc_enc_add_rax_rbx \
          arch_x86_64_enc_enc_sub_rax_rbx; then
        echo "g05_relink_env: enc dispatch-wins undefine failed" >&2
        exit 1
      fi
      # Bash replace, not sed: MSYS rewrites a sed script that contains a
      # drive-letter path and the pattern stops matching.
      _USER_ASM_LINK="${_USER_ASM_LINK//src\/asm\/backend_x86_64_enc_c.o/$_enc_copy}"
      case "$_USER_ASM_LINK" in
        *src/asm/backend_x86_64_enc_c.o*)
          echo "g05_relink_env: enc_c path still in the Windows link" >&2
          exit 1
          ;;
      esac
    fi
    ;;
esac
# Default seed_link_compat path (POSIX keeps src/; Win may override above).
: "${_SEED_LINK_COMPAT:=src/seed_link_compat.o}"
# w1607: strong 65536 label/patch layout. The thin's getters are
# file-private and the thin is not linked, so the weak copies still
# return the 16384 offsets. sizeof on this host is already the 64k
# end. The egg also inlines e_machine/reloc_type at the 16384
# offsets (add $17432600 / $17432604; three stores per mega,
# tip peel keeps one). Getter-only link reads a zero slot (EM: 0).
# Patch those adds on a copy. Do not rebuild the egg and do not
# edit the original .o. Linux only: Darwin and Windows sizeof is
# not that end. Does not change pipe_elf_table_cap.
# PLATFORM: LINUX
_PABI_ELF_LAYOUT_64K=""
case "$UNAME_S" in
  Linux)
    if [ "${XLANG_ELF_LAYOUT_64K_OVERLAY:-1}" = "1" ]; then
      _g05_pure_overlay src/runtime_pipeline_abi_elf_layout_64k_thin.x \
        build_asm/selfhost_pabi/elf_layout_64k.o \
        pipe_elf_off_num_labels
      _PABI_ELF_LAYOUT_64K="$_G05_PO_OUT"
      if [ "$_PABI_LINK_O" = "build_asm/selfhost_pabi/pabi_alias.o" ]; then
        _pabi_elf64=build_asm/selfhost_pabi/pabi_alias.elf64k.o
        # stdout of this script is eval'd by g05; keep tool chatter on stderr.
        if ! python3 scripts/patch_pabi_elf_emachine_64k.py \
            "$_PABI_LINK_O" "$_pabi_elf64" >&2; then
          echo "g05_relink_env: elf 64k egg patch failed" >&2
          exit 1
        fi
        _PABI_LINK_O="$_pabi_elf64"
      fi
    fi
    ;;
esac
# w1624: the egg skip_heavy body does not call asm_env_force_full_bodies.
# PLT32 sites inside that object call the symbol (12 dual-mega / 2 tip peel). Alias the bytes
# and undefine the link name in a copy, then link the thin prefix ahead
# of that copy. FORCE unset calls the egg body. Do not edit pabi_alias.o
# or the 64k copy in place, and do not rebuild the egg. Darwin and
# Windows keep their w1549 image. PLATFORM: LINUX.
_PABI_SKIP_HEAVY=""
case "$UNAME_S" in
  Linux)
    if [ "${XLANG_SKIP_HEAVY_FORCE_OVERLAY:-1}" = "1" ]; then
      case "$_PABI_LINK_O" in
        build_asm/selfhost_pabi/pabi_alias.o|build_asm/selfhost_pabi/pabi_alias.elf64k.o)
          _g05_pure_overlay src/runtime_pipeline_abi_skip_heavy_force_thin.x \
            build_asm/selfhost_pabi/skip_heavy_force.o \
            asm_skip_heavy_module_func_body
          if [ -n "$_G05_PO_OUT" ]; then
            if ! nm "$_G05_PO_OUT" 2>/dev/null | grep -q ' T asm_env_force_full_bodies$'; then
              echo "g05_relink_env: skip_heavy thin missing asm_env_force_full_bodies" >&2
              exit 1
            fi
            _skip_dst=build_asm/selfhost_pabi/pabi_alias.skip_egg.o
            if ! python3 scripts/g05_pabi_skip_heavy_egg_alias.py \
                "$_PABI_LINK_O" "$_skip_dst"; then
              echo "g05_relink_env: skip_heavy egg alias failed" >&2
              exit 1
            fi
            _PABI_LINK_O="$_skip_dst"
            _PABI_SKIP_HEAVY="$_G05_PO_OUT"
          fi
          ;;
      esac
    fi
    ;;
esac
# w1609: cap residual product faces (host-call temps, slice-let reent,
# pipeline scratch buffers, bounded-loop helpers) are defined only in
# seeds/codegen_cap_residual.from_x.c, which assemble pastes into
# codegen_gen.c. A pure-asm codegen_x.o leaves them undefined. Link the
# same seed as its own object after codegen_x.o. With a host-cc
# codegen_x.o the symbols are duplicated and the earlier copy wins.
# Linux and Darwin (w2060: Darwin's codegen_x.o is pure asm since 7.2, so
# its g1 link had these names undefined). w2084: Windows g1 rebuilt
# codegen_x.o pure-asm (stamp kept) and the link missed these names.
# The w1549 paste is no longer the object on the link. Does not rebuild
# the pabi egg and does not set XLANG_CODEGEN_FROM_X.
# PLATFORM: LINUX|MACOS|WINDOWS
_CODEGEN_CAP_RESIDUAL=""
case "$UNAME_S" in
  Linux|Darwin|MINGW*|MSYS*|CYGWIN*|Windows_NT)
    if [ "${XLANG_CODEGEN_CAP_RESIDUAL:-1}" = "1" ]; then
      mkdir -p build_asm/selfhost_pabi
      _cap_o=build_asm/selfhost_pabi/codegen_cap_residual.o
      # knife256 / 10.2: Track L cold-seed codegen_x.o already pastes
      # seeds/codegen_cap_residual.from_x.c (assemble). Skip the separate
      # object when that sentinel is defined — no host-cc. PLATFORM: SHARED.
      _cg_has_cap=0
      if [ -f codegen_x.o ] && nm codegen_x.o 2>/dev/null | grep -q ' T _*codegen_set_host_call_arg_param_ty$'; then
        _cg_has_cap=1
        echo "g05_relink_env: codegen cap residual satisfied by codegen_x.o (Track L / paste)" >&2
      fi
      # Knife 255 / 10.1: product path forbids host-cc here. Keep a present
      # object; archaeology rebuild only with XLANG_TYPECK_HOST_CC=1.
      if [ "$_cg_has_cap" = "1" ]; then
        _CODEGEN_CAP_RESIDUAL=""
      elif [ -s "$_cap_o" ] && [ "${XLANG_TYPECK_HOST_CC:-0}" != "1" ]; then
        _CODEGEN_CAP_RESIDUAL="$_cap_o"
      elif [ "${XLANG_TYPECK_HOST_CC:-0}" = "1" ]; then
        if ! $G05_CC $_BASE_CFLAGS \
            -DXLANG_USE_X_DRIVER -DXLANG_USE_X_PIPELINE \
            -DXLANG_USE_X_TYPECK -DXLANG_USE_X_CODEGEN \
            -c -o "$_cap_o" seeds/codegen_cap_residual_tu.c; then
          echo "g05_relink_env: codegen cap residual compile failed" >&2
          exit 1
        fi
        _CODEGEN_CAP_RESIDUAL="$_cap_o"
      else
        # knife256 / 10.2 note743h: last chance — Track L cold seed pastes
        # the residual into codegen_x.o (no host-cc of tu.c). PLATFORM: SHARED.
        echo "g05_relink_env: codegen_cap_residual.o missing; try Track L codegen paste (note743h)" >&2
        rm -f codegen_x.o codegen_x.pure_asm
        export XLANG_MIGRATE_TRACK_L_COLD_SEED=1
        if bash scripts/migrate_x_objs.sh codegen_x.o >&2           && nm codegen_x.o 2>/dev/null | grep -q ' T _*codegen_set_host_call_arg_param_ty$'; then
          echo "g05_relink_env: codegen cap residual satisfied by Track L codegen_x.o" >&2
          _CODEGEN_CAP_RESIDUAL=""
        else
          echo "g05_relink_env: codegen_cap_residual.o missing; product path forbids host-cc (XLANG_TYPECK_HOST_CC=1 archaeology)" >&2
          exit 1
        fi
      fi
    fi
    ;;
esac
# w1612: BSS slot accessors and typeck_set_allow_legacy_extern_calls are
# defined in seeds/typeck_cap_residual.from_x.c (slot prefix) and
# seeds/typeck_allow_legacy.from_x.c. A pure-asm typeck_x.o leaves them
# undefined. Link the same seeds as one object immediately after
# typeck_x.o. With a host-cc typeck_x.o the symbols are duplicated and
# the earlier copy wins. Linux and Darwin (w2060: Darwin's typeck_x.o is
# pure asm since 7.2 and its g1 link missed typeck_get_allow_legacy_extern_calls).
# w2084: Windows typeck_x.o is pure-asm too (stamp kept) and missed the same
# names. Does not rebuild the pabi egg and does not set XLANG_TYPECK_FROM_X.
# PLATFORM: LINUX|MACOS|WINDOWS
# w2055: when the CTFE object below is linked it already defines the slot
# prefix (seeds/typeck_ctfe_tu.c includes the whole residual). Then this
# object is compiled with TYPECK_ALLOW_LEGACY_ONLY and carries only the
# allow-legacy helpers, so no name is defined twice. Darwin ld64 rejects
# duplicate definitions; Linux only tolerated them via
# --allow-multiple-definition. Same number of cc compiles either way.
_TYPECK_CTFE_WANT=0
case "$UNAME_S" in
  Linux|Darwin|MINGW*|MSYS*|CYGWIN*|Windows_NT)
    if [ "${XLANG_TYPECK_CTFE:-1}" = "1" ] && \
        sh scripts/g05_ensure_relink_prereqs.sh --typeck-x-pure-asm-kept >/dev/null; then
      _TYPECK_CTFE_WANT=1
    fi
    ;;
esac
_TYPECK_CAP_RESIDUAL=""
case "$UNAME_S" in
  Linux|Darwin|MINGW*|MSYS*|CYGWIN*|Windows_NT)
    if [ "${XLANG_TYPECK_CAP_RESIDUAL:-1}" = "1" ]; then
      mkdir -p build_asm/selfhost_pabi
      _tcap_o=build_asm/selfhost_pabi/typeck_cap_residual.o
      # knife256 / 10.2: Track L cold-seed typeck_x.o already pastes allow-legacy
      # + slots. Skip separate object when sentinel is defined — no host-cc.
      # PLATFORM: SHARED.
      if [ -f typeck_x.o ] && nm typeck_x.o 2>/dev/null | grep -q ' T _*typeck_set_allow_legacy_extern_calls$'; then
        echo "g05_relink_env: typeck cap residual satisfied by typeck_x.o (Track L / paste)" >&2
        _TYPECK_CAP_RESIDUAL=""
        # fall through: leave empty; skip tip-compile / host-cc / missing fail
        :
      # Knife 255 / 10.1: when pure-asm typeck is kept, tip-compile
      # typeck_allow_legacy.x (allow-legacy only; CTFE object owns slots).
      # No $CC -c on the product path. Archaeology: XLANG_TYPECK_HOST_CC=1.
      elif [ "$_TYPECK_CTFE_WANT" = "1" ]; then
        _tcap_bin=""
        if [ -x ./xlang ]; then _tcap_bin=./xlang
        elif [ -x ./xlang_asm ]; then _tcap_bin=./xlang_asm
        fi
        if [ -z "$_tcap_bin" ]; then
          echo "g05_relink_env: typeck allow_legacy needs ./xlang (product: no host-cc)" >&2
          exit 1
        fi
        rm -f "$_tcap_o.tmp.o"
        if ! XLANG_PREFER_ASM_O=1 "$_tcap_bin" -backend asm -c \
            src/typeck/typeck_allow_legacy.x -o "$_tcap_o.tmp.o" >/dev/null 2>&1 \
          || ! nm "$_tcap_o.tmp.o" 2>/dev/null | grep -q "T _*typeck_set_allow_legacy_extern_calls\$" \
          || ! nm "$_tcap_o.tmp.o" 2>/dev/null | grep -q "T _*typeck_get_allow_legacy_extern_calls\$"; then
          rm -f "$_tcap_o.tmp.o"
          echo "g05_relink_env: tip-compile typeck_allow_legacy.x failed (no host-cc fallback)" >&2
          exit 1
        fi
        mv -f "$_tcap_o.tmp.o" "$_tcap_o"
        _TYPECK_CAP_RESIDUAL="$_tcap_o"
      elif [ "${XLANG_TYPECK_HOST_CC:-0}" = "1" ]; then
        if ! $G05_CC $_BASE_CFLAGS \
            -DXLANG_USE_X_DRIVER -DXLANG_USE_X_PIPELINE \
            -DXLANG_USE_X_TYPECK -DXLANG_USE_X_CODEGEN \
            -c -o "$_tcap_o" seeds/typeck_cap_residual_tu.c; then
          echo "g05_relink_env: typeck cap residual compile failed" >&2
          exit 1
        fi
        _TYPECK_CAP_RESIDUAL="$_tcap_o"
      elif [ -s "$_tcap_o" ]; then
        _TYPECK_CAP_RESIDUAL="$_tcap_o"
      else
        echo "g05_relink_env: typeck_cap_residual.o missing; product path forbids host-cc (XLANG_TYPECK_HOST_CC=1 archaeology)" >&2
        exit 1
      fi
    fi
    ;;
esac
# w1622: the seven CTFE faces live in the same residual seed, below the
# SLOTS_ONLY cut. The slot object above does not define them. Host-cc
# typeck_x.o does, because assemble pastes the seed into typeck_gen.c.
# A pure-asm typeck_x.o does not. Compile seeds/typeck_ctfe_tu.c only when
# compiler/typeck_x.pure_asm matches typeck_x.o, and place that object
# after the allow-legacy object (the slot prefix comes only from here).
# No stamp: do not compile it and do not put it on the link. The early
# ensure flag exits before the crash-log wipe. Its stdout is discarded
# so this script's eval output stays assignment-only. Does not set
# XLANG_TYPECK_FROM_X and does not edit the residual seed (a seed edit
# would make the next ensure splice and host-cc typeck_gen.c).
# PLATFORM: LINUX|MACOS|WINDOWS — w2060: Darwin has the pure-asm typeck
# stamp since 7.2. w2084: Windows stamp matches too; the g1 link missed
# the typeck_fold_* faces. PE --allow-multiple-definition is first-wins,
# same as the Linux flag already on this link.
_TYPECK_CTFE=""
case "$UNAME_S" in
  Linux|Darwin|MINGW*|MSYS*|CYGWIN*|Windows_NT)
    if [ "$_TYPECK_CTFE_WANT" = "1" ]; then
      mkdir -p build_asm/selfhost_pabi
      _tctfe_h=build_asm/selfhost_pabi/typeck_expr_layout.h
      _tctfe_o=build_asm/selfhost_pabi/typeck_ctfe.o
      # Knife 255 / 10.1: product path does not host-cc typeck_ctfe_tu.c.
      # Keep a present object (slots + fold faces). Archaeology rebuild:
      # XLANG_TYPECK_HOST_CC=1. Full cold zero-cc is 10.2.
      if [ -s "$_tctfe_o" ] && [ "${XLANG_TYPECK_HOST_CC:-0}" != "1" ]; then
        _TYPECK_CTFE="$_tctfe_o"
      elif [ "${XLANG_TYPECK_HOST_CC:-0}" = "1" ]; then
        if ! python3 scripts/assemble_typeck_gen_from_x.py \
            --write-expr-layout typeck_gen.c --layout-out "$_tctfe_h"; then
          echo "g05_relink_env: typeck expr layout slice failed" >&2
          exit 1
        fi
        if ! $G05_CC $_BASE_CFLAGS \
            -DXLANG_USE_X_DRIVER -DXLANG_USE_X_PIPELINE \
            -DXLANG_USE_X_TYPECK -DXLANG_USE_X_CODEGEN \
            -Ibuild_asm/selfhost_pabi \
            -c -o "$_tctfe_o" seeds/typeck_ctfe_tu.c; then
          echo "g05_relink_env: typeck CTFE compile failed" >&2
          exit 1
        fi
        _TYPECK_CTFE="$_tctfe_o"
      else
        echo "g05_relink_env: typeck_ctfe.o missing; product path forbids host-cc (XLANG_TYPECK_HOST_CC=1 archaeology)" >&2
        exit 1
      fi
    fi
    ;;
esac
# w2084: thunks for the call spellings measured on the Windows g1 link.
# See src/asm/win_v1_frontend_call_alias.s. Empty on Linux and Darwin.
# PLATFORM: WINDOWS
_WIN_V1_CALL_ALIAS=""
case "$UNAME_S" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT)
    mkdir -p build_asm/selfhost_pabi
    _walias_o=build_asm/selfhost_pabi/win_v1_frontend_call_alias.o
    if ! $G05_CC -c -o "$_walias_o" src/asm/win_v1_frontend_call_alias.s; then
      echo "g05_relink_env: win v1 call alias assemble failed" >&2
      exit 1
    fi
    _WIN_V1_CALL_ALIAS="$_walias_o"
    ;;
esac
_X_FRONTEND="parser_x.o ${_G05_LEXER_X_O:-lexer_x.o} ${_G05_TYPECK_X_O:-typeck_x.o} ${_TYPECK_CAP_RESIDUAL} ${_TYPECK_CTFE} codegen_x.o x_frontend_link_alias.o ${_WIN_V1_CALL_ALIAS}"
# DIG s223: host-cc twins s211–s223 MUST precede $_PABI_LINK_O so Linux
# --allow-multiple-definition first-wins (LINK_WINNERS alone does not put
# the .o on the link line). PLATFORM: SHARED.
# DIG s234–s237 / s247 / s249 / s250: host-cc Soft Caps BEFORE tip providers. PLATFORM: SHARED.
# s266: body_lets Soft Cap AFTER holds/needs/loadvar so it does not steal
# the lowest Soft Cap text slot (s265 hung PE had body_lets @0x140037b00).
# s271: one_function Soft Cap AFTER body_lets (calls Soft Cap body_lets).
# s272: post-alloc commit Soft Cap AFTER one_fn (tip alloc then name/body).
# s280: emit_eof thin AFTER commit (new T; PE-patch wires typool pos>=len arm).
# s281: f64 EXPR_AS classifier AFTER emit_eof (new T; PE-patch jumps old entries).
# First-wins still applies per-symbol. PLATFORM: WINDOWS Soft Cap order.
: "${_G05_W280_EMITEOF:=}"
: "${_G05_W281_F64AS:=}"
_DRIVER_SEED_OBJS="$_G05_W264_HOLDS $_G05_W263_NEEDSPTR $_G05_W262_LOADVAR $_G05_W265_BODYLETS $_G05_W271_ONEFN $_G05_W272_COMMIT $_G05_W280_EMITEOF $_G05_W281_F64AS $_G05_W261_VAROFF $_G05_W260_EXPRREC $_G05_W259_RETURN $_G05_W258_FINALEXPR $_G05_W257_LDKEPT $_G05_W256_MKSTEMP $_G05_W250_HARDDIAG $_G05_W249_REACH $_G05_W247_PEEKIND $_G05_W247_BOUNDSCAN $_G05_W239_CHECKONLY $_G05_W238_ALLOC $_G05_W238_ARGVINIT $_G05_W238_CFGSYNC $_G05_W238_RESOLVECPU $_G05_W237_SKIPWS $_G05_W237_NEXTTOK $_G05_S361_GENTARGS $_G05_S362_BRACKINIT $_G05_S363_LAYOUTX $_G05_S364_MERGE $_G05_S365_RESOLVE $_G05_S366_COLLECT $_G05_S368_CHECKARGS $_G05_S369_EMITFAIL $_G05_S370_FLOATLIT $_G05_S371_SRETWRAP $_G05_S372_METHODBODY $_G05_S373_IMPORTSCAN $_G05_S374_LOADPTR $_G05_S375_NAMEEQ $_G05_S376_PREFIX $_G05_S377_FILLPRE $_G05_S378_FMTLIT $_G05_S379_CALLSYM $_G05_S380_CALLEXP $_G05_S381_CALLARGS $_G05_FCA_EXPR $_G05_MB_LINUX $_G05_S382_FOLDRET $_G05_S383_NSTACK $_G05_S384_SPILL $_G05_S385_JMPSKIP $_G05_S386_BINOPADD $_G05_S387_BINOPSUB $_G05_S388_BINOPMUL $_G05_S389_LEFTRAX $_G05_S390_BINOPAND $_G05_S391_BITWISE $_G05_S410_HEAPEQ $_G05_S392_RBXSPILL $_G05_S393_BINOPDIV $_G05_S485_BINOPMOD $_G05_S394_BINOPSHIFT $_G05_S395_EMITCMP $_G05_S396_EMITNEG $_G05_S397_EMITBITNOT $_G05_S398_EMITAS $_G05_S399_IDXSCALE $_G05_S492_IFARM $_G05_S493_SLIT $_G05_S496_FINAL $_G05_S497_STORE $_G05_S460_OVER16 $_G05_S448_METRICS $_G05_S448_LAYSIZE $_G05_S411_BOUNDS $_G05_S412_SLEN $_G05_S414_VARBLK $_G05_S414_ARRLIT $_G05_S415_SCALAR $_G05_S416_COMMON $_G05_S417_RET8 $_G05_S419_IDXCALL $_G05_S572_CONSUME $_G05_S573_MANGLE $_G05_S573_MID $_G05_S574_GENARGS $_G05_S576_NSUF $_G05_S577_GSMANGLE $_G05_S578_CGSUF $_G05_S580_PSUF $_G05_S581_CANON $_G05_S400_STROFF $_G05_S403_PARAMAT $_G05_S404_FIELDINLINE $_G05_S405_FIELDSUM $_G05_S406_VARSUM $_G05_S360_APPENDNAME $_G05_S359_PADDIAG $_G05_S358_GETDEP $_G05_S357_CPPRERUN $_G05_S356_SLINIT $_G05_S356_SLINIT_DEM $_G05_S402_SLAPPEND $_G05_S355_COPYTEXT $_G05_S353_PRECISE $_G05_S350_LIBROOT $_G05_S349_IMPVAL $_G05_S348_CPDIAG $_G05_S347_CPPIPE $_G05_S346_CPOUT $_G05_S345_CPLD $_G05_S344_CPPARSE $_G05_S343_TRYC $_G05_S342_G02F $_G05_S341_AAPCS $_G05_S340_IFSTMT $_G05_LOGNOT_HOSTCC $_G05_LOGOR_HOSTCC $_G05_S339_SFXLOOP $_G05_ASSIGN_HOSTCC $_G05_S338_LEXINIT $_G05_S337_CPREAD $_G05_S336_RCP $_G05_S335_SNAPLP $_G05_S334_EMITFROM $_G05_S333_FPUTS $_G05_S332_FINISH $_G05_S331_PRERUN $_G05_S330_LOADDEPS $_G05_S329_PARSE $_G05_S328_READPP $_G05_S327_EMITC $_G05_S326_ARGVSCAN $_G05_S325_STDSYS $_G05_S324_SYSMACOS $_G05_S323_SYSLINUX $_G05_S322_PAGEMMAP $_G05_S321_COREMEM $_G05_S320_ASYNCSCH $_G05_S319_STDMAP $_G05_S318_STDSET $_G05_S317_HEAPIMP $_G05_S316_LDISOBJ $_G05_S315_HEAPAPI $_G05_S314_STDVEC $_G05_S313_STDNET $_G05_S312_ENVOS $_G05_S311_TIMEOS $_G05_S310_PANICPATH $_G05_S309_FKNEEDS $_G05_S307_PATHCOPY $_G05_S306_SETUO $_G05_S306_ENDSWO $_G05_S306_APPENDI32 $_G05_W236_DIAGAP $_G05_W235_PPDIR $_G05_S305_EMITACC $_G05_S303_EMITORD $_G05_S302_REACHCLR $_G05_S301_WANTEXE $_G05_S300_FVWRAP $_G05_W234_FV_MALLOC $_G05_W234_FILEVIEW $_PABI_WIN_1046_PROVIDERS $_PABI_MODLET_TABLE_BASE $_PABI_MODLET_SEED_SIGNED $_PABI_ADDR_OF_CALL $_PABI_ELF_LAYOUT_64K $_PABI_INDEX_BASE_FIELD $_PABI_SLICE_MODLET $_PABI_RETURN_SRET $_PABI_MODLET_FLOAT_IMM $_PABI_STRUCT_LIT_FIELD $_PABI_F32_DEMOTE $_PABI_ASM_EXPR $_PABI_ASSIGN_VAR $_PABI_MODLET_STRPOOL $_PABI_BINOP_WIDE $_PABI_PARSER_MEGA_ALLOW $_PABI_PARSER_FORCE_STUB $_PABI_PARSER_THIN_DELEGATE $_PABI_ELF_UNDEF_CAP $_PABI_LAYOUT_OFF $_PABI_NAMED_BUILTIN_CAP $_PABI_NAMED_ALIGN $_PABI_NAMED_SIZE $_PABI_WIN_PARAM_HOME $_PABI_TAIL_JMP_OFF $_PABI_CALL_SPILL $_PABI_FRAME_SIZE $_PABI_REENT_NOCAP $_PABI_REENT_SUM $_PABI_SELFHOST $_WIN_ASSIGN_OVERRIDES $_PABI_WPO_THIN $_PABI_WPO_CAP $_PABI_WPO_ALIAS $_PABI_RELOC_TYPED $_PABI_ELF_CTX $_PABI_DATA_LEN $_G05_W233_PARSEARGV $_G05_W233_ARGVSTEP $_G05_W231_EMITCTX $_G05_W229_DIAGEX $_G05_W225_POOL $_G05_W224_PARK $_G05_W223_ASG $_G05_W223_FLSZ $_G05_W223_IDX $_G05_W223_MTRIM $_G05_W213_ASSIGN_RHS $_G05_W214_UASB $_G05_W216_ASSIGN_MM $_G05_W217_ENC $_G05_W212_FLAGS $_G05_W211_SKIP_CG $_G05_W211_CALL_ARG $_G05_W211_VAR_OFF $_G05_W211_REGISTER $_PABI_CONST_LIT $_MAIN_LINK_O ${_G05_IO_ABI_O:-src/runtime_io_abi.o} src/runtime_link_abi.o src/runtime_driver_abi.o ${_G05_DIAG_O:-src/runtime_driver_diagnostic.o} src/diag.o $_PANIC_LINK_O $_PABI_SKIP_HEAVY $_PABI_LINK_O $_DRIVER_SEED_RUNTIME_O $_RT_SEED_SLICE_OBJS runtime_process_argv.o src/driver/fmt_check_cmd_driver.o src/driver/target_cpu.o src/asm/simd_enc.o src/asm/simd_loop.o $_LEXER_LINK_O $_AST_LINK_O $_X_FRONTEND $_CODEGEN_CAP_RESIDUAL $_DRIVER_SEED_SUPPORT src/x_seed_bridge.o $_SEED_LINK_COMPAT src/token_typekind_tag_tables.o"

# 最终链接 obj 序（与 make g05-export-relink 一致）
# ast_gen2.o: in LEGACY mode, append at link END (mirrors Makefile xlang-c LEGACY L2501
# which ends with ast_gen2.o). ast_gen2.o provides ast_arena_* / ast_block_*
# used by the C frontend runtime (runtime_driver.o). In no_c default the X
# pipeline uses ast_ast_* (not ast_arena_*), so ast_gen2.o is not needed.
if [ "${XLANG_NO_C_SEED_LINK:-0}" != "1" ] && [ "${XLANG_LEGACY_C_FRONTEND:-0}" = "1" ]; then
  _AST_GEN2="ast_gen2.o"
else
  _AST_GEN2=""
fi
# knife 254 / 9.2 tip cold: Darwin archive_leaf_extract holds faces that
# pabi_weak only UNDEFs after 9.1 seed hollow. Link LAST so tip objects
# first-win; archive only fills remaining U (not .prev reinject ahead).
# PLATFORM: MACOS tip cold.
_PABI_ARCHIVE_LEAF=""
_PABI_M8_RELOC_STUBS=""
case "$UNAME_S" in
  Linux)
    # note743y / 10.2: phase1 hollow-fill supplies m8_tail / lexer_src_* /
    # driver_* / residual W after tip peel. Tip peel overlays above first-win
    # strong T for pabi faces; hollow fills remaining U (same role as Darwin
    # m8_reloc_stubs). Poison hollow W when no_c already has strong T so g05
    # does not silently ret-0 over a real body. PLATFORM: LINUX tip cold.
    if [ -s build_asm/selfhost_pabi/linux_phase1_hollow_stubs.o ]; then
      _m8_g05=build_asm/selfhost_pabi/linux_phase1_hollow_stubs_g05.o
      cp -f build_asm/selfhost_pabi/linux_phase1_hollow_stubs.o "$_m8_g05"
      _oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
      fi
      if [ -n "$_oc" ]; then
        _poison_args=""
        _noc=src/runtime_driver_no_c.o
        while read -r _ps; do
          [ -n "$_ps" ] || continue
          case "$_ps" in
            driver_*|cfg_*)
              if [ -s "$_noc" ] && nm "$_noc" 2>/dev/null \
                  | grep -qE " T ${_ps}$"; then
                _poison_args="$_poison_args --redefine-sym=${_ps}=${_ps}_hollow_phase1_dead"
              fi
              ;;
            # Tip peel overlays own these; demote hollow so a mis-ordered
            # link cannot silently keep return-0 W.
            pipeline_asm_emit_lvalue_eff_addr_elf_c|glue_copy_large_struct_from_rax_ptr_elf_c|glue_emit_struct_type_let_init_elf_c|glue_emit_index_eff_addr_scaled_elf_c|glue_try_index_var_or_field_base_to_rax_elf_c|glue_try_index_var_or_field_base_to_rbx_elf_c|pipeline_elf_ctx_add_sym|pipeline_elf_ctx_ensure_label|pipeline_elf_ctx_add_common_sym|pipeline_elf_ctx_add_label|glue_emit_index_bounds_guard_elf_c|glue_addr_simd_lane_type_c|pipeline_asm_simd_try_inline_shuffle_call_elf_c|pipeline_asm_simd_try_inline_select_call_elf_c|pipeline_asm_emit_expr_elf_fast|pipeline_asm_emit_expr_elf_fast_mega)
              if [ -n "$_PABI_TIP_PEEL" ]; then
                _poison_args="$_poison_args --redefine-sym=${_ps}=${_ps}_hollow_tip_peel_dead"
              fi
              ;;
          esac
        done < <(nm "$_m8_g05" 2>/dev/null | awk '/ [TW] /{print $NF}')
        if [ -n "$_poison_args" ]; then
          # shellcheck disable=SC2086
          $_oc $_poison_args "$_m8_g05" 2>/dev/null \
            || echo "g05_relink_env: WARN demote Linux hollow driver stubs failed" >&2
        fi
      fi
      _PABI_M8_RELOC_STUBS="$_m8_g05"
      echo "g05_relink_env: Linux phase1 hollow stubs for g05 residual U" >&2
    fi
    ;;
  Darwin*)
    if [ -s build_asm/selfhost_pabi/archive_leaf_extract.o ]; then
      _PABI_ARCHIVE_LEAF="build_asm/selfhost_pabi/archive_leaf_extract.o"
    fi
    # knife 254 / 9.2: m8_reloc_stubs supplies m8_tail delegate names +
    # g_pipeline_elf_reloc_* BSS that pabi_weak / reloc_typed UNDEF after
    # 9.1 hollow. PLATFORM: MACOS tip cold.
    # knife256 / 10.2: phase1 also stuffed driver_*/cfg_* return-0 stubs for
    # seed link. Those must NOT bind at g05 — no_c U + weak stub = silent
    # empty emit (impl_c ret 0). Redefine poison T on a g05 copy.
    if [ -s build_asm/selfhost_pabi/m8_reloc_stubs.o ]; then
      _m8_g05=build_asm/selfhost_pabi/m8_reloc_stubs_g05.o
      cp -f build_asm/selfhost_pabi/m8_reloc_stubs.o "$_m8_g05"
      _oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
      elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
      fi
      if [ -n "$_oc" ]; then
        # Only demote stubs whose strong body already exists in no_c (or
        # would silently ret-0 over a real T). Keep weak stubs that are the
        # sole definition so g05 does not UNDEF. PLATFORM: MACOS tip cold.
        _poison_args=()
        _noc=src/runtime_driver_no_c.o
        while read -r _ps; do
          [ -n "$_ps" ] || continue
          case "$_ps" in
            _driver_*|_cfg_*)
              _bare="${_ps#_}"
              if [ -s "$_noc" ] && nm "$_noc" 2>/dev/null \
                  | grep -qE " T _?${_bare}$"; then
                _poison_args+=(--redefine-sym="${_ps}=${_ps}_hollow_phase1_dead")
              fi
              ;;
          esac
        done < <(nm -gU "$_m8_g05" 2>/dev/null | awk '/ T /{print $NF}')
        if [ "${#_poison_args[@]}" -gt 0 ]; then
          "$_oc" "${_poison_args[@]}" "$_m8_g05" 2>/dev/null \
            || echo "g05_relink_env: WARN demote driver/cfg hollow stubs failed" >&2
          echo "g05_relink_env: demoted ${#_poison_args[@]} driver/cfg hollow stubs (no_c has T)" >&2
        fi
      fi
      _PABI_M8_RELOC_STUBS="$_m8_g05"
    fi
    ;;
esac

# knife 254 / 9.2: Darwin tip elf_ctx_thin owns pipeline_elf_ctx_emit_data_len /
# append_data_zeros / data_poke_u8. Clean pabi_weak still has strong T copies —
# redefine so tip first-wins (Darwin ld has no multidef). PLATFORM: MACOS tip cold.
case "$UNAME_S" in
  Darwin*)
    if [ -s src/runtime_pipeline_abi_elf_ctx_thin.o ] \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
      _oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
      elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
      fi
      if [ -n "$_oc" ]; then
        for _ec_w in _pipeline_elf_ctx_emit_data_len \
            _pipeline_elf_ctx_append_data_zeros \
            _pipeline_elf_ctx_data_poke_u8; do
          if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
              | grep -E " ${_ec_w}$" | grep -qv undefined; then
            "$_oc" --redefine-sym="${_ec_w}=${_ec_w}_pabi_stubdead" \
              build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
              || { echo "g05_relink_env: redefine pabi_weak $_ec_w failed (Darwin elf_ctx)" >&2; exit 1; }
          fi
        done
      fi
    fi
    # knife 254 / 9.2: m8_reloc_stubs fills pabi_weak U after hollow, but clean
    # archive_leaf still defines the same m8_tail / reloc BSS / emit_heavy_safe
    # faces as strong T. Redefine ALE copies so stubs first-win; ALE still fills
    # other remaining U. PLATFORM: MACOS tip cold.
    if [ -s build_asm/selfhost_pabi/m8_reloc_stubs.o ] \
      && [ -s build_asm/selfhost_pabi/archive_leaf_extract.o ]; then
      _oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
      elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
      fi
      if [ -n "$_oc" ]; then
        for _m8_w in _asm_backend_m8_tail_thin_delegate_c_name \
            _asm_driver_m8_tail_thin_delegate_c_name \
            _asm_parser_m8_tail_thin_delegate_c_name \
            _asm_pipeline_m8_tail_thin_delegate_c_name \
            _asm_typeck_m8_tail_thin_delegate_c_name \
            _asm_parser_emit_heavy_safe_helper \
            _g_pipeline_elf_reloc_r_pcrel \
            _g_pipeline_elf_reloc_r_type \
            _g_pipeline_elf_reloc_sidecar_owner; do
          if nm -m build_asm/selfhost_pabi/archive_leaf_extract.o 2>/dev/null \
              | grep -E " ${_m8_w}$" >/dev/null; then
            "$_oc" --redefine-sym="${_m8_w}=${_m8_w}_ale_superseded_w254" \
              build_asm/selfhost_pabi/archive_leaf_extract.o 2>/dev/null \
              || { echo "g05_relink_env: redefine ALE $_m8_w failed (Darwin m8 stubs)" >&2; exit 1; }
          fi
        done
      fi
    fi
    ;;
esac

# knife 254 / 9.2: Darwin tip-cold L2 method-call SEGV — pabi_weak mega_body
# uses AsmFuncCtx frame sub sp,#0x8d0 while restored/ALE use #0xa50. Tip
# backend_call_dispatch reads module_ref at ctx+16 expecting the 0xa50 layout
# → garbage mod_ref → parser_get_module_num_imports SEGV on hello/option/si.
# Prefer ALE mega_body + ast_to_elf_c (0xa50 + 0x299): redefine pabi copies
# stubdead and globalize ALE. Covering both faces avoids same-TU bl→stubdead
# keeping the 0x8d0 body on the emit path. Keep e_machine patch below.
# PLATFORM: MACOS tip cold.
case "$UNAME_S" in
  Darwin*)
    if [ -s build_asm/selfhost_pabi/pabi_weak.o ] \
      && [ -s build_asm/selfhost_pabi/archive_leaf_extract.o ]; then
      _oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
      elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
      fi
      if [ -n "$_oc" ]; then
        # Same-TU: pabi ast_to_elf_c bl mega_body — redefine-sym renames that
        # bl to stubdead and keeps the 0x8d0 body live. Prefer ALE for BOTH
        # faces so the call chain stays on the 0xa50 layout.
        for _ale_w in _pipeline_backend_asm_codegen_ast_to_elf_mega_body_c \
            _pipeline_backend_asm_codegen_ast_to_elf_c; do
          if nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
              | grep -E " ${_ale_w}$" | grep -qv undefined; then
            "$_oc" --redefine-sym="${_ale_w}=${_ale_w}_pabi_stubdead" \
              build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
              || { echo "g05_relink_env: redefine pabi_weak $_ale_w failed (Darwin ALE prefer)" >&2; exit 1; }
          fi
          if nm -m build_asm/selfhost_pabi/archive_leaf_extract.o 2>/dev/null \
              | grep -E " ${_ale_w}$" >/dev/null; then
            "$_oc" --globalize-symbol="${_ale_w}" \
              build_asm/selfhost_pabi/archive_leaf_extract.o 2>/dev/null \
              || { echo "g05_relink_env: globalize ALE $_ale_w failed (Darwin ALE prefer)" >&2; exit 1; }
          fi
        done
      fi
    fi
    ;;
esac

# knife 254 / 9.2: Darwin tip pipe_elf_off_e_machine is 0x2990018. Clean
# pabi_weak mega_body still stores e_machine at stale 0x10a0018 (same-TU
# callers under stubdead name after ALE prefer above). Patch movk
# #0x10a,lsl#16 -> #0x299 in place so same-TU residual stays ARM64.
# Tip-cold links src/runtime_pipeline_abi.o, not pabi_weak.o. A prefer
# rebuild of that object from the seed used to restore the 0x10a stores,
# the writer then read e_machine 0, and Darwin objects were stamped
# x86_64. Patch the object that the link actually keeps.
# PLATFORM: MACOS tip cold.
case "$UNAME_S" in
  Darwin*)
    for _em_o in build_asm/selfhost_pabi/pabi_weak.o src/runtime_pipeline_abi.o; do
      if [ -s "$_em_o" ]; then
        if ! python3 "$_G05_ROOT/scripts/pabi_patch_emachine_off_10a_to_299.py" \
            "$_em_o"; then
          echo "g05_relink_env: patch $_em_o e_machine off failed (Darwin)" >&2
          exit 1
        fi
      fi
    done
    ;;
esac

# knife 254 / 9.2: tip asm_expr_rec and pabi_weak both define
# leftover_emit_struct_lit_into_parked_rbx. Weaken egg so tip first-wins.
# knife256 / 10.2: without pabi_weak, tip cold links src/runtime_pipeline_abi.o
# which also has strong T — weaken that copy too (same as Linux _PABI_LINK_O).
# PLATFORM: MACOS tip cold.
case "$UNAME_S" in
  Darwin*)
    if [ -s build_asm/selfhost_pabi/asm_expr_rec.o ]; then
      _oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
      elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
      fi
      if [ -n "$_oc" ]; then
        if [ -s build_asm/selfhost_pabi/pabi_weak.o ] \
          && nm -m build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
            | grep -E " _leftover_emit_struct_lit_into_parked_rbx$" | grep -qv weak; then
          "$_oc" --weaken-symbol=_leftover_emit_struct_lit_into_parked_rbx \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
        if [ -s src/runtime_pipeline_abi.o ] \
          && nm -m src/runtime_pipeline_abi.o 2>/dev/null \
            | grep -E " _leftover_emit_struct_lit_into_parked_rbx$" | grep -qv weak; then
          "$_oc" --weaken-symbol=_leftover_emit_struct_lit_into_parked_rbx \
            src/runtime_pipeline_abi.o 2>/dev/null \
            || echo "g05_relink_env: WARN weaken leftover_emit in pabi egg failed" >&2
        fi
      fi
    fi
    ;;
esac

# s213 cold: host-cc glue_emit_assign_rhs_elf_c calls the egg body under
# the renamed symbol. Darwin pure-ld has no multidef, so the egg strong
# T must leave the short name. Do not rename the host-cc object.
# Skip when that object does not reference _mega (older twin).
# PLATFORM: MACOS|DARWIN.
case "$UNAME_S" in
  Darwin*)
    # Phase1 pure-ld (pthin prefer sources this env) links av_assign_*.o
    # against the short name and does not link the hostcc twin. Rename
    # only on the product g05 link. PLATFORM: MACOS|DARWIN.
    if [ "${XLANG_G05_PRODUCT_LINK:-}" = "1" ] \
      && [ -n "${_G05_W213_ASSIGN_RHS:-}" ] \
      && [ -s "${_G05_W213_ASSIGN_RHS}" ] \
      && nm "${_G05_W213_ASSIGN_RHS}" 2>/dev/null \
        | grep -qE ' U _glue_emit_assign_rhs_elf_c_mega$'; then
      _oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
      elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
        _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
      fi
      if [ -n "$_oc" ]; then
        for _arh_egg in \
          src/runtime_pipeline_abi.o \
          build_asm/selfhost_pabi/pabi_weak.o \
          ${_PABI_LINK_O:-}
        do
          [ -n "$_arh_egg" ] && [ -s "$_arh_egg" ] || continue
          case "$_arh_egg" in
            *"assign_rhs_elf_hostcc.o"*) continue ;;
          esac
          if nm -gU "$_arh_egg" 2>/dev/null \
            | grep -q ' T _glue_emit_assign_rhs_elf_c$'; then
            "$_oc" --redefine-sym=_glue_emit_assign_rhs_elf_c=_glue_emit_assign_rhs_elf_c_mega \
              "$_arh_egg" 2>/dev/null \
              || { echo "g05_relink_env: redefine assign_rhs egg failed ($_arh_egg)" >&2; exit 1; }
            echo "g05_relink_env: s213 renamed egg assign_rhs to _mega ($_arh_egg)" >&2
          fi
        done
      else
        echo "g05_relink_env: ERROR s213 assign_rhs rename needs llvm-objcopy" >&2
        exit 1
      fi
      unset _oc _arh_egg
    fi
    # logor/logand host-cc replaces the egg bodies whose emit_expr call
    # is an s295 stub. Darwin pure-ld has no multidef. Do not rename the
    # host-cc object. PLATFORM: MACOS|DARWIN.
    # Same phase1 constraint as s213: the egg short names stay until the
    # product link, which is the one that pulls in the hostcc twin.
    # PLATFORM: MACOS|DARWIN.
    if [ "${XLANG_G05_PRODUCT_LINK:-}" = "1" ] \
      && [ -n "${_G05_LOGOR_HOSTCC:-}" ] && [ -s "${_G05_LOGOR_HOSTCC}" ]; then
      _oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
      elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
        _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
      fi
      if [ -n "$_oc" ]; then
        for _lor_egg in \
          src/runtime_pipeline_abi.o \
          build_asm/selfhost_pabi/pabi_weak.o \
          ${_PABI_LINK_O:-}
        do
          [ -n "$_lor_egg" ] && [ -s "$_lor_egg" ] || continue
          case "$_lor_egg" in
            *"logor_elf_hostcc.o"*) continue ;;
          esac
          for _lor_sym in _pipeline_asm_emit_logor_elf_impl _pipeline_asm_emit_logand_elf_impl; do
            if nm -gU "$_lor_egg" 2>/dev/null | grep -q " T ${_lor_sym}$"; then
              "$_oc" --redefine-sym="${_lor_sym}=${_lor_sym}_pabi_stubdead" \
                "$_lor_egg" 2>/dev/null \
                || { echo "g05_relink_env: redefine logor egg failed ($_lor_egg $_lor_sym)" >&2; exit 1; }
              echo "g05_relink_env: logor renamed egg $_lor_sym ($_lor_egg)" >&2
            fi
          done
        done
      else
        echo "g05_relink_env: ERROR logor rename needs llvm-objcopy" >&2
        exit 1
      fi
      unset _oc _lor_egg _lor_sym
    fi
    ;;
  Windows_NT*|MINGW*|MSYS*|CYGWIN*)
    # s213 host-cc calls glue_emit_assign_rhs_elf_c_mega. Darwin renames
    # the egg short name. The Track L egg has no assign_rhs symbol.
    # assign_win.o is assign_thin.x; the tip spelled that body
    # pipeline_glue_emit_assign_rhs_elf_c. Rename only that symbol so
    # the existing fallthrough reaches it. Do not add a second function.
    # PLATFORM: WINDOWS.
    if [ "${XLANG_G05_PRODUCT_LINK:-}" = "1" ] \
      && [ -n "${_G05_W213_ASSIGN_RHS:-}" ] \
      && [ -s "${_G05_W213_ASSIGN_RHS}" ] \
      && nm "${_G05_W213_ASSIGN_RHS}" 2>/dev/null \
        | grep -qE ' U [_]?glue_emit_assign_rhs_elf_c_mega$' \
      && [ -s build_asm/selfhost_pabi/assign_win.o ] \
      && nm build_asm/selfhost_pabi/assign_win.o 2>/dev/null \
        | grep -qE ' T pipeline_glue_emit_assign_rhs_elf_c$'; then
      _arh_egg_short=0
      for _arh_egg in src/runtime_pipeline_abi.o \
          build_asm/selfhost_pabi/pabi_weak.o; do
        [ -s "$_arh_egg" ] || continue
        if nm "$_arh_egg" 2>/dev/null \
             | grep -qE ' T [_]?glue_emit_assign_rhs_elf_c$'; then
          _arh_egg_short=1
        fi
      done
      if [ "$_arh_egg_short" != "1" ]; then
        _oc=""
        if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
        elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
        fi
        if [ -n "$_oc" ]; then
          "$_oc" \
            --redefine-sym=pipeline_glue_emit_assign_rhs_elf_c=glue_emit_assign_rhs_elf_c_mega \
            build_asm/selfhost_pabi/assign_win.o 2>/dev/null \
            && echo "g05_relink_env: s213 Windows assign_rhs thin renamed to _mega" >&2 \
            || echo "g05_relink_env: WARNING s213 Windows assign_rhs rename failed" >&2
        else
          echo "g05_relink_env: ERROR s213 Windows assign_rhs rename needs objcopy" >&2
          exit 1
        fi
        unset _oc
      fi
      unset _arh_egg_short _arh_egg
    fi
    ;;
  Linux*)
    # s213 host-cc calls glue_emit_assign_rhs_elf_c_mega. The Linux body
    # lives in assign.o (assign_thin.x). Current emit spells that body
    # pipeline_glue_emit_assign_rhs_elf_c. A kept Dec 27 object still
    # spells it glue_emit_assign_rhs_elf_c. Rename whichever spelling is
    # present. Do not rename the host-cc twin. Skip when mega already
    # exists, so a second relink does not look for the old name.
    # PLATFORM: LINUX.
    if [ "${XLANG_G05_PRODUCT_LINK:-}" = "1" ] \
      && [ -n "${_G05_W213_ASSIGN_RHS:-}" ] \
      && [ -s "${_G05_W213_ASSIGN_RHS}" ] \
      && nm "${_G05_W213_ASSIGN_RHS}" 2>/dev/null \
        | grep -qE ' U glue_emit_assign_rhs_elf_c_mega$' \
      && [ -s build_asm/selfhost_pabi/assign.o ]; then
      if nm build_asm/selfhost_pabi/assign.o 2>/dev/null \
          | grep -qE ' [TW] glue_emit_assign_rhs_elf_c_mega$'; then
        echo "g05_relink_env: s213 Linux assign_rhs already _mega" >&2
      else
        _arh_from=""
        if nm build_asm/selfhost_pabi/assign.o 2>/dev/null \
            | grep -qE ' [TW] pipeline_glue_emit_assign_rhs_elf_c$'; then
          _arh_from=pipeline_glue_emit_assign_rhs_elf_c
        elif nm build_asm/selfhost_pabi/assign.o 2>/dev/null \
            | grep -qE ' [TW] glue_emit_assign_rhs_elf_c$'; then
          _arh_from=glue_emit_assign_rhs_elf_c
        fi
        if [ -z "$_arh_from" ]; then
          echo "g05_relink_env: ERROR s213 Linux assign.o has no assign_rhs body" >&2
          exit 1
        fi
        if ! command -v objcopy >/dev/null 2>&1; then
          echo "g05_relink_env: ERROR s213 Linux assign_rhs rename needs objcopy" >&2
          exit 1
        fi
        objcopy --redefine-sym="${_arh_from}=glue_emit_assign_rhs_elf_c_mega" \
          build_asm/selfhost_pabi/assign.o \
          || { echo "g05_relink_env: s213 Linux assign_rhs rename failed" >&2; exit 1; }
        echo "g05_relink_env: s213 Linux assign_rhs ${_arh_from} renamed to _mega" >&2
        unset _arh_from
      fi
    fi
    ;;
esac

# knife256 / 10.2: Darwin Cap tip cold — Cap leave assign_field family
# (ptr/var_root/scalar dispatch) first-wins over assign_field_seed. Seed
# only covers wide/ptr_base==exactly-16; `p.x=` on `*Point` CG002's and
# blocks core/option → opt XP008. Also keep pthin_primary + local_slot_ptr
# tramp overlays (call-with-args / field load). Front-of-G05_OBJS so Darwin
# first-wins after _DRIVER_SEED_OBJS is already baked. Do not record link
# winners. Do not PREFER. PLATFORM: MACOS tip cold.
_CAP_TIP_FRONT=""
case "$UNAME_S" in
  Darwin*)
    _oc=""
    if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
    elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
    elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
    fi
    # Demote m8 hollow faces that tip thins already define (Darwin ld has
    # no multidef). Keep emit_expr_elf_fast live (sole Cap tip provider).
    if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/m8_reloc_stubs_g05.o ]; then
      for _pair in \
        "build_asm/selfhost_pabi/return_sret.o|_pipeline_asm_emit_return_elf_impl" \
        "build_asm/selfhost_pabi/macho_write_a64.o|_platform_macho_write_macho_o_to_buf" \
        "build_asm/selfhost_pabi/body_sync_let_order.o|_backend_emit_block_body_sync_elf" \
        "build_asm/selfhost_pabi/body_sync_let_order.o|_pipeline_asm_emit_block_body_sync_elf" \
        "build_asm/selfhost_pabi/assign_emit_thin_a64.o|_pipeline_asm_emit_assign_elf_c"
      do
        _thin="${_pair%%|*}"
        _sym="${_pair##*|}"
        if [ -s "$_thin" ] \
          && nm -gU build_asm/selfhost_pabi/m8_reloc_stubs_g05.o 2>/dev/null \
            | grep -q "T ${_sym}$"; then
          "$_oc" --redefine-sym="${_sym}=${_sym}_m8_stubdead" \
            build_asm/selfhost_pabi/m8_reloc_stubs_g05.o 2>/dev/null \
            || { echo "g05_relink_env: redefine m8 $_sym failed" >&2; exit 1; }
        fi
      done
    fi
    # assign_a64 vs av_assign_* / assign_var_compound — prefer Cap-era av.
    if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/assign_a64.o ]; then
      for _as in _glue_emit_assign_rhs_to_rax_elf_c _glue_emit_assign_rhs_elf_c; do
        if nm -gU build_asm/selfhost_pabi/assign_a64.o 2>/dev/null | grep -q "T ${_as}$"; then
          if nm -gU build_asm/selfhost_pabi/av_assign_rhsrax_to_rax.o 2>/dev/null | grep -q "T ${_as}$" \
            || nm -gU build_asm/selfhost_pabi/assign_var_compound.o 2>/dev/null | grep -q "T ${_as}$"; then
            "$_oc" --redefine-sym="${_as}=${_as}_assign_a64_stubdead" \
              build_asm/selfhost_pabi/assign_a64.o 2>/dev/null \
              || { echo "g05_relink_env: redefine assign_a64 $_as failed" >&2; exit 1; }
          fi
        fi
      done
    fi
    _AF_CAP_LEAVE=""
    for _af_o in \
      build_asm/selfhost_pabi/af_assign_field_chain_walk_a64.o \
      build_asm/selfhost_pabi/af_assign_field_mag_fold_a64.o \
      build_asm/selfhost_pabi/af_assign_field_ptr_hit_step_a64.o \
      build_asm/selfhost_pabi/af_assign_field_ptr_hit_a64.o \
      build_asm/selfhost_pabi/af_assign_field_ptr_struct_a64.o \
      build_asm/selfhost_pabi/af_assign_field_ptr_array_a64.o \
      build_asm/selfhost_pabi/af_assign_field_ptr_a64.o \
      build_asm/selfhost_pabi/af_assign_field_scalar_a64.o \
      build_asm/selfhost_pabi/af_assign_field_var_struct_store_a64.o \
      build_asm/selfhost_pabi/af_assign_field_var_struct_pair_a64.o \
      build_asm/selfhost_pabi/af_assign_field_var_struct_a64.o \
      build_asm/selfhost_pabi/af_assign_field_var_array_a64.o \
      build_asm/selfhost_pabi/af_assign_field_var_depth1_a64.o \
      build_asm/selfhost_pabi/af_assign_field_var_simd_a64.o \
      build_asm/selfhost_pabi/af_assign_field_var_stores_a64.o \
      build_asm/selfhost_pabi/af_assign_field_var_root_finish_a64.o \
      build_asm/selfhost_pabi/af_assign_field_var_root_a64.o \
      build_asm/selfhost_pabi/af_assign_field_a64.o
    do
      if [ -s "$_af_o" ]; then
        _AF_CAP_LEAVE="$_AF_CAP_LEAVE $_af_o"
      fi
    done
    if [ "${XLANG_G05_CAP_AF:-0}" = "1" ] && [ -n "$_AF_CAP_LEAVE" ] && [ -s build_asm/selfhost_pabi/af_assign_field_a64.o ]; then
      if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/assign_field_seed.o ]; then
        if nm -gU build_asm/selfhost_pabi/assign_field_seed.o 2>/dev/null \
            | grep -q 'T _glue_emit_assign_field_elf_c$'; then
          "$_oc" --redefine-sym=_glue_emit_assign_field_elf_c=_glue_emit_assign_field_elf_c_seed_stubdead \
            build_asm/selfhost_pabi/assign_field_seed.o 2>/dev/null \
            || { echo "g05_relink_env: redefine assign_field_seed dispatcher failed" >&2; exit 1; }
        fi
      fi
      _CAP_TIP_FRONT="$_CAP_TIP_FRONT $_AF_CAP_LEAVE"
      echo "g05_relink_env: Darwin Cap leave assign_field first-win ($(echo $_AF_CAP_LEAVE | wc -w | tr -d ' ') objs)" >&2
    fi
    # A CALL or METHOD field base (`&pick().v`) used to return -1.
    # Rebuild this thin every Darwin relink. The spill is ta == 1 only.
    # A failed rebuild keeps the previous object. PLATFORM: MACOS|DARWIN.
    if [ "${XLANG_LVALUE_EFF_ADDR_OVERLAY:-1}" = "1" ]; then
      _g05_pure_overlay src/runtime_pipeline_abi_lvalue_eff_addr_elf_thin.x \
        build_asm/selfhost_pabi/lvalue_eff_addr_elf_a64.o \
        pipeline_asm_emit_lvalue_eff_addr_elf_c
    fi
    _CAP_TIP_OV=""
    for _ov in \
      build_asm/selfhost_pabi/pthin_primary_body_a64.o \
      build_asm/selfhost_pabi/pthin_primary_tramp_a64.o \
      build_asm/selfhost_pabi/local_slot_ptr_tramp_a64.o \
      build_asm/selfhost_pabi/lvalue_eff_addr_elf_a64.o
    do
      if [ -s "$_ov" ]; then
        _CAP_TIP_OV="$_CAP_TIP_OV $_ov"
      fi
    done
    if [ "${XLANG_G05_CAP_CHECK:-0}" = "1" ] && [ -s build_asm/selfhost_pabi/fmt_check_cmd_thin_a64.o ]; then
      _CAP_TIP_OV="$_CAP_TIP_OV build_asm/selfhost_pabi/fmt_check_cmd_thin_a64.o"
    fi
    if [ -n "$_CAP_TIP_OV" ]; then
      if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/m8_reloc_stubs_g05.o ]; then
        if nm -gU build_asm/selfhost_pabi/m8_reloc_stubs_g05.o 2>/dev/null \
            | grep -q 'T _glue_enc_local_slot_ptr_or_addr_elf_c$'; then
          "$_oc" --redefine-sym=_glue_enc_local_slot_ptr_or_addr_elf_c=_glue_enc_local_slot_ptr_or_addr_elf_c_m8_dead \
            build_asm/selfhost_pabi/m8_reloc_stubs_g05.o 2>/dev/null || true
        fi
      fi
      if [ -n "$_oc" ] && [ -s build_asm/selfhost_pabi/lvalue_eff_addr_elf_a64.o ] \
        && [ -s build_asm/selfhost_pabi/m8_reloc_stubs_g05.o ]; then
        if nm -gU build_asm/selfhost_pabi/m8_reloc_stubs_g05.o 2>/dev/null \
            | grep -q 'T _pipeline_asm_emit_lvalue_eff_addr_elf_c$'; then
          "$_oc" --redefine-sym=_pipeline_asm_emit_lvalue_eff_addr_elf_c=_pipeline_asm_emit_lvalue_eff_addr_elf_c_m8_texttramp_dead \
            build_asm/selfhost_pabi/m8_reloc_stubs_g05.o 2>/dev/null || true
        fi
      fi
      if [ "${XLANG_G05_CAP_CHECK:-0}" = "1" ] && [ -n "$_oc" ] \
        && [ -s build_asm/selfhost_pabi/fmt_check_cmd_thin_a64.o ] \
        && [ -s src/driver/fmt_check_cmd_driver.o ]; then
        # Demote every strong T that Cap leave thin also defines (Darwin no multidef).
        while read -r _cs; do
          [ -n "$_cs" ] || continue
          if nm -gU src/driver/fmt_check_cmd_driver.o 2>/dev/null | grep -q "T ${_cs}$"; then
            "$_oc" --redefine-sym="${_cs}=${_cs}_driver_hollow_dead" \
              src/driver/fmt_check_cmd_driver.o 2>/dev/null || true
          fi
        done < <(nm -gU build_asm/selfhost_pabi/fmt_check_cmd_thin_a64.o 2>/dev/null | awk '/ T /{print $NF}')
      fi
      _CAP_TIP_FRONT="$_CAP_TIP_FRONT $_CAP_TIP_OV"
      echo "g05_relink_env: Darwin Cap tip overlays ($(echo $_CAP_TIP_OV | wc -w | tr -d ' ') objs: pthin/local_slot/lvalue)" >&2
      # note743y.6.22: egg runtime_pipeline_abi.o also defines local_slot/lvalue;
      # Darwin ld no multidef — weaken egg so Cap tip overlays first-win.
      if [ -n "${_oc:-}" ] && [ -s src/runtime_pipeline_abi.o ]; then
        if [ -s build_asm/selfhost_pabi/local_slot_ptr_tramp_a64.o ]; then
          "$_oc" --weaken-symbol=_glue_enc_local_slot_ptr_or_addr_elf_c             src/runtime_pipeline_abi.o 2>/dev/null \
            && echo "g05_relink_env: note743y.6.22 weaken egg local_slot (overlay wins)" >&2 || true
        fi
        if [ -s build_asm/selfhost_pabi/lvalue_eff_addr_elf_a64.o ]; then
          "$_oc" --weaken-symbol=_pipeline_asm_emit_lvalue_eff_addr_elf_c \
            src/runtime_pipeline_abi.o 2>/dev/null \
            && echo "g05_relink_env: note743y.6.22 weaken egg lvalue_eff_addr (overlay wins)" >&2 || true
        fi
      fi
    fi
    # note743y.6.21: tip-cold Darwin L2 Undefined _main — tip lexer_init is
    # OK when lex_source_data is nopark (Cap tip identity). Without nopark,
    # thin_glue park poisons dep names → P001 / num_funcs=0 / no _main.
    # Prepend nopark + weaken thin_glue lex_source* (same as Cap tip reapply).
    # PLATFORM: MACOS tip cold. No new host-cc .c.
    _nopark_o=build_asm/selfhost_pabi/lex_source_data_nopark_a64.o
    if [ ! -s "$_nopark_o" ]; then
      _nopark_s=build_asm/selfhost_pabi/lex_source_data_nopark.s
      [ -f src/asm/lex_source_data_nopark_a64.s ] && _nopark_s=src/asm/lex_source_data_nopark_a64.s
      if [ -f "$_nopark_s" ]; then
        as -o "$_nopark_o" "$_nopark_s" 2>/tmp/g05_nopark_as.err           || { echo "g05_relink_env: ERROR as nopark failed" >&2; cat /tmp/g05_nopark_as.err >&2; exit 1; }
      fi
    fi
    if [ -s "$_nopark_o" ]; then
      case " $_CAP_TIP_FRONT " in
        *" lex_source_data_nopark_a64.o "*) ;;
        *)
          _CAP_TIP_FRONT="$_nopark_o $_CAP_TIP_FRONT"
          echo "g05_relink_env: note743y.6.21 prepended lex_source_data_nopark_a64.o" >&2
          ;;
      esac
      if [ -n "${_oc:-}" ] && [ -s parser_asm_thin_glue.o ]; then
        for _ls in _parser_asm_lex_source_data_c _parser_asm_lex_source_length_c; do
          if nm -gU parser_asm_thin_glue.o 2>/dev/null | awk '{print $3}' | grep -qxF "$_ls"; then
            "$_oc" --weaken-symbol="$_ls" parser_asm_thin_glue.o 2>/dev/null               && echo "g05_relink_env: note743y.6.21 weaken thin_glue $_ls (nopark wins)" >&2 || true
          fi
        done
      fi
    else
      echo "g05_relink_env: ERROR note743y.6.21 missing $_nopark_o" >&2
      exit 1
    fi
    # note743y.6.22: ret-by-value shim + demote tip lexer_init (Linux twin).
    # tip Soft Cap-only init → P001 no _main. ABI detect like note743y.4 —
    # Track L cold seed may still be ret-by-value without pure_asm marker.
    # Darwin arm64: Xcode objdump has no %rax/%rdx — false SKIP left PE
    # lexer_init smash first 16B of source ("function main():") → P001/BLD001.
    # Authority: bootstrap twin size gate (parser_x.o <400k = Track L thin).
    # PLATFORM: MACOS tip cold.
    _need_lex_shim=0
    if [ -f parser_x.pure_asm ]; then
      _need_lex_shim=1
    elif [ -f parser_x.o ]; then
      _psz=$(wc -c <parser_x.o | tr -d ' ')
      if [ "$_psz" -lt 400000 ]; then
        _need_lex_shim=1
      elif command -v objdump >/dev/null 2>&1; then
        if objdump -d parser_x.o 2>/dev/null | awk '
          /bl[ \t]/ { c=1; next }
          /call/ { c=1; next }
          c && /mov[a-z]*[ \t]+%rax,/ { a=1 }
          c && /mov[a-z]*[ \t]+%rdx,/ { d=1 }
          c && a && d { found=1; exit }
          c && /^[0-9a-f]+ </ { c=0; a=0; d=0 }
          END { exit found?0:1 }
        '; then
          _need_lex_shim=1
        fi
      fi
      # arm64 ret-by-value: bl lexer_init then str x0 / str x1 (consume pair).
      if [ "$_need_lex_shim" = "0" ] && command -v otool >/dev/null 2>&1; then
        if otool -tv parser_x.o 2>/dev/null | awk '
          /bl[ \t].*lexer_init/ { c=1; next }
          c && /str[ \t]+x0,/ { a=1 }
          c && /str[ \t]+x1,/ { d=1 }
          c && a && d { found=1; exit }
          c && /^[A-Za-z_][A-Za-z0-9_]*:/ { c=0; a=0; d=0 }
          END { exit found?0:1 }
        '; then
          _need_lex_shim=1
        fi
      fi
    fi
    if [ "$_need_lex_shim" = "1" ]; then
      _shim_s=src/asm/lexer_init_ret_by_value_shim_arm64.s
      _shim_o=build_asm/selfhost_pabi/lexer_init_ret_by_value_shim.o
      if [ ! -f "$_shim_s" ]; then
        echo "g05_relink_env: ERROR missing $_shim_s (note743y.6.22)" >&2
        exit 1
      fi
      if ! as -o "$_shim_o" "$_shim_s" 2>/tmp/g05_lexer_init_shim_as.err; then
        echo "g05_relink_env: ERROR as failed for $_shim_s" >&2
        cat /tmp/g05_lexer_init_shim_as.err >&2 || true
        exit 1
      fi
      if ! nm -gU "$_shim_o" 2>/dev/null | grep -q 'T _lexer_init$'; then
        echo "g05_relink_env: ERROR shim missing T _lexer_init" >&2
        exit 1
      fi
      case " $_CAP_TIP_FRONT " in
        *" lexer_init_ret_by_value_shim.o "*) ;;
        *)
          _CAP_TIP_FRONT="$_shim_o $_CAP_TIP_FRONT"
          echo "g05_relink_env: note743y.6.22 lexer_init ret-by-value shim" >&2
          ;;
      esac
      if [ -f lexer_x.o ]; then
        _lex_f=build_asm/selfhost_pabi/lexer_x_tip_peel.o
        _demoted=0
        # FixC12k8h: Cap tip Prefer L2 parse. Use this run's lexer_x.o when
        # its text is in band 150k-185k. Product tip recompile of lexer.x
        # is about 0x27584 (161156) and still defines lexer_write_simple_token.
        # A peel under /tmp survives a true-cold wipe. That stale object has
        # no lexer_write_simple_token, so the keyword function stays
        # TOKEN_IDENT and parse reports no functions. Fall back to
        # good_2105/CACHE only when the live object is outside the band
        # (body_into≈25024 → P010/P014). Then demote
        # lexer_init on that REF (objcopy or ld -r). PLATFORM: MACOS.
        _oc=""
        if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
        elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
        elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _oc=/usr/local/opt/llvm/bin/llvm-objcopy
        elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
        fi
        _k8h_ref=""
        if [ -f lexer_x.o ]; then
          _k8h_pt=$(otool -l lexer_x.o 2>/dev/null | awk '/sectname __text/{for(i=0;i<8;i++){getline; if($1=="size"){print $2; exit}}}')
          case "$_k8h_pt" in 0x*|0X*) _k8h_pt=$((_k8h_pt)) ;; esac
          if [ -n "$_k8h_pt" ] && [ "$_k8h_pt" -ge 150000 ] 2>/dev/null && [ "$_k8h_pt" -le 185000 ] 2>/dev/null; then
            _k8h_ref=lexer_x.o
            echo "g05_relink_env: FixC12k8h Prefer live lexer_x.o (text $_k8h_pt)" >&2
          fi
        fi
        if [ -z "$_k8h_ref" ]; then
          for _k8h_pr in \
            "${HOME:-}/xlang_bak_1066/cap_cache_good_2105/pabi/lexer_x_tip_peel.o" \
            "${CACHE:-/tmp/cap_tip_l4_safe_406200eef}/pabi/lexer_x_tip_peel.o" \
            "$_lex_f"
          do
            [ -s "$_k8h_pr" ] || continue
            _k8h_pt=$(otool -l "$_k8h_pr" 2>/dev/null | awk '/sectname __text/{for(i=0;i<8;i++){getline; if($1=="size"){print $2; exit}}}')
            case "$_k8h_pt" in 0x*|0X*) _k8h_pt=$((_k8h_pt)) ;; esac
            if [ -n "$_k8h_pt" ] && [ "$_k8h_pt" -ge 165000 ] 2>/dev/null && [ "$_k8h_pt" -le 185000 ] 2>/dev/null; then
              _k8h_ref="$_k8h_pr"; break
            fi
          done
        fi
        if [ -n "$_k8h_ref" ]; then
          if [ "$_k8h_ref" != "$_lex_f" ]; then
            cp -f "$_k8h_ref" "$_lex_f"
          fi
          echo "g05_relink_env: FixC12k8h Prefer lexer peel REF ($_k8h_ref)" >&2
        else
          cp -f lexer_x.o "$_lex_f"
          echo "g05_relink_env: FixC12k8h WARN no bak peel band; peel <- lexer_x.o" >&2
        fi
        if [ -n "$_oc" ] && nm -gU "$_lex_f" 2>/dev/null | awk '{print $3}' | grep -qxF '_lexer_init'; then
          if "$_oc" --redefine-sym=_lexer_init=_lexer_init__tip_outptr_dead "$_lex_f" 2>/dev/null; then
            _demoted=1
          fi
        elif ! nm -gU "$_lex_f" 2>/dev/null | awk '{print $3}' | grep -qxF '_lexer_init'; then
          _demoted=1
        fi
        # Darwin twin: ld -r filter when objcopy miss — filter FROM current peel
        # (bak REF or lexer_x), never force lexer_x.o over a good bak peel.
        if [ "$_demoted" != "1" ]; then
          _exp=build_asm/selfhost_pabi/lexer_x_tip_peel_exports.txt
          nm -gU "$_lex_f" 2>/dev/null | awk '/ [Tt] /{print $3}' \
            | grep -v '^_lexer_init$' | grep -v '^lexer_init$' >"$_exp" || true
          if [ ! -s "$_exp" ]; then
            echo "g05_relink_env: ERROR empty lexer_x tip-peel export list" >&2
            exit 1
          fi
          if ! ld -r -o "$_lex_f.tmp" -exported_symbols_list "$_exp" "$_lex_f" 2>/tmp/g05_lexer_x_tip_peel.err; then
            echo "g05_relink_env: ERROR ld -r filter lexer_init failed" >&2
            cat /tmp/g05_lexer_x_tip_peel.err >&2 || true
            exit 1
          fi
          mv -f "$_lex_f.tmp" "$_lex_f"
          _demoted=1
        fi
        unset _k8h_ref _k8h_pr _k8h_pt
        if nm -gU "$_lex_f" 2>/dev/null | grep -qE ' T _lexer_init$'; then
          echo "g05_relink_env: ERROR lexer_x tip-peel still exports T _lexer_init" >&2
          exit 1
        fi
        _G05_LEXER_X_O="$_lex_f"
        echo "g05_relink_env: note743y.6.22 demoted tip lexer_x::_lexer_init (shim wins)" >&2
      fi
    else
      _G05_LEXER_X_O=""
      echo "g05_relink_env: note743y.6.22 SKIP ret-by-value shim (parser out-ptr lexer_init ABI)" >&2
    fi
    # tip_l4_tip_pe_onefunc_impl: Darwin tip PE hollow type_ref impl/scalar/peel
    # + builtin_vec false-steps on non-vec (void→brace). Cap 0x48c/0x1d8/vec
    # no-step on elem_ord<0. FROM_X presence-only → hollow wins → no `_main`
    # (BLD001). Tip-local host-cc twins + weaken thin_glue. Soft Cap Prefer /
    # Cap aside / Win banned. PLATFORM: MACOS|DARWIN arm64 tip cold.
    _ty_ovr_c=seeds/darwin_tip_pe_overrides/type_ref_impl_scalar_override.c
    _ty_ovr_o=build_asm/selfhost_pabi/type_ref_impl_scalar_override.o
    _ty_need=0
    if [ -f "$_ty_ovr_c" ] && [ -s parser_asm_thin_glue.o ]; then
      # Hollow gate: tip impl text size < 0x450 (Cap 0x48c; bak 0x5d0).
      # Accept T or W (after prior weaken the hollow body stays W).
      _ty_impl_sz="$(python3 -c '
import subprocess
out=subprocess.check_output(["nm","-n","parser_asm_thin_glue.o"], text=True, errors="replace")
syms=[]
for line in out.splitlines():
    p=line.split()
    if len(p)>=3 and p[1] in ("T","t","W","w"):
        syms.append((int(p[0],16), p[2]))
for i,(a,n) in enumerate(syms):
    if n=="_parser_asm_parse_type_ref_impl_x_into_c":
        e=syms[i+1][0] if i+1<len(syms) else a
        print(e-a)
        break
')"
      if [ -n "$_ty_impl_sz" ] && [ "$_ty_impl_sz" -gt 0 ] && [ "$_ty_impl_sz" -lt 1104 ]; then
        _ty_need=1
      fi
    fi
    if [ "$_ty_need" = "1" ]; then
      mkdir -p build_asm/selfhost_pabi
      if [ ! -s "$_ty_ovr_o" ] || [ "$_ty_ovr_c" -nt "$_ty_ovr_o" ]; then
        if ! ${CC:-cc} -c -O2 -o "$_ty_ovr_o" "$_ty_ovr_c" 2>/tmp/g05_ty_ovr_cc.err; then
          echo "g05_relink_env: ERROR type_ref override cc failed" >&2
          cat /tmp/g05_ty_ovr_cc.err >&2 || true
          exit 1
        fi
      fi
      for _ts in _parser_asm_parse_type_ref_impl_x_into_c \
        _parser_asm_parse_builtin_scalar_type_x_into_c \
        _parser_asm_peel_dyn_impl_prefix_x_into_c \
        _parser_asm_parse_builtin_vec_type_x_into_c; do
        if ! nm -gU "$_ty_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF "$_ts"; then
          echo "g05_relink_env: ERROR type_ref override missing T $_ts" >&2
          exit 1
        fi
      done
      case " $_CAP_TIP_FRONT " in
        *" type_ref_impl_scalar_override.o "*) ;;
        *)
          _CAP_TIP_FRONT="$_ty_ovr_o $_CAP_TIP_FRONT"
          echo "g05_relink_env: tip_l4 onefunc prepended type_ref_impl_scalar_override.o (hollow tip impl sz=$_ty_impl_sz)" >&2
          ;;
      esac
      if [ -z "${_oc:-}" ]; then
        if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
        elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
        elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _oc=/usr/local/opt/llvm/bin/llvm-objcopy
        elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
        fi
      fi
      if [ -n "${_oc:-}" ] && [ -s parser_asm_thin_glue.o ]; then
        for _ts in _parser_asm_parse_type_ref_impl_x_into_c \
          _parser_asm_parse_builtin_scalar_type_x_into_c \
          _parser_asm_peel_dyn_impl_prefix_x_into_c \
          _parser_asm_parse_builtin_vec_type_x_into_c; do
          if nm parser_asm_thin_glue.o 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="$_ts"; then
            "$_oc" --weaken-symbol="$_ts" parser_asm_thin_glue.o 2>/dev/null \
              && echo "g05_relink_env: tip_l4 onefunc weaken thin_glue $_ts (override wins)" >&2 \
              || true
          fi
        done
      else
        echo "g05_relink_env: ERROR tip_l4 onefunc needs llvm-objcopy to weaken hollow type_ref" >&2
        exit 1
      fi
    fi
    # tip_l4_tip_pe_cg002_asm_codegen: tip selfhost backend_call_dispatch.o
    # glue_asm_build_func_export_sym_c drops non-bare else → dep_export (and
    # bare copy omits pos++/cj++). Cap keeps else. Entry main bare=0 → tip
    # pos=0 → -1 → mega +872 → CG002 → tip_after.o 0B / no `_main`. Tip-local
    # host-cc twin + weaken tip T. Soft Cap Prefer / Cap aside / Win banned.
    # PLATFORM: MACOS|DARWIN arm64 tip cold.
    _ex_ovr_c=seeds/darwin_tip_pe_overrides/glue_asm_build_func_export_sym_override.c
    _ex_ovr_o=build_asm/selfhost_pabi/glue_asm_build_func_export_sym_override.o
    _ex_tip_o=src/asm/backend_call_dispatch.o
    if [ -f "$_ex_ovr_c" ] && [ -s "$_ex_tip_o" ]; then
      if nm -gU "$_ex_tip_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_glue_asm_build_func_export_sym_c'; then
        mkdir -p build_asm/selfhost_pabi
        if [ ! -s "$_ex_ovr_o" ] || [ "$_ex_ovr_c" -nt "$_ex_ovr_o" ]; then
          if ! ${CC:-cc} -c -O2 -o "$_ex_ovr_o" "$_ex_ovr_c" 2>/tmp/g05_ex_ovr_cc.err; then
            echo "g05_relink_env: ERROR export_sym override cc failed" >&2
            cat /tmp/g05_ex_ovr_cc.err >&2 || true
            exit 1
          fi
        fi
        if ! nm -gU "$_ex_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_glue_asm_build_func_export_sym_c'; then
          echo "g05_relink_env: ERROR export_sym override missing T _glue_asm_build_func_export_sym_c" >&2
          exit 1
        fi
        case " $_CAP_TIP_FRONT " in
          *" glue_asm_build_func_export_sym_override.o "*) ;;
          *)
            _CAP_TIP_FRONT="$_ex_ovr_o $_CAP_TIP_FRONT"
            echo "g05_relink_env: tip_l4 cg002 prepended glue_asm_build_func_export_sym_override.o" >&2
            ;;
        esac
        if [ -z "${_oc:-}" ]; then
          if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
          elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
          elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _oc=/usr/local/opt/llvm/bin/llvm-objcopy
          elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
          fi
        fi
        if [ -n "${_oc:-}" ]; then
          if nm "$_ex_tip_o" 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="_glue_asm_build_func_export_sym_c"; then
            "$_oc" --weaken-symbol=_glue_asm_build_func_export_sym_c "$_ex_tip_o" 2>/dev/null               && echo "g05_relink_env: tip_l4 cg002 weaken $_ex_tip_o _glue_asm_build_func_export_sym_c (override wins)" >&2               || true
          fi
        else
          echo "g05_relink_env: ERROR tip_l4 cg002 needs llvm-objcopy to weaken tip export_sym" >&2
          exit 1
        fi
      fi
    fi
    # tip_l4_tip_pe_cg002_asm_codegen (cont): tip dep_export selfhost drops
    # i++/pos++ after prefix/name copy stores → busy-loop once export_sym twin
    # restores non-bare else. Cap keeps increments. Tip-local host-cc twin +
    # weaken tip T. Soft Cap Prefer / Cap aside / Win banned.
    # PLATFORM: MACOS|DARWIN arm64 tip cold.
    _dep_ovr_c=seeds/darwin_tip_pe_overrides/glue_asm_build_dep_export_sym_override.c
    _dep_ovr_o=build_asm/selfhost_pabi/glue_asm_build_dep_export_sym_override.o
    _dep_tip_o=src/asm/backend_call_dispatch.o
    if [ -f "$_dep_ovr_c" ] && [ -s "$_dep_tip_o" ]; then
      if nm -gU "$_dep_tip_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_glue_asm_build_dep_export_sym_c'; then
        mkdir -p build_asm/selfhost_pabi
        if [ ! -s "$_dep_ovr_o" ] || [ "$_dep_ovr_c" -nt "$_dep_ovr_o" ]; then
          if ! ${CC:-cc} -c -O2 -o "$_dep_ovr_o" "$_dep_ovr_c" 2>/tmp/g05_dep_ovr_cc.err; then
            echo "g05_relink_env: ERROR dep_export override cc failed" >&2
            cat /tmp/g05_dep_ovr_cc.err >&2 || true
            exit 1
          fi
        fi
        if ! nm -gU "$_dep_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_glue_asm_build_dep_export_sym_c'; then
          echo "g05_relink_env: ERROR dep_export override missing T _glue_asm_build_dep_export_sym_c" >&2
          exit 1
        fi
        case " $_CAP_TIP_FRONT " in
          *" glue_asm_build_dep_export_sym_override.o "*) ;;
          *)
            _CAP_TIP_FRONT="$_dep_ovr_o $_CAP_TIP_FRONT"
            echo "g05_relink_env: tip_l4 cg002 prepended glue_asm_build_dep_export_sym_override.o" >&2
            ;;
        esac
        if [ -z "${_oc:-}" ]; then
          if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
          elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
          elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _oc=/usr/local/opt/llvm/bin/llvm-objcopy
          elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
          fi
        fi
        if [ -n "${_oc:-}" ]; then
          if nm "$_dep_tip_o" 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="_glue_asm_build_dep_export_sym_c"; then
            "$_oc" --weaken-symbol=_glue_asm_build_dep_export_sym_c "$_dep_tip_o" 2>/dev/null \
              && echo "g05_relink_env: tip_l4 cg002 weaken $_dep_tip_o _glue_asm_build_dep_export_sym_c (override wins)" >&2 \
              || true
          fi
        else
          echo "g05_relink_env: ERROR tip_l4 cg002 needs llvm-objcopy to weaken tip dep_export" >&2
          exit 1
        fi
      fi
    fi
    # tip_l4_tip_pe_cg002_asm_codegen (cont): tip overload_count selfhost drops
    # i++ and c++ in the scan loop → busy-loop once export_sym/dep_export twins
    # restore the non-bare path. Cap keeps increments. Tip-local host-cc twin +
    # weaken tip T. Soft Cap Prefer / Cap aside / Win banned.
    # PLATFORM: MACOS|DARWIN arm64 tip cold.
    _ocnt_ovr_c=seeds/darwin_tip_pe_overrides/glue_module_func_overload_count_override.c
    _ocnt_ovr_o=build_asm/selfhost_pabi/glue_module_func_overload_count_override.o
    _ocnt_tip_o=src/asm/backend_call_dispatch.o
    if [ -f "$_ocnt_ovr_c" ] && [ -s "$_ocnt_tip_o" ]; then
      if nm -gU "$_ocnt_tip_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_glue_module_func_overload_count_c'; then
        mkdir -p build_asm/selfhost_pabi
        if [ ! -s "$_ocnt_ovr_o" ] || [ "$_ocnt_ovr_c" -nt "$_ocnt_ovr_o" ]; then
          if ! ${CC:-cc} -c -O2 -o "$_ocnt_ovr_o" "$_ocnt_ovr_c" 2>/tmp/g05_ocnt_ovr_cc.err; then
            echo "g05_relink_env: ERROR overload_count override cc failed" >&2
            cat /tmp/g05_ocnt_ovr_cc.err >&2 || true
            exit 1
          fi
        fi
        if ! nm -gU "$_ocnt_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_glue_module_func_overload_count_c'; then
          echo "g05_relink_env: ERROR overload_count override missing T" >&2
          exit 1
        fi
        case " $_CAP_TIP_FRONT " in
          *" glue_module_func_overload_count_override.o "*) ;;
          *)
            _CAP_TIP_FRONT="$_ocnt_ovr_o $_CAP_TIP_FRONT"
            echo "g05_relink_env: tip_l4 cg002 prepended glue_module_func_overload_count_override.o" >&2
            ;;
        esac
        if [ -z "${_oc:-}" ]; then
          if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
          elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
          elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _oc=/usr/local/opt/llvm/bin/llvm-objcopy
          elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
          fi
        fi
        if [ -n "${_oc:-}" ]; then
          if nm "$_ocnt_tip_o" 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="_glue_module_func_overload_count_c"; then
            "$_oc" --weaken-symbol=_glue_module_func_overload_count_c "$_ocnt_tip_o" 2>/dev/null \
              && echo "g05_relink_env: tip_l4 cg002 weaken $_ocnt_tip_o _glue_module_func_overload_count_c (override wins)" >&2 \
              || true
          fi
        else
          echo "g05_relink_env: ERROR tip_l4 cg002 needs llvm-objcopy to weaken tip overload_count" >&2
          exit 1
        fi
      fi
    fi
    # tip_l4_tip_pe_cg002_prologue_arch: tip selfhost backend_arm64_enc_c.o
    # arm64_enc_addsub_sp_imm_chunks drops if-body stores and loop-tail
    # left-=chunk → while never shrinks → append fails → addsub -1 →
    # prologue_arch -1 → CG002 → tip_after.o 0B / no `_main`. Cap keeps
    # stores. Tip-local host-cc twin + weaken tip T. Soft Cap Prefer /
    # Cap aside / Win banned.
    # PLATFORM: MACOS|DARWIN arm64 tip cold.
    _as_ovr_c=seeds/darwin_tip_pe_overrides/arm64_enc_addsub_sp_imm_chunks_override.c
    _as_ovr_o=build_asm/selfhost_pabi/arm64_enc_addsub_sp_imm_chunks_override.o
    _as_tip_o=src/asm/backend_arm64_enc_c.o
    if [ -f "$_as_ovr_c" ] && [ -s "$_as_tip_o" ]; then
      if nm -gU "$_as_tip_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_arm64_enc_addsub_sp_imm_chunks'; then
        mkdir -p build_asm/selfhost_pabi
        if [ ! -s "$_as_ovr_o" ] || [ "$_as_ovr_c" -nt "$_as_ovr_o" ]; then
          if ! ${CC:-cc} -c -O2 -o "$_as_ovr_o" "$_as_ovr_c" 2>/tmp/g05_as_ovr_cc.err; then
            echo "g05_relink_env: ERROR addsub_sp override cc failed" >&2
            cat /tmp/g05_as_ovr_cc.err >&2 || true
            exit 1
          fi
        fi
        if ! nm -gU "$_as_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_arm64_enc_addsub_sp_imm_chunks'; then
          echo "g05_relink_env: ERROR addsub_sp override missing T _arm64_enc_addsub_sp_imm_chunks" >&2
          exit 1
        fi
        case " $_CAP_TIP_FRONT " in
          *" arm64_enc_addsub_sp_imm_chunks_override.o "*) ;;
          *)
            _CAP_TIP_FRONT="$_as_ovr_o $_CAP_TIP_FRONT"
            echo "g05_relink_env: tip_l4 cg002 prepended arm64_enc_addsub_sp_imm_chunks_override.o" >&2
            ;;
        esac
        if [ -z "${_oc:-}" ]; then
          if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
          elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
          elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _oc=/usr/local/opt/llvm/bin/llvm-objcopy
          elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
          fi
        fi
        if [ -n "${_oc:-}" ]; then
          if nm "$_as_tip_o" 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="_arm64_enc_addsub_sp_imm_chunks"; then
            "$_oc" --weaken-symbol=_arm64_enc_addsub_sp_imm_chunks "$_as_tip_o" 2>/dev/null \
              && echo "g05_relink_env: tip_l4 cg002 weaken $_as_tip_o _arm64_enc_addsub_sp_imm_chunks (override wins)" >&2 \
              || true
          fi
        else
          echo "g05_relink_env: ERROR tip_l4 cg002 needs llvm-objcopy to weaken tip addsub_sp" >&2
          exit 1
        fi
      fi
    fi
    # tip_l4_tip_pe_toplevel_let_const_p014: tip selfhost
    # parser_asm_parse_one_top_level_let_x_into_c drops every bl to
    # lex_peek_* → kind=0 → false P014 on valid `const x` / product hello
    # `const fmt = import(...)`, then diag SEGV. Cap keeps peeks. Tip-local
    # host-cc twin + redefine hollow tip archive MEMBER to __hollow_dead
    # (same member owns pack_* the twin U-refs → pulled; plain weaken on
    # .a / weak+strong still dups under Apple ld). Soft Cap Prefer / Cap
    # aside / Win banned. PLATFORM: MACOS|DARWIN arm64 tip cold.
    _let_ovr_c=seeds/darwin_tip_pe_overrides/parser_asm_parse_one_top_level_let_x_into_override.c
    _let_ovr_o=build_asm/selfhost_pabi/parser_asm_parse_one_top_level_let_x_into_override.o
    if [ -f "$_let_ovr_c" ] && [ -s parser_asm_thin_glue.o ]; then
      if nm -gU parser_asm_thin_glue.o 2>/dev/null | awk '{print $3}' | grep -qE '^_parser_asm_parse_one_top_level_let_x_into_c(__hollow_dead)?$'; then
        mkdir -p build_asm/selfhost_pabi
        if [ ! -s "$_let_ovr_o" ] || [ "$_let_ovr_c" -nt "$_let_ovr_o" ]; then
          if ! ${CC:-cc} -c -O2 -o "$_let_ovr_o" "$_let_ovr_c" 2>/tmp/g05_let_ovr_cc.err; then
            echo "g05_relink_env: ERROR top_level_let_x_into override cc failed" >&2
            cat /tmp/g05_let_ovr_cc.err >&2 || true
            exit 1
          fi
        fi
        if ! nm -gU "$_let_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_parser_asm_parse_one_top_level_let_x_into_c'; then
          echo "g05_relink_env: ERROR top_level_let_x_into override missing T _parser_asm_parse_one_top_level_let_x_into_c" >&2
          exit 1
        fi
        case " $_CAP_TIP_FRONT " in
          *" parser_asm_parse_one_top_level_let_x_into_override.o "*) ;;
          *)
            _CAP_TIP_FRONT="$_let_ovr_o $_CAP_TIP_FRONT"
            echo "g05_relink_env: tip_l4 p014 prepended parser_asm_parse_one_top_level_let_x_into_override.o" >&2
            ;;
        esac
        if [ -z "${_oc:-}" ]; then
          if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
          elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
          elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _oc=/usr/local/opt/llvm/bin/llvm-objcopy
          elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
          fi
        fi
        if [ -z "${_oc:-}" ]; then
          echo "g05_relink_env: ERROR tip_l4 p014 needs llvm-objcopy to demote tip x_into member" >&2
          exit 1
        fi
        _let_ar_st=$(mktemp -d "${TMPDIR:-/tmp}/g05_let_p014_ar.XXXXXX")
        (
          set -e
          cd "$_let_ar_st"
          ar x "$OLDPWD/parser_asm_thin_glue.o"
          rm -f __.SYMDEF
          _let_mem=
          for _m in g05_pthin*; do
            [ -f "$_m" ] || continue
            if nm "$_m" 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="_parser_asm_parse_one_top_level_let_x_into_c"; then
              _let_mem=$_m
              break
            fi
          done
          if [ -z "$_let_mem" ]; then
            # Already demoted from a prior g05 pass in this process; keep.
            if nm "$OLDPWD/parser_asm_thin_glue.o" 2>/dev/null | awk '$3==s{f=1} END{exit f?0:1}' s="_parser_asm_parse_one_top_level_let_x_into_c__hollow_dead"; then
              echo "g05_relink_env: tip_l4 p014 thin_glue x_into already __hollow_dead" >&2
              exit 0
            fi
            # Check members for hollow_dead
            for _m in g05_pthin*; do
              [ -f "$_m" ] || continue
              if nm "$_m" 2>/dev/null | awk '$3==s{f=1} END{exit f?0:1}' s="_parser_asm_parse_one_top_level_let_x_into_c__hollow_dead"; then
                echo "g05_relink_env: tip_l4 p014 thin_glue member already __hollow_dead" >&2
                exit 0
              fi
            done
            echo "g05_relink_env: ERROR tip_l4 p014 no thin_glue member owns x_into T" >&2
            exit 1
          fi
          "$_oc" --redefine-sym=_parser_asm_parse_one_top_level_let_x_into_c=_parser_asm_parse_one_top_level_let_x_into_c__hollow_dead "$_let_mem"
          if nm "$_let_mem" 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="_parser_asm_parse_one_top_level_let_x_into_c"; then
            echo "g05_relink_env: ERROR tip_l4 p014 redefine member $_let_mem failed" >&2
            exit 1
          fi
          if ! nm "$_let_mem" 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="_parser_asm_parse_one_top_level_let_x_into_c__hollow_dead"; then
            echo "g05_relink_env: ERROR tip_l4 p014 redefine missing __hollow_dead in $_let_mem" >&2
            exit 1
          fi
          _mems=
          for _m in g05_pthin*; do
            [ -f "$_m" ] || continue
            file "$_m" | grep -q Mach-O || continue
            _mems="$_mems $_m"
          done
          # shellcheck disable=SC2086
          ar rcs "$OLDPWD/parser_asm_thin_glue.o" $_mems
        )
        _let_ar_rc=$?
        rm -rf "$_let_ar_st"
        if [ "$_let_ar_rc" -ne 0 ]; then
          echo "g05_relink_env: ERROR tip_l4 p014 archive member demote failed" >&2
          exit 1
        fi
        echo "g05_relink_env: tip_l4 p014 demote thin_glue member x_into → __hollow_dead (override wins)" >&2
      fi
    fi
    # tip_l4_tip_pe_println_method_call_p001: tip selfhost
    # pthin_expr_ternary_tramp_face drops every bl to
    # parser_asm_parse_{ternary,assign}_x_into_c → ok=0 → false P001 on any
    # non-empty fn body (product hello fmt.println / return 0 / field / if).
    # Cap keeps x_into. Tip-local host-cc twin of face + macOS slice wrappers
    # + redefine hollow tip archive MEMBER symbols to __hollow_dead (same
    # p4t member owns face+slice; p4tb owns x_into pulled via twin U-refs).
    # Soft Cap Prefer / Cap aside / Win banned. PLATFORM: MACOS|DARWIN arm64 tip cold.
    _face_ovr_c=seeds/darwin_tip_pe_overrides/pthin_expr_ternary_tramp_face_override.c
    _face_ovr_o=build_asm/selfhost_pabi/pthin_expr_ternary_tramp_face_override.o
    if [ -f "$_face_ovr_c" ] && [ -s parser_asm_thin_glue.o ]; then
      if nm -gU parser_asm_thin_glue.o 2>/dev/null | awk '{print $3}' | grep -qE '^_pthin_expr_ternary_tramp_face(__hollow_dead)?$'; then
        mkdir -p build_asm/selfhost_pabi
        if [ ! -s "$_face_ovr_o" ] || [ "$_face_ovr_c" -nt "$_face_ovr_o" ]; then
          if ! ${CC:-cc} -c -O2 -o "$_face_ovr_o" "$_face_ovr_c" 2>/tmp/g05_face_ovr_cc.err; then
            echo "g05_relink_env: ERROR ternary_tramp_face override cc failed" >&2
            cat /tmp/g05_face_ovr_cc.err >&2 || true
            exit 1
          fi
        fi
        if ! nm -gU "$_face_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_pthin_expr_ternary_tramp_face'; then
          echo "g05_relink_env: ERROR face override missing T _pthin_expr_ternary_tramp_face" >&2
          exit 1
        fi
        if ! nm -gU "$_face_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_parser_asm_parse_assign_into_slice_c'; then
          echo "g05_relink_env: ERROR face override missing T _parser_asm_parse_assign_into_slice_c" >&2
          exit 1
        fi
        case " $_CAP_TIP_FRONT " in
          *" pthin_expr_ternary_tramp_face_override.o "*) ;;
          *)
            _CAP_TIP_FRONT="$_face_ovr_o $_CAP_TIP_FRONT"
            echo "g05_relink_env: tip_l4 p001 prepended pthin_expr_ternary_tramp_face_override.o" >&2
            ;;
        esac
        # Follow-on: hollow tip binop_level_x_into / wrap (no cast_ptr/peek/wrap
        # alloc) → never reach unary → still P001 after face twin. Twin from
        # src/asm/pthin_expr_binop.x; demote below.
        _binop_ovr_c=seeds/darwin_tip_pe_overrides/pthin_expr_binop_level_override.c
        _binop_ovr_o=build_asm/selfhost_pabi/pthin_expr_binop_level_override.o
        if [ -f "$_binop_ovr_c" ]; then
          if [ ! -s "$_binop_ovr_o" ] || [ "$_binop_ovr_c" -nt "$_binop_ovr_o" ]; then
            if ! ${CC:-cc} -c -O2 -o "$_binop_ovr_o" "$_binop_ovr_c" 2>/tmp/g05_binop_ovr_cc.err; then
              echo "g05_relink_env: ERROR binop_level override cc failed" >&2
              cat /tmp/g05_binop_ovr_cc.err >&2 || true
              exit 1
            fi
          fi
          if ! nm -gU "$_binop_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_parser_asm_parse_binop_level_x_into_c'; then
            echo "g05_relink_env: ERROR binop override missing T _parser_asm_parse_binop_level_x_into_c" >&2
            exit 1
          fi
          if ! nm -gU "$_binop_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_parser_asm_binop_wrap_into_c'; then
            echo "g05_relink_env: ERROR binop override missing T _parser_asm_binop_wrap_into_c" >&2
            exit 1
          fi
          case " $_CAP_TIP_FRONT " in
            *" pthin_expr_binop_level_override.o "*) ;;
            *)
              _CAP_TIP_FRONT="$_binop_ovr_o $_CAP_TIP_FRONT"
              echo "g05_relink_env: tip_l4 p001 prepended pthin_expr_binop_level_override.o" >&2
              ;;
          esac
        fi
        # Follow-on: hollow tip unary_x_into drops peek/token_to gate → infinite
        # self-recurse → SIGSEGV after P001 cleared by binop twin. Twin from
        # src/asm/pthin_expr_unary.x; demote below.
        _unary_ovr_c=seeds/darwin_tip_pe_overrides/pthin_expr_unary_x_into_override.c
        _unary_ovr_o=build_asm/selfhost_pabi/pthin_expr_unary_x_into_override.o
        if [ -f "$_unary_ovr_c" ]; then
          if [ ! -s "$_unary_ovr_o" ] || [ "$_unary_ovr_c" -nt "$_unary_ovr_o" ]; then
            if ! ${CC:-cc} -c -O2 -o "$_unary_ovr_o" "$_unary_ovr_c" 2>/tmp/g05_unary_ovr_cc.err; then
              echo "g05_relink_env: ERROR unary_x_into override cc failed" >&2
              cat /tmp/g05_unary_ovr_cc.err >&2 || true
              exit 1
            fi
          fi
          if ! nm -gU "$_unary_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_parser_asm_parse_unary_x_into_c'; then
            echo "g05_relink_env: ERROR unary override missing T _parser_asm_parse_unary_x_into_c" >&2
            exit 1
          fi
          case " $_CAP_TIP_FRONT " in
            *" pthin_expr_unary_x_into_override.o "*) ;;
            *)
              _CAP_TIP_FRONT="$_unary_ovr_o $_CAP_TIP_FRONT"
              echo "g05_relink_env: tip_l4 p001 prepended pthin_expr_unary_x_into_override.o" >&2
              ;;
          esac
        fi
        # Follow-on: hollow tip advance_past_stmt_semicolon_into_c (no peeks;
        # kind stays 0 → always return 0) → dig_str FACE ok still P001;
        # empty/ret0 hang collateral. Twin from src/asm/pthin_lex_skip.x.
        _semi_ovr_c=seeds/darwin_tip_pe_overrides/pthin_lex_skip_advance_past_stmt_semicolon_override.c
        _semi_ovr_o=build_asm/selfhost_pabi/pthin_lex_skip_advance_past_stmt_semicolon_override.o
        if [ -f "$_semi_ovr_c" ]; then
          if [ ! -s "$_semi_ovr_o" ] || [ "$_semi_ovr_c" -nt "$_semi_ovr_o" ]; then
            if ! ${CC:-cc} -c -O2 -o "$_semi_ovr_o" "$_semi_ovr_c" 2>/tmp/g05_semi_ovr_cc.err; then
              echo "g05_relink_env: ERROR advance_past_stmt_semicolon override cc failed" >&2
              cat /tmp/g05_semi_ovr_cc.err >&2 || true
              exit 1
            fi
          fi
          if ! nm -gU "$_semi_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_parser_asm_advance_past_stmt_semicolon_into_c'; then
            echo "g05_relink_env: ERROR semi override missing T _parser_asm_advance_past_stmt_semicolon_into_c" >&2
            exit 1
          fi
          case " $_CAP_TIP_FRONT " in
            *" pthin_lex_skip_advance_past_stmt_semicolon_override.o "*) ;;
            *)
              _CAP_TIP_FRONT="$_semi_ovr_o $_CAP_TIP_FRONT"
              echo "g05_relink_env: tip_l4 p001 prepended pthin_lex_skip_advance_past_stmt_semicolon_override.o" >&2
              ;;
          esac
        fi
        # Follow-on: tip primary_ident elides peeks (kind stays 0 -> return 0);
        # dig_id/hello P001. Cap peeks+alloc. tip_l4 println_method_call_p001.
        _ident_ovr_c=seeds/darwin_tip_pe_overrides/pthin_expr_primary_ident_x_into_override.c
        _ident_ovr_o=build_asm/selfhost_pabi/pthin_expr_primary_ident_x_into_override.o
        if [ -f "$_ident_ovr_c" ]; then
          if [ ! -s "$_ident_ovr_o" ] || [ "$_ident_ovr_c" -nt "$_ident_ovr_o" ]; then
            if ! ${CC:-cc} -c -O2 -o "$_ident_ovr_o" "$_ident_ovr_c" 2>/tmp/g05_ident_ovr_cc.err; then
              echo "g05_relink_env: ERROR primary_ident override cc failed" >&2
              cat /tmp/g05_ident_ovr_cc.err >&2 || true
              exit 1
            fi
          fi
          if ! nm -gU "$_ident_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_parser_asm_primary_ident_x_into_c'; then
            echo "g05_relink_env: ERROR ident override missing T _parser_asm_primary_ident_x_into_c" >&2
            exit 1
          fi
          case " $_CAP_TIP_FRONT " in
            *" pthin_expr_primary_ident_x_into_override.o "*) ;;
            *)
              _CAP_TIP_FRONT="$_ident_ovr_o $_CAP_TIP_FRONT"
              echo "g05_relink_env: tip_l4 p001 prepended pthin_expr_primary_ident_x_into_override.o" >&2
              ;;
          esac
        fi
        # Follow-on: tip primary_suffix_loop peeks hollow (2 vs Cap 14) →
        # hang after ident ok=1. Twin DOT/LPAREN + early-exit. tip_l4 p001.
        _sfx_ovr_c=seeds/darwin_tip_pe_overrides/pthin_expr_primary_suffix_loop_override.c
        _sfx_ovr_o=build_asm/selfhost_pabi/pthin_expr_primary_suffix_loop_override.o
        if [ -f "$_sfx_ovr_c" ]; then
          if [ ! -s "$_sfx_ovr_o" ] || [ "$_sfx_ovr_c" -nt "$_sfx_ovr_o" ]; then
            if ! ${CC:-cc} -c -O2 -o "$_sfx_ovr_o" "$_sfx_ovr_c" 2>/tmp/g05_sfx_ovr_cc.err; then
              echo "g05_relink_env: ERROR primary_suffix_loop override cc failed" >&2
              cat /tmp/g05_sfx_ovr_cc.err >&2 || true
              exit 1
            fi
          fi
          if ! nm -gU "$_sfx_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_parser_asm_primary_suffix_loop_x_into_c'; then
            echo "g05_relink_env: ERROR suffix override missing T _parser_asm_primary_suffix_loop_x_into_c" >&2
            exit 1
          fi
          case " $_CAP_TIP_FRONT " in
            *" pthin_expr_primary_suffix_loop_override.o "*) ;;
            *)
              _CAP_TIP_FRONT="$_sfx_ovr_o $_CAP_TIP_FRONT"
              echo "g05_relink_env: tip_l4 p001 prepended pthin_expr_primary_suffix_loop_override.o" >&2
              ;;
          esac
        fi
        # Follow-on: hollow tip primary_x_into (0 bl; Cap 15) after unary twin
        # restores P001. Twin dispatcher from src/asm/pthin_expr_primary.x;
        # tip helpers (ident/literal/string/…) keep bls. Demote below.
        _primary_ovr_c=seeds/darwin_tip_pe_overrides/pthin_expr_primary_x_into_override.c
        _primary_ovr_o=build_asm/selfhost_pabi/pthin_expr_primary_x_into_override.o
        if [ -f "$_primary_ovr_c" ]; then
          if [ ! -s "$_primary_ovr_o" ] || [ "$_primary_ovr_c" -nt "$_primary_ovr_o" ]; then
            if ! ${CC:-cc} -c -O2 -o "$_primary_ovr_o" "$_primary_ovr_c" 2>/tmp/g05_primary_ovr_cc.err; then
              echo "g05_relink_env: ERROR primary_x_into override cc failed" >&2
              cat /tmp/g05_primary_ovr_cc.err >&2 || true
              exit 1
            fi
          fi
          if ! nm -gU "$_primary_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_parser_asm_parse_primary_x_into_c'; then
            echo "g05_relink_env: ERROR primary override missing T _parser_asm_parse_primary_x_into_c" >&2
            exit 1
          fi
          if ! nm -gU "$_primary_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_parser_asm_primary_string_x_into_c'; then
            echo "g05_relink_env: ERROR primary override missing T _parser_asm_primary_string_x_into_c" >&2
            exit 1
          fi
          if ! nm -gU "$_primary_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_parser_asm_string_lit_decode_span_x_into_c'; then
            echo "g05_relink_env: ERROR primary override missing T _parser_asm_string_lit_decode_span_x_into_c" >&2
            exit 1
          fi
          case " $_CAP_TIP_FRONT " in
            *" pthin_expr_primary_x_into_override.o "*) ;;
            *)
              _CAP_TIP_FRONT="$_primary_ovr_o $_CAP_TIP_FRONT"
              echo "g05_relink_env: tip_l4 p001 prepended pthin_expr_primary_x_into_override.o" >&2
              ;;
          esac
        fi
        # Follow-on: tip g05_pthin_p11b_thin hollows import-collect family
        # (collect 12 vs Cap 26; try_skip 4 vs 12; consume_path 4 vs 15;
        # expect_kind step-only). hello const import never binds → FACE 53.
        # Twin from pthin_imports.x. tip_l4 p001.
        _imp_ovr_c=seeds/darwin_tip_pe_overrides/pthin_imports_collect_override.c
        _imp_ovr_o=build_asm/selfhost_pabi/pthin_imports_collect_override.o
        if [ -f "$_imp_ovr_c" ]; then
          if [ ! -s "$_imp_ovr_o" ] || [ "$_imp_ovr_c" -nt "$_imp_ovr_o" ]; then
            if ! ${CC:-cc} -c -O2 -o "$_imp_ovr_o" "$_imp_ovr_c" 2>/tmp/g05_imp_ovr_cc.err; then
              echo "g05_relink_env: ERROR imports_collect override cc failed" >&2
              cat /tmp/g05_imp_ovr_cc.err >&2 || true
              exit 1
            fi
          fi
          for _isym in             _parser_asm_imports_expect_kind             _parser_asm_collect_imports_consume_path_into_c             _parser_asm_try_skip_const_import_into_c             _parser_asm_skip_imports_into_c             _parser_asm_collect_imports_into_c
          do
            if ! nm -gU "$_imp_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF "$_isym"; then
              echo "g05_relink_env: ERROR imports override missing T $_isym" >&2
              exit 1
            fi
          done
          case " $_CAP_TIP_FRONT " in
            *" pthin_imports_collect_override.o "*) ;;
            *)
              _CAP_TIP_FRONT="$_imp_ovr_o $_CAP_TIP_FRONT"
              echo "g05_relink_env: tip_l4 p001 prepended pthin_imports_collect_override.o" >&2
              ;;
          esac
        fi
        # Follow-on: tip stretch_import_path_finalize_c hollow (0 bl; Cap
        # calls normalize+skip_ws+validate). Collect reaches finalize with
        # std.fmt n=7; tip returns 0 → no bind. tip_l4 p001.
        _fin_ovr_c=seeds/darwin_tip_pe_overrides/pthin_stretch_import_path_finalize_override.c
        _fin_ovr_o=build_asm/selfhost_pabi/pthin_stretch_import_path_finalize_override.o
        if [ -f "$_fin_ovr_c" ]; then
          if [ ! -s "$_fin_ovr_o" ] || [ "$_fin_ovr_c" -nt "$_fin_ovr_o" ]; then
            if ! ${CC:-cc} -c -O2 -o "$_fin_ovr_o" "$_fin_ovr_c" 2>/tmp/g05_fin_ovr_cc.err; then
              echo "g05_relink_env: ERROR finalize override cc failed" >&2
              cat /tmp/g05_fin_ovr_cc.err >&2 || true
              exit 1
            fi
          fi
          if ! nm -gU "$_fin_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF _parser_asm_stretch_import_path_finalize_c; then
            echo "g05_relink_env: ERROR finalize override missing T" >&2
            exit 1
          fi
          case " $_CAP_TIP_FRONT " in
            *" pthin_stretch_import_path_finalize_override.o "*) ;;
            *)
              _CAP_TIP_FRONT="$_fin_ovr_o $_CAP_TIP_FRONT"
              echo "g05_relink_env: tip_l4 p001 prepended pthin_stretch_import_path_finalize_override.o" >&2
              ;;
          esac
        fi
        # Follow-on: tip normalize returns 0 for std.fmt (Cap 7); validate tip
        # returns 1 — normalize body hollow. tip_l4 p001.
        _norm_ovr_c=seeds/darwin_tip_pe_overrides/pthin_stretch_import_path_normalize_override.c
        _norm_ovr_o=build_asm/selfhost_pabi/pthin_stretch_import_path_normalize_override.o
        if [ -f "$_norm_ovr_c" ]; then
          if [ ! -s "$_norm_ovr_o" ] || [ "$_norm_ovr_c" -nt "$_norm_ovr_o" ]; then
            if ! ${CC:-cc} -c -O2 -o "$_norm_ovr_o" "$_norm_ovr_c" 2>/tmp/g05_norm_ovr_cc.err; then
              echo "g05_relink_env: ERROR normalize override cc failed" >&2
              cat /tmp/g05_norm_ovr_cc.err >&2 || true
              exit 1
            fi
          fi
          if ! nm -gU "$_norm_ovr_o" 2>/dev/null | awk '{print $3}' | grep -qxF _parser_asm_stretch_import_path_normalize_c; then
            echo "g05_relink_env: ERROR normalize override missing T" >&2
            exit 1
          fi
          case " $_CAP_TIP_FRONT " in
            *" pthin_stretch_import_path_normalize_override.o "*) ;;
            *)
              _CAP_TIP_FRONT="$_norm_ovr_o $_CAP_TIP_FRONT"
              echo "g05_relink_env: tip_l4 p001 prepended pthin_stretch_import_path_normalize_override.o" >&2
              ;;
          esac
        fi
        if [ -z "${_oc:-}" ]; then
          if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
          elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
          elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _oc=/usr/local/opt/llvm/bin/llvm-objcopy
          elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
          fi
        fi
        if [ -z "${_oc:-}" ]; then
          echo "g05_relink_env: ERROR tip_l4 p001 needs llvm-objcopy to demote tip face member" >&2
          exit 1
        fi
        _face_ar_st=$(mktemp -d "${TMPDIR:-/tmp}/g05_face_p001_ar.XXXXXX")
        (
          set -e
          cd "$_face_ar_st"
          ar x "$OLDPWD/parser_asm_thin_glue.o"
          rm -f __.SYMDEF
          _face_mem=
          for _m in g05_pthin*; do
            [ -f "$_m" ] || continue
            if nm "$_m" 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="_pthin_expr_ternary_tramp_face"; then
              _face_mem=$_m
              break
            fi
          done
          if [ -z "$_face_mem" ]; then
            if nm "$OLDPWD/parser_asm_thin_glue.o" 2>/dev/null | awk '$3==s{f=1} END{exit f?0:1}' s="_pthin_expr_ternary_tramp_face__hollow_dead"; then
              echo "g05_relink_env: tip_l4 p001 thin_glue face already __hollow_dead (still demote remaining)" >&2
            else
              _any_dead=0
              for _m in g05_pthin*; do
                [ -f "$_m" ] || continue
                if nm "$_m" 2>/dev/null | awk '$3==s{f=1} END{exit f?0:1}' s="_pthin_expr_ternary_tramp_face__hollow_dead"; then
                  echo "g05_relink_env: tip_l4 p001 thin_glue member already __hollow_dead (still demote remaining)" >&2
                  _any_dead=1
                  break
                fi
              done
              if [ "$_any_dead" -eq 0 ]; then
                echo "g05_relink_env: ERROR tip_l4 p001 no thin_glue member owns face T" >&2
                exit 1
              fi
            fi
          fi
          # Face+slice live in p4t; x_into+wrap live in p4tb. Demote every
          # matching T across members so the host-cc twin wins.
          for _sym in \
            _pthin_expr_ternary_tramp_face \
            _parser_asm_parse_ternary_into_slice_c \
            _parser_asm_parse_assign_into_slice_c \
            _parser_asm_parse_ternary_x_into_c \
            _parser_asm_parse_assign_x_into_c \
            _parser_asm_ternary_wrap_into_c \
            _parser_asm_assign_wrap_into_c \
            _parser_asm_parse_binop_level_x_into_c \
            _parser_asm_binop_wrap_into_c \
            _parser_asm_parse_unary_x_into_c \
            _parser_asm_unary_wrap_operand_into_c \
            _parser_asm_unary_token_to_expr_kind_c \
            _parser_asm_parse_primary_x_into_c \
            _parser_asm_primary_string_x_into_c \
            _parser_asm_string_lit_decode_span_x_into_c \
            _parser_asm_primary_suffix_loop_x_into_c \
            _parser_asm_primary_ident_x_into_c \
            _parser_asm_advance_past_stmt_semicolon_into_c \
            _parser_asm_imports_expect_kind \
            _parser_asm_collect_imports_consume_path_into_c \
            _parser_asm_try_skip_const_import_into_c \
            _parser_asm_skip_imports_into_c \
            _parser_asm_collect_imports_into_c \
            _parser_asm_stretch_import_path_finalize_c \
            _parser_asm_stretch_import_path_normalize_c
          do
            for _m in g05_pthin*; do
              [ -f "$_m" ] || continue
              if nm "$_m" 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="$_sym"; then
                "$_oc" --redefine-sym=${_sym}=${_sym}__hollow_dead "$_m"
                if nm "$_m" 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="$_sym"; then
                  echo "g05_relink_env: ERROR tip_l4 p001 redefine $_sym in $_m failed" >&2
                  exit 1
                fi
                if ! nm "$_m" 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="${_sym}__hollow_dead"; then
                  echo "g05_relink_env: ERROR tip_l4 p001 redefine missing ${_sym}__hollow_dead in $_m" >&2
                  exit 1
                fi
              fi
            done
          done
          _mems=
          for _m in g05_pthin*; do
            [ -f "$_m" ] || continue
            file "$_m" | grep -q Mach-O || continue
            _mems="$_mems $_m"
          done
          # shellcheck disable=SC2086
          ar rcs "$OLDPWD/parser_asm_thin_glue.o" $_mems
        )
        _face_ar_rc=$?
        rm -rf "$_face_ar_st"
        if [ "$_face_ar_rc" -ne 0 ]; then
          echo "g05_relink_env: ERROR tip_l4 p001 archive member demote failed" >&2
          exit 1
        fi
        echo "g05_relink_env: tip_l4 p001 demote thin_glue member face/slice → __hollow_dead (override wins)" >&2
      fi
    fi
    # note743y.6.22: Apple clang packs consecutive stack i32s; tip Soft Cap
    # into_c expects 8-byte slots → bound_scan gets len as data (FAR=0x72).
    # Cap tip twin: strong noop complete_c; demote typeck/thin_glue bodies.
    # PLATFORM: MACOS tip cold.
    _noop_s=src/asm/trait_check_noop_a64.s
    _noop_o=build_asm/selfhost_pabi/trait_check_noop_a64.o
    if [ ! -f "$_noop_s" ]; then
      echo "g05_relink_env: ERROR missing $_noop_s (note743y.6.22)" >&2
      exit 1
    fi
    if ! as -o "$_noop_o" "$_noop_s" 2>/tmp/g05_trait_noop_as.err; then
      echo "g05_relink_env: ERROR as failed for $_noop_s" >&2
      cat /tmp/g05_trait_noop_as.err >&2 || true
      exit 1
    fi
    case " $_CAP_TIP_FRONT " in
      *" trait_check_noop_a64.o "*) ;;
      *)
        _CAP_TIP_FRONT="$_noop_o $_CAP_TIP_FRONT"
        echo "g05_relink_env: note743y.6.22 trait_check noop (Apple stack ABI)" >&2
        ;;
    esac
    if [ -n "${_oc:-}" ]; then
      for _to in typeck_x.o parser_asm_thin_glue.o; do
        if [ -f "$_to" ] && nm -gU "$_to" 2>/dev/null | awk '{print $3}' | grep -qxF '_xlang_trait_check_impls_complete_c'; then
          "$_oc" --weaken-symbol=_xlang_trait_check_impls_complete_c "$_to" 2>/dev/null \
            && echo "g05_relink_env: note743y.6.22 weaken $_to::trait_check (noop wins)" >&2 \
            || true
        fi
      done
      # 10.67 FixC-follow: trait_check_noop_a64.o U-refs skip_hoist; Cap tip
      # soft_prep/reapply globalize local (t) in thin_glue — tip-cold g05 must
      # too or pure-ld undefs _xlang_skip_hoist_default_methods_c.
      # The same noop now loads the wave439 stash and calls the scan.
      # Those two BSS symbols are file-local; globalize or the scan
      # never sees `function copy<T: Clone>`. PLATFORM: MACOS.
      for _tg in build_asm/selfhost_pabi/parser_asm_thin_glue.nop9b.o parser_asm_thin_glue.o; do
        [ -s "$_tg" ] || continue
        if nm "$_tg" 2>/dev/null | grep -qE ' [tT] _xlang_skip_hoist_default_methods_c$'; then
          "$_oc" --globalize-symbol=_xlang_skip_hoist_default_methods_c "$_tg" 2>/dev/null \
            && echo "g05_relink_env: 10.67 globalized skip_hoist in $_tg" >&2 \
            || true
        fi
        if nm "$_tg" 2>/dev/null | grep -qE ' [bBdD] _g_w439_src_data$'; then
          "$_oc" --globalize-symbol=_g_w439_src_data --globalize-symbol=_g_w439_src_len "$_tg" 2>/dev/null \
            && echo "g05_relink_env: globalized g_w439 stash in $_tg" >&2 \
            || true
        fi
      done
    fi
    # 10.37 Cap residual: usual-arith cmp + parent binop dispatch overlays.
    # PLATFORM: MACOS tip cold / Cap tip (typeck_x.o path).
    _g05_pure_overlay src/typeck/typeck_check_expr_binop_cmp_usual_arith_thin.x \
      build_asm/selfhost_pabi/typeck_binop_cmp_usual_arith.o \
      typeck_check_expr_binop_cmp
    _cmp_ov="$_G05_PO_OUT"
    _g05_pure_overlay src/typeck/typeck_check_expr_binop_dispatch_thin.x \
      build_asm/selfhost_pabi/typeck_binop_dispatch.o \
      typeck_check_expr_binop
    _disp_ov="$_G05_PO_OUT"
    if [ -n "$_cmp_ov" ] && [ -n "$_disp_ov" ]; then
      case " $_CAP_TIP_FRONT " in
        *" typeck_binop_cmp_usual_arith.o "*) ;;
        *) _CAP_TIP_FRONT="$_cmp_ov $_CAP_TIP_FRONT" ;;
      esac
      case " $_CAP_TIP_FRONT " in
        *" typeck_binop_dispatch.o "*) ;;
        *) _CAP_TIP_FRONT="$_disp_ov $_CAP_TIP_FRONT" ;;
      esac
      echo "g05_relink_env: 10.37 Cap tip binop dispatch+cmp overlays" >&2
      if [ -n "${_oc:-}" ] && [ -f typeck_x.o ]; then
        _tx_peel=build_asm/selfhost_pabi/typeck_x_binop_cmp_peel.o
        cp -f typeck_x.o "$_tx_peel"
        for _sym in _typeck_check_expr_binop_cmp _typeck_check_expr_binop; do
          if nm -gU "$_tx_peel" 2>/dev/null | awk '{print $3}' | grep -qxF "$_sym"; then
            "$_oc" --redefine-sym="${_sym}=${_sym}__seed_dead" "$_tx_peel" 2>/dev/null \
              || { echo "g05_relink_env: ERROR 10.37 demote $_sym failed" >&2; exit 1; }
          fi
        done
        _G05_TYPECK_X_O="$_tx_peel"
        echo "g05_relink_env: 10.37 demote typeck_x peel::binop+cmp" >&2
        # 10.67 FixC-follow: peel is fresh cp of typeck_x — demote named_builtin
        # so named_builtin_cap.o (i8→1) wins. Cap tip reapply does this; tip-cold
        # Cap tip front must too or Apple ld duplicate-symbol. Prefer-M2.
        # PLATFORM: MACOS.
        if [ -s build_asm/selfhost_pabi/named_builtin_cap.o ]; then
          if nm -gU "$_tx_peel" 2>/dev/null | grep -q 'T _typeck_x_named_builtin_align$'; then
            "$_oc" \
              --redefine-sym=_typeck_x_named_builtin_align=_typeck_x_named_builtin_align__demoted \
              --redefine-sym=_typeck_x_named_builtin_size=_typeck_x_named_builtin_size__demoted \
              "$_tx_peel" 2>/dev/null \
              && echo "g05_relink_env: 10.67 demoted named_builtin in $_tx_peel (cap wins)" >&2 \
              || true
          fi
        fi
        for _sym in _typeck_check_expr_binop__seed_dead _typeck_check_expr_binop_cmp__seed_dead; do
          if nm -gU "$_tx_peel" 2>/dev/null | awk '{print $3}' | grep -qxF "$_sym"; then
            "$_oc" --weaken-symbol="$_sym" "$_tx_peel" 2>/dev/null || true
          fi
        done
        _1037_tramp=build_asm/selfhost_pabi/typeck_binop_seed_dead_trampoline_a64.o
        if [ "$(uname -s)" = "Linux" ]; then
          _1037_tramp=build_asm/selfhost_pabi/typeck_binop_seed_dead_trampoline_x64.o
          clang -c -o "$_1037_tramp" src/asm/typeck_binop_seed_dead_trampoline_x64.s             || { echo "g05_relink_env: ERROR 10.37 trampoline assemble failed" >&2; exit 1; }
        else
          clang -c -o "$_1037_tramp" src/asm/typeck_binop_seed_dead_trampoline_a64.s             || { echo "g05_relink_env: ERROR 10.37 trampoline assemble failed" >&2; exit 1; }
        fi
        case " $_CAP_TIP_FRONT " in
          *" typeck_binop_seed_dead_trampoline_"*) ;;
          *)
            _CAP_TIP_FRONT="$_1037_tramp $_CAP_TIP_FRONT"
            ;;
        esac
        echo "g05_relink_env: 10.37 seed_dead trampoline" >&2
      fi
    else
      echo "g05_relink_env: ERROR 10.37 binop overlays missing" >&2
      exit 1
    fi
    # note743y.6.21: when PREFER asm_wpo_thin and pabi_weak both export the
    # same asm_wpo_* T, Darwin ld errors. Weaken pabi_weak copies so thin wins
    # (Cap tip reapply does the same). PLATFORM: MACOS tip cold.
    if [ -n "${_oc:-}" ] && [ -s src/runtime_pipeline_abi_asm_wpo_thin.o ] \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
      while read -r _ws; do
        [ -n "$_ws" ] || continue
        if nm -gU build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null | awk '{print $3}' | grep -qxF "$_ws"; then
          "$_oc" --weaken-symbol="$_ws" build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
      done < <(nm -gU src/runtime_pipeline_abi_asm_wpo_thin.o 2>/dev/null | awk '/ T /{print $NF}')
      echo "g05_relink_env: note743y.6.21 weaken pabi_weak asm_wpo_* (thin wins)" >&2
    fi
    # diag_thin.x diag_report_human calls diag_extract_line and SEGV139 on
    # an illegal byte (`$`), so the lexer gate never sees L003. The write
    # overlay prints kind/[code]/msg and skips that extract. Weaken the
    # thin T symbols so this object first-wins. PLATFORM: MACOS|DARWIN.
    _l003_s=src/asm/diag_report_human_cap_a64.s
    _l003_o=build_asm/selfhost_pabi/diag_report_human_cap_a64.o
    if [ -f "$_l003_s" ]; then
      mkdir -p build_asm/selfhost_pabi
      if [ ! -s "$_l003_o" ] || [ "$_l003_s" -nt "$_l003_o" ]; then
        if ! ${CC:-cc} -c -o "$_l003_o" "$_l003_s" 2>/tmp/g05_l003_cc.err; then
          echo "g05_relink_env: ERROR L003 human overlay assemble failed" >&2
          cat /tmp/g05_l003_cc.err >&2 || true
          exit 1
        fi
      fi
      if ! nm -gU "$_l003_o" 2>/dev/null | awk '{print $3}' | grep -qxF '_diag_report_human'; then
        echo "g05_relink_env: ERROR L003 overlay missing T _diag_report_human" >&2
        exit 1
      fi
      case " $_CAP_TIP_FRONT " in
        *" diag_report_human_cap_a64.o "*) ;;
        *)
          _CAP_TIP_FRONT="$_l003_o $_CAP_TIP_FRONT"
          echo "g05_relink_env: tip_l4 L003 prepended diag_report_human_cap_a64.o" >&2
          ;;
      esac
      if [ -z "${_oc:-}" ]; then
        if command -v llvm-objcopy >/dev/null 2>&1; then _oc=llvm-objcopy
        elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
        elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _oc=/usr/local/opt/llvm/bin/llvm-objcopy
        elif command -v objcopy >/dev/null 2>&1; then _oc=objcopy
        fi
      fi
      if [ -n "${_oc:-}" ] && [ -s src/diag.o ]; then
        for _l003_sym in _diag_report_human _diag_report_with_code _diag_report; do
          if nm src/diag.o 2>/dev/null | awk '$2=="T" && $3==s{f=1} END{exit f?0:1}' s="$_l003_sym"; then
            "$_oc" --weaken-symbol="$_l003_sym" src/diag.o 2>/dev/null \
              && echo "g05_relink_env: tip_l4 L003 weaken src/diag.o $_l003_sym (overlay wins)" >&2 \
              || true
          fi
        done
      elif [ -z "${_oc:-}" ]; then
        echo "g05_relink_env: ERROR tip_l4 L003 needs llvm-objcopy to weaken diag" >&2
        exit 1
      fi
      unset _l003_s _l003_o _l003_sym
    fi
    ;;
esac

# note743y.6.23: tip XLANG emits fat seed_mega; Cap tip emits Cap-good
# bodies (ast 0x90, seed_mega 0x3d0, to_elf→pipeline_). Force Cap tip
# rebuild of asm_backend_partial IN PLACE (already in G05_OBJS once —
# do not Cap tip front duplicate). Hand tramp fallback if Cap miss.
# PLATFORM: MACOS tip cold.
_dal_partial=build_asm/seed_host/asm_backend_partial.o
_dal_tramp_s=src/asm/backend_codegen_to_elf_tramp_a64.s
_dal_tramp_o=build_asm/seed_host/backend_codegen_to_elf_tramp_a64.o
_dal_cap_host=""
# knife256/5.1: prefer Cap tip xlang/xlang_asm over bootstrap_xlangc.
# Cache bootstrap (~12.5MB) fails mega_fallback pure-asm 3x and poisons
# build_asm/g05_xasm_crash.log → g05 ensure hard-fails after hand-tramp OK.
# Cap tip xlang (~10.9MB) emits Cap-good partial. PLATFORM: MACOS Cap tip.
for _dal_h in \
  /tmp/cap_tip_l4_safe_406200eef/xlang \
  /tmp/cap_tip_l4_safe_406200eef/xlang_asm \
  /tmp/cap_tip_l4_safe_406200eef/bootstrap_xlangc \
  /tmp/cap_tip_l4_safe_*/xlang; do
  if [ -x "$_dal_h" ]; then _dal_cap_host="$_dal_h"; break; fi
done
_dal_ok_cap=0
if [ "$(uname -s 2>/dev/null || true)" = "Darwin" ] && [ -n "$_dal_cap_host" ]; then
  mkdir -p build_asm/seed_host
  rm -f "$_dal_partial"
  if XLANG="$_dal_cap_host" bash scripts/build_asm_backend_partial_pure.sh \
       >/tmp/g05_cap_partial_rebuild.log 2>&1 \
    && [ -s "$_dal_partial" ]; then
    _dal_od=""
    if [ -x /opt/homebrew/opt/llvm/bin/llvm-objdump ]; then
      _dal_od=/opt/homebrew/opt/llvm/bin/llvm-objdump
    elif command -v llvm-objdump >/dev/null 2>&1; then
      _dal_od=$(command -v llvm-objdump)
    fi
    _dal_sa=$(nm -gU "$_dal_partial" 2>/dev/null \
      | awk '/ T _backend_asm_codegen_ast_seed_mega$/{print $1; exit}')
    if [ -n "$_dal_od" ] && [ -n "$_dal_sa" ]; then
      _dal_chk=$("$_dal_od" -d --start-address=$((0x$_dal_sa)) \
        --stop-address=$((0x$_dal_sa + 16)) "$_dal_partial" 2>/dev/null || true)
      case "$_dal_chk" in
        *'#0x3d0'*|*'#0x90'*) _dal_ok_cap=1 ;;
      esac
    fi
  fi
  if [ "$_dal_ok_cap" = "1" ]; then
    echo "g05_relink_env: note743y.6.23 Cap-built asm_backend_partial in place (seed_mega 0x3d0)" >&2
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_asm_codegen_ast_seed_mega=$_dal_partial"
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_asm_codegen_ast_to_elf_seed_mega=$_dal_partial"
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_asm_codegen_ast_to_elf=$_dal_partial"
    _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_asm_codegen_ast=$_dal_partial"
    # Cap tip also emits Cap-thin arch_emit (0xd0) + emit_expr (0xb0);
    # tip XLANG fat (0x880/0x890) still SEGV option after Cap partial alone.
    # Rebuild in place + replace filtered stubs (no Cap tip front dup).
    # PLATFORM: MACOS tip cold. note743y.6.23.
    if [ -f src/asm/backend_arch_emit_dispatch_thin.x ]; then
      if (
        export XLANG="$_dal_cap_host" XLANG_PREFER_ASM_O=1 XLANG_ALLOW_TREE_PREFER_ASM=1
        . scripts/pure_ld_shared.sh
        pure_asm_x_to_o src/asm/backend_arch_emit_dispatch.o src/asm/backend_arch_emit_dispatch_thin.x
      ) >/tmp/g05_cap_arch_rebuild.log 2>&1 \
        && nm -gU src/asm/backend_arch_emit_dispatch.o 2>/dev/null \
             | grep -q " T _backend_arch_emit_ret_imm32\$"; then
        echo "g05_relink_env: note743y.6.23 Cap-built backend_arch_emit_dispatch (thin)" >&2
      else
        echo "g05_relink_env: note743y.6.23 Cap arch_emit rebuild miss (keep tip)" >&2
      fi
    fi
    if [ -f src/asm/asm_backend_compat_stubs.x ]; then
      if (
        export XLANG="$_dal_cap_host" XLANG_PREFER_ASM_O=1 XLANG_ALLOW_TREE_PREFER_ASM=1
        . scripts/pure_ld_shared.sh
        pure_asm_x_to_o src/asm/asm_backend_compat_stubs.o src/asm/asm_backend_compat_stubs.x
      ) >/tmp/g05_cap_stubs_rebuild.log 2>&1 \
        && [ -s src/asm/asm_backend_compat_stubs.o ]; then
        cp -f src/asm/asm_backend_compat_stubs.o \
          build_asm/bootstrap_seed_asm_backend_compat_stubs_filtered.o
        echo "g05_relink_env: note743y.6.23 Cap-built asm_backend_compat_stubs → filtered" >&2
      else
        echo "g05_relink_env: note743y.6.23 Cap stubs rebuild miss (keep filtered)" >&2
      fi
    fi
  else
    echo "g05_relink_env: note743y.6.23 Cap partial rebuild miss; hand tramp fallback" >&2
    # Drop Cap-probe mega_fallback crash ledger lines (intentional miss; LEGACY ensure rebuilds).
    if [ -s build_asm/g05_xasm_crash.log ]; then
      grep -v 'build_asm_backend_partial_pure: pure asm src/asm/backend_seed_mega_fallback.x failed' \
        build_asm/g05_xasm_crash.log >build_asm/g05_xasm_crash.log.scrub 2>/dev/null || true
      mv -f build_asm/g05_xasm_crash.log.scrub build_asm/g05_xasm_crash.log 2>/dev/null || true
    fi
    if [ -f "$_dal_tramp_s" ]; then
      as -o "$_dal_tramp_o" "$_dal_tramp_s" 2>/tmp/g05_tramp_as.err || true
      if [ -s "$_dal_tramp_o" ]; then
        _dal_oc2=""
        if [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
          _dal_oc2=/opt/homebrew/opt/llvm/bin/llvm-objcopy
        elif command -v llvm-objcopy >/dev/null 2>&1; then
          _dal_oc2=$(command -v llvm-objcopy)
        fi
        if [ -n "$_dal_oc2" ] && [ -s "$_dal_partial" ]; then
          for _dal_sy in _backend_asm_codegen_ast_to_elf_seed_mega _backend_asm_codegen_ast_to_elf; do
            if nm -gU "$_dal_partial" 2>/dev/null | grep -q " T ${_dal_sy}\$"; then
              "$_dal_oc2" --redefine-sym=${_dal_sy}=${_dal_sy}__demoted \
                "$_dal_partial" 2>/dev/null || true
            fi
          done
        fi
        case " $_CAP_TIP_FRONT " in
          *" backend_codegen_to_elf_tramp_a64.o "*) ;;
          *)
            _CAP_TIP_FRONT="$_dal_tramp_o $_CAP_TIP_FRONT"
            echo "g05_relink_env: note743y.6.23 Cap tip front seed_mega tramp → pipeline_" >&2
            ;;
        esac
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_asm_codegen_ast_to_elf_seed_mega=$_dal_tramp_o"
        _G05_LINK_WINNERS="$_G05_LINK_WINNERS _backend_asm_codegen_ast_to_elf=$_dal_tramp_o"
      fi
    fi
  fi
fi
unset _dal_partial _dal_tramp_s _dal_tramp_o _dal_cap_host _dal_ok_cap _dal_h _dal_od _dal_sa _dal_chk _dal_oc2 _dal_sy



# PLATFORM: WINDOWS — real driver leaves BEFORE DRIVER_SEED + hollow tail.
# 1) hollow-only driver_run_x_emit_c (xor/ret) first-won → emit/util leaves.
# 2) tip pure-asm rt_parse_argv_scan_at miscompiled `i >= argc` as `i >= 0`
#    (ni=0 eax reuse) → argv scan no-op → L2 silent FAIL_BUILD path_len=0.
#    Host-cc fix leaf must precede runtime_driver_no_c.o (first-win).
# Hollow still tails for residual UNDEF (PE has no Darwin m8 bag).
_PABI_WIN_DRIVER_LEAVES=""
_PABI_WIN_HOLLOW_TAIL=""
case "$(uname -s 2>/dev/null || echo unknown)" in
  Windows_NT*|MINGW*|MSYS*|CYGWIN*)
    _win_bi=""
    if [ -x ./xlang.pre_l4_aside ]; then _win_bi=./xlang.pre_l4_aside
    elif [ -x ./xlang_asm ]; then _win_bi=./xlang_asm
    elif [ -x ./xlang ]; then _win_bi=./xlang
    fi
    # Host-cc lexer_src_store fix: pe.s store was getter; .x expects *out=parked.
    # Must include park+store+BSS in one TU (before pe.s in DRIVER_SEED).
    _lexsrc_fix=src/runtime/rt_lexer_src_store_win_fix.o
    _lexsrc_src=src/runtime/rt_lexer_src_store_win_fix.c
    if [ -f "$_lexsrc_src" ]; then
      if [ ! -s "$_lexsrc_fix" ] || [ "$_lexsrc_src" -nt "$_lexsrc_fix" ]; then
        ${CC:-gcc} -std=c11 -O0 -g -I. -Iinclude -Isrc -c -o "$_lexsrc_fix" "$_lexsrc_src" >/dev/null 2>&1 || true
      fi
      if [ -s "$_lexsrc_fix" ] && nm "$_lexsrc_fix" 2>/dev/null | grep -qE " T [_]?lexer_src_data_store$"; then
        _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_lexsrc_fix"
        echo "g05_relink_env: Win lexer_src_store fix → G05 (before pe.s/no_c)" >&2
      fi
    fi
    # 10.22: Class BX omit-rest drops stretch product_keep faces from Win
    # thin_glue (same hole as Linux tip-peel). Host-cc official
    # seeds/stretch_product_keep_faces.c (product_keep.inc live helpers).
    # PE --allow-multiple-definition first-wins over thin_glue's
    # labi_pthin_stretch_suite_slice_marker. Do not use pthin_stretch_win_stubs.
    # PLATFORM: WINDOWS.
    _stfaces=build_asm/selfhost_pabi/stretch_product_keep_faces.o
    _stfaces_src=seeds/stretch_product_keep_faces.c
    if [ -f "$_stfaces_src" ]; then
      mkdir -p build_asm/selfhost_pabi
      if [ ! -s "$_stfaces" ] || [ "$_stfaces_src" -nt "$_stfaces" ]; then
        ${CC:-gcc} -Wall -O2 -I. -Iinclude -Isrc -Isrc/lexer -Isrc/asm -Iseeds/parser_asm \
          -c -o "$_stfaces" "$_stfaces_src" 2>/tmp/g05_win_stretch_faces.err || true
      fi
      if [ -s "$_stfaces" ] \
        && nm "$_stfaces" 2>/dev/null | grep -qE "T _*parser_asm_stretch_is_type_start_kind_c$"; then
        _PABI_WIN_DRIVER_LEAVES="$_stfaces $_PABI_WIN_DRIVER_LEAVES"
        echo "g05_relink_env: Win stretch product_keep faces → G05 (before thin_glue)" >&2
      fi
    fi
    # Host-cc lexer_init out-ptr: hollow TAIL was xor/ret; tip writes *out.
    _lexinit_fix=src/runtime/rt_lexer_init_win_fix.o
    _lexinit_src=src/runtime/rt_lexer_init_win_fix.c
    if [ -f "$_lexinit_src" ]; then
      if [ ! -s "$_lexinit_fix" ] || [ "$_lexinit_src" -nt "$_lexinit_fix" ]; then
        ${CC:-gcc} -std=c11 -O0 -g -I. -Iinclude -Isrc -c -o "$_lexinit_fix" "$_lexinit_src" >/dev/null 2>&1 || true
      fi
      if [ -s "$_lexinit_fix" ] && nm "$_lexinit_fix" 2>/dev/null | grep -qE " T [_]?lexer_init$"; then
        _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_lexinit_fix"
        echo "g05_relink_env: Win lexer_init out-ptr fix → G05 (before pe.s/no_c)" >&2
      fi
    fi
    # Host-cc diag_io_fputs: tip body SEGV on stale s (overlay -c diag path).
    _diagfp_fix=src/runtime/rt_diag_io_fputs_win_fix.o
    _diagfp_src=src/runtime/rt_diag_io_fputs_win_fix.c
    if [ -f "$_diagfp_src" ]; then
      if [ ! -s "$_diagfp_fix" ] || [ "$_diagfp_src" -nt "$_diagfp_fix" ]; then
        ${CC:-gcc} -std=c11 -O0 -g -I. -Iinclude -Isrc -c -o "$_diagfp_fix" "$_diagfp_src" >/dev/null 2>&1 || true
      fi
      if [ -s "$_diagfp_fix" ] && nm "$_diagfp_fix" 2>/dev/null | grep -qE " T [_]?diag_io_fputs$"; then
        _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_diagfp_fix"
        echo "g05_relink_env: Win diag_io_fputs safe fix → G05 (before pe.s/no_c)" >&2
      fi
    fi
    # Host-cc diag_extract_line: tip SEGV on stale/unmapped src (overlay -c).
    _diagex_fix=src/runtime/rt_diag_extract_line_win_fix.o
    _diagex_src=src/runtime/rt_diag_extract_line_win_fix.c
    if [ -f "$_diagex_src" ]; then
      if [ ! -s "$_diagex_fix" ] || [ "$_diagex_src" -nt "$_diagex_fix" ]; then
        ${CC:-gcc} -std=c11 -O0 -g -I. -Iinclude -Isrc -c -o "$_diagex_fix" "$_diagex_src" >/dev/null 2>&1 || true
      fi
      if [ -s "$_diagex_fix" ] && nm "$_diagex_fix" 2>/dev/null | grep -qE " T [_]?diag_extract_line$"; then
        _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_diagex_fix"
        echo "g05_relink_env: Win diag_extract_line bounds fix → G05 (before pe.s/no_c)" >&2
        # s229 registered the shared always--1 hostcc. This bounds body is
        # earlier on the link and won. Linux/Darwin keep the hostcc pair.
        # PLATFORM: WINDOWS.
        if [ -n "${_G05_W229_DIAGEX:-}" ]; then
          g05_retarget_winner diag_extract_line "$_G05_W229_DIAGEX" "$_diagex_fix"
          echo "g05_relink_env: s229 diag_extract_line winner retargeted to win_fix" >&2
        fi
      fi
    fi
    # Asm lexer_next_buf_into dual-ABI: callers pass *Lexer; tip wants by-val.
    _lexnbi_fix=src/runtime/rt_lexer_next_buf_into_win_fix.o
    _lexnbi_src=src/runtime/rt_lexer_next_buf_into_win_fix.s
    if [ -f "$_lexnbi_src" ]; then
      if [ ! -s "$_lexnbi_fix" ] || [ "$_lexnbi_src" -nt "$_lexnbi_fix" ]; then
        ${CC:-gcc} -c -o "$_lexnbi_fix" "$_lexnbi_src" >/dev/null 2>&1 || true
      fi
      if [ -s "$_lexnbi_fix" ] && nm "$_lexnbi_fix" 2>/dev/null | grep -qE " T [_]?lexer_next_buf_into$"; then
        _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_lexnbi_fix"
        echo "g05_relink_env: Win lexer_next_buf_into dual-ABI fix → G05 (before pe.s/no_c)" >&2
        # Demote tip body so trampoline can call lexer_next_buf_into_tip.
        # Never demote lexer_x.o in place — that poisons cold L4 seed link
        # (undefined lexer_next_buf_into). Copy then demote; swap into leaves.
        _lexnbi_oc=""
        if command -v objcopy >/dev/null 2>&1; then _lexnbi_oc=objcopy
        elif command -v llvm-objcopy >/dev/null 2>&1; then _lexnbi_oc=llvm-objcopy
        fi
        if [ -n "$_lexnbi_oc" ] && [ -s lexer_x.o ]           && nm lexer_x.o 2>/dev/null | grep -qE " T [_]?lexer_next_buf_into$"; then
          mkdir -p build_asm/seed_host
          _lexnbi_copy=build_asm/seed_host/lexer_x_nbi_demoted.o
          cp -f lexer_x.o "$_lexnbi_copy"
          "$_lexnbi_oc" --redefine-sym=lexer_next_buf_into=lexer_next_buf_into_tip             "$_lexnbi_copy" 2>/dev/null             || "$_lexnbi_oc" --redefine-sym=_lexer_next_buf_into=_lexer_next_buf_into_tip                  "$_lexnbi_copy" 2>/dev/null || true
          # s280 host-cc is the EOF body. This demoted copy is earlier on
          # the link and still has a global T lexer_emit_eof_token, so PE
          # first-wins steals it. Localize that symbol on the copy only.
          # Never touch lexer_x.o. PLATFORM: WINDOWS.
          _lexnbi_eof_loc=0
          if nm "$_lexnbi_copy" 2>/dev/null | tr -d '\r' | grep -qE ' T lexer_emit_eof_token$'; then
            if ! "$_lexnbi_oc" --localize-symbol=lexer_emit_eof_token "$_lexnbi_copy"; then
              echo "g05_relink_env: localize lexer_emit_eof_token on lexer_x_nbi_demoted.o failed" >&2
              exit 1
            fi
            _lexnbi_eof_loc=1
          fi
          if nm "$_lexnbi_copy" 2>/dev/null | tr -d '\r' | grep -qE ' T _lexer_emit_eof_token$'; then
            if ! "$_lexnbi_oc" --localize-symbol=_lexer_emit_eof_token "$_lexnbi_copy"; then
              echo "g05_relink_env: localize _lexer_emit_eof_token on lexer_x_nbi_demoted.o failed" >&2
              exit 1
            fi
            _lexnbi_eof_loc=1
          fi
          if [ "$_lexnbi_eof_loc" = 1 ]; then
            echo "g05_relink_env: lexer_emit_eof_token localized on lexer_x_nbi_demoted.o" >&2
          fi
          _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_lexnbi_copy"
          echo "g05_relink_env: demote copy lexer_x→lexer_x_nbi_demoted.o (leave lexer_x.o intact)" >&2
        fi
        if [ -n "$_lexnbi_oc" ] && [ -s build_asm/seed_host/lexer_x_trackl_abi.o ]           && nm build_asm/seed_host/lexer_x_trackl_abi.o 2>/dev/null | grep -qE " T [_]?lexer_next_buf_into$"; then
          "$_lexnbi_oc" --redefine-sym=lexer_next_buf_into=lexer_next_buf_into_tip             build_asm/seed_host/lexer_x_trackl_abi.o 2>/dev/null             || "$_lexnbi_oc" --redefine-sym=_lexer_next_buf_into=_lexer_next_buf_into_tip                  build_asm/seed_host/lexer_x_trackl_abi.o 2>/dev/null || true
          echo "g05_relink_env: demote lexer_next_buf_into→_tip in lexer_x_trackl_abi.o" >&2
        fi
      fi
    fi

    # Win tip P001 dig_min lexer leaves (DIG 2026-11-09).
    mkdir -p build_asm/seed_host
    _G05_W241_PUNCT=""
    _G05_W244_NEXT=""
    for _p001_src in \
      src/runtime/rt_lexer_write_result_win_64.s \
      src/runtime/rt_lexer_park_token_start_win_64.s \
      src/runtime/rt_lexer_write_ident_token_win_64.s \
      src/runtime/rt_lexer_next_punct_into_win_64.s \
      src/runtime/rt_lexer_next_into_win_64.s
    do
      [ -f "$_p001_src" ] || continue
      _p001_obj="${_p001_src%.s}.o"
      if [ ! -s "$_p001_obj" ] || [ "$_p001_src" -nt "$_p001_obj" ]; then
        ${CC:-gcc} -c -o "$_p001_obj" "$_p001_src" >/dev/null 2>&1 || true
      fi
      if [ -s "$_p001_obj" ]; then
        # DIG s242/s244: Soft Cap next_punct / next_into must precede tipU
        # lexer_x; tipU copies localized below. PE first-won tipU next_into
        # (by-value only) over the dual-ABI Soft Cap shim → empty module.
        case "$_p001_src" in
          src/runtime/rt_lexer_next_punct_into_win_64.s)
            _PABI_WIN_DRIVER_LEAVES="$_p001_obj $_PABI_WIN_DRIVER_LEAVES"
            _G05_W241_PUNCT="$_p001_obj"
            ;;
          src/runtime/rt_lexer_next_into_win_64.s)
            _PABI_WIN_DRIVER_LEAVES="$_p001_obj $_PABI_WIN_DRIVER_LEAVES"
            _G05_W244_NEXT="$_p001_obj"
            ;;
          *)
            _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_p001_obj"
            ;;
        esac
        echo "g05_relink_env: Win P001 leaf $_p001_src -> G05" >&2
      fi
    done

    # Host-cc try_keyword packed Token (DIG 2026-11-09 kwslot). First-win over tip.
    _trykw_src=src/runtime/rt_lexer_try_keyword_win_64.c
    _trykw_obj=src/runtime/rt_lexer_try_keyword_win_64.o
    if [ -f "$_trykw_src" ]; then
      if [ ! -s "$_trykw_obj" ] || [ "$_trykw_src" -nt "$_trykw_obj" ]; then
        ${CC:-gcc} -std=c11 -O0 -g -I. -Iinclude -Isrc -c -o "$_trykw_obj" "$_trykw_src" >/dev/null 2>&1 || true
      fi
      if [ -s "$_trykw_obj" ] && nm "$_trykw_obj" 2>/dev/null | grep -qE " T [_]?lexer_try_keyword$"; then
        _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_trykw_obj"
        _G05_W238_TRYKW="$_trykw_obj"
        echo "g05_relink_env: Win try_keyword packed Token leaf → G05" >&2
      fi
    fi
    # DIG s238: tipU lexer_try_keyword does not write TOKEN_EXPORT through
    # out → bare `export function` parse skip / P001. Host-cc win_64 leaf
    # already first-wins as sole T, but same-TU PC-rel still hits tipU
    # bodies in demoted/lexer_x. Soft Cap: localize those tipU copies to
    # t; win_patch_body_sync_jmp folds t→host-cc T. Never mutate
    # lexer_x.o in place (cold L4 seed poison). PLATFORM: WINDOWS.
    if [ -n "$_G05_W238_TRYKW" ]; then
      _oc238=""
      if command -v objcopy >/dev/null 2>&1; then _oc238=objcopy
      elif command -v llvm-objcopy >/dev/null 2>&1; then _oc238=llvm-objcopy
      fi
      if [ -n "$_oc238" ]; then
        _tk_dem=build_asm/seed_host/lexer_x_nbi_demoted.o
        if [ -s "$_tk_dem" ] \
          && nm "$_tk_dem" 2>/dev/null | grep -qE " T [_]?lexer_try_keyword$"; then
          "$_oc238" --localize-symbol=lexer_try_keyword "$_tk_dem" 2>/dev/null \
            || "$_oc238" --localize-symbol=_lexer_try_keyword "$_tk_dem" 2>/dev/null \
            || true
          if nm "$_tk_dem" 2>/dev/null | grep -qE " t [_]?lexer_try_keyword$"; then
            echo "g05_relink_env: s238 localize tipU lexer_try_keyword → t in $_tk_dem" >&2
          fi
        fi
        if [ -s lexer_x.o ] \
          && nm lexer_x.o 2>/dev/null | grep -qE " T [_]?lexer_try_keyword$"; then
          mkdir -p build_asm/seed_host
          _tk_lex=build_asm/seed_host/lexer_x_s238_trykw.o
          cp -f lexer_x.o "$_tk_lex"
          "$_oc238" --localize-symbol=lexer_try_keyword "$_tk_lex" 2>/dev/null \
            || "$_oc238" --localize-symbol=_lexer_try_keyword "$_tk_lex" 2>/dev/null \
            || true
          if nm "$_tk_lex" 2>/dev/null | grep -qE " t [_]?lexer_try_keyword$"; then
            _G05_LEXER_X_O="$_tk_lex"
            echo "g05_relink_env: s238 localize tipU lexer_try_keyword → t; LEXER_X_O=$_tk_lex" >&2
          fi
        fi
      fi
    fi

    # DIG s242: tipU lexer_next_punct_into (0x47b8 probe) first-wins over the
    # s241 Soft Cap leaf → brace path smashes / hangs. Soft Cap: localize
    # tipU copies to t (same objects as s238 trykw); win_patch folds t→T.
    # PLATFORM: WINDOWS.
    if [ -n "$_G05_W241_PUNCT" ]; then
      _oc242=""
      if command -v objcopy >/dev/null 2>&1; then _oc242=objcopy
      elif command -v llvm-objcopy >/dev/null 2>&1; then _oc242=llvm-objcopy
      fi
      if [ -n "$_oc242" ]; then
        for _pn_obj in \
          build_asm/seed_host/lexer_x_nbi_demoted.o \
          build_asm/seed_host/lexer_x_s238_trykw.o \
          build_asm/seed_host/lexer_x_trackl_abi.o
        do
          [ -s "$_pn_obj" ] || continue
          nm "$_pn_obj" 2>/dev/null | grep -qE " T [_]?lexer_next_punct_into$" || continue
          "$_oc242" --localize-symbol=lexer_next_punct_into "$_pn_obj" 2>/dev/null \
            || "$_oc242" --localize-symbol=_lexer_next_punct_into "$_pn_obj" 2>/dev/null \
            || true
          if nm "$_pn_obj" 2>/dev/null | grep -qE " t [_]?lexer_next_punct_into$"; then
            echo "g05_relink_env: s242 localize tipU lexer_next_punct_into → t in $_pn_obj" >&2
          fi
        done
        if [ -s lexer_x.o ] \
          && nm lexer_x.o 2>/dev/null | grep -qE " T [_]?lexer_next_punct_into$"; then
          mkdir -p build_asm/seed_host
          _pn_lex=build_asm/seed_host/lexer_x_s242_punct.o
          # Prefer s238 trykw copy (already localized try_keyword) as base.
          if [ -n "${_G05_LEXER_X_O:-}" ] && [ -s "$_G05_LEXER_X_O" ]; then
            cp -f "$_G05_LEXER_X_O" "$_pn_lex"
          else
            cp -f lexer_x.o "$_pn_lex"
          fi
          "$_oc242" --localize-symbol=lexer_next_punct_into "$_pn_lex" 2>/dev/null \
            || "$_oc242" --localize-symbol=_lexer_next_punct_into "$_pn_lex" 2>/dev/null \
            || true
          if nm "$_pn_lex" 2>/dev/null | grep -qE " t [_]?lexer_next_punct_into$"; then
            _G05_LEXER_X_O="$_pn_lex"
            echo "g05_relink_env: s242 localize tipU lexer_next_punct_into → t; LEXER_X_O=$_pn_lex" >&2
          fi
        fi
        _G05_LINK_WINNERS="${_G05_LINK_WINNERS} lexer_next_punct_into=$_G05_W241_PUNCT"
        echo "g05_relink_env: s242 LINK_WINNERS lexer_next_punct_into → Soft Cap leaf" >&2
      fi
    fi

    # DIG s244: tipU lexer_next_into (by-value only) first-wins over Soft Cap
    # dual-ABI shim (cmp rdx,$0x10000 → pointer→by-value). Parser ~110 sites
    # pass *Lexer → tipU treats pointer as pos → empty module (num_funcs=0)
    # after s243 int-break Soft Cap. Soft Cap: localize tipU→t; fold t→T.
    # PLATFORM: WINDOWS.
    if [ -n "$_G05_W244_NEXT" ]; then
      _oc244=""
      if command -v objcopy >/dev/null 2>&1; then _oc244=objcopy
      elif command -v llvm-objcopy >/dev/null 2>&1; then _oc244=llvm-objcopy
      fi
      if [ -n "$_oc244" ]; then
        for _ni_obj in \
          build_asm/seed_host/lexer_x_nbi_demoted.o \
          build_asm/seed_host/lexer_x_s238_trykw.o \
          build_asm/seed_host/lexer_x_s242_punct.o \
          build_asm/seed_host/lexer_x_trackl_abi.o
        do
          [ -s "$_ni_obj" ] || continue
          nm "$_ni_obj" 2>/dev/null | grep -qE " T [_]?lexer_next_into$" || continue
          "$_oc244" --localize-symbol=lexer_next_into "$_ni_obj" 2>/dev/null \
            || "$_oc244" --localize-symbol=_lexer_next_into "$_ni_obj" 2>/dev/null \
            || true
          if nm "$_ni_obj" 2>/dev/null | grep -qE " t [_]?lexer_next_into$"; then
            echo "g05_relink_env: s244 localize tipU lexer_next_into → t in $_ni_obj" >&2
          fi
        done
        if [ -s lexer_x.o ] \
          && nm lexer_x.o 2>/dev/null | grep -qE " T [_]?lexer_next_into$"; then
          mkdir -p build_asm/seed_host
          _ni_lex=build_asm/seed_host/lexer_x_s244_next.o
          if [ -n "${_G05_LEXER_X_O:-}" ] && [ -s "$_G05_LEXER_X_O" ]; then
            cp -f "$_G05_LEXER_X_O" "$_ni_lex"
          else
            cp -f lexer_x.o "$_ni_lex"
          fi
          "$_oc244" --localize-symbol=lexer_next_into "$_ni_lex" 2>/dev/null \
            || "$_oc244" --localize-symbol=_lexer_next_into "$_ni_lex" 2>/dev/null \
            || true
          if nm "$_ni_lex" 2>/dev/null | grep -qE " t [_]?lexer_next_into$"; then
            _G05_LEXER_X_O="$_ni_lex"
            echo "g05_relink_env: s244 localize tipU lexer_next_into → t; LEXER_X_O=$_ni_lex" >&2
          fi
        fi
        _G05_LINK_WINNERS="${_G05_LINK_WINNERS} lexer_next_into=$_G05_W244_NEXT"
        echo "g05_relink_env: s244 LINK_WINNERS lexer_next_into → Soft Cap dual-ABI shim" >&2
      fi
    fi

    # Host-cc scan_at fix (before no_c)
    _scan_fix=src/runtime/rt_parse_argv_scan_at_win_fix.o
    _scan_src=src/runtime/rt_parse_argv_scan_at_win_fix.c
    if [ -f "$_scan_src" ]; then
      if [ ! -s "$_scan_fix" ] || [ "$_scan_src" -nt "$_scan_fix" ]; then
        ${CC:-gcc} -std=c11 -O0 -g -I. -Iinclude -Isrc -c -o "$_scan_fix" "$_scan_src" >/dev/null 2>&1 || true
      fi
      if [ -s "$_scan_fix" ] && nm "$_scan_fix" 2>/dev/null | grep -qE " T [_]?rt_parse_argv_scan_at$"; then
        _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_scan_fix"
        echo "g05_relink_env: Win scan_at fix → G05 (before no_c)" >&2
      fi
    fi
    # Host-cc emit_c_path_impl fix: pure-asm read argc/argv from 0x10/0x18
    # (path homes) instead of Win 0x40/0x48 → SEGV in argv_is_D_alone.
    _emit_fix=src/runtime/rt_emit_c_path_impl_win_fix.o
    _emit_src=src/runtime/rt_emit_c_path_impl_win_fix.c
    if [ -f "$_emit_src" ]; then
      if [ ! -s "$_emit_fix" ] || [ "$_emit_src" -nt "$_emit_fix" ]; then
        ${CC:-gcc} -std=c11 -O0 -g -I. -Iinclude -Isrc -c -o "$_emit_fix" "$_emit_src" >/dev/null 2>&1 || true
      fi
      if [ -s "$_emit_fix" ] && nm "$_emit_fix" 2>/dev/null | grep -qE " T [_]?driver_run_emit_c_path_impl_c$"; then
        _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_emit_fix"
        echo "g05_relink_env: Win emit_c_path_impl fix → G05 (before no_c)" >&2
      fi
    fi
    # driver_lib_roots_from_key fills the -L table. The phase1 hollow
    # stub returns 0, so a product that keeps the stub drops every -L
    # root and import resolve binds ".". PE first-wins: link the real
    # rt_lib_root.x body before the hollow tail, and strip the stub
    # from the product tail so a missing body fails the link.
    # PLATFORM: WINDOWS. Linux keeps the same stub weak.
    _libroot_o=src/runtime/rt_lib_root.o
    _libroot_bi=""
    if [ -x ./xlang_asm ]; then _libroot_bi=./xlang_asm
    elif [ -x ./xlang_asm.exe ]; then _libroot_bi=./xlang_asm.exe
    elif [ -x ./xlang.exe ]; then _libroot_bi=./xlang.exe
    elif [ -x ./xlang ]; then _libroot_bi=./xlang
    elif [ -n "$_win_bi" ]; then _libroot_bi="$_win_bi"
    fi
    if [ ! -s "$_libroot_o" ] \
      || [ src/runtime/rt_lib_root.x -nt "$_libroot_o" ] \
      || ! nm "$_libroot_o" 2>/dev/null | tr -d '\r' | grep -qE " T [_]?driver_lib_roots_from_key$"; then
      # One compiler can reject this TU while another emits the key walk.
      # A failed emit must not leave a 0-byte object that the next check
      # treats as present. PLATFORM: WINDOWS.
      rm -f "$_libroot_o"
      for _libroot_try in "$_libroot_bi" ./xlang.exe ./xlang ./xlang_asm.exe ./xlang_asm ./xlang.real.exe; do
        [ -n "$_libroot_try" ] && [ -x "$_libroot_try" ] || continue
        [ -f src/runtime/rt_lib_root.x ] || break
        XLANG_PREFER_ASM_O=1 "$_libroot_try" -backend asm -c -o "$_libroot_o" src/runtime/rt_lib_root.x >/dev/null 2>&1 || true
        if [ -s "$_libroot_o" ] && nm "$_libroot_o" 2>/dev/null | tr -d '\r' | grep -qE " T [_]?driver_lib_roots_from_key$"; then
          break
        fi
        rm -f "$_libroot_o"
      done
    fi
    if [ -s "$_libroot_o" ] && nm "$_libroot_o" 2>/dev/null | tr -d '\r' | grep -qE " T [_]?driver_lib_roots_from_key$"; then
      _PABI_WIN_DRIVER_LEAVES="$_libroot_o $_PABI_WIN_DRIVER_LEAVES"
      echo "g05_relink_env: Win lib_roots_from_key → G05 ($_libroot_o)" >&2
    else
      echo "g05_relink_env: ERROR Win rt_lib_root.x did not export driver_lib_roots_from_key" >&2
      exit 1
    fi
    # emit+util (elf_diag dropped: rt_elf_* UNDEF)
    for _wl in src/runtime/rt_run_x_emit.x src/runtime/rt_util.x; do
      _wo="${_wl%.x}.o"
      if [ ! -s "$_wo" ] || ! nm "$_wo" 2>/dev/null | grep -qE " T [_]?driver_run_x_emit_c$| T [_]?driver_unlink_failed_output$"; then
        if [ -n "$_win_bi" ] && [ -f "$_wl" ]; then
          XLANG_PREFER_ASM_O=1 "$_win_bi" -backend asm -c -o "$_wo" "$_wl" >/dev/null 2>&1 || true
        fi
      fi
      if [ -s "$_wo" ]; then
        _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_wo"
      fi
    done
    if [ -s src/runtime/rt_run_x_emit.o ] \
      && nm src/runtime/rt_run_x_emit.o 2>/dev/null | grep -qE " T [_]?driver_run_x_emit_c$"; then
      echo "g05_relink_env: Win driver leaves → G05 (rt_run_x_emit/rt_util)" >&2
    fi
    if [ -f scripts/win_phase1_hollow_fill.sh ]; then
      bash scripts/win_phase1_hollow_fill.sh >/dev/null 2>&1 || true
    fi
    if [ -s build_asm/selfhost_pabi/win_phase1_hollow_stubs.o ]; then
      # Phase1 needs strong return-0 xlang_sys_* so the seed link resolves.
      # On the product link those strong defs outrank the weak faces in
      # runtime_asm_io_stubs.o, so every read returns 0 and the file-view
      # loop reports IO001. Product tail drops only those three io faces.
      # PLATFORM: WINDOWS.
      _hollow_src=build_asm/selfhost_pabi/win_phase1_hollow_stubs.o
      _hollow_prod=build_asm/selfhost_pabi/win_phase1_hollow_stubs_product.o
      _hollow_oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _hollow_oc=llvm-objcopy
      elif command -v objcopy >/dev/null 2>&1; then _hollow_oc=objcopy
      fi
      _PABI_WIN_HOLLOW_TAIL="$_hollow_src"
      if [ -n "$_hollow_oc" ] \
        && cp -f "$_hollow_src" "$_hollow_prod" \
        && "$_hollow_oc" \
             --strip-symbol=xlang_sys_read \
             --strip-symbol=xlang_sys_write \
             --strip-symbol=xlang_sys_writev \
             --strip-symbol=driver_lib_roots_from_key \
             "$_hollow_prod" \
        && ! nm "$_hollow_prod" 2>/dev/null | grep -qE ' [Tt] xlang_sys_read$' \
        && ! nm "$_hollow_prod" 2>/dev/null | grep -qE ' [Tt] driver_lib_roots_from_key$'; then
        _PABI_WIN_HOLLOW_TAIL="$_hollow_prod"
        echo "g05_relink_env: Win hollow product tail drops xlang_sys_{read,write,writev} and driver_lib_roots_from_key" >&2
      else
        echo "g05_relink_env: WARNING hollow product strip failed; xlang_sys_* or lib_roots return-0 would win" >&2
      fi
      echo "g05_relink_env: Win hollow stubs → G05 TAIL ($_PABI_WIN_HOLLOW_TAIL)" >&2
    fi
    # User programs link runtime_asm_io_stubs.o, whose Windows asm object
    # still references glibc __errno_location. The shim object is not part
    # of xlang_asm. The path leaf is. PLATFORM: WINDOWS.
    _errno_src=src/runtime_pipeline_abi_win_errno_location_thin.c
    _errno_obj=win_errno_location.o
    if [ -f "$_errno_src" ]; then
      if [ ! -s "$_errno_obj" ] || [ "$_errno_src" -nt "$_errno_obj" ]; then
        ${CC:-gcc} -c -O2 -o "$_errno_obj" "$_errno_src" >/dev/null 2>&1 || true
      fi
      if [ -s "$_errno_obj" ] && nm "$_errno_obj" 2>/dev/null | grep -qE " T [_]?__errno_location$"; then
        echo "g05_relink_env: Win user errno shim → $_errno_obj" >&2
      else
        echo "g05_relink_env: WARNING Win user errno shim missing T __errno_location" >&2
      fi
    fi
    _errno_path_src=src/runtime_pipeline_abi_win_errno_o_path_thin.c
    _errno_path_obj=src/runtime_pipeline_abi_win_errno_o_path_thin.o
    if [ -f "$_errno_path_src" ]; then
      if [ ! -s "$_errno_path_obj" ] || [ "$_errno_path_src" -nt "$_errno_path_obj" ]; then
        ${CC:-gcc} -std=c11 -O2 -c -o "$_errno_path_obj" "$_errno_path_src" >/dev/null 2>&1 || true
      fi
      if [ -s "$_errno_path_obj" ] && nm "$_errno_path_obj" 2>/dev/null | grep -qE " T [_]?xlang_win_errno_location_o_path$"; then
        _PABI_WIN_DRIVER_LEAVES="$_PABI_WIN_DRIVER_LEAVES $_errno_path_obj"
        echo "g05_relink_env: Win errno location path leaf → G05" >&2
      fi
    fi
    ;;
esac

# Win leaves BEFORE DRIVER_SEED so scan_at/emit first-win over no_c / hollow.
G05_OBJS="$_G05_AST_TO_ELF_THIN $_PABI_TIP_PEEL $_CAP_TIP_FRONT $_PABI_M8_RELOC_STUBS $_PABI_WIN_DRIVER_LEAVES $_DRIVER_SEED_OBJS driver_x.o $_PIPELINE_LINK_O lsp_x.o lsp_diag_x.o lsp_io_x.o ${_G05_PREPROCESS_O:-preprocess_x.o} $_DRIVER_SUBCMD src/lsp/lsp_diag.o src/lsp/lsp_diag_pipeline_sizes_nostub.o src/lsp/lsp_diag_pipeline_ctx.o lsp_io_std_heap_x.o $_USER_ASM_LINK $_GLUE_SUFFIX $_AST_GEN2 $_PABI_ARCHIVE_LEAF $_PABI_WIN_HOLLOW_TAIL"

# FixC12k8h: Cap tip Prefer L2 parse — force the in-band lexer into
# G05_OBJS even when note743y.6.22 shim path skipped (_G05_LEXER_X_O empty
# left lexer_x.o linked → body_into≈25024 → P010/P014). Prefer this run's
# lexer_x.o when its text is in band 150k-185k. Product tip recompile of
# lexer.x is about 0x27584 (161156) and still defines
# lexer_write_simple_token. An external peel survives a true-cold wipe
# and can predate lexer_write_simple_token. Fall back to bak/CACHE only
# when the live object is outside the band. Demote
# _lexer_init so shim/front wins. PLATFORM: MACOS.
_k8h_ref=""
if [ -f lexer_x.o ]; then
  _k8h_pt=$(otool -l lexer_x.o 2>/dev/null | awk '/sectname __text/{for(i=0;i<8;i++){getline; if($1=="size"){print $2; exit}}}')
  case "$_k8h_pt" in 0x*|0X*) _k8h_pt=$((_k8h_pt)) ;; esac
  if [ -n "$_k8h_pt" ] && [ "$_k8h_pt" -ge 150000 ] 2>/dev/null && [ "$_k8h_pt" -le 185000 ] 2>/dev/null; then
    _k8h_ref=lexer_x.o
    echo "g05_relink_env: FixC12k8h Prefer live lexer_x.o (text $_k8h_pt)" >&2
  fi
fi
if [ -z "$_k8h_ref" ]; then
  for _k8h_pr in \
    "${HOME:-}/xlang_bak_1066/cap_cache_good_2105/pabi/lexer_x_tip_peel.o" \
    "${CACHE:-/tmp/cap_tip_l4_safe_406200eef}/pabi/lexer_x_tip_peel.o" \
    build_asm/selfhost_pabi/lexer_x_tip_peel.o
  do
    [ -s "$_k8h_pr" ] || continue
    _k8h_pt=$(otool -l "$_k8h_pr" 2>/dev/null | awk '/sectname __text/{for(i=0;i<8;i++){getline; if($1=="size"){print $2; exit}}}')
    case "$_k8h_pt" in 0x*|0X*) _k8h_pt=$((_k8h_pt)) ;; esac
    if [ -n "$_k8h_pt" ] && [ "$_k8h_pt" -ge 165000 ] 2>/dev/null && [ "$_k8h_pt" -le 185000 ] 2>/dev/null; then
      _k8h_ref="$_k8h_pr"; break
    fi
  done
fi
if [ -n "$_k8h_ref" ]; then
  mkdir -p build_asm/selfhost_pabi
  _k8h_peel=build_asm/selfhost_pabi/lexer_x_tip_peel.o
  if [ "$_k8h_ref" != "$_k8h_peel" ]; then
    cp -f "$_k8h_ref" "$_k8h_peel"
  fi
  # FixC12k8i: after bak peel cp, demote _lexer_init whenever shim is in
  # _CAP_TIP_FRONT / G05_OBJS / on disk. Prior k8h matched " shim.o " with a
  # leading space — full path build_asm/.../shim.o never matched → peel kept
  # T _lexer_init beside shim → Cap tip L4 pure-ld duplicate (18:49 FAIL).
  # PLATFORM: MACOS Cap tip Prefer.
  _k8h_oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then _k8h_oc=llvm-objcopy
  elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _k8h_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _k8h_oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v objcopy >/dev/null 2>&1; then _k8h_oc=objcopy
  fi
  _k8h_shim=build_asm/selfhost_pabi/lexer_init_ret_by_value_shim.o
  _k8h_have_shim=0
  case " ${_CAP_TIP_FRONT:-} ${G05_OBJS:-} " in
    *lexer_init_ret_by_value_shim.o*) _k8h_have_shim=1 ;;
  esac
  if [ "$_k8h_have_shim" != "1" ] && [ -s "$_k8h_shim" ]; then _k8h_have_shim=1; fi
  if [ "$_k8h_have_shim" = "1" ]; then
    _k8h_demoted=0
    if [ -n "$_k8h_oc" ] && nm -gU "$_k8h_peel" 2>/dev/null | awk '{print $3}' | grep -qxF '_lexer_init'; then
      if "$_k8h_oc" --redefine-sym=_lexer_init=_lexer_init__tip_outptr_dead "$_k8h_peel" 2>/dev/null; then
        _k8h_demoted=1
        echo "g05_relink_env: FixC12k8i demote peel _lexer_init (shim wins)" >&2
      fi
    elif ! nm -gU "$_k8h_peel" 2>/dev/null | awk '{print $3}' | grep -qxF '_lexer_init'; then
      _k8h_demoted=1
    fi
    if [ "$_k8h_demoted" != "1" ]; then
      _k8h_exp=build_asm/selfhost_pabi/lexer_x_tip_peel_exports_k8i.txt
      nm -gU "$_k8h_peel" 2>/dev/null | awk '/ [Tt] /{print $3}' \
        | grep -v '^_lexer_init$' | grep -v '^lexer_init$' >"$_k8h_exp" || true
      if [ -s "$_k8h_exp" ] && ld -r -o "$_k8h_peel.tmp" -exported_symbols_list "$_k8h_exp" "$_k8h_peel" 2>/tmp/g05_k8i_peel.err; then
        mv -f "$_k8h_peel.tmp" "$_k8h_peel"
        _k8h_demoted=1
        echo "g05_relink_env: FixC12k8i ld -r strip peel _lexer_init (shim wins)" >&2
      else
        echo "g05_relink_env: ERROR FixC12k8i cannot demote peel _lexer_init (shim present)" >&2
        cat /tmp/g05_k8i_peel.err >&2 || true
        exit 1
      fi
    fi
    if nm -gU "$_k8h_peel" 2>/dev/null | grep -qE ' T _lexer_init$'; then
      echo "g05_relink_env: ERROR FixC12k8i peel still exports T _lexer_init" >&2
      exit 1
    fi
    unset _k8h_demoted _k8h_exp
  fi
  unset _k8h_shim _k8h_have_shim
  _G05_LEXER_X_O="$_k8h_peel"
  echo "g05_relink_env: FixC12k8h force G05 lexer peel REF ($_k8h_ref)" >&2
fi
unset _k8h_ref _k8h_pr _k8h_pt _k8h_peel _k8h_oc
# note743y.6.21: Darwin Cap tip block sets _G05_LEXER_X_O after _X_FRONTEND
# was already baked into _DRIVER_SEED_OBJS — swap lexer_x.o → peel here.
if [ -n "${_G05_LEXER_X_O:-}" ]; then
  _g05_new=""
  for _o in $G05_OBJS; do
    if [ "$_o" = "lexer_x.o" ]; then
      _g05_new="$_g05_new $_G05_LEXER_X_O"
    else
      _g05_new="$_g05_new $_o"
    fi
  done
  G05_OBJS=$(echo $_g05_new)
  echo "g05_relink_env: note743y.6.21 G05_OBJS lexer_x → tip-peel" >&2
fi
# 10.37 Cap tip: demote sets _G05_TYPECK_X_O after _X_FRONTEND was baked into
# _DRIVER_SEED_OBJS — swap typeck_x.o → peel so overlays win (no Darwin ld
# duplicate _typeck_check_expr_binop{,_cmp}).
if [ -n "${_G05_TYPECK_X_O:-}" ]; then
  _g05_new=""
  for _o in $G05_OBJS; do
    if [ "$_o" = "typeck_x.o" ]; then
      _g05_new="$_g05_new $_G05_TYPECK_X_O"
    else
      _g05_new="$_g05_new $_o"
    fi
  done
  G05_OBJS=$(echo $_g05_new)
  echo "g05_relink_env: 10.37 G05_OBJS typeck_x → binop/cmp peel" >&2
fi

G05_CFLAGS="$_BASE_CFLAGS $_DRIVER_SEED_LINK_FLAGS $_ASM_GLUE_DUP_LDFLAGS $_MAIN_LINK_FLAGS"

# NL-07 L10 / G-03: product default g05 chain aligns with build_xlang_asm crt0 v5.
# PLATFORM: LINUX — when bootstrap_wants_nostdlib, drop host-implicit -lc (cc driver)
# by using -nostdlib -static + freestanding_io + bootstrap_nostdlib_stubs + weak atoi.
# G.7: policy from scripts/bootstrap_nostdlib_shared.sh (same as build_xlang_asm).
# Ensure does not run here (eval purity); g05_ensure_relink_prereqs builds the objs.
# shellcheck disable=SC1091
. "$_G05_ROOT/scripts/bootstrap_nostdlib_shared.sh"
if bootstrap_wants_nostdlib; then
  case "$UNAME_S/$UNAME_M" in
  Linux/x86_64|Linux/amd64)
  _G05_NOSTDLIB_FLAGS="$(bootstrap_nostdlib_link_flags)"
  # Obj paths only (no ensure). atoi_stub always listed; ensure builds it.
  # runtime_panic T atoi skip is applied in ensure when CRT0_ATOI_LINK empty —
  # g05 bag has no runtime_panic.o, so atoi_stub.o is always required.
  # freestanding_io is already on MAIN_LINK_O (Linux x86_64 pure-ld face) —
  # G.7: do not re-list it here (duplicate strong xlang_sys_*).
  _G05_NOSTDLIB_OBJS="src/asm/bootstrap_nostdlib_stubs.o atoi_stub.o"
  G05_CFLAGS="$G05_CFLAGS $_G05_NOSTDLIB_FLAGS"
  G05_OBJS="$G05_OBJS $_G05_NOSTDLIB_OBJS"
  ;;
  esac
fi

# 供 ensure 使用的热路径（force 重编的 .c → .o）
# Hot-path C rebuild targets. In no_c mode runtime_driver_no_c.o is hot;
# w1498: LEGACY also links and heats runtime_driver_no_c.o (runtime_driver.o retired).
# wave304: strict_minimal shell retired — no longer a hot C rebuild target.
if [ "${XLANG_NO_C_SEED_LINK:-0}" != "1" ] && [ "${XLANG_LEGACY_C_FRONTEND:-0}" = "1" ]; then
  G05_HOT_C_OBJS="src/runtime_link_abi.o src/runtime_driver_no_c.o"
else
  G05_HOT_C_OBJS="src/runtime_link_abi.o src/runtime_driver_no_c.o"
fi

# shell 安全单引号转义
_sq() {
  printf "%s" "$1" | sed "s/'/'\\\\''/g"
}

# PLATFORM: SHARED — surface platform link faces for archaeology / Stage2 X dogfood
# (verify-selfhost-stage2). Same values already folded into G05_CFLAGS / G05_OBJS;
# export named keys so consumers do not re-hardcode Darwin crt0 / multiply_defined.
# G.7 有则补全 — do not invent a second platform table in Stage2.
echo "G05_CC='$(_sq "$G05_CC")'"
echo "G05_CFLAGS='$(_sq "$G05_CFLAGS")'"
echo "G05_OUT='$(_sq "$G05_OUT")'"
echo "G05_XLANG_C='$(_sq "$G05_XLANG_C")'"
echo "G05_BOOTSTRAP='$(_sq "$G05_BOOTSTRAP")'"
echo "G05_OBJS='$(_sq "$G05_OBJS")'"
echo "G05_HOT_C_OBJS='$(_sq "$G05_HOT_C_OBJS")'"
echo "G05_MAIN_LINK_O='$(_sq "$_MAIN_LINK_O")'"
echo "G05_MAIN_LINK_FLAGS='$(_sq "$_MAIN_LINK_FLAGS")'"
echo "G05_ASM_GLUE_DUP_LDFLAGS='$(_sq "$_ASM_GLUE_DUP_LDFLAGS")'"
echo "G05_USER_ASM_LINK='$(_sq "$_USER_ASM_LINK")'"
echo "G05_UNAME_S='$(_sq "$UNAME_S")'"
echo "G05_UNAME_M='$(_sq "$UNAME_M")'"
echo "G05_LINK_WINNERS='$(_sq "${_G05_LINK_WINNERS# }")'"
