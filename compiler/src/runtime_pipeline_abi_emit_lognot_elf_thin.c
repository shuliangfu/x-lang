/*
 * Host-gcc twin of pipeline_asm_emit_lognot_elf_c
 * (runtime_pipeline_abi.x). UNIQUE: s295 G.7 --redefine-sym of
 * pipeline_asm_emit_expr_elf_c inside the product pabi object rewrote
 * this function's same-TU call onto
 * pipeline_asm_emit_expr_elf_c__s295_loser_*. The loser returns -1 for
 * a bool field operand, so `return !opt.is_some` is CG002. `return !b`
 * on a bool parameter still compiles. This twin calls the winner short
 * name pipeline_asm_emit_expr_elf_c. Body matches the .x (operand,
 * emit_expr, test eax, setz). Do not edit core/option/mod.x. Do not
 * unwind s295 G.7.
 * Build: gcc -c -O2 → build_asm/selfhost_pabi/lognot_elf_hostcc.o
 * PLATFORM: MACOS Darwin LINK_WINNERS first-wins.
 */
#include <stdint.h>

extern int32_t pipeline_expr_unary_operand_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref,
                                           void *ctx, int32_t ta);
extern int32_t backend_enc_test_eax_eax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_setz_movzbl_eax_arch(void *elf_ctx, int32_t ta);

int32_t pipeline_asm_emit_lognot_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                      int32_t ta) {
  int32_t op = 0;
  int32_t rc = 0;
  if (arena == 0 || elf_ctx == 0 || ctx == 0 || expr_ref <= 0) {
    return -1;
  }
  op = pipeline_expr_unary_operand_ref_at(arena, expr_ref);
  if (op == 0) {
    return -1;
  }
  rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
  if (rc != 0) {
    return -1;
  }
  rc = backend_enc_test_eax_eax_arch(elf_ctx, ta);
  if (rc != 0) {
    return -1;
  }
  return backend_enc_setz_movzbl_eax_arch(elf_ctx, ta);
}
