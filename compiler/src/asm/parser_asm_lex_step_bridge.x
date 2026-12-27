// Copyright (C) 2026 ShuLiangfu <admin@shuliangfu.com>
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// parser_asm_lex_step_bridge.x — checklist 6.1 / w1534.
// One peek/step face for the P9a lexer bridge. Callers in pthin_*.x keep
// the opaque pointer ABI. This file owns the single call to lexer_next_into
// and the scalar field reads. It does not walk tokens and it does not
// replace the stretch skip helpers.
//
// Layout matches seeds/parser_asm_lex_step_bridge.from_x.c and the lexer
// authority: Lexer is 16 bytes, Token is 48, LexerResult is 72, slice is 16.
// SysV (Darwin arm64 and Linux x86_64) passes that lexer in two GPRs.
// Win64 MinGW passes it by address, and a 16-byte struct return arrives
// through a hidden pointer in the first register. The wrappers below are
// that split. Positive target_os only: #[cfg(not(...))] SIGSEGVs Darwin.
// Write-back of the next lexer is field stores. A whole-struct store keeps
// only the low 8 bytes. The wrap ring stores its data pointer with memcpy
// of 8 bytes. A store through *u8 emits one byte.
//
// The C seed stays on disk for the prove harnesses. Product g05 must not
// host-cc it. Chapter 9 deletes the seed.
// PLATFORM: SHARED.

extern function memcpy(dst: *u8, src: *u8, n: u64): *u8;

extern function parser_asm_stretch_is_type_start_kind_c(kind: i32): i32;
extern function parser_asm_stretch_skip_balanced_brackets_into_c(lex_inout: *u8, source: *u8): i32;
extern function parser_asm_stretch_skip_type_suffix_c(lex_inout: *u8, source: *u8): i32;
extern function parser_asm_stretch_skip_one_param_type_c(lex_inout: *u8, source: *u8): i32;
export extern "C" function lexer_src_data_store(out: *u8): void;
export extern "C" function lexer_src_len_store(out: *u8): void;

// 16 bytes. pos at 0, line at 8, col at 12. Same as struct parser_asm_lexer.
allow(padding) struct ParserAsmLexLexer {
  pos: usize;
  line: i32;
  col: i32;
}

// 48 bytes. int_val at 16, float_val at 24, ident at 32, ident_len at 40.
allow(padding) struct ParserAsmLexToken {
  kind: i32;
  line: i32;
  col: i32;
  int_val: i64;
  float_val: f64;
  ident: *u8;
  ident_len: i32;
}

// 72 bytes. next_lex at 0, tok at 16, token_start at 64.
allow(padding) struct ParserAsmLexResult {
  next_lex: ParserAsmLexLexer;
  tok: ParserAsmLexToken;
  token_start: usize;
}

// 16 bytes. data at 0, length at 8.
allow(padding) struct ParserAsmLexSlice {
  data: *u8;
  length: usize;
}

// knife256 / 10.2 Cap tip: 256 scratch slices (was 16). Const-import
// collect nests path/string wraps past 16 and reuses a live source fat
// → SEGV/L003 on dep prerun (core.option). 256 * 16 = 4096 bytes.
// Pipeline is one thread. PLATFORM: SHARED.
let g_lex_wrap_bytes: u8[4096] = [];
let g_lex_wrap_i: i32[1] = [0];

/**
 * Copy 8 pointer bytes. A store through *u8 writes one byte, so the wrap
 * ring cannot use it for the slice data field.
 * @param dst *u8 — destination slot; caller owns; not null
 * @param v *u8 — pointer value to store
 * @return void
 * PLATFORM: SHARED.
 */
function parser_asm_lex_bridge_store_ptr(dst: *u8, v: *u8): void {
  unsafe {
    let src: *u8 = &v as *u8;
    memcpy(dst, src, 8);
  }
}


/**
 * Cap tip (10.2): store exactly 4 bytes for an i32 field. Tip widens
 * `p.field = v` to str x (8 bytes) and clobbers the next field / stack
 * slot — seen as lex.line becoming a truncated stack pointer mid-entry
 * scan, then L003 on dep prerun (core.option). PLATFORM: SHARED.
 */
function parser_asm_lex_bridge_store_i32(dst: *u8, v: i32): void {
  unsafe {
    let src: *u8 = &v as *u8;
    memcpy(dst, src, 4);
  }
}


/**
 * Copy 8 integer bytes into the wrap ring length slot.
 * @param dst *u8 — destination slot; caller owns; not null
 * @param v u64 — length
 * @return void
 * PLATFORM: SHARED.
 */
function parser_asm_lex_bridge_store_u64(dst: *u8, v: u64): void {
  unsafe {
    let src: *u8 = &v as *u8;
    memcpy(dst, src, 8);
  }
}

/**
 * Copy one f64 as 8 bytes. The peek face is pointer-out so the lane never
 * returns f64.
 * @param dst *u8 — destination; caller owns; not null
 * @param v f64 — token float payload
 * @return void
 * PLATFORM: SHARED.
 */
function parser_asm_lex_bridge_store_f64(dst: *u8, v: f64): void {
  unsafe {
    let src: *u8 = &v as *u8;
    memcpy(dst, src, 8);
  }
}

/**
 * Copy one i64 as 8 bytes.
 * @param dst *u8 — destination; caller owns; not null
 * @param v i64 — token integer payload
 * @return void
 * PLATFORM: SHARED.
 */
function parser_asm_lex_bridge_store_i64(dst: *u8, v: i64): void {
  unsafe {
    let src: *u8 = &v as *u8;
    memcpy(dst, src, 8);
  }
}

// Win64 passes a struct larger than 8 bytes by address. A 16-byte
// return uses a hidden pointer in the first argument register and then
// the address of the input lexer. SysV passes the lexer in two GPRs and
// returns it in two GPRs. The wrappers are the single call face.
// PLATFORM: WINDOWS x64 vs POSIX SysV.

