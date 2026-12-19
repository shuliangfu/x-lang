/* s338: Darwin product lexer_init (note743y.6.22 ret-by-value shim) stores
 * Lexer{0,1,1} through x0 whenever out >= sp-128. parse_into_buf calls
 * lexer_init with no arg setup; leftover x0 is the source arena pointer
 * (high, above SP on Darwin). The shim treats that as an out-ptr and
 * smashes the first 16 bytes of source ("// Copyright (C)" → zeros+1,1).
 * First lexer_next_buf_into then sees NULs → EOF → module nf=0 → P001.
 * Authority: same smash as note743y.6.22 comment ("function main():");
 * arena-above-SP makes the old sp-128 floor unsafe. Host-cc first-wins:
 * return Lexer in x0+x1 only; never store through x0 (all live Darwin
 * callers consume the register pair). Do not wholesale-fold
 * parser_parse_into_buf (~17KB). Do not invent diag_snap_load_usize.
 * Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

typedef struct {
  uint64_t pos;
  int32_t line;
  int32_t col;
} Lexer;

Lexer lexer_init(void *ignored) {
  Lexer v;
  (void)ignored;
  v.pos = 0;
  v.line = 1;
  v.col = 1;
  return v;
}

#endif /* __APPLE__ */
