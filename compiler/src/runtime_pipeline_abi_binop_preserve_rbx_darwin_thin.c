/*
 * s392: Darwin tip glue_binop_preserve_rbx_for_index_elf_c and
 * glue_binop_restore_rbx_after_index_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x. On ta==1 the .x saves
 * rbx with mov x2, x1. The shift count is also x2 (mov x2, x1; lsl w0, w0, w2),
 * so a nested (a << b) << c restores b, not c. shl3(1, 2, 3) prints NO.
 * This twin spills rbx with the existing push/pop (str/ldr x1 via sp) so
 * the shift count register stays free. Do not edit the .x.
 * Do not re-fold s386-s391. Do not unwind s295.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t backend_enc_push_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rbx_arch(void *elf_ctx, int32_t ta);

int32_t glue_binop_preserve_rbx_for_index_elf_c(void *elf_ctx, int32_t ta) {
    return backend_enc_push_rbx_arch(elf_ctx, ta);
}

int32_t glue_binop_restore_rbx_after_index_elf_c(void *elf_ctx, int32_t ta) {
    return backend_enc_pop_rbx_arch(elf_ctx, ta);
}
