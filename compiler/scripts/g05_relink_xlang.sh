#!/usr/bin/env bash
# g05_relink_xlang.sh — G-05：最终链接 xlang 的唯一 shell 实现
#
# 由 g05_prepare_and_relink.sh 在依赖齐备后调用（G05_* 来自 g05_relink_env.sh）。
# 目的：最终链接 + 同步 xlang-c/bootstrap_xlangc 仅在本脚本（G-05 100% 产品路径）。
#
# wave773 · 11.1.4 pure-ld (G.7 有则补全 pure_ld_shared.sh):
#   When freestanding-eligible (Darwin / Linux x86_64 crt0), pure-ld first.
# wave774 · 11.1.4 endgame slice: NO silent CC fallback after pure-ld fail.
#   · freestanding-eligible + not FORCE_CC → pure-ld required (hard fail on miss)
#   · FORCE_CC=1 or host ineligible → named $CC $CFLAGS -o residual only
#   Object list authority remains g05_relink_env (no second .o inventory).
#
# 环境变量（g05_relink_env.sh 注入）：
#   G05_CC          编译器（默认 cc）— residual path
#   G05_CFLAGS      完整 cflags + link flags（含 -e _start 等）— residual path
#   G05_OUT         输出二进制名（默认 xlang）
# 10.69 DIG3 Prefer-M2 SoftCap parse prepend (named-struct / at_end first-wins)
if [ -n "${_G05_DIG3_PARSE_PREPEND:-}" ]; then
  export G05_OBJS="${_G05_DIG3_PARSE_PREPEND} ${G05_OBJS:-}"
  echo "g05_relink_xlang: 10.69 DIG3 Prefer-M2 SoftCap parse prepend applied" >&2
fi
#   G05_OBJS        全部 .o 参数（空格分隔）
#   G05_XLANG_C      xlang-c 同步名（默认 xlang-c）
#   G05_BOOTSTRAP   bootstrap_xlangc 同步名（默认 bootstrap_xlangc）
#   G05_SYNC_ASM=1  同时 cp 到 xlang_asm（可选；prepare 亦可在外层做）
#
# Env overrides:
#   XLANG_G05_FORCE_CC=1 / XLANG_SEED_LINK_FORCE_CC=1 — skip pure-ld; CC residual only
#
# 用法（compiler/ 目录）：
#   eval "$(sh scripts/g05_relink_env.sh)" && sh scripts/g05_relink_xlang.sh
#
# PLATFORM: SHARED — pure-ld required when freestanding; Windows stays CC residual.
# PLATFORM: LINUX — nostdlib product drops -lc (static freestanding); libc cold uses -lc.
# PLATFORM: MACOS — pure_ld_shared syslibroot + -lSystem.
# Wave: 773 pure-ld prefer · 774 drop silent CC fallback.

set -e
cd "$(dirname "$0")/.."

# knife256/10.2: install GOOD lex peel (fill→next_into + hard peek +20/+24)
# Demote peel's source_data/length so nopark (real lexer globals) wins.
if [ -s /tmp/p9a_lex_bridge_peel_GOOD.o ]; then
  mkdir -p build_asm/selfhost_pabi
  cp -f /tmp/p9a_lex_bridge_peel_GOOD.o build_asm/selfhost_pabi/p9a_lex_bridge_peel.o
  echo "g05_relink_xlang: installed GOOD p9a_lex_bridge_peel.o" >&2
  _oc="${LLVM_OBJCOPY:-/opt/homebrew/opt/llvm/bin/llvm-objcopy}"
  _peel=build_asm/selfhost_pabi/p9a_lex_bridge_peel.o
  if [ -x "$_oc" ] && [ -s "$_peel" ]; then
    for _s in _parser_asm_lex_source_data_c _parser_asm_lex_source_length_c; do
      if nm -gU "$_peel" 2>/dev/null | awk '{print $3}' | grep -qxF "$_s"; then
        "$_oc" --redefine-sym="${_s}=${_s}__peel_dup" "$_peel" 2>/dev/null \
          && echo "g05_relink_xlang: demoted peel $_s (nopark wins)" >&2 || true
      fi
    done
  fi
fi

# w1484: refuse to link when ensure / relink_env logged a g05 pure-asm crash
# (a retry or cc fallback may have hidden it). PLATFORM: SHARED.
# knife256/10.2: overlay-missing = Cap prior kept, not a product crash.
if [ -s build_asm/g05_xasm_crash.log ]; then
  _crash_hard=$(grep -v 'overlay-missing' build_asm/g05_xasm_crash.log || true)
  if [ -n "$_crash_hard" ]; then
    echo "g05_relink_xlang: g05 pure-asm compiler crashed (build_asm/g05_xasm_crash.log):" >&2
    printf '%s\n' "$_crash_hard" | sed 's/^/  /' >&2
    if [ "${XLANG_G05_XASM_ALLOW_CRASH:-0}" != "1" ]; then
      echo "  fix the product and rm the log, or XLANG_G05_XASM_ALLOW_CRASH=1 to only warn" >&2
      exit 1
    fi
  fi
fi

CC="${G05_CC:-cc}"
CFLAGS="${G05_CFLAGS:-}"

# PLATFORM: WINDOWS — the win stub parser_asm_string_lit_append_byte_ptr_c
# returns -1, so any non-empty string literal fails decode and the
# enclosing function is soft-dropped. The host-cc twin is the writer.
# Weaken the stub and link the twin as the strong definition.
case "$(uname -s 2>/dev/null)" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    _ab_c="src/runtime_pipeline_abi_string_lit_append_byte_thin.c"
    _ab_o="build_asm/selfhost_pabi/string_lit_append_byte_hostcc.o"
    _ab_sym="parser_asm_string_lit_append_byte_ptr_c"
    if [ -f "$_ab_c" ]; then
      mkdir -p build_asm/selfhost_pabi
      "$CC" -c -O2 -o "$_ab_o" "$_ab_c" \
        || { echo "g05_relink_xlang: append_byte hostcc compile failed" >&2; exit 1; }
      if ! nm "$_ab_o" | grep -E " T [_]?${_ab_sym}\$" >/dev/null; then
        echo "g05_relink_xlang: append_byte hostcc missing T $_ab_sym" >&2
        exit 1
      fi
      _ab_glue=""
      for _p in $G05_OBJS; do
        case "$_p" in
          *parser_asm_thin_glue.o) _ab_glue="$_p" ;;
        esac
      done
      if [ -z "$_ab_glue" ] || [ ! -f "$_ab_glue" ]; then
        echo "g05_relink_xlang: append_byte glue object missing" >&2
        exit 1
      fi
      if nm "$_ab_glue" | grep -E " T [_]?${_ab_sym}\$" >/dev/null; then
        if [ ! -f "${_ab_glue}.pre_strappend" ]; then
          cp -f "$_ab_glue" "${_ab_glue}.pre_strappend"
        fi
        objcopy --weaken-symbol="$_ab_sym" "$_ab_glue" \
          || { echo "g05_relink_xlang: weaken $_ab_sym failed" >&2; exit 1; }
        echo "g05_relink_xlang: weakened $_ab_sym in $_ab_glue" >&2
      fi
      case " $G05_OBJS " in
        *" $_ab_o "*) ;;
        *) G05_OBJS="$G05_OBJS $_ab_o"
           echo "g05_relink_xlang: link $_ab_o" >&2
           ;;
      esac
    fi
    ;;
esac

# PLATFORM: WINDOWS — lexer_parse_float_span's `(10 as f64)` is not
# cvtsi2sd, so integer digits of a float literal are dropped
# (`1.5` → 0.5). Weaken the lexer object and link the host-cc twin
# before OBJS is snapshotted.
case "$(uname -s 2>/dev/null)" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    _fs_c="src/runtime_pipeline_abi_lexer_parse_float_span_thin.c"
    _fs_o="build_asm/selfhost_pabi/lexer_parse_float_span_hostcc.o"
    _fs_sym="lexer_parse_float_span"
    _fs_lex="lexer_x.o"
    if [ -f "$_fs_c" ] && [ -f "$_fs_lex" ]; then
      mkdir -p build_asm/selfhost_pabi
      "$CC" -c -O2 -o "$_fs_o" "$_fs_c" \
        || { echo "g05_relink_xlang: float span hostcc compile failed" >&2; exit 1; }
      if ! nm "$_fs_o" | grep -E " T [_]?${_fs_sym}\$" >/dev/null; then
        echo "g05_relink_xlang: float span hostcc missing T $_fs_sym" >&2
        exit 1
      fi
      if nm "$_fs_lex" | grep -E " T [_]?${_fs_sym}\$" >/dev/null; then
        if [ ! -f "${_fs_lex}.pre_floatspan" ]; then
          cp -f "$_fs_lex" "${_fs_lex}.pre_floatspan"
        fi
        objcopy --weaken-symbol="$_fs_sym" "$_fs_lex" \
          || { echo "g05_relink_xlang: weaken $_fs_sym failed" >&2; exit 1; }
        echo "g05_relink_xlang: weakened $_fs_sym in $_fs_lex" >&2
      fi
      case " $G05_OBJS " in
        *" $_fs_o "*) ;;
        *) G05_OBJS="$G05_OBJS $_fs_o"
           echo "g05_relink_xlang: link $_fs_o" >&2
           ;;
      esac
    fi
    ;;
esac

# Stage 12.2.1: XLANG_FORBID_HOST_CC gate (no-op when flag unset; zero impact
# on normal builds). When XLANG_FORBID_HOST_CC=1, replaces $CC with a wrapper
# that logs and blocks all host-CC invocations — builds the zero-CC problem map.
# PLATFORM: SHARED.
. "$(dirname "$0")/forbid_host_cc.sh"

OUT="${G05_OUT:-xlang}"
OBJS="${G05_OBJS:-}"
# w2055: "sym=object" pairs whose strong sidecar must beat a weakened pabi
# copy. Darwin pure-ld writes a link map and the check below reads it.
WINNERS="${G05_LINK_WINNERS:-}"
XLANG_C="${G05_XLANG_C:-xlang-c}"
BOOTSTRAP="${G05_BOOTSTRAP:-bootstrap_xlangc}"

if [ -z "$OBJS" ]; then
  echo "g05_relink_xlang: G05_OBJS empty (eval g05_relink_env.sh first)" >&2
  exit 1
fi

# PLATFORM: WINDOWS — runtime_asm_io_stubs still references glibc
# __errno_location. Phase1 builds the MinGW cell; the product link has
# to prepend that same object. Do not link the Linux nostdlib stub.
case "$(uname -s 2>/dev/null)" in
  Windows_NT*|MINGW*|MSYS*|CYGWIN*)
    _need_errno=0
    for _eo in $OBJS; do
      [ -s "$_eo" ] || continue
      if nm -u "$_eo" 2>/dev/null | awk '{print $NF}' | grep -qx '__errno_location'; then
        _need_errno=1
        break
      fi
    done
    if [ "$_need_errno" = "1" ]; then
      _WIN_ERRNO_O=build_asm/selfhost_pabi/win_errno_location.o
      _WIN_ERRNO_C=build_asm/selfhost_pabi/win_errno_location.c
      mkdir -p build_asm/selfhost_pabi
      if [ ! -s "$_WIN_ERRNO_O" ] \
        || ! nm "$_WIN_ERRNO_O" 2>/dev/null | grep -qE ' T [_]?__errno_location$'; then
        cat >"$_WIN_ERRNO_C" <<'EOF_ERRNO'
/* MinGW errno cell for a leftover __errno_location ref.
 * Same body as bootstrap_driver_seed_link.sh. PLATFORM: WINDOWS. */
extern int *_errno(void);
int *__errno_location(void) { return _errno(); }
EOF_ERRNO
        ${CC:-gcc} -c -O2 -o "$_WIN_ERRNO_O" "$_WIN_ERRNO_C" 2>/tmp/g05_errno.err || true
      fi
      if [ -s "$_WIN_ERRNO_O" ] \
        && nm "$_WIN_ERRNO_O" 2>/dev/null | grep -qE ' T [_]?__errno_location$'; then
        case " $OBJS " in
          *" $_WIN_ERRNO_O "*) ;;
          *)
            OBJS="$_WIN_ERRNO_O $OBJS"
            echo "g05_relink_xlang: prepended win_errno_location.o (__errno_location)" >&2
            ;;
        esac
      else
        echo "g05_relink_xlang: ERROR win errno cell missing" >&2
        exit 1
      fi
    fi
    ;;
esac

# G.7: pure-ld helpers — single authority (shared with cold seed link).
# shellcheck disable=SC1091
. scripts/pure_ld_shared.sh

