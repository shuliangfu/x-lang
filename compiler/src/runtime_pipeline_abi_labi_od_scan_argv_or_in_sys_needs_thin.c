/* s326: peel argv scan out of xlang_asm_ld_append_on_demand_user_objs
 * (labi_ondemand_heavy.x ~1935-1965). Official product inlined that scan
 * and dropped ai++, smashed the null-check (both edges same), and forced
 * is_obj=0 — hang at parent +7116/+7140. This thin is the narrow export
 * labi_od_scan_argv_or_in_sys_needs: correct increment, null-check, and
 * is_obj via link_abi_ld_argv_entry_is_obj (s316 first-wins). Parent must
 * CALL this export (not inline). LINK_WINNERS first-wins. Do not
 * wholesale-fold the ~25KB parent. Do not unwind s285, s295 G.7, s307-s325.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
int32_t link_abi_ld_argv_entry_is_obj(uint8_t *s);
int32_t link_abi_user_o_needs_std_heap_page_mmap(uint8_t *user_o);
int32_t link_abi_user_o_needs_std_sys_linux(uint8_t *user_o);
int32_t link_abi_user_o_needs_std_sys_macos(uint8_t *user_o);
int32_t link_abi_user_o_needs_std_sys(uint8_t *user_o);

void labi_od_scan_argv_or_in_sys_needs(
    uint8_t **argv,
    int32_t la_now,
    int32_t *need_pm,
    int32_t *need_sl,
    int32_t *need_sm,
    int32_t *need_sy) {
  int32_t ai;
  uint8_t *e;
  int32_t is_obj;

  if (argv == 0) {
    return;
  }
  if (need_pm == 0 || need_sl == 0 || need_sm == 0 || need_sy == 0) {
    return;
  }
  ai = 0;
  while (ai < la_now) {
    e = argv[ai];
    if (e == 0) {
      /* stop like mega for-loop && argv[ai] */
      ai = la_now;
    }
    if (e != 0) {
      is_obj = link_abi_ld_argv_entry_is_obj(e);
      if (is_obj != 0) {
        if (link_abi_user_o_needs_std_heap_page_mmap(e) != 0) {
          *need_pm = 1;
        }
        if (link_abi_user_o_needs_std_sys_linux(e) != 0) {
          *need_sl = 1;
        }
        if (link_abi_user_o_needs_std_sys_macos(e) != 0) {
          *need_sm = 1;
        }
        if (link_abi_user_o_needs_std_sys(e) != 0) {
          *need_sy = 1;
        }
      }
    }
    ai = ai + 1;
  }
}

#endif
