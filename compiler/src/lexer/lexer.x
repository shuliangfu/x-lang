// Copyright (C) 2026 ShuLiangfu <admin@shuliangfu.com>
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// See implementation.
// See implementation.
// See implementation.
// See implementation.
// See implementation.

// Both imports stay. The const import keeps allow(padding) on Token for
// the installed compiler. The bare import is what the pin egg's library
// typeck uses to resolve Token and TokenKind.
// PLATFORM: SHARED.
const token = import("token");
import token;

/* See implementation. */

/**
 * Copy a Token and replace only kind.
 *
 * The pinned stage0 egg segfaults in glue_type_size_simple when codegen
 * emits an imported enum field store (assigning Token.kind).
 * Kind is written only inside this struct literal. Callers that used to
 * store kind go through here so line, col, and the ident payload stay.
 *
 * @param t Token — source value; not modified
 * @param k TokenKind — kind stored in the returned copy
 * @return Token — same payload as t, with kind replaced by k
 * PLATFORM: SHARED — pin egg emits this module. The installed compiler
 * still fails earlier, on a function that returns Lexer by value.
 */
// Structs and memcpy must be declared before the first function.
// The product compiler rejects a later memcpy (XT001 check_block) when
// lexer_tok_with_kind is typechecked before these declarations.
// PLATFORM: SHARED. WINDOWS is where that order failed.
export extern function cfg_eval_expr_c(start: *u8, len: i32): i32;


/** See implementation for details. */
allow(padding) struct Lexer {
  pos: usize;
  line: i32;
  col: i32;
}

/** See implementation for details. */
/** See implementation for details. */
allow(padding) struct LexerResult {
  next_lex: Lexer;
  tok: Token;
  token_start: usize;
}

/**
 * Fat source view. Same two words as SliceU8 / xlang_slice_uint8_t:
 * data pointer, then byte length. The linked body returns this as a
 * named 16-byte struct. On Windows x64 that return uses a hidden
 * pointer in rcx (w1545). A u8[] declaration made the caller put the
 * source pointer in rcx, so the callee wrote the header over the
 * first 16 source bytes.
 * PLATFORM: SHARED layout. WINDOWS is why the extern is not a slice.
 */
allow(padding) struct LexerBuf {
  data: *u8;
  length: usize;
}

/** Copy bytes. Token stores use 48; LexerBuf uses 16. */
export extern "C" function memcpy(dst: *u8, src: *u8, n: usize): *u8;
export extern "C" function lexer_src_park(data: *u8, len: i32): void;
export extern "C" function lexer_src_data_store(out: *u8): void;
export extern "C" function lexer_src_len_store(out: *u8): void;

// PLATFORM: SHARED — whole token is written through t. Kind is set only in the literal.
function lexer_tok_with_kind(t: *Token, k: TokenKind): void {
  if (t == 0) { return; }
  // Win tip PE: field assign `t.col = …` typecks as i32 not void (XT001).
  let line0: i32 = t.line;
  let col0: i32 = t.col;
  let iv: i64 = t.int_val;
  let fv: f64 = t.float_val;
  let id: *u8 = t.ident;
  let il: i32 = t.ident_len;
  let nxt: Token = {
    kind: k,
    line: line0,
    col: col0,
    int_val: iv,
    float_val: fv,
    ident: id,
    ident_len: il
  };
  unsafe {
    memcpy((t as *u8), (&nxt as *u8), (48 as usize));
  }
}

/**
 * Copy one Token image (48 bytes) onto dst.
 *
 * Layout, matching the product store: kind@0, line@4, col@8, int_val@16,
 * float_val@24, ident@32, ident_len@40, size 48. ident_len is the span
 * the parser accepts (1..255). A struct assignment (`*dst = src` or
 * `out.tok = t`) on the Windows bootstrap compiler keeps only the first
 * 8 bytes, so kind and line move and ident_len stays 0. The name check
 * then fails, the function is skipped, and the module stays at
 * num_funcs == 0.
 *
 * Field-by-field stores fault the pin egg. This copies the same 48-byte
 * image a correct struct assignment writes. The pointer is not retained.
 *
 * A caller that passes the address of a block-local Token together with
 * an outer *Token must wrap the call in unsafe. Bootstrap typeck rejects
 * that pair outside unsafe (T001 stack escape). write_tok_into takes
 * *Token. Each caller passes the address of a block-local Token beside
 * *LexerResult, so the call sits in unsafe. The pointer is not stored.
 *
 * @param dst *Token — destination token; caller does not pass null
 * @param src *Token — source image; caller does not pass null
 * @return void
 * PLATFORM: SHARED. WINDOWS is where the 8-byte assign was measured.
 */
function lexer_store_token(dst: *Token, src: *Token): void {
  unsafe {
    memcpy((dst as *u8), (src as *u8), (48 as usize));
  }
}

/**
 * Cross-TU constructor. Return type is LexerBuf so the Windows caller
 * passes the hidden return pointer. Negative len is clamped by the body.
 * @param data *u8 — first byte; null only when the length is 0
 * @param len i32 — byte count
 * @return LexerBuf — {data, length}
 * PLATFORM: SHARED symbol; WINDOWS return is the w1545 hidden pointer.
 */
export extern function lexer_parser_slice_from_buf(data: *u8, len: i32): LexerBuf;

/**
 * u8[] view of [data, data+len) for the rest of this file.
 * The extern returns a named struct (Windows hidden pointer). A slice
 * return from this function stays in rax:rdx, and this file's callers
 * are compiled with that same convention. The 16-byte copy is the
 * layout match proved by {pointer, length}, not a second constructor.
 * @param data *u8 — first byte; null only when the length is 0
 * @param len i32 — byte count; negative becomes an empty view
 * @return u8[] — fat pointer the lexer indexes
 * PLATFORM: SHARED
 */
export function lexer_slice_from_raw(data: *u8, len: i32): u8[] {
  let b: LexerBuf = LexerBuf { data: (0 as *u8), length: (0 as usize) };
  let sl: u8[] = [];
  unsafe {
    b = lexer_parser_slice_from_buf(data, len);
    memcpy((&sl as *u8), (&b as *u8), (16 as usize));
  }
  return sl;
}

/**
 * Fixed-message diagnostic sink for hard lexer errors (no va_list).
 * PLATFORM: SHARED — same surface as pipeline/preprocess diags.
 * @param file *u8 — path or null (uses diag context when null)
 * @param line i32 — 1-based source line of the diagnostic caret
 * @param col i32 — 1-based source column of the diagnostic caret
 * @param kind *u8 — NUL kind string (e.g. "lexer error")
 * @param code *u8 — NUL code string (e.g. "L001")
 * @param msg *u8 — NUL primary message
 * @param detail *u8 — optional detail or null
 * @return void
 */
export extern "C" function diag_report_with_code(
  file: *u8, line: i32, col: i32, kind: *u8, code: *u8, msg: *u8, detail: *u8): void;

/** libc abort. Body of the weak xlang_panic_ below. PLATFORM: SHARED. */
export extern "C" function abort(): void;

/**
 * Panic target for x86_64 asm bounds checks (call xlang_panic_(1, code)).
 * arm64 does not emit those calls. Linux and Windows g05 links have no strong
 * xlang_panic_ (runtime_panic.o is the user-program twin), so this object
 * carries one. build_lexer_x weakens it; Darwin's strong runtime_panic.o wins.
 * @param has_msg i32 — 1 when msg_val carries a code
 * @param msg_val isize — panic code (1 = index out of bounds)
 * @return void — does not return
 * PLATFORM: SHARED
 */
#[no_mangle]
export function xlang_panic_(has_msg: i32, msg_val: isize): void {
  unsafe {
    abort();
  }
}

/**
 * wave269 Cap residual: sticky unclosed block-comment state for the current parse.
 * Set when skip_whitespace hits EOF with nesting depth > 0; cleared by
 * lexer_unclosed_block_comment_reset at each product parse entry.
 * PLATFORM: SHARED — language lexical contract.
 */
let g_lexer_unclosed_bc: i32 = 0;
let g_lexer_unclosed_line: i32 = 0;
let g_lexer_unclosed_col: i32 = 0;
let g_lexer_unclosed_reported: i32 = 0;

/**
 * wave271 Cap residual: sticky unclosed string-literal state for the current parse.
 * Set when string lex hits EOF without a closing double-quote; cleared by
 * lexer_unclosed_string_reset at each product parse entry.
 * Prior behavior returned TOKEN_EOF silently → empty module / BLD001 or soft P001.
 * PLATFORM: SHARED — language lexical contract.
 */
let g_lexer_unclosed_str: i32 = 0;
let g_lexer_unclosed_str_line: i32 = 0;
let g_lexer_unclosed_str_col: i32 = 0;
let g_lexer_unclosed_str_reported: i32 = 0;

/**
 * wave272 Cap residual: sticky illegal/unknown character state for the current parse.
 * Set when punct fallthrough sees a byte that is not a known operator/punct introducer
 * (e.g. `$`, bare `'`, backticks). Prior behavior returned TOKEN_EOF silently after
 * advancing past the byte → soft P001 "no functions" / empty module / BLD001.
 * Cleared by lexer_illegal_char_reset at each product parse entry.
 * PLATFORM: SHARED — language lexical contract.
 */
let g_lexer_illegal_ch: i32 = 0;
let g_lexer_illegal_ch_line: i32 = 0;
let g_lexer_illegal_ch_col: i32 = 0;
let g_lexer_illegal_ch_reported: i32 = 0;

/**
 * wave273 Cap residual: sticky incomplete hex-literal state for the current parse.
 * Set when `0x`/`0X` is followed by zero hex digits (e.g. `0x;`, `0xGG` after the prefix).
 * Prior behavior emitted TOKEN_INT(0) silently → wrong program (`return 0x;` run=0) or soft
 * P001 "no functions" when a following non-hex letter derailed parse and dropped the function.
 * Cleared by lexer_incomplete_hex_reset at each product parse entry.
 * PLATFORM: SHARED — language lexical contract.
 */
let g_lexer_incomplete_hex: i32 = 0;
let g_lexer_incomplete_hex_line: i32 = 0;
let g_lexer_incomplete_hex_col: i32 = 0;
let g_lexer_incomplete_hex_reported: i32 = 0;

/**
 * wave274 Cap residual: sticky incomplete float-exponent state for the current parse.
 * Set when a float exponent introducer `e`/`E` (optionally followed by `+`/`-`) has zero
 * decimal digits (e.g. `1e`, `1e+`, `1.5e-`, `2E`). Prior behavior treated missing digits as
 * exp=0 → silent TOKEN_FLOAT (e.g. `return (1e) as i32` ran as 1).
 * Cleared by lexer_incomplete_exp_reset at each product parse entry.
 * PLATFORM: SHARED — language lexical contract.
 */
let g_lexer_incomplete_exp: i32 = 0;
let g_lexer_incomplete_exp_line: i32 = 0;
let g_lexer_incomplete_exp_col: i32 = 0;
let g_lexer_incomplete_exp_reported: i32 = 0;

/**
 * wave276 Cap residual: sticky incomplete binary-literal state for the current parse.
 * Set when `0b`/`0B` is followed by zero binary digits (e.g. `0b;`, `0b2` after the prefix).
 * Prior behavior lexed INT(0)+IDENT → soft XP003 parse-skip / no hard L00x.
 * Cleared by lexer_incomplete_bin_reset at each product parse entry.
 * PLATFORM: SHARED — language lexical contract.
 */
let g_lexer_incomplete_bin: i32 = 0;
let g_lexer_incomplete_bin_line: i32 = 0;
let g_lexer_incomplete_bin_col: i32 = 0;
let g_lexer_incomplete_bin_reported: i32 = 0;

/**
 * wave276 Cap residual: sticky incomplete octal-literal state for the current parse.
 * Set when `0o`/`0O` is followed by zero octal digits (e.g. `0o;`, `0o9` after the prefix).
 * Prior behavior lexed INT(0)+IDENT → soft XP003 parse-skip / no hard L00x.
 * Cleared by lexer_incomplete_oct_reset at each product parse entry.
 * PLATFORM: SHARED — language lexical contract.
 */
let g_lexer_incomplete_oct: i32 = 0;
let g_lexer_incomplete_oct_line: i32 = 0;
let g_lexer_incomplete_oct_col: i32 = 0;
let g_lexer_incomplete_oct_reported: i32 = 0;

/**
 * wave278 Cap residual: sticky invalid digit-separator state for the current parse.
 * Set when `_` appears in a numeric literal without a following valid radix digit
 * (trailing `_`, consecutive `__`, or `_` before a non-digit). Cleared by
 * lexer_invalid_digit_sep_reset at each product parse entry.
 * PLATFORM: SHARED
 */
let g_lexer_invalid_digit_sep: i32 = 0;
let g_lexer_invalid_digit_sep_line: i32 = 0;
let g_lexer_invalid_digit_sep_col: i32 = 0;
let g_lexer_invalid_digit_sep_reported: i32 = 0;

/**
 * wave279 Cap residual: sticky invalid/unsupported type-suffix state for the current parse.
 * Set when a complete numeric literal (INT/FLOAT, any radix) is immediately followed by
 * an alphabetic character (`42u32`, `0x2Ai64`, `1.5f32`, `42foo`). Language surface has
 * no C/Rust-style type suffixes — use context coerce or `as T`. Prior soft residual:
 * INT+IDENT → XP003 parse-skip. Cleared by lexer_invalid_type_suffix_reset at each entry.
 * PLATFORM: SHARED
 */
let g_lexer_invalid_type_suffix: i32 = 0;
let g_lexer_invalid_type_suffix_line: i32 = 0;
let g_lexer_invalid_type_suffix_col: i32 = 0;
let g_lexer_invalid_type_suffix_reported: i32 = 0;

/**
 * wave281 Cap residual: sticky invalid string-escape state for the current parse.
 * Set when a string escape is not one of the product set `\n \t \r \0 \\ \" \xHH`
 * (e.g. `\q`, incomplete `\x` / `\xG`). Prior: lexer blindly skipped `\`+next and
 * parser decode silently kept the second byte → wrong AST / silent green.
 * Cleared by lexer_invalid_escape_reset at each product parse entry.
 * PLATFORM: SHARED — language lexical contract.
 */
let g_lexer_invalid_escape: i32 = 0;
let g_lexer_invalid_escape_line: i32 = 0;
let g_lexer_invalid_escape_col: i32 = 0;
let g_lexer_invalid_escape_reported: i32 = 0;

/**
 * wave283 Cap residual: sticky string-literal capacity overflow for the current parse.
 * EXPR_STRING_LIT stores semantic bytes in Expr.var_name (first 127) plus
 * int_val-chained overflow chunks (cap 4095). Identifier name slots stay 127
 * (4.2.8 leave-off). Prior soft residual: decode loops clamped / stopped at
 * wi<63 and silently truncated. Set when a decode write would exceed 4095
 * semantic bytes; product parse must hard-fail.
 * Cleared by lexer_string_lit_overflow_reset at each product parse entry.
 * PLATFORM: SHARED — STRING_LIT overflow complete; ident layout raise leave-off.
 */
let g_lexer_string_lit_overflow: i32 = 0;
let g_lexer_string_lit_overflow_line: i32 = 0;
let g_lexer_string_lit_overflow_col: i32 = 0;
let g_lexer_string_lit_overflow_reported: i32 = 0;

/**
 * wave284 Cap residual: sticky identifier/name capacity overflow for the current parse.
 * AST name slots (Func.name, LetDecl.name, Expr.var_name for vars, field/method names)
 * are fixed `name[256]` with content cap 255 (primary_slice and name64 copies).
 * Prior soft residual: idents longer than 63 were TOKEN_IDENT with full span, then
 * silent clamp to 63 / XP003 / typeck mismatch without a hard L0xx → wrong or opaque fail.
 * Set when a non-keyword ident span length exceeds 63; product parse must hard-fail.
 * Cleared by lexer_ident_too_long_reset at each product parse entry.
 * PLATFORM: SHARED — layout raise is leave-off; this leaf only honest-fails.
 */
let g_lexer_ident_too_long: i32 = 0;
let g_lexer_ident_too_long_line: i32 = 0;
let g_lexer_ident_too_long_col: i32 = 0;
let g_lexer_ident_too_long_reported: i32 = 0;

/**
 * Last counted identifier cursor for one source buffer.
 *
 * The by-value Lexer line word inside lexer_next_body_into is a pointer
 * high half on Windows, so the span cannot read l.line. Counting every
 * identifier from byte 0 walks the file once per identifier. These words
 * remember the last cursor this lexer counted. The next identifier counts
 * only the gap after that cursor. A parser that lexes the same identifier
 * again asks for its first byte, which is behind the cached end. That
 * repeat reuses the line and column saved at the start. Any other backward
 * pos, or a new buffer, counts from byte 0 once.
 * PLATFORM: SHARED. WINDOWS is where the smashed line word was measured.
 */
let g_lexer_span_ptr: usize = 0;
let g_lexer_span_len: usize = 0;
let g_lexer_span_pos: usize = 0;
let g_lexer_span_line: i32 = 1;
let g_lexer_span_col: i32 = 1;
let g_lexer_span_start: usize = 0;
let g_lexer_span_start_line: i32 = 1;
let g_lexer_span_start_col: i32 = 1;
let g_lexer_span_start_valid: i32 = 0;


/**
 * Clear unclosed block-comment sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED
 */
export function lexer_unclosed_block_comment_reset(): void {
  g_lexer_unclosed_bc = 0;
  g_lexer_unclosed_line = 0;
  g_lexer_unclosed_col = 0;
  g_lexer_unclosed_reported = 0;
}

/**
 * Whether the last skip saw an unclosed block comment (EOF with depth > 0).
 * @return i32 — 1 if pending hard fail, else 0
 * PLATFORM: SHARED
 */
export function lexer_unclosed_block_comment_pending(): i32 {
  return g_lexer_unclosed_bc;
}

/**
 * Clear unclosed string sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED
 */
export function lexer_unclosed_string_reset(): void {
  g_lexer_unclosed_str = 0;
  g_lexer_unclosed_str_line = 0;
  g_lexer_unclosed_str_col = 0;
  g_lexer_unclosed_str_reported = 0;
}

/**
 * Whether string lex hit EOF without a closing double-quote.
 * @return i32 — 1 if pending hard fail, else 0
 * PLATFORM: SHARED
 */
export function lexer_unclosed_string_pending(): i32 {
  return g_lexer_unclosed_str;
}

/**
 * Clear illegal-character sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED
 */
export function lexer_illegal_char_reset(): void {
  g_lexer_illegal_ch = 0;
  g_lexer_illegal_ch_line = 0;
  g_lexer_illegal_ch_col = 0;
  g_lexer_illegal_ch_reported = 0;
}

/**
 * Whether lex hit a byte that is not a recognized token introducer.
 * @return i32 — 1 if pending hard fail, else 0
 * PLATFORM: SHARED
 */
export function lexer_illegal_char_pending(): i32 {
  return g_lexer_illegal_ch;
}

/**
 * Clear incomplete-hex sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED
 */
export function lexer_incomplete_hex_reset(): void {
  g_lexer_incomplete_hex = 0;
  g_lexer_incomplete_hex_line = 0;
  g_lexer_incomplete_hex_col = 0;
  g_lexer_incomplete_hex_reported = 0;
}

/**
 * Whether lex saw `0x`/`0X` with zero following hex digits.
 * @return i32 — 1 if pending hard fail, else 0
 * PLATFORM: SHARED
 */
export function lexer_incomplete_hex_pending(): i32 {
  return g_lexer_incomplete_hex;
}

/**
 * Clear incomplete-float-exponent sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED
 */
export function lexer_incomplete_exp_reset(): void {
  g_lexer_incomplete_exp = 0;
  g_lexer_incomplete_exp_line = 0;
  g_lexer_incomplete_exp_col = 0;
  g_lexer_incomplete_exp_reported = 0;
}

/**
 * Whether lex saw `e`/`E` (optional sign) with zero following exponent digits.
 * @return i32 — 1 if pending hard fail, else 0
 * PLATFORM: SHARED
 */
export function lexer_incomplete_exp_pending(): i32 {
  return g_lexer_incomplete_exp;
}

/**
 * Clear incomplete-binary sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED
 */
export function lexer_incomplete_bin_reset(): void {
  g_lexer_incomplete_bin = 0;
  g_lexer_incomplete_bin_line = 0;
  g_lexer_incomplete_bin_col = 0;
  g_lexer_incomplete_bin_reported = 0;
}

/**
 * Whether lex saw `0b`/`0B` with zero following binary digits.
 * @return i32 — 1 if pending hard fail, else 0
 * PLATFORM: SHARED
 */
export function lexer_incomplete_bin_pending(): i32 {
  return g_lexer_incomplete_bin;
}

/**
 * Clear incomplete-octal sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED
 */
export function lexer_incomplete_oct_reset(): void {
  g_lexer_incomplete_oct = 0;
  g_lexer_incomplete_oct_line = 0;
  g_lexer_incomplete_oct_col = 0;
  g_lexer_incomplete_oct_reported = 0;
}

/**
 * Whether lex saw `0o`/`0O` with zero following octal digits.
 * @return i32 — 1 if pending hard fail, else 0
 * PLATFORM: SHARED
 */
export function lexer_incomplete_oct_pending(): i32 {
  return g_lexer_incomplete_oct;
}

