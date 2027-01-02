#!/usr/bin/env bash
# migrate_x_objs.sh — body of make migrate-x-objs + parser/typeck/codegen _x.o (11.1.6 · wave735)
#
# Authority (G.7):
#   Single implementation of the migrate companion compile path:
#     parser_gen.c  → parser_x.o
#     typeck_gen.c  → typeck_x.o
#     codegen_gen.c → codegen_x.o
#   Makefile thin leaves call this script; refresh-gate and xbuild call it
#   directly (no `make migrate-x-objs` recipe body).
#
#   *_gen.c production: G.7 body = scripts/ensure_migrate_gen.sh (wave736).
#   This script calls ensure_migrate_gen for missing/stale gen (0× make).
#   Residual make only if ensure_migrate_gen needs a missing xlang-c binary.
#
# Usage (cwd = compiler/):
#   sh scripts/migrate_x_objs.sh              # all three (default)
#   sh scripts/migrate_x_objs.sh all
#   sh scripts/migrate_x_objs.sh parser|typeck|codegen
#   ./xbuild migrate                          # repo root
#   make migrate-x-objs | make parser_x.o …   # thin Makefile leaves
#
# Env:
#   CC / CFLAGS / PIPELINE_GEN_CFLAGS / PYTHON / MAKE — host compile
#   CFLAGS / PIPELINE_GEN_CFLAGS default: load via driver_seed_obj_catalog.sh
#     when unset (wave943; G.7 catalog single authority — was make export leaf)
#   XLANG_MIGRATE_FORCE=1 — always recompile even if .o is newer than gen
#   XLANG_FORCE_REGEN_GEN=1 — force ensure_migrate_gen -E path
#
# Env:
#   XLANG_MIGRATE_TRACK_L_COLD_SEED=1 — opt-in archaeology Track L pin snapshot
#     (default 0 / knife 254 9.2: tip assemble + host-cc local gen, not pin-first)
# PLATFORM: SHARED shell orchestration; seed pins are host-portable C.
# Wave: 735/736 Track MG · pairs with ensure_migrate_gen.sh + Makefile thin leaves.
# wave832: Makefile *_x.o leaves are FORCE dep-thin; this script owns gen.c mtime
#   (need_rebuild + XLANG_MIGRATE_FORCE). NOT physical delete.
# wave865: Makefile drops multi-token CFLAGS="$(CFLAGS)" inject; shell loads
#   catalog when unset (wave943; was export-try-heat-cflags / wave862).
# wave878: Makefile drops multi-token CC/PYTHON/MAKE inject; shell defaults own
#   CC="${CC:-cc}" / PYTHON auto / MAKE="${MAKE:-make}" (G.7 有则补全 wave877-style).

# Makefile thin leaves invoke this script with `sh` (Ubuntu dash; macOS often bash).
# Avoid bash-only set options so both hosts parse (G.8 PLATFORM: SHARED).
# dash: `set -o pipefail` is illegal — use a subshell guard (special-builtin + set -e
# does not honor `cmd || true` for failed `set` on some dash builds).
set -eu
(set -o pipefail) 2>/dev/null || true
cd "$(dirname "$0")/.."

CC="${CC:-cc}"
MAKE="${MAKE:-make}"
PYTHON="${PYTHON:-}"
if [ -z "$PYTHON" ]; then
  if command -v python3 >/dev/null 2>&1; then
    PYTHON=python3
  else
    PYTHON=python
  fi
fi
XLANG_MIGRATE_FORCE="${XLANG_MIGRATE_FORCE:-0}"
MODE="${1:-all}"

