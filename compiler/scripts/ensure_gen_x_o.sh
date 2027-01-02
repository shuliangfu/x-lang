#!/usr/bin/env bash
# ensure_gen_x_o.sh — body of residual gen *.c → .o compile (11.3.1 · wave761 + wave782)
#
# Authority (G.7 有则补全):
#   Single host-cc body for product leaves that compile pinned/generated C:
#     wave761 (try-gen-x catalog):
#       lsp_io_x.o   ← lsp_io_gen.c   (+ lsp_io -D renames)
#       lsp_x.o      ← lsp_gen.c
#       lsp_diag_x.o ← lsp_diag_gen.c
#       pipeline_x.o ← pipeline_gen.c (+ gen_driver cache / FORCE / PIPELINE_X_DEPS)
#     wave782 (try-gen-c-to-o B4 bootstrap; NOT try-gen-x catalog):
#       lexer_x.o      ← src/lexer/lexer.x pure-asm (w1546; no host cc)
#       parser_x.o     ← src/parser/parser.x pure-asm (w1633; no host cc).
#                        Not the migrate_x_objs.sh host-cc leaf. That script
#                        still compiles parser_gen.c. g05 calls this on every
#                        host when parser_x.o is missing (w1812).
#       codegen_x.o    ← src/codegen/codegen.x + codegen_late.x pure-asm,
#                        then ld -r (w1830; no host cc). The pin egg's
#                        patch table fills up before codegen_c_ident_is_keyword,
#                        so the rest of the bodies live in codegen_late.x.
#                        One object keeps every existing link list.
#                        migrate_x_objs.sh still compiles codegen_gen.c.
#                        g05 calls this on every host when codegen_x.o is
#                        missing (w1812).
#       typeck_x.o     ← src/typeck/typeck.x pure-asm (w1635; no host cc).
#                        migrate_x_objs.sh still compiles typeck_gen.c.
#                        g05 calls this on every host when typeck_x.o is
#                        missing (w1812).
#                        Seven CTFE names stay undefined; typeck_ctfe.o
#                        owns those bodies. Cap-residual slot names stay
#                        undefined in the companion already on the link list.
#       ast_gen2.o     ← ast_gen2.c
#       driver_x.o     ← driver_gen.c (+ x_stubs + fs -D renames)
#       preprocess_x.o ← src/preprocess/preprocess.x on Windows (no cold
#                        seed). Darwin and Linux keep the gen.c fallback.
#     wave295 B′: _x_stubs2.o host left (dead dual; not product g05 / stage2 link)
#   Membership for rebuild_leaves try-gen-x is catalog-owned:
#     DRIVER_SEED_LSP_X_OBJS · DRIVER_SEED_PIPELINE_X_OBJS
#   B4 membership = try-gen-c-to-o table (ensure_host_cc_seed_o.sh); body here.
#
#   *_gen.c production remains ensure_lsp_pipeline_gen / ensure_driver_gen /
#   ensure_migrate_gen — this script may call lsp/pipeline gen when missing;
#   it does not own -E regen policy for B4 (Makefile keeps gen.c prereqs).
#
#   migrate_x_objs.sh stays the host-cc archaeology for parser/typeck/codegen
#   migrate leaves (wave735). w1633 / w1634 / w1635 do not fork that -E path:
#   parser_x.o, codegen_x.o, and typeck_x.o cold rebuilds are pure-asm
#   below, same authority as lexer (pure_asm_x_to_o).
#
# Usage (cwd = compiler/):
#   bash scripts/ensure_gen_x_o.sh one <out.o>
#   bash scripts/ensure_gen_x_o.sh lsp-io|lsp|lsp-diag|pipeline
#   bash scripts/ensure_gen_x_o.sh lexer-x|ast-gen2|driver-x|preprocess-x
#   bash scripts/ensure_gen_x_o.sh parser_x [out.o]
#   bash scripts/ensure_gen_x_o.sh codegen_x [out.o]
#   bash scripts/ensure_gen_x_o.sh lsp-all     # three LSP gen objs
#   bash scripts/ensure_gen_x_o.sh residual-all  # lsp trio + pipeline_x (not B4)
#
# Env:
#   CC / CFLAGS / PIPELINE_GEN_CFLAGS — host compile (match Makefile)
#   XLANG_GEN_X_FORCE=1 | XLANG_HOST_CC_SEED_FORCE=1 — always recompile
#   PIPELINE_X_FORCE_COMPILE=1 | XLANG_FORCE_REGEN_GEN=1 — force pipeline STALE
#     (CLI/env / rebuild_leaves export; wave886: no Makefile recipe inject)
#   PIPELINE_X_DEPS — space-separated dep paths for pipeline STALE. When unset,
#     wave886 loads from mk/x_source_deps.mk (G.7; expands PIPELINE_ASM globs).
#     Explicit empty env still means "gen-only STALE" for rebuild_leaves escape.
#   MAKE — for ensure_lsp_pipeline_gen when gen missing
#
# PLATFORM: SHARED shell body; pipeline gen_driver cache is host-portable.
# Wave: 761 + 782 + 796 + 886 Track MG · 11.3.1 path (not physical delete · not pure-ld).
# wave796: Makefile gen leaves FORCE-thin; this script owns gen.c / DEPS / .x
# mtime skip (lsp_io.x included).
# wave886: drop multi-token PIPELINE bag recipe inject; shell mk-load + env defaults.

set -euo pipefail
cd "$(dirname "$0")/.."

CC="${CC:-cc}"
CFLAGS="${CFLAGS:--Wall -Wextra -I. -Iinclude -Isrc}"
MAKE="${MAKE:-make}"
FORCE="${XLANG_GEN_X_FORCE:-${XLANG_HOST_CC_SEED_FORCE:-0}}"
PIPELINE_X_FORCE_COMPILE="${PIPELINE_X_FORCE_COMPILE:-0}"
XLANG_FORCE_REGEN_GEN="${XLANG_FORCE_REGEN_GEN:-0}"

# Match Makefile PIPELINE_GEN_CFLAGS when caller did not export it.
if [ -z "${PIPELINE_GEN_CFLAGS:-}" ]; then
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

