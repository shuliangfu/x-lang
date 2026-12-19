/* s353: Darwin product typool runtime_report_precise_parse_failure_if_known
 * (~6628B @0x1003a4cb0) drops n=src_len cast and the call to
 * parser_diag_fail_at_token_kind_buf; locals stay 0 → always return 0
 * (n<=0 / fail_tok!=130). After a real P001, check falls through to
 * rt_cp_diag empty error @1:1. Authority rt_parse_diag.x:27. Host-cc
 * twin restores n + fail_tok gate + STRING(130) precise P001 report.
 * For non-130 fail_tok, return 0 remains the source-faithful unknown
 * fallback (parsed.x orphan `*` is that case). Do not re-fold s348
 * rt_cp_diag / s349 validate. Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stddef.h>

#if defined(__APPLE__)

extern int32_t parser_diag_fail_at_token_kind_buf(uint8_t *data, int32_t len);
extern void diag_report_with_code(uint8_t *file, int32_t line, int32_t col,
                                  uint8_t *kind, uint8_t *code, uint8_t *msg,
                                  uint8_t *detail);

int32_t runtime_report_precise_parse_failure_if_known(uint8_t *input_path,
                                                      uint8_t *src,
                                                      size_t src_len) {
  int32_t fail_tok;
  int32_t n;
  static uint8_t kind[] = "parse error";
  static uint8_t code[] = "P001";
  /* Authority rt_parse_diag.x byte table (STRING-fail expected-primary msg). */
  static uint8_t msg[] =
      "expected integer literal, float literal, identifier, 'true', "
      "'false', 'if', 'break', 'continue', 'return', "
      "'panic', 'match', or '('";

  if (src == 0)
    return 0;
  if (src_len == 0)
    return 0;
  n = (int32_t)src_len;
  if (n <= 0)
    return 0;
  fail_tok = parser_diag_fail_at_token_kind_buf(src, n);
  if (fail_tok != 130)
    return 0;
  diag_report_with_code(input_path, 0, 0, kind, code, msg, 0);
  return 1;
}

#endif /* __APPLE__ */
