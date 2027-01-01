// Copyright (C) 2026 ShuLiangfu <admin@shuliangfu.com>
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as published
// by the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// pthin_body_tl.x — G-02f-327 P18 parser thin body_tl product bodies.
//
// 7.2.1 P18b Route C + B-minus productize (2026-09-13): after P12b
// skip_tl struct/enum/extern walks, body_tl.inc is the next still-host-cc
// product slice with a portable region. is_fn_sig_scalar is Route C
// (int32 TOKEN table). diag_skip_let_const, body_skip_let_const_then_if
// (huge already-T AUDIT nops including HARD BAN names), and
// skip_one_top_level_{let,const} are B-minus (opaque lexer + P9a
// lexer-step). body_skip reuses P14b skip_one_if_statement; do not
// duplicate that walk. By-value lexer_result returns stay as C
// trampolines in seeds/pthin_body_tl.from_x.c.
// 7.2.1 P18c B-minus (2026-09-13): 有则补全 this file — cfg_skip_pending
// (peek CONST/LET/STRUCT/FUNCTION|EXTERN|ASYNC, and step a leading EXPORT
// before that peek, then the matching skip)
// and diag_first_ident_len (FUNCTION then IDENT ident_len). Language
// has no lexer_init / struct-by-value; the C trampoline inits the
// lexer then calls diag_first_ident_into. Do not duplicate
// skip_one_struct (P12b) or skip_one_function_full (P10b).
// 7.2.1 P18d B-minus (2026-09-15): 有则补全 this file — P010–P014
// diag reports (same C names; scalar line/col/kind ABI) and
// onefunc_param_name_dup. Sticky / allow_bare_self / cur_module
// file-statics stay C (language has no mutable file-local i32 /
// void* globals); .x raises the P011–P014 sticky via
// parser_sig_type_hard_set_c. Product msg text stays in C
// parser_body_tl_p0xx_msg_c (bootstrap STRING_LIT cap is 64 bytes).
// Do not wrap glue_tail scattered AUDIT. Do not compile this file
// as a skip-include stub without bodies. Do not open a new P-lane
// (有则补全 P18b).
// Product AUDIT_CALL is already ((void)0); the C twins keep the huge
// already-T combinator probes as cold fallback only.
//
// Hybrid P18b/P18c/P18d: g05_try_x_to_o this file; XLANG_PTHIN_BODY_TL_BODIES_FROM_X
// skips the portable .inc region. Requires P9a bridge + P14b
// skip_one_if_statement + P12b skip_one_struct + P10b
// skip_one_function_full (otherwise those would UNDEF). token.h remains
// the TOKEN_* authority via P18 C _Static_assert pins. Cold: no define,
// full .inc. Do not reuse XLANG_PTHIN_BODY_TL_FROM_X for P18b/P18c/P18d bodies.
// G.7: hybrid authority for is_fn_sig_scalar is this file; mega rest
// (parser_asm_thin_c.x) is omitted on full hybrid (G-02f-330); cold
// authority is the .inc twin. Do not compile thin_c.x as a second table.
// PLATFORM: SHARED freestanding.