# wave886: PIPELINE_X_DEPS authority = mk/x_source_deps.mk (G.7; not dual list).
# When env unset, load fixed paths from mk + expand asm wildcards in shell
# (mirror $(wildcard src/asm/*.x src/asm/platform/*.x src/asm/arch/*.x)).
# PLATFORM: SHARED — source basenames portable; globs host-local.
_X_SOURCE_DEPS_MK="mk/x_source_deps.mk"
_mk_x_source_assign_val() {
  local key="$1"
  local line
  line=$(grep -E "^${key}[[:space:]]*=" "$_X_SOURCE_DEPS_MK" 2>/dev/null | head -1 \
    | sed "s/^${key}[[:space:]]*=[[:space:]]*//;s/#.*//;s/[[:space:]]*$//")
  printf '%s' "$line"
}
_load_pipeline_x_deps_from_mk() {
  local raw fixed asm_part f
  local -a asm_files=()
  if [ ! -f "$_X_SOURCE_DEPS_MK" ]; then
    echo "ensure-gen-x-o: missing $_X_SOURCE_DEPS_MK (wave886 PIPELINE_X_DEPS)" >&2
    return 1
  fi
  raw="$(_mk_x_source_assign_val PIPELINE_X_DEPS)"
  if [ -z "$raw" ]; then
    echo "ensure-gen-x-o: empty PIPELINE_X_DEPS in $_X_SOURCE_DEPS_MK" >&2
    return 1
  fi
  # Drop make $(PIPELINE_ASM_X_DEPS) token; expand globs like Makefile wildcard.
  fixed=$(printf '%s' "$raw" | sed 's/\$(PIPELINE_ASM_X_DEPS)//g')
  # bash 3.2: nullglob via empty-check loop (mac default bash).
  for f in src/asm/*.x src/asm/platform/*.x src/asm/arch/*.x; do
    if [ -e "$f" ]; then
      asm_files+=("$f")
    fi
  done
  asm_part=""
  if [ "${#asm_files[@]}" -gt 0 ]; then
    asm_part="${asm_files[*]}"
  fi
  # shellcheck disable=SC2086
  printf '%s' "$fixed $asm_part" | tr -s '[:space:]' ' ' | sed 's/^[[:space:]]*//;s/[[:space:]]*$//'
}
if [ -z "${PIPELINE_X_DEPS+x}" ]; then
  PIPELINE_X_DEPS="$(_load_pipeline_x_deps_from_mk)" || exit 2
fi

log() { echo "ensure-gen-x-o: $*" >&2; }

need_rebuild_gen_o() {
  # $1=out.o $2=gen.c — rebuild if force, missing o, or gen newer than o
  local o="$1" g="$2"
  if [ "$FORCE" = "1" ]; then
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

ensure_gen_file() {
  # $1 = lsp_io|lsp_gen|lsp_diag|pipeline — ensure missing gen via wave739 shell
  local mode="$1"
  local gen=""
  case "$mode" in
    lsp_io) gen=lsp_io_gen.c ;;
    lsp_gen|lsp) gen=lsp_gen.c; mode=lsp_gen ;;
    lsp_diag) gen=lsp_diag_gen.c ;;
    pipeline) gen=pipeline_gen.c ;;
    *)
      log "ensure_gen_file: unknown mode $mode"
      return 1
      ;;
  esac
  if [ -s "$gen" ]; then
    return 0
  fi
  if [ ! -f scripts/ensure_lsp_pipeline_gen.sh ]; then
    log "missing $gen and scripts/ensure_lsp_pipeline_gen.sh"
    return 1
  fi
  log "missing $gen → ensure_lsp_pipeline_gen $mode"
  MAKE="$MAKE" XLANG_FORCE_REGEN_GEN="${XLANG_FORCE_REGEN_GEN:-0}" \
    bash scripts/ensure_lsp_pipeline_gen.sh "$mode"
}

build_lsp_io_x() {
  # wave1035: Track L retirement — prefer .x→.o via driver_leaf_x_to_o.sh catalog.
  # Fall back to lsp_io_gen.c (archaeology) only if Track L fails.
  if [ -f scripts/driver_leaf_x_to_o.sh ]; then
    if bash scripts/driver_leaf_x_to_o.sh ensure lsp_io_x.o 2>/dev/null; then
      log "lsp_io_x.o ← Track L (.x → -E → .o; wave1035)"
      return 0
    fi
    log "Track L failed for lsp_io_x.o; falling back to lsp_io_gen.c (archaeology)"
  fi
  ensure_gen_file lsp_io
  # wave796: historic Makefile prereq src/lsp/lsp_io.x (FORCE thin).
  if ! need_rebuild_gen_o_or_deps lsp_io_x.o lsp_io_gen.c src/lsp/lsp_io.x; then
    log "skip lsp_io_x.o (up-to-date vs lsp_io_gen.c + lsp_io.x)"
    return 0
  fi
  log "cc -c lsp_io_gen.c → lsp_io_x.o (archaeology fallback)"
  # shellcheck disable=SC2086
  $CC $CFLAGS $PIPELINE_GEN_CFLAGS -I. \
    -Dstd_io_read=io_read -Dstd_io_write=io_write \
    -Dstd_heap_alloc_usize=typeck_std_heap_alloc -Dstd_heap_free_u8_ptr=typeck_std_heap_free \
    -Dtypeck_std_heap_alloc=lsp_io_std_heap_std_heap_alloc \
    -Dtypeck_std_heap_free=lsp_io_std_heap_std_heap_free \
    -c lsp_io_gen.c -o lsp_io_x.o
}

build_lsp_x() {
  # wave327: Track L retirement — prefer .x→.o via driver_leaf_x_to_o.sh catalog.
  # Fall back to lsp_gen.c (archaeology) only if Track L fails.
  if [ -f scripts/driver_leaf_x_to_o.sh ]; then
    if bash scripts/driver_leaf_x_to_o.sh ensure lsp_x.o 2>/dev/null; then
      log "lsp_x.o ← Track L (.x → -E → .o; wave327)"
      return 0
    fi
    log "Track L failed for lsp_x.o; falling back to lsp_gen.c (archaeology)"
  fi
  ensure_gen_file lsp_gen
  if ! need_rebuild_gen_o lsp_x.o lsp_gen.c; then
    log "skip lsp_x.o (up-to-date vs lsp_gen.c)"
    return 0
  fi
  log "cc -c lsp_gen.c → lsp_x.o"
  # shellcheck disable=SC2086
  $CC $CFLAGS $PIPELINE_GEN_CFLAGS -I. -c lsp_gen.c -o lsp_x.o
}

build_lsp_diag_x() {
  # wave327: Track L retirement — prefer .x→.o via driver_leaf_x_to_o.sh catalog.
  # Fall back to lsp_diag_gen.c (archaeology) only if Track L fails.
  if [ -f scripts/driver_leaf_x_to_o.sh ]; then
    if bash scripts/driver_leaf_x_to_o.sh ensure lsp_diag_x.o 2>/dev/null; then
      log "lsp_diag_x.o ← Track L (.x → -E → .o; wave327)"
      return 0
    fi
    log "Track L failed for lsp_diag_x.o; falling back to lsp_diag_gen.c (archaeology)"
  fi
  ensure_gen_file lsp_diag
  if ! need_rebuild_gen_o lsp_diag_x.o lsp_diag_gen.c; then
    log "skip lsp_diag_x.o (up-to-date vs lsp_diag_gen.c)"
    return 0
  fi
  log "cc -c lsp_diag_gen.c → lsp_diag_x.o"
  # shellcheck disable=SC2086
  $CC $CFLAGS $PIPELINE_GEN_CFLAGS -I. -Iinclude -Isrc -c lsp_diag_gen.c -o lsp_diag_x.o
}

