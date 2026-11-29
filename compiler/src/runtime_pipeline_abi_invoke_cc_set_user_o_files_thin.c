/* Host-gcc twin of xlang_invoke_cc_set_user_o_files_from_argv
 * and labi_user_extra_cstr_eq (labi_path_pure.x). After the
 * s306 short-name keeper of labi_user_extra_ends_with_dot_o
 * landed, G.7 redefine-sym demoted the thin helper and rewrote
 * same-TU call sites in the official caller onto
 * labi_user_extra_ends_with_dot_o__s295_loser_e72d587e, whose
 * body still drops the len increment (infinite when a[0] != 0).
 * Official run then hangs in that loser (sample 100%). A
 * short-name helper twin does not bind those rewritten sites;
 * do not invent another short-name twin of the helper as this
 * unique, and do not unwind s295 G.7 or s285. s300 form: host-cc
 * twin of the official caller so other-TU entries bind a body
 * that calls the typool typool-correct short-name helpers and
 * keeps the i increment. Official cstr_eq is the same
 * dropped-increment class (back-edge with no i update); the
 * caller twin would otherwise hang on leading '-' argv.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
int32_t labi_user_extra_ends_with_dot_o(uint8_t *a);
void link_abi_user_extra_o_reset(void);
int32_t link_abi_user_extra_o_push(uint8_t *a);

int32_t labi_user_extra_cstr_eq(uint8_t *a, uint8_t *b) {
  int32_t i;
  uint8_t ca;
  uint8_t cb;

  if (a == 0) {
    return 0;
  }
  if (b == 0) {
    return 0;
  }
  i = 0;
  while (i < 1048576) {
    ca = a[i];
    cb = b[i];
    if (ca != cb) {
      return 0;
    }
    if (ca == 0) {
      return 1;
    }
    i = i + 1;
  }
  return 0;
}

void xlang_invoke_cc_set_user_o_files_from_argv(int32_t argc, uint8_t **argv) {
  int32_t i;
  int32_t two;
  uint8_t *a;
  int32_t _p;

  link_abi_user_extra_o_reset();
  if (argv == 0) {
    return;
  }
  if (argc <= 1) {
    return;
  }
  i = 1;
  while (i < argc) {
    a = argv[i];
    if (a == 0) {
      i = i + 1;
      continue;
    }
    if (a[0] == 0) {
      i = i + 1;
      continue;
    }
    if (a[0] == 45) {
      two = 0;
      if (labi_user_extra_cstr_eq(a, (uint8_t *)"-o") != 0) {
        two = 1;
      }
      if (labi_user_extra_cstr_eq(a, (uint8_t *)"-L") != 0) {
        two = 1;
      }
      if (labi_user_extra_cstr_eq(a, (uint8_t *)"-I") != 0) {
        two = 1;
      }
      if (labi_user_extra_cstr_eq(a, (uint8_t *)"-target") != 0) {
        two = 1;
      }
      if (labi_user_extra_cstr_eq(a, (uint8_t *)"-backend") != 0) {
        two = 1;
      }
      if (labi_user_extra_cstr_eq(a, (uint8_t *)"-O") != 0) {
        two = 1;
      }
      if (labi_user_extra_cstr_eq(a, (uint8_t *)"-opt") != 0) {
        two = 1;
      }
      if (two != 0) {
        if (i + 1 < argc) {
          i = i + 1;
        }
      }
      i = i + 1;
      continue;
    }
    if (labi_user_extra_ends_with_dot_o(a) != 0) {
      _p = link_abi_user_extra_o_push(a);
      (void)_p;
    }
    i = i + 1;
  }
}
#endif
