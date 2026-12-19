/* s376: Darwin tip glue_codegen_import_path_to_c_prefix_into.
 * Authority: compiler/src/asm/backend_call_dispatch.x
 * glue_codegen_import_path_to_c_prefix_into.
 * The .x loop copies one path byte ('.' becomes '_'), then stores
 * off = off + 1 and pi = pi + 1. The linked body branches back to the
 * while (1 == 1) test with neither store, so the first byte of
 * "std.fmt" is written forever and hello -o never returns.
 * This twin keeps both increments. It does not retwin
 * glue_asm_fill_c_prefix_from_module_import.
 * Do not re-fold s368-s375.
 * Does not claim hello green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

#if defined(__APPLE__)

void glue_codegen_import_path_to_c_prefix_into(uint8_t *path, uint8_t *buf, int32_t buf_cap) {
  int32_t off;
  int32_t pi;
  uint8_t ch;
  if (buf == 0) {
    return;
  }
  if (buf_cap <= 0) {
    return;
  }
  off = 0;
  pi = 0;
  if (path != 0) {
    while (1) {
      ch = path[pi];
      if (ch == 0) {
        break;
      }
      if (off + 2 >= buf_cap) {
        break;
      }
      if (ch == 46) {
        buf[off] = 95;
      } else {
        buf[off] = ch;
      }
      off = off + 1;
      pi = pi + 1;
    }
  }
  if (off + 1 < buf_cap) {
    buf[off] = 95;
    off = off + 1;
  }
  if (off < buf_cap) {
    buf[off] = 0;
  }
}

#endif
