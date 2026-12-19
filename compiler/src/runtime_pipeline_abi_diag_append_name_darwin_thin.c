/* s360: Darwin tip/product driver_diag_append_name drops both
 * `at = at + 1` and `n = n + 1` stores. Disasm loop at +0xa4 loads n from
 * [fp,#0x38] and at from [fp,#0x20], writes dst[at]=name[n], then branches
 * back without storing the increments — n stays 0 so while(n<name_len)
 * never ends when name_len>0. Same class as s355 lsp_diag_copy_text.
 * Call-site proof: s359 first padding twin that bl'd product append_name
 * with sname=CodegenOutBuf len=13 hung inside this helper; tip currently
 * has zero live bl (s359 inlined) but the typool T remains. Host-cc twin
 * restores the increments. Authority: runtime_driver_diagnostic_thin.x.
 * Do not re-fold s330/s336-s359 (incl. s359 padding / s355 copy_text).
 * Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

int32_t driver_diag_append_name(uint8_t *dst, int32_t cap, int32_t at, uint8_t *name,
                                int32_t name_len) {
  int32_t n;

  if (name == 0) {
    return at;
  }
  if (name_len <= 0) {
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
  } else if (cap > 0) {
    dst[cap - 1] = 0;
  }
  return at;
}

#endif /* __APPLE__ */
