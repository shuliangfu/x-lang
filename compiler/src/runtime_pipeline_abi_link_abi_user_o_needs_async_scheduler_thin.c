/* s320: official link_abi_user_o_needs_async_scheduler typool typool-correct
 * returns 0 for empty/empty path, then calls labi_od_async_scheduler_sym_at
 * and xlang_link_obj_needs_undef_sym and increments i in while (i < n);
 * official typool typool-count typool typool-is 35. The typool typool-first T
 * at 000000010024b1f4 on the s319 product drops typool typool-sym_at
 * (sets typool typool-sym = 0), drops xlang_link_obj_needs_undef_sym, and
 * drops the i increment (back-edge +264 -> +116 / 0x10024b2fc ->
 * 0x10024b268, infinite when n > 0). Official authority is
 * labi_ondemand_list.x:1739 (landed body calls
 * labi_od_async_scheduler_sym_count). typool typool-shown 100% on
 * official tiny-probe -c / run after s319, same
 * xlang_asm_ld_append_on_demand_user_objs path. Same class as
 * s314-s319. LINK_WINNERS first-wins. Do not invent neighboring
 * zlib / freestanding twins as this UNIQUE unless pinned. Do not
 * unwind s285, s295 G.7, s307-s319.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
int32_t labi_od_async_scheduler_sym_count(void);
uint8_t *labi_od_async_scheduler_sym_at(int32_t i);
int32_t xlang_link_obj_needs_undef_sym(uint8_t *user_o, uint8_t *sym);

int32_t link_abi_user_o_needs_async_scheduler(uint8_t *user_o) {
  int32_t n;
  int32_t i;
  uint8_t *sym;
  int32_t hit;

  if (user_o == 0) {
    return 0;
  }
  if (user_o[0] == 0) {
    return 0;
  }
  n = labi_od_async_scheduler_sym_count();
  i = 0;
  while (i < n) {
    sym = labi_od_async_scheduler_sym_at(i);
    if (sym != 0) {
      if (sym[0] != 0) {
        hit = xlang_link_obj_needs_undef_sym(user_o, sym);
        if (hit != 0) {
          return 1;
        }
      }
    }
    i = i + 1;
  }
  return 0;
}

#endif