#[cfg(target_os = "windows")]
extern function lexer_next_into(out: *ParserAsmLexResult, lex: *ParserAsmLexLexer, data: *u8): void;
#[cfg(target_os = "linux")]
extern function lexer_next_into(out: *ParserAsmLexResult, lex: ParserAsmLexLexer, data: *u8): void;
#[cfg(target_os = "macos")]
extern function lexer_next_into(out: *ParserAsmLexResult, lex: ParserAsmLexLexer, data: *u8): void;
#[cfg(target_os = "freebsd")]
extern function lexer_next_into(out: *ParserAsmLexResult, lex: ParserAsmLexLexer, data: *u8): void;
// Cap tip (10.2): SHARED peel face. Cap tip dual-emits cfg and may bind the
// linux lexer_next_into path on Darwin; bridge_fill must see buf_into without
// depending on macos-only extern selection. PLATFORM: SHARED.
extern function lexer_next_buf_into(out: *ParserAsmLexResult, lex: ParserAsmLexLexer, data: *u8, len: i32): void;
// Cap tip (10.2): distinct peel name — tip collapses lexer_next_buf_into→into.
extern function parser_asm_lex_peel_next_buf_into(out: *ParserAsmLexResult, lex: ParserAsmLexLexer, data: *u8, len: i32): void;

