/* s317: official link_abi_link_needs_std_heap_import typool typool-correct
 * checks user_o via link_abi_user_o_needs_std_heap_api, then scans argv with
 * i = i + 1 while i < la, calling link_abi_ld_argv_entry_is_obj and
 * link_abi_user_o_needs_std_heap_api per .o entry. Authority is
 * labi_ondemand_heavy.x. The typool typool-first T at 000000010024e028 on
 * the s316 product drops the i increment (back-edge +468 -> +260 /
 * 0x10024e1fc -> 0x10024e12c, infinite when la > 0). Shown after s316
 * cleared ld_argv +140 hang; official tiny-probe -c / run still timeout
 * 100% under xlang_asm_ld_append_on_demand_user_objs at this caller.
 * Same dropped-increment class as s301-s316. LINK_WINNERS first-wins.
 * Do not invent neighboring link_needs_* aggregates as this UNIQUE
 * unless pinned. Do not unwind s285, s295 G.7, s307-s316.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
int32_t link_abi_user_o_needs_std_heap_api(uint8_t *user_o);
int32_t link_abi_ld_argv_entry_is_obj(uint8_t *s);

int32_t link_abi_link_needs_std_heap_import(uint8_t *user_o, uint8_t **argv, int32_t la) {
  int32_t i;
  int32_t uh;
  int32_t is_obj;
  int32_t need;
  uint8_t *e;

  if (user_o != 0) {
    if (user_o[0] != 0) {
      uh = link_abi_user_o_needs_std_heap_api(user_o);
      if (uh != 0) {
        return 1;
      }
    }
  }
  if (argv == 0) {
    return 0;
  }
  if (la <= 0) {
    return 0;
  }
  i = 0;
  while (i < la) {
    e = argv[i];
    if (e == 0) {
      return 0;
    }
    is_obj = link_abi_ld_argv_entry_is_obj(e);
    if (is_obj != 0) {
      need = link_abi_user_o_needs_std_heap_api(e);
      if (need != 0) {
        return 1;
      }
    }
    i = i + 1;
  }
  return 0;
}

#endif