build_pipeline_x() {
  # Makefile parity: token enum sync + gen_driver cache + FORCE/STALE deps.
  # PIPELINE_X_DEPS: wave886 shell-loads mk when env unset; explicit empty →
  # STALE only from gen + force flags (rebuild_leaves escape).
  # wave328: Track L retirement — prefer .x→.o via driver_leaf_x_to_o.sh catalog.
  # Fall back to pipeline_gen.c + gen_driver cache (archaeology) only if Track L fails.
  if [ -f scripts/driver_leaf_x_to_o.sh ]; then
    if bash scripts/driver_leaf_x_to_o.sh ensure pipeline_x.o 2>/dev/null; then
      log "pipeline_x.o ← Track L (.x → -E → .o; wave328)"
      return 0
    fi
    log "Track L failed for pipeline_x.o; falling back to pipeline_gen.c (archaeology)"
  fi
  ensure_gen_file pipeline
  if [ -f scripts/sync_lexer_gen_token_enum.pl ]; then
    perl scripts/sync_lexer_gen_token_enum.pl pipeline_gen.c
  fi
  local gen_drv="build_asm/gen_driver/pipeline_x.o"
  local stale=0 dep
  if [ "$XLANG_FORCE_REGEN_GEN" = "1" ] || [ "$PIPELINE_X_FORCE_COMPILE" = "1" ] \
    || [ "$FORCE" = "1" ]; then
    stale=1
  fi
  if [ -f "$gen_drv" ]; then
    if [ pipeline_gen.c -nt "$gen_drv" ]; then
      stale=1
    fi
    # shellcheck disable=SC2086
    for dep in ${PIPELINE_X_DEPS:-}; do
      [ -z "$dep" ] && continue
      if [ -e "$dep" ] && [ "$dep" -nt "$gen_drv" ]; then
        stale=1
        break
      fi
    done
  else
    stale=1
  fi
  if [ "$stale" -eq 0 ] && [ -f "$gen_drv" ]; then
    cp "$gen_drv" pipeline_x.o
    log "pipeline_x.o: from build_asm/gen_driver"
    return 0
  fi
  log "cc -c pipeline_gen.c → pipeline_x.o (STALE=$stale)"
  # shellcheck disable=SC2086
  $CC $CFLAGS $PIPELINE_GEN_CFLAGS \
    -DXLANG_PIPELINE_GLUE_OMIT_X_DUP_EXPORTS -I.. \
    -Dstd_io_driver_driver_read_ptr_len=xlang_io_read_ptr_len \
    -Dstd_io_driver_driver_read_ptr=xlang_io_read_ptr \
    -c pipeline_gen.c -o pipeline_x.o
  mkdir -p build_asm/gen_driver
  cp pipeline_x.o "$gen_drv"
}

# ---------------------------------------------------------------------------
# wave782 B4: gen.c → .o bootstrap / stage stubs (outside try-gen-x catalog)
# Historic Makefile: pure host-cc -c on generated/pinned C (not PREFER hybrid).
# PLATFORM: SHARED shell · flags mirror Makefile leaf recipes.
# ---------------------------------------------------------------------------

need_rebuild_gen_o_or_deps() {
  # $1=out.o $2=gen.c $3...=optional extra deps (e.g. MAIN_X .x paths)
  local o="$1" g="$2"
  shift 2
  local dep
  if need_rebuild_gen_o "$o" "$g"; then
    return 0
  fi
  for dep in "$@"; do
    [ -z "$dep" ] && continue
    if [ -e "$dep" ] && [ "$dep" -nt "$o" ]; then
      return 0
    fi
  done
  return 1
}

