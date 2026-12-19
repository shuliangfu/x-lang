/*
 * s399: Darwin tip glue_emit_index_eff_addr_scaled_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi_index_eff_addr_scaled_thin.x
 * glue_emit_index_eff_addr_scaled_elf_c.
 * The live Darwin product links the phase1 hollow weak stub
 * (mov w0, #0; ret). pipeline_asm_emit_index_elf_c then loads i32
 * through x0 still holding the last stored immediate, so xs[2] and
 * xs[a+b] SIGSEGV.
 * This twin is the address math of that .x: base into rax, literal
 * index adds iv*esz, otherwise push / emit idx / mov rbx / pop / scale.
 * The idx emit calls the winner short name pipeline_asm_emit_expr_elf_c.
 * Do not unwind s295. Do not edit the .x. Do not wire the from_x.c seed.
 * Do not re-fold s395-s398.
 *
 * s411: call glue_emit_index_bounds_guard_elf_c before the base, as the
 * .x does. The guard twin panics on a fixed-array literal that is out
 * of range. It does not call the demoted slice-length symbol.
 * Do not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_emit_index_eff_addr_base_elf_c(void *arena, void *elf_ctx, int32_t ix_ref,
                                                  void *ctx, int32_t ta);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_int_val_at(void *arena, int32_t expr_ref);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t glue_emit_index_rax_plus_rbx_scaled_elf_c(void *elf_ctx, int32_t esz, int32_t ta);
extern int32_t backend_enc_add_imm_to_rax_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t glue_emit_index_bounds_guard_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                 int32_t ta, int32_t ix_ref, int32_t base_ref,
                                                 int32_t idx_ref);

int32_t glue_emit_index_eff_addr_scaled_elf_c(void *arena, void *elf_ctx, int32_t ix_ref,
                                             int32_t base_ref, int32_t idx_ref, void *ctx,
                                             int32_t ta, int32_t esz) {
    int32_t ko;
    int32_t iv;
    int32_t rc;
    int32_t off;

    if (arena == 0 || elf_ctx == 0 || ctx == 0) {
        return -1;
    }
    if (ix_ref < 1 || base_ref < 1 || idx_ref < 1) {
        return -1;
    }
    rc = glue_emit_index_bounds_guard_elf_c(arena, elf_ctx, ctx, ta, ix_ref, base_ref, idx_ref);
    if (rc != 0) {
        return -1;
    }
    rc = glue_emit_index_eff_addr_base_elf_c(arena, elf_ctx, ix_ref, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    ko = pipeline_expr_kind_ord_at(arena, idx_ref);
    if (ko == 0) {
        iv = pipeline_expr_int_val_at(arena, idx_ref);
        if (esz != 0 && iv != 0) {
            off = iv * esz;
            rc = backend_enc_add_imm_to_rax_arch(elf_ctx, off, ta);
            if (rc != 0) {
                return -1;
            }
        }
        return 0;
    }
    rc = backend_enc_push_rax_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, idx_ref, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_pop_rax_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    return glue_emit_index_rax_plus_rbx_scaled_elf_c(elf_ctx, esz, ta);
}