/** Advance the opaque lexer one token; returns the consumed kind. */
export extern "C" function parser_asm_lex_step_kind_c(lex_inout: *u8, source: *u8): i32;
/** Peek the next token kind without advancing. */
export extern "C" function parser_asm_lex_peek_kind_c(lex_inout: *u8, source: *u8): i32;
/** Peek the next token's ident_len without advancing. */
export extern "C" function parser_asm_lex_peek_ident_len_c(lex_inout: *u8, source: *u8): i32;
/** Read the lexer pos (cfg_skip EOF-at-end early out). */
export extern "C" function parser_asm_lex_pos_c(lex: *u8): usize;
/** Source slice length. */
export extern "C" function parser_asm_lex_source_length_c(source: *u8): usize;
/** P14b authority: skip `if` / `else if` / `else`; entry is the `(` after `if`. */
export extern "C" function parser_asm_skip_one_if_statement_into_c(lex_inout: *u8, source: *u8): i32;
/** P12b authority: skip one `struct Name <…> {…}`; entry is the start of `struct`. */
export extern "C" function parser_asm_skip_one_struct_into_c(lex_inout: *u8, source: *u8): i32;
/** P10b authority: skip one `function` / `extern` / `async function` item. */
export extern "C" function parser_asm_skip_one_function_full_into_c(lex_inout: *u8, source: *u8): i32;
/** Product diag with a P0xx code. file/detail may be null. */
export extern "C" function diag_report_with_code(file: *u8, line: i32, col: i32, kind: *u8, code: *u8, msg: *u8, detail: *u8): void;
/** C accessor: set g_parser_sig_type_hard so parse_into_buf aborts (ok=-2). */
export extern "C" function parser_sig_type_hard_set_c(on: i32): void;
/**
 * Interned P010–P014 diagnostic messages (C). Bootstrap STRING_LIT is
 * 64 bytes; several product msgs exceed that, so the text stays in C.
 * id 0..8 as documented on the C twin; unknown id → null.
 */
export extern "C" function parser_body_tl_p0xx_msg_c(id: i32): *u8;
/** OneFunc sidecar: byte length of param i's name. */
export extern "C" function pipeline_onefunc_param_name_len(pool: *u8, i: i32): i32;
/** OneFunc sidecar: byte at off of param i's name. */
export extern "C" function pipeline_onefunc_param_name_byte_at(pool: *u8, i: i32, off: i32): u8;

// TOKEN_* pin copies of include/token.h (133 kinds). P18 C _Static_assert
// fires if the pin drifts; do not treat these as a second enum authority.
const TOKEN_EOF: i32 = 0;
const TOKEN_FUNCTION: i32 = 1;
const TOKEN_LET: i32 = 2;
const TOKEN_CONST: i32 = 3;
const TOKEN_IF: i32 = 4;
const TOKEN_STRUCT: i32 = 19;
const TOKEN_EXTERN: i32 = 54;
const TOKEN_ASYNC: i32 = 55;
const TOKEN_IDENT: i32 = 59;
const TOKEN_I32: i32 = 60;
const TOKEN_BOOL: i32 = 61;
const TOKEN_U8: i32 = 62;
const TOKEN_U32: i32 = 63;
const TOKEN_U64: i32 = 64;
const TOKEN_I64: i32 = 65;
const TOKEN_USIZE: i32 = 66;
const TOKEN_VOID: i32 = 79;
const TOKEN_LBRACKET: i32 = 86;
const TOKEN_RBRACKET: i32 = 87;
const TOKEN_COLON: i32 = 91;
const TOKEN_SEMICOLON: i32 = 95;
const TOKEN_STAR: i32 = 98;
const TOKEN_ASSIGN: i32 = 117;
const TOKEN_STRING: i32 = 130;
const TOKEN_EXPORT: i32 = 131;

/**
 * True when `kind` is a function-signature scalar type token (i32/i64/
 * bool/u8/u32/u64/usize/void) or IDENT (named type in a skip walk).
 * @param kind i32 — TokenKind ordinal (token.h)
 * @return i32 — 1 if scalar-or-IDENT, 0 otherwise
 * PLATFORM: SHARED — product P18 Route C; same C name as the .inc twin.
 */
#[no_mangle]
export function parser_asm_is_fn_sig_scalar_type_token_c(kind: i32): i32 {
  if (kind == TOKEN_I32) {
    return 1;
  }
  if (kind == TOKEN_I64) {
    return 1;
  }
  if (kind == TOKEN_BOOL) {
    return 1;
  }
  if (kind == TOKEN_U8) {
    return 1;
  }
  if (kind == TOKEN_U32) {
    return 1;
  }
  if (kind == TOKEN_U64) {
    return 1;
  }
  if (kind == TOKEN_USIZE) {
    return 1;
  }
  if (kind == TOKEN_VOID) {
    return 1;
  }
  if (kind == TOKEN_IDENT) {
    return 1;
  }
  return 0;
}