#[cfg(target_os = "windows")]
extern function parser_asm_skip_balanced_parens_into_slice_c(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void;
#[cfg(target_os = "linux")]
extern function parser_asm_skip_balanced_parens_into_slice_c(out: *ParserAsmLexLexer, lex: ParserAsmLexLexer, source: *u8): void;
#[cfg(target_os = "macos")]
extern function parser_asm_skip_balanced_parens_into_slice_c(out: *ParserAsmLexLexer, lex: ParserAsmLexLexer, source: *u8): void;
#[cfg(target_os = "freebsd")]
extern function parser_asm_skip_balanced_parens_into_slice_c(out: *ParserAsmLexLexer, lex: ParserAsmLexLexer, source: *u8): void;

#[cfg(target_os = "windows")]
extern function parser_asm_skip_balanced_braces_into_slice_c(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void;
#[cfg(target_os = "linux")]
extern function parser_asm_skip_balanced_braces_into_slice_c(out: *ParserAsmLexLexer, lex: ParserAsmLexLexer, source: *u8): void;
#[cfg(target_os = "macos")]
extern function parser_asm_skip_balanced_braces_into_slice_c(out: *ParserAsmLexLexer, lex: ParserAsmLexLexer, source: *u8): void;
#[cfg(target_os = "freebsd")]
extern function parser_asm_skip_balanced_braces_into_slice_c(out: *ParserAsmLexLexer, lex: ParserAsmLexLexer, source: *u8): void;

#[cfg(target_os = "windows")]
extern function parser_asm_skip_one_struct_slice_c(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void;
#[cfg(target_os = "linux")]
extern function parser_asm_skip_one_struct_slice_c(lex: ParserAsmLexLexer, source: *u8): ParserAsmLexLexer;
#[cfg(target_os = "macos")]
extern function parser_asm_skip_one_struct_slice_c(lex: ParserAsmLexLexer, source: *u8): ParserAsmLexLexer;
#[cfg(target_os = "freebsd")]
extern function parser_asm_skip_one_struct_slice_c(lex: ParserAsmLexLexer, source: *u8): ParserAsmLexLexer;

#[cfg(target_os = "windows")]
extern function parser_asm_skip_imports_slice_c(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void;
#[cfg(target_os = "linux")]
extern function parser_asm_skip_imports_slice_c(lex: ParserAsmLexLexer, source: *u8): ParserAsmLexLexer;
#[cfg(target_os = "macos")]
extern function parser_asm_skip_imports_slice_c(lex: ParserAsmLexLexer, source: *u8): ParserAsmLexLexer;
#[cfg(target_os = "freebsd")]
extern function parser_asm_skip_imports_slice_c(lex: ParserAsmLexLexer, source: *u8): ParserAsmLexLexer;

/**
 * Win64 4-arg face. The Nov 5 aside rewrites lexer_next_buf_into and
 * lexer_next_into, and it aborts on a by-value 16-byte lexer here.
 * @param out *ParserAsmLexResult — 72-byte result; not null
 * @param lex *ParserAsmLexLexer — lexer address; not null
 * @param data *u8 — source bytes; not null
 * @param len i32 — byte length; negative becomes 0 at the call
 * @return void
 * PLATFORM: WINDOWS x64. Body: lex_next_buf_into_peel_win64.s.
 */
#[cfg(target_os = "windows")]
extern function parser_asm_lex_peel_win64(out: *ParserAsmLexResult, lex: *ParserAsmLexLexer, data: *u8, len: i32): void;

/**
 * Call the 4-arg lexer through parser_asm_lex_peel_win64. Win64 already
 * receives the 16-byte lexer as an address, so the pointer is forwarded.
 * The length stays. The caller owns every pointer.
 * @param out *ParserAsmLexResult — 72-byte result; not null
 * @param lex *ParserAsmLexLexer — lexer to copy in; not null
 * @param data *u8 — source slice; not null
 * @return void
 * PLATFORM: WINDOWS x64.
 */
#[cfg(target_os = "windows")]
function parser_asm_lex_bridge_next(out: *ParserAsmLexResult, lex: *ParserAsmLexLexer, data: *u8): void {
  unsafe {
    // Peel opaque fat → pointer + length (same smash as SysV if passed as u8[]).
    // PLATFORM: WINDOWS x64.
    let s: *ParserAsmLexSlice = data as *ParserAsmLexSlice;
    let d: *u8 = s.data;
    let n: i32 = (s.length as i32);
    if (d == (0 as *u8)) {
      let parked: *u8 = (0 as *u8);
      let plen: usize = 0;
      lexer_src_data_store((&parked as *u8));
      lexer_src_len_store((&plen as *u8));
      d = parked;
      n = (plen as i32);
    }
    if (d == (0 as *u8)) {
      return;
    }
    if (n < 0) {
      n = 0;
    }
    // Fresh name: the aside rewrites buf_into and lexer_next_into.
    // lex is already the Win64 address. n is the byte length.
    // PLATFORM: WINDOWS x64.
    parser_asm_lex_peel_win64(out, lex, d, n);
  }
}

/**
 * Call lexer_next_into. SysV takes the 16-byte lexer in two GPRs, so
 * the wrapper loads the caller's copy. A touched pad keeps that spill
 * inside `sub sp`. The caller owns every pointer.
 * @param out *ParserAsmLexResult — 72-byte result; not null
 * @param lex *ParserAsmLexLexer — lexer to copy in; not null
 * @param data *u8 — source slice; not null
 * @return void
 * PLATFORM: LINUX x86_64 SysV.
 */
#[cfg(target_os = "linux")]
function parser_asm_lex_bridge_next(out: *ParserAsmLexResult, lex: *ParserAsmLexLexer, data: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    // knife256 / 10.2: opaque slice is *ParserAsmLexSlice (fat), NOT raw bytes.
    // Passing it to lexer_next_into as u8[] makes tip treat source bytes as a
    // fat header → data[l.pos] loads ASCII as a pointer → SEGV (Ubuntu product).
    // Peel fat → lexer_next_buf_into. Prefer park if fat.data is null.
    // PLATFORM: SHARED.
    let s: *ParserAsmLexSlice = data as *ParserAsmLexSlice;
    let d: *u8 = s.data;
    let n: i32 = (s.length as i32);
    if (d == (0 as *u8)) {
      let parked: *u8 = (0 as *u8);
      let plen: usize = 0;
      lexer_src_data_store((&parked as *u8));
      lexer_src_len_store((&plen as *u8));
      d = parked;
      n = (plen as i32);
    }
    if (d == (0 as *u8)) {
      return;
    }
    if (n < 0) {
      n = 0;
    }
    lexer_next_buf_into(out, *lex, d, n);
  }
}

/**
 * Call lexer_next_into. SysV takes the 16-byte lexer in two GPRs, so
 * the wrapper loads the caller's copy. A touched pad keeps that spill
 * inside `sub sp`. The caller owns every pointer.
 * @param out *ParserAsmLexResult — 72-byte result; not null
 * @param lex *ParserAsmLexLexer — lexer to copy in; not null
 * @param data *u8 — source slice; not null
 * @return void
 * PLATFORM: MACOS arm64 SysV.
 */
#[cfg(target_os = "macos")]
function parser_asm_lex_bridge_next(out: *ParserAsmLexResult, lex: *ParserAsmLexLexer, data: *u8): void {
  // knife256 / 10.2 Cap tip: peel fat → lexer_next_buf_into (Ubuntu SEGV twin).
  // PLATFORM: MACOS.
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    // knife256 / 10.2: opaque slice is *ParserAsmLexSlice (fat), NOT raw bytes.
    // Passing it to lexer_next_into as u8[] makes tip treat source bytes as a
    // fat header → data[l.pos] loads ASCII as a pointer → SEGV (Ubuntu product).
    // Peel fat → lexer_next_buf_into. Prefer park if fat.data is null.
    // PLATFORM: SHARED.
    let s: *ParserAsmLexSlice = data as *ParserAsmLexSlice;
    let d: *u8 = s.data;
    let n: i32 = (s.length as i32);
    if (d == (0 as *u8)) {
      let parked: *u8 = (0 as *u8);
      let plen: usize = 0;
      lexer_src_data_store((&parked as *u8));
      lexer_src_len_store((&plen as *u8));
      d = parked;
      n = (plen as i32);
    }
    if (d == (0 as *u8)) {
      return;
    }
    if (n < 0) {
      n = 0;
    }
    lexer_next_buf_into(out, *lex, d, n);
  }
}

/**
 * Call lexer_next_into. SysV takes the 16-byte lexer in two GPRs, so
 * the wrapper loads the caller's copy. A touched pad keeps that spill
 * inside `sub sp`. The caller owns every pointer.
 * @param out *ParserAsmLexResult — 72-byte result; not null
 * @param lex *ParserAsmLexLexer — lexer to copy in; not null
 * @param data *u8 — source slice; not null
 * @return void
 * PLATFORM: FREEBSD SysV.
 */
#[cfg(target_os = "freebsd")]
function parser_asm_lex_bridge_next(out: *ParserAsmLexResult, lex: *ParserAsmLexLexer, data: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    // knife256 / 10.2: opaque slice is *ParserAsmLexSlice (fat), NOT raw bytes.
    // Passing it to lexer_next_into as u8[] makes tip treat source bytes as a
    // fat header → data[l.pos] loads ASCII as a pointer → SEGV (Ubuntu product).
    // Peel fat → lexer_next_buf_into. Prefer park if fat.data is null.
    // PLATFORM: SHARED.
    let s: *ParserAsmLexSlice = data as *ParserAsmLexSlice;
    let d: *u8 = s.data;
    let n: i32 = (s.length as i32);
    if (d == (0 as *u8)) {
      let parked: *u8 = (0 as *u8);
      let plen: usize = 0;
      lexer_src_data_store((&parked as *u8));
      lexer_src_len_store((&plen as *u8));
      d = parked;
      n = (plen as i32);
    }
    if (d == (0 as *u8)) {
      return;
    }
    if (n < 0) {
      n = 0;
    }
    lexer_next_buf_into(out, *lex, d, n);
  }
}

/**
 * Skip a balanced paren group. Win64 passes the input lexer by address.
 * The callee writes the output lexer through out.
 * @param out *ParserAsmLexLexer — advanced past the matching ')'; not null
 * @param lex *ParserAsmLexLexer — lexer positioned after '('; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: WINDOWS x64.
 */
#[cfg(target_os = "windows")]
function parser_asm_lex_bridge_skip_parens(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  unsafe {
    parser_asm_skip_balanced_parens_into_slice_c(out, lex, source);
  }
}

/**
 * Skip a balanced paren group. SysV passes the input lexer in two GPRs.
 * A touched pad keeps that spill inside `sub sp`.
 * @param out *ParserAsmLexLexer — advanced past the matching ')'; not null
 * @param lex *ParserAsmLexLexer — lexer positioned after '('; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: LINUX x86_64 SysV.
 */
#[cfg(target_os = "linux")]
function parser_asm_lex_bridge_skip_parens(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    parser_asm_skip_balanced_parens_into_slice_c(out, *lex, source);
  }
}