# knife256/10.2: g05_ensure re-runs darwin_phase1_hollow_fill AFTER g05_relink_env
# w211 weaken. Egg/mega refresh can restore strong T on pabi → Darwin ld dup vs
# register_tl_const.o. Re-weaken on the live pabi just before pure-ld.
# note743y.6.20: same for modlet_float_imm / modlet_strpool overlays — tip-cold
# Cap tip rebuilds src/runtime_pipeline_abi.o with strong T of
# pipe_modlet_scalar_init_common_imm and pipe_modlet_bake_string_lit_elem_to_data
# while overlays also export them → ld duplicate (primary L4 FAIL).
# PLATFORM: MACOS · no FORCE_CC.
if [ "$(uname -s 2>/dev/null)" = "Darwin" ] \
  && [ -s src/runtime_pipeline_abi.o ]; then
  _g05_oc=""
  if [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then
    _g05_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
  elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then
    _g05_oc=/usr/local/opt/llvm/bin/llvm-objcopy
  elif command -v llvm-objcopy >/dev/null 2>&1; then
    _g05_oc=$(command -v llvm-objcopy)
  fi
  if [ -n "$_g05_oc" ]; then
    # s458: named_size.o is the strong glue_func_return_byte_size_c.
    # g05_ensure can restore a strong T on both eggs after the env weaken.
    # Weaken again here, before s295. No LINK_WINNERS pair: that retarget
    # would keep same-TU calls on the egg body. PLATFORM: MACOS|DARWIN.
    if [ -s build_asm/selfhost_pabi/named_size.o ] \
      && nm -gU build_asm/selfhost_pabi/named_size.o 2>/dev/null \
        | grep -q ' T _glue_func_return_byte_size_c$'; then
      for _fr_o in src/runtime_pipeline_abi.o build_asm/selfhost_pabi/pabi_weak.o; do
        [ -s "$_fr_o" ] || continue
        if nm "$_fr_o" 2>/dev/null | grep -q ' T _glue_func_return_byte_size_c$'; then
          "$_g05_oc" --weaken-symbol=_glue_func_return_byte_size_c \
            "$_fr_o" 2>/dev/null \
            && echo "g05_relink_xlang: s458 pre-ld weaken $_fr_o func_return (named_size wins)" >&2 \
            || true
        fi
      done
      unset _fr_o
    fi
    # s460 links a twin that calls glue_type_size_simple__demoted.
    # named_size.o stays the winner for the short name. Rename one
    # pipeline copy to the demoted spelling. A second copy is weakened
    # so Apple ld does not see two demoted definitions. pabi_weak is
    # preferred when the sidecar built it. PLATFORM: MACOS|DARWIN.
    if [ -s build_asm/selfhost_pabi/field_over16_size_darwin_hostcc.o ] \
      && [ -s build_asm/selfhost_pabi/named_size.o ] \
      && nm -gU build_asm/selfhost_pabi/named_size.o 2>/dev/null \
        | grep -q ' T _glue_type_size_simple$'; then
      _s460_demoted=0
      for _sz_o in build_asm/selfhost_pabi/pabi_weak.o src/runtime_pipeline_abi.o; do
        [ -s "$_sz_o" ] || continue
        if nm "$_sz_o" 2>/dev/null | grep -q ' T _glue_type_size_simple__demoted$'; then
          _s460_demoted=1
          continue
        fi
        if nm "$_sz_o" 2>/dev/null | grep -q ' T _glue_type_size_simple$'; then
          if [ "$_s460_demoted" = "0" ]; then
            if "$_g05_oc" --redefine-sym=_glue_type_size_simple=_glue_type_size_simple__demoted \
              "$_sz_o" 2>/dev/null; then
              _s460_demoted=1
              echo "g05_relink_xlang: s460 demoted $_sz_o glue_type_size_simple" >&2
            else
              echo "g05_relink_xlang: WARNING s460 type-size demote failed on $_sz_o" >&2
            fi
          else
            "$_g05_oc" --weaken-symbol=_glue_type_size_simple \
              "$_sz_o" 2>/dev/null || true
          fi
        fi
      done
      unset _sz_o _s460_demoted
    fi
    # s402: host-cc append moves a struct lit's fields when a nested lit
    # claimed the next slots. Egg T in the mega (and any s295 copy still
    # on the link) must be weak or Apple ld reports a duplicate.
    # Same-TU forwarders keep the weak egg; other objects bind the strong
    # host-cc. PLATFORM: MACOS|DARWIN.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])struct_lit_append_relocate_hostcc\.o([[:space:]]|$)'; then
      for _sl_o in $OBJS src/runtime_pipeline_abi.o build_asm/selfhost_pabi/pabi_weak.o; do
        case "$_sl_o" in
          *struct_lit_append_relocate_hostcc.o) continue ;;
        esac
        [ -s "$_sl_o" ] || continue
        if nm "$_sl_o" 2>/dev/null | grep -q ' T _pipeline_expr_append_struct_lit_field$'; then
          "$_g05_oc" --weaken-symbol=_pipeline_expr_append_struct_lit_field \
            "$_sl_o" 2>/dev/null \
            && echo "g05_relink_xlang: s402 pre-ld weaken $_sl_o append_struct_lit_field" >&2 \
            || true
        fi
      done
      unset _sl_o
    fi
    # 10.60 isol-C: Cap tip fa_array emit_return defers ARRAY_LIT/dest-SLICE to
    # _pipeline_asm_emit_return_elf_impl_prev. Extract egg body as _prev (Darwin).
    # PLATFORM: MACOS Cap tip.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])fa_array_lit_a64\.o([[:space:]]|$)' \
      && nm -u build_asm/selfhost_pabi/fa_array_lit_a64.o 2>/dev/null \
           | grep -q '_pipeline_asm_emit_return_elf_impl_prev'; then
      _er_has_prev=0
      for _er_o in $OBJS; do
        [ -s "$_er_o" ] || continue
        if nm "$_er_o" 2>/dev/null | grep -Eq ' [TW] _pipeline_asm_emit_return_elf_impl_prev$'; then
          _er_has_prev=1
          break
        fi
      done
      if [ "$_er_has_prev" != "1" ]; then
        _er_prev=build_asm/selfhost_pabi/return_sret_er_prev.o
        _er_src=""
        for _er_c in build_asm/selfhost_pabi/return_sret.o \
                     build_asm/selfhost_pabi/pabi_weak.o \
                     src/runtime_pipeline_abi.o; do
          [ -s "$_er_c" ] || continue
          if nm "$_er_c" 2>/dev/null | grep -Eq ' [TW] _pipeline_asm_emit_return_elf_impl$'; then
            _er_src="$_er_c"
            break
          fi
        done
        if [ -n "$_er_src" ]; then
          _er_exp="/tmp/g05_er_prev_$$.exp"
          printf '%s\n' '_pipeline_asm_emit_return_elf_impl' > "$_er_exp"
          if ld -r -o "$_er_prev" -exported_symbols_list "$_er_exp" "$_er_src" 2>/dev/null \
            && "$_g05_oc" --redefine-sym=_pipeline_asm_emit_return_elf_impl=_pipeline_asm_emit_return_elf_impl_prev \
                 "$_er_prev" 2>/dev/null \
            && nm "$_er_prev" 2>/dev/null | grep -Eq ' [TW] _pipeline_asm_emit_return_elf_impl_prev$'; then
            OBJS="$_er_prev $OBJS"
            echo "g05_relink_xlang: 10.60 Darwin emit_return _prev from $_er_src" >&2
          else
            echo "g05_relink_xlang: WARN 10.60 emit_return _prev extract failed" >&2
            rm -f "$_er_prev"
          fi
          rm -f "$_er_exp"
        else
          echo "g05_relink_xlang: WARN 10.60 no egg emit_return for _prev" >&2
        fi
        unset _er_prev _er_src _er_exp _er_c
      fi
      unset _er_has_prev _er_o
    fi
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])register_tl_const\.o([[:space:]]|$)' \
      && nm -gU src/runtime_pipeline_abi.o 2>/dev/null \
           | grep -q ' T _pipeline_asm_register_module_top_level_lets_c$'; then
      "$_g05_oc" --weaken-symbol=_pipeline_asm_register_module_top_level_lets_c \
        src/runtime_pipeline_abi.o 2>/dev/null \
        && echo "g05_relink_xlang: pre-ld weaken pabi register_tl (overlay wins)" >&2 \
        || true
    fi
    # note743y.6.20: weaken mega copies so Cap tip overlays first-win.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])modlet_float_imm\.o([[:space:]]|$)' \
      && nm -gU src/runtime_pipeline_abi.o 2>/dev/null \
           | grep -q ' T _pipe_modlet_scalar_init_common_imm$'; then
      "$_g05_oc" --weaken-symbol=_pipe_modlet_scalar_init_common_imm \
        src/runtime_pipeline_abi.o 2>/dev/null \
        && echo "g05_relink_xlang: pre-ld weaken pabi scalar_init_common_imm (float_imm wins)" >&2 \
        || true
    fi
    # 10.53: f64 imm thin first-wins common_imm over Cap tip pabi_weak / mega.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])modlet_f64_imm\.o([[:space:]]|$)'; then
      for _pabi_o in src/runtime_pipeline_abi.o build_asm/selfhost_pabi/pabi_weak.o; do
        [ -s "$_pabi_o" ] || continue
        if nm "$_pabi_o" 2>/dev/null | grep -q ' T _pipe_modlet_scalar_init_common_imm$'; then
          "$_g05_oc" --weaken-symbol=_pipe_modlet_scalar_init_common_imm \
            "$_pabi_o" 2>/dev/null \
            && echo "g05_relink_xlang: 10.53 pre-ld weaken $_pabi_o common_imm (f64_imm wins)" >&2 \
            || true
        fi
      done
    fi
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])modlet_strpool\.o([[:space:]]|$)' \
      && nm -gU src/runtime_pipeline_abi.o 2>/dev/null \
           | grep -q ' T _pipe_modlet_bake_string_lit_elem_to_data$'; then
      "$_g05_oc" --weaken-symbol=_pipe_modlet_bake_string_lit_elem_to_data \
        src/runtime_pipeline_abi.o 2>/dev/null \
        && echo "g05_relink_xlang: pre-ld weaken pabi bake_string_lit (strpool wins)" >&2 \
        || true
    fi
    # 10.52: signed COMMON seed overlay first-wins; globalize BSS for table_base.
    # Cap tip links pabi_weak.o; tip-cold may keep src/runtime_pipeline_abi.o.
    # PLATFORM: MACOS Cap tip / tip-cold.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])modlet_seed_signed\.o([[:space:]]|$)'; then
      for _pabi_o in src/runtime_pipeline_abi.o build_asm/selfhost_pabi/pabi_weak.o; do
        [ -s "$_pabi_o" ] || continue
        if nm "$_pabi_o" 2>/dev/null | grep -q ' T _pipeline_asm_modlet_seed_nonzero_inits_elf_c$'; then
          "$_g05_oc" --weaken-symbol=_pipeline_asm_modlet_seed_nonzero_inits_elf_c \
            "$_pabi_o" 2>/dev/null \
            && echo "g05_relink_xlang: 10.52 pre-ld weaken $_pabi_o seed_nonzero (signed wins)" >&2 \
            || true
        fi
        if nm "$_pabi_o" 2>/dev/null | grep -qE ' [bB] _g_pipeline_asm_modlet$'; then
          "$_g05_oc" --globalize-symbol=_g_pipeline_asm_modlet \
            "$_pabi_o" 2>/dev/null \
            && echo "g05_relink_xlang: 10.52 pre-ld globalize $_pabi_o g_pipeline_asm_modlet" >&2 \
            || true
        fi
      done
    fi
    # note743y.6.23: Cap tip G05 lists struct_lit_field.o + pabi_weak; both
    # define glue_struct_lit_field_store_sz as T. Windows weakens pabi_weak
    # in g05_relink_env; Darwin Cap tip must demote pabi_weak pre-ld (Apple
    # ld rejects duplicate strong). Same for w211 vs const_lit_fold.
    # PLATFORM: MACOS Cap tip / tip-cold.
    # 10.67 FixC9 Prefer-M2: only demote when thin actually provides T (path
    # may linger in OBJS string after a skipped-missing Cap tip env list).
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])struct_lit_field\.o([[:space:]]|$)' \
      && [ -s build_asm/selfhost_pabi/struct_lit_field.o ] \
      && nm build_asm/selfhost_pabi/struct_lit_field.o 2>/dev/null \
           | grep -q ' T _glue_struct_lit_field_store_sz$' \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ] \
      && nm build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
           | grep -q ' T _glue_struct_lit_field_store_sz$'; then
      "$_g05_oc" --redefine-sym=_glue_struct_lit_field_store_sz=_glue_struct_lit_field_store_sz__demoted \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        && echo "g05_relink_xlang: note743y.6.23 pre-ld demote pabi_weak struct_lit_field_store_sz" >&2 \
        || true
    fi
    # 10.94: Cap tip codegen_outbuf_len_thin first-wins length@0 over bak_cap
    # writers (and over a refreshed pabi_weak from full runtime_pipeline_abi.o).
    # PLATFORM: MACOS Cap tip.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])codegen_outbuf_len_thin\.o([[:space:]]|$)' \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
      for _col_sym in \
        _codegen_out_buf_len \
        _codegen_out_buf_set_len \
        _codegen_codegen_out_buf_len \
        _codegen_codegen_out_buf_set_len \
        _pipeline_codegen_out_buf_len \
        _pipeline_codegen_out_buf_set_len
      do
        if nm build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
             | grep -Eq " [TW] ${_col_sym}$"; then
          "$_g05_oc" --redefine-sym=${_col_sym}=${_col_sym}__demoted \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
            && echo "g05_relink_xlang: 10.94 pre-ld demote pabi_weak ${_col_sym#?}" >&2 \
            || true
        fi
      done
      unset _col_sym
    fi
    # 10.94b: Cap tip bak_cap pipe_elf_out_append writes data@0 (MH_MAGIC
    # clobbers length@0). Thin first-wins after demote.
    # PLATFORM: MACOS Cap tip.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])pipe_elf_out_append_thin\.o([[:space:]]|$)' \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
      if nm build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
           | grep -Eq ' [TW] _pipe_elf_out_append$'; then
        "$_g05_oc" --redefine-sym=_pipe_elf_out_append=_pipe_elf_out_append__demoted \
          build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
          && echo "g05_relink_xlang: 10.94 pre-ld demote pabi_weak pipe_elf_out_append" >&2 \
          || true
      fi
    fi
    # Also demote full runtime_pipeline_abi.o if Cap tip ever links both.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])codegen_outbuf_len_thin\.o([[:space:]]|$)' \
      && [ -s src/runtime_pipeline_abi.o ]; then
      for _col_sym in \
        _codegen_out_buf_len \
        _codegen_out_buf_set_len
      do
        if nm src/runtime_pipeline_abi.o 2>/dev/null \
             | grep -Eq " [TW] ${_col_sym}$"; then
          "$_g05_oc" --redefine-sym=${_col_sym}=${_col_sym}__demoted \
            src/runtime_pipeline_abi.o 2>/dev/null \
            && echo "g05_relink_xlang: 10.94 pre-ld demote runtime_pipeline_abi ${_col_sym#?}" >&2 \
            || true
        fi
      done
      unset _col_sym
    fi
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])const_lit_fold\.o([[:space:]]|$)' \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ] \
      && nm build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
           | grep -q ' T _w211_fold_const_expr_i32$'; then
      "$_g05_oc" --redefine-sym=_w211_fold_const_expr_i32=_w211_fold_const_expr_i32__demoted \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        && echo "g05_relink_xlang: note743y.6.23 pre-ld demote pabi_weak w211_fold" >&2 \
        || true
    fi
    # note743y.6.23: tip-cold opt/si Abort — mega egg
    # pipeline_asm_emit_var_field_access_elf_c (frame 0x2a0) stack-chk fails
    # on core/option. Cap tip / field_cap_residual_load (frame 0xd00) is the
    # known-good body. Darwin llvm-objcopy --weaken often leaves T; demote
    # mega (and pabi_weak if T) via redefine-sym so field_cap is sole strong.
    # PLATFORM: MACOS tip cold.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])field_cap_residual_load\.o([[:space:]]|$)' \
      && nm -gU src/runtime_pipeline_abi.o 2>/dev/null \
           | grep -q ' T _pipeline_asm_emit_var_field_access_elf_c$'; then
      "$_g05_oc" --redefine-sym=_pipeline_asm_emit_var_field_access_elf_c=_pipeline_asm_emit_var_field_access_elf_c__demoted \
        src/runtime_pipeline_abi.o 2>/dev/null \
        && echo "g05_relink_xlang: note743y.6.23 pre-ld demote pabi var_field_access (field_cap wins)" >&2 \
        || true
    fi
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])field_cap_residual_load\.o([[:space:]]|$)' \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ] \
      && nm build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
           | grep -q ' T _pipeline_asm_emit_var_field_access_elf_c$'; then
      "$_g05_oc" --redefine-sym=_pipeline_asm_emit_var_field_access_elf_c=_pipeline_asm_emit_var_field_access_elf_c__demoted \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        && echo "g05_relink_xlang: note743y.6.23 pre-ld demote pabi_weak var_field_access (field_cap wins)" >&2 \
        || true
    fi
    # note743y.6.23: peel helpers_thin first-wins transparent_value over pabi_weak.
    # PLATFORM: MACOS Cap tip.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])binop_block_peel_helpers_thin\.o([[:space:]]|$)' \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ] \
      && nm build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
           | grep -q ' T _glue_expr_block_transparent_value_ref_at$'; then
      "$_g05_oc" --redefine-sym=_glue_expr_block_transparent_value_ref_at=_glue_expr_block_transparent_value_ref_at__pabi_weak_dup \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        && echo "g05_relink_xlang: note743y.6.23 pre-ld demote pabi_weak transparent_value (helpers wins)" >&2 \
        || true
    fi
    # 10.22: slice_length_to_rbx thin first-wins TYPE_SLICE dual-GP length.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])slice_length_to_rbx_a64\.o([[:space:]]|$)' \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ] \
      && nm build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
           | grep -q ' T _glue_emit_slice_length_to_rbx_elf_c$'; then
      "$_g05_oc" --redefine-sym=_glue_emit_slice_length_to_rbx_elf_c=_glue_emit_slice_length_to_rbx_elf_c__demoted \
        build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
        && echo "g05_relink_xlang: 10.22 pre-ld demote pabi_weak slice_length (thin wins)" >&2 \
        || true
    fi
    # 10.44: struct_layout_offset thin first-wins layout offset faces over pabi_weak.
    # Cap tip bak_cap restore re-strongs these; weaken alone often still looks T to
    # nm -gU — demote like note743y.6.23 so Apple ld has one strong.
    # PLATFORM: MACOS Cap tip.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])struct_layout_offset\.o([[:space:]]|$)' \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
      for _lo_sym in \
        _glue_struct_layout_compute_field_offset_c \
        _pipeline_struct_layout_next_field_offset_ex \
        _pipeline_struct_layout_next_field_offset \
        _glue_sync_struct_layout_field_offsets_c
      do
        if nm build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null \
             | grep -Eq " [TW] ${_lo_sym}$"; then
          "$_g05_oc" --redefine-sym=${_lo_sym}=${_lo_sym}__demoted \
            build_asm/selfhost_pabi/pabi_weak.o 2>/dev/null || true
        fi
      done
      echo "g05_relink_xlang: 10.44 pre-ld demote pabi_weak layout offset (thin wins)" >&2
    fi
    # 10.67 FixC-follow: named_builtin_cap vs typeck peel duplicate T.
    # Cap tip reapply demotes peel/cap_repr; tip-cold must pre-ld too.
    # PLATFORM: MACOS.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])named_builtin_cap\.o([[:space:]]|$)' \
      && [ -n "${_g05_oc:-}" ]; then
      for _nb_pw in \
        build_asm/selfhost_pabi/typeck_x_binop_cmp_peel.o \
        build_asm/selfhost_pabi/typeck_x.cap_repr_weak.binop_cmp_peel.o \
        build_asm/selfhost_pabi/typeck_x.cap_repr_weak.o \
        build_asm/selfhost_pabi/typeck_cap_residual.o \
        typeck_x.o
      do
        [ -s "$_nb_pw" ] || continue
        if nm -gU "$_nb_pw" 2>/dev/null | grep -q 'T _typeck_x_named_builtin_align$'; then
          "$_g05_oc" \
            --redefine-sym=_typeck_x_named_builtin_align=_typeck_x_named_builtin_align__demoted \
            --redefine-sym=_typeck_x_named_builtin_size=_typeck_x_named_builtin_size__demoted \
            "$_nb_pw" 2>/dev/null \
            && echo "g05_relink_xlang: 10.67 pre-ld demoted named_builtin in $_nb_pw (cap wins)" >&2 \
            || true
        fi
      done
      unset _nb_pw
    fi
    # 10.67 FixC-follow: named_align.o U-refs _glue_type_align_simple__demoted.
    # Tip-cold links src/runtime_pipeline_abi.o (pabi_weak gate often skipped);
    # Cap tip bak/cp may re-strong egg after env demote — demote pre-ld on every
    # holder. Prefer-M2 / existing objs only. PLATFORM: MACOS.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])named_align\.o([[:space:]]|$)' \
      && [ -n "${_g05_oc:-}" ]; then
      for _na_pw in \
        src/runtime_pipeline_abi.o \
        build_asm/selfhost_pabi/pabi_weak.o \
        build_asm/selfhost_pabi/cap_tip_pabi_sym_fill.o
      do
        [ -s "$_na_pw" ] || continue
        if nm -gU "$_na_pw" 2>/dev/null | grep -q " _glue_type_align_simple$"; then
          "$_g05_oc" --redefine-sym=_glue_type_align_simple=_glue_type_align_simple__demoted \
            "$_na_pw" 2>/dev/null \
            && echo "g05_relink_xlang: 10.67 pre-ld demoted $_na_pw align_simple (named_align)" >&2 \
            || true
        fi
      done
      unset _na_pw
    fi
    # 10.44: Cap tip may skip g05_relink_env overlay — rename pipeline_glue→glue
    # on struct_lit_field.o and demote fill/pabi_weak store_sz so thin wins.
    if [ -n "${_g05_oc:-}" ] && [ -s build_asm/selfhost_pabi/struct_lit_field.o ]; then
      if nm build_asm/selfhost_pabi/struct_lit_field.o 2>/dev/null \
           | grep -q ' T _pipeline_glue_struct_lit_field_store_sz$'; then
        "$_g05_oc" --redefine-sym=_pipeline_glue_struct_lit_field_store_sz=_glue_struct_lit_field_store_sz \
          build_asm/selfhost_pabi/struct_lit_field.o 2>/dev/null \
          && echo "g05_relink_xlang: 10.44 pre-ld renamed pipeline_glue store_sz" >&2 || true
      fi
      if nm build_asm/selfhost_pabi/struct_lit_field.o 2>/dev/null \
           | grep -q ' T _glue_struct_lit_field_store_sz$'; then
        for _slf_pw in build_asm/selfhost_pabi/cap_tip_pabi_sym_fill.o \
                       build_asm/selfhost_pabi/pabi_weak.o; do
          [ -s "$_slf_pw" ] || continue
          if nm "$_slf_pw" 2>/dev/null | grep -q ' T _glue_struct_lit_field_store_sz$'; then
            "$_g05_oc" --redefine-sym=_glue_struct_lit_field_store_sz=_glue_struct_lit_field_store_sz__demoted \
              "$_slf_pw" 2>/dev/null \
              && echo "g05_relink_xlang: 10.44 pre-ld demote $_slf_pw store_sz (thin wins)" >&2 || true
          fi
        done
        unset _slf_pw
      fi
    fi
    # 10.22: STRUCT_LIT.field→[]T — slice_modlet calls _prev; demote egg T/W.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])slice_modlet(_a64)?\.o([[:space:]]|$)'; then
      for _sm_pw in build_asm/selfhost_pabi/pabi_weak.o \
                    build_asm/selfhost_pabi/pabi_alias.skip_egg.o \
                    build_asm/selfhost_pabi/pabi.o \
                    build_asm/selfhost_pabi/cap_tip_pabi_sym_fill.o \
                    src/runtime_pipeline_abi.o; do
        [ -s "$_sm_pw" ] || continue
        if nm "$_sm_pw" 2>/dev/null | grep -Eq ' [TW] _glue_emit_slice_from_array_let_init_elf_c$'; then
          "$_g05_oc" --redefine-sym=_glue_emit_slice_from_array_let_init_elf_c=_glue_emit_slice_from_array_let_init_elf_c_prev \
            "$_sm_pw" 2>/dev/null \
            && echo "g05_relink_xlang: 10.22 pre-ld demote $_sm_pw slice_modlet→_prev" >&2 \
            || true
        fi
      done
      unset _sm_pw
      # Cap tip G05_OBJS often omits runtime_pipeline_abi.o — demote then leaves
      # no _prev in the link. Stub returns -1 (same as prior Cap tip CG002).
      # Drop any prior stub first so demoted egg W/_prev is never doubled.
      _sm_objs_new=""
      for _sm_o in $OBJS; do
        case "$_sm_o" in
          *glue_slice_from_array_let_init_prev_stub*.o) continue ;;
        esac
        _sm_objs_new="${_sm_objs_new:+$_sm_objs_new }$_sm_o"
      done
      OBJS="$_sm_objs_new"
      unset _sm_objs_new
      _sm_has_prev=0
      for _sm_o in $OBJS; do
        [ -s "$_sm_o" ] || continue
        if nm "$_sm_o" 2>/dev/null | grep -Eq ' [TW] _glue_emit_slice_from_array_let_init_elf_c_prev$'; then
          _sm_has_prev=1
          break
        fi
      done
      if [ "$_sm_has_prev" != "1" ]; then
        _sm_stub=build_asm/selfhost_pabi/glue_slice_from_array_let_init_prev_stub_a64.o
        mkdir -p build_asm/selfhost_pabi
        clang -c -o "$_sm_stub" src/asm/glue_slice_from_array_let_init_prev_stub_a64.s \
          || { echo "g05_relink_xlang: ERROR 10.22 _prev stub assemble failed" >&2; exit 1; }
        OBJS="$_sm_stub $OBJS"
        echo "g05_relink_xlang: 10.22 prepended Cap tip _prev stub (-1)" >&2
      else
        echo "g05_relink_xlang: 10.22 _prev present (egg demote); skip stub" >&2
      fi
      unset _sm_has_prev _sm_stub _sm_o
    fi

    # 10.22: take_field_slice — weaken egg reverse_infer so soft T first-wins.
    # Do NOT redefine-sym (rewrites call sites inside typeck_x to the dead name).
    if printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])typeck_field_reverse_infer_soft\.o([[:space:]]|$)"; then
      for _ri_pw in build_asm/selfhost_pabi/typeck_x.cap_repr_weak.o \
                    build_asm/selfhost_pabi/typeck_x.cap_repr_weak.binop_cmp_peel.o \
                    typeck_x.o \
                    build_asm/selfhost_pabi/typeck_x_binop_cmp_peel.o; do
        [ -s "$_ri_pw" ] || continue
        if nm "$_ri_pw" 2>/dev/null | grep -Eq " T _typeck_field_reverse_infer_base_type$"; then
          "$_g05_oc" --weaken-symbol=_typeck_field_reverse_infer_base_type \
            "$_ri_pw" 2>/dev/null \
            && echo "g05_relink_xlang: 10.22 weaken $_ri_pw reverse_infer (soft wins)" >&2 \
            || true
        fi
      done
      unset _ri_pw
    fi
    if printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])call_arg_struct_lit_field\.o([[:space:]]|$)"; then
      # Extract egg body as _prev (redefine on a COPY). Weaken egg definition so
      # call sites still name glue_emit_one_call_arg_elf_c and bind to thin T.
      _ca_prev=build_asm/selfhost_pabi/call_arg_emit_one_prev_a64.o
      _ca_src_o=""
      for _ca_pw in src/asm/backend_call_dispatch.o \
                    build_asm/selfhost_pabi/pabi_weak.o \
                    build_asm/selfhost_pabi/cap_tip_pabi_sym_fill.o \
                    src/runtime_pipeline_abi.o; do
        [ -s "$_ca_pw" ] || continue
        if nm "$_ca_pw" 2>/dev/null | grep -Eq " [TW] _glue_emit_one_call_arg_elf_c$"; then
          _ca_src_o="$_ca_pw"
          break
        fi
      done
      if [ -n "$_ca_src_o" ]; then
        _ca_exp="/tmp/g05_call_arg_prev_$$.exp"
        printf "%s\n" "_glue_emit_one_call_arg_elf_c" > "$_ca_exp"
        if ld -r -o "$_ca_prev" -exported_symbols_list "$_ca_exp" "$_ca_src_o" 2>/dev/null; then
          "$_g05_oc" --redefine-sym=_glue_emit_one_call_arg_elf_c=_glue_emit_one_call_arg_elf_c_prev \
            "$_ca_prev" 2>/dev/null \
            && echo "g05_relink_xlang: 10.22 call_arg _prev ld-r extract from $_ca_src_o" >&2 \
            || rm -f "$_ca_prev"
        else
          rm -f "$_ca_prev"
        fi
        rm -f "$_ca_exp"
        for _ca_pw in src/asm/backend_call_dispatch.o \
                      build_asm/selfhost_pabi/pabi_weak.o \
                      build_asm/selfhost_pabi/cap_tip_pabi_sym_fill.o \
                      src/runtime_pipeline_abi.o; do
          [ -s "$_ca_pw" ] || continue
          if nm "$_ca_pw" 2>/dev/null | grep -Eq " T _glue_emit_one_call_arg_elf_c$"; then
            "$_g05_oc" --weaken-symbol=_glue_emit_one_call_arg_elf_c "$_ca_pw" 2>/dev/null \
              && echo "g05_relink_xlang: 10.22 weaken $_ca_pw call_arg (thin wins)" >&2 \
              || true
          fi
        done
        if [ -s "$_ca_prev" ] && nm "$_ca_prev" 2>/dev/null | grep -Eq " [TW] _glue_emit_one_call_arg_elf_c_prev$"; then
          OBJS="$_ca_prev $OBJS"
          echo "g05_relink_xlang: 10.22 prepended call_arg _prev extract" >&2
        fi
      fi
      unset _ca_prev _ca_src_o _ca_pw
    fi

    # 10.22: when ast_to_elf_thin is in OBJS, demote archive_leaf face only
    # (keep mega_body on leaf). Thin skips reset_data when data_len>0 (cims).
    # PLATFORM: MACOS Cap tip.
    # pabi still exports the unconditional reset. Demote that face whenever
    # the thin is linked, including a g05 that never extracted archive_leaf.
    # Do not demote mega_body: the thin calls it. PLATFORM: MACOS|DARWIN.
    if [ "$(uname -s 2>/dev/null)" = "Darwin" ] \
      && printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])ast_to_elf_thin_a64\.o([[:space:]]|$)" \
      && [ -s src/runtime_pipeline_abi.o ] \
      && nm -gU src/runtime_pipeline_abi.o 2>/dev/null \
           | grep -q " T _pipeline_backend_asm_codegen_ast_to_elf_c$"; then
      "$_g05_oc" --redefine-sym=_pipeline_backend_asm_codegen_ast_to_elf_c=_pipeline_backend_asm_codegen_ast_to_elf_c__demoted \
        src/runtime_pipeline_abi.o 2>/dev/null \
        && echo "g05_relink_xlang: demote pabi ast_to_elf_c (thin keeps dep data)" >&2 \
        || true
    fi
    if printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])ast_to_elf_thin_a64\.o([[:space:]]|$)" \
      && [ -s build_asm/selfhost_pabi/archive_leaf_extract.o ]; then
      if nm -gU build_asm/selfhost_pabi/archive_leaf_extract.o 2>/dev/null \
           | grep -q " T _pipeline_backend_asm_codegen_ast_to_elf_c$"; then
        "$_g05_oc" --redefine-sym=_pipeline_backend_asm_codegen_ast_to_elf_c=_pipeline_backend_asm_codegen_ast_to_elf_c__demoted \
          build_asm/selfhost_pabi/archive_leaf_extract.o 2>/dev/null \
          && echo "g05_relink_xlang: 10.22 demote archive_leaf ast_to_elf_c (thin wins)" >&2 \
          || true
      fi
    fi

    # note743y.6.23: Cap tip archive_leaf owns backend_asm_codegen (+mega_body).
    # ensure may rebuild mega after env demote → pure-ld duplicate mega_body.
    # pre-ld demote both T on runtime_pipeline_abi.o. PLATFORM: MACOS tip cold.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])archive_leaf_extract\.o([[:space:]]|$)'; then
      _al_demote=""
      if nm -gU src/runtime_pipeline_abi.o 2>/dev/null \
           | grep -q ' T _pipeline_backend_asm_codegen_ast_to_elf_c\$'; then
        _al_demote="$_al_demote --redefine-sym=_pipeline_backend_asm_codegen_ast_to_elf_c=_pipeline_backend_asm_codegen_ast_to_elf_c__demoted"
      fi
      if nm -gU src/runtime_pipeline_abi.o 2>/dev/null \
           | grep -q ' T _pipeline_backend_asm_codegen_ast_to_elf_mega_body_c\$'; then
        _al_demote="$_al_demote --redefine-sym=_pipeline_backend_asm_codegen_ast_to_elf_mega_body_c=_pipeline_backend_asm_codegen_ast_to_elf_mega_body_c__demoted"
      fi
      if [ -n "$_al_demote" ]; then
        # shellcheck disable=SC2086
        "$_g05_oc" $_al_demote src/runtime_pipeline_abi.o 2>/dev/null \
          && echo "g05_relink_xlang: note743y.6.23 pre-ld demote mega backend_asm_codegen (+mega_body; archive_leaf wins)" >&2 \
          || true
      fi
      unset _al_demote
    fi
    # note743y.6.23: tip fat seed_mega on asm_backend_partial never calls
    # pipeline_; demote when Cap tip front tramp is in OBJS so pure-ld first-wins.
    # PLATFORM: MACOS tip cold.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])backend_codegen_to_elf_tramp_a64\.o([[:space:]]|$)' \
      && [ -s build_asm/seed_host/asm_backend_partial.o ]; then
      _sm_demote=""
      for _sm_sy in _backend_asm_codegen_ast_to_elf_seed_mega _backend_asm_codegen_ast_to_elf; do
        if nm -gU build_asm/seed_host/asm_backend_partial.o 2>/dev/null \
             | grep -q " T ${_sm_sy}\$"; then
          _sm_demote="$_sm_demote --redefine-sym=${_sm_sy}=${_sm_sy}__demoted"
        fi
      done
      if [ -n "$_sm_demote" ]; then
        # shellcheck disable=SC2086
        "$_g05_oc" $_sm_demote build_asm/seed_host/asm_backend_partial.o 2>/dev/null \
          && echo "g05_relink_xlang: note743y.6.23 pre-ld demote fat seed_mega (tramp wins)" >&2 \
          || true
      fi
      unset _sm_demote _sm_sy
    fi

    # 10.91: asm_locals thin must win scoped find + loop_body over pabi_weak.
    # Cap tip G05_OBJS often omits runtime_pipeline_abi.o — only demote when a
    # thin provider is actually on the link line (runtime_pipeline_abi.o or
    # asm_locals_thin.o). PLATFORM: MACOS Cap tip / tip-cold.
    if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])(runtime_pipeline_abi|asm_locals_thin)\.o([[:space:]]|$)' \
      && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
      for _sc_sym in \
        _asm_ctx_local_find_offset_scoped \
        _backend_emit_loop_body_content_elf_sync
      do
        for _sc_pw in build_asm/selfhost_pabi/pabi_weak.o \
                      build_asm/selfhost_pabi/cap_tip_pabi_sym_fill.o; do
          [ -s "$_sc_pw" ] || continue
          if nm "$_sc_pw" 2>/dev/null | grep -Eq " [TW] ${_sc_sym}$"; then
            "$_g05_oc" --redefine-sym=${_sc_sym}=${_sc_sym}__demoted \
              "$_sc_pw" 2>/dev/null \
              && echo "g05_relink_xlang: 10.91 pre-ld demote $_sc_pw ${_sc_sym#?} (asm_locals thin wins)" >&2 \
              || true
          fi
        done
      done
      unset _sc_sym _sc_pw
    fi
  fi
  unset _g05_oc
