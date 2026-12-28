// Copyright (C) 2026 ShuLiangfu <admin@shuliangfu.com>
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// Win tip_l4 DIG: the product exe compiles this TU. The five faces
// override the split of pthin_expr_primary_tramp.x. Field-value calls
// parser_parse_expr_ptr_into_c and does not raise the field depth.
// String append, field append, shorthand, and the empty-ident probe
// are the same algorithms as the shared trampoline. #[no_mangle]
// keeps the C face name. Non-export helpers stay in this TU because
// the splitter skips them.
// Not used on Darwin/Linux (real faces stay in tramp.x).
// PLATFORM: WINDOWS.

export extern function parser_parse_expr_ptr_into_c(arena: *u8, lex_inout: *u8, source: *u8, out_ok: *i32, out_expr_ref: *i32): i32;
export extern function parser_asm_lex_source_data_c(source: *u8): *u8;
export extern function parser_asm_lex_source_length_c(source: *u8): usize;
export extern function pipeline_expr_append_struct_lit_field(arena: *u8, lit_ref: i32, name: *u8, nlen: i32, init_ref: i32): i32;
export extern function pipeline_arena_expr_ptr(a: *u8, ref: i32): *u8;
export extern function ast_ast_arena_expr_alloc(a: *u8): i32;
export extern function parser_asm_expr_set_common_zeros_c(e: *u8): void;
export extern function lexer_note_string_lit_overflow(line: i32, col: i32): void;
export extern function memcpy(dst: *u8, src: *u8, n: u64): *u8;
export extern function parser_asm_primary_empty_ident_braces_x_into_c(lex_inout: *u8, source: *u8, field_depth: i32): i32;

/**
 * Set up one STRING_LIT overflow node: common zeros, kind 59,
 * line and col from the head, int_val 0, var_name_len 0.
 * @param ov *u8 — slot of the new node; not null
 * @param line i32 — head line
 * @param col i32 — head col
 * @return void
 * PLATFORM: WINDOWS.
 */
function pthin_primary_set_init_overflow(ov: *u8, line: i32, col: i32): void {
  unsafe {
    parser_asm_expr_set_common_zeros_c(ov);
    let p: *i32 = ov as *i32;
    p[0] = 59;
    p[2] = line;
    p[3] = col;
    p[4] = 0;
    p[5] = 0;
    p[72] = 0;
  }
}

/**
 * Copy a field name from the source span into a zeroed 256-byte buffer.
 * Bytes past the source length stay 0.
 * @param name *u8 — 256-byte buffer; not null
 * @param source *u8 — source slice; not null
 * @param start usize — first byte
 * @param nlen i32 — 1..255
 * @return void
 * PLATFORM: WINDOWS.
 */
function pthin_primary_set_copy_name(name: *u8, source: *u8, start: usize, nlen: i32): void {
  let i: i32 = 0;
  unsafe {
    while (i < 256) {
      name[i] = 0;
      i = i + 1;
    }
    let data: *u8 = parser_asm_lex_source_data_c(source);
    let slen: usize = parser_asm_lex_source_length_c(source);
    i = 0;
    while (i < nlen) {
      let at: usize = start + (i as usize);
      if (at < slen) {
        name[i] = data[at];
      }
      i = i + 1;
    }
  }
}

/**
 * Zero a fresh VAR node. call_num_type_args and soa_stride stay unset.
 * @param e *u8 — slot; not null
 * @return void
 * PLATFORM: WINDOWS.
 */
function pthin_primary_set_finish_zeros(e: *u8): void {
  unsafe {
    let p: *i32 = e as *i32;
    p[1] = 0;
    p[73] = 0;
    p[74] = 0;
    p[75] = 0;
    p[76] = 0;
    p[77] = 0;
    p[78] = 0;
    p[79] = 0;
    p[80] = 0;
    p[81] = 0;
    p[82] = 0;
    p[301] = 0;
    p[83] = 0;
    p[148] = 0;
    p[149] = 0;
    p[150] = 0;
    p[152] = 0;
    p[153] = 0;
    p[154] = 0;
    p[155] = 0;
    p[156] = 0;
    p[157] = 0;
    p[159] = 0;
    p[224] = 0;
    p[225] = 0;
    p[226] = 0;
    p[227] = 0;
    p[228] = 0;
    p[229] = 0;
    p[295] = 0;
    p[296] = 0;
    p[297] = 0;
    p[298] = 0;
    p[302] = 0;
    p[303] = 0;
    p[304] = -1;
    p[305] = -1;
  }
}

