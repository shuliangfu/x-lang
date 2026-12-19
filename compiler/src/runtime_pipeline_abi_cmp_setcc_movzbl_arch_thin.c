/*
 * Host-gcc twin of backend_enc_cmp_setcc_movzbl_arch
 * (asm/backend_enc_dispatch_thin.x).
 * UNIQUE (s340 CG002): product typool body always returns -1 — arch
 * dispatch to arch_*_enc_enc_cmp_setcc_movzbl was compiled away (ta==1/2
 * both fall through to precomputed -1). Blocks EXPR_EQ..GE via
 * pipeline_asm_emit_cmp_elf → glue_emit_cmp_finish → this face → CG002
 * on any if (a == b). Pair with s340 block_if_stmt twin (s295 same-TU
 * loser rewrite of emit_expr inside if_stmt). Do not unwind s295 G.7.
 * PLATFORM: MACOS Darwin LINK_WINNERS first-wins.
 */
#include <stdint.h>

extern int32_t arch_arm64_enc_enc_cmp_setcc_movzbl(uint8_t *elf_ctx, int32_t cc);
extern int32_t arch_riscv64_enc_enc_cmp_setcc_movzbl(uint8_t *elf_ctx, int32_t cc);
extern int32_t arch_x86_64_enc_enc_cmp_setcc_movzbl(uint8_t *elf_ctx, int32_t cc);
extern void glue_binop_var_slot_cache_invalidate_rax(void);

int32_t backend_enc_cmp_setcc_movzbl_arch(uint8_t *elf_ctx, int32_t cc, int32_t ta) {
  int32_t rc = 0 - 1;
  if (ta == 1) {
    rc = arch_arm64_enc_enc_cmp_setcc_movzbl(elf_ctx, cc);
  } else if (ta == 2) {
    rc = arch_riscv64_enc_enc_cmp_setcc_movzbl(elf_ctx, cc);
  } else {
    rc = arch_x86_64_enc_enc_cmp_setcc_movzbl(elf_ctx, cc);
  }
  glue_binop_var_slot_cache_invalidate_rax();
  return rc;
}
