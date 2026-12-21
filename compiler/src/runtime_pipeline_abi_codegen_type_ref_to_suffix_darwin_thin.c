/*
 * s578: Darwin host-cc twin of codegen_type_ref_to_suffix.
 * Authority: compiler/src/codegen/codegen.x codegen_type_ref_to_suffix.
 * A NAMED type copied every type argument, so Box<Result<i32, i32>>
 * spelled Box_Result_i32_i32 while the function signature is
 * Box_Result_i32. CORE-016 drops the second argument when the base
 * name is Result and that argument is i32. The arg walk stays at 4.
 * Do not edit the .x. PLATFORM: MACOS|DARWIN.
 */
#if defined(__APPLE__)
#include <stdint.h>

extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_elem_ref_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_named_name_into(void *arena, int32_t type_ref,
                                            uint8_t *out);
extern int32_t pipeline_type_type_arg_ref_at(void *arena, int32_t type_ref,
                                            int32_t index);
extern int32_t pipeline_type_array_size_at(void *arena, int32_t type_ref);
extern int32_t codegen_emit_suffix_bytes(uint8_t *dst, uint8_t *src, int32_t len);

int32_t codegen_type_ref_to_suffix(void *arena, int32_t type_ref, uint8_t *buf,
                                  int32_t buf_cap) {
  int32_t tk;
  int32_t n;
  int32_t elem;
  int32_t nl;
  int32_t si;
  int32_t pos;
  int32_t ai;
  int32_t e_is_i32;
  int32_t arg1;
  uint8_t lit[8];
  if (type_ref <= 0 || !buf || buf_cap <= 0)
    return 0;
  tk = pipeline_type_kind_ord_at(arena, type_ref);
  if (tk == 9) {
    elem = pipeline_type_elem_ref_at(arena, type_ref);
    n = codegen_type_ref_to_suffix(arena, elem, buf, buf_cap);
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
    nl = pipeline_type_named_name_into(arena, type_ref, buf);
    si = 0;
    while (si < nl && si < buf_cap) {
      if (buf[si] == 46)
        buf[si] = 95;
      si = si + 1;
    }
    if (nl <= 0 || nl >= buf_cap)
      return 0;
    e_is_i32 = 0;
    if (nl == 6 && buf[0] == 82 && buf[1] == 101 && buf[2] == 115 &&
        buf[3] == 117 && buf[4] == 108 && buf[5] == 116) {
      arg1 = pipeline_type_type_arg_ref_at(arena, type_ref, 1);
      if (arg1 > 0 && pipeline_type_kind_ord_at(arena, arg1) == 0)
        e_is_i32 = 1;
    }
    pos = nl;
    ai = 0;
    while (ai < 4) {
      int32_t arg;
      uint8_t asuf[256];
      int32_t al;
      int32_t aj;
      if (e_is_i32 != 0 && ai == 1) {
        ai = ai + 1;
        continue;
      }
      arg = pipeline_type_type_arg_ref_at(arena, type_ref, ai);
      if (arg <= 0) {
        ai = 4;
      } else {
        al = codegen_type_ref_to_suffix(arena, arg, asuf, 64);
        if (al <= 0) {
          ai = 4;
        } else if (pos + 1 + al >= buf_cap) {
          ai = 4;
        } else {
          buf[pos] = 95;
          pos = pos + 1;
          aj = 0;
          while (aj < al) {
            buf[pos] = asuf[aj];
            pos = pos + 1;
            aj = aj + 1;
          }
          ai = ai + 1;
        }
      }
    }
    return pos;
  }
  if (tk == 0) {
    lit[0] = 105;
    lit[1] = 51;
    lit[2] = 50;
    return codegen_emit_suffix_bytes(buf, lit, 3);
  }
  if (tk == 5) {
    lit[0] = 105;
    lit[1] = 54;
    lit[2] = 52;
    return codegen_emit_suffix_bytes(buf, lit, 3);
  }
  if (tk == 2) {
    lit[0] = 117;
    lit[1] = 56;
    return codegen_emit_suffix_bytes(buf, lit, 2);
  }
  if (tk == 3) {
    lit[0] = 117;
    lit[1] = 51;
    lit[2] = 50;
    return codegen_emit_suffix_bytes(buf, lit, 3);
  }
  if (tk == 4) {
    lit[0] = 117;
    lit[1] = 54;
    lit[2] = 52;
    return codegen_emit_suffix_bytes(buf, lit, 3);
  }
  if (tk == 14) {
    lit[0] = 102;
    lit[1] = 51;
    lit[2] = 50;
    return codegen_emit_suffix_bytes(buf, lit, 3);
  }
  if (tk == 15) {
    lit[0] = 102;
    lit[1] = 54;
    lit[2] = 52;
    return codegen_emit_suffix_bytes(buf, lit, 3);
  }
  if (tk == 13) {
    int32_t lanes;
    int32_t ek;
    elem = pipeline_type_elem_ref_at(arena, type_ref);
    lanes = pipeline_type_array_size_at(arena, type_ref);
    if (elem <= 0 || lanes <= 0)
      return 0;
    ek = pipeline_type_kind_ord_at(arena, elem);
    pos = 0;
    if (ek == 0) {
      lit[0] = 105;
      lit[1] = 51;
      lit[2] = 50;
      pos = codegen_emit_suffix_bytes(buf, lit, 3);
    } else if (ek == 3) {
      lit[0] = 117;
      lit[1] = 51;
      lit[2] = 50;
      pos = codegen_emit_suffix_bytes(buf, lit, 3);
    } else if (ek == 14) {
      lit[0] = 102;
      lit[1] = 51;
      lit[2] = 50;
      pos = codegen_emit_suffix_bytes(buf, lit, 3);
    } else {
      return 0;
    }
    if (pos <= 0)
      return 0;
    if (pos < buf_cap) {
      buf[pos] = 120;
      pos = pos + 1;
    } else {
      return pos;
    }
    if (lanes == 4 && pos < buf_cap) {
      buf[pos] = 52;
      return pos + 1;
    }
    if (lanes == 8 && pos < buf_cap) {
      buf[pos] = 56;
      return pos + 1;
    }
    if (lanes == 16 && pos + 1 < buf_cap) {
      buf[pos] = 49;
      buf[pos + 1] = 54;
      return pos + 2;
    }
    return pos;
  }
  if (tk == 1) {
    lit[0] = 98;
    lit[1] = 111;
    lit[2] = 111;
    lit[3] = 108;
    return codegen_emit_suffix_bytes(buf, lit, 4);
  }
  if (tk == 6) {
    lit[0] = 117;
    lit[1] = 115;
    lit[2] = 105;
    lit[3] = 122;
    lit[4] = 101;
    return codegen_emit_suffix_bytes(buf, lit, 5);
  }
  if (tk == 7) {
    lit[0] = 105;
    lit[1] = 115;
    lit[2] = 105;
    lit[3] = 122;
    lit[4] = 101;
    return codegen_emit_suffix_bytes(buf, lit, 5);
  }
  if (tk == 10) {
    int32_t asz;
    uint8_t digs[8];
    int32_t nd;
    int32_t v;
    int32_t di;
    elem = pipeline_type_elem_ref_at(arena, type_ref);
    asz = pipeline_type_array_size_at(arena, type_ref);
    n = codegen_type_ref_to_suffix(arena, elem, buf, buf_cap);
    if (n <= 0 || asz <= 0)
      return 0;
    if (n + 2 >= buf_cap)
      return 0;
    buf[n] = 95;
    buf[n + 1] = 97;
    n = n + 2;
    nd = 0;
    v = asz;
    while (v > 0 && nd < 6) {
      digs[nd] = (uint8_t)((v % 10) + 48);
      nd = nd + 1;
      v = v / 10;
    }
    if (nd <= 0)
      return 0;
    if (n + nd >= buf_cap)
      return 0;
    di = nd - 1;
    while (di >= 0) {
      buf[n] = digs[di];
      n = n + 1;
      di = di - 1;
    }
    return n;
  }
  if (tk == 11) {
    elem = pipeline_type_elem_ref_at(arena, type_ref);
    n = codegen_type_ref_to_suffix(arena, elem, buf, buf_cap);
    if (n > 0 && n + 4 < buf_cap) {
      buf[n] = 95;
      buf[n + 1] = 115;
      buf[n + 2] = 108;
      buf[n + 3] = 99;
      return n + 4;
    }
    return 0;
  }
  return 0;
}
#endif
