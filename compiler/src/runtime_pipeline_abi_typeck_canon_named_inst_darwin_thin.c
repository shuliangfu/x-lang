/*
 * s581: Darwin host-cc twin of typeck_canonicalize_named_inst_if_present.
 * Authority: compiler/src/typeck/typeck.x
 * typeck_canonicalize_named_inst_if_present.
 * Name<Args> becomes the mangled family spelling (Foo_i32) with no
 * type args. The struct declaration recorded its layout under the bare
 * name after skipping the angle list, so `let a: Foo<i32>; return a.b`
 * looked up Foo_i32, missed, and reported T001. When the active module
 * has the generic layout and no family layout yet, copy the fields with
 * type params replaced by the instantiation's type args. An existing
 * family layout is left alone. Pointer peel, scalar suffixes, and the
 * Result second-i32 drop stay inside typeck_named_inst_mangle_into.
 * Do not edit the .x. PLATFORM: MACOS|DARWIN.
 */
#if defined(__APPLE__)
#include <stdint.h>

extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_named_name_into(void *arena, int32_t type_ref,
                                            uint8_t *out);
extern int32_t pipeline_type_type_arg_ref_at(void *arena, int32_t type_ref,
                                            int32_t index);
extern int32_t typeck_named_num_type_args_ASTArena_ptr_i32_reti32(void *arena,
                                                                  int32_t ty);
extern int32_t typeck_named_inst_mangle_into(void *arena, int32_t ty,
                                            uint8_t *out, int32_t out_cap);
extern int32_t typeck_name_equal(uint8_t *a, int32_t a_len, uint8_t *b,
                                int32_t b_len);
extern int32_t typeck_named_unqual_start(uint8_t *nm, int32_t len);
extern int32_t typeck_find_or_alloc_named_type_ref(void *arena, uint8_t *name,
                                                  int32_t name_len);
extern uint8_t *typeck_scratch64_slot(int32_t slot);
extern void *pipeline_typeck_active_module_c(void);
extern int32_t pipeline_module_num_struct_layouts_at(void *module);
extern int32_t pipeline_module_struct_layout_name_len(void *module, int32_t idx);
extern void pipeline_module_struct_layout_name_into(void *module, int32_t idx,
                                                   uint8_t *out);
extern int32_t pipeline_module_struct_layout_num_type_params_at(void *module,
                                                               int32_t li);
extern int32_t pipeline_module_struct_layout_type_param_name_len(void *module,
                                                                int32_t li,
                                                                int32_t j);
extern void pipeline_module_struct_layout_type_param_name_into(void *module,
                                                              int32_t li,
                                                              int32_t j,
                                                              uint8_t *out);
extern int32_t pipeline_module_struct_layout_num_fields(void *module,
                                                       int32_t idx);
extern int32_t pipeline_module_struct_layout_field_name_len(void *module,
                                                           int32_t li,
                                                           int32_t j);
extern void pipeline_module_struct_layout_field_name_into(void *module,
                                                         int32_t li, int32_t j,
                                                         uint8_t *out);
extern int32_t pipeline_module_struct_layout_field_type_ref(void *module,
                                                           int32_t li,
                                                           int32_t j);
extern int32_t pipeline_module_struct_layout_alloc(void *module);
extern void pipeline_module_struct_layout_reset_slot(void *module, int32_t idx);
extern void pipeline_module_struct_layout_set_name(void *module, int32_t idx,
                                                  uint8_t *bytes, int32_t len);
extern void pipeline_module_struct_layout_set_num_fields(void *module,
                                                        int32_t idx,
                                                        int32_t nf);
extern void pipeline_module_struct_layout_set_field(void *module, int32_t li,
                                                   int32_t j, uint8_t *fname,
                                                   int32_t fname_len,
                                                   int32_t type_ref,
                                                   int32_t field_off);
extern int32_t pipeline_struct_layout_next_field_offset(void *module, void *arena,
                                                       int32_t layout_idx,
                                                       int32_t new_field_type_ref);

static int s581_depth;