build_lexer_x() {
  # w1546 (checklist 7.2, lexer only): lexer_x.o is one pure-asm emit of
  # src/lexer/lexer.x. No host cc of seeds/lexer_gen.linux.x86_64.c or of
  # lexer_gen.c, and no fallback. The seed file stays on disk (removal is 9.2).
  # xlang_panic_ is weakened so Darwin runtime_panic.o stays the strong copy.
  # note743k / knife256 (10.2): tip-cold seed may emit lexer_x.o with the pin
  # egg, then overwrite ./xlang+bootstrap with a tip that SEGV on lexer.x.
  # Do not delete a good same-session object until a new emit lands; try the
  # archived pin egg (seeds/bootstrap_xlangc.<os>.<arch>) after product xl.
  # tip_l4_tip_pe_undefined_main: Cap tip / tip_cap-host -c often emits a
  # stack-probe lexer_next_body_into (~0x19e8) that mis-peels u8[] index on
  # tip PE → P001 → hollow .o → BLD001 undefined main. Pin-egg / large-frame
  # peels (~0x44e8 / 0x5088) clear rv. Reject probe-shaped objects so the
  # cascade reaches the archived pin egg. PLATFORM: SHARED (Linux tip PE).
  local _lex_keep="" _lex_xl _lex_os _lex_arch _lex_egg="" _lex_ok=0
  if [ ! -f scripts/pure_ld_shared.sh ] || [ ! -f src/lexer/lexer.x ]; then
    log "lexer_x.o: pure_ld_shared.sh or src/lexer/lexer.x missing"
    return 1
  fi
  # Accept body_into peels with a large sub $imm,%rsp frame (pin-egg ~0x5088,
  # tip_cap product ~0x44e8). Cap tip stack-probe prologues (mov $0x19xx,%eax
  # + page loop) leave tip PE BLD001 — treat as emit miss.
  _lexer_body_into_ok() {
    # pipefail+SIGPIPE: do not early-exit awk while objdump still writes.
    [ -s lexer_x.o ] || return 1
    if ! command -v objdump >/dev/null 2>&1; then
      return 0
    fi
    local _bi_dump
    _bi_dump="$(mktemp "${TMPDIR:-/tmp}/lexer_body_into.XXXXXX")"
    objdump -d --disassemble=lexer_next_body_into lexer_x.o >"$_bi_dump" 2>/dev/null || true
    # Darwin Xcode objdump: --disassemble=SYM unsupported → empty dump.
    # tip_l4 BLD001 knife: empty dump must NOT drop a good pin-egg peel
    # (false Cap-probe reject → ensure deletes lexer_x.o → shim gate never
    # lands). otool large-frame twin; if still unauditable, keep like no-objdump.
    if [ ! -s "$_bi_dump" ]; then
      rm -f "$_bi_dump"
      if command -v otool >/dev/null 2>&1; then
        if otool -tv -p _lexer_next_body_into lexer_x.o 2>/dev/null | awk '
          function hex2dec(h,   i,c,v,d) {
            h = tolower(h); v = 0
            for (i = 1; i <= length(h); i++) {
              c = substr(h, i, 1)
              d = index("0123456789abcdef", c) - 1
              if (d < 0) return -1
              v = v * 16 + d
            }
            return v
          }
          /sub[ \t]+sp, sp, #0x[0-9a-fA-F]+/ {
            hex=$0
            sub(/.*#0x/, "", hex)
            sub(/[^0-9a-fA-F].*/, "", hex)
            n = hex2dec(hex)
            if (n >= 16384) ok=1
          }
          /sub[ \t]+sp, sp, #([0-9]+)/ {
            n = $0
            sub(/.*#/, "", n)
            sub(/[^0-9].*/, "", n)
            if (n+0 >= 16384) ok=1
          }
          END { exit ok ? 0 : 1 }
        '; then
          return 0
        fi
      fi
      return 0
    fi
    # tip_l4 Win: BusyBox awk has no strtonum — portable hex2dec.
    # Also accept page-probe peels that load the frame into %eax/%rax
    # then sub $0x1000,%rsp in a loop, not only a single large sub.
    # PLATFORM: SHARED.
    # The Windows product re-emit of lexer.x uses a page probe of
    # 0x2848 (10312). That object compiled u8[4] index and returned 0.
    # The rejected Cap tip probe was about 0x19e8. Keep the single
    # sub threshold at 16384; accept a page probe at or above 10312.
    awk '
      function hex2dec(h,   i,c,v,d) {
        h = tolower(h); v = 0
        for (i = 1; i <= length(h); i++) {
          c = substr(h, i, 1)
          d = index("0123456789abcdef", c) - 1
          if (d < 0) return -1
          v = v * 16 + d
        }
        return v
      }
      /sub[lq]?[ \t]+\$0x[0-9a-fA-F]+,%rsp/ {
        hex=$0
        sub(/.*\$0x/, "", hex)
        sub(/,.*/, "", hex)
        n = hex2dec(hex)
        if (n >= 16384) ok=1
      }
      /mov[lq]?[ \t]+\$0x[0-9a-fA-F]+,%(e|r)ax/ {
        hex=$0
        sub(/.*\$0x/, "", hex)
        sub(/,.*/, "", hex)
        n = hex2dec(hex)
        if (n >= 10312) probe=1
      }
      probe && /sub[lq]?[ \t]+\$0x1000,%rsp/ { ok=1 }
      END { exit ok ? 0 : 1 }
    ' "$_bi_dump"
    local _bi_rc=$?
    rm -f "$_bi_dump"
    return "$_bi_rc"
  }
  # lexer.x keeps the last identifier cursor in module-level lets.
  # lexer_span_cache_store must relocate those stores onto the Lxml_
  # cells. An emit that leaves the new cursor in stack slots still
  # passes the frame gate above. The next identifier then walks the
  # file from byte 0, and a large module takes tens of minutes.
  # The store reloc alone is not enough. A kept Mac object stored the
  # cells and still compiled the identifier compare as ptr == 0, so
  # every identifier walked from byte 0. The identifier function must
  # relocate the same Lxml_ cells the store writes.
  # A missing nm or objdump cannot audit the object, so the
  # existing frame gate remains the only check. PLATFORM: SHARED —
  # Windows COFF, Linux ELF, and Darwin Mach-O all name the cells Lxml_.
  _lexer_span_cache_ok() {
    [ -s lexer_x.o ] || return 1
    if ! command -v nm >/dev/null 2>&1 || ! command -v objdump >/dev/null 2>&1; then
      return 0
    fi
    # Current lexer.x defines the store. An object with no store symbol
    # predates that cache, and the next identifier walks the file from
    # byte 0. Reject it so ensure re-emits. PLATFORM: SHARED.
    if ! nm lexer_x.o 2>/dev/null | grep -q ' [TtWw] _*lexer_span_cache_store$'; then
      if grep -q 'function lexer_span_cache_store' src/lexer/lexer.x 2>/dev/null; then
        return 1
      fi
      return 0
    fi
    local _sc_start _sc_end
    _sc_start="$(nm -n lexer_x.o 2>/dev/null | awk '$2 ~ /^[TtWw]$/ && $3 ~ /^_*lexer_span_cache_store$/ { print $1; exit }')"
    [ -n "$_sc_start" ] || return 1
    # Next text symbol is the end of the store. BusyBox awk has no strtonum.
    _sc_end="$(nm -n lexer_x.o 2>/dev/null | awk -v s="$_sc_start" '
      function hex2dec(h,   i, c, v, d) {
        h = tolower(h); v = 0
        for (i = 1; i <= length(h); i++) {
          c = substr(h, i, 1)
          d = index("0123456789abcdef", c) - 1
          if (d < 0) return -1
          v = v * 16 + d
        }
        return v
      }
      BEGIN { sd = hex2dec(s); ed = -1 }
      $2 ~ /^[TtWw]$/ {
        v = hex2dec($1)
        if (v > sd && (ed < 0 || v < ed)) ed = v
      }
      END { if (ed < 0) exit 1; printf "%x\n", ed }
    ')" || return 1
    objdump -r lexer_x.o 2>/dev/null | awk -v s="$_sc_start" -v e="$_sc_end" '
      function hex2dec(h,   i, c, v, d) {
        h = tolower(h); v = 0
        for (i = 1; i <= length(h); i++) {
          c = substr(h, i, 1)
          d = index("0123456789abcdef", c) - 1
          if (d < 0) return -1
          v = v * 16 + d
        }
        return v
      }
      BEGIN { sd = hex2dec(s); ed = hex2dec(e); hit = 0 }
      NF >= 3 {
        off = hex2dec($1)
        if (off >= sd && off < ed && $0 ~ /Lxml_/) hit = 1
      }
      END { exit hit ? 0 : 1 }
    ' || return 1
    # The identifier reader has to touch the cells the store writes.
    # A store-only reloc still leaves the compare compiled against 0.
    # PLATFORM: SHARED.
    if ! grep -q 'function lexer_lex_ident_or_keyword_span' src/lexer/lexer.x 2>/dev/null; then
      return 0
    fi
    local _id_start _id_end
    _id_start="$(nm -n lexer_x.o 2>/dev/null | awk '$2 ~ /^[TtWw]$/ && $3 ~ /^_*lexer_lex_ident_or_keyword_span$/ { print $1; exit }')"
    [ -n "$_id_start" ] || return 1
    _id_end="$(nm -n lexer_x.o 2>/dev/null | awk -v s="$_id_start" '
      function hex2dec(h,   i, c, v, d) {
        h = tolower(h); v = 0
        for (i = 1; i <= length(h); i++) {
          c = substr(h, i, 1)
          d = index("0123456789abcdef", c) - 1
          if (d < 0) return -1
          v = v * 16 + d
        }
        return v
      }
      BEGIN { sd = hex2dec(s); ed = -1 }
      $2 ~ /^[TtWw]$/ {
        v = hex2dec($1)
        if (v > sd && (ed < 0 || v < ed)) ed = v
      }
      END { if (ed < 0) exit 1; printf "%x\n", ed }
    ')" || return 1
    objdump -r lexer_x.o 2>/dev/null | awk -v ss="$_sc_start" -v se="$_sc_end" -v is="$_id_start" -v ie="$_id_end" '
      function hex2dec(h,   i, c, v, d) {
        h = tolower(h); v = 0
        for (i = 1; i <= length(h); i++) {
          c = substr(h, i, 1)
          d = index("0123456789abcdef", c) - 1
          if (d < 0) return -1
          v = v * 16 + d
        }
        return v
      }
      function lxml_name(line,   s) {
        if (match(line, /_*Lxml_[0-9a-fA-F]+/)) {
          s = substr(line, RSTART, RLENGTH)
          sub(/^_+/, "", s)
          return s
        }
        return ""
      }
      BEGIN {
        ssd = hex2dec(ss); sed = hex2dec(se)
        isd = hex2dec(is); ied = hex2dec(ie)
        nstore = 0
      }
      NF >= 3 {
        off = hex2dec($1)
        name = lxml_name($0)
        if (name == "") next
        if (off >= ssd && off < sed && !(name in store)) {
          store[name] = 1
          nstore++
        }
        if (off >= isd && off < ied) ident[name] = 1
      }
      END {
        if (nstore < 1) exit 1
        for (name in store) {
          if (!(name in ident)) exit 1
        }
        exit 0
      }
    '
  }
  # note743k: keep-seed skip when .x not newer and object non-empty.
  # tip_l4: also require large-frame body_into (do not keep Cap tip probe).
  # The span-cache store must also reach the module-level cursor cells.
  if [ "${XLANG_HOST_CC_SEED_FORCE:-0}" != "1" ] && [ -s lexer_x.o ] \
    && [ ! src/lexer/lexer.x -nt lexer_x.o ] \
    && _lexer_body_into_ok \
    && _lexer_span_cache_ok; then
    log "lexer_x.o skip up-to-date (w1546; note743k keep seed)"
    return 0
  fi
  if [ -s lexer_x.o ] && _lexer_body_into_ok && ! _lexer_span_cache_ok; then
    log "lexer_x.o reject span-cache cells the identifier reader does not reloc (tip_l4; force re-emit)"
  fi
  if [ -s lexer_x.o ] && ! _lexer_body_into_ok; then
    log "lexer_x.o reject Cap tip stack-probe body_into (tip_l4; force re-emit)"
  fi
  if [ -s lexer_x.o ]; then
    _lex_keep="$(mktemp "${TMPDIR:-/tmp}/lexer_x_keep.XXXXXX")"
    cp -f lexer_x.o "$_lex_keep" || _lex_keep=""
  fi
  _lexer_try_xl() {
    local xl="$1"
    [ -n "$xl" ] && [ -x "$xl" ] || return 1
    rm -f lexer_x.o
    (
      # shellcheck disable=SC1091
      . scripts/pure_ld_shared.sh
      export XLANG_PREFER_ASM_O=1
      export XLANG="$xl"
      unset G05_X_O_WEAK G05_X_O_SYM_RENAME
      export G05_X_O_WEAK_FUNCS=xlang_panic_
      pure_asm_x_to_o lexer_x.o src/lexer/lexer.x
    ) && [ -s lexer_x.o ] && _lexer_body_into_ok && _lexer_span_cache_ok
  }
  # tip first (product path), then product eggs, then archived pin egg.
  _lex_ok=0
  if [ -n "${XLANG:-}" ] && [ -x "$XLANG" ] && _lexer_try_xl "$XLANG"; then
    _lex_ok=1
  elif _lexer_try_xl ./xlang; then
    _lex_ok=1
  fi
  if [ "$_lex_ok" = "1" ]; then
    log "lexer_x.o <- pure-asm src/lexer/lexer.x (w1546)"
    rm -f "$_lex_keep"
    return 0
  fi
  for _lex_xl in ./xlang-c ./bootstrap_xlangc ./xlang_asm; do
    if _lexer_try_xl "$_lex_xl"; then
      log "lexer_x.o <- pure-asm src/lexer/lexer.x via $_lex_xl (w1546/note743k)"
      rm -f "$_lex_keep"
      return 0
    fi
  done
  _lex_os="$(uname -s 2>/dev/null | tr "[:upper:]" "[:lower:]")"
  _lex_arch="$(uname -m 2>/dev/null)"
  case "$_lex_os" in
    darwin) _lex_os=darwin ;;
    linux) _lex_os=linux ;;
    mingw*|msys*|cygwin*|windows_nt*|windows) _lex_os=windows ;;
    *) _lex_os="" ;;
  esac
  case "$_lex_arch" in
    x86_64|amd64) _lex_arch=x86_64 ;;
    arm64|aarch64) _lex_arch=arm64 ;;
    *) _lex_arch="" ;;
  esac
  if [ -n "$_lex_os" ] && [ -n "$_lex_arch" ]; then
    _lex_egg="seeds/bootstrap_xlangc.${_lex_os}.${_lex_arch}"
  fi
  if [ -n "$_lex_egg" ] && _lexer_try_xl "$_lex_egg"; then
    log "lexer_x.o <- pure-asm src/lexer/lexer.x via $_lex_egg (w1546/note743k pin egg)"
    rm -f "$_lex_keep"
    return 0
  fi
  # tip_l4 Win: pin-egg XT001 on lexer.x; tip_aside emits Cap-good body
  # (body_into authority). PLATFORM: SHARED.
  for _lex_aside in \
      ${XLANG_L4_TIP_ASIDE:+"${XLANG_L4_TIP_ASIDE}/xlang.exe"} \
      ${XLANG_L4_TIP_ASIDE:+"${XLANG_L4_TIP_ASIDE}/xlang"} \
      ./xlang.pre_l4_aside ./xlang.pre_l4_aside.exe ./xlang_bi ./xlang_bi.exe; do
    if [ -n "$_lex_aside" ] && [ -x "$_lex_aside" ] && _lexer_try_xl "$_lex_aside"; then
      log "lexer_x.o <- pure-asm src/lexer/lexer.x via tip_aside $_lex_aside (w1546)"
      rm -f "$_lex_keep"
      return 0
    fi
  done
  # note743k: restore same-session seed object when tip re-emit SEGV.
  # tip_l4: only restore when body_into is large-frame (never Cap tip probe).
  if [ -n "$_lex_keep" ] && [ -s "$_lex_keep" ]; then
    mv -f "$_lex_keep" lexer_x.o
    if _lexer_body_into_ok && _lexer_span_cache_ok; then
      log "lexer_x.o keep seed (note743k; tip/pin re-emit failed)"
      return 0
    fi
    log "lexer_x.o drop Cap tip probe keep seed (tip_l4)"
    rm -f lexer_x.o
  fi
  rm -f lexer_x.o "$_lex_keep"
  log "lexer_x.o pure-asm failed (w1546; no cc fallback)"
  return 1
}