fi
# 10.22: Linux tip peel — slice_modlet calls _prev; demote egg W on alias.
# PLATFORM: LINUX tip peel. No FORCE_CC.
if [ "$(uname -s 2>/dev/null)" = "Linux" ]; then
  _g05_oc=""
  if command -v llvm-objcopy >/dev/null 2>&1; then
    _g05_oc=$(command -v llvm-objcopy)
  elif command -v objcopy >/dev/null 2>&1; then
    _g05_oc=$(command -v objcopy)
  fi
  if [ -n "$_g05_oc" ] \
    && printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])slice_modlet(_a64)?\.o([[:space:]]|$)'; then
    for _sm_pw in build_asm/selfhost_pabi/pabi_alias.skip_egg.o \
                  build_asm/selfhost_pabi/pabi_weak.o \
                  build_asm/selfhost_pabi/pabi.o \
                  src/runtime_pipeline_abi.o; do
      [ -s "$_sm_pw" ] || continue
      if nm "$_sm_pw" 2>/dev/null | grep -Eq ' [TW] glue_emit_slice_from_array_let_init_elf_c$'; then
        "$_g05_oc" --redefine-sym=glue_emit_slice_from_array_let_init_elf_c=glue_emit_slice_from_array_let_init_elf_c_prev \
          "$_sm_pw" 2>/dev/null \
          && echo "g05_relink_xlang: 10.22 Linux demote $_sm_pw slice_modlet→_prev" >&2 \
          || true
      fi
    done
    unset _sm_pw
  fi
  # If egg demote missed / not in OBJS, still need _prev for slice_modlet.
  if printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])slice_modlet(_a64)?\.o([[:space:]]|$)'; then
    _sm_objs_new=""
    for _sm_o in $OBJS; do
      case "$_sm_o" in
        *glue_slice_from_array_let_init_prev_stub*.o) continue ;;
      esac
      _sm_objs_new="${_sm_objs_new:+$_sm_objs_new }$_sm_o"
    done
    OBJS="$_sm_objs_new"
    unset _sm_objs_new
    _sm_has_prev=0
    for _sm_o in $OBJS; do
      [ -s "$_sm_o" ] || continue
      if nm "$_sm_o" 2>/dev/null | grep -Eq ' [TW] glue_emit_slice_from_array_let_init_elf_c_prev$'; then
        _sm_has_prev=1
        break
      fi
    done
    if [ "$_sm_has_prev" != "1" ]; then
      _sm_stub=build_asm/selfhost_pabi/glue_slice_from_array_let_init_prev_stub_x64.o
      mkdir -p build_asm/selfhost_pabi
      clang -c -o "$_sm_stub" src/asm/glue_slice_from_array_let_init_prev_stub_x64.s \
        || { echo "g05_relink_xlang: ERROR 10.22 Linux _prev stub assemble failed" >&2; exit 1; }
      OBJS="$_sm_stub $OBJS"
      echo "g05_relink_xlang: 10.22 prepended Linux _prev stub (-1)" >&2
    else
      echo "g05_relink_xlang: 10.22 Linux _prev present (egg demote); skip stub" >&2
    fi
    unset _sm_has_prev _sm_stub _sm_o
  fi
  # 10.22: take_field_slice — reverse_infer soft + call_arg thin (Linux ELF names).
  # --gc-sections drops tip-emitted call_arg soft unless -u forces the T.
  if [ -n "$_g05_oc" ] \
    && printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])typeck_field_reverse_infer_soft\.o([[:space:]]|$)"; then
    for _ri_pw in build_asm/selfhost_pabi/typeck_x_ufcs_soft_retarget.o \
                  build_asm/selfhost_pabi/typeck_x_binop_cmp_peel.o \
                  typeck_x.o \
                  /tmp/typeck_peel_tfs.o; do
      [ -s "$_ri_pw" ] || continue
      if nm "$_ri_pw" 2>/dev/null | grep -Eq " [TW] typeck_field_reverse_infer_base_type$"; then
        "$_g05_oc" --weaken-symbol=typeck_field_reverse_infer_base_type "$_ri_pw" 2>/dev/null \
          && echo "g05_relink_xlang: 10.22 Linux weaken $_ri_pw reverse_infer (soft wins)" >&2 \
          || true
      fi
    done
    # Also scan OBJS for any other strong reverse_infer (tip peel blobs)
    for _ri_o in $OBJS; do
      case "$(basename "$_ri_o")" in
        typeck_field_reverse_infer_soft.o) continue ;;
      esac
      [ -s "$_ri_o" ] || continue
      if nm "$_ri_o" 2>/dev/null | grep -Eq " T typeck_field_reverse_infer_base_type$"; then
        "$_g05_oc" --weaken-symbol=typeck_field_reverse_infer_base_type "$_ri_o" 2>/dev/null \
          && echo "g05_relink_xlang: 10.22 Linux weaken $_ri_o reverse_infer T→W" >&2 \
          || true
      fi
    done
    unset _ri_pw _ri_o
    export XLANG_G05_LINUX_FORCE_U_REVERSE_INFER=1
  fi
  if [ -n "$_g05_oc" ] \
    && printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])call_arg_struct_lit_field\.o([[:space:]]|$)"; then
    _ca_prev=build_asm/selfhost_pabi/backend_call_dispatch_ca_prev.o
    _ca_src_o=""
    for _ca_pw in src/asm/backend_call_dispatch.o \
                  build_asm/selfhost_pabi/pabi_weak.o \
                  src/runtime_pipeline_abi.o; do
      [ -s "$_ca_pw" ] || continue
      if nm "$_ca_pw" 2>/dev/null | grep -Eq " [TW] glue_emit_one_call_arg_elf_c$"; then
        _ca_src_o="$_ca_pw"
        break
      fi
    done
    if [ -n "$_ca_src_o" ]; then
      cp -f "$_ca_src_o" "$_ca_prev"
      "$_g05_oc" --redefine-sym=glue_emit_one_call_arg_elf_c=glue_emit_one_call_arg_elf_c_prev \
        "$_ca_prev" 2>/dev/null \
        && echo "g05_relink_xlang: 10.22 Linux call_arg _prev from $_ca_src_o" >&2 \
        || rm -f "$_ca_prev"
      # Local call_args sites follow redefine to _prev; retarget them to soft U name.
      if [ -s "$_ca_prev" ] && [ -f scripts/g05_elf_retarget_soft_syms.py ]; then
        _ca_rt=build_asm/selfhost_pabi/backend_call_dispatch_ca_retarget.o
        if python3 scripts/g05_elf_retarget_soft_syms.py "$_ca_prev" "$_ca_rt" \
            glue_emit_one_call_arg_elf_c_prev=glue_emit_one_call_arg_elf_c \
            2>/tmp/g05_call_arg_retarget.log; then
          cp -f "$_ca_rt" "$_ca_prev"
          echo "g05_relink_xlang: 10.22 Linux call_arg ELF retarget → soft" >&2
        else
          echo "g05_relink_xlang: WARN call_arg .o retarget failed (product patch later)" >&2
        fi
        unset _ca_rt
      fi
      _ca_objs_new=""
      for _ca_o in $OBJS; do
        case "$(basename "$_ca_o")" in
          backend_call_dispatch.o) _ca_objs_new="${_ca_objs_new:+$_ca_objs_new }$_ca_prev" ;;
          backend_call_dispatch_ca_prev.o) continue ;;
          *) _ca_objs_new="${_ca_objs_new:+$_ca_objs_new }$_ca_o" ;;
        esac
      done
      OBJS="$_ca_objs_new"
      unset _ca_objs_new _ca_o
      if [ -s "$_ca_prev" ] && nm "$_ca_prev" 2>/dev/null | grep -Eq " [TW] glue_emit_one_call_arg_elf_c_prev$"; then
        case " $OBJS " in
          *" $_ca_prev "*) ;;
          *) OBJS="$_ca_prev $OBJS" ;;
        esac
      fi
      export XLANG_G05_LINUX_FORCE_U_CALL_ARG=1
    fi
    unset _ca_prev _ca_src_o _ca_pw
  fi
  # 10.22: lane_scalar_binop thin — weaken pabi_weak / mega copy
  if [ -n "$_g05_oc" ] \
    && printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])lane_scalar_binop_linux\.o([[:space:]]|$)"; then
    for _ls_pw in build_asm/selfhost_pabi/pabi_weak.o \
                  src/runtime_pipeline_abi.o \
                  build_asm/selfhost_pabi/two.o; do
      [ -s "$_ls_pw" ] || continue
      if nm "$_ls_pw" 2>/dev/null | grep -Eq " [TW] glue_emit_vector_lane_scalar_binop_elf_c$"; then
        "$_g05_oc" --weaken-symbol=glue_emit_vector_lane_scalar_binop_elf_c "$_ls_pw" 2>/dev/null \
          && echo "g05_relink_xlang: 10.22 Linux weaken $_ls_pw lane_scalar (thin wins)" >&2 \
          || true
      fi
    done
    for _ls_o in $OBJS; do
      case "$(basename "$_ls_o")" in
        lane_scalar_binop_linux.o) continue ;;
      esac
      [ -s "$_ls_o" ] || continue
      if nm "$_ls_o" 2>/dev/null | grep -Eq " T glue_emit_vector_lane_scalar_binop_elf_c$"; then
        "$_g05_oc" --weaken-symbol=glue_emit_vector_lane_scalar_binop_elf_c "$_ls_o" 2>/dev/null \
          && echo "g05_relink_xlang: 10.22 Linux weaken $_ls_o lane_scalar T→W" >&2 \
          || true
      fi
    done
    unset _ls_pw _ls_o
    export XLANG_G05_LINUX_FORCE_U_LANE_SCALAR=1
  fi

  # 10.22: fa_array_lit thin — first-win ONLY fa_array_lit_into_rbx (+struct store).
  # Do NOT let thin pipeline_asm_emit_return_elf_impl beat egg/return_sret: tip-cold
  # Track-L typeck + thin emit_return → opt/si CG002 (L4_END_RC=1 @9fcbea). Cap tip
  # can keep thin emit_return; Linux tip-cold needs egg emit_return for Option/stdlib.
  if [ -n "$_g05_oc" ] \
    && printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])fa_array_lit_linux\.o([[:space:]]|$)"; then
    # Demote thin extras so egg/return_sret stays authority; keep ONLY
    # fa_array_lit_into_rbx T (E* helper). tip-cold@80e00 still CG002 opt/si
    # with resolve T present — fa thin also first-won call_arg_var_use_lea /
    # struct_lit_store / emit_array_lit_flat / emit_return and broke Option.
    if [ -s build_asm/selfhost_pabi/fa_array_lit_linux.o ]; then
      # 10.22: default KEEP=1 — thin emit_return + egg _prev (ARRAY_LIT/dest-SLICE);
      # tip-cold opt/si OK after _ca_prev frame; dyn_ret E* without nested_slice regress.
      if [ "${XLANG_LINUX_FA_KEEP_EMIT_RETURN:-1}" = "1" ]; then
        _fa_demote_list="glue_call_arg_var_use_lea_not_load_elf_c glue_struct_lit_store_fixed_array_field_elf_c pipeline_asm_emit_array_lit_flat_elf_c"
        echo "g05_relink_xlang: 10.22 Linux FA keep thin emit_return (dyn_ret E*)" >&2
      else
        _fa_demote_list="pipeline_asm_emit_return_elf_impl glue_call_arg_var_use_lea_not_load_elf_c glue_struct_lit_store_fixed_array_field_elf_c pipeline_asm_emit_array_lit_flat_elf_c"
      fi
      for _fa_demote in $_fa_demote_list; do
        if nm build_asm/selfhost_pabi/fa_array_lit_linux.o 2>/dev/null | grep -Eq " T ${_fa_demote}$"; then
          "$_g05_oc" --weaken-symbol="$_fa_demote" \
            build_asm/selfhost_pabi/fa_array_lit_linux.o 2>/dev/null \
            && echo "g05_relink_xlang: 10.22 Linux weaken fa_array thin $_fa_demote (egg wins)" >&2 \
            || true
        fi
      done
      unset _fa_demote
      if [ "${XLANG_LINUX_FA_KEEP_EMIT_RETURN:-1}" = "1" ]; then
        # Extract egg emit_return as _prev BEFORE weaken (ARRAY_LIT / dest-SLICE defer).
        _er_prev=build_asm/selfhost_pabi/return_sret_er_prev.o
        _er_src=""
        for _fa_er in build_asm/selfhost_pabi/return_sret.o \
                      build_asm/selfhost_pabi/two.o \
                      build_asm/selfhost_pabi/pabi_weak.o \
                      src/runtime_pipeline_abi.o; do
          [ -s "$_fa_er" ] || continue
          if nm "$_fa_er" 2>/dev/null | grep -Eq " [TW] pipeline_asm_emit_return_elf_impl$"; then
            _er_src="$_fa_er"
            break
          fi
        done
        if [ -n "$_er_src" ]; then
          cp -f "$_er_src" "$_er_prev"
          if "$_g05_oc" --redefine-sym=pipeline_asm_emit_return_elf_impl=pipeline_asm_emit_return_elf_impl_prev \
              "$_er_prev" 2>/dev/null \
            && nm "$_er_prev" 2>/dev/null | grep -Eq " [TW] pipeline_asm_emit_return_elf_impl_prev$"; then
            echo "g05_relink_xlang: 10.22 Linux emit_return _prev from $_er_src" >&2
            case " $OBJS " in
              *" $_er_prev "*) ;;
              *) OBJS="$_er_prev $OBJS" ;;
            esac
          else
            echo "g05_relink_xlang: WARN emit_return _prev extract failed" >&2
            rm -f "$_er_prev"
          fi
        else
          echo "g05_relink_xlang: WARN no egg emit_return for _prev" >&2
        fi
        for _fa_er in build_asm/selfhost_pabi/return_sret.o \
                      build_asm/selfhost_pabi/two.o \
                      build_asm/selfhost_pabi/pabi_weak.o \
                      src/runtime_pipeline_abi.o; do
          [ -s "$_fa_er" ] || continue
          if nm "$_fa_er" 2>/dev/null | grep -Eq " [TW] pipeline_asm_emit_return_elf_impl$"; then
            "$_g05_oc" --weaken-symbol=pipeline_asm_emit_return_elf_impl "$_fa_er" 2>/dev/null \
              && echo "g05_relink_xlang: 10.22 Linux weaken $_fa_er emit_return (FA thin wins)" >&2 \
              || true
          fi
        done
        unset _fa_er _er_prev _er_src
      fi
    fi
    for _fa_pw in build_asm/selfhost_pabi/return_sret.o \
                  build_asm/selfhost_pabi/two.o \
                  build_asm/selfhost_pabi/pabi_weak.o \
                  src/runtime_pipeline_abi.o; do
      [ -s "$_fa_pw" ] || continue
      if nm "$_fa_pw" 2>/dev/null | grep -Eq " [TW] fa_array_lit_into_rbx$"; then
        "$_g05_oc" --weaken-symbol=fa_array_lit_into_rbx "$_fa_pw" 2>/dev/null \
          && echo "g05_relink_xlang: 10.22 Linux weaken $_fa_pw fa_array_lit" >&2 \
          || true
      fi

    done
    # Scan OBJS: weaken rival fa_array_lit_into_rbx only (never emit_return on egg)
    for _fa_o in $OBJS; do
      case "$(basename "$_fa_o")" in
        fa_array_lit_linux.o) continue ;;
      esac
      [ -s "$_fa_o" ] || continue
      if nm "$_fa_o" 2>/dev/null | grep -Eq " T fa_array_lit_into_rbx$"; then
        "$_g05_oc" --weaken-symbol=fa_array_lit_into_rbx "$_fa_o" 2>/dev/null \
          && echo "g05_relink_xlang: 10.22 Linux weaken $_fa_o fa_array_lit T→W" >&2 \
          || true
      fi
    done
    unset _fa_pw _fa_o
    export XLANG_G05_LINUX_FORCE_U_FA_ARRAY=1
  fi

  # DIG s223: two.o / FA thin may U-ref pipeline_asm_emit_return_elf_impl_prev
  # even when fa_array_lit_linux.o is absent (so the 10.22 FA extract never
  # runs). Ensure a _prev T is on the link or CC residual UNDEFs. PLATFORM:
  # LINUX.
  if [ -n "$_g05_oc" ]; then
    _er_need_prev=0
    _er_has_prev=0
    for _er_o in $OBJS; do
      [ -s "$_er_o" ] || continue
      # nm -u lines are " U name" (leading spaces); do not anchor ^name.
      if nm -u "$_er_o" 2>/dev/null | grep -qE '[[:space:]]U[[:space:]]+pipeline_asm_emit_return_elf_impl_prev$'; then
        _er_need_prev=1
      fi
      if nm "$_er_o" 2>/dev/null | grep -qE ' [TW] pipeline_asm_emit_return_elf_impl_prev$'; then
        _er_has_prev=1
      fi
    done
    if [ "$_er_need_prev" = "1" ] && [ "$_er_has_prev" != "1" ]; then
      _er_prev=build_asm/selfhost_pabi/return_sret_er_prev.o
      _er_src=""
      for _er_c in build_asm/selfhost_pabi/return_sret.o \
                   build_asm/selfhost_pabi/two.o \
                   build_asm/selfhost_pabi/pabi_weak.o \
                   src/runtime_pipeline_abi.o; do
        [ -s "$_er_c" ] || continue
        if nm "$_er_c" 2>/dev/null | grep -qE ' [TW] pipeline_asm_emit_return_elf_impl$'; then
          _er_src="$_er_c"
          break
        fi
      done
      if [ -n "$_er_src" ]; then
        mkdir -p build_asm/selfhost_pabi
        cp -f "$_er_src" "$_er_prev"
        if "$_g05_oc" --redefine-sym=pipeline_asm_emit_return_elf_impl=pipeline_asm_emit_return_elf_impl_prev \
            "$_er_prev" 2>/dev/null \
          && nm "$_er_prev" 2>/dev/null | grep -qE ' [TW] pipeline_asm_emit_return_elf_impl_prev$'; then
          OBJS="$_er_prev $OBJS"
          echo "g05_relink_xlang: s223 Linux emit_return _prev from $_er_src" >&2
        else
          echo "g05_relink_xlang: WARN s223 emit_return _prev extract failed" >&2
          rm -f "$_er_prev"
        fi
      else
        echo "g05_relink_xlang: WARN s223 no egg emit_return for _prev" >&2
      fi
    fi
    unset _er_need_prev _er_has_prev _er_o _er_prev _er_src _er_c
  fi

  # 10.22: w211 — weaken rival resolve/var_off so peel T first-wins
  if [ -n "$_g05_oc" ] \
    && printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])call_arg_const_off\.o([[:space:]]|$)"; then
    for _w211_pw in src/runtime_pipeline_abi.o \
                    build_asm/selfhost_pabi/pabi_weak.o \
                    build_asm/selfhost_pabi/pabi_alias.skip_egg.o \
                    build_asm/selfhost_pabi/two.o \
                    build_asm/selfhost_pabi/return_sret.o; do
      [ -s "$_w211_pw" ] || continue
      if nm "$_w211_pw" 2>/dev/null | grep -Eq " T glue_call_arg_resolve_var_stack_off_elf_c$"; then
        "$_g05_oc" --weaken-symbol=glue_call_arg_resolve_var_stack_off_elf_c "$_w211_pw" 2>/dev/null \
          && echo "g05_relink_xlang: 10.22 Linux weaken $_w211_pw call_arg_resolve (w211 wins)" >&2 \
          || true
      fi
      if nm "$_w211_pw" 2>/dev/null | grep -Eq " T glue_var_expr_stack_off_elf_c$"; then
        "$_g05_oc" --weaken-symbol=glue_var_expr_stack_off_elf_c "$_w211_pw" 2>/dev/null \
          && echo "g05_relink_xlang: 10.22 Linux weaken $_w211_pw var_expr_stack_off (w211 wins)" >&2 \
          || true
      fi
    done
    unset _w211_pw
  fi

  # 10.22: durable_ptr thin vs pabi_alias hollow W
  if [ -n "$_g05_oc" ] \
    && printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])array_lit_durable_thin\.o([[:space:]]|$)"; then
    for _du_pw in build_asm/selfhost_pabi/pabi_alias.skip_egg.o \
                  build_asm/selfhost_pabi/pabi_alias.elf64k.o \
                  build_asm/selfhost_pabi/pabi_alias.o; do
      [ -s "$_du_pw" ] || continue
      if nm "$_du_pw" 2>/dev/null | grep -Eq " [TW] glue_asm_emit_array_lit_durable_ptr_rax_elf_c$"; then
        "$_g05_oc" --weaken-symbol=glue_asm_emit_array_lit_durable_ptr_rax_elf_c "$_du_pw" 2>/dev/null \
          && echo "g05_relink_xlang: 10.22 Linux weaken $_du_pw durable_ptr (thin wins)" >&2 \
          || true
      fi
    done
    unset _du_pw
    export XLANG_G05_LINUX_FORCE_U_DURABLE=1
  fi
  # 10.91: same as Darwin — demote only when thin provider is in OBJS.
  # ELF names have no leading _. PLATFORM: LINUX tip-cold / Cap.
  if [ -n "$_g05_oc" ] \
    && printf '%s' " $OBJS " | grep -Eq '(^|[[:space:]/])(runtime_pipeline_abi|asm_locals_thin|loc)\.o([[:space:]]|$)' \
    && [ -s build_asm/selfhost_pabi/pabi_weak.o ]; then
    for _sc_sym in \
      asm_ctx_local_find_offset_scoped \
      backend_emit_loop_body_content_elf_sync
    do
      for _sc_pw in build_asm/selfhost_pabi/pabi_weak.o \
                    build_asm/selfhost_pabi/pabi.o; do
        [ -s "$_sc_pw" ] || continue
        if nm "$_sc_pw" 2>/dev/null | grep -Eq " [TW] ${_sc_sym}$"; then
          "$_g05_oc" --redefine-sym=${_sc_sym}=${_sc_sym}__demoted \
            "$_sc_pw" 2>/dev/null \
            && echo "g05_relink_xlang: 10.91 Linux demote $_sc_pw ${_sc_sym} (asm_locals thin wins)" >&2 \
            || true
        fi
      done
    done
    unset _sc_sym _sc_pw
  fi

  # Call-arg address-of. lea.o (and two.o's size-0 weak at .text+0) define
  # glue_call_arg_var_use_lea_not_load_elf_c ahead of pabi_alias.o. The thin
  # frame is short (sub $0xaa8, writes -0x10d0), so the ret lands at 0 when
  # a call argument is an address-of. The live body is the leftover gcc W
  # in pabi_alias.o / runtime_pipeline_abi.o (endbr64; sub $0x160; size
  # 0x58e). Localize every other global. Weakening is not enough: the thin
  # is earlier, and a first weak still wins. Do not gcc -E. Do not PREFER.
  # PLATFORM: LINUX.
  if [ -n "$_g05_oc" ]; then
    for _lea_o in $OBJS; do
      [ -s "$_lea_o" ] || continue
      case "$(basename "$_lea_o")" in
        pabi_alias.o|pabi_alias.elf64k.o|pabi_alias.skip_egg.o|runtime_pipeline_abi.o)
          continue
          ;;
      esac
      if nm "$_lea_o" 2>/dev/null | grep -Eq ' [TW] glue_call_arg_var_use_lea_not_load_elf_c$'; then
        if "$_g05_oc" --localize-symbol=glue_call_arg_var_use_lea_not_load_elf_c "$_lea_o" 2>/dev/null; then
          echo "g05_relink_xlang: Linux localize $_lea_o call_arg lea (egg W wins)" >&2
        else
          echo "g05_relink_xlang: WARN localize call_arg lea failed on $_lea_o" >&2
        fi
      fi
    done
    unset _lea_o
  fi
  unset _g05_oc