# wave943 · catalog-primary CFLAGS/PIPELINE_GEN_CFLAGS load (was make
# export-try-heat-cflags). Makefile physically deleted in wave941; catalog is
# the single authority for mk-derived KEY=VALUE (CC, CFLAGS, PIPELINE_GEN_CFLAGS
# all sourced from mk/*.mk via driver_seed_obj_catalog.sh --shell).
# XLANG_CATALOG_CACHE_FILE lets the parent bootstrap pass a pre-warmed cache
# so this script does not re-parse all mk files (Windows MinGW: ~3min/call).
# PLATFORM: SHARED — same KEY=VALUE semantics on Darwin/Linux/Windows MSYS2.
_load_try_heat_cflags_via_catalog() {
  # PLATFORM: SHARED — invoked via `sh` on thin leaves (dash on Ubuntu);
  # use portable sed not bash <<< so macOS bash + Ubuntu dash both parse.
  local _val
  if [ -z "${CFLAGS+x}" ]; then
    if [ -n "${XLANG_CATALOG_CACHE_FILE:-}" ] && [ -s "${XLANG_CATALOG_CACHE_FILE:-}" ]; then
      _val=$(sed -n "s|^CFLAGS=||p" "${XLANG_CATALOG_CACHE_FILE}" | tail -n 1)
    else
      _val=$(bash scripts/driver_seed_obj_catalog.sh --shell 2>/dev/null \
        | sed -n "s|^CFLAGS=||p" | tail -n 1)
    fi
    [ -n "$_val" ] && CFLAGS="$_val"
  fi
  if [ -z "${PIPELINE_GEN_CFLAGS+x}" ]; then
    if [ -n "${XLANG_CATALOG_CACHE_FILE:-}" ] && [ -s "${XLANG_CATALOG_CACHE_FILE:-}" ]; then
      _val=$(sed -n "s|^PIPELINE_GEN_CFLAGS=||p" "${XLANG_CATALOG_CACHE_FILE}" | tail -n 1)
    else
      _val=$(bash scripts/driver_seed_obj_catalog.sh --shell 2>/dev/null \
        | sed -n "s|^PIPELINE_GEN_CFLAGS=||p" | tail -n 1)
    fi
    [ -n "$_val" ] && PIPELINE_GEN_CFLAGS="$_val"
  fi
  return 0
}

if [ -z "${CFLAGS+x}" ] || [ -z "${PIPELINE_GEN_CFLAGS+x}" ]; then
  _load_try_heat_cflags_via_catalog || true
fi
# Fallback when make export unavailable (direct shell invoke without Makefile).
CFLAGS="${CFLAGS:--Wall -Wextra -I. -Iinclude -Isrc}"
if [ -z "${PIPELINE_GEN_CFLAGS+x}" ] || [ -z "${PIPELINE_GEN_CFLAGS:-}" ]; then
  # Match Makefile PIPELINE_GEN_CFLAGS (Clang extras only when CC is clang).
  PIPELINE_GEN_CFLAGS_BASE="-Wno-unused-variable -Wno-unused-parameter -Wno-unused-function -Wno-parentheses -Wno-sign-compare -Wno-ignored-qualifiers -Wno-unused-but-set-variable -Wno-type-limits"
  PIPELINE_GEN_CFLAGS_CLANG="-Wno-logical-op-parentheses -Wno-bitwise-op-parentheses -Wno-incompatible-pointer-types-discards-qualifiers -Wno-parentheses-equality"
  PIPELINE_GEN_CFLAGS="$PIPELINE_GEN_CFLAGS_BASE"
  # Same clang fact as the seed catalog. Do not execute cc to learn it.
  # PLATFORM: SHARED.
  # shellcheck disable=SC1091
  . "$(CDPATH= cd -- "$(dirname "$0")" && pwd)/xlang_host_cc_is_clang.sh"
  if xlang_host_cc_is_clang "$CC"; then
    PIPELINE_GEN_CFLAGS="$PIPELINE_GEN_CFLAGS_BASE $PIPELINE_GEN_CFLAGS_CLANG"
  fi
fi

log() { echo "migrate-x-objs: $*" >&2; }

obj_size() {
  # PLATFORM: SHARED — Darwin stat -f%z; Linux stat -c%s
  stat -f%z "$1" 2>/dev/null || stat -c%s "$1"
}