/**
 * Probe `Name {}`. Field-value does not raise the depth counter, so
 * the probe runs at depth 0.
 * @param lex_inout *u8 — 16-byte cursor after '{'; read only; null returns 0
 * @param source *u8 — source slice; null returns 0
 * @return i32 — probe result, or 0 when an argument is null
 * PLATFORM: WINDOWS.
 */
#[no_mangle]
export function parser_asm_empty_ident_braces_prefer_block_ptr_c(lex_inout: *u8, source: *u8): i32 {
  if (lex_inout == 0 as *u8 || source == 0 as *u8) {
    return 0;
  }
  let cur: u8[16] = [];
  cur[0] = 0;
  unsafe {
    memcpy(&cur[0], lex_inout, 16);
    return parser_asm_primary_empty_ident_braces_x_into_c(&cur[0], source, 0);
  }
}

/**
 * Append one byte to a STRING_LIT head. The first 127 bytes live in
 * the head var_name. Later bytes go to a chain of overflow nodes
 * linked through int_val, 127 bytes each. 4095 bytes is the limit.
 * @param arena *u8 — AST arena; null returns -1
 * @param head_ref i32 — STRING_LIT head; 0 or less returns -1
 * @param b i32 — byte; only the low 8 bits are kept
 * @param line i32 — for the overflow diagnostic
 * @param col i32 — for the overflow diagnostic
 * @return i32 — 0 ok, -1 on error or overflow
 * PLATFORM: WINDOWS.
 */
#[no_mangle]
export function parser_asm_string_lit_append_byte_ptr_c(arena: *u8, head_ref: i32, b: i32, line: i32, col: i32): i32 {
  if (arena == 0 as *u8 || head_ref <= 0) {
    return -1;
  }
  let bv: u8 = (b & 255) as u8;
  unsafe {
    let he: *u8 = pipeline_arena_expr_ptr(arena, head_ref);
    if (he == 0 as *u8) {
      return -1;
    }
    let hp: *i32 = he as *i32;
    let total: i32 = hp[72];
    if (total < 0) {
      total = 0;
    }
    if (total >= 4095) {
      lexer_note_string_lit_overflow(line, col);
      return -1;
    }
    if (total < 127) {
      he[32 + total] = bv;
      hp[72] = total + 1;
      return 0;
    }
    let hline: i32 = hp[2];
    let hcol: i32 = hp[3];
    let cur: i32 = hp[4];
    let off: i32 = total - 127;
    if (cur <= 0) {
      let ov: i32 = ast_ast_arena_expr_alloc(arena);
      if (ov == 0) {
        return -1;
      }
      let oe: *u8 = pipeline_arena_expr_ptr(arena, ov);
      pthin_primary_set_init_overflow(oe, hline, hcol);
      he = pipeline_arena_expr_ptr(arena, head_ref);
      hp = he as *i32;
      hp[4] = ov;
      hp[5] = 0;
      cur = ov;
    }
    while (off >= 127) {
      let ce: *u8 = pipeline_arena_expr_ptr(arena, cur);
      let cp: *i32 = ce as *i32;
      let next: i32 = cp[4];
      if (next <= 0) {
        let nv: i32 = ast_ast_arena_expr_alloc(arena);
        if (nv == 0) {
          return -1;
        }
        ce = pipeline_arena_expr_ptr(arena, cur);
        cp = ce as *i32;
        cp[4] = nv;
        cp[5] = 0;
        let ne: *u8 = pipeline_arena_expr_ptr(arena, nv);
        pthin_primary_set_init_overflow(ne, hline, hcol);
        next = nv;
      }
      off = off - 127;
      cur = next;
    }
    let te: *u8 = pipeline_arena_expr_ptr(arena, cur);
    let tp: *i32 = te as *i32;
    te[32 + off] = bv;
    if (tp[72] < off + 1) {
      tp[72] = off + 1;
    }
    he = pipeline_arena_expr_ptr(arena, head_ref);
    hp = he as *i32;
    hp[72] = total + 1;
  }
  return 0;
}

