/* s361: Darwin tip/product driver_diagnostic_typeck_call_requires_type_args
 * (and siblings call_not_generic / call_wrong_num_type_args) drop every
 * append after the first append_cstr — disasm is only that bl then
 * report_hard_t001. Same truncated-message class as s359 padding diags.
 * lldb on tip: direct product calls with name="id" print
 *   error[T001]: generic function '
 *   error[T001]: function '
 *   error[T001]: generic function '
 * (name / expects/got / later cstrs missing). Authority:
 * runtime_driver_diagnostic_thin.x. Host-cc twin restores the full append
 * chain via product append_cstr/name/i32 (s360 fixed append_name) +
 * report_hard_t001. Do not invent type-name stubs. Do not re-fold
 * s330/s336-s360 (incl. s359 padding / s360 append_name / s355 copy_text).
 * Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <string.h>

#if defined(__APPLE__)

int32_t driver_diag_append_cstr(uint8_t *dst, int32_t cap, int32_t at, uint8_t *src);
int32_t driver_diag_append_name(uint8_t *dst, int32_t cap, int32_t at, uint8_t *name,
                                int32_t name_len);
int32_t driver_diag_append_i32(uint8_t *dst, int32_t cap, int32_t at, int32_t val);
void driver_diag_report_hard_t001(int32_t line, int32_t col, uint8_t *msg);

void driver_diagnostic_typeck_call_not_generic(int32_t line, int32_t col, uint8_t *name,
                                               int32_t name_len) {
  uint8_t msg[240];
  int32_t at;

  memset(msg, 0, sizeof(msg));
  at = driver_diag_append_cstr(msg, 240, 0, (uint8_t *)"function '");
  at = driver_diag_append_name(msg, 240, at, name, name_len);
  at = driver_diag_append_cstr(
      msg, 240, at,
      (uint8_t *)"' is not generic but type arguments were provided");
  (void)at;
  driver_diag_report_hard_t001(line, col, msg);
}

void driver_diagnostic_typeck_call_wrong_num_type_args(int32_t line, int32_t col, uint8_t *name,
                                                       int32_t name_len, int32_t expect_n,
                                                       int32_t got_n) {
  uint8_t msg[240];
  int32_t at;

  memset(msg, 0, sizeof(msg));
  at = driver_diag_append_cstr(msg, 240, 0, (uint8_t *)"generic function '");
  at = driver_diag_append_name(msg, 240, at, name, name_len);
  at = driver_diag_append_cstr(msg, 240, at, (uint8_t *)"' expects ");
  at = driver_diag_append_i32(msg, 240, at, expect_n);
  at = driver_diag_append_cstr(msg, 240, at, (uint8_t *)" type arguments, got ");
  at = driver_diag_append_i32(msg, 240, at, got_n);
  (void)at;
  driver_diag_report_hard_t001(line, col, msg);
}

void driver_diagnostic_typeck_call_requires_type_args(int32_t line, int32_t col, uint8_t *name,
                                                      int32_t name_len) {
  uint8_t msg[280];
  int32_t at;

  memset(msg, 0, sizeof(msg));
  at = driver_diag_append_cstr(msg, 280, 0, (uint8_t *)"generic function '");
  at = driver_diag_append_name(msg, 280, at, name, name_len);
  at = driver_diag_append_cstr(msg, 280, at,
                               (uint8_t *)"' requires type arguments (e.g. ");
  at = driver_diag_append_name(msg, 280, at, name, name_len);
  at = driver_diag_append_cstr(msg, 280, at, (uint8_t *)"<Type>(...))");
  (void)at;
  driver_diag_report_hard_t001(line, col, msg);
}

#endif /* __APPLE__ */
