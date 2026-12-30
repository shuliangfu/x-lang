#!/bin/sh
# xlang_win_l4_leaf_prep.sh — Windows encoding.o and the string.o weak merge.
#
# The product compiler defines encoding.x as std_encoding_encoding_<fn> and
# calls encoding_encoding_<fn>_c in the same TU. An empty -lib-name is
# dropped on Windows, and gas .set aliases do not satisfy COFF ld -r.
# A jmp stub does. string.o references std_heap_arena64_alloc; the product
# link pulls string.o and not heap.o or mem.o, so those T symbols are
# copied in weak. run-string still links the strong heap.o and mem.o.
#
# Usage (repo root or anywhere):
#   xlang_win_l4_leaf_prep.sh encoding
#   xlang_win_l4_leaf_prep.sh merge
#   xlang_win_l4_leaf_prep.sh all
# XLANG selects the compiler. Default: compiler/xlang_asm, then xlang.
# PLATFORM: WINDOWS — Darwin and Linux keep their own asm leaves.
set -e

MODE="${1:-all}"
case "$MODE" in
  encoding|merge|all) ;;
  *)
    echo "xlang_win_l4_leaf_prep: usage: encoding|merge|all" >&2
    exit 2
    ;;
esac

ROOT="$(CDPATH= cd -- "$(dirname "$0")/../.." && pwd)"
COMP="$ROOT/compiler"
XLANG="${XLANG:-$COMP/xlang_asm}"
case "$XLANG" in
  /*|[A-Za-z]:/*) ;;
  *)
    _xl_dir=$(CDPATH= cd "$(dirname "$XLANG")" && pwd)
    XLANG="$_xl_dir/$(basename "$XLANG")"
    ;;
esac
if [ ! -x "$XLANG" ]; then
  XLANG="$COMP/xlang_asm"
fi
if [ ! -x "$XLANG" ]; then
  XLANG="$COMP/xlang"
fi
[ -x "$XLANG" ] || { echo "xlang_win_l4_leaf_prep: no xlang at $XLANG" >&2; exit 1; }

os_name="$(uname -s 2>/dev/null || echo Unknown)"
case "$os_name" in
  MINGW*|MSYS*|CYGWIN*|Windows_NT*) ;;
  *)
    echo "xlang_win_l4_leaf_prep: Windows only (uname=$os_name)" >&2
    exit 1
    ;;
esac

# Import lookup follows the process cwd. Absolute -L is not enough:
# from compiler/ the same -c opens std/websocket/std/string.x (IMP001).
# step8prep is already at ROOT; ensure is not. PLATFORM: WINDOWS.
cd "$ROOT"

STRING_O="$ROOT/std/string/string.o"
HEAP_O="$ROOT/std/heap/heap.o"
MEM_O="$ROOT/core/mem/mem.o"
ENC_O="$ROOT/std/encoding/encoding.o"

td="$(mktemp -d)"
case "$td" in
  *\\*) td=$(printf '%s\n' "$td" | sed 's|\\|/|g') ;;
esac
trap 'rm -rf "$td"' EXIT INT TERM

# Last field is the symbol. The field before it is the nm type.
# PLATFORM: WINDOWS — COFF nm prints "addr T name" or "T name".
nm_t_names() {
  nm "$1" 2>/dev/null | tr -d '\r' | while IFS= read -r line; do
    [ -n "$line" ] || continue
    _name=${line##* }
    _rest=${line% *}
    _typ=${_rest##* }
    [ "$_typ" = "T" ] || continue
    printf '%s\n' "$_name"
  done
}

nm_has_t() {
  nm "$1" 2>/dev/null | grep -qE " T _?$2\$"
}

nm_u_has() {
  nm -u "$1" 2>/dev/null | grep -qE " $2\$"
}

build_encoding() {
  echo "xlang_win_l4_leaf_prep: encoding.o <- mod.x + encoding.x + jmp"
  if ! "$XLANG" -backend asm -c -L "$ROOT" -o "$td/enc_mod.o" "$ROOT/std/encoding/mod.x" \
      >"$td/enc_mod.log" 2>&1; then
    echo "xlang_win_l4_leaf_prep: mod.x asm -c failed" >&2
    cat "$td/enc_mod.log" >&2
    exit 1
  fi
  if ! "$XLANG" -backend asm -c -L "$ROOT" -o "$td/enc_impl.o" "$ROOT/std/encoding/encoding.x" \
      >"$td/enc_impl.log" 2>&1; then
    echo "xlang_win_l4_leaf_prep: encoding.x asm -c failed" >&2
    cat "$td/enc_impl.log" >&2
    exit 1
  fi
  if [ ! -s "$td/enc_mod.o" ] || [ ! -s "$td/enc_impl.o" ]; then
    echo "xlang_win_l4_leaf_prep: empty encoding TU" >&2
    exit 1
  fi
  if ! nm_has_t "$td/enc_mod.o" "std_encoding_utf8_valid"; then
    echo "xlang_win_l4_leaf_prep: mod.o missing std_encoding_utf8_valid" >&2
    exit 1
  fi
  nm_t_names "$td/enc_impl.o" > "$td/enc_tsyms"
  : > "$td/alias.s"
  while IFS= read -r sym; do
    case "$sym" in
      std_encoding_encoding_*)
        rest=${sym#std_encoding_encoding_}
        printf '.globl encoding_encoding_%s_c\n' "$rest" >> "$td/alias.s"
        printf 'encoding_encoding_%s_c:\n' "$rest" >> "$td/alias.s"
        printf '    jmp %s\n' "$sym" >> "$td/alias.s"
        case "$rest" in
          encoding_*_c)
            printf '.globl %s\n' "$rest" >> "$td/alias.s"
            printf '%s:\n' "$rest" >> "$td/alias.s"
            printf '    jmp %s\n' "$sym" >> "$td/alias.s"
            ;;
        esac
        ;;
    esac
  done < "$td/enc_tsyms"
  if ! grep -q 'encoding_utf8_valid_c:' "$td/alias.s"; then
    echo "xlang_win_l4_leaf_prep: alias.s missing encoding_utf8_valid_c" >&2
    echo "---- impl T (head) ----" >&2
    head -n 20 "$td/enc_tsyms" >&2 || true
    exit 1
  fi
  if ! as -o "$td/alias.o" "$td/alias.s" >"$td/alias.log" 2>&1; then
    echo "xlang_win_l4_leaf_prep: as alias.s failed" >&2
    cat "$td/alias.log" >&2
    exit 1
  fi
  if ! ld -r -o "$td/encoding.o" "$td/enc_mod.o" "$td/enc_impl.o" "$td/alias.o" \
      >"$td/enc_ld.log" 2>&1; then
    echo "xlang_win_l4_leaf_prep: ld -r encoding.o failed" >&2
    cat "$td/enc_ld.log" >&2
    exit 1
  fi
  if ! nm_has_t "$td/encoding.o" "encoding_utf8_valid_c"; then
    echo "xlang_win_l4_leaf_prep: encoding.o missing encoding_utf8_valid_c" >&2
    exit 1
  fi
  _enc_bad="$td/enc_bad_u"
  : > "$_enc_bad"
  nm -u "$td/encoding.o" 2>/dev/null | tr -d '\r' | while IFS= read -r line; do
    [ -n "$line" ] || continue
    _name=${line##* }
    case "$_name" in
      encoding_*)
        printf '%s\n' "$_name"
        ;;
    esac
  done > "$_enc_bad"
  if [ -s "$_enc_bad" ]; then
    echo "xlang_win_l4_leaf_prep: encoding.o still has undefined encoding_*" >&2
    cat "$_enc_bad" >&2
    exit 1
  fi
  cp "$td/encoding.o" "$ENC_O"
  echo "xlang_win_l4_leaf_prep: encoding.o=$(wc -c < "$ENC_O" | tr -d ' ')"
}

build_merge() {
  if [ ! -s "$STRING_O" ]; then
    echo "xlang_win_l4_leaf_prep: missing $STRING_O" >&2
    exit 1
  fi
  if [ ! -s "$HEAP_O" ]; then
    echo "xlang_win_l4_leaf_prep: missing $HEAP_O" >&2
    exit 1
  fi
  echo "xlang_win_l4_leaf_prep: mem.o <- core/mem/mod.x"
  if ! "$XLANG" -backend asm -c -L "$ROOT" -o "$td/mem.o" "$ROOT/core/mem/mod.x" \
      >"$td/mem.log" 2>&1; then
    echo "xlang_win_l4_leaf_prep: mem.x asm -c failed" >&2
    cat "$td/mem.log" >&2
    exit 1
  fi
  if [ ! -s "$td/mem.o" ]; then
    echo "xlang_win_l4_leaf_prep: empty mem.o" >&2
    exit 1
  fi
  if ! nm_has_t "$td/mem.o" "core_mem_mem_copy"; then
    echo "xlang_win_l4_leaf_prep: mem.o missing core_mem_mem_copy" >&2
    nm "$td/mem.o" | head -n 30 >&2 || true
    exit 1
  fi
  nm_t_names "$HEAP_O" > "$td/heap.syms"
  nm_t_names "$td/mem.o" > "$td/mem.syms"
  if [ ! -s "$td/heap.syms" ] || [ ! -s "$td/mem.syms" ]; then
    echo "xlang_win_l4_leaf_prep: empty weaken list" >&2
    exit 1
  fi
  echo "xlang_win_l4_leaf_prep: weak-merge heap.o + mem.o into string.o"
  if ! ld -r -o "$td/string.merged.o" "$STRING_O" "$HEAP_O" >"$td/sm.log" 2>&1; then
    echo "xlang_win_l4_leaf_prep: ld -r string+heap failed" >&2
    cat "$td/sm.log" >&2
    exit 1
  fi
  if ! objcopy --weaken-symbols="$td/heap.syms" "$td/string.merged.o" "$td/string.weak.o" \
      >"$td/sw.log" 2>&1; then
    echo "xlang_win_l4_leaf_prep: objcopy weaken heap failed" >&2
    cat "$td/sw.log" >&2
    exit 1
  fi
  if ! ld -r -o "$td/string.mem.o" "$td/string.weak.o" "$td/mem.o" >"$td/smm.log" 2>&1; then
    echo "xlang_win_l4_leaf_prep: ld -r string+mem failed" >&2
    cat "$td/smm.log" >&2
    exit 1
  fi
  if ! objcopy --weaken-symbols="$td/mem.syms" "$td/string.mem.o" "$td/string.final.o" \
      >"$td/sf.log" 2>&1; then
    echo "xlang_win_l4_leaf_prep: objcopy weaken mem failed" >&2
    cat "$td/sf.log" >&2
    exit 1
  fi
  if ! nm_has_t "$td/string.final.o" "xlang_string_copy_c"; then
    echo "xlang_win_l4_leaf_prep: string.o lost xlang_string_copy_c" >&2
    exit 1
  fi
  if nm_u_has "$td/string.final.o" "std_heap_arena64_alloc"; then
    echo "xlang_win_l4_leaf_prep: string.o still U std_heap_arena64_alloc" >&2
    exit 1
  fi
  if nm_u_has "$td/string.final.o" "core_mem_mem_copy"; then
    echo "xlang_win_l4_leaf_prep: string.o still U core_mem_mem_copy" >&2
    exit 1
  fi
  cp "$td/mem.o" "$MEM_O"
  cp "$td/string.final.o" "$STRING_O"
  echo "xlang_win_l4_leaf_prep: string.o=$(wc -c < "$STRING_O" | tr -d ' ') mem.o=$(wc -c < "$MEM_O" | tr -d ' ')"
}

case "$MODE" in
  encoding) build_encoding ;;
  merge) build_merge ;;
  all)
    build_encoding
    build_merge
    ;;
esac
echo "xlang_win_l4_leaf_prep: OK ($MODE)"