/**
 * Clear invalid-digit-separator sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED — wave278 Cap residual pure
 */
export function lexer_invalid_digit_sep_reset(): void {
  g_lexer_invalid_digit_sep = 0;
  g_lexer_invalid_digit_sep_line = 0;
  g_lexer_invalid_digit_sep_col = 0;
  g_lexer_invalid_digit_sep_reported = 0;
}

/**
 * Non-zero if lexer saw an invalid numeric digit separator (`_`) this parse.
 * @return i32 — 1 when sticky L008 pending, else 0
 * PLATFORM: SHARED — wave278 Cap residual pure
 */
export function lexer_invalid_digit_sep_pending(): i32 {
  return g_lexer_invalid_digit_sep;
}

/**
 * Clear invalid-type-suffix sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED — wave279 Cap residual pure
 */
export function lexer_invalid_type_suffix_reset(): void {
  g_lexer_invalid_type_suffix = 0;
  g_lexer_invalid_type_suffix_line = 0;
  g_lexer_invalid_type_suffix_col = 0;
  g_lexer_invalid_type_suffix_reported = 0;
}

/**
 * Non-zero if lexer saw an alphabetic type suffix glued to a numeric literal this parse.
 * @return i32 — 1 when sticky L009 pending, else 0
 * PLATFORM: SHARED — wave279 Cap residual pure
 */
export function lexer_invalid_type_suffix_pending(): i32 {
  return g_lexer_invalid_type_suffix;
}

/**
 * Clear invalid string-escape sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED — wave281 Cap residual pure
 */
export function lexer_invalid_escape_reset(): void {
  g_lexer_invalid_escape = 0;
  g_lexer_invalid_escape_line = 0;
  g_lexer_invalid_escape_col = 0;
  g_lexer_invalid_escape_reported = 0;
}

/**
 * Non-zero if lexer saw an invalid/incomplete string escape this parse.
 * @return i32 — 1 when sticky L010 pending, else 0
 * PLATFORM: SHARED — wave281 Cap residual pure
 */
export function lexer_invalid_escape_pending(): i32 {
  return g_lexer_invalid_escape;
}

/**
 * Clear string-literal capacity-overflow sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED
 */
export function lexer_string_lit_overflow_reset(): void {
  g_lexer_string_lit_overflow = 0;
  g_lexer_string_lit_overflow_line = 0;
  g_lexer_string_lit_overflow_col = 0;
  g_lexer_string_lit_overflow_reported = 0;
}

/**
 * Whether a string-literal decode would exceed Expr.var_name capacity (127 bytes).
 * @return i32 — 1 when sticky L011 pending, else 0
 * PLATFORM: SHARED
 */
export function lexer_string_lit_overflow_pending(): i32 {
  return g_lexer_string_lit_overflow;
}

/**
 * Clear identifier-too-long sticky state (call once per parse entry).
 * @return void
 * PLATFORM: SHARED — wave284 Cap residual pure
 */
export function lexer_ident_too_long_reset(): void {
  g_lexer_ident_too_long = 0;
  g_lexer_ident_too_long_line = 0;
  g_lexer_ident_too_long_col = 0;
  g_lexer_ident_too_long_reported = 0;
}

/**
 * Whether a non-keyword identifier span exceeds AST name capacity (127 bytes).
 * @return i32 — 1 when sticky L012 pending, else 0
 * PLATFORM: SHARED — wave284 Cap residual pure
 */
export function lexer_ident_too_long_pending(): i32 {
  return g_lexer_ident_too_long;
}

/**
 * Record and report L001 once for an unclosed nested block comment at EOF.
 * @param line i32 — 1-based line of the outermost opening slash-star
 * @param col i32 — 1-based column of the outermost opening slash-star
 * @return void
 * PLATFORM: SHARED — stack byte lits only (no va_list); dual-host product matrix.
 */
function lexer_note_unclosed_block_comment(line: i32, col: i32): void {
  if (g_lexer_unclosed_bc == 0) {
    g_lexer_unclosed_bc = 1;
    g_lexer_unclosed_line = line;
    g_lexer_unclosed_col = col;
  }
  if (g_lexer_unclosed_reported != 0) {
    return;
  }
  g_lexer_unclosed_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L001"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 48;
  code[3] = 49;
  code[4] = 0;
  // msg = "unclosed block comment"
  let msg: u8[32] = [];
  msg[0] = 117;
  msg[1] = 110;
  msg[2] = 99;
  msg[3] = 108;
  msg[4] = 111;
  msg[5] = 115;
  msg[6] = 101;
  msg[7] = 100;
  msg[8] = 32;
  msg[9] = 98;
  msg[10] = 108;
  msg[11] = 111;
  msg[12] = 99;
  msg[13] = 107;
  msg[14] = 32;
  msg[15] = 99;
  msg[16] = 111;
  msg[17] = 109;
  msg[18] = 109;
  msg[19] = 101;
  msg[20] = 110;
  msg[21] = 116;
  msg[22] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_unclosed_line,
      g_lexer_unclosed_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}

/**
 * Record and report L002 once for an unclosed double-quoted string at EOF.
 * @param line i32 — 1-based line of the opening double-quote
 * @param col i32 — 1-based column of the opening double-quote
 * @return void
 * PLATFORM: SHARED — stack byte lits only (no va_list); dual-host product matrix.
 */
function lexer_note_unclosed_string(line: i32, col: i32): void {
  if (g_lexer_unclosed_str == 0) {
    g_lexer_unclosed_str = 1;
    g_lexer_unclosed_str_line = line;
    g_lexer_unclosed_str_col = col;
  }
  if (g_lexer_unclosed_str_reported != 0) {
    return;
  }
  g_lexer_unclosed_str_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L002"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 48;
  code[3] = 50;
  code[4] = 0;
  // msg = "unclosed string literal"
  let msg: u8[32] = [];
  msg[0] = 117;
  msg[1] = 110;
  msg[2] = 99;
  msg[3] = 108;
  msg[4] = 111;
  msg[5] = 115;
  msg[6] = 101;
  msg[7] = 100;
  msg[8] = 32;
  msg[9] = 115;
  msg[10] = 116;
  msg[11] = 114;
  msg[12] = 105;
  msg[13] = 110;
  msg[14] = 103;
  msg[15] = 32;
  msg[16] = 108;
  msg[17] = 105;
  msg[18] = 116;
  msg[19] = 101;
  msg[20] = 114;
  msg[21] = 97;
  msg[22] = 108;
  msg[23] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_unclosed_str_line,
      g_lexer_unclosed_str_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}

/**
 * Record and report L003 once for an illegal/unknown source byte.
 * @param line i32 — 1-based line of the illegal byte
 * @param col i32 — 1-based column of the illegal byte
 * @return void
 * PLATFORM: SHARED — stack byte lits only (no va_list); dual-host product matrix.
 */
function lexer_note_illegal_char(line: i32, col: i32): void {
  if (g_lexer_illegal_ch == 0) {
    g_lexer_illegal_ch = 1;
    g_lexer_illegal_ch_line = line;
    g_lexer_illegal_ch_col = col;
  }
  if (g_lexer_illegal_ch_reported != 0) {
    return;
  }
  g_lexer_illegal_ch_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L003"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 48;
  code[3] = 51;
  code[4] = 0;
  // msg = "illegal character"
  let msg: u8[32] = [];
  msg[0] = 105;
  msg[1] = 108;
  msg[2] = 108;
  msg[3] = 101;
  msg[4] = 103;
  msg[5] = 97;
  msg[6] = 108;
  msg[7] = 32;
  msg[8] = 99;
  msg[9] = 104;
  msg[10] = 97;
  msg[11] = 114;
  msg[12] = 97;
  msg[13] = 99;
  msg[14] = 116;
  msg[15] = 101;
  msg[16] = 114;
  msg[17] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_illegal_ch_line,
      g_lexer_illegal_ch_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}

/**
 * Record and report L004 once for an incomplete hex literal (`0x` / `0X` with no digits).
 * @param line i32 — 1-based line of the leading `0`
 * @param col i32 — 1-based column of the leading `0`
 * @return void
 * PLATFORM: SHARED — stack byte lits only (no va_list); dual-host product matrix.
 */
function lexer_note_incomplete_hex(line: i32, col: i32): void {
  if (g_lexer_incomplete_hex == 0) {
    g_lexer_incomplete_hex = 1;
    g_lexer_incomplete_hex_line = line;
    g_lexer_incomplete_hex_col = col;
  }
  if (g_lexer_incomplete_hex_reported != 0) {
    return;
  }
  g_lexer_incomplete_hex_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L004"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 48;
  code[3] = 52;
  code[4] = 0;
  // msg = "incomplete hex literal"
  let msg: u8[32] = [];
  msg[0] = 105;
  msg[1] = 110;
  msg[2] = 99;
  msg[3] = 111;
  msg[4] = 109;
  msg[5] = 112;
  msg[6] = 108;
  msg[7] = 101;
  msg[8] = 116;
  msg[9] = 101;
  msg[10] = 32;
  msg[11] = 104;
  msg[12] = 101;
  msg[13] = 120;
  msg[14] = 32;
  msg[15] = 108;
  msg[16] = 105;
  msg[17] = 116;
  msg[18] = 101;
  msg[19] = 114;
  msg[20] = 97;
  msg[21] = 108;
  msg[22] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_incomplete_hex_line,
      g_lexer_incomplete_hex_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}

/**
 * Record and report L005 once for an incomplete float exponent (`e`/`E` with no digits).
 * @param line i32 — 1-based line of the `e`/`E` introducer
 * @param col i32 — 1-based column of the `e`/`E` introducer
 * @return void
 * PLATFORM: SHARED — stack byte lits only (no va_list); dual-host product matrix.
 */
function lexer_note_incomplete_exp(line: i32, col: i32): void {
  if (g_lexer_incomplete_exp == 0) {
    g_lexer_incomplete_exp = 1;
    g_lexer_incomplete_exp_line = line;
    g_lexer_incomplete_exp_col = col;
  }
  if (g_lexer_incomplete_exp_reported != 0) {
    return;
  }
  g_lexer_incomplete_exp_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L005"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 48;
  code[3] = 53;
  code[4] = 0;
  // msg = "incomplete float exponent"
  let msg: u8[32] = [];
  msg[0] = 105;
  msg[1] = 110;
  msg[2] = 99;
  msg[3] = 111;
  msg[4] = 109;
  msg[5] = 112;
  msg[6] = 108;
  msg[7] = 101;
  msg[8] = 116;
  msg[9] = 101;
  msg[10] = 32;
  msg[11] = 102;
  msg[12] = 108;
  msg[13] = 111;
  msg[14] = 97;
  msg[15] = 116;
  msg[16] = 32;
  msg[17] = 101;
  msg[18] = 120;
  msg[19] = 112;
  msg[20] = 111;
  msg[21] = 110;
  msg[22] = 101;
  msg[23] = 110;
  msg[24] = 116;
  msg[25] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_incomplete_exp_line,
      g_lexer_incomplete_exp_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}

/**
 * Record and report L006 once for an incomplete binary literal (`0b` / `0B` with no digits).
 * @param line i32 — 1-based line of the leading `0`
 * @param col i32 — 1-based column of the leading `0`
 * @return void
 * PLATFORM: SHARED — stack byte lits only (no va_list); dual-host product matrix.
 */
function lexer_note_incomplete_bin(line: i32, col: i32): void {
  if (g_lexer_incomplete_bin == 0) {
    g_lexer_incomplete_bin = 1;
    g_lexer_incomplete_bin_line = line;
    g_lexer_incomplete_bin_col = col;
  }
  if (g_lexer_incomplete_bin_reported != 0) {
    return;
  }
  g_lexer_incomplete_bin_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L006"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 48;
  code[3] = 54;
  code[4] = 0;
  // msg = "incomplete binary literal"
  let msg: u8[32] = [];
  msg[0] = 105;
  msg[1] = 110;
  msg[2] = 99;
  msg[3] = 111;
  msg[4] = 109;
  msg[5] = 112;
  msg[6] = 108;
  msg[7] = 101;
  msg[8] = 116;
  msg[9] = 101;
  msg[10] = 32;
  msg[11] = 98;
  msg[12] = 105;
  msg[13] = 110;
  msg[14] = 97;
  msg[15] = 114;
  msg[16] = 121;
  msg[17] = 32;
  msg[18] = 108;
  msg[19] = 105;
  msg[20] = 116;
  msg[21] = 101;
  msg[22] = 114;
  msg[23] = 97;
  msg[24] = 108;
  msg[25] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_incomplete_bin_line,
      g_lexer_incomplete_bin_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}

/**
 * Record and report L007 once for an incomplete octal literal (`0o` / `0O` with no digits).
 * @param line i32 — 1-based line of the leading `0`
 * @param col i32 — 1-based column of the leading `0`
 * @return void
 * PLATFORM: SHARED — stack byte lits only (no va_list); dual-host product matrix.
 */
function lexer_note_incomplete_oct(line: i32, col: i32): void {
  if (g_lexer_incomplete_oct == 0) {
    g_lexer_incomplete_oct = 1;
    g_lexer_incomplete_oct_line = line;
    g_lexer_incomplete_oct_col = col;
  }
  if (g_lexer_incomplete_oct_reported != 0) {
    return;
  }
  g_lexer_incomplete_oct_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L007"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 48;
  code[3] = 55;
  code[4] = 0;
  // msg = "incomplete octal literal"
  let msg: u8[32] = [];
  msg[0] = 105;
  msg[1] = 110;
  msg[2] = 99;
  msg[3] = 111;
  msg[4] = 109;
  msg[5] = 112;
  msg[6] = 108;
  msg[7] = 101;
  msg[8] = 116;
  msg[9] = 101;
  msg[10] = 32;
  msg[11] = 111;
  msg[12] = 99;
  msg[13] = 116;
  msg[14] = 97;
  msg[15] = 108;
  msg[16] = 32;
  msg[17] = 108;
  msg[18] = 105;
  msg[19] = 116;
  msg[20] = 101;
  msg[21] = 114;
  msg[22] = 97;
  msg[23] = 108;
  msg[24] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_incomplete_oct_line,
      g_lexer_incomplete_oct_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}


/**
 * Record and report L008 once for an invalid numeric digit separator.
 * Covers trailing `_` (`42_`), consecutive `__` (`1__000`), and `_` not followed
 * by a valid radix digit inside INT/FLOAT digit loops.
 * Prior soft residual: INT+IDENT → XP003 parse-skip.
 * @param line i32 — 1-based line of the invalid `_`
 * @param col i32 — 1-based column of the invalid `_`
 * @return void
 * PLATFORM: SHARED — stack byte lits only (no va_list); dual-host product matrix.
 */
function lexer_note_invalid_digit_sep(line: i32, col: i32): void {
  if (g_lexer_invalid_digit_sep == 0) {
    g_lexer_invalid_digit_sep = 1;
    g_lexer_invalid_digit_sep_line = line;
    g_lexer_invalid_digit_sep_col = col;
  }
  if (g_lexer_invalid_digit_sep_reported != 0) {
    return;
  }
  g_lexer_invalid_digit_sep_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L008"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 48;
  code[3] = 56;
  code[4] = 0;
  // msg = "invalid digit separator"
  let msg: u8[32] = [];
  msg[0] = 105;
  msg[1] = 110;
  msg[2] = 118;
  msg[3] = 97;
  msg[4] = 108;
  msg[5] = 105;
  msg[6] = 100;
  msg[7] = 32;
  msg[8] = 100;
  msg[9] = 105;
  msg[10] = 103;
  msg[11] = 105;
  msg[12] = 116;
  msg[13] = 32;
  msg[14] = 115;
  msg[15] = 101;
  msg[16] = 112;
  msg[17] = 97;
  msg[18] = 114;
  msg[19] = 97;
  msg[20] = 116;
  msg[21] = 111;
  msg[22] = 114;
  msg[23] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_invalid_digit_sep_line,
      g_lexer_invalid_digit_sep_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}

/**
 * Record and report L009 once for an unsupported type suffix glued to a numeric literal.
 * Covers `42u32`, `0x2Ai64`, `1.5f32`, and arbitrary `42foo` after a complete INT/FLOAT.
 * Language has no type suffixes (use `as T` or context coerce). Prior soft residual:
 * INT+IDENT → XP003 parse-skip.
 * @param line i32 — 1-based line of the first alphabetic suffix character
 * @param col i32 — 1-based column of the first alphabetic suffix character
 * @return void
 * PLATFORM: SHARED — stack byte lits only (no va_list); dual-host product matrix.
 */
function lexer_note_invalid_type_suffix(line: i32, col: i32): void {
  if (g_lexer_invalid_type_suffix == 0) {
    g_lexer_invalid_type_suffix = 1;
    g_lexer_invalid_type_suffix_line = line;
    g_lexer_invalid_type_suffix_col = col;
  }
  if (g_lexer_invalid_type_suffix_reported != 0) {
    return;
  }
  g_lexer_invalid_type_suffix_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L009"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 48;
  code[3] = 57;
  code[4] = 0;
  // msg = "invalid type suffix"
  let msg: u8[32] = [];
  msg[0] = 105;
  msg[1] = 110;
  msg[2] = 118;
  msg[3] = 97;
  msg[4] = 108;
  msg[5] = 105;
  msg[6] = 100;
  msg[7] = 32;
  msg[8] = 116;
  msg[9] = 121;
  msg[10] = 112;
  msg[11] = 101;
  msg[12] = 32;
  msg[13] = 115;
  msg[14] = 117;
  msg[15] = 102;
  msg[16] = 102;
  msg[17] = 105;
  msg[18] = 120;
  msg[19] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_invalid_type_suffix_line,
      g_lexer_invalid_type_suffix_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}

/**
 * Record and report L010 once for an invalid or incomplete string escape.
 * Covers unknown `\q`, incomplete `\x` / `\xG`, and any escape not in the product set
 * `\n \t \r \0 \\ \" \xHH`. Prior soft residual: silent keep of the second source byte.
 * @param line i32 — 1-based line of the backslash
 * @param col i32 — 1-based column of the backslash
 * @return void
 * PLATFORM: SHARED — stack byte lits only (no va_list); dual-host product matrix.
 */
function lexer_note_invalid_escape(line: i32, col: i32): void {
  if (g_lexer_invalid_escape == 0) {
    g_lexer_invalid_escape = 1;
    g_lexer_invalid_escape_line = line;
    g_lexer_invalid_escape_col = col;
  }
  if (g_lexer_invalid_escape_reported != 0) {
    return;
  }
  g_lexer_invalid_escape_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L010"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 49;
  code[3] = 48;
  code[4] = 0;
  // msg = "invalid escape sequence"
  let msg: u8[32] = [];
  msg[0] = 105;
  msg[1] = 110;
  msg[2] = 118;
  msg[3] = 97;
  msg[4] = 108;
  msg[5] = 105;
  msg[6] = 100;
  msg[7] = 32;
  msg[8] = 101;
  msg[9] = 115;
  msg[10] = 99;
  msg[11] = 97;
  msg[12] = 112;
  msg[13] = 101;
  msg[14] = 32;
  msg[15] = 115;
  msg[16] = 101;
  msg[17] = 113;
  msg[18] = 117;
  msg[19] = 101;
  msg[20] = 110;
  msg[21] = 99;
  msg[22] = 101;
  msg[23] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_invalid_escape_line,
      g_lexer_invalid_escape_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}

/**
 * Record and report L011 once for string-literal content exceeding AST capacity.
 * Cap is 4095 semantic bytes (Expr.var_name[256] plus int_val overflow chunks).
 * Called from parser decode authorities (parser.x let-init, primary_slice,
 * parser_gen seed) when a write would exceed the cap — not silent truncate.
 * @param line i32 — 1-based line of the string literal (open quote / overflow site)
 * @param col i32 — 1-based column of the string literal
 * @return void
 * PLATFORM: SHARED — exported so parser/seed decode can call (G.7 sticky face).
 */
export function lexer_note_string_lit_overflow(line: i32, col: i32): void {
  if (g_lexer_string_lit_overflow == 0) {
    g_lexer_string_lit_overflow = 1;
    g_lexer_string_lit_overflow_line = line;
    g_lexer_string_lit_overflow_col = col;
  }
  if (g_lexer_string_lit_overflow_reported != 0) {
    return;
  }
  g_lexer_string_lit_overflow_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L011"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 49;
  code[3] = 49;
  code[4] = 0;
  // msg = "string literal too long"
  let msg: u8[32] = [];
  msg[0] = 115;
  msg[1] = 116;
  msg[2] = 114;
  msg[3] = 105;
  msg[4] = 110;
  msg[5] = 103;
  msg[6] = 32;
  msg[7] = 108;
  msg[8] = 105;
  msg[9] = 116;
  msg[10] = 101;
  msg[11] = 114;
  msg[12] = 97;
  msg[13] = 108;
  msg[14] = 32;
  msg[15] = 116;
  msg[16] = 111;
  msg[17] = 111;
  msg[18] = 32;
  msg[19] = 108;
  msg[20] = 111;
  msg[21] = 110;
  msg[22] = 103;
  msg[23] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_string_lit_overflow_line,
      g_lexer_string_lit_overflow_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}

