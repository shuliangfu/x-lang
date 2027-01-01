/* PLATFORM: WINDOWS — leftover PE classifier redirect.
 *
 * glue_emit_binop_add_rax_rbx_elf_c calls
 * glue_binop_operand_is_scalar_f64_elf_c with a relative e8 inside
 * src/runtime_pipeline_abi.o. That call has no relocation. g05 does not
 * rebuild that object when the thin stamps are current, so a new T of
 * the same name never runs. The live body also has no EXPR_AS arm
 * (kind 54). `((data[i] - 48) as f64)` stays unclassified, the add is
 * a 32-bit integer add of the IEEE bits, and `let y: f64 = 1.5` emits
 * movabs $0.
 *
 * This is the same classifier as runtime_pipeline_abi.x
 * glue_binop_operand_is_scalar_f64_elf_c, plus the cast arm: target
 * type kind 15 (TYPE_F64) returns 1. Other casts return 0. Recursion
 * stays in this function. Do not call the old symbol: win_patch writes
 * jmp rel32 at every old entry, and that call would loop.
 * MS x64: rcx arena, rdx ctx, r8 expr_ref, eax result.
 */
#include <stdint.h>

extern int32_t glue_expr_resolved_is_scalar_f64_c(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t glue_var_decl_type_ref_elf_c(void *arena, void *ctx, int32_t var_expr_ref);
extern int32_t glue_type_ref_is_scalar_f64_c(void *arena, int32_t type_ref);
extern int32_t pipeline_asm_call_return_type_kind_ord_c(void *arena, int32_t call_expr_ref);
extern int32_t pipeline_expr_binop_left_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_right_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_as_target_type_ref_at(void *arena, int32_t expr_ref);

int32_t glue_binop_operand_is_scalar_f64_as_c(void *arena, void *ctx, int32_t expr_ref) {
  int32_t ko;
  int32_t tr;
  int32_t rk;
  int32_t tgt;
  if (!arena || expr_ref <= 0)
    return 0;
  if (glue_expr_resolved_is_scalar_f64_c(arena, expr_ref))
    return 1;
  ko = pipeline_expr_kind_ord_at(arena, expr_ref);
  if (ko == 3 && ctx) {
    tr = glue_var_decl_type_ref_elf_c(arena, ctx, expr_ref);
    return glue_type_ref_is_scalar_f64_c(arena, tr);
  }
  /* FLOAT_LIT default / unresolved → treat as f64 (typeck ensures_f64). */
  if (ko == 1)
    return 1;
  /* CALL (48) / METHOD_CALL (49): callee return kind when expr resolved is empty. */
  if (ko == 48 || ko == 49) {
    rk = pipeline_asm_call_return_type_kind_ord_c(arena, expr_ref);
    return rk == 15 ? 1 : 0;
  }
  /* EXPR_AS (54): only a cast whose target type is TYPE_F64. */
  if (ko == 54) {
    tgt = pipeline_expr_as_target_type_ref_at(arena, expr_ref);
    return glue_type_ref_is_scalar_f64_c(arena, tgt);
  }
  if (ko == 4 || ko == 5 || ko == 6 || ko == 7) {
    int32_t lr = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    int32_t rr = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (lr > 0 && rr > 0 &&
        glue_binop_operand_is_scalar_f64_as_c(arena, ctx, lr) &&
        glue_binop_operand_is_scalar_f64_as_c(arena, ctx, rr))
      return 1;
  }
  return 0;
}
