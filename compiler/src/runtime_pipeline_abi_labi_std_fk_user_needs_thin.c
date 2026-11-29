/* s309: official labi_std_fk_user_needs typool typool-correct
 * calls xlang_link_obj_needs_undef_sym and increments i in the
 * while (i < n) loop; the landed official Darwin body drops the
 * call (sets hit = 0 and never updates it) and drops the increment
 * (back-edge 0x10024c820 -> 0x10024c780 with no i update, infinite
 * when n > 0). typool typool-first T typool typool-on typool typool-this
 * typool typool-path typool typool-is typool typool-this typool typool-face.
 * labi_std_fk_gate_sym_at typool typool-looks typool typool-correct
 * (not that UNIQUE). Same TU as path_copy (runtime_link_abi.o).
 *
 * After that keeper landed, official run typool typool-shown no longer
 * hangs in labi_std_fk_user_needs; it hangs in same-TU
 * labi_std_fk0_user_needs_rel. Official typool typool-correct body
 * calls strstr(rel, needle) and increments k in the first loop,
 * then xlang_link_obj_needs_undef_sym and increments i in the
 * second. Landed body drops strstr (sets hitp = 0) and drops the
 * k increment (back-edge 0x10024c3f8 -> 0x10024c374, infinite
 * when nk > 0); the second loop typool typool-same typool typool-drops
 * the undef-sym call and the i increment. typool typool-first T typool typool
 * typool-on typool typool-that typool typool-path typool typool-is typool typool-that
 * typool typool-face. labi_fk0_rel_at typool typool-looks typool typool-correct
 * (k==0 early-returns the string; not that UNIQUE).
 *
 * LINK_WINNERS first-wins so s308 G.7 retarget binds rewritten
 * same-TU refs to these short names. Do not emit a second strong T
 * for a G.7 loser name. Do not unwind s285, s295 G.7, s307, or s308.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <string.h>

#if defined(__APPLE__)
int32_t labi_std_fk_gate_sym_count(int32_t fk);
uint8_t *labi_std_fk_gate_sym_at(int32_t fk, int32_t i);
int32_t labi_fk0_rel_count(void);
uint8_t *labi_fk0_rel_at(int32_t k);
int32_t labi_fk0_sym_count(int32_t k);
uint8_t *labi_fk0_sym_at(int32_t k, int32_t i);
int32_t xlang_link_obj_needs_undef_sym(uint8_t *user_o, uint8_t *sym);

int32_t labi_std_fk_user_needs(uint8_t *user_o, int32_t fk) {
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
  n = labi_std_fk_gate_sym_count(fk);
  if (n <= 0) {
    return 1;
  }
  i = 0;
  while (i < n) {
    sym = labi_std_fk_gate_sym_at(fk, i);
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

int32_t labi_std_fk0_user_needs_rel(uint8_t *user_o, uint8_t *rel) {
  int32_t nk;
  int32_t k;
  int32_t kind;
  int32_t n;
  int32_t i;
  int32_t hit;
  uint8_t *needle;
  uint8_t *hitp;
  uint8_t *sym;

  if (rel == 0) {
    return 0;
  }
  if (rel[0] == 0) {
    return 0;
  }
  if (user_o == 0) {
    return 1;
  }
  if (user_o[0] == 0) {
    return 1;
  }
  nk = labi_fk0_rel_count();
  k = 0;
  kind = -1;
  while (k < nk) {
    needle = labi_fk0_rel_at(k);
    if (needle != 0) {
      if (needle[0] != 0) {
        hitp = (uint8_t *)strstr((const char *)rel, (const char *)needle);
        if (hitp != 0) {
          kind = k;
          k = nk;
        }
      }
    }
    k = k + 1;
  }
  if (kind < 0) {
    return 0;
  }
  n = labi_fk0_sym_count(kind);
  i = 0;
  while (i < n) {
    sym = labi_fk0_sym_at(kind, i);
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