/**
 * Record and report L012 once for an identifier longer than AST name capacity.
 * Cap is 255 bytes (name[256] slots; primary_slice / name64 copies use content max 255).
 * Called from try_keyword / try_keyword_buf when falling through to TOKEN_IDENT with
 * span length > 255 — produce-point authority (G.7); not silent clamp / XP003.
 * @param line i32 — 1-based line of the identifier start
 * @param col i32 — 1-based column of the identifier start
 * @return void
 * PLATFORM: SHARED — wave284 Cap residual pure
 */
function lexer_note_ident_too_long(line: i32, col: i32): void {
  if (g_lexer_ident_too_long == 0) {
    g_lexer_ident_too_long = 1;
    g_lexer_ident_too_long_line = line;
    g_lexer_ident_too_long_col = col;
  }
  if (g_lexer_ident_too_long_reported != 0) {
    return;
  }
  g_lexer_ident_too_long_reported = 1;
  // kind = "lexer error"
  let kind: u8[16] = [];
  kind[0] = 108;
  kind[1] = 101;
  kind[2] = 120;
  kind[3] = 101;
  kind[4] = 114;
  kind[5] = 32;
  kind[6] = 101;
  kind[7] = 114;
  kind[8] = 114;
  kind[9] = 111;
  kind[10] = 114;
  kind[11] = 0;
  // code = "L012"
  let code: u8[8] = [];
  code[0] = 76;
  code[1] = 48;
  code[2] = 49;
  code[3] = 50;
  code[4] = 0;
  // msg = "identifier too long"
  let msg: u8[32] = [];
  msg[0] = 105;
  msg[1] = 100;
  msg[2] = 101;
  msg[3] = 110;
  msg[4] = 116;
  msg[5] = 105;
  msg[6] = 102;
  msg[7] = 105;
  msg[8] = 101;
  msg[9] = 114;
  msg[10] = 32;
  msg[11] = 116;
  msg[12] = 111;
  msg[13] = 111;
  msg[14] = 32;
  msg[15] = 108;
  msg[16] = 111;
  msg[17] = 110;
  msg[18] = 103;
  msg[19] = 0;
  unsafe {
    diag_report_with_code(
      0 as *u8,
      g_lexer_ident_too_long_line,
      g_lexer_ident_too_long_col,
      &kind[0],
      &code[0],
      &msg[0],
      0 as *u8);
  }
}

/** Exported function `lexer_init`.
 * Implements `lexer_init`.
 * @return Lexer
 */
// PLATFORM: SHARED
// The installed type checker rejects a function that returns Lexer.
// Callers pass a slot; the three fields are written there.
export function lexer_init(out: *Lexer): void {
  if (out == 0) { return; }
  let fresh: Lexer = Lexer { pos: 0, line: 1, col: 1 };
  unsafe { *out = fresh; }
}

/** Exported function `advance_one`.
 * Implements `advance_one`.
 * @param lex Lexer
 * @param c u8
 * @return Lexer
 */
// PLATFORM: SHARED — same cursor step as the by-value form. The slot is updated in place.
export function advance_one(lex: *Lexer, c: u8): void {
  // Cap tip 10.2: whole-struct `*lex = nxt` / widened i32 field stores smash
  // line into a truncated stack pointer mid-scan → L003 on dep prerun
  // (core.option). Field pos + 4-byte memcpy for line/col. PLATFORM: SHARED.
  if (lex == 0) { return; }
  let pos: usize = 0;
  let line: i32 = 1;
  let col: i32 = 1;
  unsafe {
    pos = lex.pos;
    line = lex.line;
    col = lex.col;
  }
  if (c == 10) {
    pos = pos + 1;
    line = line + 1;
    col = 1;
  } else {
    pos = pos + 1;
    col = col + 1;
  }
  unsafe {
    lex.pos = pos;
    memcpy((lex as *u8) + 8, &line as *u8, 4);
    memcpy((lex as *u8) + 12, &col as *u8, 4);
  }
}

/** Exported function `is_alpha`.
 * Query helper `is_alpha`.
 * @param c u8
 * @return i32
 */
// PLATFORM: SHARED — installed typeck rejects bool. 1 and 0 are returned in eax.
export function is_alpha(c: u8): i32 {
  if (c >= 97 && c <= 122) { return 1; }
  if (c >= 65 && c <= 90) { return 1; }
  if (c == 95) { return 1; }
  return 0;
}

/** Exported function `is_hex_digit`.
 * Query helper `is_hex_digit`.
 * @param c u8
 * @return i32
 */
export function is_hex_digit(c: u8): i32 {
  if (c >= 48 && c <= 57) { return 1; }
  if (c >= 97 && c <= 102) { return 1; }
  if (c >= 65 && c <= 70) { return 1; }
  return 0;
}

/**
 * wave276 Cap residual: binary digit test for `0b`/`0B` integer literals.
 * @param c u8 — source byte
 * @return i32 — 1 when c is '0' or '1', else 0
 * PLATFORM: SHARED
 */
export function is_bin_digit(c: u8): i32 {
  if (c == 48 || c == 49) { return 1; }
  return 0;
}

/**
 * wave276 Cap residual: octal digit test for `0o`/`0O` integer literals.
 * @param c u8 — source byte
 * @return i32 — 1 when c is in '0'..'7', else 0
 * PLATFORM: SHARED
 */
export function is_oct_digit(c: u8): i32 {
  if (c >= 48 && c <= 55) { return 1; }
  return 0;
}

/**
 * wave277 Cap residual: numeric digit separator `_` (Rust/Python-style).
 * True when `data[pos]` is `_` (ASCII 95) and the next byte is a valid digit for `kind`.
 * Callers advance past the `_` then consume the following digit in the normal loop.
 * Trailing `_`, consecutive `__`, and `_` not followed by a valid radix digit are not
 * separators: digit loops call lexer_note_invalid_digit_sep (sticky L008) instead of
 * leaving soft INT+IDENT XP003 (wave278).
 *
 * Prior wave277: `1_000` / `0x2_A` valid seps; trailing/`__` still soft residual until L008.
 *
 * @param data u8[] — full source buffer
 * @param pos usize — candidate underscore index
 * @param kind i32 — 0=decimal, 1=hex, 2=bin, 3=oct
 * @return i32 — 1 if a digit separator sits at pos, else 0
 * PLATFORM: SHARED — language lexical contract; mac + Ubuntu product matrix.
 */
export function lexer_is_digit_sep(data: u8[], pos: usize, kind: i32): i32 {
  if (pos >= data.length) {
    return 0;
  }
  if (data[pos] != 95) {
    return 0;
  }
  if (pos + 1 >= data.length) {
    return 0;
  }
  let n: u8 = data[pos + 1];
  if (kind == 1) {
    if ((is_hex_digit(n) != 0)) {
      return 1;
    }
    return 0;
  }
  if (kind == 2) {
    if ((is_bin_digit(n) != 0)) {
      return 1;
    }
    return 0;
  }
  if (kind == 3) {
    if ((is_oct_digit(n) != 0)) {
      return 1;
    }
    return 0;
  }
  if ((is_digit(n) != 0)) {
    return 1;
  }
  return 0;
}

/** Exported function `hex_digit_value`.
 * Implements `hex_digit_value`.
 * @param c u8
 * @return i32
 */
export function hex_digit_value(c: u8): i32 {
  if (c >= 48 && c <= 57) { return (c - 48) as i32; }
  if (c >= 97 && c <= 102) { return (c - 97 + 10) as i32; }
  if (c >= 65 && c <= 70) { return (c - 65 + 10) as i32; }
  return 0;
}

/** Exported function `is_digit`.
 * Query helper `is_digit`.
 * @param c u8
 * @return i32
 */
export function is_digit(c: u8): i32 {
  if (c >= 48 && c <= 57) { return 1; }
  return 0;
}

/**
 * wave275 Cap residual: after integer digits, whether `data[pos]` (a `.`) continues a float
 * literal with C-style empty fraction (`1.`, `1.e2`, `1.E-3`) rather than field access
 * (`1.foo`) or a following second dot (`1..`).
 *
 * Prior behavior required a digit immediately after `.`, so `1.e2` lexed as INT + DOT + IDENT
 * and product codegen emitted host C source `1.e2` (accidental float) or `1.e` (host cc error
 * "exponent has no digits") instead of a proper TOKEN_FLOAT / L005 incomplete-exp hard fail.
 *
 * @param data u8[] — full source buffer
 * @param pos usize — index of the candidate `.`
 * @return i32 — 1 if float continues at this `.`, else 0 (leave `.` for field/range)
 * PLATFORM: SHARED — language lexical contract; mac + Ubuntu product matrix.
 */
export function lexer_dot_continues_float(data: u8[], pos: usize): i32 {
  if (pos >= data.length) {
    return 0;
  }
  if (data[pos] != 46) {
    return 0;
  }
  // `1.` at EOF → trailing-dot float (C-style).
  if (pos + 1 >= data.length) {
    return 1;
  }
  let n: u8 = data[pos + 1];
  // `1..` — do not swallow the first dot into a float.
  if (n == 46) {
    return 0;
  }
  if ((is_digit(n) != 0)) {
    return 1;
  }
  // Scientific with empty fraction: `1.e2` / `1.E+10` (then L005 if zero exp digits).
  if (n == 101 || n == 69) {
    return 1;
  }
  // Ident field after int: `1.foo` — keep INT + DOT for suffix field-access chain.
  if ((is_alpha(n) != 0) || n == 95) {
    return 0;
  }
  // Delimiter (`)`, `;`, op, whitespace) after `.` → `1.` float.
  return 1;
}

/** Exported function `is_alnum_underscore`.
 * Query helper `is_alnum_underscore`.
 * @param c u8
 * @return i32
 */
export function is_alnum_underscore(c: u8): i32 {
  if (is_alpha(c) != 0) { return 1; }
  if (is_digit(c) != 0) { return 1; }
  return 0;
}

/** Exported function `match_keyword`.
 * Implements `match_keyword`.
 * @param data u8[]
 * @param start usize
 * @param len i32
 * @param keyword u8[]
 * @return i32
 */
export function match_keyword(data: u8[], start: usize, len: i32, keyword: *u8): i32 {
  let i: i32 = 0;
  if (keyword == 0 as *u8) { return 0; }
  while (i < len) {
    if (data[start + i] != keyword[i]) { return 0; }
    i = i + 1;
  }
  return 1;
}

/** Exported function `match_keyword_buf`.
 * Implements `match_keyword_buf`.
 * @param data *u8
 * @param data_len i32
 * @param start usize
 * @param len i32
 * @param keyword u8[]
 * @return i32
 */
export function match_keyword_buf(data: *u8, data_len: i32, start: usize, len: i32, keyword: *u8): i32 {
  let i: i32 = 0;
  if (keyword == 0 as *u8) { return 0; }
  while (i < len) {
    if ((start as i32) + i >= data_len) { return 0; }
    if (data[start + i] != keyword[i]) { return 0; }
    i = i + 1;
  }
  return 1;
}

/** Map scanned identifier (data, start, len) to a keyword Token, or
 * TOKEN_IDENT (ident null, ident_len = len) when not a keyword.
 *
 * The keyword chain is split across try_keyword_b/c/d. One function that
 * spells every Token literal trips typeck after the 22nd literal
 * (bogus "expected TokenKind, found i32" on a later field). Same limit
 * that split lexer_next_punct_into out of lexer_next_body_into.
 *
 * kind fields use TokenKind ordinal integers (see token.x export enum order:
 * 0=TOKEN_EOF, 1=TOKEN_FUNCTION, ...). Ordinals match the cold seed C
 * tags. PLATFORM: SHARED.
 */
// PLATFORM: SHARED — Token is written through out. Link name is unchanged.

function lexer_write_ident_token(out: *Token, line0: i32, col0: i32, nlen: i32): void {
  if (out == 0) { return; }
  let t: Token = { kind: (59 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
    float_val: 0.0, ident: (0 as *u8), ident_len: nlen };
  out.kind = t.kind; out.line = t.line; out.col = t.col;
  out.int_val = t.int_val; out.float_val = t.float_val;
  out.ident = t.ident; out.ident_len = t.ident_len;
}

/**
 * Write a keyword token through out in a small frame.
 *
 * In try_keyword's 0x1278-byte frame, `let t: Token = { kind: 1, ... }` is
 * stored at one slot (e.g. -0x710) but `out.kind = t.kind` reads a different
 * slot (e.g. -0x80), so *out.kind stays 0 and `function` becomes TOKEN_IDENT
 * (P001). A callee keeps the literal and the field stores in one frame.
 * PLATFORM: SHARED.
 */
function lexer_write_simple_token(out: *Token, kind: i32, line0: i32, col0: i32): void {
  if (out == 0) { return; }
  let t: Token = {
    kind: (kind as TokenKind),
    line: line0,
    col: col0,
    int_val: (0 as i64),
    float_val: 0.0,
    ident: (0 as *u8),
    ident_len: 0
  };
  out.kind = t.kind;
  out.line = t.line;
  out.col = t.col;
  out.int_val = t.int_val;
  out.float_val = t.float_val;
  out.ident = t.ident;
  out.ident_len = t.ident_len;
}

export function try_keyword(out: *Token, data: u8[], start: usize, len: usize, line0: i32, col0: i32): void {
  let nlen: i32 = len as i32;
  if (nlen == 8 && (match_keyword(data, start, 8, "function" as *u8) != 0)) {
    lexer_write_simple_token(out, 1, line0, col0);
    return;
  }  if (nlen == 3 && (match_keyword(data, start, 3, "let" as *u8) != 0)) {
    lexer_write_simple_token(out, 2, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "const" as *u8) != 0)) {
    lexer_write_simple_token(out, 3, line0, col0);
    return;
  }  if (nlen == 2 && (match_keyword(data, start, 2, "if" as *u8) != 0)) {
    lexer_write_simple_token(out, 4, line0, col0);
    return;
  }  if (nlen == 4 && (match_keyword(data, start, 4, "else" as *u8) != 0)) {
    lexer_write_simple_token(out, 5, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "while" as *u8) != 0)) {
    lexer_write_simple_token(out, 6, line0, col0);
    return;
  }  if (nlen == 4 && (match_keyword(data, start, 4, "loop" as *u8) != 0)) {
    lexer_write_simple_token(out, 7, line0, col0);
    return;
  }  if (nlen == 3 && (match_keyword(data, start, 3, "for" as *u8) != 0)) {
    lexer_write_simple_token(out, 8, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "break" as *u8) != 0)) {
    lexer_write_simple_token(out, 9, line0, col0);
    return;
  }  if (nlen == 8 && (match_keyword(data, start, 8, "continue" as *u8) != 0)) {
    lexer_write_simple_token(out, 10, line0, col0);
    return;
  }  if (nlen == 6 && (match_keyword(data, start, 6, "return" as *u8) != 0)) {
    lexer_write_simple_token(out, 11, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "panic" as *u8) != 0)) {
    lexer_write_simple_token(out, 12, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "defer" as *u8) != 0)) {
    lexer_write_simple_token(out, 13, line0, col0);
    return;
  }  if (nlen == 6 && (match_keyword(data, start, 6, "region" as *u8) != 0)) {
    lexer_write_simple_token(out, 16, line0, col0);
    return;
  }  if (nlen == 10 && (match_keyword(data, start, 10, "with_arena" as *u8) != 0)) {
    lexer_write_simple_token(out, 17, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "match" as *u8) != 0)) {
    lexer_write_simple_token(out, 18, line0, col0);
    return;
  }  try_keyword_b(out, data, start, len, line0, col0);
    return;
}

/**
 * Second slice of try_keyword. Returns the keyword token, or the next slice.
 * @param data u8[] — source bytes
 * @param start usize — first byte of the identifier
 * @param len usize — identifier length in bytes
 * @param line0 i32 — token line
 * @param col0 i32 — token column
 * @return Token — keyword token or the result of try_keyword_c
 * PLATFORM: SHARED
 */
function try_keyword_b(out: *Token, data: u8[], start: usize, len: usize, line0: i32, col0: i32): void {
  let nlen: i32 = len as i32;
  if (nlen == 6 && (match_keyword(data, start, 6, "struct" as *u8) != 0)) {
    lexer_write_simple_token(out, 19, line0, col0);
    return;
  }  if (nlen == 4 && (match_keyword(data, start, 4, "type" as *u8) != 0)) {
    lexer_write_simple_token(out, 20, line0, col0);
    return;
  }  if (nlen == 6 && (match_keyword(data, start, 6, "packed" as *u8) != 0)) {
    lexer_write_simple_token(out, 21, line0, col0);
    return;
  }  if (nlen == 3 && (match_keyword(data, start, 3, "soa" as *u8) != 0)) {
    lexer_write_simple_token(out, 22, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "align" as *u8) != 0)) {
    lexer_write_simple_token(out, 46, line0, col0);
    return;
  }  if (nlen == 4 && (match_keyword(data, start, 4, "enum" as *u8) != 0)) {
    lexer_write_simple_token(out, 47, line0, col0);
    return;
  }  if (nlen == 4 && (match_keyword(data, start, 4, "goto" as *u8) != 0)) {
    lexer_write_simple_token(out, 48, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "trait" as *u8) != 0)) {
    lexer_write_simple_token(out, 49, line0, col0);
    return;
  }  if (nlen == 4 && (match_keyword(data, start, 4, "impl" as *u8) != 0)) {
    lexer_write_simple_token(out, 50, line0, col0);
    return;
  }  if (nlen == 4 && (match_keyword(data, start, 4, "self" as *u8) != 0)) {
    lexer_write_simple_token(out, 51, line0, col0);
    return;
  }  if (nlen == 1 && data[start] == 95) {
    lexer_write_simple_token(out, 52, line0, col0);
    return;
  }  if (nlen == 6 && (match_keyword(data, start, 6, "import" as *u8) != 0)) {
    lexer_write_simple_token(out, 53, line0, col0);
    return;
  }  if (nlen == 6 && (match_keyword(data, start, 6, "extern" as *u8) != 0)) {
    lexer_write_simple_token(out, 54, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "async" as *u8) != 0)) {
    lexer_write_simple_token(out, 55, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "await" as *u8) != 0)) {
    lexer_write_simple_token(out, 56, line0, col0);
    return;
  }  if (nlen == 3 && (match_keyword(data, start, 3, "run" as *u8) != 0)) {
    lexer_write_simple_token(out, 57, line0, col0);
    return;
  }  try_keyword_c(out, data, start, len, line0, col0);
    return;
}

/**
 * Third slice of try_keyword. Returns the keyword token, or the next slice.
 * @param data u8[] — source bytes
 * @param start usize — first byte of the identifier
 * @param len usize — identifier length in bytes
 * @param line0 i32 — token line
 * @param col0 i32 — token column
 * @return Token — keyword token or the result of try_keyword_d
 * PLATFORM: SHARED
 */
function try_keyword_c(out: *Token, data: u8[], start: usize, len: usize, line0: i32, col0: i32): void {
  let nlen: i32 = len as i32;
  if (nlen == 5 && (match_keyword(data, start, 5, "spawn" as *u8) != 0)) {
    lexer_write_simple_token(out, 58, line0, col0);
    return;
  }
  /** export：e x p o r t */  if (nlen == 6 && (match_keyword(data, start, 6, "export" as *u8) != 0)) {
    lexer_write_simple_token(out, 131, line0, col0);
    return;
  }  if (nlen == 3 && (match_keyword(data, start, 3, "i32" as *u8) != 0)) {
    lexer_write_simple_token(out, 60, line0, col0);
    return;
  }  if (nlen == 4 && (match_keyword(data, start, 4, "bool" as *u8) != 0)) {
    lexer_write_simple_token(out, 61, line0, col0);
    return;
  }  if (nlen == 2 && (match_keyword(data, start, 2, "u8" as *u8) != 0)) {
    lexer_write_simple_token(out, 62, line0, col0);
    return;
  }  if (nlen == 3 && (match_keyword(data, start, 3, "u32" as *u8) != 0)) {
    lexer_write_simple_token(out, 63, line0, col0);
    return;
  }  if (nlen == 3 && (match_keyword(data, start, 3, "u64" as *u8) != 0)) {
    lexer_write_simple_token(out, 64, line0, col0);
    return;
  }  if (nlen == 3 && (match_keyword(data, start, 3, "i64" as *u8) != 0)) {
    lexer_write_simple_token(out, 65, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "usize" as *u8) != 0)) {
    lexer_write_simple_token(out, 66, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "isize" as *u8) != 0)) {
    lexer_write_simple_token(out, 67, line0, col0);
    return;
  }  if (nlen == 4 && (match_keyword(data, start, 4, "true" as *u8) != 0)) {
    lexer_write_simple_token(out, 75, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "false" as *u8) != 0)) {
    lexer_write_simple_token(out, 76, line0, col0);
    return;
  }
  /*
   * wave668 Cap residual: keyword `null` → TOKEN_NULL (132, enum-end after EXPORT).
   * Bytes: n=110 u=117 l=108 l=108. G.7 single keyword table (try_keyword + buf twin).
   * PLATFORM: SHARED.
   */  if (nlen == 4 && (match_keyword(data, start, 4, "null" as *u8) != 0)) {
    lexer_write_simple_token(out, 132, line0, col0);
    return;
  }  if (nlen == 3 && (match_keyword(data, start, 3, "f32" as *u8) != 0)) {
    lexer_write_simple_token(out, 77, line0, col0);
    return;
  }  if (nlen == 3 && (match_keyword(data, start, 3, "f64" as *u8) != 0)) {
    lexer_write_simple_token(out, 78, line0, col0);
    return;
  }  if (nlen == 4 && (match_keyword(data, start, 4, "void" as *u8) != 0)) {
    lexer_write_simple_token(out, 79, line0, col0);
    return;
  }  try_keyword_d(out, data, start, len, line0, col0);
    return;
}

