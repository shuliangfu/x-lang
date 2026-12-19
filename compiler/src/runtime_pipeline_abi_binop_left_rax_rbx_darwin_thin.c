/*
 * s389: Darwin tip glue_try_binop_left_rax_right_rbx_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x
 * glue_try_binop_left_rax_right_rbx_elf_c.
 * (a / b) / c loads the VAR divisor, then this try emits the left binop.
 * Same-TU s295 G.7 redefine rewrote that emit onto
 * pipeline_asm_emit_expr_elf_c__s295_loser_*. The loser emits nothing and
 * returns 0, so the idiv is one sdiv of c and div3(168, 2, 2) prints NO.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s386, s387, or s388. Do not edit the .x.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_try_binop_load_operand_elf_c(void *arena, void *elf_ctx, int32_t expr_ref,
                                                void *ctx, int32_t ta, int32_t to_rbx);
extern int32_t glue_binop_operand_index_addr_clobbers_rbx_elf_c(void *arena, int32_t expr_ref);
extern int32_t glue_binop_preserve_rbx_for_index_elf_c(void *elf_ctx, int32_t ta);
extern int32_t glue_binop_restore_rbx_after_index_elf_c(void *elf_ctx, int32_t ta);
extern int32_t glue_expr_emit_may_clobber_rbx_elf_c(void *arena, int32_t expr_ref);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t glue_binop_preserve_rax_for_rbx_load_elf_c(void *elf_ctx, int32_t ta, void *ctx);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t glue_binop_restore_rax_after_rbx_load_elf_c(void *elf_ctx, int32_t ta);

int32_t glue_try_binop_left_rax_right_rbx_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                               int32_t right_ref, void *ctx, int32_t ta) {
    int32_t r;

    r = 0;
    if (arena == 0 || elf_ctx == 0 || ctx == 0) {
        return -2;
    }
    r = glue_try_binop_load_operand_elf_c(arena, elf_ctx, right_ref, ctx, ta, 1);
    if (r == 0) {
        int32_t save_rbx;

        save_rbx = glue_binop_operand_index_addr_clobbers_rbx_elf_c(arena, left_ref);
        if (save_rbx != 0 && glue_binop_preserve_rbx_for_index_elf_c(elf_ctx, ta) != 0) {
            return -1;
        }
        r = glue_try_binop_load_operand_elf_c(arena, elf_ctx, left_ref, ctx, ta, 0);
        if (save_rbx != 0 && glue_binop_restore_rbx_after_index_elf_c(elf_ctx, ta) != 0) {
            return -1;
        }
        if (r != -2) {
            return r;
        }
        {
            int32_t save_rbx_emit;

            save_rbx_emit = glue_expr_emit_may_clobber_rbx_elf_c(arena, left_ref);
            if (save_rbx_emit != 0 && glue_binop_preserve_rbx_for_index_elf_c(elf_ctx, ta) != 0) {
                return -1;
            }
            if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
                return -1;
            }
            if (save_rbx_emit != 0 && glue_binop_restore_rbx_after_index_elf_c(elf_ctx, ta) != 0) {
                return -1;
            }
        }
        return 0;
    } else if (r == -1) {
        return -1;
    }
    r = glue_try_binop_load_operand_elf_c(arena, elf_ctx, left_ref, ctx, ta, 0);
    if (r == 0) {
        int32_t save_rbx;

        save_rbx = glue_binop_operand_index_addr_clobbers_rbx_elf_c(arena, right_ref);
        if (save_rbx != 0 && glue_binop_preserve_rbx_for_index_elf_c(elf_ctx, ta) != 0) {
            return -1;
        }
        r = glue_try_binop_load_operand_elf_c(arena, elf_ctx, right_ref, ctx, ta, 1);
        if (save_rbx != 0 && glue_binop_restore_rbx_after_index_elf_c(elf_ctx, ta) != 0) {
            return -1;
        }
        if (r != -2) {
            return r;
        }
        if (glue_binop_preserve_rax_for_rbx_load_elf_c(elf_ctx, ta, ctx) != 0) {
            return -1;
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (glue_binop_restore_rax_after_rbx_load_elf_c(elf_ctx, ta) != 0) {
            return -1;
        }
        return 0;
    }
    if (r == -1) {
        return -1;
    }
    r = glue_try_binop_load_operand_elf_c(arena, elf_ctx, right_ref, ctx, ta, 1);
    if (r == 0) {
        int32_t save_rbx_emit;

        save_rbx_emit = glue_expr_emit_may_clobber_rbx_elf_c(arena, left_ref);
        if (save_rbx_emit != 0 && glue_binop_preserve_rbx_for_index_elf_c(elf_ctx, ta) != 0) {
            return -1;
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        if (save_rbx_emit != 0 && glue_binop_restore_rbx_after_index_elf_c(elf_ctx, ta) != 0) {
            return -1;
        }
        return 0;
    }
    if (r == -1) {
        return -1;
    }
    return -2;
}