/**
 * Skip consecutive `let` / `const` declarations from the first body
 * token. Entry is the start of that token. Fail-leave leaves the lexer
 * at the start of the unexpected token (IDENT/COLON/type/ASSIGN/
 * STRING/SEMICOLON). Success leaves the lexer at the start of the
 * token after the last skipped declaration so the C trampoline can
 * `lexer_next_into` to fill *out.
 * @param lex_inout *u8 — opaque lexer
 * @param source *u8 — opaque slice
 * @return i32 — 1 on the success / fail-leave path; 0 on null
 * PLATFORM: SHARED — product P18 B-minus.
 */
#[no_mangle]
export function parser_asm_diag_skip_let_const_into_c(lex_inout: *u8, source: *u8): i32 {
  let kind: i32 = 0;
  if (lex_inout == 0 as *u8 || source == 0 as *u8) {
    return 0;
  }
  unsafe {
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    while (kind == TOKEN_LET || kind == TOKEN_CONST) {
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (kind != TOKEN_IDENT) {
        return 1;
      }
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (kind != TOKEN_COLON) {
        return 1;
      }
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (kind == TOKEN_STAR) {
        parser_asm_lex_step_kind_c(lex_inout, source);
        kind = parser_asm_lex_peek_kind_c(lex_inout, source);
        if (kind != TOKEN_IDENT) {
          return 1;
        }
        parser_asm_lex_step_kind_c(lex_inout, source);
        kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      } else if (parser_asm_is_fn_sig_scalar_type_token_c(kind) != 0) {
        parser_asm_lex_step_kind_c(lex_inout, source);
        kind = parser_asm_lex_peek_kind_c(lex_inout, source);
        if (kind == TOKEN_LBRACKET) {
          parser_asm_lex_step_kind_c(lex_inout, source);
          kind = parser_asm_lex_peek_kind_c(lex_inout, source);
          if (kind != TOKEN_RBRACKET) {
            return 1;
          }
          parser_asm_lex_step_kind_c(lex_inout, source);
          kind = parser_asm_lex_peek_kind_c(lex_inout, source);
        }
      } else {
        return 1;
      }
      if (kind != TOKEN_ASSIGN) {
        return 1;
      }
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      while (kind != TOKEN_SEMICOLON && kind != TOKEN_EOF) {
        if (kind == TOKEN_STRING) {
          return 1;
        }
        parser_asm_lex_step_kind_c(lex_inout, source);
        kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      }
      if (kind != TOKEN_SEMICOLON) {
        return 1;
      }
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    }
  }
  return 1;
}

/**
 * Skip body `let`/`const` declarations then consecutive `if` statements.
 * Calls diag_skip_let_const then, while the next token is IF, consumes
 * `if` and P14b skip_one_if_statement (entry is the `(` after `if`).
 * Leaves the lexer at the start of the token after the last skipped
 * construct (C trampoline materializes *out).
 * @param lex_inout *u8 — opaque lexer
 * @param source *u8 — opaque slice
 * @return i32 — 1 on the success / fail-leave path; 0 on null
 * PLATFORM: SHARED — product P18 B-minus; do not duplicate skip_one_if.
 */
#[no_mangle]
export function parser_asm_body_skip_let_const_then_if_into_c(lex_inout: *u8, source: *u8): i32 {
  let kind: i32 = 0;
  if (lex_inout == 0 as *u8 || source == 0 as *u8) {
    return 0;
  }
  parser_asm_diag_skip_let_const_into_c(lex_inout, source);
  unsafe {
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    while (kind == TOKEN_IF) {
      parser_asm_lex_step_kind_c(lex_inout, source);
      parser_asm_skip_one_if_statement_into_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    }
  }
  return 1;
}

/**
 * Skip one top-level `let ... ;`. Entry is the start of `let`. Non-LET
 * first token: lexer unmoved (C wrote `*out = lex`). SEMICOLON is
 * consumed; EOF is not. Leaves the lexer after `;` or at EOF.
 * @param lex_inout *u8 — opaque lexer
 * @param source *u8 — opaque slice
 * @return i32 — 1 on the success / fail-leave path; 0 on null
 * PLATFORM: SHARED — product P18 B-minus; C trampoline `*out = cur`.
 */