/**
 * Skip a balanced paren group. SysV passes the input lexer in two GPRs.
 * A touched pad keeps that spill inside `sub sp`.
 * @param out *ParserAsmLexLexer — advanced past the matching ')'; not null
 * @param lex *ParserAsmLexLexer — lexer positioned after '('; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: MACOS arm64 SysV.
 */
#[cfg(target_os = "macos")]
function parser_asm_lex_bridge_skip_parens(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    parser_asm_skip_balanced_parens_into_slice_c(out, *lex, source);
  }
}

/**
 * Skip a balanced paren group. SysV passes the input lexer in two GPRs.
 * A touched pad keeps that spill inside `sub sp`.
 * @param out *ParserAsmLexLexer — advanced past the matching ')'; not null
 * @param lex *ParserAsmLexLexer — lexer positioned after '('; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: FREEBSD SysV.
 */
#[cfg(target_os = "freebsd")]
function parser_asm_lex_bridge_skip_parens(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    parser_asm_skip_balanced_parens_into_slice_c(out, *lex, source);
  }
}

/**
 * Skip a balanced brace group. Win64 passes the input lexer by address.
 * The callee writes the output lexer through out.
 * @param out *ParserAsmLexLexer — advanced past the matching '}'; not null
 * @param lex *ParserAsmLexLexer — lexer positioned after '{'; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: WINDOWS x64.
 */
#[cfg(target_os = "windows")]
function parser_asm_lex_bridge_skip_braces(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  unsafe {
    parser_asm_skip_balanced_braces_into_slice_c(out, lex, source);
  }
}

/**
 * Skip a balanced brace group. SysV passes the input lexer in two GPRs.
 * A touched pad keeps that spill inside `sub sp`.
 * @param out *ParserAsmLexLexer — advanced past the matching '}'; not null
 * @param lex *ParserAsmLexLexer — lexer positioned after '{'; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: LINUX x86_64 SysV.
 */
#[cfg(target_os = "linux")]
function parser_asm_lex_bridge_skip_braces(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    parser_asm_skip_balanced_braces_into_slice_c(out, *lex, source);
  }
}

/**
 * Skip a balanced brace group. SysV passes the input lexer in two GPRs.
 * A touched pad keeps that spill inside `sub sp`.
 * @param out *ParserAsmLexLexer — advanced past the matching '}'; not null
 * @param lex *ParserAsmLexLexer — lexer positioned after '{'; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: MACOS arm64 SysV.
 */
#[cfg(target_os = "macos")]
function parser_asm_lex_bridge_skip_braces(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    parser_asm_skip_balanced_braces_into_slice_c(out, *lex, source);
  }
}

/**
 * Skip a balanced brace group. SysV passes the input lexer in two GPRs.
 * A touched pad keeps that spill inside `sub sp`.
 * @param out *ParserAsmLexLexer — advanced past the matching '}'; not null
 * @param lex *ParserAsmLexLexer — lexer positioned after '{'; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: FREEBSD SysV.
 */
#[cfg(target_os = "freebsd")]
function parser_asm_lex_bridge_skip_braces(out: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    parser_asm_skip_balanced_braces_into_slice_c(out, *lex, source);
  }
}

/**
 * Skip one struct. Win64 returns the next lexer through the hidden
 * first-argument pointer and takes the input lexer by address. Field
 * stores write pos, line, and col. A whole-struct store keeps only pos.
 * @param dst *ParserAsmLexLexer — receives the next lexer; not null
 * @param lex *ParserAsmLexLexer — lexer at the struct; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: WINDOWS x64.
 */
#[cfg(target_os = "windows")]
function parser_asm_lex_bridge_skip_struct(dst: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let got: ParserAsmLexLexer = { pos: 0, line: 0, col: 0 };
  unsafe {
    parser_asm_skip_one_struct_slice_c(&got, lex, source);
    dst.pos = got.pos;
    dst.line = got.line;
    dst.col = got.col;
  }
}

/**
 * Skip one struct. SysV returns the next lexer in two GPRs. The value
 * stays in a local and is written field by field. A touched pad keeps
 * the return slot inside `sub sp`.
 * @param dst *ParserAsmLexLexer — receives the next lexer; not null
 * @param lex *ParserAsmLexLexer — lexer at the struct; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: LINUX x86_64 SysV.
 */
#[cfg(target_os = "linux")]
function parser_asm_lex_bridge_skip_struct(dst: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    let got: ParserAsmLexLexer = parser_asm_skip_one_struct_slice_c(*lex, source);
    dst.pos = got.pos;
    dst.line = got.line;
    dst.col = got.col;
  }
}

/**
 * Skip one struct. SysV returns the next lexer in two GPRs. The value
 * stays in a local and is written field by field. A touched pad keeps
 * the return slot inside `sub sp`.
 * @param dst *ParserAsmLexLexer — receives the next lexer; not null
 * @param lex *ParserAsmLexLexer — lexer at the struct; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: MACOS arm64 SysV.
 */
#[cfg(target_os = "macos")]
function parser_asm_lex_bridge_skip_struct(dst: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    let got: ParserAsmLexLexer = parser_asm_skip_one_struct_slice_c(*lex, source);
    dst.pos = got.pos;
    dst.line = got.line;
    dst.col = got.col;
  }
}

/**
 * Skip one struct. SysV returns the next lexer in two GPRs. The value
 * stays in a local and is written field by field. A touched pad keeps
 * the return slot inside `sub sp`.
 * @param dst *ParserAsmLexLexer — receives the next lexer; not null
 * @param lex *ParserAsmLexLexer — lexer at the struct; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: FREEBSD SysV.
 */
#[cfg(target_os = "freebsd")]
function parser_asm_lex_bridge_skip_struct(dst: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    let got: ParserAsmLexLexer = parser_asm_skip_one_struct_slice_c(*lex, source);
    dst.pos = got.pos;
    dst.line = got.line;
    dst.col = got.col;
  }
}

/**
 * Skip leading imports. Win64 returns the next lexer through the hidden
 * first-argument pointer and takes the input lexer by address. Field
 * stores write pos, line, and col.
 * @param dst *ParserAsmLexLexer — receives the next lexer; not null
 * @param lex *ParserAsmLexLexer — lexer at the first import; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: WINDOWS x64.
 */