static int32_t s581_bytes_eq(const uint8_t *a, int32_t a_len, const uint8_t *b,
                            int32_t b_len) {
  int32_t i;
  if (a_len != b_len || a_len < 0)
    return 0;
  i = 0;
  while (i < a_len) {
    if (a[i] != b[i])
      return 0;
    i = i + 1;
  }
  return 1;
}

static int32_t s581_layout_named(void *module, const uint8_t *name, int32_t nlen) {
  int32_t nsl;
  int32_t k;
  int32_t sl;
  uint8_t snm[256];
  if (!module || !name || nlen <= 0 || nlen > 255)
    return -1;
  nsl = pipeline_module_num_struct_layouts_at(module);
  k = 0;
  while (k < nsl) {
    sl = pipeline_module_struct_layout_name_len(module, k);
    if (sl == nlen) {
      pipeline_module_struct_layout_name_into(module, k, snm);
      if (s581_bytes_eq(snm, sl, name, nlen))
        return k;
    }
    k = k + 1;
  }
  return -1;
}

static int32_t s581_subst_type_param(void *module, void *arena, int32_t base_li,
                                    int32_t inst_ty, int32_t ftr) {
  int32_t kind;
  int32_t nlen;
  int32_t ntp;
  int32_t j;
  int32_t tpl;
  int32_t pi;
  int32_t arg;
  uint8_t nm[256];
  uint8_t tpn[256];
  if (!module || !arena || ftr <= 0 || base_li < 0)
    return ftr;
  kind = pipeline_type_kind_ord_at(arena, ftr);
  if (kind != 8)
    return ftr;
  nlen = pipeline_type_named_name_into(arena, ftr, nm);
  if (nlen <= 0 || nlen > 255)
    return ftr;
  ntp = pipeline_module_struct_layout_num_type_params_at(module, base_li);
  if (ntp <= 0)
    return ftr;
  if (ntp > 8)
    ntp = 8;
  j = 0;
  while (j < ntp) {
    tpl = pipeline_module_struct_layout_type_param_name_len(module, base_li, j);
    if (tpl == nlen && tpl > 0 && tpl <= 255) {
      pipeline_module_struct_layout_type_param_name_into(module, base_li, j, tpn);
      pi = 0;
      while (pi < nlen) {
        if (tpn[pi] != nm[pi])
          break;
        pi = pi + 1;
      }
      if (pi == nlen) {
        arg = pipeline_type_type_arg_ref_at(arena, inst_ty, j);
        if (arg > 0)
          return arg;
        return ftr;
      }
    }
    j = j + 1;
  }
  return ftr;
}

int32_t typeck_canonicalize_named_inst_if_present(void *arena, int32_t ty);