fi
# nostdlib policy for Linux product (same as g05_relink_env).
# shellcheck disable=SC1091
. scripts/bootstrap_nostdlib_shared.sh

# s460: one size reloc inside pabi_weak's field materializer. The demoted
# size misses a named struct bigger than 16 bytes, so the x8 arm is
# skipped. Other demoted size calls stay. No LINK_WINNERS.
# PLATFORM: MACOS|DARWIN.
if [ "$(uname -s 2>/dev/null)" = "Darwin" ] \
  && [ -s build_asm/selfhost_pabi/pabi_weak.o ] \
  && [ -s build_asm/selfhost_pabi/field_over16_size_darwin_hostcc.o ] \
  && nm -gU build_asm/selfhost_pabi/field_over16_size_darwin_hostcc.o 2>/dev/null \
    | grep -q ' T _glue_type_size_simple__s460_over16$'; then
  _s460_rc=0
  python3 scripts/g05_s460_field_over16_reloc.py \
    build_asm/selfhost_pabi/pabi_weak.o || _s460_rc=$?
  if [ "$_s460_rc" -eq 0 ]; then
    echo "g05_relink_xlang: s460 field materializer size reloc uses over-16 winner" >&2
  elif [ "$_s460_rc" -eq 2 ]; then
    echo "g05_relink_xlang: WARNING s460 field size reloc skipped" >&2
  else
    echo "g05_relink_xlang: ERROR s460 field size reloc patch failed" >&2
    exit 1
  fi
  unset _s460_rc
