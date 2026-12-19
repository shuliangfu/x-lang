/* s362: Darwin tip parser_asm_parse_body_let_bracket_compound_init_ref_x_into_c
 * (same-TU leftover after s295 G.7) bls parser_parse_expr_ptr_into_c__s295_loser_*
 * instead of the first-wins winner. Loser write_back does str x64 to lex+0xc,
 * overflowing the 16-byte Lexer by 4 bytes into the caller slice_c stack slot
 * for r_out — clearing the low 32 of a stack pointer leaves 0x100000000
 * (_mh_execute_header). check tests/io/read_ptr_slice_param.x then SEGV in
 * lexer_write_next_lex_into (EXC_BAD_ACCESS @0x100000000) via
 * slice_c → lexer_next_into. Authority: src/asm/pthin_let_alias.x x_into body
 * (lex line/col/pos setters + parser_parse_expr_ptr_into_c). Host-cc twin
 * restores the canonical bl to the winner. Do not re-fold s330/s336-s361
 * (incl. s339 suffix_loop LT deferral / s359-s361 diags). Do not invent
 * allow(padding) or swallow honest CodegenOutBuf padding T001.
 * Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stddef.h>
#include <stdint.h>

#if defined(__APPLE__)

int32_t parser_asm_lex_line_c(void *lex);
int32_t parser_asm_lex_col_c(void *lex);
void parser_asm_lex_set_pos_c(void *lex, size_t pos);
void parser_asm_lex_set_line_c(void *lex, int32_t line);
void parser_asm_lex_set_col_c(void *lex, int32_t col);
int32_t parser_parse_expr_ptr_into_c(void *arena, void *lex_inout, void *source,
                                    int32_t *out_ok, int32_t *out_expr_ref);

int32_t parser_asm_parse_body_let_bracket_compound_init_ref_x_into_c(
    void *arena, size_t bracket_start, void *lex_inout, void *source,
    int32_t *out_ok, int32_t *out_expr_ref) {
  int32_t eok;
  int32_t eref;
  int32_t rc;
  int32_t line0;
  int32_t col0;

  if (!arena || !lex_inout || !source || !out_ok || !out_expr_ref)
    return 0;
  *out_ok = 0;
  *out_expr_ref = 0;
  line0 = parser_asm_lex_line_c(lex_inout);
  col0 = parser_asm_lex_col_c(lex_inout);
  parser_asm_lex_set_pos_c(lex_inout, bracket_start);
  parser_asm_lex_set_line_c(lex_inout, line0);
  parser_asm_lex_set_col_c(lex_inout, col0);
  eok = 0;
  eref = 0;
  rc = parser_parse_expr_ptr_into_c(arena, lex_inout, source, &eok, &eref);
  if (rc == 0)
    return 0;
  *out_ok = eok;
  *out_expr_ref = eref;
  return 1;
}

#endif /* __APPLE__ */