static void s581_ensure_family_layout(void *arena, int32_t ty, uint8_t *mangled,
                                     int32_t ml) {
  void *module;
  int32_t base_len;
  int32_t base_li;
  int32_t ntp;
  int32_t nf;
  int32_t j;
  int32_t fnlen;
  int32_t ftr;
  int32_t sub;
  int32_t sk;
  int32_t na;
  int32_t off;
  int32_t idx;
  uint8_t base[256];
  uint8_t fname[256];

  if (!arena || ty <= 0 || !mangled || ml <= 0 || ml > 255)
    return;
  module = pipeline_typeck_active_module_c();
  if (!module)
    return;
  if (s581_layout_named(module, mangled, ml) >= 0)
    return;
  base_len = pipeline_type_named_name_into(arena, ty, base);
  if (base_len <= 0 || base_len > 255)
    return;
  base_li = -1;
  {
    int32_t nsl = pipeline_module_num_struct_layouts_at(module);
    int32_t k = 0;
    while (k < nsl) {
      int32_t sl = pipeline_module_struct_layout_name_len(module, k);
      if (sl == base_len) {
        uint8_t snm[256];
        pipeline_module_struct_layout_name_into(module, k, snm);
        if (s581_bytes_eq(snm, sl, base, base_len)) {
          ntp = pipeline_module_struct_layout_num_type_params_at(module, k);
          if (ntp > 0) {
            base_li = k;
            break;
          }
        }
      }
      k = k + 1;
    }
  }
  if (base_li < 0)
    return;
  nf = pipeline_module_struct_layout_num_fields(module, base_li);
  if (nf <= 0 || nf > 32)
    return;
  j = 0;
  while (j < nf) {
    fnlen = pipeline_module_struct_layout_field_name_len(module, base_li, j);
    if (fnlen <= 0 || fnlen > 127)
      return;
    j = j + 1;
  }
  idx = pipeline_module_struct_layout_alloc(module);
  if (idx < 0)
    return;
  pipeline_module_struct_layout_reset_slot(module, idx);
  pipeline_module_struct_layout_set_name(module, idx, mangled, ml);
  pipeline_module_struct_layout_set_num_fields(module, idx, 0);
  j = 0;
  while (j < nf) {
    fnlen = pipeline_module_struct_layout_field_name_len(module, base_li, j);
    pipeline_module_struct_layout_field_name_into(module, base_li, j, fname);
    ftr = pipeline_module_struct_layout_field_type_ref(module, base_li, j);
    sub = s581_subst_type_param(module, arena, base_li, ty, ftr);
    if (sub > 0) {
      sk = pipeline_type_kind_ord_at(arena, sub);
      if (sk == 8) {
        na = typeck_named_num_type_args_ASTArena_ptr_i32_reti32(arena, sub);
        if (na > 0)
          sub = typeck_canonicalize_named_inst_if_present(arena, sub);
      }
    }
    if (sub <= 0)
      sub = ftr;
    off = pipeline_struct_layout_next_field_offset(module, arena, idx, sub);
    fnlen = pipeline_module_struct_layout_field_name_len(module, base_li, j);
    pipeline_module_struct_layout_field_name_into(module, base_li, j, fname);
    pipeline_module_struct_layout_set_field(module, idx, j, fname, fnlen, sub, off);
    pipeline_module_struct_layout_set_num_fields(module, idx, j + 1);
    j = j + 1;
  }
}

static int32_t s581_canon_body(void *arena, int32_t ty) {
  uint8_t mangled[256];
  int32_t ml;
  int32_t k;
  int32_t ko;
  int32_t exist_len;
  uint8_t *nm_scr;
  int32_t uq;
  int32_t ul;
  int32_t i;
  int32_t ord_named;
  int32_t fam;

  if (!arena || ty <= 0)
    return ty;
  ord_named = 8;
  if (pipeline_type_kind_ord_at(arena, ty) != ord_named)
    return ty;
  if (typeck_named_num_type_args_ASTArena_ptr_i32_reti32(arena, ty) <= 0)
    return ty;
  ml = typeck_named_inst_mangle_into(arena, ty, mangled, 128);
  if (ml <= 0)
    return ty;
  s581_ensure_family_layout(arena, ty, mangled, ml);
  nm_scr = typeck_scratch64_slot(13);
  /* ASTArena.num_types is the first i32 (ast.x / typeck_gen.c). */
  {
    int32_t num_types = *(int32_t *)arena;
    k = 1;
    while (k <= num_types) {
      ko = pipeline_type_kind_ord_at(arena, k);
      if (ko == ord_named &&
          typeck_named_num_type_args_ASTArena_ptr_i32_reti32(arena, k) == 0) {
        exist_len = pipeline_type_named_name_into(arena, k, nm_scr);
        if (exist_len == ml && typeck_name_equal(nm_scr, exist_len, mangled, ml))
          return k;
        uq = typeck_named_unqual_start(nm_scr, exist_len);
        ul = exist_len - uq;
        if (ul == ml && ul > 0) {
          i = 0;
          while (i < ml) {
            if (nm_scr[uq + i] != mangled[i])
              break;
            i = i + 1;
          }
          if (i == ml)
            return k;
        }
      }
      k = k + 1;
    }
  }
  fam = typeck_find_or_alloc_named_type_ref(arena, mangled, ml);
  if (fam > 0)
    return fam;
  return ty;
}

int32_t typeck_canonicalize_named_inst_if_present(void *arena, int32_t ty) {
  int32_t r;
  if (s581_depth > 8)
    return ty;
  s581_depth = s581_depth + 1;
  r = s581_canon_body(arena, ty);
  s581_depth = s581_depth - 1;
  return r;
}
#endif