fi

# s295: typool typool-shown official Darwin pure-ld typool typool-failed on 85
# typool typool-duplicate typool typool-strong T. G.7 typool typool-requires typool typool-single
# authority (no typool typool-duplicate typool typool-strong T); typool typool-do typool typool-not typool typool-reintroduce
# obsolete -multiply_defined. typool typool-Dedup typool typool-same typool typool-path typool typool-listed typool typool-twice
# (typool typool typool-wrong typool typool-basename typool typool-guard typool typool-on typool typool-field_cap typool typool-etc.).
# typool typool-Demote typool typool-loser typool typool-external typool typool-defs typool typool-via typool typool-redefine-sym
# typool typool-(Darwin llvm-objcopy --weaken typool typool-often typool typool-leaves T that typool typool-pure-ld typool typool-still typool typool-treats typool typool-as typool typool-duplicate typool typool-; typool typool-official typool typool-form typool typool-is typool typool-redefine-sym typool typool-so typool typool-the typool typool-keeper typool typool-is typool typool-sole typool typool-strong).
# LINK_WINNERS (else typool typool-first typool typool-strong typool typool-in typool typool-bag) typool typool-wins.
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
  # s308: typool typool-post typool typool-G.7 typool typool-sidecar typool typool-retarget typool typool-script
  # typool typool-(same 10.22 typool typool-spirit typool typool-: typool typool-same-TU typool typool-refs typool typool-to typool typool-a
  # typool typool-LINK_WINNERS typool typool-short typool typool-name typool typool-must typool typool-not typool typool-stay typool typool-bound typool typool-to typool typool-the typool typool-loser typool typool-body typool typool-; typool typool-do typool typool-not typool typool-emit typool typool-a typool typool-second typool typool-strong typool typool-T typool typool-for typool typool-the typool typool-loser typool typool-or typool typool-short typool typool-name typool typool-; typool typool-do typool typool-not typool typool-unwind typool typool-G.7 typool typool-).
  _s295_retarget=scripts/g05_darwin_g7_retarget_winners.py
  _s295_new=$(python3 - "$OBJS" "$WINNERS" "$_s295_oc" "$_s295_retarget" <<'PYEOF'
import hashlib, os, shutil, subprocess, sys
from collections import defaultdict

objs_in = [o for o in sys.argv[1].split() if o]
winners_s = sys.argv[2] if len(sys.argv) > 2 else ""
oc = sys.argv[3] if len(sys.argv) > 3 else ""
retarget_py = sys.argv[4] if len(sys.argv) > 4 else "scripts/g05_darwin_g7_retarget_winners.py"

# typool typool-dedup typool typool-same typool typool-realpath typool typool-; typool typool-keep typool typool-first typool typool-
seen = set()
objs = []
dropped = 0
for o in objs_in:
    try:
        rp = os.path.realpath(o)
    except OSError:
        rp = o
    if rp in seen:
        dropped += 1
        continue
    seen.add(rp)
    objs.append(o)
if dropped:
    print("g05_relink_xlang: s295 Darwin G.7 dedup dropped %d typool typool-duplicate typool typool-path(s)" % dropped, file=sys.stderr)

# typool typool-WINNERS typool typool-sym typool typool--> typool typool-winner typool typool-realpath typool typool-
want = {}
for pair in winners_s.split():
    if "=" not in pair:
        continue
    sym, _, path = pair.partition("=")
    if not sym or not path:
        continue
    if not sym.startswith("_"):
        sym = "_" + sym
    try:
        want[sym] = os.path.realpath(path)
    except OSError:
        want[sym] = path

def loser_suffix(rp):
    return "__s295_loser_" + hashlib.md5(rp.encode()).hexdigest()[:8]

def external_defs(path):
    names = []
    try:
        out = subprocess.check_output(["nm", "-m", path], stderr=subprocess.DEVNULL, text=True, errors="replace")
    except (OSError, subprocess.CalledProcessError):
        return names
    for line in out.splitlines():
        if "undefined" in line:
            continue
        if " external " not in line:
            continue
        parts = line.split()
        if not parts:
            continue
        typool_sym = parts[-1]
        if not typool_sym.startswith("_"):
            continue
        # typool typool-already typool typool-uniquely typool typool-demoted typool typool-
        if "__s295_loser_" in typool_sym:
            continue
        is_strong = "weak" not in line
        names.append((typool_sym, is_strong))
    return names

# typool typool-providers typool typool-include typool typool-strong typool typool-and typool typool-weak typool typool-external typool typool-so typool typool-a typool typool-prior typool typool---weaken typool typool-leftover typool typool-is typool typool-still typool typool-demoted typool typool-
first_strong = {}
first_any = {}
providers = defaultdict(list)
for o in objs:
    try:
        rp = os.path.realpath(o)
    except OSError:
        rp = o
    for typool_sym, is_strong in external_defs(o):
        providers[typool_sym].append((o, rp, is_strong))
        if typool_sym not in first_any:
            first_any[typool_sym] = rp
        if is_strong and typool_sym not in first_strong:
            first_strong[typool_sym] = rp

# typool typool-(old typool typool-name, typool typool-new typool typool-name) typool typool-per typool typool-file typool typool-; typool typool-new typool typool-name typool typool-is typool typool-unique typool typool-per typool typool-loser typool typool-path typool typool-so typool typool-two typool typool-losers typool typool-of typool typool-the typool typool-same typool typool-sym typool typool-do typool typool-not typool typool-collide typool typool-
need_by_file = defaultdict(list)
for typool_sym, provs in providers.items():
    rps = {rp for _, rp, _ in provs}
    legacy_shared = typool_sym.endswith("__s295_loser") and "__s295_loser_" not in typool_sym
    if legacy_shared:
        # typool typool-prior typool typool-s295 typool typool-pass typool typool-used typool typool-a typool typool-shared typool typool-suffix typool typool-; typool typool-uniquify typool typool-every typool typool-provider typool typool-
        if len(rps) < 2:
            continue
        for o, rp, _ in provs:
            need_by_file[o].append((typool_sym, typool_sym + "_" + hashlib.md5(rp.encode()).hexdigest()[:8]))
        continue
    if len(rps) < 2:
        continue
    keeper = want.get(typool_sym)
    if keeper not in rps:
        keeper = first_strong.get(typool_sym, first_any.get(typool_sym))
    for o, rp, _ in provs:
        if rp == keeper:
            continue
        need_by_file[o].append((typool_sym, typool_sym + loser_suffix(rp)))

if need_by_file and not oc:
    nneed = sum(len(v) for v in need_by_file.values())
    print("g05_relink_xlang: ERROR s295 Darwin G.7 typool typool-needs typool typool-objcopy typool typool-to typool typool-demote typool typool-%d typool typool-loser typool typool-external typool typool-def(s)" % nneed, file=sys.stderr)
    sys.exit(1)

# typool typool-Demote typool typool-on typool typool-sidecar typool typool-copies typool typool-only typool typool-; typool typool-do typool typool-not typool typool-mutate typool typool-live typool typool-.o typool typool-files typool typool-in typool typool-place typool typool-
# typool typool-(typool typool typool-shown typool typool-in-place typool typool-redefine typool typool-broke typool typool-official typool typool-cg002 typool typool-nm typool typool-gate typool typool-on typool typool-_arm64_enc_addsub_sp_imm_chunks typool typool-so typool typool-the typool typool-override typool typool-was typool typool-not typool typool-prepended typool typool-→ typool typool-undef).
g7dir = "build_asm/g05_s295_g7"
if os.path.isdir(g7dir):
    shutil.rmtree(g7dir)
os.makedirs(g7dir, exist_ok=True)

demote_n = 0
replaced = {}
for o, pairs in need_by_file.items():
    uniq = []
    seen_s = set()
    for old, new in pairs:
        if old in seen_s:
            continue
        seen_s.add(old)
        uniq.append((old, new))
    try:
        rp = os.path.realpath(o)
    except OSError:
        rp = o
    side = os.path.join(g7dir, hashlib.md5(rp.encode()).hexdigest()[:12] + "_" + os.path.basename(o))
    shutil.copy2(o, side)
    cmd = [oc]
    for old, new in uniq:
        cmd.append("--redefine-sym=" + old + "=" + new)
    cmd.append(side)
    r = subprocess.run(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True, errors="replace")
    if r.returncode != 0:
        print("g05_relink_xlang: ERROR s295 typool typool-demote typool typool-via typool typool-redefine-sym typool typool-failed typool typool-on typool typool-sidecar typool typool-%s typool typool-from typool typool-%s typool typool-(rc typool typool-%d): typool typool-%s" % (side, o, r.returncode, (r.stderr or "").strip()), file=sys.stderr)
        sys.exit(1)
    # s308: typool typool-retarget typool typool-same-TU typool typool-relocs typool typool-for typool typool-LINK_WINNERS
    # typool typool-keepers typool typool-only typool typool-; typool typool-leave typool typool-the typool typool-loser typool typool-T typool typool-under typool typool-its typool typool-unique typool typool-name typool typool-; typool typool-do typool typool-not typool typool-unwind typool typool-G.7 typool typool-or typool typool-s285 typool typool-.
    winner_pairs = [(old, new) for old, new in uniq if old in want]
    if winner_pairs:
        if not os.path.isfile(retarget_py):
            print("g05_relink_xlang: ERROR s308 typool typool-Darwin typool typool-G.7 typool typool-retarget typool typool-script typool typool-missing typool typool-%s" % retarget_py, file=sys.stderr)
            sys.exit(1)
        r2 = subprocess.run([sys.executable, retarget_py, side] + [old + "=" + new for old, new in winner_pairs], stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True, errors="replace")
        if r2.stderr:
            sys.stderr.write(r2.stderr)
            if not r2.stderr.endswith("\n"):
                sys.stderr.write("\n")
        if r2.returncode != 0:
            print("g05_relink_xlang: ERROR s308 typool typool-Darwin typool typool-G.7 typool typool-retarget typool typool-failed typool typool-on typool typool-sidecar typool typool-%s typool typool-(rc typool typool-%d)" % (side, r2.returncode), file=sys.stderr)
            sys.exit(1)
    replaced[o] = side
    demote_n += len(uniq)

if replaced:
    objs = [replaced.get(o, o) for o in objs]

if demote_n or dropped:
    print("g05_relink_xlang: s295 Darwin G.7 typool typool-single typool typool-authority typool typool-(dedup %d, typool typool-demote typool typool-%d typool typool-loser typool typool-external typool typool-def(s) typool typool-via typool typool-redefine-sym typool typool-on typool typool-sidecar typool typool-copies)" % (dropped, demote_n), file=sys.stderr)

if not objs:
    print("g05_relink_xlang: ERROR s295 Darwin typool typool-OBJS typool typool-empty typool typool-after typool typool-dedup", file=sys.stderr)
    sys.exit(1)
print(" ".join(objs))
PYEOF
) || exit 1
  if [ -z "$_s295_new" ]; then
    echo "g05_relink_xlang: ERROR s295 Darwin typool typool-OBJS typool typool-empty typool typool-after typool typool-G.7" >&2
    exit 1
  fi
  OBJS="$_s295_new"
  unset _s295_oc _s295_new _s295_retarget
