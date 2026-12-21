/*
 * s580: Darwin host-cc twin of parser_asm_type_ref_mangle_suffix_c.
 * Authority: compiler/src/asm/pthin_type_ref.x
 * parser_asm_type_ref_mangle_suffix_c.
 * NAMED copied pipeline_type_named_name_into only, so a struct
 * literal Foo<Bar<i32>> was renamed Foo_Bar while the let type from
 * typeck_type_ref_mangle_suffix is Foo_Bar_i32. A named type that
 * still has type args asks typeck_named_inst_mangle_into, the same
 * walk s576 uses. Pointer peel and scalar suffixes stay as in the
 * .x. Do not edit the .x. PLATFORM: MACOS|DARWIN.
 */
#if defined(__APPLE__)
#include <stdint.h>

extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_elem_ref_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_named_name_into(void *arena, int32_t type_ref,
                                            uint8_t *out);
extern int32_t typeck_named_num_type_args_ASTArena_ptr_i32_reti32(void *arena,
                                                                  int32_t ty);
extern int32_t typeck_named_inst_mangle_into(void *arena, int32_t ty,
                                            uint8_t *out, int32_t out_cap);

int32_t parser_asm_type_ref_mangle_suffix_c(void *arena, int32_t type_ref,
                                           uint8_t *buf, int32_t buf_cap) {
  int32_t tk;
  int32_t n;
  int32_t elem;
  int32_t ptr_n;
  int32_t cur;
  int32_t pi;
  int32_t nargs;
  if (!arena || type_ref <= 0 || !buf || buf_cap <= 0)
    return 0;
  cur = type_ref;
  ptr_n = 0;
  tk = pipeline_type_kind_ord_at(arena, cur);
  while (tk == 9) {
    elem = pipeline_type_elem_ref_at(arena, cur);
    if (elem <= 0)
      return 0;
    cur = elem;
    ptr_n = ptr_n + 1;
    if (ptr_n > 64)
      return 0;
    tk = pipeline_type_kind_ord_at(arena, cur);
  }
  n = 0;
  if (tk == 8) {
    nargs = typeck_named_num_type_args_ASTArena_ptr_i32_reti32(arena, cur);
    if (nargs > 0) {
      n = typeck_named_inst_mangle_into(arena, cur, buf, buf_cap);
      if (n <= 0 || n >= buf_cap)
        return 0;
    } else {
      n = pipeline_type_named_name_into(arena, cur, buf);
      if (n <= 0 || n >= buf_cap)
        return 0;
    }
  } else if (tk == 0) {
    if (buf_cap < 3)
      return 0;
    buf[0] = 105;
    buf[1] = 51;
    buf[2] = 50;
    n = 3;
  } else if (tk == 5) {
    if (buf_cap < 3)
      return 0;
    buf[0] = 105;
    buf[1] = 54;
    buf[2] = 52;
    n = 3;
  } else if (tk == 2) {
    if (buf_cap < 2)
      return 0;
    buf[0] = 117;
    buf[1] = 56;
    n = 2;
  } else if (tk == 3) {
    if (buf_cap < 3)
      return 0;
    buf[0] = 117;
    buf[1] = 51;
    buf[2] = 50;
    n = 3;
  } else if (tk == 4) {
    if (buf_cap < 3)
      return 0;
    buf[0] = 117;
    buf[1] = 54;
    buf[2] = 52;
    n = 3;
  } else if (tk == 1) {
    if (buf_cap < 4)
      return 0;
    buf[0] = 98;
    buf[1] = 111;
    buf[2] = 111;
    buf[3] = 108;
    n = 4;
  } else if (tk == 6) {
    if (buf_cap < 5)
      return 0;
    buf[0] = 117;
    buf[1] = 115;
    buf[2] = 105;
    buf[3] = 122;
    buf[4] = 101;
    n = 5;
  } else if (tk == 7) {
    if (buf_cap < 5)
      return 0;
    buf[0] = 105;
    buf[1] = 115;
    buf[2] = 105;
    buf[3] = 122;
    buf[4] = 101;
    n = 5;
  } else {
    return 0;
  }
  pi = 0;
  while (pi < ptr_n) {
    if (n > 0 && n + 4 < buf_cap) {
      buf[n] = 95;
      buf[n + 1] = 112;
      buf[n + 2] = 116;
      buf[n + 3] = 114;
      n = n + 4;
      pi = pi + 1;
    } else {
      return n;
    }
  }
  return n;
}
#endif