#[no_mangle]
export function parser_asm_skip_one_top_level_let_into_c(lex_inout: *u8, source: *u8): i32 {
  let kind: i32 = 0;
  if (lex_inout == 0 as *u8 || source == 0 as *u8) {
    return 0;
  }
  unsafe {
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    if (kind != TOKEN_LET) {
      return 1;
    }
    parser_asm_lex_step_kind_c(lex_inout, source);
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    while (kind != TOKEN_SEMICOLON && kind != TOKEN_EOF) {
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    }
    if (kind == TOKEN_SEMICOLON) {
      parser_asm_lex_step_kind_c(lex_inout, source);
    }
  }
  return 1;
}

/**
 * Skip one top-level `const ... ;` (including `const x = import("path");`).
 * Same fail-leave as skip_one_top_level_let, with CONST as the keyword.
 * @param lex_inout *u8 — opaque lexer
 * @param source *u8 — opaque slice
 * @return i32 — 1 on the success / fail-leave path; 0 on null
 * PLATFORM: SHARED — product P18 B-minus; C trampoline `*out = cur`.
 */
#[no_mangle]
export function parser_asm_skip_one_top_level_const_into_c(lex_inout: *u8, source: *u8): i32 {
  let kind: i32 = 0;
  if (lex_inout == 0 as *u8 || source == 0 as *u8) {
    return 0;
  }
  unsafe {
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    if (kind != TOKEN_CONST) {
      return 1;
    }
    parser_asm_lex_step_kind_c(lex_inout, source);
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    while (kind != TOKEN_SEMICOLON && kind != TOKEN_EOF) {
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    }
    if (kind == TOKEN_SEMICOLON) {
      parser_asm_lex_step_kind_c(lex_inout, source);
    }
  }
  return 1;
}

/**
 * Skip the next top-level item after an unmatched `#[cfg]`.
 * Entry is the start of that item. A leading `export` is consumed
 * first: import collection stops at `export`, so leaving that keyword
 * in place makes the collector drop the cfg and the next parse keeps
 * an inactive `export const` / `export function`. After that optional
 * step, peek CONST/LET/STRUCT then the matching skip (same-file
 * top-level let/const, P12b struct, P10b function_full for
 * FUNCTION/EXTERN/ASYNC). Any other kind, or cursor at EOF, just
 * clears pending. Always writes pending[0]=0.
 * @param lex_inout *u8 — opaque lexer (advanced past the skipped
 *   item, or unmoved when the peek is not a skippable head)
 * @param source *u8 — opaque slice
 * @param pending *i32 — in/out flag; 0 on entry is a no-op
 * @return i32 — 1 on the success / fail-leave path; 0 on null
 * PLATFORM: SHARED — product P18c B-minus; C trampoline keeps
 * `parser_asm_cfg_skip_pending_top_level_into_slice_c`. Do not
 * duplicate skip_one_struct / skip_one_function_full.
 */
#[no_mangle]
export function parser_asm_cfg_skip_pending_top_level_into_c(lex_inout: *u8, source: *u8, pending: *i32): i32 {
  let kind: i32 = 0;
  let pos: usize = 0;
  let slen: usize = 0;
  if (lex_inout == 0 as *u8 || source == 0 as *u8 || pending == 0 as *i32) {
    return 0;
  }
  unsafe {
    if (pending[0] == 0) {
      return 1;
    }
    pos = parser_asm_lex_pos_c(lex_inout);
    slen = parser_asm_lex_source_length_c(source);
    if (pos >= slen) {
      pending[0] = 0;
      return 1;
    }
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    // collect_imports treats EXPORT as the end of the import prefix.
    // Step it so the arms below see the exported item itself.
    if (kind == TOKEN_EXPORT) {
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    }
    if (kind == TOKEN_CONST) {
      parser_asm_skip_one_top_level_const_into_c(lex_inout, source);
      pending[0] = 0;
      return 1;
    }
    if (kind == TOKEN_LET) {
      parser_asm_skip_one_top_level_let_into_c(lex_inout, source);
      pending[0] = 0;
      return 1;
    }
    if (kind == TOKEN_STRUCT) {
      parser_asm_skip_one_struct_into_c(lex_inout, source);
      pending[0] = 0;
      return 1;
    }
    if (kind == TOKEN_FUNCTION || kind == TOKEN_EXTERN || kind == TOKEN_ASYNC) {
      parser_asm_skip_one_function_full_into_c(lex_inout, source);
      pending[0] = 0;
      return 1;
    }
    pending[0] = 0;
  }
  return 1;
}

