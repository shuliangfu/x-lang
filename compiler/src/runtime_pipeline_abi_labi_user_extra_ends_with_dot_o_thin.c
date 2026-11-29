/* Host-gcc twin of labi_user_extra_ends_with_dot_o
 * (labi_path_pure.x). Official source increments len in the
 * len < 1048576 scan loop. The landed official Darwin body
 * back-edges 0x10021bf50 -> 0x10021bee8 with no len update
 * (infinite when a[0] != 0). Shown after the s306
 * driver_diag_append_i32 keeper made official tiny-probe
 * codegen and smoke summary succeed; official run then hangs
 * in xlang_invoke_cc_set_user_o_files_from_argv at this helper
 * (sample 100%). First T on that path is this helper, not
 * link_abi_ld_argv_entry_is_obj and not the caller loop.
 * Same dropped-increment class as s301 / s302 / s303 / s306
 * append_i32. Do not unwind s285, s295 G.7, s301, or s305.
 * Do not invent this as the append_i32 UNIQUE.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
int32_t labi_user_extra_ends_with_dot_o(uint8_t *a) {
  int32_t len;

  if (a == 0) {
    return 0;
  }
  if (a[0] == 0) {
    return 0;
  }
  len = 0;
  while (len < 1048576) {
    if (a[len] == 0) {
      break;
    }
    len = len + 1;
  }
  if (len < 2) {
    return 0;
  }
  if (a[len - 2] != 46) {
    return 0;
  }
  if (a[len - 1] != 111) {
    return 0;
  }
  return 1;
}
#endif
