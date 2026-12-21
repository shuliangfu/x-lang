/*
 * s577: Darwin host-cc twin of codegen_generic_struct_mangled_name_into.
 * Authority: compiler/src/codegen/codegen.x
 * codegen_generic_struct_mangled_name_into.
 * The struct-definition tag joined every type argument, so a local
 * Result<i32, i32> spelled Result_i32_i32. CORE-016 drops the second
 * argument when the layout name is Result and that argument is i32,
 * the same rule as typeck_named_inst_mangle_into. Other names keep
 * every suffix. Do not edit the .x. PLATFORM: MACOS|DARWIN.
 */
#if defined(__APPLE__)
#include <stdint.h>

extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t codegen_type_ref_to_suffix(void *arena, int32_t type_ref,
                                         uint8_t *buf, int32_t buf_cap);

int32_t codegen_generic_struct_mangled_name_into(void *arena, uint8_t *layout_nm,
                                                int32_t layout_nl,
                                                int32_t *mono_tys, int32_t ntp,
                                                uint8_t *out_nm, int32_t out_cap) {
  int32_t o;
  int32_t bi;
  int32_t mi;
  int32_t is_result;
  int32_t e_is_i32;
  uint8_t suf[256];
  int32_t sl;
  int32_t si;
  if (!arena || !layout_nm || layout_nl <= 0 || !mono_tys || !out_nm)
    return 0;
  if (ntp <= 0 || out_cap <= layout_nl + 1)
    return 0;
  o = 0;
  bi = 0;
  while (bi < layout_nl && o < out_cap) {
    out_nm[o] = layout_nm[bi];
    o = o + 1;
    bi = bi + 1;
  }
  if (o + 1 >= out_cap)
    return 0;
  out_nm[o] = 95;
  o = o + 1;
  is_result = 0;
  if (layout_nl == 6 && layout_nm[0] == 82 && layout_nm[1] == 101 &&
      layout_nm[2] == 115 && layout_nm[3] == 117 && layout_nm[4] == 108 &&
      layout_nm[5] == 116)
    is_result = 1;
  e_is_i32 = 0;
  if (is_result != 0 && ntp >= 2 && mono_tys[1] > 0 &&
      pipeline_type_kind_ord_at(arena, mono_tys[1]) == 0)
    e_is_i32 = 1;
  mi = 0;
  while (mi < ntp) {
    if (is_result != 0 && e_is_i32 != 0 && mi == 1) {
      mi = mi + 1;
      continue;
    }
    if (mi > 0) {
      if (o >= out_cap)
        return 0;
      out_nm[o] = 95;
      o = o + 1;
    }
    sl = codegen_type_ref_to_suffix(arena, mono_tys[mi], suf, 64);
    if (sl <= 0)
      return 0;
    si = 0;
    while (si < sl) {
      if (o >= out_cap)
        return 0;
      out_nm[o] = suf[si];
      o = o + 1;
      si = si + 1;
    }
    mi = mi + 1;
  }
  return o;
}
#endif