/**
 * Last slice of try_keyword, including the TOKEN_IDENT fallback.
 * @param data u8[] — source bytes
 * @param start usize — first byte of the identifier
 * @param len usize — identifier length in bytes
 * @param line0 i32 — token line
 * @param col0 i32 — token column
 * @return Token — keyword token, or TOKEN_IDENT when nothing matches
 * PLATFORM: SHARED
 */
function try_keyword_d(out: *Token, data: u8[], start: usize, len: usize, line0: i32, col0: i32): void {
  let nlen: i32 = len as i32;
  if (nlen == 5 && (match_keyword(data, start, 5, "i3x4" as *u8) != 0)) {
    lexer_write_simple_token(out, 68, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "i3x8" as *u8) != 0)) {
    lexer_write_simple_token(out, 69, line0, col0);
    return;
  }  if (nlen == 6 && (match_keyword(data, start, 6, "i3x16" as *u8) != 0)) {
    lexer_write_simple_token(out, 70, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "u3x4" as *u8) != 0)) {
    lexer_write_simple_token(out, 71, line0, col0);
    return;
  }  if (nlen == 5 && (match_keyword(data, start, 5, "u3x8" as *u8) != 0)) {
    lexer_write_simple_token(out, 72, line0, col0);
    return;
  }  if (nlen == 6 && (match_keyword(data, start, 6, "u3x16" as *u8) != 0)) {
    lexer_write_simple_token(out, 73, line0, col0);
    return;
  }  if (nlen == 2 && (match_keyword(data, start, 2, "as" as *u8) != 0)) {
    lexer_write_simple_token(out, 128, line0, col0);
    return;
  }
  // Cap 4.2.8: AST name slots are 255 bytes. Longer identifiers set the L012 sticky note.
  if (nlen > 255) {
    lexer_note_ident_too_long(line0, col0);
  }
  // Non-keyword. The caller's kind test loaded 8 bytes (kind and line).
  // line is already 1, so kind 0 looked set and the ident was copied as EOF.
  // A real TOKEN_IDENT here is copied by that path. PLATFORM: SHARED.
  lexer_write_ident_token(out, line0, col0, nlen);
  return;
}

/* See implementation. */
export function try_keyword_buf(out: *Token, data: *u8, data_len: i32, start: usize, len: usize, line0: i32, col0:
i32): void {
  let nlen: i32 = len as i32;
  if (nlen == 8 && (match_keyword_buf(data, data_len, start, 8, "function" as *u8) != 0)) {
    lexer_write_simple_token(out, 1, line0, col0);
    return;
  }
  if (nlen == 3 && (match_keyword_buf(data, data_len, start, 3, "let" as *u8) != 0)) {
    lexer_write_simple_token(out, 2, line0, col0);
    return;
  }
  if (nlen == 5 && (match_keyword_buf(data, data_len, start, 5, "const" as *u8) != 0)) {
    lexer_write_simple_token(out, 3, line0, col0);
    return;
  }
  if (nlen == 2 && (match_keyword_buf(data, data_len, start, 2, "if" as *u8) != 0)) {
    lexer_write_simple_token(out, 4, line0, col0);
    return;
  }
  if (nlen == 4 && (match_keyword_buf(data, data_len, start, 4, "else" as *u8) != 0)) {
    lexer_write_simple_token(out, 5, line0, col0);
    return;
  }
  if (nlen == 6 && (match_keyword_buf(data, data_len, start, 6, "return" as *u8) != 0)) {
    lexer_write_simple_token(out, 11, line0, col0);
    return;
  }
  if (nlen == 6 && (match_keyword_buf(data, data_len, start, 6, "struct" as *u8) != 0)) {
    lexer_write_simple_token(out, 19, line0, col0);
    return;
  }
  if (nlen == 4 && (match_keyword_buf(data, data_len, start, 4, "type" as *u8) != 0)) {
    lexer_write_simple_token(out, 20, line0, col0);
    return;
  }
  if (nlen == 4 && (match_keyword_buf(data, data_len, start, 4, "enum" as *u8) != 0)) {
    lexer_write_simple_token(out, 47, line0, col0);
    return;
  }
  if (nlen == 5 && (match_keyword_buf(data, data_len, start, 5, "match" as *u8) != 0)) {
    lexer_write_simple_token(out, 18, line0, col0);
    return;
  }
  if (nlen == 4 && (match_keyword_buf(data, data_len, start, 4, "true" as *u8) != 0)) {
    lexer_write_simple_token(out, 75, line0, col0);
    return;
  }
  if (nlen == 5 && (match_keyword_buf(data, data_len, start, 5, "false" as *u8) != 0)) {
    lexer_write_simple_token(out, 76, line0, col0);
    return;
  }
  /* wave668: `null` → TOKEN_NULL (132). G.7 ≡ try_keyword. PLATFORM: SHARED. */
  if (nlen == 4 && (match_keyword_buf(data, data_len, start, 4, "null" as *u8) != 0)) {
    lexer_write_simple_token(out, 132, line0, col0);
    return;
  }
  if (nlen == 3 && (match_keyword_buf(data, data_len, start, 3, "f64" as *u8) != 0)) {
    lexer_write_simple_token(out, 78, line0, col0);
    return;
  }
  if (nlen == 4 && (match_keyword_buf(data, data_len, start, 4, "void" as *u8) != 0)) {
    lexer_write_simple_token(out, 79, line0, col0);
    return;
  }
  if (nlen == 3 && (match_keyword_buf(data, data_len, start, 3, "i32" as *u8) != 0)) {
    lexer_write_simple_token(out, 60, line0, col0);
    return;
  }
  if (nlen == 4 && (match_keyword_buf(data, data_len, start, 4, "bool" as *u8) != 0)) {
    lexer_write_simple_token(out, 61, line0, col0);
    return;
  }
  if (nlen == 2 && (match_keyword_buf(data, data_len, start, 2, "u8" as *u8) != 0)) {
    lexer_write_simple_token(out, 62, line0, col0);
    return;
  }
  if (nlen == 5 && (match_keyword_buf(data, data_len, start, 5, "usize" as *u8) != 0)) {
    lexer_write_simple_token(out, 66, line0, col0);
    return;
  }
  if (nlen == 5 && (match_keyword_buf(data, data_len, start, 5, "isize" as *u8) != 0)) {
    lexer_write_simple_token(out, 67, line0, col0);
    return;
  }
  if (nlen == 2 && (match_keyword_buf(data, data_len, start, 2, "as" as *u8) != 0)) {
    lexer_write_simple_token(out, 128, line0, col0);
    return;
  }
  if (nlen == 6 && (match_keyword_buf(data, data_len, start, 6, "import" as *u8) != 0)) {
    lexer_write_simple_token(out, 53, line0, col0);
    return;
  }
  if (nlen == 6 && (match_keyword_buf(data, data_len, start, 6, "extern" as *u8) != 0)) {
    lexer_write_simple_token(out, 54, line0, col0);
    return;
  }
  if (nlen == 5 && (match_keyword_buf(data, data_len, start, 5, "async" as *u8) != 0)) {
    lexer_write_simple_token(out, 55, line0, col0);
    return;
  }
  if (nlen == 5 && (match_keyword_buf(data, data_len, start, 5, "await" as *u8) != 0)) {
    lexer_write_simple_token(out, 56, line0, col0);
    return;
  }
  if (nlen == 3 && (match_keyword_buf(data, data_len, start, 3, "run" as *u8) != 0)) {
    lexer_write_simple_token(out, 57, line0, col0);
    return;
  }
  if (nlen == 5 && (match_keyword_buf(data, data_len, start, 5, "spawn" as *u8) != 0)) {
    lexer_write_simple_token(out, 58, line0, col0);
    return;
  }
  if (nlen == 6 && (match_keyword_buf(data, data_len, start, 6, "export" as *u8) != 0)) {
    lexer_write_simple_token(out, 131, line0, col0);
    return;
  }
  if (nlen == 1 && start < (data_len as usize) && data[start] == 95) {
    lexer_write_simple_token(out, 52, line0, col0);
    return;
  }
  // wave Cap 4.2.8: G.7 mirror try_keyword — L012 when non-keyword span > 255.
  if (nlen > 255) {
    lexer_note_ident_too_long(line0, col0);
  }
  return;
}

/**
 * See implementation.
 * See implementation.
 */
// PLATFORM: SHARED — result is written through out. Link name is unchanged.
export function skip_repr_c_attr_if_present(out: *Lexer, lex: Lexer, data: u8[]): void {
  if (out == 0) { return; }
  if (lex.pos + (10 as usize) > data.length) {
    unsafe { *out = lex; }
    return;
  }
  if (data[lex.pos] != 35 || data[lex.pos + (1 as usize)] != 91) {
    unsafe { *out = lex; }
    return;
  }
  if (data[lex.pos + (2 as usize)] != 114 || data[lex.pos + (3 as usize)] != 101 || data[lex.pos + (4 as usize)] != 112 ||
      data[lex.pos + (5 as usize)] != 114) {
    unsafe { *out = lex; }
    return;
  }
  if (data[lex.pos + (6 as usize)] != 40 || data[lex.pos + (7 as usize)] != 67 || data[lex.pos + (8 as usize)] != 41 ||
      data[lex.pos + (9 as usize)] != 93) {
    unsafe { *out = lex; }
    return;
  }
  let nxt: Lexer = Lexer { pos: lex.pos + (10 as usize), line: lex.line, col: lex.col };
  unsafe { *out = nxt; }
}

/**
 * Locate the closing bracket of a `#[cfg(...)]` attribute.
 * The product asm emitter, inside lexer_try_cfg_attr_into's frame, stores the
 * preceding compare flag and drops `p = pos + 6`. The paren walk then starts
 * at byte 0, misses the closing bracket, and the attribute is rejected.
 * This function is small enough that the same add is emitted.
 * @param data u8[] — source bytes
 * @param pos usize — index of the `#` byte
 * @return i64 — -1 when the bytes are not a bounded cfg attribute.
 *   Otherwise the expression start index is in the high 32 bits and the
 *   index of `]` is in the low 32 bits.
 * PLATFORM: SHARED
 */
function lexer_cfg_attr_span(data: u8[], pos: usize): i64 {
  let p: usize = 0;
  let depth: i32 = 0;
  let expr_at: usize = 0;
  if (pos + (6 as usize) > data.length) {
    return -1;
  }
  if (data[pos] != 35 || data[pos + (1 as usize)] != 91) {
    return -1;
  }
  if (data[pos + (2 as usize)] != 99 || data[pos + (3 as usize)] != 102 || data[pos + (4 as usize)] != 103) {
    return -1;
  }
  if (data[pos + (5 as usize)] != 40) {
    return -1;
  }
  p = pos + (6 as usize);
  depth = 1;
  expr_at = p;
  while (p < data.length && depth > 0) {
    if (data[p] == 40) {
      depth = depth + 1;
    } else if (data[p] == 41) {
      depth = depth - 1;
    }
    p = p + (1 as usize);
  }
  if (p >= data.length || data[p] != 93) {
    return -1;
  }
  let expr_len: i32 = (p as i32) - (expr_at as i32) - 1;
  if (expr_len <= 0 || expr_len > 255) {
    return -1;
  }
  return ((expr_at as i64) << 32) | (p as i64);
}

/**
 * High 32 bits of a cfg span: index of the first expression byte.
 * @param span_bits i64 — packed span from lexer_cfg_attr_span
 * @return i32 — expression start index
 * PLATFORM: SHARED
 */
function lexer_cfg_span_hi(span_bits: i64): i32 {
  return (span_bits >> 32) as i32;
}

/**
 * Low 32 bits of a cfg span: index of the closing `]`.
 * @param span_bits i64 — packed span from lexer_cfg_attr_span
 * @return i32 — index of `]`
 * PLATFORM: SHARED
 */
function lexer_cfg_span_lo(span_bits: i64): i32 {
  let lo_mask: i64 = ((1 as i64) << 32) - 1;
  return (span_bits & lo_mask) as i32;
}

/**
 * Byte length of the cfg expression, excluding the surrounding parentheses.
 * @param bracket_at i32 — index of `]`
 * @param expr_at i32 — index of the first expression byte
 * @return i32 — expression length
 * PLATFORM: SHARED
 */
function lexer_cfg_expr_len(bracket_at: i32, expr_at: i32): i32 {
  return bracket_at - expr_at - 1;
}

/**
 * Cursor just past a cfg attribute whose span is `span_bits`.
 * @param span_bits i64 — packed span from lexer_cfg_attr_span
 * @return i32 — index of the byte after `]`
 * PLATFORM: SHARED
 */
function lexer_cfg_after_bracket(span_bits: i64): i32 {
  return lexer_cfg_span_lo(span_bits) + 1;
}

/**
 * See implementation.
 * See implementation.
 */
export function skip_cfg_attr_if_present(out: *Lexer, lex: Lexer, data: u8[]): void {
  let span_bits: i64 = 0;
  if (out == 0) { return; }
  span_bits = lexer_cfg_attr_span(data, lex.pos);
  if (span_bits < 0) {
    unsafe { *out = lex; }
    return;
  }
  let nxt: Lexer = Lexer {
    pos: lexer_cfg_after_bracket(span_bits) as usize,
    line: lex.line,
    col: lex.col
  };
  unsafe { *out = nxt; }
}

/**
 * B-01 v1: If `l` is at `#[cfg(...)]`, evaluate host match, write TOKEN_ATTR_CFG, return 1.
 * Passes &data[expr_start] to cfg_eval_expr_c (no stack u8[256] / hollow BSS).
 * Tip Linux smash on stack &tmp[0] (wave703) made cfg arms empty → net listen UNDEF.
 * PLATFORM: SHARED — LANG-007 S0: cfg_eval_expr_c is extern FFI inside unsafe (Cap-T001).
 */
export function lexer_try_cfg_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  let line0: i32 = l.line;
  let col0: i32 = l.col;
  let span_bits: i64 = lexer_cfg_attr_span(data, l.pos);
  if (span_bits < 0) {
    return 0;
  }
  let expr_at: i32 = lexer_cfg_span_hi(span_bits);
  let bracket_at: i32 = lexer_cfg_span_lo(span_bits);
  let expr_len: i32 = lexer_cfg_expr_len(bracket_at, expr_at);
  if (expr_len <= 0 || expr_len > 255) {
    return 0;
  }
  // wave703 / 10.2: do not copy into stack u8[256] (&tmp[0] tip Linux smash)
  // or file-level u8[256] BSS in lexer_x.o (tip emits no DATA; adrp hits TEXT).
  // data[] is the source buffer — pass &data[expr_at] with length bound.
  // PLATFORM: SHARED — LANG-007 S0: extern call requires unsafe (Cap-T001).
  let enabled: i32 = 0;
  unsafe {
    enabled = cfg_eval_expr_c(&data[expr_at as usize], expr_len) as i32;
  }
  let p: usize = lexer_cfg_after_bracket(span_bits) as usize;
  let l2: Lexer = { pos: p, line: l.line, col: l.col };
  let tok: Token = {
    kind: (24 as TokenKind),
    line: line0,
    col: col0,
    int_val: enabled as i64,
    float_val: 0.0,
    ident: (0 as *u8),
    ident_len: 0
  };
  write_next_lex_into(out, l2);
  unsafe { write_tok_into(out, &tok); }
  lexer_park_token_start(out, (0 as usize));
  return 1;
}

/**
 * See implementation.
 * See implementation.
 */
export function lexer_try_repr_c_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  if (l.pos + (10 as usize) > data.length) {
    return 0;
  }
  if (data[l.pos] != 35 || data[l.pos + (1 as usize)] != 91) {
    return 0;
  }
  if (data[l.pos + (2 as usize)] != 114 || data[l.pos + (3 as usize)] != 101 || data[l.pos + (4 as usize)] != 112 ||
      data[l.pos + (5 as usize)] != 114) {
    return 0;
  }
  if (data[l.pos + (6 as usize)] != 40 || data[l.pos + (7 as usize)] != 67 || data[l.pos + (8 as usize)] != 41 ||
      data[l.pos + (9 as usize)] != 93) {
    return 0;
  }
  let line0: i32 = l.line;
  let col0: i32 = l.col;
  let np: usize = l.pos + (10 as usize);
  let l2: Lexer = { pos: np, line: line0, col: col0 };
  let tok: Token = {
    kind: (25 as TokenKind),
    line: line0,
    col: col0,
    int_val: (0 as i64),
    float_val: 0.0,
    ident: (0 as *u8),
    ident_len: 0
  };
  write_next_lex_into(out, l2);
  unsafe { write_tok_into(out, &tok); }
  lexer_park_token_start(out, (0 as usize));
  return 1;
}

/**
 * See implementation.
 */
export function lexer_try_repr_compatible_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  if (l.pos + (19 as usize) > data.length) {
    return 0;
  }
  if (data[l.pos] != 35 || data[l.pos + (1 as usize)] != 91) {
    return 0;
  }
  if (data[l.pos + (2 as usize)] != 114 || data[l.pos + (3 as usize)] != 101 || data[l.pos + (4 as usize)] != 112 ||
      data[l.pos + (5 as usize)] != 114) {
    return 0;
  }
  if (data[l.pos + (6 as usize)] != 40) {
    return 0;
  }
  if (data[l.pos + (7 as usize)] != 99 || data[l.pos + (8 as usize)] != 111 || data[l.pos + (9 as usize)] != 109 ||
      data[l.pos + (10 as usize)] != 112 || data[l.pos + (11 as usize)] != 97 || data[l.pos + (12 as usize)] != 116 ||
      data[l.pos + (13 as usize)] != 105 || data[l.pos + (14 as usize)] != 98 || data[l.pos + (15 as usize)] != 108 ||
      data[l.pos + (16 as usize)] != 101) {
    return 0;
  }
  if (data[l.pos + (17 as usize)] != 41 || data[l.pos + (18 as usize)] != 93) {
    return 0;
  }
  let line0: i32 = l.line;
  let col0: i32 = l.col;
  let np: usize = l.pos + (19 as usize);
  let l2: Lexer = { pos: np, line: line0, col: col0 };
  let tok: Token = {
    kind: (26 as TokenKind),
    line: line0,
    col: col0,
    int_val: (0 as i64),
    float_val: 0.0,
    ident: (0 as *u8),
    ident_len: 0
  };
  write_next_lex_into(out, l2);
  unsafe { write_tok_into(out, &tok); }
  lexer_park_token_start(out, (0 as usize));
  return 1;
}

/**
 * See implementation.
 */
export function lexer_try_soa_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  if (l.pos + (6 as usize) > data.length) {
    return 0;
  }
  if (data[l.pos] != 35 || data[l.pos + (1 as usize)] != 91) {
    return 0;
  }
  if (data[l.pos + (2 as usize)] != 115 || data[l.pos + (3 as usize)] != 111 || data[l.pos + (4 as usize)] != 97 ||
      data[l.pos + (5 as usize)] != 93) {
    return 0;
  }
  let line0: i32 = l.line;
  let col0: i32 = l.col;
  let l2: Lexer = l;
  advance_one(&l2, 35);
  advance_one(&l2, 91);
  advance_one(&l2, 115);
  advance_one(&l2, 111);
  advance_one(&l2, 97);
  advance_one(&l2, 93);
  let tok: Token = {
    kind: (23 as TokenKind),
    line: line0,
    col: col0,
    int_val: (0 as i64),
    float_val: 0.0,
    ident: (0 as *u8),
    ident_len: 0
  };
  write_next_lex_into(out, l2);
  unsafe { write_tok_into(out, &tok); }
  lexer_park_token_start(out, (0 as usize));
  return 1;
}

/**
 * See implementation.
 */
export function lexer_try_alloc_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  if (l.pos + (8 as usize) > data.length) {
    return 0;
  }
  if (data[l.pos] != 35 || data[l.pos + (1 as usize)] != 91) {
    return 0;
  }
  if (data[l.pos + (2 as usize)] != 97 || data[l.pos + (3 as usize)] != 108 || data[l.pos + (4 as usize)] != 108 ||
      data[l.pos + (5 as usize)] != 111 || data[l.pos + (6 as usize)] != 99 || data[l.pos + (7 as usize)] != 93) {
    return 0;
  }
  let line0: i32 = l.line;
  let col0: i32 = l.col;
  let l2: Lexer = l;
  advance_one(&l2, 35);
  advance_one(&l2, 91);
  advance_one(&l2, 97);
  advance_one(&l2, 108);
  advance_one(&l2, 108);
  advance_one(&l2, 111);
  advance_one(&l2, 99);
  advance_one(&l2, 93);
  let tok: Token = {
    kind: (27 as TokenKind),
    line: line0,
    col: col0,
    int_val: (0 as i64),
    float_val: 0.0,
    ident: (0 as *u8),
    ident_len: 0
  };
  write_next_lex_into(out, l2);
  unsafe { write_tok_into(out, &tok); }
  lexer_park_token_start(out, (0 as usize));
  return 1;
}

/**
 * See implementation.
 */