build_parser_x() {
  # w1633 (checklist 7.2, parser cold rebuild): one pure-asm emit of
  # src/parser/parser.x. No host cc of parser_gen.c and no fallback.
  # $1 is the output path. Default parser_x.o in cwd (compiler/). A probe
  # passes an absolute path whose name does not contain "main"; that
  # substring prefixes every T symbol. This function removes only $1.
  #
  # Flags match the emit that produced the installed object: entry module
  # only, full bodies, DCE left on. The library defines no function named
  # main or entry, so DCE keeps every export. FORCE is required because
  # skip_heavy stubs later ordinals when the module is large. It is set
  # only in this subshell, never for a product relink.
  # xlang_panic_ stays undefined here. lexer_x.o owns the weak body.
  # PLATFORM: SHARED caller (w1812). g05 calls this on every host when the object is missing.
  local out="${1:-parser_x.o}"
  if [ ! -f scripts/pure_ld_shared.sh ] || [ ! -f src/parser/parser.x ]; then
    log "parser_x.o: pure_ld_shared.sh or src/parser/parser.x missing"
    return 1
  fi
  rm -f "$out"
  if (
    # shellcheck disable=SC1091
    . scripts/pure_ld_shared.sh
    export XLANG_PREFER_ASM_O=1
    export XLANG_ASM_ENTRY_MODULE_ONLY=1
    export XLANG_ASM_FORCE_FULL_BODIES=1
    # Windows product parser.x finished in 1686s with the three parse T
    # symbols. 900s killed that live compile and forced Track L, then the
    # next g05 paid the same cutoff again. 2100s covers the measured wall.
    # A faster host still returns as soon as the emit exits. PLATFORM: SHARED.
    export XLANG_PURE_ASM_TIMEOUT_SEC=2100
    export XLANG_PURE_ASM_ALLOW_U_PANIC=1
    export XLANG_PURE_ASM_LIBROOT="-L asm_libroot -L .. -L src -L src/lexer -L src/ast -L src/parser -L src/typeck -L src/codegen -L src/preprocess -L src/pipeline -L src/lsp -L src/asm"
    unset G05_X_O_WEAK G05_X_O_WEAK_FUNCS G05_X_O_SYM_RENAME
    unset XLANG_ASM_START_FUNC XLANG_ASM_BUILD_SKIP_TYPECK
    unset XLANG_ASM_ENTRY_EMIT_HEAVY XLANG_ASM_WPO_DCE XLANG_WPO_NO_FOLD
    ulimit -s 65532 2>/dev/null || ulimit -s hard || exit 1
    pure_asm_x_to_o "$out" src/parser/parser.x
  ) && [ -s "$out" ]; then
    # knife256/10.2 note742: Ubuntu tip-cold egg can emit hollow ~134KB
    # parser_x.o (no T parser_parse_into_buf). Callers (g05 pthin prefer,
    # migrate) must not treat that as success — else Track L cold seed is
    # overwritten and phase1 pure-ld UNDEFs. Require key T or fail closed.
    # PLATFORM: SHARED.
    if nm -gU "$out" 2>/dev/null | grep -E "T _?parser_parse_into_buf$" >/dev/null \
      && nm -gU "$out" 2>/dev/null | grep -E "T _?parser_parse_expr_into$" >/dev/null \
      && nm -gU "$out" 2>/dev/null | grep -E "T _?parser_parse_one_function_impl$" >/dev/null; then
      log "parser_x.o <- pure-asm src/parser/parser.x ($out)"
      return 0
    fi
    log "parser_x.o: tip pure-asm hollow (missing parser_parse_* T; note742); reject"
    rm -f "$out"
    return 1
  fi
  rm -f "$out"
  log "parser_x.o pure-asm failed (w1633; no cc fallback)"
  return 1
}