need_rebuild() {
  # $1=out.o $2=gen.c — rebuild if force, missing o, or gen newer than o
  local o="$1" g="$2"
  if [ "$XLANG_MIGRATE_FORCE" = "1" ]; then
    return 0
  fi
  if [ ! -f "$o" ]; then
    return 0
  fi
  if [ -n "$g" ] && [ -f "$g" ] && [ "$g" -nt "$o" ]; then
    return 0
  fi
  return 1
}

ensure_gen_via_shell() {
  # $1 = all|parser|typeck|codegen — G.7: ensure_migrate_gen.sh (wave736)
  local mode="$1"
  if [ ! -f scripts/ensure_migrate_gen.sh ]; then
    log "missing scripts/ensure_migrate_gen.sh (wave736)"
    exit 1
  fi
  MAKE="$MAKE" XLANG_FORCE_REGEN_GEN="${XLANG_FORCE_REGEN_GEN:-0}" \
    bash scripts/ensure_migrate_gen.sh "$mode"
}

# Skip ensure when gen already present (make only re-runs recipe when .x is newer).
# FORCE always re-ensures. codegen tip seed: re-sync only when local pin is missing
# or still byte-identical to seed (post fix_slim diverges — do not thrash rebuild).
# typeck: re-enter ensure when pin fails product symbol contract (Windows dual-boot
# gitignored pin drift → phase1 UNDEF). ensure_migrate_gen owns refresh body.
want_ensure_gen() {
  # $1=mode $2=gen.c $3=optional seed
  local mode="$1" gen="$2" seed="${3:-}"
  if [ "${XLANG_FORCE_REGEN_GEN:-0}" = "1" ]; then
    return 0
  fi
  if [ ! -s "$gen" ]; then
    return 0
  fi
  if [ "$mode" = "codegen" ] && [ -n "$seed" ] && [ -f "$seed" ]; then
    # Tip pin guard: only when local file still equals raw seed (pre-fix_slim pin).
    # After ensure_migrate_gen, fix_slim rewrites gen → differs from seed; skip re-copy
    # so we do not force rebuild every migrate (G.7 single path, no thrash).
    if cmp -s "$seed" "$gen" 2>/dev/null; then
      return 0
    fi
    # Post-pull: tip seed newer than gitignored pin → re-enter ensure (8.3.3).
    # Without this, leftover PE keeps 7/31 codegen_gen.c (differs from seed)
    # and never host-cc codegen_builtin_type_name_into.
    if [ "$seed" -nt "$gen" ]; then
      return 0
    fi
    if ! grep -Eq '^int32_t codegen_builtin_type_name_into\(' "$gen"; then
      return 0
    fi
  fi
  # PLATFORM: SHARED — typeck pin contract (phase1 link surface).
  if [ "$mode" = "typeck" ]; then
    if ! grep -Fq 'typeck_check_call_arity' "$gen" \
      || ! grep -Fq 'typeck_expr_is_null_keyword' "$gen" \
      || ! grep -Fq 'typeck_type_is_valid_subscript_index' "$gen" \
      || ! grep -Eq '^int32_t typeck_call_arg_repr_compatible_ok\(' "$gen"; then
      return 0
    fi
    # Post-pull: tip seed newer than gitignored pin → re-enter ensure (8.3.3).
    if [ -n "$seed" ] && [ -f "$seed" ] && [ "$seed" -nt "$gen" ] \
      && ! cmp -s "$seed" "$gen" 2>/dev/null; then
      return 0
    fi
  fi
  return 1
}

# Twin of migrate_gen_windows_leftover_pe_cannot_e (ensure_migrate_gen.sh).
# PLATFORM: WINDOWS — leftover 2026-07-31 PE cannot -E tip typeck.x/codegen.x.
migrate_windows_leftover_pe_cannot_e() {
  case "$(uname -s 2>/dev/null)" in
    Windows_NT*|MINGW*|MSYS*|CYGWIN*) return 0 ;;
  esac
  return 1
}