fi

n_objs=$(printf '%s\n' "$OBJS" | wc -w | tr -d ' ')

# w2060: snapshot this stage's compiler before the link replaces it. The two
# host-cc leaf vehicles below (std/fs/fs.o, std/string/string.o) are rebuilt
# by the compiler that runs this stage (g1 <- v1, g2 <- g1, g3 <- g2), the
# same compiler that built every other object of the stage. Same preference
# as pure_asm_x_to_o: ./xlang, then ./xlang_asm. PLATFORM: LINUX|DARWIN.
# Windows: keep the .exe name so the copy stays runnable. PLATFORM: SHARED.
_G05_STAGE_X=""
_G05_STAGE_X_FROM=""
_G05_STAGE_DIR=""
# Windows has no writable /tmp; TEMP is set by the build env. PLATFORM: SHARED.
_G05_TMPROOT="${TMPDIR:-${TEMP:-/tmp}}"
for _sx_cand in xlang xlang.exe xlang_asm xlang_asm.exe; do
  if [ -f "$_sx_cand" ] && [ -x "$_sx_cand" ] && [ -s "$_sx_cand" ]; then
    _G05_STAGE_DIR="$(mktemp -d "$_G05_TMPROOT/g05_stage_x.XXXXXX" 2>/dev/null || echo "$_G05_TMPROOT/g05_stage_x.$$")"
    mkdir -p "$_G05_STAGE_DIR"
    _G05_STAGE_X="$_G05_STAGE_DIR/$_sx_cand"
    if cp -p "$_sx_cand" "$_G05_STAGE_X" && chmod +x "$_G05_STAGE_X"; then
      _G05_STAGE_X_FROM="$PWD/$_sx_cand"
    else
      rm -rf "$_G05_STAGE_DIR"
      _G05_STAGE_X=""
      _G05_STAGE_DIR=""
    fi
    break
  fi
done

g05_force_cc() {
  [ "${XLANG_G05_FORCE_CC:-0}" = "1" ] || [ "${XLANG_SEED_LINK_FORCE_CC:-0}" = "1" ]
}

# Named CC residual only (FORCE_CC escape or pure-ld ineligible host).
# wave774: not used as silent fallback after pure-ld failure.
run_g05_cc_residual() {
  # shellcheck disable=SC2086
  echo "g05_relink_xlang: $CC ... -o $OUT  ($n_objs objs; CC residual)"
  # w2055: Windows links through this path; with WINNERS set it writes a
  # GNU ld map and runs the same winner check. PLATFORM: WINDOWS.
  _cmap=""
  case "$(uname -s 2>/dev/null)" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      if [ -n "$WINNERS" ]; then
        _cmap="build_asm/$(basename "$OUT").ldmap"
        rm -f "$_cmap"
      fi
      ;;
  esac
  # shellcheck disable=SC2086
  $CC $CFLAGS ${_cmap:+-Wl,-Map=$_cmap} -o "$OUT" $OBJS
  echo "g05_relink_xlang: OK CC residual $OUT" >&2
  if [ -n "$_cmap" ]; then
    # FORCE_CC DIG path: winner misses must not skip win_patch (PE dual-T
    # fold). Soft-fail under FORCE_CC; hard-fail on product pure-ld path.
    # PLATFORM: WINDOWS.
    if ! g05_check_link_winners "$_cmap"; then
      if g05_force_cc; then
        echo "g05_relink_xlang: WARN winner check FAIL under FORCE_CC (continue → win_patch)" >&2
      else
        exit 1
      fi
    fi
  fi
}

# w2055: read the link map (Darwin ld64 -map or GNU ld -Map) and prove each
# "sym=object" pair in WINNERS resolved to that object. A miss means the
# weakened pabi copy won.
g05_check_link_winners() {
  python3 - "$1" $WINNERS <<'PYEOF'
import os, re, sys
mp = sys.argv[1]
objs, syms, sec = {}, {}, None
for line in open(mp, encoding="utf-8", errors="replace"):
    if line.startswith("# Object files:"):
        sec = "o"; continue
    if line.startswith("# Sections:"):
        sec = None; continue
    if line.startswith("# Symbols:"):
        sec = "s"; continue
    if sec == "o":
        m = re.match(r"\[\s*(\d+)\]\s+(.*)$", line.rstrip("\n"))
        if m:
            objs[m.group(1)] = m.group(2)
    elif sec == "s":
        m = re.match(r"0x[0-9A-Fa-f]+\s+0x[0-9A-Fa-f]+\s+\[\s*(\d+)\]\s+(\S+)$", line.rstrip("\n"))
        if m:
            syms.setdefault(m.group(2), []).append(m.group(1))
if not objs:
    # GNU ld -Map: an input-section line names the object; the symbol lines
    # under it (address + name) are the definitions that won.
    syms, cur, pend = {}, None, False
    for line in open(mp, encoding="utf-8", errors="replace"):
        t = line.rstrip("\n")
        m = re.match(r"^ (\.\S+)?\s+0x[0-9a-fA-F]+\s+0x[0-9a-fA-F]+\s+(\S+\.o)\s*$", t)
        if m and (m.group(1) or pend):
            cur = m.group(2); pend = False; continue
        if re.match(r"^ \.\S+\s*$", t):
            pend = True; continue
        pend = False
        m = re.match(r"^\s+0x[0-9a-fA-F]+\s+([A-Za-z_][\w.$]*)\s*$", t)
        if m and cur:
            k = "g%d" % len(objs)
            objs[k] = cur
            syms.setdefault(m.group(1), []).append(k)
bad = 0
for pair in sys.argv[2:]:
    sym, _, want = pair.partition("=")
    got = [objs.get(i, "?") for i in syms.get(sym, [])]
    # knife 254: ALE linked last may also list the same name (local /
    # no_dead_strip). Tip first-wins when want is among providers.
    want_r = os.path.realpath(want)
    want_b = os.path.basename(want_r)
    def typool_same_authority(g):
        got_r = os.path.realpath(g)
        if got_r == want_r:
            return True
        # typool typool-s295 typool typool-Darwin typool typool-G.7 typool typool-demotes typool typool-on typool typool-sidecar typool typool-copies typool typool-; typool typool-a typool typool-sidecar typool typool-of typool typool-the typool typool-registered typool typool-winner typool typool-object typool typool-is typool typool-the typool typool-same typool typool-authority typool typool-
        gdir, gbase = os.path.split(got_r)
        if os.path.basename(gdir) == "g05_s295_g7":
            m = re.match(r"^[0-9a-f]{12}_(.+)$", gbase)
            if m and m.group(1) == want_b:
                return True
        return False
    ok = any(typool_same_authority(g) for g in got)
    print("g05_relink_xlang: winner %s -> %s %s" % (sym, ",".join(got) or "missing", "OK" if ok else "FAIL (want %s)" % want), file=sys.stderr)
    bad += not ok
sys.exit(1 if bad else 0)
PYEOF
}

# note743y.5: egg frame undercount → patch sub $imm,%rsp before pure-ld.
# PLATFORM: LINUX only (objdump x86_64 ELF). Darwin Cap uses tip chkstk.
if [ "$(uname -s)" = "Linux" ] && [ -f scripts/linux_patch_elf_frame_min.py ]; then
  python3 scripts/linux_patch_elf_frame_min.py || true
fi