/**
 * Copy a field name from the source span and append the field.
 * @param arena *u8 — AST arena; null returns -1
 * @param lit_ref i32 — struct literal; not positive returns -1
 * @param source *u8 — source slice; null returns -1
 * @param start usize — name start
 * @param nlen i32 — name length; outside 1..255 returns -1
 * @param init_ref i32 — field value expr
 * @return i32 — pipeline_expr_append_struct_lit_field result, or -1
 * PLATFORM: WINDOWS.
 */
#[no_mangle]
export function parser_asm_struct_lit_append_field_src_c(arena: *u8, lit_ref: i32, source: *u8, start: usize, nlen: i32, init_ref: i32): i32 {
  let name: u8[256] = [];
  name[0] = 0;
  if (arena == 0 as *u8 || source == 0 as *u8 || lit_ref <= 0 || nlen <= 0 || nlen > 255) {
    return -1;
  }
  unsafe {
    pthin_primary_set_copy_name(&name[0], source, start, nlen);
    return pipeline_expr_append_struct_lit_field(arena, lit_ref, &name[0], nlen, init_ref);
  }
}

/**
 * Append a shorthand field `{ x }`. Builds a VAR node named x, then
 * appends it as the field value.
 * @param arena *u8 — AST arena; null returns -1
 * @param lit_ref i32 — struct literal; 0 or less returns -1
 * @param source *u8 — source slice; null returns -1
 * @param start usize — name start
 * @param nlen i32 — name length; outside 1..255 returns -1
 * @return i32 — pipeline_expr_append_struct_lit_field result, or -1
 * PLATFORM: WINDOWS.
 */
#[no_mangle]
export function parser_asm_struct_lit_append_shorthand_src_c(arena: *u8, lit_ref: i32, source: *u8, start: usize, nlen: i32): i32 {
  let name: u8[256] = [];
  name[0] = 0;
  if (arena == 0 as *u8 || source == 0 as *u8 || lit_ref <= 0 || nlen <= 0 || nlen > 255) {
    return -1;
  }
  unsafe {
    pthin_primary_set_copy_name(&name[0], source, start, nlen);
    let vref: i32 = ast_ast_arena_expr_alloc(arena);
    if (vref == 0) {
      return -1;
    }
    let ve: *u8 = pipeline_arena_expr_ptr(arena, vref);
    if (ve == 0 as *u8) {
      return -1;
    }
    pthin_primary_set_finish_zeros(ve);
    let vp: *i32 = ve as *i32;
    vp[0] = 3;
    vp[2] = 0;
    vp[3] = 0;
    vp[4] = 0;
    vp[5] = 0;
    vp[6] = 0;
    vp[7] = 0;
    vp[72] = nlen;
    let i: i32 = 0;
    while (i < 128) {
      if (i < nlen) {
        ve[32 + i] = name[i];
      } else {
        ve[32 + i] = 0;
      }
      i = i + 1;
    }
    return pipeline_expr_append_struct_lit_field(arena, lit_ref, &name[0], nlen, vref);
  }
}

/**
 * Parse a struct-literal field value with the expression parser.
 * Does not raise the field-depth counter.
 * @param arena *u8 — AST arena; null returns 0
 * @param lex_inout *u8 — cursor; null returns 0
 * @param source *u8 — source slice; null returns 0
 * @param out_ok *i32 — ok out; null returns 0
 * @param out_expr_ref *i32 — expr out; null returns 0
 * @return i32 — parse_expr result, or 0 when an argument is null
 * PLATFORM: WINDOWS.
 */
#[no_mangle]
export function parser_asm_struct_lit_parse_field_value_c(arena: *u8, lex_inout: *u8, source: *u8, out_ok: *i32, out_expr_ref: *i32): i32 {
  if (arena == 0 as *u8 || lex_inout == 0 as *u8 || source == 0 as *u8 || out_ok == 0 as *i32 || out_expr_ref == 0 as *i32) {
    return 0;
  }
  unsafe {
    return parser_parse_expr_ptr_into_c(arena, lex_inout, source, out_ok, out_expr_ref);
  }
}