# True when $1 .o exports $2 as T. Darwin nm prefixes `_`; MinGW/ELF do not.
# PLATFORM: SHARED — leftover-PE unique harvest + POSIX pin rebuild.
obj_has_t_sym() {
  local o="$1" s="$2"
  [ -f "$o" ] || return 1
  nm -g "$o" 2>/dev/null | grep -E " T (_?${s})$" >/dev/null
}

# wave329: Track L retirement — bespoke cold-seed rung for front-end M4 leaves
# (parser/typeck/codegen). Archaeology pin snapshot instead of
# .x → -E → assemble → host-cc.
# knife 254 / 9.2: DEFAULT OFF. Opt-in only via XLANG_MIGRATE_TRACK_L_COLD_SEED=1.
# Product cold path uses tip assemble (ensure_migrate_gen) + host-cc of local gen,
# not seed pin-first. Args: $1=OUT_O  $2=COLD_SEED  $3=extra_cflags (optional).
# PLATFORM: SHARED — archaeology switch only; tip cold must not pin-first.
_try_frontend_track_l_cold_seed() {
  local out="$1" seed="$2" extra_cflags="${3:-}"
  if [ "${XLANG_MIGRATE_TRACK_L_COLD_SEED:-0}" != "1" ]; then
    return 1
  fi
  if [ -z "$seed" ] || [ ! -f "$seed" ]; then
    return 1
  fi
  local base_cflags="${CFLAGS:-} ${PIPELINE_GEN_CFLAGS:-} -I. -Iinclude -Isrc -Wno-implicit-function-declaration"
  local tmp
  # BusyBox/w64devkit: XXXXXX must be template suffix (no .c).
  _t=$(mktemp "${TMPDIR:-/tmp}/fe_cold_seed.XXXXXX") || return 1
  tmp="${_t}.c"
  mv "$_t" "$tmp"
  {
    echo '#include <stddef.h>'
    echo '#include <stdint.h>'
    echo '#include <sys/types.h>'
    echo '#include <stdlib.h>'
    echo '#include <string.h>'
    echo '#include <stdio.h>'
    echo '#ifndef _WIN32'
    echo '#include <unistd.h>'
    echo '#include <fcntl.h>'
    echo '#include <errno.h>'
    echo '#include <sys/uio.h>'
    echo '#include <poll.h>'
    echo '#endif'
    sed -e '\|^extern uint8_t \* malloc(|d' \
        -e '\|^extern void free(|d' \
        -e '\|^extern uint8_t \* calloc(|d' \
        -e '\|^#include |d' \
        "$seed"
  } > "$tmp"
  # shellcheck disable=SC2086
  if $CC $base_cflags $extra_cflags -Wno-error -c -o "$out" "$tmp" 2>/dev/null; then
    rm -f "$tmp"
    log "${out} ← Track L cold seed (${seed}; wave329; archaeology pin snapshot; bypass assemble/E)"
    return 0
  fi
  # Fallback: unstripped direct seed copy
  cp -f "$seed" "$tmp"
  # shellcheck disable=SC2086
  if $CC $base_cflags $extra_cflags -Wno-error -c -o "$out" "$tmp" 2>/dev/null; then
    rm -f "$tmp"
    log "${out} ← Track L cold seed (unstripped direct copy; wave329)"
    return 0
  fi
  rm -f "$tmp"
  return 1
}

