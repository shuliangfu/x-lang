/*
 * Host-gcc first-wins twin of xlang_expr_is_func_param_at.
 *
 * DIG s403 (PLATFORM: MACOS|DARWIN):
 * Product seed_link_compat.o drops the store of k = k + 1. Matching
 * name bytes branch back to the while test, so
 * fieldparam(Pair { a: 7, b: 1 }) hangs inside this function.
 * Authority is seed_link_compat.x. Do not edit the .x.
 * Do not wire seeds/seed_link_compat.from_x.c.
 */
#include <stdint.h>

extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_module_func_param_name_len_at(void *mod, int32_t func_idx,
                                                     int32_t param_ix);
extern int32_t pipeline_expr_var_name_len(void *arena, int32_t expr_ref);
extern void pipeline_module_func_param_name_copy32(void *mod, int32_t func_idx,
                                                  int32_t param_ix, uint8_t *dst);
extern void pipeline_expr_var_name_into(void *arena, int32_t expr_ref, uint8_t *out);

/**
 * True when expr_ref is the VAR named as formal param_ix.
 *
 * @param arena ASTArena*; null returns 0
 * @param mod Module*; null returns 0
 * @param func_idx emit function index
 * @param expr_ref expression ref; must be kind 3 (VAR)
 * @param param_ix formal index; negative returns 0
 * @return 1 when the names match; else 0
 * PLATFORM: MACOS|DARWIN host-cc. SHARED contract vs seed_link_compat.x.
 */
int32_t xlang_expr_is_func_param_at(void *arena, void *mod, int32_t func_idx, int32_t expr_ref,
                                   int32_t param_ix) {
  int32_t plen;
  int32_t vlen;
  int32_t k;
  uint8_t pbuf[256];
  uint8_t vbuf[256];

  if (arena == 0) {
    return 0;
  }
  if (mod == 0) {
    return 0;
  }
  if (expr_ref <= 0) {
    return 0;
  }
  if (param_ix < 0) {
    return 0;
  }
  if (pipeline_expr_kind_ord_at(arena, expr_ref) != 3) {
    return 0;
  }
  plen = pipeline_module_func_param_name_len_at(mod, func_idx, param_ix);
  vlen = pipeline_expr_var_name_len(arena, expr_ref);
  if (plen <= 0) {
    return 0;
  }
  if (plen != vlen) {
    return 0;
  }
  if (plen > 255) {
    return 0;
  }
  pipeline_module_func_param_name_copy32(mod, func_idx, param_ix, pbuf);
  pipeline_expr_var_name_into(arena, expr_ref, vbuf);
  k = 0;
  while (k < plen) {
    if (pbuf[k] != vbuf[k]) {
      return 0;
    }
    k = k + 1;
  }
  return 1;
}