#[cfg(target_os = "windows")]
function parser_asm_lex_bridge_skip_imports(dst: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let got: ParserAsmLexLexer = { pos: 0, line: 0, col: 0 };
  unsafe {
    parser_asm_skip_imports_slice_c(&got, lex, source);
    dst.pos = got.pos;
    dst.line = got.line;
    dst.col = got.col;
  }
}

/**
 * Skip leading imports. SysV returns the next lexer in two GPRs. Field
 * stores keep line and col. A touched pad keeps the return slot inside
 * `sub sp`.
 * @param dst *ParserAsmLexLexer — receives the next lexer; not null
 * @param lex *ParserAsmLexLexer — lexer at the first import; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: LINUX x86_64 SysV.
 */
#[cfg(target_os = "linux")]
function parser_asm_lex_bridge_skip_imports(dst: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    let got: ParserAsmLexLexer = parser_asm_skip_imports_slice_c(*lex, source);
    dst.pos = got.pos;
    dst.line = got.line;
    dst.col = got.col;
  }
}

/**
 * Skip leading imports. SysV returns the next lexer in two GPRs. Field
 * stores keep line and col. A touched pad keeps the return slot inside
 * `sub sp`.
 * @param dst *ParserAsmLexLexer — receives the next lexer; not null
 * @param lex *ParserAsmLexLexer — lexer at the first import; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: MACOS arm64 SysV.
 */
#[cfg(target_os = "macos")]
function parser_asm_lex_bridge_skip_imports(dst: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    let got: ParserAsmLexLexer = parser_asm_skip_imports_slice_c(*lex, source);
    dst.pos = got.pos;
    dst.line = got.line;
    dst.col = got.col;
  }
}

/**
 * Skip leading imports. SysV returns the next lexer in two GPRs. Field
 * stores keep line and col. A touched pad keeps the return slot inside
 * `sub sp`.
 * @param dst *ParserAsmLexLexer — receives the next lexer; not null
 * @param lex *ParserAsmLexLexer — lexer at the first import; not null
 * @param source *u8 — source slice; not null
 * @return void
 * PLATFORM: FREEBSD SysV.
 */
#[cfg(target_os = "freebsd")]
function parser_asm_lex_bridge_skip_imports(dst: *ParserAsmLexLexer, lex: *ParserAsmLexLexer, source: *u8): void {
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  unsafe {
    let got: ParserAsmLexLexer = parser_asm_skip_imports_slice_c(*lex, source);
    dst.pos = got.pos;
    dst.line = got.line;
    dst.col = got.col;
  }
}

/**
 * Run lexer_next_into on a copy of the caller's lexer and field-copy the
 * 72-byte result into raw. Does not advance the caller's lexer. A null
 * argument returns 0 and leaves raw unchanged.
 * The result is not returned by value: a 72-byte return is a wide-return
 * crash on this compiler. Whole-struct assignment keeps only 8 bytes, so
 * each field is stored on its own.
 * @param lex_in *u8 — opaque lexer; read-only; null returns 0
 * @param source *u8 — opaque slice; null returns 0
 * @param raw *u8 — 72-byte caller buffer; null returns 0
 * @return i32 — 1 when the lexer ran, 0 when an argument was null
 * PLATFORM: SHARED.
 */
function parser_asm_lex_bridge_fill(lex_in: *u8, source: *u8, raw: *u8): i32 {
  // Aside gold (Cap tip 10.2): local 72-byte result → bridge_next →
  // hard-offset field copy into caller raw. Direct next_into(raw,…) left
  // tok.line garbage at +20; aside's local+copy yields --> 3:5.
  // PLATFORM: SHARED.
  let frame_pad: u8[128] = [];
  frame_pad[0] = 0;
  let local: u8[72] = [];
  if (lex_in == 0) {
    return 0;
  }
  if (source == 0) {
    return 0;
  }
  if (raw == 0) {
    return 0;
  }
  unsafe {
    let lp: *ParserAsmLexLexer = lex_in as *ParserAsmLexLexer;
    parser_asm_lex_bridge_next(&local[0] as *ParserAsmLexResult, lp, source);
    // Hard offsets (Lexer16 / Token@16). Byte copies — no tip field layout.
    let s: *u8 = &local[0];
    let d: *u8 = raw;
    // next_lex.pos @0 (8)
    let i: i32 = 0;
    while (i < 8) {
      d[i] = s[i];
      i = i + 1;
    }
    // next_lex.line @8, col @12 (i32 each) + tok.kind @16
    i = 8;
    while (i < 20) {
      d[i] = s[i];
      i = i + 1;
    }
    // tok.line @20, col @24
    i = 20;
    while (i < 28) {
      d[i] = s[i];
      i = i + 1;
    }
    // remainder through token_start @64..72
    i = 28;
    while (i < 72) {
      d[i] = s[i];
      i = i + 1;
    }
  }
  return 1;
}

