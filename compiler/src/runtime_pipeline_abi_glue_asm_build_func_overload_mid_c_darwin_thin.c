/* Darwin host-cc of glue_asm_build_func_overload_mid_c.
 * Authority: glue_overload_mid_empty_reject_soft.x. The linked .x
 * copies the function name and jumps back to pos < fname_len without
 * pos = pos + 1, so the first byte repeats. Empty param suffixes
 * still return -1 so import mangle can use the caller-arg mid.
 * PLATFORM: MACOS|DARWIN.
 */
#include <stdint.h>
#include <string.h>

int32_t pipeline_asm_module_func_name_len_at(uint8_t *m, int32_t fi);
void pipeline_asm_module_func_name_copy64(uint8_t *m, int32_t fi, uint8_t *dst);
int32_t pipeline_module_func_num_params_at(uint8_t *m, int32_t fi);
int32_t pipeline_module_func_param_type_ref_at(uint8_t *m, int32_t fi, int32_t pi);
int32_t pipeline_module_func_return_type_at(uint8_t *m, int32_t fi);
int32_t glue_module_func_overload_count_c(uint8_t *m, uint8_t *name, int32_t nlen);
int32_t glue_asm_type_ref_to_suffix_c(uint8_t *a, int32_t type_ref, uint8_t *out, int32_t out_cap);
int32_t glue_asm_overload_param_sig_count_c(uint8_t *a, uint8_t *m, int32_t func_ix);

int32_t glue_asm_build_func_overload_mid_c(
    uint8_t *m, uint8_t *a, int32_t func_ix, uint8_t *out, int32_t out_cap) {
  int32_t fname_len;
  uint8_t fname[256];
  int32_t pos;
  int32_t oc;
  int32_t np;
  int32_t pi;
  int32_t wrote;
  int32_t pty;
  uint8_t suf[64];
  int32_t sl;
  int32_t si;
  int32_t sig_count;
  int32_t ret_ref;
  uint8_t rsuf[64];
  int32_t rsl;
  int32_t ri;

  if (m == 0) { return 0 - 1; }
  if (a == 0) { return 0 - 1; }
  if (func_ix < 0) { return 0 - 1; }
  if (out == 0) { return 0 - 1; }
  if (out_cap <= 0) { return 0 - 1; }
  fname_len = pipeline_asm_module_func_name_len_at(m, func_ix);
  if (fname_len <= 0) { return 0 - 1; }
  if (fname_len >= out_cap) { return 0 - 1; }
  if (fname_len > 255) { return 0 - 1; }
  memset(fname, 0, 256);
  pipeline_asm_module_func_name_copy64(m, func_ix, fname);
  pos = 0;
  while (pos < fname_len) {
    out[pos] = fname[pos];
    pos = pos + 1;
  }
  oc = glue_module_func_overload_count_c(m, fname, fname_len);
  if (oc <= 1) {
    return pos;
  }
  np = pipeline_module_func_num_params_at(m, func_ix);
  pi = 0;
  wrote = 0;
  while (pi < np) {
    if (pos >= out_cap - 2) { break; }
    pty = pipeline_module_func_param_type_ref_at(m, func_ix, pi);
    if (pty > 0) {
      memset(suf, 0, 64);
      sl = glue_asm_type_ref_to_suffix_c(a, pty, suf, 64);
      if (sl > 0) {
        if (suf[0] == 0) {
          sl = 0;
        }
      }
      if (sl > 0) {
        if (pos + 1 + sl >= out_cap) { return 0 - 1; }
        out[pos] = 95;
        pos = pos + 1;
        si = 0;
        while (si < sl) {
          out[pos] = suf[si];
          pos = pos + 1;
          si = si + 1;
        }
        wrote = 1;
      }
    }
    pi = pi + 1;
  }
  if (wrote == 0) {
    return 0 - 1;
  }
  sig_count = glue_asm_overload_param_sig_count_c(a, m, func_ix);
  if (sig_count > 1) {
    ret_ref = pipeline_module_func_return_type_at(m, func_ix);
    if (ret_ref > 0) {
      memset(rsuf, 0, 64);
      rsl = glue_asm_type_ref_to_suffix_c(a, ret_ref, rsuf, 64);
      if (rsl > 0) {
        if (rsuf[0] == 0) { rsl = 0; }
      }
      if (rsl > 0) {
        if (pos + 4 + rsl >= out_cap) { return 0 - 1; }
        out[pos] = 95;
        pos = pos + 1;
        out[pos] = 114;
        pos = pos + 1;
        out[pos] = 101;
        pos = pos + 1;
        out[pos] = 116;
        pos = pos + 1;
        ri = 0;
        while (ri < rsl) {
          out[pos] = rsuf[ri];
          pos = pos + 1;
          ri = ri + 1;
        }
      }
    }
  }
  if (pos > 0) { return pos; }
  return 0 - 1;
}
