/* s369: Darwin tip driver_diagnostic_codegen_emit_func_fail.
 * Authority: runtime_driver_diagnostic_thin.x driver_diagnostic_codegen_emit_func_fail.
 * The linked body copies one name byte and branches back to the while test
 * without out_i = out_i + 1 and without k = k + 1. k stays 0, so a non-empty
 * function name never leaves the loop. hello -E reaches this only after s368
 * lets typeck return; stderr stays empty and the worker sits at 100% CPU.
 * Product driver_diag_append_cstr / driver_diag_append_i32 / driver_diag_append_name
 * drop the same class of increment (s355 / s359) and must not be called.
 * Append is inlined. Still calls product driver_check_only_get,
 * driver_check_diag_emitted_note, and diag_report_with_code.
 * Do not re-fold s358-s368. Does not claim check green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <string.h>

#if defined(__APPLE__)

int32_t pipeline_module_func_name_len_at(uint8_t *module, int32_t fi);
uint8_t pipeline_module_func_name_byte_at(uint8_t *module, int32_t fi, int32_t bi);
int32_t driver_check_only_get(void);
void driver_check_diag_emitted_note(void);
void diag_report_with_code(uint8_t *file, int32_t line, int32_t col, uint8_t *kind,
                           uint8_t *code, uint8_t *msg, uint8_t *detail);

static int32_t s369_append_cstr(uint8_t *dst, int32_t cap, int32_t at, const char *src) {
  int32_t i;
  uint8_t c;
  if (dst == 0 || src == 0) {
    return at;
  }
  i = 0;
  while (1) {
    c = (uint8_t)src[i];
    if (c == 0) {
      break;
    }
    if (at + 1 >= cap) {
      break;
    }
    dst[at] = c;
    at = at + 1;
    i = i + 1;
  }
  if (at < cap) {
    dst[at] = 0;
  }
  return at;
}

static int32_t s369_append_i32(uint8_t *dst, int32_t cap, int32_t at, int32_t val) {
  uint8_t tmp[16];
  int32_t n;
  int32_t v;
  int32_t neg;
  int32_t i;
  if (dst == 0) {
    return at;
  }
  if (val == 0) {
    return s369_append_cstr(dst, cap, at, "0");
  }
  neg = 0;
  v = val;
  if (v < 0) {
    neg = 1;
    if (v == (int32_t)0x80000000) {
      return s369_append_cstr(dst, cap, at, "-2147483648");
    }
    v = -v;
  }
  n = 0;
  while (v > 0 && n < 16) {
    tmp[n] = (uint8_t)('0' + (v % 10));
    n = n + 1;
    v = v / 10;
  }
  if (neg) {
    at = s369_append_cstr(dst, cap, at, "-");
  }
  i = n;
  while (i > 0) {
    i = i - 1;
    if (at + 1 >= cap) {
      break;
    }
    dst[at] = tmp[i];
    at = at + 1;
  }
  if (at < cap) {
    dst[at] = 0;
  }
  return at;
}

void driver_diagnostic_codegen_emit_func_fail(uint8_t *module, int32_t func_index) {
  uint8_t namebuf[80];
  uint8_t msg[200];
  int32_t nl;
  int32_t out_i;
  int32_t k;
  int32_t at;

  if (module == 0) {
    return;
  }
  if (func_index < 0) {
    return;
  }
  nl = pipeline_module_func_name_len_at(module, func_index);
  memset(namebuf, 0, sizeof(namebuf));
  memset(msg, 0, sizeof(msg));
  out_i = 0;
  k = 0;
  /* Cap 72 matches the .x. Both indexes advance; a back edge with neither
   * add is the hang this twin replaces. */
  while (k < nl && k < 72) {
    namebuf[out_i] = pipeline_module_func_name_byte_at(module, func_index, k);
    out_i = out_i + 1;
    k = k + 1;
  }
  namebuf[out_i] = 0;
  at = s369_append_cstr(msg, 200, 0, "failed to emit function '");
  if (out_i > 0) {
    at = s369_append_cstr(msg, 200, at, (const char *)namebuf);
  } else {
    at = s369_append_cstr(msg, 200, at, "?");
  }
  at = s369_append_cstr(msg, 200, at, "' (idx=");
  at = s369_append_i32(msg, 200, at, func_index);
  at = s369_append_cstr(msg, 200, at, ")");
  if (driver_check_only_get() != 0) {
    driver_check_diag_emitted_note();
  }
  diag_report_with_code(0, 0, 0, (uint8_t *)"codegen error", (uint8_t *)"CG003", msg, 0);
  (void)at;
}

#endif
