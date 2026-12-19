/* s356: Darwin host-cc wrap for typool/pabi_weak pipeline_expr_struct_lit_init_ref.
 * Product link first-wins pabi_weak body that drops note743y.6.7 self-ref guard
 * (init_ref == expr_ref → return 0). Nested struct lit then SEGV in
 * glue_var_blk_walk_expr (check/build -E on knife256 lex_wb_*.x and minimal
 * nested Outer{inn:{a,b}}). Authority: runtime_pipeline_abi_expr_sidecar_thin.x
 * pipeline_expr_struct_lit_init_ref. Demoted bag keeps field_at+load; wrap
 * restores the guard. Do not wholesale-fold glue_var_blk_walk_expr / expr_sidecar.
 * Do not re-fold s330/s336-s355. Darwin LINK_WINNERS + DRIVER_SEED.
 */
#include <stdint.h>

int32_t pipeline_expr_struct_lit_init_ref__demoted(uint8_t *a, int32_t expr_ref,
                                                   int32_t j);

int32_t pipeline_expr_struct_lit_init_ref(uint8_t *a, int32_t expr_ref, int32_t j) {
  int32_t init_ref;
  if (a == 0 || expr_ref <= 0) {
    return 0;
  }
  init_ref = pipeline_expr_struct_lit_init_ref__demoted(a, expr_ref, j);
  if (init_ref == expr_ref) {
    return 0;
  }
  return init_ref;
}
