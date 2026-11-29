/* s311: official labi_user_needs_runtime_time_os typool typool-correct
 * calls labi_od_runtime_time_os_sym_at and xlang_link_obj_needs_undef_sym
 * and increments i in while (i < n); the landed official Darwin body
 * drops the typool typool-sym_at call (sets typool typool-sym = 0 and never
 * updates it) and drops the i increment (back-edge 0x10024b408 ->
 * 0x10024b374, infinite when n > 0). typool typool-first T typool typool-on
 * typool typool-this typool typool-path typool typool-is typool typool-this typool typool-face.
 * LINK_WINNERS first-wins so s308 G.7 retarget binds rewritten
 * same-TU refs to this short name. Do not emit a second strong T
 * for a G.7 loser name. Do not unwind s285, s295 G.7, s307, s308,
 * s309, or s310. Do not invent neighboring
 * labi_user_needs_runtime_random_fill as this UNIQUE.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
int32_t labi_od_runtime_time_os_sym_count(void);
uint8_t *labi_od_runtime_time_os_sym_at(int32_t i);
int32_t xlang_link_obj_needs_undef_sym(uint8_t *user_o, uint8_t *sym);

int32_t labi_user_needs_runtime_time_os(uint8_t *user_o) {
  int32_t n;
  int32_t i;
  uint8_t *sym;
  int32_t hit;

  if (user_o == 0) {
    return 1;
  }
  if (user_o[0] == 0) {
    return 1;
  }
  n = labi_od_runtime_time_os_sym_count();
  i = 0;
  while (i < n) {
    sym = labi_od_runtime_time_os_sym_at(i);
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

int32_t labi_od_runtime_random_fill_sym_count(void);
uint8_t *labi_od_runtime_random_fill_sym_at(int32_t i);

/* s311 sibling: official labi_user_needs_runtime_random_fill typool typool-correct
 * calls labi_od_runtime_random_fill_sym_at and xlang_link_obj_needs_undef_sym
 * and increments i in while (i < n); the landed official Darwin body
 * drops the typool typool-sym_at call (sets typool typool-sym = 0 and never
 * updates it) and drops the i increment (back-edge 0x10024b5e8 ->
 * 0x10024b554, infinite when n > 0). Official typool typool-count typool typool-is
 * 12. typool typool-first T typool typool-on typool typool-this typool typool-path typool typool-is typool typool-this typool typool-face
 * at 000000010024b4e0 on the first s311 product. Same class as
 * labi_user_needs_runtime_time_os. LINK_WINNERS first-wins so s308
 * G.7 retarget binds rewritten same-TU refs. Do not emit a second
 * strong T for a G.7 loser name. Do not invent neighboring
 * labi_user_needs_runtime_env_os as this UNIQUE unless pinned. */
int32_t labi_user_needs_runtime_random_fill(uint8_t *user_o) {
  int32_t n;
  int32_t i;
  uint8_t *sym;
  int32_t hit;

  if (user_o == 0) {
    return 1;
  }
  if (user_o[0] == 0) {
    return 1;
  }
  n = labi_od_runtime_random_fill_sym_count();
  i = 0;
  while (i < n) {
    sym = labi_od_runtime_random_fill_sym_at(i);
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