/**
 * Diagnostic: ident_len of the IDENT after the first `function`
 * keyword. Entry is a freshly inited lexer at source start (C
 * trampoline owns lexer_init; language has no struct-by-value).
 * Non-FUNCTION first token → -2. FUNCTION then non-IDENT → -3.
 * @param lex_inout *u8 — opaque lexer (advanced to the IDENT start
 *   on the success path; left after FUNCTION on -3)
 * @param source *u8 — opaque slice
 * @return i32 — IDENT ident_len, or -2/-3 as above; 0 on null
 * PLATFORM: SHARED — product P18c B-minus; C trampoline keeps
 * `parser_asm_diag_first_ident_len_slice_c`.
 */
#[no_mangle]
export function parser_asm_diag_first_ident_len_into_c(lex_inout: *u8, source: *u8): i32 {
  let kind: i32 = 0;
  let n: i32 = 0;
  if (lex_inout == 0 as *u8 || source == 0 as *u8) {
    return 0;
  }
  unsafe {
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    if (kind != TOKEN_FUNCTION) {
      return -2;
    }
    parser_asm_lex_step_kind_c(lex_inout, source);
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    if (kind != TOKEN_IDENT) {
      return -3;
    }
    n = parser_asm_lex_peek_ident_len_c(lex_inout, source);
  }
  return n;
}

/**
 * Hard P010 for illegal binding forms: `let` without `: Type`, or
 * `const` without `: Type` / `= init`. Does not raise the sig-type
 * sticky (callers fail-leave the construct). Same C name as the .inc
 * twin.
 * @param line i32 — 1-based source line of the unexpected token
 * @param col i32 — 1-based column
 * @param is_let i32 — 1 = let (docs ban inference); 0 = const
 * @return void
 * PLATFORM: SHARED — product P18d B-minus; diag_report_with_code is
 * the existing diagnostic authority (do not add a second reporter).
 */
#[no_mangle]
export function parser_report_untyped_binding_p010_c(line: i32, col: i32, is_let: i32): void {
  unsafe {
    if (is_let != 0) {
      diag_report_with_code(0 as *u8, line, col, "parse error", "P010",
                            parser_body_tl_p0xx_msg_c(0), 0 as *u8);
    } else {
      diag_report_with_code(0 as *u8, line, col, "parse error", "P010",
                            parser_body_tl_p0xx_msg_c(1), 0 as *u8);
    }
  }
}

/**
 * Hard P011 for untyped function formals / missing return type.
 * Raises the sig-type sticky so parse_into_buf aborts (ok=-2) instead
 * of soft-skip+continue. kind 0 = param missing `: Type`; 1 = function
 * missing return `: Type`. Same C name as the .inc twin.
 * @param line i32 — 1-based source line of the unexpected token
 * @param col i32 — 1-based column
 * @param kind i32 — 0 param, 1 return type
 * @return void
 * PLATFORM: SHARED — product P18d B-minus.
 */
#[no_mangle]
export function parser_report_untyped_formal_p011_c(line: i32, col: i32, kind: i32): void {
  unsafe {
    parser_sig_type_hard_set_c(1);
    if (kind == 0) {
      diag_report_with_code(0 as *u8, line, col, "parse error", "P011",
                            parser_body_tl_p0xx_msg_c(2), 0 as *u8);
    } else {
      diag_report_with_code(0 as *u8, line, col, "parse error", "P011",
                            parser_body_tl_p0xx_msg_c(3), 0 as *u8);
    }
  }
}