# pure-ld required when freestanding-eligible and not forced to CC residual.
run_g05_pure_ld_required() {
  entry=""
  tail=""
  extra=""

  # Product freestanding entry (matches MAIN_LINK_FLAGS / cold SEED_LINK_ENTRY).
  entry="$(pure_ld_default_entry)"
  if bootstrap_wants_nostdlib; then
    # PLATFORM: LINUX — map cc -nostdlib -static -Wl,--gc-sections → pure ld flags.
    # No -lc; freestanding_io + nostdlib stubs already in G05_OBJS.
    extra="-static --gc-sections"
    if [ "${XLANG_G05_LINUX_FORCE_U_CALL_ARG:-0}" = "1" ]; then
      extra="$extra -u glue_emit_one_call_arg_elf_c"
      echo "g05_relink_xlang: 10.22 Linux -u glue_emit_one_call_arg_elf_c (keep call_arg soft)" >&2
    fi
    if [ "${XLANG_G05_LINUX_FORCE_U_REVERSE_INFER:-0}" = "1" ]; then
      extra="$extra -u typeck_field_reverse_infer_base_type"
      echo "g05_relink_xlang: 10.22 Linux -u typeck_field_reverse_infer_base_type (keep reverse_infer soft)" >&2
    fi
    if [ "${XLANG_G05_LINUX_FORCE_U_DURABLE:-0}" = "1" ]; then
      extra="$extra -u glue_asm_emit_array_lit_durable_ptr_rax_elf_c"
      echo "g05_relink_xlang: 10.22 Linux -u durable_ptr (keep thin)" >&2
    fi
    if [ "${XLANG_G05_LINUX_FORCE_U_FA_ARRAY:-0}" = "1" ]; then
      extra="$extra -u fa_array_lit_into_rbx"
      echo "g05_relink_xlang: 10.22 Linux -u fa_array_lit (egg emit_return; thin helper)" >&2
    fi
    # 10.22: keep w211 resolve/var_off T through tip-cold (opt/si CG002 if only W)
    if printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])call_arg_const_off\.o([[:space:]]|$)"; then
      extra="$extra -u glue_call_arg_resolve_var_stack_off_elf_c"
      echo "g05_relink_xlang: 10.22 Linux -u call_arg_resolve (w211)" >&2
    fi
    if printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])const_var_off\.o([[:space:]]|$)"; then
      extra="$extra -u glue_var_expr_stack_off_elf_c"
      echo "g05_relink_xlang: 10.22 Linux -u var_expr_stack_off (w211)" >&2
    fi
    # w2064: assign_index_true_i8.o is the only definition of
    # glue_emit_assign_index_elf_c. Linux assign.o does not reference
    # it, so --gc-sections drops it and the winner check reports a miss.
    # Keep that authority object on the link map. PLATFORM: LINUX.
    if printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])assign_index_true_i8\.o([[:space:]]|$)"; then
      extra="$extra -u glue_emit_assign_index_elf_c"
      echo "g05_relink_xlang: Linux -u glue_emit_assign_index_elf_c (keep assign_index winner)" >&2
    fi
    # field_load_sz_bytes_eq_hostcc.o is the only T of field_load_sz_bytes_eq.
    # w326_pool_append_hostcc.o is the only T of w326_pool_append_pos.
    # Nothing else on the Linux link references them, so --gc-sections drops
    # both and the winner check reports a miss. Same keep as assign_index.
    # PLATFORM: LINUX.
    if printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])field_load_sz_bytes_eq_hostcc\.o([[:space:]]|$)"; then
      extra="$extra -u field_load_sz_bytes_eq"
      echo "g05_relink_xlang: Linux -u field_load_sz_bytes_eq (keep field_load winner)" >&2
    fi
    if printf "%s" " $OBJS " | grep -Eq "(^|[[:space:]/])w326_pool_append_hostcc\.o([[:space:]]|$)"; then
      extra="$extra -u w326_pool_append_pos"
      echo "g05_relink_xlang: Linux -u w326_pool_append_pos (keep pool_append winner)" >&2
    fi
    if [ "${XLANG_G05_LINUX_FORCE_U_LANE_SCALAR:-0}" = "1" ]; then
      extra="$extra -u glue_emit_vector_lane_scalar_binop_elf_c"
      echo "g05_relink_xlang: 10.22 Linux -u lane_scalar (keep thin)" >&2
    fi
    tail=""
  else
    # Darwin / Linux-with-libc freestanding (nostartfiles-style).
    tail="$(pure_ld_default_libc_tail)"
  fi
  _map=""
  if [ -n "$WINNERS" ]; then
    _map="build_asm/$(basename "$OUT").ldmap"
    rm -f "$_map"
    case "$(uname -s 2>/dev/null)" in
      Darwin) extra="$extra -map $_map" ;;
      Linux) extra="$extra -Map=$_map" ;;
      *) _map="" ;;
    esac
  fi
  echo "g05_relink_xlang: pure-ld → $OUT  ($n_objs objs)" >&2
  if pure_ld_try_link "$OUT" "$OBJS" "$entry" "$tail" "$extra" ""; then
    echo "g05_relink_xlang: OK pure-ld $OUT" >&2
    if [ -n "$_map" ]; then
      g05_check_link_winners "$_map" || exit 1
    fi
    # 10.22: if call_args still PC-calls _prev (in-object redefine), retarget product.
    if [ "${XLANG_G05_LINUX_FORCE_U_CALL_ARG:-0}" = "1" ] && [ -x "$OUT" ] \
      && [ -f scripts/g05_elf_retarget_call_arg_prev_product.py ]; then
      python3 scripts/g05_elf_retarget_call_arg_prev_product.py "$OUT" \
        || echo "g05_relink_xlang: WARN call_arg product retarget failed" >&2
    fi
    return 0
  fi
  echo "g05_relink_xlang: FAIL pure-ld for $OUT (no silent CC fallback; set XLANG_G05_FORCE_CC=1 for escape)" >&2
  exit 1
}

# Decision tree (wave774):
#   FORCE_CC=1              → named CC residual only
#   !freestanding_ok        → named CC residual only (ineligible host)
#   else                    → pure-ld required (hard fail on miss)
if g05_force_cc; then
  echo "g05_relink_xlang: pure-ld skipped (FORCE_CC) → CC residual only" >&2
  run_g05_cc_residual
elif ! pure_ld_freestanding_ok; then
  echo "g05_relink_xlang: pure-ld ineligible (host not freestanding) → CC residual only" >&2
  run_g05_cc_residual
else
  run_g05_pure_ld_required
fi

# note743y.6.1: tip-cold egg one.o undercounts frames; tip emits chkstk.
# Full tip sidecars refresh broke the second pure-ld (skip_egg UNDEFs).
# Only tip-rebuild one.o (for_call_args); keep first-link product on fail.
# PLATFORM: LINUX. Egg ELF frame patch remains for the first link.
if [ "$(uname -s)" = "Linux" ] && [ "${XLANG_G05_TIP_SIDECAR_REFRESH:-1}" = "1" ]; then
  _y6_tip=""
  if [ -x "$OUT" ]; then
    _y6_tip="$OUT"
  elif [ -x "./$OUT" ]; then
    _y6_tip="./$OUT"
  elif [ -x ./xlang_asm ]; then
    _y6_tip=./xlang_asm
  fi
  if [ -n "$_y6_tip" ] && [ -f src/runtime_pipeline_abi_for_call_args_thin.x ]; then
    echo "g05_relink_xlang: note743y.6.1 tip-refresh one.o via $_y6_tip" >&2
    cp -f "$_y6_tip" "${OUT}.pre_y6"
    _y6_work="$(mktemp -d "${TMPDIR:-/tmp}/g05_y6_one.XXXXXX")"
    if timeout 300 "$_y6_tip" -c -backend asm \
        -o "$_y6_work/one.o" src/runtime_pipeline_abi_for_call_args_thin.x >/dev/null 2>&1 \
      && [ -s "$_y6_work/one.o" ]; then
      mkdir -p build_asm/selfhost_pabi
      cp -f "$_y6_work/one.o" build_asm/selfhost_pabi/one.o
      # weaken extras; keep for_call_args strong (same as sidecars)
      while read -r _ys; do
        [ -n "$_ys" ] || continue
        [ "$_ys" = "pipeline_asm_emit_expr_elf_for_call_args" ] && continue
        objcopy --weaken-symbol="$_ys" build_asm/selfhost_pabi/one.o 2>/dev/null || true
      done < <(nm "$_y6_work/one.o" | awk '$2=="T"{print $3}')
      echo "g05_relink_xlang: note743y.6.1 tip one.o OK; second pure-ld" >&2
      # Subshell: run_g05_pure_ld_required uses exit 1 on fail.
      if ( run_g05_pure_ld_required ); then
        rm -f "${OUT}.pre_y6"
      else
        echo "g05_relink_xlang: WARN tip one.o second pure-ld failed; restore first-link product" >&2
        mv -f "${OUT}.pre_y6" "$OUT"
        chmod +x "$OUT" 2>/dev/null || true
      fi
    else
      echo "g05_relink_xlang: WARN tip one.o rebuild failed; keeping first-link product" >&2
      rm -f "${OUT}.pre_y6"
    fi
    rm -rf "$_y6_work"
  fi
fi

# w1010: PE mega same-TU leftover body_sync / emit_let_init → jmp to host-gcc twin.
# PLATFORM: WINDOWS only (script no-ops on Mach-O/ELF).
# MinGW -o xlang often materializes as xlang.exe; resolve before cp/patch.
case "$(uname -s 2>/dev/null)" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    if [ -f "${OUT}.exe" ]; then
      OUT="${OUT}.exe"
    fi
    if [ -f scripts/win_patch_body_sync_jmp.py ] && [ -f "$OUT" ]; then
      python3 scripts/win_patch_body_sync_jmp.py "$OUT" || { echo "g05_relink_xlang: win_patch_body_sync_jmp failed" >&2; exit 1; }
    fi
    # Win tip P001/dig_min: face tramp/primary lex pass + literal kind ebx
    # (DIG 2026-11-09). Symbol-relative PE patches; idempotent.
    if [ -f scripts/win_tip_p001_face_pe_patch.py ] && [ -f "$OUT" ]; then
      python3 scripts/win_tip_p001_face_pe_patch.py "$OUT" || { echo "g05_relink_xlang: win_tip_p001_face_pe_patch failed" >&2; exit 1; }
    fi
    # DIG s243: tipU lexer_next_body_into int-digit `else { break; }` is
    # jmp-to-while-head → spin on ';' after `return 7;` (is_digit/sep OK,
    # never leave the loop). Soft Cap: VA-independent PE retarget of each
    # typool-wrong break past the continue trampoline (existing script).
    # PLATFORM: WINDOWS.
    if [ -f scripts/win_patch_lexer_next_body_into_int_break.py ] && [ -f "$OUT" ]; then
      python3 scripts/win_patch_lexer_next_body_into_int_break.py "$OUT" \
        || { echo "g05_relink_xlang: win_patch_lexer_next_body_into_int_break failed" >&2; exit 1; }
    fi
    # DIG s280: typool lexer_next_impl pos>=len EOF arm copies wrong slot
    # -0x70 instead of TOKEN_EOF at -0xe0. Redirect only that arm to the
    # host-cc lexer_emit_eof_token thin, then jmp impl epilogue.
    # Do not replace lexer_next_impl. PLATFORM: WINDOWS.
    if [ -f scripts/win_patch_lexer_next_impl_eof_arm.py ] && [ -f "$OUT" ]; then
      python3 scripts/win_patch_lexer_next_impl_eof_arm.py "$OUT" \
        || { echo "g05_relink_xlang: win_patch_lexer_next_impl_eof_arm failed" >&2; exit 1; }
    fi
    # .x lexer_parse_float_span drops integer digits (1.0 → 0.0). The
    # host-cc twin is linked, but the emit call stays inside lexer_x.o.
    # Jmp each sub-$0x458 entry at the host-cc body. PLATFORM: WINDOWS.
    if [ -f scripts/win_patch_lexer_parse_float_span_jmp.py ] && [ -f "$OUT" ]; then
      python3 scripts/win_patch_lexer_parse_float_span_jmp.py "$OUT" \
        || { echo "g05_relink_xlang: win_patch_lexer_parse_float_span_jmp failed" >&2; exit 1; }
    fi
    # Peek reads Token.float_val at +24. The live emitter stored it at +32,
    # so `div = 1.0` became `div = 0.000000`. PLATFORM: WINDOWS.
    if [ -f scripts/win_patch_lex_peek_float_slot.py ] && [ -f "$OUT" ]; then
      python3 scripts/win_patch_lex_peek_float_slot.py "$OUT" \
        || { echo "g05_relink_xlang: win_patch_lex_peek_float_slot failed" >&2; exit 1; }
    fi
    # STRING ident_len is stored at token+0x30, past the 48-byte memcpy,
    # so import("...") sees length 0. Move that one movl to +0x28.
    # PLATFORM: WINDOWS. Pattern-absent is success.
    if [ -f scripts/win_patch_lexer_emit_string_ident_len.py ] && [ -f "$OUT" ]; then
      python3 scripts/win_patch_lexer_emit_string_ident_len.py "$OUT" \
        || { echo "g05_relink_xlang: win_patch_lexer_emit_string_ident_len failed" >&2; exit 1; }
    fi
    # Tip driver_run_asm_backend loads the 7th arg (argv) from 0x10(%rbp),
    # the rcx home, instead of the stack slot at 0x40(%rbp). -c then calls
    # strcmp on path bytes and segfaults. Patch before the product copies.
    # PLATFORM: WINDOWS.
    if [ -f scripts/win_pe_argv7_patch.py ] && [ -f "$OUT" ]; then
      python3 scripts/win_pe_argv7_patch.py "$OUT" \
        || echo "g05_relink_xlang: WARN argv7 patch skipped" >&2
    fi
    ;;
esac

# knife253 / 9.1: Darwin ale leftovers define local (t) twins of global (T)
# symbols; same-TU calls bind the short local and break struct-lit / option L2.
# Trampoline every t->T pair in the freshly linked product, then ad-hoc codesign
# (TEXT was rewritten). PLATFORM: DARWIN only.
case "$(uname -s 2>/dev/null)" in
  Darwin)
    if [ "${XLANG_SKIP_DARWIN_TRAMP:-0}" != "1" ] && [ -f scripts/darwin_tramp_local_shadows_to_global.py ]; then
      python3 scripts/darwin_tramp_local_shadows_to_global.py "$OUT"         || { echo "g05_relink_xlang: darwin_tramp_local_shadows_to_global failed" >&2; exit 1; }
      codesign --sign - --force --timestamp=none "$OUT" 2>/dev/null         || codesign -f -s - "$OUT"         || { echo "g05_relink_xlang: codesign after trampoline failed" >&2; exit 1; }
      echo "g05_relink_xlang: Darwin local-shadow trampolines + codesign OK" >&2
    fi
    # 10.68 Prefer-M2: Cap tip size ≤10M — localize leftover external Lxml_*
    # (modlet homes) then strip local symtab; ad-hoc resign. Probe on tip
    # 10710672 → localize+strip-x+resign 10470048 (under 10485760). Does not
    # raise Soft Cap/nail. PLATFORM: DARWIN only.
    if [ "${XLANG_SKIP_DARWIN_SIZE_STRIP:-0}" != "1" ] && [ -f "$OUT" ]; then
      _sz_oc=""
      if command -v llvm-objcopy >/dev/null 2>&1; then _sz_oc=llvm-objcopy
      elif [ -x /opt/homebrew/opt/llvm/bin/llvm-objcopy ]; then _sz_oc=/opt/homebrew/opt/llvm/bin/llvm-objcopy
      elif [ -x /usr/local/opt/llvm/bin/llvm-objcopy ]; then _sz_oc=/usr/local/opt/llvm/bin/llvm-objcopy
      fi
      _sz_loc="$(mktemp "${TMPDIR:-/tmp}/g05_lxml_loc.XXXXXX")"
      nm -g "$OUT" 2>/dev/null | awk '$2 ~ /^[A-Z]$/ && $3 ~ /^_Lxml_/ { print $3 }' | sort -u > "$_sz_loc" || true
      if [ -s "$_sz_loc" ] && [ -n "$_sz_oc" ]; then
        if "$_sz_oc" --localize-symbols="$_sz_loc" "$OUT" 2>/dev/null; then
          echo "g05_relink_xlang: Darwin localized $(wc -l < "$_sz_loc" | tr -d ' ') Lxml_* for size strip" >&2
        else
          echo "g05_relink_xlang: WARN llvm-objcopy localize Lxml failed; strip -x only" >&2
        fi
      fi
      rm -f "$_sz_loc"
      if strip -x "$OUT" 2>/dev/null; then
        codesign --sign - --force --timestamp=none "$OUT" 2>/dev/null           || codesign -f -s - "$OUT"           || { echo "g05_relink_xlang: codesign after size strip failed" >&2; exit 1; }
        echo "g05_relink_xlang: Darwin size strip -x + codesign OK (size=$(wc -c < "$OUT" | tr -d ' '))" >&2
      else
        echo "g05_relink_xlang: WARN strip -x failed; product size unchanged" >&2
      fi
    fi
    ;;
esac