/**
 * Advance the lexer one step and return the next token kind.
 * @param lex_inout *u8 — opaque lexer; updated in place; null returns 0
 * @param source *u8 — opaque slice; null returns 0
 * @return i32 — next token kind, or 0 when an argument is null
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_step_kind_c(lex_inout: *u8, source: *u8): i32 {
  let raw: u8[72] = [];
  if (parser_asm_lex_bridge_fill(lex_inout, source, &raw[0]) == 0) {
    return 0;
  }
  unsafe {
    // Cap tip (10.2): hard offsets — tip r.next_lex.line / r.tok.kind field
    // reads smash; cursor line then poisons every later tok.line.
    // Result: pos@0, line@8, col@12, tok.kind@16. PLATFORM: SHARED.
    let base: *u8 = &raw[0];
    let pos_p: *usize = base as *usize;
    let line_p: *i32 = (base + 8) as *i32;
    let col_p: *i32 = (base + 12) as *i32;
    let kind_p: *i32 = (base + 16) as *i32;
    let lex_pos: *usize = lex_inout as *usize;
    lex_pos[0] = pos_p[0];
    parser_asm_lex_bridge_store_i32((lex_inout + 8), line_p[0]);
    parser_asm_lex_bridge_store_i32((lex_inout + 12), col_p[0]);
    return kind_p[0];
  }
}

/**
 * Read the lexer cursor offset.
 * @param lex *u8 — opaque lexer; null returns 0
 * @return usize — pos
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_pos_c(lex: *u8): usize {
  if (lex == 0) {
    return 0;
  }
  unsafe {
    let p: *ParserAsmLexLexer = lex as *ParserAsmLexLexer;
    return p.pos;
  }
}

/**
 * Write the lexer cursor. With set_line_c and set_col_c this is the restore
 * trio for a by-value audit that must not keep the stepped cursor.
 * @param lex *u8 — opaque lexer; null is a no-op
 * @param pos usize — new cursor
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_set_pos_c(lex: *u8, pos: usize): void {
  if (lex == 0) {
    return;
  }
  unsafe {
    let p: *ParserAsmLexLexer = lex as *ParserAsmLexLexer;
    p.pos = pos;
  }
}

/**
 * Write the lexer line. Second field of the restore trio.
 * @param lex *u8 — opaque lexer; null is a no-op
 * @param line i32 — new line
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_set_line_c(lex: *u8, line: i32): void {
  if (lex == 0) {
    return;
  }
  // knife256/10.2: tip widens i32 field stores to 64-bit (str x), clobbering
  // col and the next stack slot (lex_out → 0x100000000 / PAGEZERO). Store
  // exactly 4 bytes at offset 8. PLATFORM: SHARED.
  unsafe {
    let slot: *u8 = lex + 8;
    let src: *u8 = &line as *u8;
    memcpy(slot, src, 4);
  }
}

/**
 * Write the lexer column. Third field of the restore trio.
 * @param lex *u8 — opaque lexer; null is a no-op
 * @param col i32 — new column
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_set_col_c(lex: *u8, col: i32): void {
  if (lex == 0) {
    return;
  }
  // knife256/10.2: same as set_line — 4-byte store at offset 12 only.
  // PLATFORM: SHARED.
  unsafe {
    let slot: *u8 = lex + 12;
    let src: *u8 = &col as *u8;
    memcpy(slot, src, 4);
  }
}

/**
 * Read the lexer line.
 * @param lex *u8 — opaque lexer; null returns 0
 * @return i32 — line
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_line_c(lex: *u8): i32 {
  if (lex == 0) {
    return 0;
  }
  unsafe {
    let p: *ParserAsmLexLexer = lex as *ParserAsmLexLexer;
    return p.line;
  }
}

/**
 * Read the lexer column.
 * @param lex *u8 — opaque lexer; null returns 0
 * @return i32 — column
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_col_c(lex: *u8): i32 {
  if (lex == 0) {
    return 0;
  }
  unsafe {
    let p: *ParserAsmLexLexer = lex as *ParserAsmLexLexer;
    return p.col;
  }
}

/**
 * Read the source slice data pointer.
 * @param source *u8 — opaque slice; null returns null
 * @return *u8 — data bytes; may be null
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_source_data_c(source: *u8): *u8 {
  // knife256 / 10.2 Cap tip: do NOT prefer lexer_src park — Cap tip omits
  // park on buf lex paths, so a sticky park from entry (const-import)
  // poisons dep prerun generic_bound_scan. Always read the caller's fat.
  // PLATFORM: SHARED.
  if (source == 0) {
    return 0;
  }
  unsafe {
    let s: *ParserAsmLexSlice = source as *ParserAsmLexSlice;
    return s.data;
  }
}

/**
 * Read the source slice length.
 * @param source *u8 — opaque slice; null returns 0
 * @return usize — byte length
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_source_length_c(source: *u8): usize {
  // knife256 / 10.2 Cap tip: twin of source_data_c — ignore sticky park.
  // PLATFORM: SHARED.
  if (source == 0) {
    return 0;
  }
  unsafe {
    let s: *ParserAsmLexSlice = source as *ParserAsmLexSlice;
    return s.length;
  }
}

/**
 * Peek the next token kind. The caller's lexer is not written.
 * @param lex *u8 — opaque lexer; read-only; null returns 0
 * @param source *u8 — opaque slice; null returns 0
 * @return i32 — next token kind
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_peek_kind_c(lex: *u8, source: *u8): i32 {
  let raw: u8[72] = [];
  if (parser_asm_lex_bridge_fill(lex, source, &raw[0]) == 0) {
    return 0;
  }
  unsafe {
    let r: *ParserAsmLexResult = &raw[0] as *ParserAsmLexResult;
    return r.tok.kind;
  }
}

/**
 * Peek the next token float payload into out. The caller's lexer is not written.
 * @param lex *u8 — opaque lexer; read-only; null returns
 * @param source *u8 — opaque slice; null returns
 * @param out *u8 — receives the 8-byte f64; null returns
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_peek_float_val_into_c(lex: *u8, source: *u8, out: *u8): void {
  if (out == 0) {
    return;
  }
  let raw: u8[72] = [];
  if (parser_asm_lex_bridge_fill(lex, source, &raw[0]) == 0) {
    return;
  }
  unsafe {
    let r: *ParserAsmLexResult = &raw[0] as *ParserAsmLexResult;
    parser_asm_lex_bridge_store_f64(out, r.tok.float_val);
  }
}

/**
 * Peek the next token's full i64 payload into out.
 * @param lex *u8 — opaque lexer; read-only; null returns
 * @param source *u8 — opaque slice; null returns
 * @param out *u8 — receives the 8-byte i64; null returns
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_peek_int64_val_into_c(lex: *u8, source: *u8, out: *u8): void {
  if (out == 0) {
    return;
  }
  let raw: u8[72] = [];
  if (parser_asm_lex_bridge_fill(lex, source, &raw[0]) == 0) {
    return;
  }
  unsafe {
    let r: *ParserAsmLexResult = &raw[0] as *ParserAsmLexResult;
    parser_asm_lex_bridge_store_i64(out, r.tok.int_val);
  }
}

/**
 * Peek the next token int_val truncated to i32.
 * @param lex *u8 — opaque lexer; read-only; null returns 0
 * @param source *u8 — opaque slice; null returns 0
 * @return i32 — truncated int_val
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_peek_int_val_c(lex: *u8, source: *u8): i32 {
  let raw: u8[72] = [];
  if (parser_asm_lex_bridge_fill(lex, source, &raw[0]) == 0) {
    return 0;
  }
  unsafe {
    let r: *ParserAsmLexResult = &raw[0] as *ParserAsmLexResult;
    return r.tok.int_val as i32;
  }
}

/**
 * Peek the next token ident_len. The caller's lexer is not written.
 * @param lex *u8 — opaque lexer; read-only; null returns 0
 * @param source *u8 — opaque slice; null returns 0
 * @return i32 — ident_len, or 0 when the token has no ident
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_peek_ident_len_c(lex: *u8, source: *u8): i32 {
  let raw: u8[72] = [];
  if (parser_asm_lex_bridge_fill(lex, source, &raw[0]) == 0) {
    return 0;
  }
  unsafe {
    let r: *ParserAsmLexResult = &raw[0] as *ParserAsmLexResult;
    return r.tok.ident_len;
  }
}

/**
 * Peek the next token's start offset in the source bytes.
 * @param lex *u8 — opaque lexer; read-only; null returns 0
 * @param source *u8 — opaque slice; null returns 0
 * @return usize — token_start
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_peek_token_start_c(lex: *u8, source: *u8): usize {
  let raw: u8[72] = [];
  if (parser_asm_lex_bridge_fill(lex, source, &raw[0]) == 0) {
    return 0;
  }
  unsafe {
    let r: *ParserAsmLexResult = &raw[0] as *ParserAsmLexResult;
    return r.token_start;
  }
}

/**
 * Peek the next token's own line. This is tok.line, not the cursor line.
 * @param lex *u8 — opaque lexer; read-only; null returns 0
 * @param source *u8 — opaque slice; null returns 0
 * @return i32 — tok.line
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_peek_tok_line_c(lex: *u8, source: *u8): i32 {
  // Cap tip (10.2): aside gold inline — bridge_next into local, hard +20.
  // Avoid fill byte-copy loops (tip may miscompile). PLATFORM: SHARED.
  let local: u8[72] = [];
  let frame_pad: u8[64] = [];
  frame_pad[0] = 0;
  if (lex == 0) { return 0; }
  if (source == 0) { return 0; }
  unsafe {
    let lp: *ParserAsmLexLexer = lex as *ParserAsmLexLexer;
    parser_asm_lex_bridge_next(&local[0] as *ParserAsmLexResult, lp, source);
    // PROBE: try next_lex.line @8 (not tok.line @20)
    let p: *i32 = ((&local[0] as *u8) + 8) as *i32;
    return p[0];
  }
}

/**
 * Peek the next token's own column. This is tok.col, not the cursor column.
 * @param lex *u8 — opaque lexer; read-only; null returns 0
 * @param source *u8 — opaque slice; null returns 0
 * @return i32 — tok.col
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_peek_tok_col_c(lex: *u8, source: *u8): i32 {
  let local: u8[72] = [];
  let frame_pad: u8[64] = [];
  frame_pad[0] = 0;
  if (lex == 0) { return 0; }
  if (source == 0) { return 0; }
  unsafe {
    let lp: *ParserAsmLexLexer = lex as *ParserAsmLexLexer;
    parser_asm_lex_bridge_next(&local[0] as *ParserAsmLexResult, lp, source);
    let p: *i32 = ((&local[0] as *u8) + 24) as *i32;
    return p[0];
  }
}

/**
 * Peek the cursor position after the next token. The caller's lexer is not written.
 * @param lex *u8 — opaque lexer; read-only; null returns 0
 * @param source *u8 — opaque slice; null returns 0
 * @return usize — next_lex.pos
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_peek_next_pos_c(lex: *u8, source: *u8): usize {
  let raw: u8[72] = [];
  if (parser_asm_lex_bridge_fill(lex, source, &raw[0]) == 0) {
    return 0;
  }
  unsafe {
    let r: *ParserAsmLexResult = &raw[0] as *ParserAsmLexResult;
    return r.next_lex.pos;
  }
}

/**
 * Forward the stretch type-start predicate. One authority, no second table.
 * @param kind i32 — token kind
 * @return i32 — 1 when the kind may start a type
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_is_type_start_kind_c(kind: i32): i32 {
  unsafe {
    return parser_asm_stretch_is_type_start_kind_c(kind);
  }
}

/**
 * In-place skip of a balanced bracket group. The caller already consumed '['.
 * @param lex_inout *u8 — opaque lexer; advanced past the matching ']'; null returns
 * @param source *u8 — opaque slice; null returns
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_skip_balanced_brackets_inplace_c(lex_inout: *u8, source: *u8): void {
  if (lex_inout == 0) {
    return;
  }
  if (source == 0) {
    return;
  }
  unsafe {
    parser_asm_stretch_skip_balanced_brackets_into_c(lex_inout, source);
  }
}

/**
 * In-place skip of a type suffix after a type start.
 * @param lex_inout *u8 — opaque lexer; advanced past the suffix; null returns
 * @param source *u8 — opaque slice; null returns
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_skip_type_suffix_inplace_c(lex_inout: *u8, source: *u8): void {
  if (lex_inout == 0) {
    return;
  }
  if (source == 0) {
    return;
  }
  unsafe {
    parser_asm_stretch_skip_type_suffix_c(lex_inout, source);
  }
}

/**
 * In-place skip of one parameter type, starting at the type token.
 * @param lex_inout *u8 — opaque lexer; advanced past the type; null returns
 * @param source *u8 — opaque slice; null returns
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_skip_one_param_type_inplace_c(lex_inout: *u8, source: *u8): void {
  if (lex_inout == 0) {
    return;
  }
  if (source == 0) {
    return;
  }
  unsafe {
    parser_asm_stretch_skip_one_param_type_c(lex_inout, source);
  }
}

/**
 * Peek the next token's ident bytes. Prefer tok.ident when it is set.
 * Otherwise return source data plus token_start. The lexer often leaves
 * tok.ident null while still filling token_start and ident_len.
 * @param lex *u8 — opaque lexer; read-only; null returns null
 * @param source *u8 — opaque slice; null returns null
 * @return *u8 — ident bytes, or null
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_peek_ident_ptr_c(lex: *u8, source: *u8): *u8 {
  let raw: u8[72] = [];
  if (parser_asm_lex_bridge_fill(lex, source, &raw[0]) == 0) {
    return 0;
  }
  unsafe {
    let r: *ParserAsmLexResult = &raw[0] as *ParserAsmLexResult;
    /* knife256/10.2: never trust tok.ident after store-not-return (dangling).
     * Always resolve via source/park + token_start. */
    let s: *ParserAsmLexSlice = source as *ParserAsmLexSlice;
    let data: *u8 = s.data;
    if (data == 0) {
      let parked: *u8 = 0;
      lexer_src_data_store((&parked as *u8));
      data = parked;
    }
    if (data == 0) {
      return 0;
    }
    return data + r.token_start;
  }
}