/**
 * Hard P012 for duplicate function param / struct field / module
 * top-level let/const names. Raises the sig-type sticky. kind 0 =
 * function param; 1 = struct field; 2 = module top-level binding.
 * Same C name as the .inc twin.
 * @param line i32 — 1-based source line of the duplicate name token
 * @param col i32 — 1-based column
 * @param kind i32 — 0 param, 1 field, 2 top-level let/const
 * @return void
 * PLATFORM: SHARED — product P18d B-minus.
 */
#[no_mangle]
export function parser_report_duplicate_name_p012_c(line: i32, col: i32, kind: i32): void {
  unsafe {
    parser_sig_type_hard_set_c(1);
    if (kind == 0) {
      diag_report_with_code(0 as *u8, line, col, "parse error", "P012",
                            parser_body_tl_p0xx_msg_c(4), 0 as *u8);
    } else if (kind == 2) {
      diag_report_with_code(0 as *u8, line, col, "parse error", "P012",
                            parser_body_tl_p0xx_msg_c(6), 0 as *u8);
    } else {
      diag_report_with_code(0 as *u8, line, col, "parse error", "P012",
                            parser_body_tl_p0xx_msg_c(5), 0 as *u8);
    }
  }
}

/**
 * Hard P013 for the `dyn Trait` prefix. Product spelling is the trait
 * name alone (`let x: Clone = a`). Raises the sig-type sticky. Same
 * C name as the .inc twin.
 * @param line i32 — 1-based source line of the `dyn` token
 * @param col i32 — 1-based column
 * @return void
 * PLATFORM: SHARED — product P18d B-minus.
 */
#[no_mangle]
export function parser_report_dyn_prefix_p013_c(line: i32, col: i32): void {
  unsafe {
    parser_sig_type_hard_set_c(1);
    diag_report_with_code(0 as *u8, line, col, "parse error", "P013",
                          parser_body_tl_p0xx_msg_c(7), 0 as *u8);
  }
}

/**
 * Hard P014 when a let/const/param binding name is a keyword token.
 * Raises the sig-type sticky. Same C name as the .inc twin.
 * @param line i32 — 1-based source line of the keyword token
 * @param col i32 — 1-based column
 * @return void
 * PLATFORM: SHARED — product P18d B-minus.
 */
#[no_mangle]
export function parser_report_keyword_binding_p014_c(line: i32, col: i32): void {
  unsafe {
    parser_sig_type_hard_set_c(1);
    diag_report_with_code(0 as *u8, line, col, "parse error", "P014",
                          parser_body_tl_p0xx_msg_c(8), 0 as *u8);
  }
}

/**
 * Return 1 if `name` already appears among OneFunc params [0, nparams).
 * Byte-compares via pipeline_onefunc_param_name_len / _byte_at (do not
 * copy a second name table). Same C name as the .inc twin.
 * @param pool *u8 — OneFunc sidecar pool (pipeline_onefunc_*); null → 0
 * @param nparams i32 — number of params already appended
 * @param name *u8 — candidate binding name bytes; null → 0
 * @param name_len i32 — byte length (1..127); <= 0 → 0
 * @return i32 — 1 if duplicate, 0 otherwise
 * PLATFORM: SHARED — product P18d B-minus.
 */
#[no_mangle]
export function parser_onefunc_param_name_dup_c(pool: *u8, nparams: i32, name: *u8, name_len: i32): i32 {
  let i: i32 = 0;
  let k: i32 = 0;
  let pl: i32 = 0;
  let nb: u8 = 0;
  let pb: u8 = 0;
  unsafe {
    if (pool == 0 as *u8 || name == 0 as *u8 || name_len <= 0 || nparams <= 0) {
      return 0;
    }
    while (i < nparams) {
      pl = pipeline_onefunc_param_name_len(pool, i);
      if (pl == name_len) {
        k = 0;
        while (k < name_len) {
          nb = name[k];
          pb = pipeline_onefunc_param_name_byte_at(pool, i, k);
          if (pb != nb) {
            break;
          }
          k = k + 1;
        }
        if (k == name_len) {
          return 1;
        }
      }
      i = i + 1;
    }
  }
  return 0;
}
