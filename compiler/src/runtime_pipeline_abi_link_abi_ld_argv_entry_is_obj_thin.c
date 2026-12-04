/* s316: official link_abi_ld_argv_entry_is_obj typool typool-correct
 * returns 0 for null/empty path, then scans length with n = n + 1 while
 * s[n] != 0, then labi_suffix_eq2(.o) / labi_suffix_eq4(.obj). Authority
 * is labi_path_pure.x (landed body). The typool typool-first T at
 * 0000000100212ba8 on the s315 product drops the n increment
 * (back-edge +168 -> +108 / 0x100212c50 -> 0x100212c14, infinite when
 * s[0] != 0). Shown 100% on official tiny-probe -c / run after s315,
 * under link_abi_link_needs_std_heap_import on the
 * xlang_asm_ld_append_on_demand_user_objs path. Same dropped-increment
 * class as s301 / s302 / s303 / s306 / s307–s315. LINK_WINNERS
 * first-wins. Do not invent neighboring path helpers as this UNIQUE
 * unless pinned. Do not unwind s285, s295 G.7, s307–s315.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
int32_t labi_suffix_eq2(uint8_t *s, int32_t n, int32_t a, int32_t b);
int32_t labi_suffix_eq4(uint8_t *s, int32_t n, int32_t a, int32_t b, int32_t c, int32_t d);

int32_t link_abi_ld_argv_entry_is_obj(uint8_t *s) {
  int32_t n;

  if (s == 0) {
    return 0;
  }
  if (s[0] == 0) {
    return 0;
  }
  n = 0;
  while (s[n] != 0) {
    n = n + 1;
  }
  if (labi_suffix_eq2(s, n, 46, 111) != 0) {
    return 1;
  }
  if (labi_suffix_eq4(s, n, 46, 111, 98, 106) != 0) {
    return 1;
  }
  return 0;
}

#endif