build_parser() {
  # w1633 Cap tip L4: pure-asm via ensure_gen_x_o (LEGACY heat tip can emit;
  # Cap tip tip SEGV on parser.x). Prefer before archaeology host-cc of parser_gen.c.
  # knife256/10.2 note741: Ubuntu tip-cold egg pure-asm parser can be hollow
  # (~134KB, no T parser_parse_into_buf) → phase1 pure-ld UNDEF. Require key T
  # or fall through to Track L cold seed / parser_gen.cc (ban soft SKIP).
  # g05 already ran this pure-asm emit and set TRACK_L after it failed.
  # Retrying the same parser.x compile here doubled a Windows wall that
  # measured 1686s when the emit was allowed to finish. PLATFORM: SHARED.
  if [ "${XLANG_MIGRATE_TRACK_L_COLD_SEED:-0}" = "1" ]; then
    log "parser_x.o: skip pure-asm retry; caller already requested Track L"
  elif [ -f scripts/ensure_gen_x_o.sh ]; then
    if bash scripts/ensure_gen_x_o.sh parser_x.o; then
      if obj_has_t_sym parser_x.o parser_parse_into_buf \
        && obj_has_t_sym parser_x.o parser_parse_expr_into \
        && obj_has_t_sym parser_x.o parser_parse_one_function_impl; then
        log "parser_x.o <- ensure_gen_x_o pure-asm (w1633)"
        return 0
      fi
      log "parser_x.o: pure-asm hollow (missing parser_parse_* T); try Track L cold seed (note741)"
      rm -f parser_x.o
    else
      log "parser_x.o: ensure_gen pure-asm failed; try migrate gen/cc archaeology"
    fi
  fi
  if want_ensure_gen parser parser_gen.c seeds/parser_gen.linux.x86_64.c; then
    ensure_gen_via_shell parser
  fi
  if ! need_rebuild parser_x.o parser_gen.c; then
    log "parser_x.o up-to-date"
    return 0
  fi
  # knife 254 / 9.2: Track L cold seed opt-in only (default off; not pin-first)
  if _try_frontend_track_l_cold_seed parser_x.o "seeds/parser_gen.linux.x86_64.c"; then
    return 0
  fi
  log "parser_x.o: Track L cold seed failed; falling back to parser_gen.c (archaeology)"
  # Makefile parity: token enum sync before cc (no-op-ish if already aligned).
  # wave324: tip -E assemble already matches live freestanding TokenKind ordinals;
  # sync_lexer_gen_token_enum rewrites enum bodies and breaks comment/lex (L003).
  # PLATFORM: SHARED — only skip for wave324 assemble banner; pin still syncs.
  if [ -f scripts/sync_lexer_gen_token_enum.pl ] \
    && ! grep -q 'wave324 parser M4 cold assemble' parser_gen.c 2>/dev/null; then
    perl scripts/sync_lexer_gen_token_enum.pl parser_gen.c
  elif grep -q 'wave324 parser M4 cold assemble' parser_gen.c 2>/dev/null; then
    log "parser_gen.c: skip token enum sync (wave324 .x assemble)"
  fi
  # DIG s220: refuse to claim OK when host-cc fails (broken tip -E assemble).
  # On fail, restore archaeology seed once and retry.
  # shellcheck disable=SC2086
  if ! $CC $CFLAGS $PIPELINE_GEN_CFLAGS -I. -Iinclude -Isrc \
    -Dstd_io_driver_driver_read_ptr_len=xlang_io_read_ptr_len \
    -Dstd_io_driver_driver_read_ptr=xlang_io_read_ptr \
    -c parser_gen.c -o parser_x.o; then
    log "parser_gen.c host-cc failed; restore archaeology seed and retry"
    if [ -f seeds/parser_gen.linux.x86_64.c ]; then
      cp -f seeds/parser_gen.linux.x86_64.c parser_gen.c
      # shellcheck disable=SC2086
      $CC $CFLAGS $PIPELINE_GEN_CFLAGS -I. -Iinclude -Isrc \
        -Dstd_io_driver_driver_read_ptr_len=xlang_io_read_ptr_len \
        -Dstd_io_driver_driver_read_ptr=xlang_io_read_ptr \
        -c parser_gen.c -o parser_x.o
    else
      return 1
    fi
  fi
  log "parser_x.o OK"
}

