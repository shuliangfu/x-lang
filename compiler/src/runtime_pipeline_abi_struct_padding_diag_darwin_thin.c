/* s359: Darwin tip/product driver_diagnostic_typeck_struct_padding_trailing
 * (and siblings padding_before / field_bad_size) drop every append after the
 * first driver_diag_append_cstr(..., "struct '"). Disasm: only one bl to
 * append_cstr then bl report_hard_t001 — append_name / append_i32 / later
 * cstrs never fire. Repro: check compiler/src/asm/arch/arm64.x → truncated
 * error[T001]: struct '  (lldb: sname="CodegenOutBuf" len=13 gap=7 are
 * fine; msg buffer stays "struct '"). Same drop on x86_64.x / riscv64.x.
 *
 * First twin draft that called product driver_diag_append_name hung inside
 * that helper (s355-class: n=n+1 dropped → while(n<name_len) never advances).
 * This face inlines append_cstr/name/i32 so the restored message path does
 * not re-enter those typool helpers. Still calls product
 * driver_diag_report_hard_t001. Authority: runtime_driver_diagnostic_thin.x.
 * Do not invent stubs or hardcoded type names. Do not re-fold s330/s336-s358.
 * Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <string.h>

#if defined(__APPLE__)

void driver_diag_report_hard_t001(int32_t line, int32_t col, uint8_t *msg);

static int32_t s359_append_cstr(uint8_t *dst, int32_t cap, int32_t at, const char *src) {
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

static int32_t s359_append_name(uint8_t *dst, int32_t cap, int32_t at, uint8_t *name,
                                int32_t name_len) {
  int32_t n;
  if (name == 0 || name_len <= 0) {
    return at;
  }
  n = 0;
  while (n < name_len) {
    if (at + 1 >= cap) {
      break;
    }
    dst[at] = name[n];
    at = at + 1;
    n = n + 1;
  }
  if (at < cap) {
    dst[at] = 0;
  }
  return at;
}

static int32_t s359_append_i32(uint8_t *dst, int32_t cap, int32_t at, int32_t val) {
  uint8_t tmp[16];
  int32_t n;
  int32_t v;
  int32_t neg;
  int32_t i;
  if (dst == 0) {
    return at;
  }
  if (val == 0) {
    return s359_append_cstr(dst, cap, at, "0");
  }
  neg = 0;
  v = val;
  if (v < 0) {
    neg = 1;
    /* peel magnitude; INT_MIN stays careful via unsigned cast path skipped —
       padding gaps are non-negative in product call sites. */
    if (v == (int32_t)0x80000000) {
      return s359_append_cstr(dst, cap, at, "-2147483648");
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
    at = s359_append_cstr(dst, cap, at, "-");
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

void driver_diagnostic_typeck_struct_padding_before(uint8_t *sname, int32_t sname_len,
                                                    int32_t gap, uint8_t *fname,
                                                    int32_t fname_len) {
  uint8_t msg[320];
  int32_t at;

  memset(msg, 0, sizeof(msg));
  at = s359_append_cstr(msg, 320, 0, "struct '");
  at = s359_append_name(msg, 320, at, sname, sname_len);
  at = s359_append_cstr(msg, 320, at, "' has ");
  at = s359_append_i32(msg, 320, at, gap);
  at = s359_append_cstr(msg, 320, at,
                        " byte(s) implicit padding before field '");
  at = s359_append_name(msg, 320, at, fname, fname_len);
  at = s359_append_cstr(msg, 320, at,
                        "'; add explicit padding field or allow(padding)");
  (void)at;
  driver_diag_report_hard_t001(0, 0, msg);
}

void driver_diagnostic_typeck_struct_padding_trailing(uint8_t *sname, int32_t sname_len,
                                                      int32_t gap) {
  uint8_t msg[320];
  int32_t at;

  memset(msg, 0, sizeof(msg));
  at = s359_append_cstr(msg, 320, 0, "struct '");
  at = s359_append_name(msg, 320, at, sname, sname_len);
  at = s359_append_cstr(msg, 320, at, "' has ");
  at = s359_append_i32(msg, 320, at, gap);
  at = s359_append_cstr(
      msg, 320, at,
      " byte(s) implicit trailing padding; add explicit padding "
      "field or allow(padding)");
  (void)at;
  driver_diag_report_hard_t001(0, 0, msg);
}

void driver_diagnostic_typeck_struct_field_bad_size(uint8_t *sname, int32_t sname_len,
                                                    uint8_t *fname, int32_t fname_len) {
  uint8_t msg[280];
  int32_t at;

  memset(msg, 0, sizeof(msg));
  at = s359_append_cstr(msg, 280, 0, "struct '");
  at = s359_append_name(msg, 280, at, sname, sname_len);
  at = s359_append_cstr(msg, 280, at, "' field '");
  at = s359_append_name(msg, 280, at, fname, fname_len);
  at = s359_append_cstr(msg, 280, at, "' has unknown or invalid type size");
  (void)at;
  driver_diag_report_hard_t001(0, 0, msg);
}

#endif /* __APPLE__ */