# w1499: copy onto a fresh inode. macOS keeps the code signature of an
# executable it already ran cached per vnode, so cp over the old file can make
# the next exec die with SIGKILL ("load code signature error 2").
# PLATFORM: MACOS needs it; SHARED harmless.
_g05_cp_fresh() {
  [ "$1" = "$2" ] && return 0
  # Windows MinGW: after -o xlang materializes as xlang.exe, the bare
  # name and the .exe name are the same file. A string compare misses
  # that; rm -f would be unsafe, and `cp -f xlang.exe xlang` exits 1
  # ("are the same file") under set -e, so later xlang-c.exe sync never
  # runs (DIG 2026-11-10, formal L4 @ de6a59418). PLATFORM: WINDOWS.
  case "$(uname -s 2>/dev/null)" in
    MINGW*|MSYS*|CYGWIN*|Windows_NT*)
      # Same path pair is one file when MinGW -o xlang lands on xlang.exe.
      # A bare xlang left from an earlier copy is a different inode; that
      # one must be replaced or ./xlang stays on the previous image.
      if [ "$1" = "$2.exe" ] || [ "$2" = "$1.exe" ]; then
        _g05_i1=$(ls -i "$1" 2>/dev/null | awk '{print $1; exit}') || true
        _g05_i2=$(ls -i "$2" 2>/dev/null | awk '{print $1; exit}') || true
        if [ -n "$_g05_i1" ] && [ "$_g05_i1" = "$_g05_i2" ]; then
          return 0
        fi
      fi
      ;;
  esac
  if [ -e "$1" ] && [ -e "$2" ]; then
    _g05_i1=$(ls -i "$1" 2>/dev/null | awk '{print $1; exit}') || true
    _g05_i2=$(ls -i "$2" 2>/dev/null | awk '{print $1; exit}') || true
    if [ -n "$_g05_i1" ] && [ "$_g05_i1" = "$_g05_i2" ]; then
      return 0
    fi
  fi
  rm -f "$2"
  if ! cp -f "$1" "$2"; then
    # Git bash /usr/bin/cp maps a bare dest onto the existing .exe and
    # exits 1 ("are the same file") after that bare name was removed.
    # Python open() keeps the literal name. PLATFORM: WINDOWS.
    case "$(uname -s 2>/dev/null)" in
      MINGW*|MSYS*|CYGWIN*|Windows_NT*)
        python3 -c 'import shutil,sys; shutil.copyfile(sys.argv[1], sys.argv[2])' "$1" "$2"
        chmod +x "$2"
        ;;
      *)
        return 1
        ;;
    esac
  fi
}
_g05_cp_fresh "$OUT" "$XLANG_C"
_g05_cp_fresh "$OUT" "$BOOTSTRAP"
echo "g05_relink_xlang OK ($OUT → $XLANG_C + $BOOTSTRAP)"

# Always sync product asm name after g05. On Windows MinGW, L2 defaults to
# ./compiler/xlang_asm (no .exe) while -o xlang materializes as xlang.exe —
# a stale bare xlang_asm silently fails hello/si while xlang_asm.exe is green.
# PLATFORM: WINDOWS sync both names; SHARED sync bare xlang_asm.
_g05_cp_fresh "$OUT" xlang_asm
echo "g05_relink_xlang: synced xlang_asm"
case "$(uname -s 2>/dev/null)" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    _g05_cp_fresh "$OUT" xlang_asm.exe
    echo "g05_relink_xlang: synced xlang_asm.exe"
    # MinGW -o writes xlang.exe. The copies above publish xlang_asm,
    # xlang_asm.exe, the unsuffixed xlang-c, and bootstrap_xlangc.
    # They do not publish the literal bare xlang, which ./xlang and the
    # stage identity check both open, nor xlang-c.exe, which the nine
    # driver leaves exec (pick_xlang). Leaving either name on the previous
    # image makes the next generation compare or compile with the old
    # compiler. CPython isfile does not add the Git bash .exe suffix.
    # _g05_cp_fresh removes only the literal destination; a bare name does
    # not delete the .exe sibling. PLATFORM: WINDOWS.
    if python3 -c 'import os,sys; raise SystemExit(0 if os.path.isfile(sys.argv[1]) else 1)' xlang; then
      _g05_cp_fresh "$OUT" xlang
      echo "g05_relink_xlang: synced xlang"
    fi
    _g05_cp_fresh "$OUT" xlang-c.exe
    echo "g05_relink_xlang: synced xlang-c.exe"
    ;;
esac

# w1545 (Windows FORCE refresh of every leaf, failures kept with a WARN) is
# folded into the shared block below (w2060): one freshness rule and a hard
# fail on every host. PLATFORM: SHARED.

# w2055: Linux leaves were only ever built when missing. A source change in a
# leaf module (80fd8b8ee: core/option out-pointer returns) left the old object
# in place and user programs linked the stale ABI (L2 opt exit 134). Rebuild
# only leaves the std module script reports stale (ensure without FORCE), with
# the product's asm backend so no host C compiler runs. Keep the old leaf when
# the rebuild fails.
# w2055: Darwin too. Its leaves were never refreshed either (core/option
# kept the by-value ABI, L2 opt hit expect_i32's panic), and its default
# leaf backend is C plus the host compiler, so refresh here with asm.
# w2060: Windows takes the same block (was the w1545 FORCE loop that kept a
# failed leaf with only a WARN). PLATFORM: LINUX|DARWIN|WINDOWS.
case "$(uname -s 2>/dev/null)" in
  Linux|Darwin|MINGW*|MSYS*|CYGWIN*|Windows_NT*)
    case "$OUT" in /*|?:*) _refresh_x="$OUT" ;; *) _refresh_x="./$OUT" ;; esac
    _kept_stale=""
    # The refresh must not fall back to the module script's C path: a cc
    # that always fails sits first on PATH, so an asm failure keeps the old
    # leaf instead of adding a host compiler run.
    _nocc_dir=$(mktemp -d "$_G05_TMPROOT/g05_nocc.XXXXXX" 2>/dev/null || echo "$_G05_TMPROOT/g05_nocc.$$")
    mkdir -p "$_nocc_dir"
    for _ccn in cc gcc clang; do
      printf '#!/bin/sh\necho "g05_relink_xlang: host $0 blocked during leaf refresh" >&2\nexit 1\n' > "$_nocc_dir/$_ccn"
      chmod +x "$_nocc_dir/$_ccn"
    done
    # w2060 (manager ruling A): std/fs/fs.o and std/string/string.o have no
    # asm vehicle; their dedicated scripts (xlang_compile_std_fs_formal.sh,
    # xlang_compile_std_string_o.sh) compile the product's emitted C with the
    # host cc lines they already carry. Host cc is allowed for those two
    # scripts only, through a logging wrapper; every other leaf keeps the
    # always-failing cc above. Freshness is one rule on every host: a leaf is
    # STALE when the shared script's own source check says so, or when this
    # stage's compiler is newer than the leaf (so g1, g2 and g3 each rebuild
    # it with their own compiler). A missing leaf is skipped (refresh only,
    # same as every other leaf). A failed rebuild restores the old leaf and
    # stops the relink: no ALLOW escape. PLATFORM: LINUX|DARWIN.
    _ccv_x="${_G05_STAGE_X:-$_refresh_x}"
    _ccv_from="${_G05_STAGE_X_FROM:-$_refresh_x}"
    if command -v sha256sum >/dev/null 2>&1; then
      _ccv_sha=$(sha256sum "$_ccv_x" | cut -c1-16)
    else
      _ccv_sha=$(shasum -a 256 "$_ccv_x" | cut -c1-16)
    fi
    _ccv_id="$_ccv_sha@$(stat -c %Y "$_ccv_x" 2>/dev/null || stat -f %m "$_ccv_x" 2>/dev/null || echo 0)"
    _ccv_hostcc=$(cd .. && git ls-files 'compiler/*.c' 2>/dev/null | wc -l | tr -d ' ')
    _ccv_dir=$(mktemp -d "$_G05_TMPROOT/g05_ccv.XXXXXX" 2>/dev/null || echo "$_G05_TMPROOT/g05_ccv.$$")
    mkdir -p "$_ccv_dir"
    for _ccn in cc gcc clang; do
      _ccv_real=$(command -v "$_ccn" 2>/dev/null || true)
      if [ -n "$_ccv_real" ]; then
        # Log to a file: the vehicles send cc stderr to their own temp files.
        printf '#!/bin/sh\necho "cc-vehicle exec %s $*" >> "%s/calls"\nexec "%s" "$@"\n' \
          "$_ccn" "$_ccv_dir" "$_ccv_real" > "$_ccv_dir/$_ccn"
      else
        printf '#!/bin/sh\necho "g05_relink_xlang: cc-vehicle %s not installed" >&2\nexit 1\n' \
          "$_ccn" > "$_ccv_dir/$_ccn"
      fi
      chmod +x "$_ccv_dir/$_ccn"
    done
    for _leaf in ../core/*/*.o ../std/*/*.o ../std/*/*/*.o; do
      [ -s "$_leaf" ] || continue
      case "$_leaf" in
        ../std/fs/fs.o|../std/string/string.o)
          # w2060: the link above runs before this refresh, so the leaf is
          # newer than the product that was just linked; with mtime alone the
          # next stage saw its compiler as older and skipped (g1 rebuilt, g2
          # skipped, g3 rebuilt). Record which compiler built the leaf and
          # rebuild when the record is missing or names another content hash.
          # A stage2 relink that rewrites the same compiler bytes gets a new
          # mtime; that mtime must not force the leaf again. PLATFORM: SHARED.
          _ccv_stamp="build_asm/g05_leaf_stamp/$(echo "$_leaf" | sed 's#^\.\./##; s#/#_#g').id"
          _ccv_prev=$(cat "$_ccv_stamp" 2>/dev/null || echo none)
          _ccv_prev_sha=${_ccv_prev%@*}
          _ccv_force=0
          [ "$_ccv_prev_sha" = "$_ccv_sha" ] || _ccv_force=1
          echo "g05_relink_xlang: cc-vehicle $_leaf compiler=$_ccv_from sha=$_ccv_sha force=$_ccv_force id=$_ccv_id prev=$_ccv_prev host-cc=$_ccv_hostcc"
          cp -fp "$_leaf" "$_leaf.w2055bak"
          _before=$(stat -c %Y "$_leaf" 2>/dev/null || stat -f %m "$_leaf" 2>/dev/null || echo 0)
          _erc=0
          : > "$_ccv_dir/calls"
          PATH="$_ccv_dir:$PATH" FORCE="$_ccv_force" XLANG_FORCE_LINK_BACKEND=asm XLANG="$_ccv_x" \
            bash scripts/xlang_compile_std_module.sh ensure "$_leaf" >"$_ccv_dir/log" 2>&1 || _erc=$?
          sed -e 's/^/  /' "$_ccv_dir/log" | cut -c1-240
          sed -e 's/^/  g05_relink_xlang: /' "$_ccv_dir/calls" | cut -c1-240
          echo "g05_relink_xlang: cc-vehicle $_leaf cc-calls=$(wc -l < "$_ccv_dir/calls" | tr -d ' ') rc=$_erc"
          if [ "$_erc" = 0 ] && [ -s "$_leaf" ]; then
            _after=$(stat -c %Y "$_leaf" 2>/dev/null || stat -f %m "$_leaf" 2>/dev/null || echo 0)
            if [ "$_after" != "$_before" ] || ! cmp -s "$_leaf" "$_leaf.w2055bak"; then
              rm -f "$_leaf.w2055bak"
              mkdir -p build_asm/g05_leaf_stamp && echo "$_ccv_id" > "$_ccv_stamp"
              echo "g05_relink_xlang: refreshed stale $_leaf (cc-vehicle, $_ccv_from)"
              continue
            fi
            if [ "$_ccv_force" != 1 ]; then
              rm -f "$_leaf.w2055bak"
              continue
            fi
            # FORCE=1 must rebuild; an untouched leaf is a skipped rebuild.
            _erc=nochange
          fi
          mv -f "$_leaf.w2055bak" "$_leaf" 2>/dev/null || rm -f "$_leaf.w2055bak"
          echo "g05_relink_xlang: FAIL cc-vehicle rebuild of $_leaf rc=$_erc (old leaf restored)" >&2
          # FixC12k8e: Cap tip Prefer DIG — under ALLOW_STALE keep LEGACY leaf and
          # continue (same as STALE LEAF KEPT). Product pure-ld already OK.
          if [ "${XLANG_G05_ALLOW_STALE_LEAF:-0}" = "1" ]; then
            _kept_stale="$_kept_stale $_leaf"
            echo "g05_relink_xlang: !!!!! STALE LEAF KEPT: $_leaf (cc-vehicle fail; ALLOW_STALE) !!!!!" >&2
            continue
          fi
          rm -rf "$_ccv_dir" "$_nocc_dir"
          if [ -n "$_G05_STAGE_DIR" ]; then rm -rf "$_G05_STAGE_DIR"; fi
          exit 1
          ;;
      esac
      _before=$(stat -c %Y "$_leaf" 2>/dev/null || stat -f %m "$_leaf" 2>/dev/null || echo 0)
      cp -fp "$_leaf" "$_leaf.w2055bak"
      _erc=0
      PATH="$_nocc_dir:$PATH" XLANG_FORCE_LINK_BACKEND=asm XLANG="$_refresh_x" bash scripts/xlang_compile_std_module.sh ensure "$_leaf" >/dev/null 2>&1 || _erc=$?
      if [ "$_erc" = 3 ]; then
        # 10.90: not formal_mod — try std_x ensure, then try-heat; else drop
        # the orphan so relink does not keep a silent stale leaf the product
        # never catalogs (终局: 进目录或删掉). PLATFORM: SHARED.
        _erc_sx=0
        PATH="$_nocc_dir:$PATH" XLANG_FORCE_LINK_BACKEND=asm XLANG="$_refresh_x"           bash scripts/xlang_compile_std_x.sh ensure "$_leaf" >/dev/null 2>&1 || _erc_sx=$?
        if [ "$_erc_sx" = 0 ] && [ -s "$_leaf" ]; then
          rm -f "$_leaf.w2055bak"
          _after=$(stat -c %Y "$_leaf" 2>/dev/null || stat -f %m "$_leaf" 2>/dev/null || echo 0)
          if [ "$_after" != "$_before" ]; then
            echo "g05_relink_xlang: refreshed stale $_leaf (std_x)"
          fi
          continue
        fi
        _erc_ht=0
        PATH="$_nocc_dir:$PATH" XLANG="$_refresh_x"           bash scripts/ensure_host_cc_seed_o.sh try-heat "$_leaf" >/dev/null 2>&1 || _erc_ht=$?
        if [ "$_erc_ht" = 0 ] && [ -s "$_leaf" ]; then
          rm -f "$_leaf.w2055bak"
          echo "g05_relink_xlang: refreshed stale $_leaf (try-heat)"
          continue
        fi
        rm -f "$_leaf" "$_leaf.w2055bak"
        echo "g05_relink_xlang: dropped unowned leaf $_leaf (not formal_mod/std_x/heat)" >&2
        continue
      fi
      if [ "$_erc" = 0 ] && [ -s "$_leaf" ]; then
        rm -f "$_leaf.w2055bak"
        _after=$(stat -c %Y "$_leaf" 2>/dev/null || stat -f %m "$_leaf" 2>/dev/null || echo 0)
        if [ "$_after" != "$_before" ]; then
          echo "g05_relink_xlang: refreshed stale $_leaf"
        fi
      else
        mv -f "$_leaf.w2055bak" "$_leaf" 2>/dev/null || rm -f "$_leaf.w2055bak"
        _kept_stale="$_kept_stale $_leaf"
        echo "g05_relink_xlang: !!!!! STALE LEAF KEPT: $_leaf (asm rebuild failed; programs linking it get the OLD object) !!!!!" >&2
      fi
    done
    rm -rf "$_nocc_dir" "$_ccv_dir"
    if [ -n "$_kept_stale" ]; then
      echo "g05_relink_xlang: !!!!! STALE LEAVES KEPT ($(echo $_kept_stale | wc -w)):$_kept_stale !!!!!" >&2
      # w2060: formal gate — any STALE LEAF KEPT is a hard fail (old leaf must not ship).
      # Escape only with XLANG_G05_ALLOW_STALE_LEAF=1 for local diagnosis.
      if [ "${XLANG_G05_ALLOW_STALE_LEAF:-0}" != "1" ]; then
        echo "g05_relink_xlang: FAIL on STALE LEAF KEPT (set XLANG_G05_ALLOW_STALE_LEAF=1 to warn-only)" >&2
        exit 1
      fi
    fi
    ;;
esac
if [ -n "$_G05_STAGE_DIR" ]; then rm -rf "$_G05_STAGE_DIR"; fi
exit 0