build_codegen_x() {
  # w1634 (checklist 7.2, codegen cold rebuild) plus w1830:
  # pure-asm of src/codegen/codegen.x and src/codegen/codegen_late.x,
  # then ld -r into one object. No host cc of codegen_gen.c and no fallback.
  # The pin egg stops at 16384 patches inside codegen_c_ident_is_keyword.
  # codegen_late.x holds the rest. codegen_format_int_link.x gives the
  # pipeline runtime its codegen_format_int name (codegen.x keeps format_int
  # bare for codegen_late; w2055). codegen_outbuf.x is the shared Buf,
  # found through -L src/codegen. Joining into $1 leaves every link list
  # that names codegen_x.o unchanged.
  # $1 is the output path. Default codegen_x.o in cwd (compiler/). A probe
  # passes an absolute path whose name does not contain "main"; that
  # substring prefixes every T symbol. Temp objects use a suffix that
  # does not contain "main". This function removes only $1 and those temps.
  #
  # Flags match the emit that produced the installed object: entry module
  # only, full bodies, DCE left on. The library defines no function named
  # main or entry, so DCE keeps every export. FORCE is required because
  # skip_heavy stubs later ordinals when the module is large. It is set
  # only in this subshell, never for a product relink.
  # Cap residual names are not in this .x. They stay in the companion
  # object already on the link list. xlang_panic_ stays undefined here.
  # lexer_x.o owns the weak body.
  # ld -r flags match arch_ld_r_multidef_flags.
  # PLATFORM: SHARED caller (w1812). g05 calls this on every host when the object is missing.
  local out="${1:-codegen_x.o}"
  local head="${out}.tu_head"
  local late="${out}.tu_late"
  local fmtl="${out}.tu_fmt"
  local ld_flags
  if [ ! -f scripts/pure_ld_shared.sh ] || [ ! -f src/codegen/codegen.x ] || [ ! -f src/codegen/codegen_late.x ] \
    || [ ! -f src/codegen/codegen_format_int_link.x ]; then
    log "codegen_x.o: pure_ld_shared.sh or codegen sources missing"
    return 1
  fi
  rm -f "$out" "$head" "$late" "$fmtl"
  if (
    # shellcheck disable=SC1091
    . scripts/pure_ld_shared.sh
    export XLANG_PREFER_ASM_O=1
    export XLANG_ASM_ENTRY_MODULE_ONLY=1
    export XLANG_ASM_FORCE_FULL_BODIES=1
    export XLANG_PURE_ASM_TIMEOUT_SEC=900
    export XLANG_PURE_ASM_ALLOW_U_PANIC=1
    export XLANG_PURE_ASM_LIBROOT="-L asm_libroot -L .. -L src -L src/lexer -L src/ast -L src/parser -L src/typeck -L src/codegen -L src/preprocess -L src/pipeline -L src/lsp -L src/asm"
    unset G05_X_O_WEAK G05_X_O_WEAK_FUNCS G05_X_O_SYM_RENAME
    unset XLANG_ASM_START_FUNC XLANG_ASM_BUILD_SKIP_TYPECK
    unset XLANG_ASM_ENTRY_EMIT_HEAVY XLANG_ASM_WPO_DCE XLANG_WPO_NO_FOLD
    ulimit -s 65532 2>/dev/null || ulimit -s hard || exit 1
    pure_asm_x_to_o "$head" src/codegen/codegen.x \
      && pure_asm_x_to_o "$late" src/codegen/codegen_late.x \
      && pure_asm_x_to_o "$fmtl" src/codegen/codegen_format_int_link.x
  ) && [ -s "$head" ] && [ -s "$late" ] && [ -s "$fmtl" ]; then
    case "$(uname -s 2>/dev/null || echo Unknown)" in
      Darwin) ld_flags='-multiply_defined suppress' ;;
      *) ld_flags='--allow-multiple-definition' ;;
    esac
    # shellcheck disable=SC2086
    if ld -r $ld_flags -o "$out" "$head" "$late" "$fmtl"; then
      rm -f "$head" "$late" "$fmtl"
      log "codegen_x.o <- pure-asm codegen.x + codegen_late.x ($out)"
      return 0
    fi
  fi
  rm -f "$out" "$head" "$late" "$fmtl"
  log "codegen_x.o pure-asm failed (w1830; no cc fallback)"
  return 1
}