build_typeck() {
  if want_ensure_gen typeck typeck_gen.c seeds/typeck_gen.linux.x86_64.c; then
    ensure_gen_via_shell typeck
  fi
  # Skip patch+cc when .o is current (patch may rewrite gen even when no-op-ish).
  # PLATFORM: WINDOWS leftover PE — 7/31 typeck_x.o can be newer than a stale
  # gitignored gen and still lack unique T. Force pin rebuild in that case.
  if ! need_rebuild typeck_x.o typeck_gen.c; then
    if migrate_windows_leftover_pe_cannot_e \
      && ! obj_has_t_sym typeck_x.o typeck_call_arg_repr_compatible_ok; then
      log "typeck_x.o leftover PE missing unique T; force pin rebuild"
    else
      log "typeck_x.o up-to-date"
      return 0
    fi
  fi
  _typeck_bak=""
  if migrate_windows_leftover_pe_cannot_e && [ -f typeck_x.o ]; then
    _typeck_bak="typeck_x.o.bak_leftover_pe"
    cp -f typeck_x.o "$_typeck_bak"
  fi
  # knife 254 / 9.2: Track L cold seed opt-in only (default off; not pin-first)
  # knife256/10.2 note738: refuse archaeology typeck seed without copy+name_equal peel
  # (Oct-12 pin still byte_at vs type_name[i] → Linux tip-cold type_alias XT001).
  if [ -f seeds/typeck_gen.linux.x86_64.c ] \
    && ! grep -q "knife256/10.2 note738: copy then typeck_name_equal" seeds/typeck_gen.linux.x86_64.c 2>/dev/null; then
    log "typeck_x.o: skip Track L cold seed (seed peel missing note738 name_equal)"
  elif _try_frontend_track_l_cold_seed typeck_x.o "seeds/typeck_gen.linux.x86_64.c"; then
    # PLATFORM: WINDOWS leftover PE — Track L cc of CURRENT typeck pin
    # succeeds, then bootstrap-driver-seed UNDEFs glue leftover pabi hybrid
    # does not define (harvest unique 58 @ e7d52c04f). Keep bak so a later
    # restore is possible; do not rm on cc success.
    if migrate_windows_leftover_pe_cannot_e && [ -n "$_typeck_bak" ] && [ -f "$_typeck_bak" ]; then
      log "typeck_x.o leftover PE Track L OK; kept $_typeck_bak (seed link may UNDEF leftover-pabi glue)"
    else
      rm -f "$_typeck_bak"
    fi
    return 0
  fi
  log "typeck_x.o: Track L cold seed failed; falling back to typeck_gen.c (archaeology)"
  # LANG-007: patch before compile (Makefile parity)
  if [ -f scripts/patch_typeck_gen_lang007.py ]; then
    "$PYTHON" scripts/patch_typeck_gen_lang007.py || true
  fi
  # shellcheck disable=SC2086
  set +e
  $CC $CFLAGS $PIPELINE_GEN_CFLAGS -I. -Iinclude -Isrc -c typeck_gen.c -o typeck_x.o
  _typeck_cc=$?
  set -e
  if [ "$_typeck_cc" -eq 0 ]; then
    sz=$(obj_size typeck_x.o)
    # knife256: Track L healthy ~365KB; tip hollow ~135KB must not pass.
    if [ "$sz" -ge 300000 ]; then
      if migrate_windows_leftover_pe_cannot_e && [ -n "$_typeck_bak" ] && [ -f "$_typeck_bak" ]; then
        log "typeck_x.o leftover PE pin cc OK ($sz bytes); kept $_typeck_bak"
      else
        rm -f "$_typeck_bak"
      fi
      log "typeck_x.o OK ($sz bytes)"
      return 0
    fi
    log "typeck_x.o too small ($sz; corrupt gen? rm typeck_gen.c && bash scripts/ensure_migrate_gen.sh typeck)"
  else
    log "typeck_x.o: host-cc typeck_gen.c rc=$_typeck_cc"
  fi
  # PLATFORM: WINDOWS leftover PE — pin cc may fail on MinGW; keep prior .o
  # so pabi leftover unique harvest is not blocked by typeck pin SAT.
  if [ -n "$_typeck_bak" ] && [ -f "$_typeck_bak" ]; then
    mv -f "$_typeck_bak" typeck_x.o
    log "typeck_x.o leftover PE pin cc failed; restored prior .o (unique may stay)"
    return 0
  fi
  exit 1
}