export function lexer_try_used_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  if (l.pos + (7 as usize) > data.length) {
    return 0;
  }
  if (data[l.pos] != 35 || data[l.pos + (1 as usize)] != 91) {
    return 0;
  }
  if (data[l.pos + (2 as usize)] != 117 || data[l.pos + (3 as usize)] != 115 ||
      data[l.pos + (4 as usize)] != 101 || data[l.pos + (5 as usize)] != 100 || data[l.pos + (6 as usize)] != 93) {
    return 0;
  }
  let line0: i32 = l.line;
  let col0: i32 = l.col;
  let l2: Lexer = l;
  advance_one(&l2, 35);
  advance_one(&l2, 91);
  advance_one(&l2, 117);
  advance_one(&l2, 115);
  advance_one(&l2, 101);
  advance_one(&l2, 100);
  advance_one(&l2, 93);
  let tok: Token = {
    kind: (31 as TokenKind),
    line: line0,
    col: col0,
    int_val: (0 as i64),
    float_val: 0.0,
    ident: (0 as *u8),
    ident_len: 0
  };
  write_next_lex_into(out, l2);
  unsafe { write_tok_into(out, &tok); }
  lexer_park_token_start(out, (0 as usize));
  return 1;
}

/**
 * See implementation.
 */
export function lexer_try_naked_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  if (l.pos + (8 as usize) > data.length) { return 0; }
  if (data[l.pos] != 35 || data[l.pos + (1 as usize)] != 91) { return 0; }
  if (data[l.pos + (2 as usize)] != 110 || data[l.pos + (3 as usize)] != 97 || data[l.pos + (4 as usize)] != 107 ||
      data[l.pos + (5 as usize)] != 101 || data[l.pos + (6 as usize)] != 100 || data[l.pos + (7 as usize)] != 93) { return 0; }
  let line0: i32 = l.line; let col0: i32 = l.col; let l2: Lexer = l;
  advance_one(&l2, 35); advance_one(&l2, 91); advance_one(&l2, 110);
  advance_one(&l2, 97); advance_one(&l2, 107); advance_one(&l2, 101);
  advance_one(&l2, 100); advance_one(&l2, 93);
  write_next_lex_into(out, l2);
  let attr_tok_29: Token = { kind: (29 as TokenKind), line: line0, col: col0, int_val: (0 as i64), float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
  unsafe { write_tok_into(out, &attr_tok_29); }
  lexer_park_token_start(out, (0 as usize)); return 1;
}

/**
 * See implementation.
 */
export function lexer_try_entry_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  if (l.pos + (8 as usize) > data.length) { return 0; }
  if (data[l.pos] != 35 || data[l.pos + (1 as usize)] != 91) { return 0; }
  if (data[l.pos + (2 as usize)] != 101 || data[l.pos + (3 as usize)] != 110 || data[l.pos + (4 as usize)] != 116 ||
      data[l.pos + (5 as usize)] != 114 || data[l.pos + (6 as usize)] != 121 || data[l.pos + (7 as usize)] != 93) { return 0; }
  let line0: i32 = l.line; let col0: i32 = l.col; let l2: Lexer = l;
  advance_one(&l2, 35); advance_one(&l2, 91); advance_one(&l2, 101);
  advance_one(&l2, 110); advance_one(&l2, 116); advance_one(&l2, 114);
  advance_one(&l2, 101); advance_one(&l2, 93);
  write_next_lex_into(out, l2);
  let attr_tok_30: Token = { kind: (30 as TokenKind), line: line0, col: col0, int_val: (0 as i64), float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
  unsafe { write_tok_into(out, &attr_tok_30); }
  lexer_park_token_start(out, (0 as usize)); return 1;
}

/**
 * See implementation.
 */
export function lexer_try_no_mangle_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  if (l.pos + (12 as usize) > data.length) { return 0; }
  if (data[l.pos] != 35 || data[l.pos + (1 as usize)] != 91) { return 0; }
  if (data[l.pos + (2 as usize)] != 110 || data[l.pos + (3 as usize)] != 111 || data[l.pos + (4 as usize)] != 95 ||
      data[l.pos + (5 as usize)] != 109 || data[l.pos + (6 as usize)] != 97 || data[l.pos + (7 as usize)] != 110 ||
      data[l.pos + (8 as usize)] != 103 || data[l.pos + (9 as usize)] != 108 || data[l.pos + (10 as usize)] != 101 || data[l.pos + (11 as usize)] != 93) { return 0; }
  let line0: i32 = l.line; let col0: i32 = l.col; let l2: Lexer = l;
  advance_one(&l2, 35); advance_one(&l2, 91); advance_one(&l2, 110);
  advance_one(&l2, 111); advance_one(&l2, 95); advance_one(&l2, 109);
  advance_one(&l2, 97); advance_one(&l2, 110); advance_one(&l2, 103);
  advance_one(&l2, 108); advance_one(&l2, 101); advance_one(&l2, 93);
  write_next_lex_into(out, l2);
  let attr_tok_32: Token = { kind: (32 as TokenKind), line: line0, col: col0, int_val: (0 as i64), float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
  unsafe { write_tok_into(out, &attr_tok_32); }
  lexer_park_token_start(out, (0 as usize)); return 1;
}

/**
 * See implementation.
 */
export function lexer_try_interrupt_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  if (l.pos + (13 as usize) > data.length) { return 0; }
  if (data[l.pos] != 35 || data[l.pos + (1 as usize)] != 91) { return 0; }
  if (data[l.pos + (2 as usize)] != 105 || data[l.pos + (3 as usize)] != 110 || data[l.pos + (4 as usize)] != 116 ||
      data[l.pos + (5 as usize)] != 101 || data[l.pos + (6 as usize)] != 114 || data[l.pos + (7 as usize)] != 114 ||
      data[l.pos + (8 as usize)] != 117 || data[l.pos + (9 as usize)] != 112 || data[l.pos + (10 as usize)] != 116 || data[l.pos + (11 as usize)] != 93) { return 0; }
  let line0: i32 = l.line; let col0: i32 = l.col; let l2: Lexer = l;
  advance_one(&l2, 35); advance_one(&l2, 91); advance_one(&l2, 105);
  advance_one(&l2, 110); advance_one(&l2, 116); advance_one(&l2, 101);
  advance_one(&l2, 114); advance_one(&l2, 114); advance_one(&l2, 117);
  advance_one(&l2, 112); advance_one(&l2, 116); advance_one(&l2, 93);
  write_next_lex_into(out, l2);
  let attr_tok_35: Token = { kind: (35 as TokenKind), line: line0, col: col0, int_val: (0 as i64), float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
  unsafe { write_tok_into(out, &attr_tok_35); }
  lexer_park_token_start(out, (0 as usize)); return 1;
}

/**
 * See implementation.
 */
export function lexer_try_send_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  if (l.pos + (8 as usize) > data.length) { return 0; }
  if (data[l.pos] != 35 || data[l.pos + (1 as usize)] != 91) { return 0; }
  if (data[l.pos + (2 as usize)] != 115 || data[l.pos + (3 as usize)] != 101 || data[l.pos + (4 as usize)] != 110 ||
      data[l.pos + (5 as usize)] != 100 || data[l.pos + (6 as usize)] != 93) { return 0; }
  let line0: i32 = l.line; let col0: i32 = l.col; let l2: Lexer = l;
  advance_one(&l2, 35); advance_one(&l2, 91); advance_one(&l2, 115);
  advance_one(&l2, 101); advance_one(&l2, 110); advance_one(&l2, 100);
  advance_one(&l2, 93);
  write_next_lex_into(out, l2);
  let attr_tok_36: Token = { kind: (36 as TokenKind), line: line0, col: col0, int_val: (0 as i64), float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
  unsafe { write_tok_into(out, &attr_tok_36); }
  lexer_park_token_start(out, (0 as usize)); return 1;
}

/**
 * See implementation.
 */
