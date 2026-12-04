/* s315: official link_abi_user_o_needs_std_heap_api typool typool-correct
 * returns 0 for empty/empty path, then calls labi_od_heap_api_sym_at and
 * xlang_link_obj_needs_undef_sym and increments i in while (i < n);
 * official typool typool-count typool typool-is 32; then typool typool-correct
 * knife256/10.2 post-loop probe of std/string/string.o for UNDEF
 * std_heap_arena64_alloc via xlang_link_obj_needs_undef_sym_impl (do
 * not drop this residual). The typool typool-first T at 000000010024a4a8
 * on the s314 second product drops typool typool-sym_at (sets typool typool-sym
 * = 0), drops xlang_link_obj_needs_undef_sym, and drops the i increment
 * (back-edge 0x10024a5b4 -> 0x10024a520, infinite when n > 0). Official
 * authority is labi_ondemand_list.x:1602 (landed body calls
 * labi_od_heap_api_sym_count), not runtime_link_abi.x:786 and not the
 * typeck soft wrapper. typool typool-shown 100% on official tiny-probe
 * -c / run / core/mem/mod.x -c after s314, same
 * xlang_asm_ld_append_on_demand_user_objs path.
 * LINK_WINNERS first-wins so s308 G.7 retarget binds rewritten same-TU
 * refs to this short name. Do not emit a second strong T for a G.7
 * loser name. Do not unwind s285, s295 G.7, s307, s308, s309, s310,
 * s311, s312, s313, or s314. Do not invent neighboring
 * link_abi_user_o_needs_std_set or link_abi_user_o_needs_heap_user_syms
 * as this UNIQUE unless pinned.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
int32_t labi_od_heap_api_sym_count(void);
uint8_t *labi_od_heap_api_sym_at(int32_t i);
int32_t xlang_link_obj_needs_undef_sym(uint8_t *user_o, uint8_t *sym);
int32_t xlang_link_obj_needs_undef_sym_impl(uint8_t *user_o, uint8_t *sym);

int32_t link_abi_user_o_needs_std_heap_api(uint8_t *user_o) {
  int32_t n;
  int32_t i;
  uint8_t *sym;
  int32_t hit;
  uint8_t spit[32];
  uint8_t ssym[32];
  int32_t k;

  if (user_o == 0) {
    return 0;
  }
  if (user_o[0] == 0) {
    return 0;
  }
  n = labi_od_heap_api_sym_count();
  i = 0;
  while (i < n) {
    sym = labi_od_heap_api_sym_at(i);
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
  /* knife256/10.2 typool typool-correct post-loop probe: std/string/string.o
   * may carry U std_heap_arena64_alloc before it is on ld argv. */
  for (k = 0; k < 32; k = k + 1) {
    spit[k] = 0;
    ssym[k] = 0;
  }
  spit[0] = 115; spit[1] = 116; spit[2] = 100; spit[3] = 47;
  spit[4] = 115; spit[5] = 116; spit[6] = 114; spit[7] = 105;
  spit[8] = 110; spit[9] = 103; spit[10] = 47; spit[11] = 115;
  spit[12] = 116; spit[13] = 114; spit[14] = 105; spit[15] = 110;
  spit[16] = 103; spit[17] = 46; spit[18] = 111; spit[19] = 0;
  ssym[0] = 115; ssym[1] = 116; ssym[2] = 100; ssym[3] = 95;
  ssym[4] = 104; ssym[5] = 101; ssym[6] = 97; ssym[7] = 112;
  ssym[8] = 95; ssym[9] = 97; ssym[10] = 114; ssym[11] = 101;
  ssym[12] = 110; ssym[13] = 97; ssym[14] = 54; ssym[15] = 52;
  ssym[16] = 95; ssym[17] = 97; ssym[18] = 108; ssym[19] = 108;
  ssym[20] = 111; ssym[21] = 99; ssym[22] = 0;
  if (xlang_link_obj_needs_undef_sym_impl(&spit[0], &ssym[0]) != 0) {
    return 1;
  }
  return 0;
}

#endif
