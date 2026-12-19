/* s377: Darwin tip glue_asm_fill_c_prefix_from_module_import.
 * Authority: compiler/src/asm/backend_call_dispatch.x
 * glue_asm_fill_c_prefix_from_module_import.
 * After the prefix call, the .x loop stops on a NUL and otherwise
 * stores pre_len = pre_len + 1. The linked body branches back with
 * no store, so the first byte of "std_fmt_" never advances and
 * hello -o hangs. This twin keeps that increment and calls the
 * existing path and prefix helpers.
 * Do not re-fold s368-s376.
 * Does not claim hello green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

#if defined(__APPLE__)

extern void parser_get_module_import_path(uint8_t *module, int32_t idx, uint8_t *path_buf);
extern void glue_codegen_import_path_to_c_prefix_into(uint8_t *path, uint8_t *buf, int32_t buf_cap);

int32_t glue_asm_fill_c_prefix_from_module_import(uint8_t *mod, int32_t ix, uint8_t *pre) {
  uint8_t path_bytes[128];
  int32_t i;
  int32_t pre_len;
  if (mod == 0) {
    return -1;
  }
  if (pre == 0) {
    return -1;
  }
  i = 0;
  while (i < 128) {
    path_bytes[i] = 0;
    i = i + 1;
  }
  parser_get_module_import_path(mod, ix, path_bytes);
  if (path_bytes[0] == 0) {
    return -1;
  }
  glue_codegen_import_path_to_c_prefix_into(path_bytes, pre, 128);
  pre_len = 0;
  while (pre_len < 128) {
    if (pre[pre_len] == 0) {
      break;
    }
    pre_len = pre_len + 1;
  }
  if (pre_len > 0) {
    return pre_len;
  }
  return -1;
}

#endif
