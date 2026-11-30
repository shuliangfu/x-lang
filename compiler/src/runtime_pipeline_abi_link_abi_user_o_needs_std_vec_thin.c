/* s314: official link_abi_user_o_needs_std_vec typool typool-correct
 * returns 0 for empty/empty path, then calls labi_od_vec_sym_at and
 * xlang_link_obj_needs_undef_sym and increments i in while (i < n);
 * official typool typool-count typool typool-is 44. The typool typool-first T
 * at 0000000100249320 on the s313 second product drops typool typool-sym_at
 * (sets typool typool-sym = 0), drops xlang_link_obj_needs_undef_sym, and
 * drops the i increment (back-edge 0x100249428 -> 0x100249394, infinite
 * when n > 0). Official authority is labi_ondemand_list.x:897 (landed
 * body calls labi_od_vec_sym_count). typool typool-shown 100% on official
 * tiny-probe -c / run / core/mem/mod.x -c after s313, same
 * xlang_asm_ld_append_on_demand_user_objs path.
 *
 * Same-class typool typool-shown sibling after the first-face landing:
 * official link_abi_user_o_needs_std_http typool typool-correct also
 * returns 0 for empty/empty path, then calls labi_od_http_sym_at and
 * xlang_link_obj_needs_undef_sym and increments i; official typool typool-count
 * typool typool-is 5. The typool typool-first T at 0000000100249540 on the
 * first s314 product drops typool typool-sym_at (sets typool typool-sym = 0),
 * drops xlang_link_obj_needs_undef_sym, and drops the i increment
 * (back-edge 0x100249648 -> 0x1002495b4, infinite when n > 0). Official
 * authority is labi_ondemand_list.x:969 (landed body calls
 * labi_od_http_sym_count). typool typool-shown 100% on official tiny-probe
 * -c / run / core/mem/mod.x -c after the first-face landing, same
 * xlang_asm_ld_append_on_demand_user_objs path.
 *
 * LINK_WINNERS first-wins so s308 G.7 retarget binds rewritten same-TU
 * refs to these short names. Do not emit a second strong T for a G.7
 * loser name. Do not unwind s285, s295 G.7, s307, s308, s309, s310,
 * s311, s312, or s313. Do not invent neighboring
 * link_abi_user_o_needs_std_set or other link_abi_user_o_needs_* as
 * this UNIQUE unless pinned.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
int32_t labi_od_vec_sym_count(void);
uint8_t *labi_od_vec_sym_at(int32_t i);
int32_t labi_od_http_sym_count(void);
uint8_t *labi_od_http_sym_at(int32_t i);
int32_t xlang_link_obj_needs_undef_sym(uint8_t *user_o, uint8_t *sym);

int32_t link_abi_user_o_needs_std_vec(uint8_t *user_o) {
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
  n = labi_od_vec_sym_count();
  i = 0;
  while (i < n) {
    sym = labi_od_vec_sym_at(i);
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

int32_t link_abi_user_o_needs_std_http(uint8_t *user_o) {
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
  n = labi_od_http_sym_count();
  i = 0;
  while (i < n) {
    sym = labi_od_http_sym_at(i);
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