export function lexer_try_sync_attr_into(out: *LexerResult, l: Lexer, data: u8[]): i32 {
  if (l.pos + (8 as usize) > data.length) { return 0; }
  if (data[l.pos] != 35 || data[l.pos + (1 as usize)] != 91) { return 0; }
  if (data[l.pos + (2 as usize)] != 115 || data[l.pos + (3 as usize)] != 121 || data[l.pos + (4 as usize)] != 110 ||
      data[l.pos + (5 as usize)] != 99 || data[l.pos + (6 as usize)] != 93) { return 0; }
  let line0: i32 = l.line; let col0: i32 = l.col; let l2: Lexer = l;
  advance_one(&l2, 35); advance_one(&l2, 91); advance_one(&l2, 115);
  advance_one(&l2, 121); advance_one(&l2, 110); advance_one(&l2, 99);
  advance_one(&l2, 93);
  write_next_lex_into(out, l2);
  let attr_tok_37: Token = { kind: (37 as TokenKind), line: line0, col: col0, int_val: (0 as i64), float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
  unsafe { write_tok_into(out, &attr_tok_37); }
  lexer_park_token_start(out, (0 as usize)); return 1;
}

/**
 * Whether `prev` continues a path/ident so an interior `/`+`*` is a path glob
 * (e.g. `src/*.x`, `arrow}/*.o`), not a nested block-comment opener.
 * @param prev u8 — byte immediately before a candidate slash of the nest-open sequence
 * @return i32 — 1 if path/ident continuum (suppress nest-open), else 0
 * PLATFORM: SHARED
 */
function lexer_block_comment_prev_is_path_like(prev: u8): i32 {
  // A-Z
  if (prev >= 65) {
    if (prev <= 90) {
      return 1;
    }
  }
  // a-z
  if (prev >= 97) {
    if (prev <= 122) {
      return 1;
    }
  }
  // 0-9
  if (prev >= 48) {
    if (prev <= 57) {
      return 1;
    }
  }
  // _ . } ) ] > " '
  if (prev == 95) {
    return 1;
  }
  if (prev == 46) {
    return 1;
  }
  if (prev == 125) {
    return 1;
  }
  if (prev == 41) {
    return 1;
  }
  if (prev == 93) {
    return 1;
  }
  if (prev == 62) {
    return 1;
  }
  if (prev == 34) {
    return 1;
  }
  if (prev == 39) {
    return 1;
  }
  return 0;
}

/**
 * Skip whitespace and comments from the current lexer position.
 *
 * Line comments: double-slash to end of line, and bare hash lines (not hash-bracket attrs).
 * Block comments (single-line and multi-line — one algorithm): nested block-comment
 * delimiters by head/tail depth balance (not C first-close). Below, OPEN means the
 * two-byte nest-open sequence (slash immediately followed by star) and CLOSE means
 * the two-byte nest-close sequence (star immediately followed by slash):
 *   - the outer OPEN sets depth=1; each true nest-OPEN does depth+1;
 *   - each CLOSE does depth-1; the block ends only when depth returns to 0.
 * Examples (all valid on one line): OPEN-body-CLOSE, OPEN-OPEN-CLOSE-CLOSE,
 * empty OPEN-CLOSE, and dense OPEN-OPEN-...-CLOSE-CLOSE nests.
 * Unbalanced OPENs alone leave depth>0 (unclosed) — need matching CLOSEs.
 *
 * Nest-open is path-safe (wave138 root fix):
 * - Intentional nests still open: space or star before OPEN, prose empties, dense nests.
 * - Path globs do NOT open: path-slash-star-ext, dir-slash-star-ext, brace-slash-star-ext,
 *   line-start slash-star-dot-ext (prev path-like, or next byte after OPEN is dot).
 * Unmatched bare CLOSE with no nested open still closes the outer block (depth 1 to 0).
 *
 * wave269: EOF with nesting depth > 0 is a hard diagnostic (L001 unclosed block
 * comment) at the outermost open site; sticky flag forces product parse fail.
 *
 * PLATFORM: SHARED — language lexical semantics; dual-host product matrix.
 *
 * @param lex Lexer — current position / line / col
 * @param data u8[] — full source buffer (not required to be NUL-terminated)
 * @return Lexer — advanced past whitespace and comments; unchanged on EOF
 */
// PLATFORM: SHARED — deref-assign emits no store (kind 52), so each
// return writes pos, line, and col through out. The advanced cursor is that write.
export function skip_whitespace_and_comments(out: *Lexer, lex: Lexer, data: u8[]): void {
  // 10.2 Cap tip: use u8[] .length / [] like the rest of lexer.x. The
  // knife256 peel→park→buf path SEGV'd in dep prerun (core.option) when
  // fat_hdr indirection / PAGEZERO park left a bad sp. PLATFORM: SHARED.
  if (out == 0) { return; }
  unsafe {
    out.pos = lex.pos;
    out.line = lex.line;
    out.col = lex.col;
  }
  let depth: i32 = 0;
  while (out.pos < data.length) {
    let c: u8 = data[out.pos];
    if (c == 32 || c == 9 || c == 10 || c == 13) {
      advance_one(out, c);
    } else if (c == 47 && out.pos + (1 as usize) < data.length && data[out.pos + (1 as usize)] == 47) {
      while (out.pos < data.length && data[out.pos] != 10) {
        advance_one(out, data[out.pos]);
      }
    } else if (c == 47 && out.pos + (1 as usize) < data.length && data[out.pos + (1 as usize)] == 42) {
      let open_line: i32 = out.line;
      let open_col: i32 = out.col;
      advance_one(out, 47);
      advance_one(out, 42);
      depth = 1;
      while (out.pos < data.length && depth > 0) {
        if (out.pos + (1 as usize) < data.length && data[out.pos] == 47 && data[out.pos + (1 as usize)] == 42) {
          let nest_ok: i32 = 1;
          if (out.pos > (0 as usize)) {
            let prev: u8 = data[out.pos - (1 as usize)];
            if (lexer_block_comment_prev_is_path_like(prev) != 0) {
              nest_ok = 0;
            }
          }
          if (nest_ok != 0) {
            if (out.pos + (2 as usize) < data.length) {
              if (data[out.pos + (2 as usize)] == 46) {
                nest_ok = 0;
              }
            }
          }
          if (nest_ok != 0) {
            advance_one(out, 47);
            advance_one(out, 42);
            depth = depth + 1;
          } else {
            advance_one(out, data[out.pos]);
          }
        } else if (out.pos + (1 as usize) < data.length && data[out.pos] == 42 && data[out.pos + (1 as usize)] == 47) {
          advance_one(out, 42);
          advance_one(out, 47);
          depth = depth - 1;
        } else {
          advance_one(out, data[out.pos]);
        }
      }
      if (depth > 0) {
        lexer_note_unclosed_block_comment(open_line, open_col);
      }
      depth = 0;
    } else if (c == 35) {
      if (out.pos + (1 as usize) < data.length && data[out.pos + (1 as usize)] == 91) {
        unsafe {
          out.pos = out.pos;
          out.line = out.line;
          out.col = out.col;
        }
        return;
      } else {
        while (out.pos < data.length && data[out.pos] != 10) {
          advance_one(out, data[out.pos]);
        }
      }
    } else {
      unsafe {
        out.pos = out.pos;
        out.line = out.line;
        out.col = out.col;
      }
      return;
    }
  }
  unsafe {
    out.pos = out.pos;
    out.line = out.line;
    out.col = out.col;
  }
  return;
}

// PLATFORM: SHARED — deref-assign emits no store (kind 52), so each
// return writes pos, line, and col through out. The advanced cursor is that write.
export function skip_whitespace_and_comments_buf(out: *Lexer, lex: Lexer, data: *u8, len: i32): void {
  // knife256 / 10.2 Cap tip: walk call-arg data/len directly — do not park.
  // Park tip-image reject left sp null (early return → unsynced cursor) or a
  // smashed image pointer (L003 illegal char) on first dep prerun
  // (core.option / core.mem alone). Slice twin skip_whitespace_and_comments
  // already uses u8[] without park. PLATFORM: SHARED.
  if (data == (0 as *u8)) {
    unsafe {
      out.pos = lex.pos;
      out.line = lex.line;
      out.col = lex.col;
    }
    return;
  }
  let n: i32 = len;
  if (n < 0) {
    n = 0;
  }
  let sp: *u8 = data;
  let slen: usize = n as usize;

  unsafe {
    out.pos = lex.pos;
    out.line = lex.line;
    out.col = lex.col;
  }
  // Nesting depth for block comments; 0 means not inside a block comment.
  let depth: i32 = 0;
  while (out.pos < slen) {
    let c: u8 = sp[out.pos];
    if (c == 32 || c == 9 || c == 10 || c == 13) {
      advance_one(out, c);
    } else if (c == 47 && out.pos + (1 as usize) < slen && sp[out.pos + (1 as usize)] == 47) {
      // Line comment // ...
      while (out.pos < slen && sp[out.pos] != 10) {
        advance_one(out, sp[out.pos]);
      }
    } else if (c == 47 && out.pos + (1 as usize) < slen && sp[out.pos + (1 as usize)] == 42) {
      // Block comment /* ... */ with nesting (depth counter).
      // Capture open caret before consuming the slash-star pair.
      let open_line: i32 = out.line;
      let open_col: i32 = out.col;
      advance_one(out, 47);
      advance_one(out, 42);
      depth = 1;
      while (out.pos < slen && depth > 0) {
        // Prefer path-safe /* nest-open before */ nest-close when both could match.
        if (out.pos + (1 as usize) < slen && sp[out.pos] == 47 && sp[out.pos + (1 as usize)] == 42) {
          // Decide whether this interior /* is a true nest or a path glob.
          let nest_ok: i32 = 1;
          if (out.pos > (0 as usize)) {
            let prev: u8 = sp[out.pos - (1 as usize)];
            if (lexer_block_comment_prev_is_path_like(prev) != 0) {
              nest_ok = 0;
            }
          }
          // /*.ext path globs after newline / outer open (prev not path-like).
          if (nest_ok != 0) {
            if (out.pos + (2 as usize) < slen) {
              if (sp[out.pos + (2 as usize)] == 46) {
                nest_ok = 0;
              }
            }
          }
          if (nest_ok != 0) {
            advance_one(out, 47);
            advance_one(out, 42);
            depth = depth + 1;
          } else {
            // Path glob or non-nest: consume only '/' so '*' is ordinary body text.
            advance_one(out, sp[out.pos]);
          }
        } else if (out.pos + (1 as usize) < slen && sp[out.pos] == 42 && sp[out.pos + (1 as usize)] == 47) {
          advance_one(out, 42);
          advance_one(out, 47);
          depth = depth - 1;
        } else {
          advance_one(out, sp[out.pos]);
        }
      }
      // EOF with depth > 0: unclosed block comment (body swallowed to EOF).
      // Hard diag L001 + sticky flag → product parse entry returns fail.
      if (depth > 0) {
        lexer_note_unclosed_block_comment(open_line, open_col);
      }
      depth = 0;
    } else if (c == 35) {
      // Bare # line comment; leave #[cfg]/attrs to the token scanner.
      if (out.pos + (1 as usize) < slen && sp[out.pos + (1 as usize)] == 91) {
        unsafe {
          out.pos = out.pos;
          out.line = out.line;
          out.col = out.col;
        }
        return;
      } else {
        while (out.pos < slen && sp[out.pos] != 10) {
          advance_one(out, sp[out.pos]);
        }
      }
    } else {
      unsafe {
        out.pos = out.pos;
        out.line = out.line;
        out.col = out.col;
      }
      return;
    }
  }
  unsafe {
    out.pos = out.pos;
    out.line = out.line;
    out.col = out.col;
  }
  return;

}


/**
 * Slice API for one token. Symbol is lexer_next_slice, matching the host-cc
 * seed. The name lexer_next belongs to the cold glue stub
 * (lexer_next(lex, out_tok) writes TOKEN_EOF); defining it here would replace
 * that stub at link.
 * @param lex Lexer — cursor before the next token
 * @param data u8[] — source bytes
 * @return LexerResult — next cursor, token, and token start
 * PLATFORM: SHARED
 */
// PLATFORM: SHARED — LexerResult is written through out. Link name is unchanged.
export function lexer_next_slice(out: *LexerResult, lex: Lexer, data: u8[]): void {
  lexer_span_session_reset_if_origin(lex.pos, data);
  unsafe {
    out.next_lex = lex;
  }
  skip_whitespace_and_comments(&out.next_lex, lex, data);
  // A struct-literal field taken from a pointer field CG002s on the product
  // tip (`out.next_lex`, `out.next_lex.line`). Hoist the cursor first.
  // The 72-byte image is next_lex + tok + token_start (token_start at 64),
  // the same layout `write_next_lex_into` writes. PLATFORM: SHARED.
  let nl: Lexer = out.next_lex;
  if (nl.pos >= data.length) {
    lexer_emit_eof_token(out, nl);
    return;
  }
  if (data[nl.pos] == 0) {
    lexer_emit_eof_token(out, nl);
    return;
  }
  let line0: i32 = nl.line;
  let col0: i32 = nl.col;
  let attr_out: LexerResult = {
    next_lex: nl,
    tok: { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64), float_val: 0.0, ident: (0 as *u8), ident_len: 0 },
    token_start: (0 as usize)
  };
  if (lexer_try_cfg_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  if (lexer_try_repr_c_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  if (lexer_try_repr_compatible_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  if (lexer_try_soa_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  if (lexer_try_alloc_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  if (lexer_try_used_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  if (lexer_try_naked_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  if (lexer_try_entry_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  if (lexer_try_no_mangle_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  if (lexer_try_interrupt_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  if (lexer_try_send_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  if (lexer_try_sync_attr_into(&attr_out, nl, data) != 0) {
    unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
    return;
  }
  /* See implementation. */
  lexer_next_body_into(&attr_out, nl, data);
  unsafe { memcpy((out as *u8), (&attr_out as *u8), (72 as usize)); }
  return;
}

/**
* See implementation.
* See implementation.
*/
/**
 * Optionally consume a float exponent (`e`/`E` [+-]? digits) and scale `fval`.
 * wave274 Cap residual: zero digits after `e`/`E` (optional sign) is incomplete — sticky L005
 * and return -1 (caller must not emit a silent TOKEN_FLOAT with exp=0).
 * @param l Lexer — position at optional `e`/`E`
 * @param data u8[] — full source buffer
 * @param fval f64 — significand so far
 * @param out_l *Lexer — advanced lexer (always written; past incomplete e/sign too)
 * @param out_f *f64 — scaled value on success; unchanged significand on incomplete
 * @return i32 — 0 ok (no exp or complete exp), -1 incomplete exp (L005 sticky set)
 * PLATFORM: SHARED
 */
export function lexer_apply_optional_exponent(l: Lexer, data: u8[], fval: f64, out_l: *Lexer, out_f:
*f64): i32 {
  let lex: Lexer = l;
  let cur: f64 = fval;
  if (lex.pos < data.length && (data[lex.pos] == 101 || data[lex.pos] == 69)) {
    let e_line: i32 = lex.line;
    let e_col: i32 = lex.col;
    advance_one(&lex, data[lex.pos]);
    let exp_sign: i32 = 1;
    if (lex.pos < data.length && data[lex.pos] == 45) {
      exp_sign = -1;
      advance_one(&lex, 45);
    } else {
      if (lex.pos < data.length && data[lex.pos] == 43) { advance_one(&lex, 43); }
    }
    let exp: i32 = 0;
    let exp_digits: i32 = 0;
    // wave277: allow `_` digit separators in optional exponent digits.
    while (lex.pos < data.length) {
      if ((is_digit(data[lex.pos]) != 0)) {
        let d: u8 = data[lex.pos];
        advance_one(&lex, d);
        exp = exp * 10 + (d - 48);
        exp_digits = exp_digits + 1;
      } else if (lexer_is_digit_sep(data, lex.pos, 0) != 0) {
        advance_one(&lex, 95);
      } else {
        break;
      }
    }
    // wave278: invalid `_` in optional exp digits → sticky L008 (caller emits EOF).
    if (lex.pos < data.length && data[lex.pos] == 95) {
      lexer_note_invalid_digit_sep(lex.line, lex.col);
      out_l[0] = lex;
      out_f[0] = cur;
      return -1;
    }
    // wave274: `1e` / `1e+` / `1.5e-` with zero digits was silent exp=0 (wrong TOKEN_FLOAT).
    if (exp_digits == 0) {
      lexer_note_incomplete_exp(e_line, e_col);
      out_l[0] = lex;
      out_f[0] = cur;
      return -1;
    }
    exp = exp * exp_sign;
    // lexer_emit_float_token re-parses the parked bytes. An f64 binop assign
    // here is codegen error[CG002] and drops the whole lexer module.
    // PLATFORM: SHARED.
    if (exp == 0) { cur = fval; }
  }
  out_l[0] = lex;
  out_f[0] = cur;
  return 0;
}

/** Exported function `lexer_next_body_into`.
 * Implements `lexer_next_body_into`.
 * @param out *LexerResult
 * @param l Lexer
 * @param data u8[]
 * @return void
 */

/**
 * knife256 / 10.2: tip may evaluate call args before prior stores to the same
 * *LexerResult. Separate functions force store-then-load sequencing for the
 * ident start parked in out.token_start. PLATFORM: SHARED.
 */
// tip PE Win XT001: out.token_start field assign fails check_block.
// token_start @64 after Lexer(16)+Token(48). PLATFORM: SHARED.
function lexer_park_token_start(out: *LexerResult, pos: usize): void {
  unsafe {
    let p: usize = pos;
    memcpy((out as *u8) + (64 as usize), (&p as *u8), (8 as usize));
  }
}
function lexer_parked_token_start(out: *LexerResult): usize {
  let p: usize = 0;
  unsafe {
    memcpy((&p as *u8), (out as *u8) + (64 as usize), (8 as usize));
  }
  return p;
}

/**
 * Consume data[lex.pos] in a separate frame and return that byte.
 *
 * In the same frame as `data: u8[]`, `let d: u8 = data[l.pos]` is lowered
 * so d shares the Fat* slot of data; the store clobbers the slice pointer
 * and the next `data.length` / `data[i]` access SEGV. A callee keeps the
 * caller's Fat* intact. PLATFORM: SHARED.
 */
function lexer_take_byte(lex: *Lexer, data: u8[]): u8 {
  let d: u8 = data[lex.pos];
  advance_one(lex, d);
  return d;
}

/**
 * Emit TOKEN_INT through out in a small frame.
 *
 * In lexer_next_body_into's huge frame, `let tok: Token = { kind: 80, int_val: ival, ... }`
 * plus write_tok_into can leave *out.tok.kind=0 (same slot-alias as try_keyword).
 * A callee keeps the literal and the field/copy stores together. PLATFORM: SHARED.
 */
/**
 * Emit TOKEN_EOF through out in a small frame.
 *
 * In lexer_next_impl's frame, `let t: Token = { kind: 0, ... }` is stored
 * at one slot (e.g. -0xe0) but write_tok_into(out, t) reads another
 * (e.g. -0x70). The parser then sees a garbage kind at end-of-file
 * (42 / a stack pointer) instead of TOKEN_EOF=0 and re-peeks forever.
 * Same slot-alias class as lexer_write_simple_token / lexer_emit_int_token.
 * A callee keeps the literal and the copy in one small frame.
 * PLATFORM: SHARED.
 */
function lexer_emit_eof_token(out: *LexerResult, l: Lexer): void {
  if (out == 0) { return; }
  let tok: Token = { kind: (0 as TokenKind), line: l.line, col: l.col, int_val: (0 as i64),
    float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
  write_next_lex_into(out, l);
  unsafe { write_tok_into(out, &tok); }
}

function lexer_emit_int_token(out: *LexerResult, l: Lexer, start: usize, line0: i32, col0: i32, ival: i64): void {
  let tok: Token = { kind: (80 as TokenKind), line: line0, col: col0, int_val: ival,
    float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
  write_next_lex_into(out, l);
  unsafe { write_tok_into(out, &tok); }
  lexer_park_token_start(out, start);
}

/**
 * Park the number-literal start and seed tok.line / tok.col from the
 * reliable Lexer fields, in a small frame. Later huge-frame reloads of
 * start / line0 / col0 alias. PLATFORM: SHARED.
 */
function lexer_begin_number_span(out: *LexerResult, start: usize, line0: i32, col0: i32): void {
  if (out == 0) { return; }
  let tok: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
    float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
  unsafe { write_tok_into(out, &tok); }
  lexer_park_token_start(out, start);
}

function lexer_seeded_token_line(out: *LexerResult): i32 {
  let v: i32 = 0;
  unsafe { memcpy((&v as *u8), (out as *u8) + (20 as usize), (4 as usize)); }
  return v;
}

function lexer_seeded_token_col(out: *LexerResult): i32 {
  let v: i32 = 0;
  unsafe { memcpy((&v as *u8), (out as *u8) + (24 as usize), (4 as usize)); }
  return v;
}

/**
 * Divide `fval` by ten once.
 *
 * A while-body divide is emitted as integer `idiv`. PLATFORM: SHARED.
 */
function lexer_span_div10(fval: f64): f64 {
  let ten: i32 = 10;
  let next: f64 = fval / (ten as f64);
  return next;
}

/**
 * Scale `fval` by ten to the power of `exp`. A negative exp divides.
 *
 * `steps` counts tail calls with `steps + 1`. A while-body `i = i + 1` in
 * the exponent scan, and an unbounded `exp - 1` recursion, both blow the
 * Windows stack (STATUS_STACK_OVERFLOW, exit 253) on `1e2` / `1.5e2` /
 * `1e-1`. f64 overflows near 1e308, so 400 steps is enough and finite.
 * PLATFORM: SHARED. WINDOWS is where the unbounded recursion was measured.
 */
function lexer_span_apply_exp(fval: f64, exp: i32, steps: i32): f64 {
  if (exp <= 0) { return fval; }
  if (steps >= 400) { return fval; }
  if (exp > 400) { return lexer_span_apply_exp(fval, 400, steps + 1); }
  let ten: i32 = 10;
  let next: f64 = fval * (ten as f64);
  let rest: i32 = exp - 1;
  let nsteps: i32 = steps + 1;
  return lexer_span_apply_exp(next, rest, nsteps);
}

/**
 * Divide `fval` by ten, `mag` times. `mag` stays non-negative.
 *
 * A negative `exp` argument did not reach this callee intact on the Windows
 * tip, so the minus sign stays in the caller and only the magnitude is passed.
 * PLATFORM: SHARED.
 */
function lexer_span_apply_div(fval: f64, mag: i32, steps: i32): f64 {
  if (mag <= 0) { return fval; }
  if (steps >= 400) { return fval; }
  if (mag > 400) { return lexer_span_apply_div(fval, 400, steps + 1); }
  let ten: i32 = 10;
  let next: f64 = fval / (ten as f64);
  let rest: i32 = mag - 1;
  let nsteps: i32 = steps + 1;
  return lexer_span_apply_div(next, rest, nsteps);
}

/**
 * Read exponent digits at data[i, end) into `exp`.
 *
 * Tail call passes `i + 1`, same shape as the significand walk. Do not
 * store `i = i + 1` in a while: that form does not advance on the Windows
 * product and the following scale recursion never returns.
 * `_` (byte 95) is skipped. Magnitude stops at 400. PLATFORM: SHARED.
 */
function lexer_span_exp_mag(data: u8[], end: usize, i: usize, exp: i32): i32 {
  if (exp > 400) { return 400; }
  if (i >= end || i >= data.length) { return exp; }
  if (data[i] == 95) {
    return lexer_span_exp_mag(data, end, i + 1, exp);
  }
  if ((is_digit(data[i]) != 0)) {
    let d: i32 = data[i] - 48;
    let next: i32 = exp * 10 + d;
    return lexer_span_exp_mag(data, end, i + 1, next);
  }
  return exp;
}

/**
 * Parse the exponent at data[i, end) and scale `fval`.
 * `i` is the byte after `e`/`E`. Digit math stays integer. PLATFORM: SHARED.
 */
function lexer_span_finish_exp(data: u8[], end: usize, i: usize, fval: f64): f64 {
  if (i < end && i < data.length && data[i] == 45) {
    let mag: i32 = lexer_span_exp_mag(data, end, i + 1, 0);
    return lexer_span_apply_div(fval, mag, 0);
  }
  if (i < end && i < data.length && data[i] == 43) {
    let mag: i32 = lexer_span_exp_mag(data, end, i + 1, 0);
    return lexer_span_apply_exp(fval, mag, 0);
  }
  let mag: i32 = lexer_span_exp_mag(data, end, i, 0);
  return lexer_span_apply_exp(fval, mag, 0);
}

/**
 * Parse fraction digits at data[i, end).
 *
 * Digits scale the significand by ten. Each digit divides once on the way
 * back, after a trailing exponent (if any) has been applied to that integer
 * significand. `_` (byte 95) is skipped. PLATFORM: SHARED.
 */
function lexer_span_frac(data: u8[], end: usize, i: usize, fval: f64): f64 {
  if (i >= end || i >= data.length) { return fval; }
  if (data[i] == 95) {
    return lexer_span_frac(data, end, i + 1, fval);
  }
  if ((is_digit(data[i]) != 0)) {
    let ten: i32 = 10;
    let dig: i32 = data[i] - 48;
    let next: f64 = fval * (ten as f64) + (dig as f64);
    let deeper: f64 = lexer_span_frac(data, end, i + 1, next);
    return lexer_span_div10(deeper);
  }
  if (i < end && (data[i] == 101 || data[i] == 69)) {
    return lexer_span_finish_exp(data, end, i + 1, fval);
  }
  return fval;
}

/**
 * Re-parse a float literal from data[i, end) in a small frame.
 *
 * Do not take the already-folded fval / start / line0 / col0 from
 * lexer_next_body_into: those huge-frame slots alias, and the 8-arg
 * Win64 call also only reserved 0x20 of shadow so stack args shift by 8.
 * Each significand step is a let of `fval * (ten as f64) + (dig as f64)`
 * and a tail call. A while-body store of that sum is emitted as integer
 * `add`, and assigning the sum back to `fval` is codegen error[CG002].
 * Ten comes from an i32 local: a ten-dot-zero literal still folds to zero.
 * PLATFORM: SHARED. WINDOWS is where the wrong slots and the shift were measured.
 */
function lexer_parse_float_span(data: u8[], end: usize, i: usize, fval: f64): f64 {
  if (i >= end || i >= data.length) { return fval; }
  if (data[i] == 95) {
    return lexer_parse_float_span(data, end, i + 1, fval);
  }
  if ((is_digit(data[i]) != 0)) {
    let ten: i32 = 10;
    let dig: i32 = data[i] - 48;
    let next: f64 = fval * (ten as f64) + (dig as f64);
    return lexer_parse_float_span(data, end, i + 1, next);
  }
  if (i < end && data[i] == 46) {
    return lexer_span_frac(data, end, i + 1, fval);
  }
  if (i < end && (data[i] == 101 || data[i] == 69)) {
    return lexer_span_finish_exp(data, end, i + 1, fval);
  }
  return fval;
}

/**
 * Emit TOKEN_FLOAT through out in a small frame.
 *
 * lexer_next_body_into is a huge frame. `let tok: Token = { kind: 81, float_val: fval, ... }`
 * plus write_tok_into can write a garbage kind into *out (same slot-alias as
 * lexer_emit_int_token / ident-or-keyword). gdb on `let x: f32 = 0.0` showed
 * official tok.kind=67632 after the float next, so parse_body_lets_into left
 * init_handled=0 and dropped the function (funcs=0 / CG002).
 *
 * After the kind fix, start / line / col / float_val were still wrong: the
 * 8-scalar Win64 call loaded aliased huge-frame slots for args 5–8, and the
 * caller only reserved 0x20 so those stack args shifted by one slot at entry.
 * Re-parse the already-consumed span (parked + seeded at the first digit or
 * leading dot from the reliable Lexer fields) and write tok in this callee.
 * At most four arguments, all in registers. PLATFORM: SHARED.
 * WINDOWS is where the garbage kind, bad slots, and stack shift were measured.
 */
function lexer_emit_float_token(out: *LexerResult, lex: *Lexer, data: u8[]): void {
  if (out == 0 || lex == 0) { return; }
  let end_pos: usize = 0;
  let end_line: i32 = 1;
  let end_col: i32 = 1;
  unsafe {
    end_pos = lex.pos;
    end_line = lex.line;
    end_col = lex.col;
  }
  let start: usize = lexer_parked_token_start(out);
  let line0: i32 = lexer_seeded_token_line(out);
  let col0: i32 = lexer_seeded_token_col(out);
  let zero: f64 = 0;
  let fval: f64 = lexer_parse_float_span(data, end_pos, start, zero);
  let l: Lexer = { pos: end_pos, line: end_line, col: end_col };
  let tok: Token = { kind: (81 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
    float_val: fval, ident: (0 as *u8), ident_len: 0 };
  write_next_lex_into(out, l);
  unsafe { write_tok_into(out, &tok); }
  lexer_park_token_start(out, start);
}

/**
 * Emit TOKEN_IDENT through out in a small frame.
 *
 * lexer_next_body_into is a huge frame. `&out.tok` plus the saved line/col
 * slots were not the official LexerResult.tok / line / col at the call
 * (gdb: dest was a temp, rdx a stack pointer, r8 the parked start pos).
 * lexer_write_ident_token then stored the ident image off to the side, so
 * tok stayed the previous keyword (false P014 on `let x`). write_tok_into
 * already memcpy's the 48-byte Token through *LexerResult; use that from a
 * small callee, same class as lexer_emit_int_token / lexer_emit_eof_token.
 * PLATFORM: SHARED. WINDOWS is where the dest/arg alias was measured.
 */
/**
 * Emit TOKEN_STRING through out in a small frame.
 *
 * lexer_next_body_into is a huge frame. After the close-quote scan, the
 * locals start / line0 / col0 / slen alias, so write_tok_into stores a
 * correct kind=130 with garbage line / col / ident_len, and
 * lexer_park_token_start writes 0 (or a stack pointer) as token_start.
 * gdb of `const option = import("core.option");` on the Windows work
 * copy showed kind=130, token_start=0, ident_len=34 (the close-quote
 * index), line=34, col a stack pointer. The import keyword itself is
 * TOKEN_IMPORT=53. Parse then skips at the semicolon (P001, num_funcs=0).
 *
 * Park the content start and seed line/col at the opening quote from the
 * reliable Lexer fields (lexer_begin_number_span), then finish here:
 * ident_len = close_pos - parked_start, consume the close quote, write
 * tok, and re-park start. At most two arguments, both in registers.
 * PLATFORM: SHARED. WINDOWS is where the bad STRING slots were measured.
 */
function lexer_emit_string_token(out: *LexerResult, lex: *Lexer): void {
  if (out == 0 || lex == 0) { return; }
  let end_pos: usize = 0;
  let end_line: i32 = 1;
  let end_col: i32 = 1;
  unsafe {
    end_pos = lex.pos;
    end_line = lex.line;
    end_col = lex.col;
  }
  let start: usize = lexer_parked_token_start(out);
  let line0: i32 = lexer_seeded_token_line(out);
  let col0: i32 = lexer_seeded_token_col(out);
  let slen: i32 = (end_pos - start) as i32;
  let l: Lexer = { pos: end_pos + (1 as usize), line: end_line, col: end_col + 1 };
  let tok: Token = { kind: (130 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
    float_val: 0.0, ident: (0 as *u8), ident_len: slen };
  write_next_lex_into(out, l);
  unsafe { write_tok_into(out, &tok); }
  lexer_park_token_start(out, start);
}

function lexer_emit_ident_token(out: *LexerResult, line0: i32, col0: i32, nlen: i32): void {
  if (out == 0) { return; }
  let tok: Token = { kind: (59 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
    float_val: 0.0, ident: (0 as *u8), ident_len: nlen };
  unsafe { write_tok_into(out, &tok); }
}

/**
 * Finish an identifier-or-keyword token in a small frame.
 *
 * In lexer_next_body_into's huge frame the Token init was stored at one
 * slot (e.g. -0xc10) while try_keyword(&tok), `kind_i = tok.kind`, and
 * write_tok_into(out, tok) used another (e.g. -0x280). Keywords hid the
 * bug because try_keyword wrote kind into the read slot. A following
 * ident left that slot holding the previous keyword (kind=2 `let`), so
 * kind_i != 0 and write_tok_into re-emitted `let` as the binding name
 * (false P014). Keep the Token, the kind test, and the store together
 * here; the caller only passes *LexerResult plus start/span/line/col.
 * PLATFORM: SHARED. WINDOWS is where the two-slot alias was measured.
 *
 * Darwin product compared the first 8 bytes of this Token with 0. line is
 * already stored, so a kind of 0 was not zero and the ident emitter never
 * ran. An i32 helper compares only the kind word.
 */
function lexer_kind_is_unset(kind: i32): i32 {
  if (kind == 0) {
    return 1;
  }
  return 0;
}

function lexer_emit_ident_or_keyword(out: *LexerResult, data: u8[], start: usize, span_len: usize, line0: i32, col0: i32): void {
  if (out == 0) { return; }
  let tok: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
    float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
  try_keyword(&tok, data, start, span_len, line0, col0);
  let kind_i: i32 = tok.kind as i32;
  if (lexer_kind_is_unset(kind_i) != 0) {
    lexer_emit_ident_token(out, line0, col0, (span_len as i32));
  } else {
    unsafe { write_tok_into(out, &tok); }
  }
}

/**
 * Lex a leading-dot float (`.5`, `.5e-1`) in a small frame.
 *
 * lexer_next_body_into is a huge frame. The arm's `start` / `line0` /
 * `col0` locals were allocated on top of the still-live Lexer and the
 * `data` fat pointer (fp+0x18 and fp+0x28). The next `data.length` load
 * dereferenced the source column and SIGSEGV'd. Digit-first floats
 * (`0.5`, `1.5`, `1.`) use high slots and already compile. Scan here,
 * then emit through lexer_emit_float_token, which re-parses the parked
 * span. At most three arguments. PLATFORM: SHARED.
 */
function lexer_emit_leading_dot_float(out: *LexerResult, l: Lexer, data: u8[]): void {
  if (out == 0) { return; }
  lexer_begin_number_span(out, l.pos, l.line, l.col);
  advance_one(&l, 46);
  let fval: f64 = 0.0;
  let ld_dig: u8 = 0;
  while (l.pos < data.length) {
    if ((is_digit(data[l.pos]) != 0)) {
      // Store the digit in its own statement so the cursor advances once.
      // PLATFORM: SHARED.
      ld_dig = lexer_take_byte(&l, data);
    } else if (lexer_is_digit_sep(data, l.pos, 0) != 0) {
      advance_one(&l, 95);
    } else {
      break;
    }
  }
  if (l.pos < data.length && data[l.pos] == 95) {
    lexer_note_invalid_digit_sep(l.line, l.col);
    let line0: i32 = lexer_seeded_token_line(out);
    let col0: i32 = lexer_seeded_token_col(out);
    let tok_eof_sep: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
      float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok_eof_sep); }
    lexer_park_token_start(out, lexer_parked_token_start(out));
    return;
  }
  // Value is re-parsed from the parked span. Read ld_dig so the
  // lexer_take_byte store stays live. PLATFORM: SHARED.
  if (ld_dig == 95) { ld_dig = 0; }
  if (lexer_apply_optional_exponent(l, data, fval, &l, &fval) != 0) {
    let line0: i32 = lexer_seeded_token_line(out);
    let col0: i32 = lexer_seeded_token_col(out);
    let tok_eof: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
      float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok_eof); }
    lexer_park_token_start(out, lexer_parked_token_start(out));
    return;
  }
  if (l.pos < data.length && (is_alpha(data[l.pos]) != 0)) {
    lexer_note_invalid_type_suffix(l.line, l.col);
    let line0: i32 = lexer_seeded_token_line(out);
    let col0: i32 = lexer_seeded_token_col(out);
    let tok_eof_sfx: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
      float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok_eof_sfx); }
    lexer_park_token_start(out, lexer_parked_token_start(out));
    return;
  }
  lexer_emit_float_token(out, &l, data);
}

/**
 * Zero the cursor byte index with an 8-byte store.
 *
 * The ident span cannot build a fresh Lexer literal: tip-aside reports
 * XP001 at 0:0 for that literal inside lexer_lex_ident_or_keyword_span.
 * Copy the incoming cursor, then overwrite pos here.
 * @param scan *Lexer — cursor; null returns without writing
 * @return void
 * PLATFORM: SHARED.
 */
function lexer_plant_pos0(scan: *Lexer): void {
  if (scan == 0) { return; }
  let z: usize = 0;
  unsafe { memcpy((scan as *u8), &z as *u8, 8); }
}

/**
 * Plant line 1 and column 1 with 4-byte stores.
 *
 * A widened i32 field store smashes the neighbor. Same 4-byte shape as
 * advance_one.
 * @param scan *Lexer — cursor; null returns without writing
 * @return void
 * PLATFORM: SHARED.
 */
function lexer_plant_origin(scan: *Lexer): void {
  if (scan == 0) { return; }
  let line1: i32 = 1;
  let col1: i32 = 1;
  unsafe {
    memcpy((scan as *u8) + 8, &line1 as *u8, 4);
    memcpy((scan as *u8) + 12, &col1 as *u8, 4);
  }
}

/**
 * Load one i32 cursor word.
 *
 * Offset 8 is line and offset 12 is column. A field load of that i32 is
 * eight bytes wide, so the neighbor rides along. Copy four bytes.
 * @param scan *Lexer — cursor; null returns 1
 * @param off usize — 8 for line, 12 for column
 * @return i32 — the four bytes at that offset
 * PLATFORM: SHARED.
 */
function lexer_load_cursor_i32(scan: *Lexer, off: usize): i32 {
  let v: i32 = 1;
  if (scan == 0) { return 1; }
  unsafe { memcpy(&v as *u8, (scan as *u8) + off, 4); }
  return v;
}

/**
 * Walk a cursor until pos reaches end_pos.
 *
 * Counts newlines with advance_one. A while-body `i = i + 1` does not
 * advance on the Windows product.
 * @param scan *Lexer — cursor; null returns
 * @param data u8[] — source bytes
 * @param end_pos usize — stop when scan.pos reaches this index
 * @return void
 * PLATFORM: SHARED. WINDOWS is where the while-body increment was measured.
 */
function lexer_walk_to_pos(scan: *Lexer, data: u8[], end_pos: usize): void {
  if (scan == 0) { return; }
  while (scan.pos < end_pos && scan.pos < data.length) {
    advance_one(scan, data[scan.pos]);
  }
}

/**
 * Plant an absolute byte index with an 8-byte store.
 * @param scan *Lexer — cursor; null returns without writing
 * @param pos usize — byte index to store at offset 0
 * @return void
 * PLATFORM: SHARED.
 */
function lexer_plant_pos(scan: *Lexer, pos: usize): void {
  if (scan == 0) { return; }
  unsafe { memcpy((scan as *u8), &pos as *u8, 8); }
}

/**
 * Plant line and column with 4-byte stores.
 * @param scan *Lexer — cursor; null returns without writing
 * @param line_n i32 — 1-based line
 * @param col_n i32 — 1-based column
 * @return void
 * PLATFORM: SHARED.
 */
function lexer_plant_line_col(scan: *Lexer, line_n: i32, col_n: i32): void {
  if (scan == 0) { return; }
  unsafe {
    memcpy((scan as *u8) + 8, &line_n as *u8, 4);
    memcpy((scan as *u8) + 12, &col_n as *u8, 4);
  }
}

/**
 * Data address of a source slice.
 *
 * The Win64 product passes u8[] as a pointer to the fat struct. That
 * pointer is a fresh stack slot on every lexer_next_buf call, so it
 * cannot be the cache key. The first word of the fat struct is the
 * source buffer and stays put for the whole file.
 * @param data u8[] — source bytes
 * @return usize — buffer address, or 0
 * PLATFORM: SHARED. WINDOWS is where the fat slot moved per token.
 */
function lexer_span_buf_ptr(data: u8[]): usize {
  let fat: usize = 0;
  let p: usize = 0;
  unsafe { memcpy(&fat as *u8, &data as *u8, 8); }
  if (fat == 0) { return 0; }
  unsafe { memcpy(&p as *u8, fat as *u8, 8); }
  return p;
}

/**
 * Forget the span cursor at the start of a lex.
 *
 * lexer_next is called once per token. pos is 0 only on the first token
 * of a buffer. Later tokens keep the cache, so each source byte is counted
 * on at most one identifier.
 * @param pos usize — trusted lexer pos at lex entry
 * @param data u8[] — source bytes about to be lexed
 * @return void
 * PLATFORM: SHARED.
 */
function lexer_span_session_reset_if_origin(pos: usize, data: u8[]): void {
  if (pos != 0) { return; }
  g_lexer_span_ptr = lexer_span_buf_ptr(data);
  g_lexer_span_len = data.length;
  g_lexer_span_pos = 0;
  g_lexer_span_line = 1;
  g_lexer_span_col = 1;
  g_lexer_span_start = 0;
  g_lexer_span_start_line = 1;
  g_lexer_span_start_col = 1;
  g_lexer_span_start_valid = 0;
}

/**
 * Remember the cursor just past the identifier that was counted.
 * @param scan *Lexer — cursor on the byte after the identifier; null returns
 * @param data u8[] — source bytes
 * @return void
 * PLATFORM: SHARED.
 */
function lexer_span_cache_store(scan: *Lexer, data: u8[]): void {
  if (scan == 0) { return; }
  g_lexer_span_ptr = lexer_span_buf_ptr(data);
  g_lexer_span_len = data.length;
  g_lexer_span_pos = scan.pos;
  g_lexer_span_line = lexer_load_cursor_i32(scan, 8);
  g_lexer_span_col = lexer_load_cursor_i32(scan, 12);
}

/**
 * Lex one identifier or keyword in a small frame.
 *
 * lexer_next_body_into is a huge frame. By the time this call runs, l.line
 * is already a pointer high half (about 0x7FF6, printed as 32759) and l.col
 * is 0. l.pos still indexes the source byte. Do not read l.line or l.col.
 * Do not walk [0, l.pos) on every identifier: that recounts the file once
 * per identifier. Continue from the cached cursor when this is the same
 * buffer and pos did not move backward. A repeat of the saved start
 * reuses that line and column. Otherwise count from byte 0 once.
 * Do not write a Lexer literal in this function: tip-aside reports XP001
 * at 0:0 for that literal here.
 * @param out *LexerResult — result image; null returns without writing
 * @param l Lexer — cursor on the first identifier byte; only l.pos is trusted
 * @param data u8[] — source bytes for this file
 * @return void
 * PLATFORM: SHARED. WINDOWS is where the huge-frame line word was measured.
 */
function lexer_lex_ident_or_keyword_span(out: *LexerResult, l: Lexer, data: u8[]): void {
  if (out == 0) { return; }
  // Copy, then overwrite. A Lexer literal in this function is XP001 on
  // tip-aside. PLATFORM: SHARED.
  let scan: Lexer = l;
  let ptr: usize = lexer_span_buf_ptr(data);
  let same: i32 = 0;
  if (ptr == g_lexer_span_ptr && data.length == g_lexer_span_len) {
    same = 1;
  }
  // The product lexes an identifier, then asks for that same first byte
  // again. The end cursor is already past it, so a backward check would
  // recount the file. The saved start is that byte. PLATFORM: SHARED.
  let reuse: i32 = 0;
  if (same != 0 && g_lexer_span_start_valid != 0 && l.pos == g_lexer_span_start) {
    reuse = 1;
  }
  let line_n: i32 = 1;
  let col_n: i32 = 1;
  if (reuse != 0) {
    line_n = g_lexer_span_start_line;
    col_n = g_lexer_span_start_col;
    lexer_plant_line_col(&scan, line_n, col_n);
  } else {
    let follow: i32 = 0;
    if (same != 0 && l.pos >= g_lexer_span_pos) {
      follow = 1;
    }
    if (follow == 0) {
      lexer_plant_pos0(&scan);
      lexer_plant_origin(&scan);
    } else {
      lexer_plant_pos(&scan, g_lexer_span_pos);
      lexer_plant_line_col(&scan, g_lexer_span_line, g_lexer_span_col);
    }
    lexer_walk_to_pos(&scan, data, l.pos);
    line_n = lexer_load_cursor_i32(&scan, 8);
    col_n = lexer_load_cursor_i32(&scan, 12);
    g_lexer_span_start = l.pos;
    g_lexer_span_start_line = line_n;
    g_lexer_span_start_col = col_n;
    g_lexer_span_start_valid = 1;
  }
  lexer_begin_number_span(out, l.pos, line_n, col_n);
  let c0: u8 = 0;
  if (l.pos < data.length) {
    c0 = data[l.pos];
  }
  advance_one(&scan, c0);
  while (scan.pos < data.length && (is_alnum_underscore(data[scan.pos]) != 0)) {
    advance_one(&scan, data[scan.pos]);
  }
  lexer_span_cache_store(&scan, data);
  let start_parked: usize = lexer_parked_token_start(out);
  let span_len: usize = scan.pos - start_parked;
  write_next_lex_into(out, scan);
  let line0: i32 = lexer_seeded_token_line(out);
  let col0: i32 = lexer_seeded_token_col(out);
  lexer_emit_ident_or_keyword(out, data, start_parked, span_len, line0, col0);
  lexer_park_token_start(out, start_parked);
}

export function lexer_next_body_into(out: *LexerResult, l: Lexer, data: u8[]): void {
  // tip PE Ubuntu: do NOT take (&data as *u8) / rewrite the u8[] fat here —
  // tip PE then treats later data[i] as *Fat and SEGV (ASCII-as-ptr). Cap tip
  // ecdb indexes u8[] cleanly with no park block; Track L peel uses
  // lexer_next_buf_into (park prefer lives there). PLATFORM: SHARED.
  let c: u8 = data[l.pos];
  /* See implementation. */
  if (lexer_try_cfg_attr_into(out, l, data) != 0) {
    return;
  }
  if (lexer_try_repr_c_attr_into(out, l, data) != 0) {
    return;
  }
  if (lexer_try_repr_compatible_attr_into(out, l, data) != 0) {
    return;
  }
  if (lexer_try_soa_attr_into(out, l, data) != 0) {
    return;
  }
  if (lexer_try_alloc_attr_into(out, l, data) != 0) {
    return;
  }
  if (lexer_try_used_attr_into(out, l, data) != 0) {
    return;
  }
  if (lexer_try_naked_attr_into(out, l, data) != 0) {
    return;
  }
  if (lexer_try_entry_attr_into(out, l, data) != 0) {
    return;
  }
  if (lexer_try_no_mangle_attr_into(out, l, data) != 0) {
    return;
  }
  if (lexer_try_interrupt_attr_into(out, l, data) != 0) {
    return;
  }
  if (lexer_try_send_attr_into(out, l, data) != 0) {
    return;
  }
  if (lexer_try_sync_attr_into(out, l, data) != 0) {
    return;
  }
  /* wave271 Cap residual: double-quoted string; EOF without closer → L002 hard diag.
   * Multi-line strings remain valid when a closing quote appears later in the file.
   * wave281: escape validation — product set `\n \t \r \0 \\ \" \xHH` only; else sticky L010. */
  if (c == 34) {
    let line0: i32 = l.line;
    let col0: i32 = l.col;
    let start: usize = l.pos + (1 as usize);
    // Park content start and seed line/col from reliable Lexer fields.
    // Later huge-frame reloads of start/line0/col0/slen alias.
    // PLATFORM: SHARED.
    lexer_begin_number_span(out, l.pos + (1 as usize), l.line, l.col);
    advance_one(&l, 34);
    while (l.pos < data.length && data[l.pos] != 34) {
      if (data[l.pos] == 92) {
        // Lone `\` at EOF (no next byte): fall through to L002 unclosed path below.
        if (l.pos + (1 as usize) >= data.length) {
          advance_one(&l, 92);
          continue;
        }
        // wave281: validate escape; invalid → sticky L010 + TOKEN_EOF (not silent keep).
        let esc_line: i32 = l.line;
        let esc_col: i32 = l.col;
        advance_one(&l, 92);
        let e: u8 = data[l.pos];
        // Single-char escapes: \n \t \r \0 \\ \"
        if (e == 110 || e == 116 || e == 114 || e == 48 || e == 92 || e == 34) {
          advance_one(&l, e);
          continue;
        }
        // Hex escape `\xHH` — require two hex digits after `x`.
        if (e == 120) {
          if (l.pos + (2 as usize) < data.length && (is_hex_digit(data[l.pos + (1 as usize)]) != 0) && (is_hex_digit(data[l.pos + (2 as usize)]) != 0)) {
            advance_one(&l, 120);
            advance_one(&l, data[l.pos]);
            advance_one(&l, data[l.pos]);
            continue;
          }
          lexer_note_invalid_escape(esc_line, esc_col);
          let tok_eof_hex: Token = { kind: (0 as TokenKind), line: esc_line, col: esc_col, int_val: (0 as i64),
            float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
          write_next_lex_into(out, l);
          unsafe { write_tok_into(out, &tok_eof_hex); }
          lexer_park_token_start(out, start);
          return;
        }
        lexer_note_invalid_escape(esc_line, esc_col);
        let tok_eof_esc: Token = { kind: (0 as TokenKind), line: esc_line, col: esc_col, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_esc); }
        lexer_park_token_start(out, start);
        return;
      }
      advance_one(&l, data[l.pos]);
    }
    if (l.pos >= data.length) {
      // wave271: silent TOKEN_EOF here swallowed the rest of the module (no main / soft P001).
      lexer_note_unclosed_string(line0, col0);
      let tok_eof: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
        float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok_eof); }
      lexer_park_token_start(out, start);
      return;
    }
    lexer_emit_string_token(out, &l);
    return;
  }
  if ((is_alpha(c) != 0)) {
    // Huge-frame line/col lets alias on Windows. Scan in a small callee.
    // PLATFORM: SHARED.
    lexer_lex_ident_or_keyword_span(out, l, data);
    return;
  }
  if ((is_digit(c) != 0)) {
    let start: usize = l.pos;
    let line0: i32 = l.line;
    let col0: i32 = l.col;
    let ival: i64 = 0;
    // Park start and seed line/col from the Lexer fields (those slots are
    // reliable). Later huge-frame reloads of start/line0/col0 alias.
    // PLATFORM: SHARED.
    lexer_begin_number_span(out, l.pos, l.line, l.col);
    advance_one(&l, c);
    if (c == 48 && l.pos < data.length && (data[l.pos] == 120 || data[l.pos] == 88)) {
      // wave273 Cap residual: `0x`/`0X` requires ≥1 hex digit. Zero digits was silent
      // TOKEN_INT(0) (wrong) or left a following letter that soft-dropped the function (P001).
      advance_one(&l, data[l.pos]);
      let hval: u64 = (0 as u64);
      let hex_digits: i32 = 0;
      // wave277: allow `_` digit separators between hex digits (`0x2_A`, `0x_FF`).
      while (l.pos < data.length) {
        if ((is_hex_digit(data[l.pos]) != 0)) {
          // Pin-egg `*` is mul w, so `hval * 16` drops bits above 32.
          // `<<` and `+` stay 64-bit. PLATFORM: SHARED.
          hval = (hval << 4) + (hex_digit_value(lexer_take_byte(&l, data)) as u64);
          hex_digits = hex_digits + 1;
        } else if (lexer_is_digit_sep(data, l.pos, 1) != 0) {
          advance_one(&l, 95);
        } else {
          break;
        }
      }
      // wave278: `_` not followed by hex digit → sticky L008 (not soft XP003 / L004-only).
      if (l.pos < data.length && data[l.pos] == 95) {
        lexer_note_invalid_digit_sep(l.line, l.col);
        let tok_eof_sep: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_sep); }
        lexer_park_token_start(out, start);
        return;
      }
      if (hex_digits == 0) {
        lexer_note_incomplete_hex(line0, col0);
        let tok_eof: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof); }
        lexer_park_token_start(out, start);
        return;
      }
      // wave279: alphabetic type suffix after complete numeric → sticky L009 (not soft XP003).
      if (l.pos < data.length && (is_alpha(data[l.pos]) != 0)) {
        lexer_note_invalid_type_suffix(l.line, l.col);
        let tok_eof_sfx: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_sfx); }
        lexer_park_token_start(out, start);
        return;
      }
      lexer_emit_int_token(out, l, start, line0, col0, hval as i64);
      return;
    }
    // wave276 Cap residual: `0b`/`0B` binary integer (mirror hex L004 path).
    // Prior: INT(0)+IDENT → soft XP003 parse-skip. Zero bin digits → sticky L006.
    if (c == 48 && l.pos < data.length && (data[l.pos] == 98 || data[l.pos] == 66)) {
      advance_one(&l, data[l.pos]);
      let bval: u64 = (0 as u64);
      let bin_digits: i32 = 0;
      // wave277: allow `_` digit separators between binary digits (`0b_101010`).
      while (l.pos < data.length) {
        if ((is_bin_digit(data[l.pos]) != 0)) {
          // Same 64-bit scale as hex: pin-egg `*` is a 32-bit mul.
          // PLATFORM: SHARED.
          bval = (bval << 1) + ((lexer_take_byte(&l, data) - 48) as u64);
          bin_digits = bin_digits + 1;
        } else if (lexer_is_digit_sep(data, l.pos, 2) != 0) {
          advance_one(&l, 95);
        } else {
          break;
        }
      }
      // wave278: invalid `_` digit separator → sticky L008.
      if (l.pos < data.length && data[l.pos] == 95) {
        lexer_note_invalid_digit_sep(l.line, l.col);
        let tok_eof_sep: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_sep); }
        lexer_park_token_start(out, start);
        return;
      }
      if (bin_digits == 0) {
        lexer_note_incomplete_bin(line0, col0);
        let tok_eof: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof); }
        lexer_park_token_start(out, start);
        return;
      }
      // wave279: alphabetic type suffix after complete numeric → sticky L009 (not soft XP003).
      if (l.pos < data.length && (is_alpha(data[l.pos]) != 0)) {
        lexer_note_invalid_type_suffix(l.line, l.col);
        let tok_eof_sfx: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_sfx); }
        lexer_park_token_start(out, start);
        return;
      }
      lexer_emit_int_token(out, l, start, line0, col0, bval as i64);
      return;
    }
    // wave276 Cap residual: `0o`/`0O` octal integer (mirror hex L004 path).
    // Prior: INT(0)+IDENT → soft XP003 parse-skip. Zero oct digits → sticky L007.
    if (c == 48 && l.pos < data.length && (data[l.pos] == 111 || data[l.pos] == 79)) {
      advance_one(&l, data[l.pos]);
      let oval: u64 = (0 as u64);
      let oct_digits: i32 = 0;
      // wave277: allow `_` digit separators between octal digits (`0o5_2`).
      while (l.pos < data.length) {
        if ((is_oct_digit(data[l.pos]) != 0)) {
          // Same 64-bit scale as hex: pin-egg `*` is a 32-bit mul.
          // PLATFORM: SHARED.
          oval = (oval << 3) + ((lexer_take_byte(&l, data) - 48) as u64);
          oct_digits = oct_digits + 1;
        } else if (lexer_is_digit_sep(data, l.pos, 3) != 0) {
          advance_one(&l, 95);
        } else {
          break;
        }
      }
      // wave278: invalid `_` digit separator → sticky L008.
      if (l.pos < data.length && data[l.pos] == 95) {
        lexer_note_invalid_digit_sep(l.line, l.col);
        let tok_eof_sep: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_sep); }
        lexer_park_token_start(out, start);
        return;
      }
      if (oct_digits == 0) {
        lexer_note_incomplete_oct(line0, col0);
        let tok_eof: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof); }
        lexer_park_token_start(out, start);
        return;
      }
      // wave279: alphabetic type suffix after complete numeric → sticky L009 (not soft XP003).
      if (l.pos < data.length && (is_alpha(data[l.pos]) != 0)) {
        lexer_note_invalid_type_suffix(l.line, l.col);
        let tok_eof_sfx: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_sfx); }
        lexer_park_token_start(out, start);
        return;
      }
      lexer_emit_int_token(out, l, start, line0, col0, oval as i64);
      return;
    }
    // Pin-egg `*` is mul w. `* 10` is `(<< 3) + (<< 1)`, which stays 64-bit.
    // PLATFORM: SHARED.
    ival = (ival << 3) + (ival << 1) + (c - 48);
    // wave277: allow `_` digit separators in decimal ints (`1_000`, `4_2`).
    while (l.pos < data.length) {
      if ((is_digit(data[l.pos]) != 0)) {
        ival = (ival << 3) + (ival << 1) + (lexer_take_byte(&l, data) - 48);
      } else if (lexer_is_digit_sep(data, l.pos, 0) != 0) {
        advance_one(&l, 95);
      } else {
        break;
      }
    }
    // wave278: trailing/invalid `_` after decimal digits → sticky L008.
    if (l.pos < data.length && data[l.pos] == 95) {
        lexer_note_invalid_digit_sep(l.line, l.col);
        let tok_eof_sep: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_sep); }
        lexer_park_token_start(out, start);
        return;
    }
    // wave275 Cap residual: C-style empty fraction after `.` (`1.`, `1.e2`) → TOKEN_FLOAT.
    // Prior: required digit after `.` so `1.e2` became INT+DOT+IDENT and codegen leaked host C
    // float text (silent wrong / host "exponent has no digits"). Field `1.foo` and `1..` stay INT.
    if (l.pos < data.length && data[l.pos] == 46 && lexer_dot_continues_float(data, l.pos) != 0) {
      advance_one(&l, 46);
      let fval: f64 = 0;
      // wave277: allow `_` digit separators in float fraction digits.
      let frac_dig: u8 = 0;
      while (l.pos < data.length) {
        if ((is_digit(data[l.pos]) != 0)) {
          // The self-hosted compiler emits two lexer_take_byte calls for
          // `fval * 10.0 + (lexer_take_byte(...) - 48)`. The first result is
          // discarded and the cursor consumes the next byte (`)`, `}`), so
          // `(0.5)` drops the function. Store the digit in its own statement.
          // The value is re-parsed from the parked span. PLATFORM: SHARED.
          frac_dig = lexer_take_byte(&l, data);
        } else if (lexer_is_digit_sep(data, l.pos, 0) != 0) {
          advance_one(&l, 95);
        } else {
          break;
        }
      }
      // wave278: invalid `_` in fraction digits → sticky L008.
      if (l.pos < data.length && data[l.pos] == 95) {
        lexer_note_invalid_digit_sep(l.line, l.col);
        let tok_eof_sep: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_sep); }
        lexer_park_token_start(out, start);
        return;
      }
      // Value is re-parsed from the parked span. Read frac_dig so the
      // lexer_take_byte store stays live. PLATFORM: SHARED.
      if (frac_dig == 95) { frac_dig = 0; }
      // wave274: incomplete exp after fraction → L005 + TOKEN_EOF (not silent exp=0 float).
      // wave275: also covers empty-frac scientific `1.e` / `1.e+` (was host-cc soft residual).
      if (lexer_apply_optional_exponent(l, data, fval, &l, &fval) != 0) {
        let tok_eof: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof); }
        lexer_park_token_start(out, start);
        return;
      }
      // wave279: alphabetic type suffix after complete numeric → sticky L009 (not soft XP003).
      if (l.pos < data.length && (is_alpha(data[l.pos]) != 0)) {
        lexer_note_invalid_type_suffix(l.line, l.col);
        let tok_eof_sfx: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_sfx); }
        lexer_park_token_start(out, start);
        return;
      }
      lexer_emit_float_token(out, &l, data);
      return;
    }
    if (l.pos < data.length && (data[l.pos] == 101 || data[l.pos] == 69)) {
      // wave274 Cap residual: `1e`/`1e+`/`1E-` require ≥1 exp digit (mirror L004 hex digits).
      let e_line: i32 = l.line;
      let e_col: i32 = l.col;
      advance_one(&l, data[l.pos]);
      let exp_sign: i32 = 1;
      if (l.pos < data.length && data[l.pos] == 45) {
        exp_sign = -1;
        advance_one(&l, 45);
      } else {
        if (l.pos < data.length && data[l.pos] == 43) { advance_one(&l, 43); }
      }
      let exp: i32 = 0;
      let exp_digits: i32 = 0;
      // wave277: allow `_` digit separators in float exponent digits (`1e2_0`).
      while (l.pos < data.length) {
        if ((is_digit(data[l.pos]) != 0)) {
          exp = exp * 10 + (lexer_take_byte(&l, data) - 48);
          exp_digits = exp_digits + 1;
        } else if (lexer_is_digit_sep(data, l.pos, 0) != 0) {
          advance_one(&l, 95);
        } else {
          break;
        }
      }
      // wave278: invalid `_` in exponent digits → sticky L008.
      if (l.pos < data.length && data[l.pos] == 95) {
        lexer_note_invalid_digit_sep(l.line, l.col);
        let tok_eof_sep: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_sep); }
        lexer_park_token_start(out, start);
        return;
      }
      if (exp_digits == 0) {
        lexer_note_incomplete_exp(e_line, e_col);
        let tok_eof: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof); }
        lexer_park_token_start(out, start);
        return;
      }
      exp = exp * exp_sign;
      // lexer_emit_float_token re-parses the parked bytes. PLATFORM: SHARED.
      if (exp == 0) { exp_digits = exp_digits; }
      // wave279: alphabetic type suffix after complete numeric → sticky L009 (not soft XP003).
      if (l.pos < data.length && (is_alpha(data[l.pos]) != 0)) {
        lexer_note_invalid_type_suffix(l.line, l.col);
        let tok_eof_sfx: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
          float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
        write_next_lex_into(out, l);
        unsafe { write_tok_into(out, &tok_eof_sfx); }
        lexer_park_token_start(out, start);
        return;
      }
      lexer_emit_float_token(out, &l, data);
      return;
    }
    // wave279: alphabetic type suffix after complete numeric → sticky L009 (not soft XP003).
    if (l.pos < data.length && (is_alpha(data[l.pos]) != 0)) {
      lexer_note_invalid_type_suffix(l.line, l.col);
      let tok_eof_sfx: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
        float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok_eof_sfx); }
      lexer_park_token_start(out, start);
      return;
    }
    lexer_emit_int_token(out, l, start, line0, col0, ival);
    return;
  }
  // Leading-dot float (`.5`) is scanned in lexer_emit_leading_dot_float.
  // Locals for that arm alias the live `data` fat pointer in this frame
  // and the next length load SIGSEGVs. PLATFORM: SHARED.
  if (c == 46 && l.pos + (1 as usize) < data.length && (is_digit(data[l.pos + (1 as usize)]) != 0)) {
    lexer_emit_leading_dot_float(out, l, data);
    return;
  }
  // Punctuation/operators: dedicated helper keeps body_into under typeck limits.
  lexer_next_punct_into(out, l, data, c);

}