build_codegen() {
  if want_ensure_gen codegen codegen_gen.c seeds/codegen_gen.linux.x86_64.c; then
    ensure_gen_via_shell codegen
  fi
  if ! need_rebuild codegen_x.o codegen_gen.c; then
    if migrate_windows_leftover_pe_cannot_e \
      && ! obj_has_t_sym codegen_x.o codegen_builtin_type_name_into; then
      log "codegen_x.o leftover PE missing unique T; force pin rebuild"
    else
      log "codegen_x.o up-to-date"
      return 0
    fi
  fi
  _codegen_bak=""
  if migrate_windows_leftover_pe_cannot_e && [ -f codegen_x.o ]; then
    _codegen_bak="codegen_x.o.bak_leftover_pe"
    cp -f codegen_x.o "$_codegen_bak"
  fi
  # knife 254 / 9.2: Track L cold seed opt-in only (default off; not pin-first)
  if _try_frontend_track_l_cold_seed codegen_x.o "seeds/codegen_gen.linux.x86_64.c"; then
    # PLATFORM: WINDOWS leftover PE — keep bak on Track L cc success
    # (same seed-link UNDEF class as typeck pin; see typeck bak note).
    if migrate_windows_leftover_pe_cannot_e && [ -n "$_codegen_bak" ] && [ -f "$_codegen_bak" ]; then
      log "codegen_x.o leftover PE Track L OK; kept $_codegen_bak (seed link may UNDEF leftover-pabi glue)"
    else
      rm -f "$_codegen_bak"
    fi
    return 0
  fi
  log "codegen_x.o: Track L cold seed failed; falling back to codegen_gen.c (archaeology)"
  # shellcheck disable=SC2086
  set +e
  $CC $CFLAGS $PIPELINE_GEN_CFLAGS -I. -Iinclude -Isrc -c codegen_gen.c -o codegen_x.o
  _codegen_cc=$?
  set -e
  if [ "$_codegen_cc" -eq 0 ]; then
    sz=$(obj_size codegen_x.o)
    if [ "$sz" -gt 50000 ]; then
      if migrate_windows_leftover_pe_cannot_e && [ -n "$_codegen_bak" ] && [ -f "$_codegen_bak" ]; then
        log "codegen_x.o leftover PE pin cc OK ($sz bytes); kept $_codegen_bak"
      else
        rm -f "$_codegen_bak"
      fi
      log "codegen_x.o OK ($sz bytes)"
      return 0
    fi
    log "codegen_x.o too small ($sz; corrupt gen? rm codegen_gen.c && bash scripts/ensure_migrate_gen.sh codegen)"
  else
    log "codegen_x.o: host-cc codegen_gen.c rc=$_codegen_cc"
  fi
  if [ -n "$_codegen_bak" ] && [ -f "$_codegen_bak" ]; then
    mv -f "$_codegen_bak" codegen_x.o
    log "codegen_x.o leftover PE pin cc failed; restored prior .o (unique may stay)"
    return 0
  fi
  exit 1
}

case "$MODE" in
  all|"")
    build_parser
    build_typeck
    build_codegen
    echo "migrate-x-objs OK (parser_x.o typeck_x.o codegen_x.o ready)"
    ;;
  parser|parser_x.o)
    build_parser
    ;;
  typeck|typeck_x.o)
    build_typeck
    ;;
  codegen|codegen_x.o)
    build_codegen
    ;;
  -h|--help|help)
    cat <<'EOF'
Usage: migrate_x_objs.sh [all|parser|typeck|codegen]
  all (default)  — build parser_x.o typeck_x.o codegen_x.o
  parser|typeck|codegen — single leaf
Env: CC CFLAGS PYTHON MAKE XLANG_MIGRATE_FORCE=1
EOF
    ;;
  *)
    log "unknown mode: $MODE (use all|parser|typeck|codegen)"
    exit 2
    ;;
esac