build_typeck_x() {
  # w1635 (checklist 7.2, typeck cold rebuild): one pure-asm emit of
  # src/typeck/typeck.x. No host cc of typeck_gen.c and no fallback.
  # $1 is the output path. Default typeck_x.o in cwd (compiler/). A probe
  # passes an absolute path whose name does not contain "main"; that
  # substring prefixes every T symbol. This function removes only $1.
  #
  # Flags match the emit that produced the installed object: entry module
  # only, full bodies, DCE left on. The library defines no function named
  # main or entry, so DCE keeps every export. FORCE is required because
  # skip_heavy stubs later ordinals when the module is large. It is set
  # only in this subshell, never for a product relink.
  #
  # The seven CTFE faces (typeck_fold_expr, typeck_fold_block_const_init,
  # typeck_fold_expr_in_block, typeck_block_const_init_is_const,
  # typeck_const_init_not_constant, typeck_expr_is_c_static_const_init,
  # typeck_expr_is_const_with_module_consts) are export extern in the .x.
  # They stay undefined here. seeds/typeck_ctfe_tu.c is the body, linked
  # as typeck_ctfe.o when the stamp matches. Cap-residual slot names,
  # including typeck_scratch64_slot, stay undefined in the companion
  # already on the link list. Do not define either set in this object.
  #
  # This compiler's emit of the layout remainder sites
  # (typeck_soa_col_base_for_field, typeck_soa_array_storage_size_glue,
  # typeck_struct_layout_metrics) omits the idiv zero-divisor panic
  # sequence. The source already forces that alignment divisor to at
  # least 1, or guards the remainder with max_al > 1. The bytes are
  # therefore not a drop-in for the installed object. Callers must not
  # copy this emit over an object that is already present.
  # xlang_panic_ is not referenced by this emit. The allow flag stays:
  # the installed object does reference it, and an older compiler's emit
  # of this TU would be rejected without the flag. lexer_x.o owns the
  # weak body.
  # PLATFORM: SHARED caller (w1812). g05 calls this on every host when the object is missing.
  local out="${1:-typeck_x.o}"
  if [ ! -f scripts/pure_ld_shared.sh ] || [ ! -f src/typeck/typeck.x ]; then
    log "typeck_x.o: pure_ld_shared.sh or src/typeck/typeck.x missing"
    return 1
  fi
  rm -f "$out"
  if (
    # shellcheck disable=SC1091
    . scripts/pure_ld_shared.sh
    export XLANG_PREFER_ASM_O=1
    export XLANG_ASM_ENTRY_MODULE_ONLY=1
    export XLANG_ASM_FORCE_FULL_BODIES=1
    export XLANG_PURE_ASM_TIMEOUT_SEC=900
    export XLANG_PURE_ASM_ALLOW_U_PANIC=1
    export XLANG_PURE_ASM_LIBROOT="-L asm_libroot -L .. -L src -L src/lexer -L src/ast -L src/parser -L src/typeck -L src/codegen -L src/preprocess -L src/pipeline -L src/lsp -L src/asm"
    unset G05_X_O_WEAK G05_X_O_WEAK_FUNCS G05_X_O_SYM_RENAME
    unset XLANG_ASM_START_FUNC XLANG_ASM_BUILD_SKIP_TYPECK
    unset XLANG_ASM_ENTRY_EMIT_HEAVY XLANG_ASM_WPO_DCE XLANG_WPO_NO_FOLD
    ulimit -s 65532 2>/dev/null || ulimit -s hard || exit 1
    pure_asm_x_to_o "$out" src/typeck/typeck.x
  ) && [ -s "$out" ]; then
    log "typeck_x.o <- pure-asm src/typeck/typeck.x ($out)"
    return 0
  fi
  rm -f "$out"
  log "typeck_x.o pure-asm failed (w1635; no cc fallback)"
  return 1
}

build_ast_gen2() {
  # wave329: Track L retirement — prefer .x→.o via driver_leaf_x_to_o.sh catalog.
  # ast_gen2 has no archaeology cold seed pin (yet); PREFER_X_O will timeout
  # (src/ast/ast.x large -E) and fail → fallback ast_gen2.c HALF below.
  # Adding catalog enables automated tracking + future cold-seed pin.
  if [ -f scripts/driver_leaf_x_to_o.sh ]; then
    if bash scripts/driver_leaf_x_to_o.sh ensure ast_gen2.o 2>/dev/null; then
      log "ast_gen2.o ← Track L (.x → -E → .o; wave329)"
      return 0
    fi
    log "Track L failed for ast_gen2.o; falling back to ast_gen2.c (archaeology)"
  fi
  if [ ! -f ast_gen2.c ]; then
    log "missing ast_gen2.c"
    return 1
  fi
  if ! need_rebuild_gen_o ast_gen2.o ast_gen2.c; then
    log "skip ast_gen2.o (up-to-date vs ast_gen2.c)"
    return 0
  fi
  log "cc -c ast_gen2.c → ast_gen2.o"
  # shellcheck disable=SC2086
  $CC $CFLAGS $PIPELINE_GEN_CFLAGS -I. -Iinclude -Isrc -c ast_gen2.c -o ast_gen2.o
}