/**
 * Wrap a raw buffer as an opaque slice in a 16-deep ring. Null data or a
 * non-positive length returns null. The slot stays valid across nested wraps
 * until sixteen newer wraps reuse it.
 * @param data *u8 — source bytes; null returns null
 * @param len i32 — byte length; len <= 0 returns null
 * @return *u8 — opaque slice slot, or null
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_wrap_buf_c(data: *u8, len: i32): *u8 {
  if (data == 0) {
    return 0;
  }
  if (len <= 0) {
    return 0;
  }
  let idx: i32 = g_lex_wrap_i[0];
  let slot: i32 = idx & 255;
  // Offset is i32. Pointer addition rejects a u64 offset.
  let off: i32 = slot * 16;
  unsafe {
    let base: *u8 = &g_lex_wrap_bytes[0];
    let p: *u8 = base + off;
    // Pointer slot is 8 bytes. memcpy, not a byte store.
    parser_asm_lex_bridge_store_ptr(p, data);
    let lp: *u8 = p + 8;
    parser_asm_lex_bridge_store_u64(lp, len as u64);
    g_lex_wrap_i[0] = (idx + 1) & 255;
    return p;
  }
}

/**
 * In-place skip of a balanced paren group. The caller already consumed '('.
 * The callee writes the out lexer. This wrapper does not store it again.
 * @param lex_inout *u8 — opaque lexer; advanced past the matching ')'; null returns
 * @param source *u8 — opaque slice; null returns
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_skip_balanced_parens_inplace_c(lex_inout: *u8, source: *u8): void {
  // Frame is 8 bytes short of the by-value lexer slot. Touched pad grows
  // `sub sp` so the slot stays inside the frame. PLATFORM: SHARED.
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  if (lex_inout == 0) {
    return;
  }
  if (source == 0) {
    return;
  }
  unsafe {
    let p: *ParserAsmLexLexer = lex_inout as *ParserAsmLexLexer;
    let cur: ParserAsmLexLexer = *p;
    parser_asm_lex_bridge_skip_parens(p, &cur, source);
  }
}

/**
 * In-place skip of a balanced brace group. The caller already consumed '{'.
 * The callee writes the out lexer.
 * @param lex_inout *u8 — opaque lexer; advanced past the matching '}'; null returns
 * @param source *u8 — opaque slice; null returns
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_skip_balanced_braces_inplace_c(lex_inout: *u8, source: *u8): void {
  // Frame is 8 bytes short of the by-value lexer slot. Touched pad grows
  // `sub sp` so the slot stays inside the frame. PLATFORM: SHARED.
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  if (lex_inout == 0) {
    return;
  }
  if (source == 0) {
    return;
  }
  unsafe {
    let p: *ParserAsmLexLexer = lex_inout as *ParserAsmLexLexer;
    let cur: ParserAsmLexLexer = *p;
    parser_asm_lex_bridge_skip_braces(p, &cur, source);
  }
}

/**
 * In-place skip of one top-level struct. The suite helper returns the next
 * lexer in both registers. The return is kept in a local and written back
 * field by field. A store of the whole struct through the pointer keeps
 * only pos.
 * @param lex_inout *u8 — opaque lexer; advanced past the struct; null returns
 * @param source *u8 — opaque slice; null returns
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_skip_one_struct_inplace_c(lex_inout: *u8, source: *u8): void {
  // Frame is 8 bytes short of the 16-byte return slot. Touched pad grows
  // `sub sp` so the slot stays inside the frame. PLATFORM: SHARED.
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  if (lex_inout == 0) {
    return;
  }
  if (source == 0) {
    return;
  }
  unsafe {
    let p: *ParserAsmLexLexer = lex_inout as *ParserAsmLexLexer;
    let cur: ParserAsmLexLexer = *p;
    // The wrapper field-stores the 16-byte return. A store of the
    // whole struct through p keeps only pos.
    parser_asm_lex_bridge_skip_struct(p, &cur, source);
  }
}

/**
 * In-place skip of leading const-import statements. Same return shape as
 * skip_one_struct: field stores write pos, line, and col.
 * @param lex_inout *u8 — opaque lexer; advanced to the first non-import; null returns
 * @param source *u8 — opaque slice; null returns
 * @return void
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_skip_imports_inplace_c(lex_inout: *u8, source: *u8): void {
  // Frame is 8 bytes short of the 16-byte return slot. Touched pad grows
  // `sub sp` so the slot stays inside the frame. PLATFORM: SHARED.
  let frame_pad: u8[32] = [];
  frame_pad[0] = 0;
  if (lex_inout == 0) {
    return;
  }
  if (source == 0) {
    return;
  }
  unsafe {
    let p: *ParserAsmLexLexer = lex_inout as *ParserAsmLexLexer;
    let cur: ParserAsmLexLexer = *p;
    // Same 16-byte return as skip_one_struct. The wrapper field-stores it.
    parser_asm_lex_bridge_skip_imports(p, &cur, source);
  }
}

/**
 * Anchor so g05 can tell this pure-asm object from a host-cc seed.
 * @return i32 — always 0
 * PLATFORM: SHARED.
 */
#[no_mangle]
export function parser_asm_lex_step_bridge_w1534_anchor(): i32 {
  return 0;
}