/**
 * Lex one punctuation/operator token at the current position.
 * Caller has observed first character `c` at data[l.pos] and has not advanced yet.
 * Split out of lexer_next_body_into so each function stays under typeck body limits
 * (large if-chain + fallthrough previously reported bogus TokenKind/? errors).
 * Stores use `(N as TokenKind)`. A bare i32 assigned to TokenKind fails
 * typeck in this chain. Struct-literal ordinals stay bare integers: spelling
 * `TokenKind.VARIANT` in a literal still hits codegen entry emission -6.
 * PLATFORM: SHARED — pure lex logic; no FFI.
 */
export function lexer_next_punct_into(out: *LexerResult, l: Lexer, data: u8[], c: u8): void {
  let start: usize = l.pos;
  let line0: i32 = l.line;
  let col0: i32 = l.col;
  advance_one(&l, c);
  let tok: Token = { kind: (0 as TokenKind), line: line0, col: col0, int_val: (0 as i64),
    float_val: 0.0, ident: (0 as *u8), ident_len: 0 };
  if (c == 40) { lexer_tok_with_kind(&tok, (82 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 41) { lexer_tok_with_kind(&tok, (83 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 123) { lexer_tok_with_kind(&tok, (84 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 125) { lexer_tok_with_kind(&tok, (85 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 91) { lexer_tok_with_kind(&tok, (86 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 93) { lexer_tok_with_kind(&tok, (87 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 44) { lexer_tok_with_kind(&tok, (90 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 58) { lexer_tok_with_kind(&tok, (91 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 46) {
    /* See implementation. */
    if (l.pos + (1 as usize) < data.length && data[l.pos] == 46 && data[l.pos + (1 as usize)] == 46) {
      advance_one(&l, 46);
      advance_one(&l, 46);
      lexer_tok_with_kind(&tok, (94 as TokenKind));
    } else {
      lexer_tok_with_kind(&tok, (92 as TokenKind));
    }
    write_next_lex_into(out, l); 
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 59) { lexer_tok_with_kind(&tok, (95 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 43) {
    /* See implementation. */
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (106 as TokenKind));
    } else {
      lexer_tok_with_kind(&tok, (96 as TokenKind));
    }
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  if (c == 45) {
    if (l.pos < data.length && data[l.pos] == 62) {
      advance_one(&l, 62);
      lexer_tok_with_kind(&tok, (88 as TokenKind));
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (107 as TokenKind));
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    lexer_tok_with_kind(&tok, (97 as TokenKind));
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  if (c == 42) {
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (108 as TokenKind));
    } else {
      lexer_tok_with_kind(&tok, (98 as TokenKind));
    }
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  if (c == 47) {
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (109 as TokenKind));
    } else {
      lexer_tok_with_kind(&tok, (99 as TokenKind));
    }
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  if (c == 37) {
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (110 as TokenKind));
    } else {
      lexer_tok_with_kind(&tok, (100 as TokenKind));
    }
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  if (c == 94) {
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (113 as TokenKind));
    } else {
      lexer_tok_with_kind(&tok, (103 as TokenKind));
    }
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  if (c == 126) { lexer_tok_with_kind(&tok, (116 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 38) {
    if (l.pos < data.length && data[l.pos] == 38) {
      advance_one(&l, 38);
      lexer_tok_with_kind(&tok, (124 as TokenKind));
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (111 as TokenKind));
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    lexer_tok_with_kind(&tok, (101 as TokenKind));
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  if (c == 124) {
    if (l.pos < data.length && data[l.pos] == 124) {
      advance_one(&l, 124);
      lexer_tok_with_kind(&tok, (125 as TokenKind));
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (112 as TokenKind));
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    lexer_tok_with_kind(&tok, (102 as TokenKind));
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  if (c == 60) {
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (122 as TokenKind));
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    if (l.pos < data.length && data[l.pos] == 60) {
      advance_one(&l, 60);
      if (l.pos < data.length && data[l.pos] == 61) {
        advance_one(&l, 61);
        lexer_tok_with_kind(&tok, (114 as TokenKind));
      } else {
        lexer_tok_with_kind(&tok, (104 as TokenKind));
      }
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    lexer_tok_with_kind(&tok, (120 as TokenKind));
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  if (c == 62) {
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (123 as TokenKind));
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    if (l.pos < data.length && data[l.pos] == 62) {
      advance_one(&l, 62);
      if (l.pos < data.length && data[l.pos] == 61) {
        advance_one(&l, 61);
        lexer_tok_with_kind(&tok, (115 as TokenKind));
      } else {
        lexer_tok_with_kind(&tok, (105 as TokenKind));
      }
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    lexer_tok_with_kind(&tok, (121 as TokenKind));
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  if (c == 33) {
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (119 as TokenKind));
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    lexer_tok_with_kind(&tok, (126 as TokenKind));
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  if (c == 63) { lexer_tok_with_kind(&tok, (127 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 64) { lexer_tok_with_kind(&tok, (129 as TokenKind)); write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start); return; }
  if (c == 61) {
    if (l.pos < data.length && data[l.pos] == 62) {
      advance_one(&l, 62);
      lexer_tok_with_kind(&tok, (89 as TokenKind));
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    if (l.pos < data.length && data[l.pos] == 61) {
      advance_one(&l, 61);
      lexer_tok_with_kind(&tok, (118 as TokenKind));
      write_next_lex_into(out, l);
      unsafe { write_tok_into(out, &tok); }
      lexer_park_token_start(out, start);
      return;
    }
    lexer_tok_with_kind(&tok, (117 as TokenKind));
    write_next_lex_into(out, l);
    unsafe { write_tok_into(out, &tok); }
    lexer_park_token_start(out, start);
    return;
  }
  // wave272 Cap residual: unknown byte was silent TOKEN_EOF → soft P001 / BLD001.
  // Hard diag L003 + sticky flag → product parse entry returns fail (mirror L001/L002).
  // Still advance past the byte and emit TOKEN_EOF so the token stream terminates.
  // wave1222: use current lexer position directly — line0/col0/start from if-blocks
  // above are block-scoped and may hold stale values from a prior parse file when
  // the X codegen hoists let-decls to function level. This ensures L003 reports the
  // actual illegal byte position, not a leftover from a previous file's token scan.
  let ill_line: i32 = l.line;
  let ill_col: i32 = l.col;
  let ill_start: usize = l.pos;
  lexer_note_illegal_char(ill_line, ill_col);
  let unk: Token = {
    kind: (0 as TokenKind),
    line: ill_line,
    col: ill_col,
    int_val: (0 as i64),
    float_val: 0.0,
    ident: (0 as *u8),
    ident_len: 0
  };
  write_next_lex_into(out, l);
  unsafe { write_tok_into(out, &unk); }
  lexer_park_token_start(out, ill_start);
}

/** Exported function `write_next_lex_into`.
 * Write path helper `write_next_lex_into`.
 * @param out *LexerResult
 * @param l Lexer
 * @return void
 */
export function write_next_lex_into(out: *LexerResult, l: Lexer): void {
  // Cap tip 10.2: i32 field stores smash neighbors; tip PE Win XT001 on
  // usize field assign — memcpy all Lexer + token_start. PLATFORM: SHARED.
  unsafe {
    let z: usize = 0;
    memcpy((out as *u8) + 0, &l.pos as *u8, 8);
    memcpy((out as *u8) + 8, &l.line as *u8, 4);
    memcpy((out as *u8) + 12, &l.col as *u8, 4);
    memcpy((out as *u8) + (64 as usize), (&z as *u8), (8 as usize));
  }
}
/** Exported function `write_tok_into`.
 * Store one token into out.
 *
 * The formal is *Token, not Token. A by-value Token is homed with the
 * SysV stack copy on the Windows bootstrap (the egg param-home still
 * owns that prologue), so the callee reads [rbp+0x10] and ignores the
 * Win64 pointer in rdx. Every stored kind stays 0, the parser records
 * no functions, and the product pipeline reports XP003. An 8-byte
 * pointer is homed from the same register on SysV and Win64.
 * lexer_store_token copies the 48-byte image before return, so the
 * pointer is not retained. Callers wrap the call in unsafe: typeck
 * rejects & of a block-local Token next to *LexerResult (T001).
 *
 * @param out *LexerResult — destination lexer result; caller does not pass null
 * @param t *Token — source image; caller does not pass null
 * @return void
 * PLATFORM: SHARED. WINDOWS is where the SysV home dropped the token.
 */
export function write_tok_into(out: *LexerResult, t: *Token): void {
  // Whole-token store. Copying kind by field faults the pin egg.
  // PLATFORM: SHARED.
  lexer_store_token(&out.tok, t);
}

/** Exported function `lexer_next_impl`.
 * Implements `lexer_next_impl`.
 * @param out *LexerResult
 * @param lex Lexer
 * @param data u8[]
 * @return void
 */
export function lexer_next_impl(out: *LexerResult, lex: Lexer, data: u8[]): void {
  lexer_span_session_reset_if_origin(lex.pos, data);
  unsafe {
    out.next_lex = lex;
  }
  // 10.2 Cap tip: direct u8[] — no peel/park (PAGEZERO/image SEGV in dep prerun).
  // PLATFORM: SHARED.
  skip_whitespace_and_comments(&out.next_lex, lex, data);
  if (out.next_lex.pos >= data.length) {
    lexer_emit_eof_token(out, out.next_lex);
    return;
  }
  if (data[out.next_lex.pos] == 0) {
    lexer_emit_eof_token(out, out.next_lex);
    return;
  }
  lexer_next_body_into(out, out.next_lex, data);
}

/** Exported function `lexer_next_into`.
 * Implements `lexer_next_into`.
 * @param out *LexerResult
 * @param lex Lexer
 * @param data u8[]
 * @return void
 */
export function lexer_next_into(out: *LexerResult, lex: Lexer, data: u8[]): void {
  lexer_next_impl(out, lex, data);
}

/** See implementation for details. */
/**
 * Buf + len path writing into out via lexer_next_into.
 * PLATFORM: SHARED — LANG-007 S0: slice glue is extern; call inside unsafe (Cap-T001).
 */
export function lexer_next_buf_into(out: *LexerResult, lex: Lexer, data: *u8, len: i32): void {
  // knife256 / 10.2: never return u8[] from tip — Darwin tip deep-copies at
  // most 1024 payload bytes into a frame buffer. That truncated view was
  // parked over the full source, so a block comment whose */ sits past
  // byte 1024 (e.g. second /** in runtime_io_abi.x) became L001 unclosed.
  // Store the {data,len} fat into a local empty slice instead (parser twin:
  // parser_slice_view_store). PLATFORM: SHARED.
  // Ubuntu product -c P001: Track L calls this path (not body_into).
  // Park is only the fallback when the caller passed a null buf — a
  // sticky entry park must not override a later dep buffer.
  // PLATFORM: SHARED.
  unsafe {
    let n: i32 = len;
    let d: *u8 = data;
    let sp: *u8 = (0 as *u8);
    let slen: usize = 0;
    lexer_src_data_store((&sp as *u8));
    lexer_src_len_store((&slen as *u8));
    // Prefer the caller's buf when it is non-null. A sticky park from the
    // entry file (const-import) must not override a later dep buffer —
    // Win tip then re-lexed the entry as const name = import("...") on
    // core.option and build crashed after validate failed. Park remains
    // the fallback when data is null (bridge peel). PLATFORM: SHARED.
    if (d == (0 as *u8) && sp != (0 as *u8)) {
      d = sp;
      n = (slen as i32);
    }
    let sl: u8[] = [];
    if (n < 0) { n = 0; }
    /* Cap tip: omit lexer_src_park (tip-image L003 on dep prerun). */
    // tip PE Win XT001: no LexerBuf local — poke fat words into sl. PLATFORM: SHARED.
    memcpy((&sl as *u8), (&d as *u8), (8 as usize));
    {
      let nl: usize = (n as usize);
      memcpy((&sl as *u8) + (8 as usize), (&nl as *u8), (8 as usize));
    }
    // Win tip: call impl directly — lexer_next_into dual-ABI cave
    // (rdx>=0x10000⇒pointer) misclassifies by-value once pos>=64KiB on
    // large monofiles (backend_call_dispatch SEGV). buf_into already has
    // by-value Lex + Fat. PLATFORM: SHARED.
    lexer_next_impl(out, lex, sl);
  }
}

/**
* See implementation.
* See implementation.
* See implementation.
* See implementation.
*/
/**
 * Same as lexer_next for raw (data, len).
 * PLATFORM: SHARED — LANG-007 S0: slice glue is extern; call inside unsafe (Cap-T001).
 */
// PLATFORM: SHARED — LexerResult is written through out. The slice path is unchanged.
export function lexer_next_buf(out: *LexerResult, lex: Lexer, data: *u8, len: i32): void {
  // knife256 / 10.2: same store-not-return as lexer_next_buf_into (1024 cap).
  // Park is only the fallback when the caller passed a null buf (twin of lexer_next_buf_into). PLATFORM: SHARED.
  unsafe {
    let n: i32 = len;
    let d: *u8 = data;
    let sp: *u8 = (0 as *u8);
    let slen: usize = 0;
    lexer_src_data_store((&sp as *u8));
    lexer_src_len_store((&slen as *u8));
    // Prefer the caller's buf when it is non-null. A sticky park from the
    // entry file (const-import) must not override a later dep buffer —
    // Win tip then re-lexed the entry as const name = import("...") on
    // core.option and build crashed after validate failed. Park remains
    // the fallback when data is null (bridge peel). PLATFORM: SHARED.
    if (d == (0 as *u8) && sp != (0 as *u8)) {
      d = sp;
      n = (slen as i32);
    }
    let sl: u8[] = [];
    if (n < 0) { n = 0; }
    /* Cap tip: omit lexer_src_park (tip-image L003 on dep prerun). */
    // tip PE Win XT001: no LexerBuf local — poke fat words into sl. PLATFORM: SHARED.
    memcpy((&sl as *u8), (&d as *u8), (8 as usize));
    {
      let nl: usize = (n as usize);
      memcpy((&sl as *u8) + (8 as usize), (&nl as *u8), (8 as usize));
    }
    lexer_next_slice(out, lex, sl);
  }
}