build_driver_x() {
  # Makefile: -include x_stubs.h + fs_* → fs_posix_* renames (MAIN_X_DEPS stale).
  # wave328: Track L retirement — prefer .x→.o via driver_leaf_x_to_o.sh catalog.
  # Fall back to driver_gen.c + x_stubs renames (archaeology) only if Track L fails.
  if [ -f scripts/driver_leaf_x_to_o.sh ]; then
    if bash scripts/driver_leaf_x_to_o.sh ensure driver_x.o; then
      log "driver_x.o ← Track L (.x → -E → .o; wave328)"
      return 0
    fi
    # PLATFORM: WINDOWS — cold driver_gen.c is the (c) host-cc. Track L
    # either produced the object from src/main.x or the relink stops.
    case "$(uname -s 2>/dev/null)" in
      Windows_NT*|MINGW*|MSYS*|CYGWIN*)
        log "Track L failed for driver_x.o; no driver_gen.c on Windows"
        return 1
        ;;
    esac
    log "Track L failed for driver_x.o; falling back to driver_gen.c (archaeology)"
  fi
  if [ ! -f driver_gen.c ]; then
    log "missing driver_gen.c (run bash scripts/ensure_driver_gen.sh driver first)"
    return 1
  fi
  if ! need_rebuild_gen_o_or_deps driver_x.o driver_gen.c \
    src/main.x src/codegen/codegen.x src/ast/ast.x src/preprocess/preprocess.x; then
    log "skip driver_x.o (up-to-date vs driver_gen.c + MAIN_X_DEPS)"
    return 0
  fi
  log "cc -c driver_gen.c → driver_x.o"
  # shellcheck disable=SC2086
  $CC $CFLAGS $PIPELINE_GEN_CFLAGS \
    -include src/x_stubs.h \
    -Dstd_fs_fs_read=fs_posix_read_c \
    -Dstd_fs_fs_write=fs_posix_write_c \
    -Dstd_fs_fs_close=fs_posix_close_c \
    -Dfs_read=fs_posix_read_c \
    -Dfs_write=fs_posix_write_c \
    -Dfs_close=fs_posix_close_c \
    -c driver_gen.c -o driver_x.o
}

build_preprocess_x() {
  # Makefile: plain CFLAGS -c (no PIPELINE_GEN_CFLAGS on this leaf).
  # wave328: Track L retirement — prefer .x→.o via driver_leaf_x_to_o.sh catalog.
  # Darwin and Linux fall back to preprocess_gen.c if Track L fails.
  # PLATFORM: WINDOWS — the product -E of preprocess.x is the build input.
  # preprocess_gen.c is the linux cold seed and is not compiled here.
  if [ -f scripts/driver_leaf_x_to_o.sh ]; then
    if bash scripts/driver_leaf_x_to_o.sh ensure preprocess_x.o 2>/dev/null; then
      log "preprocess_x.o ← Track L (.x → -E → .o; wave328)"
      return 0
    fi
    case "$(uname -s 2>/dev/null)" in
      Windows_NT*|MINGW*|MSYS*|CYGWIN*)
        log "preprocess_x.o -E failed; no cold seed on Windows"
        return 1
        ;;
    esac
    log "Track L failed for preprocess_x.o; falling back to preprocess_gen.c (archaeology)"
  fi
  if [ ! -f preprocess_gen.c ]; then
    log "missing preprocess_gen.c (run ensure_driver_gen preprocess first)"
    return 1
  fi
  if ! need_rebuild_gen_o_or_deps preprocess_x.o preprocess_gen.c \
    src/preprocess/preprocess.x; then
    log "skip preprocess_x.o (up-to-date vs preprocess_gen.c + PREPROCESS_X_DEPS)"
    return 0
  fi
  log "cc -c preprocess_gen.c → preprocess_x.o"
  # shellcheck disable=SC2086
  $CC $CFLAGS -c preprocess_gen.c -o preprocess_x.o
}

ensure_one_out() {
  local o="$1"
  case "$o" in
    lsp_io_x.o) build_lsp_io_x ;;
    lsp_x.o) build_lsp_x ;;
    lsp_diag_x.o) build_lsp_diag_x ;;
    pipeline_x.o) build_pipeline_x ;;
    lexer_x.o) build_lexer_x ;;
    ast_gen2.o) build_ast_gen2 ;;
    driver_x.o) build_driver_x ;;
    preprocess_x.o) build_preprocess_x ;;
    *)
      log "no gen map for $o (lsp_io_x|lsp_x|lsp_diag_x|pipeline_x|lexer_x|ast_gen2|driver_x|preprocess_x)"
      return 3
      ;;
  esac
}

MODE="${1:-}"
case "$MODE" in
  one|try-one)
    if [ "$#" -lt 2 ]; then
      echo "ensure_gen_x_o: usage: one <out.o>" >&2
      exit 2
    fi
    ensure_one_out "$2"
    ;;
  lsp-io|lsp_io|lsp_io_x.o)
    build_lsp_io_x
    ;;
  lsp|lsp_x|lsp_x.o|lsp_gen)
    build_lsp_x
    ;;
  lsp-diag|lsp_diag|lsp_diag_x.o)
    build_lsp_diag_x
    ;;
  pipeline|pipeline_x|pipeline_x.o)
    build_pipeline_x
    ;;
  lexer-x|lexer_x|lexer_x.o)
    build_lexer_x
    ;;
  parser-x|parser_x|parser_x.o)
    build_parser_x "${2:-parser_x.o}"
    ;;
  codegen-x|codegen_x|codegen_x.o)
    build_codegen_x "${2:-codegen_x.o}"
    ;;
  typeck-x|typeck_x|typeck_x.o)
    build_typeck_x "${2:-typeck_x.o}"
    ;;
  ast-gen2|ast_gen2|ast_gen2.o)
    build_ast_gen2
    ;;
  driver-x|driver_x|driver_x.o)
    build_driver_x
    ;;
  preprocess-x|preprocess_x|preprocess_x.o)
    build_preprocess_x
    ;;
  lsp-all|lsp_all)
    build_lsp_io_x
    build_lsp_x
    build_lsp_diag_x
    log "lsp-all OK (lsp_io_x lsp_x lsp_diag_x)"
    ;;
  residual-all|all|gen-residual)
    build_lsp_io_x
    build_lsp_x
    build_lsp_diag_x
    build_pipeline_x
    log "residual-all OK (lsp trio + pipeline_x)"
    ;;
  help|-h|--help)
    sed -n '2,50p' "$0" | sed 's/^# \{0,1\}//'
    exit 0
    ;;
  *)
    echo "ensure_gen_x_o: unknown mode '$MODE' (one|lsp-io|lsp|lsp-diag|pipeline|lexer-x|parser-x|codegen-x|ast-gen2|driver-x|preprocess-x|lsp-all|residual-all)" >&2
    exit 2
    ;;
esac
