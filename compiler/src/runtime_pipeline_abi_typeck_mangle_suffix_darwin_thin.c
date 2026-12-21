/*
 * s576: Darwin host-cc twin of typeck_type_ref_mangle_suffix.
 * Authority: compiler/src/typeck/typeck.x typeck_type_ref_mangle_suffix.
 * NAMED (ord 8) copied pipeline_type_named_name_into only, so
 * Foo<Bar<i32>> spelled Foo_Bar while the struct family is Foo_Bar_i32.
 * A named type that still has type args asks
 * typeck_named_inst_mangle_into, which calls this suffix on each arg.
 * Depth stops at 8, the same walk cap as the arg loop. Do not edit
 * the .x. Do not edit typeck_gen.c. PLATFORM: MACOS|DARWIN.
 */
#if defined(__APPLE__)
#include <stdint.h>

static int32_t s576_nsuf_depth;

extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_elem_ref_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_named_name_into(void *arena, int32_t type_ref,
                                            uint8_t *out);
extern int32_t typeck_named_num_type_args_ASTArena_ptr_i32_reti32(void *arena,
                                                                  int32_t ty);
extern int32_t typeck_named_inst_mangle_into(void *arena, int32_t ty,
                                            uint8_t *out, int32_t out_cap);

int32_t typeck_type_ref_mangle_suffix(void *arena, int32_t type_ref,
                                     uint8_t *buf, int32_t buf_cap) {
  int32_t tk;
  int32_t n;
  int32_t elem;
  int32_t nargs;
  if (!arena || type_ref <= 0 || !buf || buf_cap <= 0)
    return 0;
  tk = pipeline_type_kind_ord_at(arena, type_ref);
  if (tk == 9) {
    elem = pipeline_type_elem_ref_at(arena, type_ref);
    n = typeck_type_ref_mangle_suffix(arena, elem, buf, buf_cap);
    if (n > 0 && n + 4 < buf_cap) {
      buf[n] = 95;
      buf[n + 1] = 112;
      buf[n + 2] = 116;
      buf[n + 3] = 114;
      return n + 4;
    }
    return n;
  }
  if (tk == 8) {
    nargs = typeck_named_num_type_args_ASTArena_ptr_i32_reti32(arena, type_ref);
    if (nargs > 0 && s576_nsuf_depth < 8) {
      s576_nsuf_depth++;
      n = typeck_named_inst_mangle_into(arena, type_ref, buf, buf_cap);
      s576_nsuf_depth--;
      return n;
    }
    n = pipeline_type_named_name_into(arena, type_ref, buf);
    if (n <= 0 || n >= buf_cap)
      return 0;
    return n;
  }
  if (tk == 0) {
    if (buf_cap < 3)
      return 0;
    buf[0] = 105;
    buf[1] = 51;
    buf[2] = 50;
    return 3;
  }
  if (tk == 5) {
    if (buf_cap < 3)
      return 0;
    buf[0] = 105;
    buf[1] = 54;
    buf[2] = 52;
    return 3;
  }
  if (tk == 2) {
    if (buf_cap < 2)
      return 0;
    buf[0] = 117;
    buf[1] = 56;
    return 2;
  }
  if (tk == 3) {
    if (buf_cap < 3)
      return 0;
    buf[0] = 117;
    buf[1] = 51;
    buf[2] = 50;
    return 3;
  }
  if (tk == 4) {
    if (buf_cap < 3)
      return 0;
    buf[0] = 117;
    buf[1] = 54;
    buf[2] = 52;
    return 3;
  }
  if (tk == 1) {
    if (buf_cap < 4)
      return 0;
    buf[0] = 98;
    buf[1] = 111;
    buf[2] = 111;
    buf[3] = 108;
    return 4;
  }
  if (tk == 6) {
    if (buf_cap < 5)
      return 0;
    buf[0] = 117;
    buf[1] = 115;
    buf[2] = 105;
    buf[3] = 122;
    buf[4] = 101;
    return 5;
  }
  if (tk == 7) {
    if (buf_cap < 5)
      return 0;
    buf[0] = 105;
    buf[1] = 115;
    buf[2] = 105;
    buf[3] = 122;
    buf[4] = 101;
    return 5;
  }
  return 0;
}
#endif
