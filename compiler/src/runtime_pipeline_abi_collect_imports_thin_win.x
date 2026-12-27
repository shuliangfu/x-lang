// Windows body of xlang_module_collect_imports_from_buf.
// The shared thin defines Lexer and CollectImportsResult. The Nov 5 tip
// then emits a nested xlang_slice tower and a 0-byte object, so phase1
// never gets a T for this name. This file has no struct. The 16 bytes are
// the Lexer: pos@0, line@8, col@12, little-endian. Win64 passes a 16-byte
// struct by pointer, so the extern takes *u8. No lexer_init. No divide.
// PLATFORM: WINDOWS.

/**
 * Copy n bytes from src to dst.
 * @param dst *u8 — destination; caller owns
 * @param src *u8 — source; caller owns
 * @param n usize — byte count
 * @return *u8 — dst
 * PLATFORM: WINDOWS.
 */
export extern "C" function memcpy(dst: *u8, src: *u8, n: usize): *u8;

/**
 * Scan import paths. Win64 passes the 16-byte Lexer by pointer.
 * @param lex *u8 — Lexer bytes; pos@0, line@8, col@12, little-endian
 * @param data *u8 — source bytes
 * @param len i32 — source length
 * @param module *u8 — AST module that receives the import paths
 * @param out *u8 — 16-byte result buffer; same layout as lex
 * PLATFORM: WINDOWS.
 */
export extern function parser_collect_imports_buf(lex: *u8, data: *u8, len: i32, module: *u8, out: *u8): void;

/**
 * Collect top-level import paths from source bytes into module.
 * The Lexer starts at pos 0, line 1, col 1 without calling lexer_init.
 * @param module *u8 — AST module; null means no-op
 * @param data *u8 — source bytes; null means no-op
 * @param len i64 — byte length; <=0 or >INT32_MAX means no-op
 * @return void — writes import paths into module
 * The collect-deps caller uses the unprefixed C name, so keep #[no_mangle].
 * PLATFORM: WINDOWS.
 */
#[no_mangle]
export function xlang_module_collect_imports_from_buf(module: *u8, data: *u8, len: i64): void {
  let lexb: u8[16] = [];
  let outb: u8[16] = [];
  let n: i32 = 0;
  if (module == (0 as *u8) || data == (0 as *u8) || len <= 0) { return; }
  if (len > 2147483647) { return; }
  n = len as i32;
  // line i32 at +8 and col i32 at +12. The other bytes stay 0, so pos is 0.
  lexb[8] = 1;
  lexb[12] = 1;
  // out starts as a copy of the lexer, matching the shared thin's memcpy.
  unsafe { memcpy(&outb as *u8, &lexb as *u8, 16 as usize); }
  unsafe { parser_collect_imports_buf(&lexb as *u8, data, n, module, &outb as *u8); }
}
