/* s370: Darwin tip pipeline_codegen_emit_float_lit_c.
 * Authority: runtime_pipeline_abi_codegen_outbuf_thin.x
 * pipeline_codegen_emit_float_lit_c, same bytes as the wave289 seed.
 * The linked body calls what should be snprintf at an address inside
 * xlang_import_path_to_file_path_impl, then its byte append lands inside
 * pipeline_backend_asm_codegen_ast_to_elf_mega_body_c_pabi_stubdead.
 * return 0.0 and `x == 0.0` then fail emit (hello -E CG003 fmt_f64_is_inf).
 * `x + x == x` emits. This twin calls libc snprintf and the real
 * codegen_emit_bytes_from_ptr. Do not re-fold s368/s369.
 * Does not claim hello green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdio.h>

#if defined(__APPLE__)

int32_t codegen_emit_bytes_from_ptr(void *out, uint8_t *p, int32_t n);

int32_t pipeline_codegen_emit_float_lit_c(void *out, double float_val, int32_t bits_lo,
                                         int32_t bits_hi) {
  char buf[64];
  int32_t n;
  int32_t i;
  int32_t has_dot;
  int32_t has_e;
  double v;
  union {
    double d;
    struct {
      uint32_t lo;
      uint32_t hi;
    } w;
  } u;

  if (out == 0) {
    return -1;
  }
  v = float_val;
  has_dot = 0;
  has_e = 0;
  if (v == 0.0 && (bits_lo != 0 || bits_hi != 0)) {
    u.w.lo = (uint32_t)bits_lo;
    u.w.hi = (uint32_t)bits_hi;
    v = u.d;
  }
  n = (int32_t)snprintf(buf, sizeof(buf), "%.17g", v);
  if (n <= 0 || n >= (int32_t)sizeof(buf)) {
    return -1;
  }
  i = 0;
  while (i < n) {
    if (buf[i] == '.' || buf[i] == ',') {
      has_dot = 1;
    }
    if (buf[i] == 'e' || buf[i] == 'E') {
      has_e = 1;
    }
    i = i + 1;
  }
  if (has_dot == 0 && has_e == 0 && n < (int32_t)sizeof(buf) - 3) {
    buf[n] = '.';
    n = n + 1;
    buf[n] = '0';
    n = n + 1;
    buf[n] = 0;
  }
  return codegen_emit_bytes_from_ptr(out, (uint8_t *)buf, n);
}

#endif
