/*
 * s387: Darwin tip pipeline_asm_emit_binop_sub_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x pipeline_asm_emit_binop_sub_elf_c.
 * Same-TU s295 G.7 redefine of pipeline_asm_emit_expr_elf_c rewrote the
 * left emit onto pipeline_asm_emit_expr_elf_c__s295_loser_*. That loser
 * rec never emits a nested binop, so (a - b) - c becomes c - c.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s386 or s368-s385. Do not edit the .x.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_try_emit_mixed_f32_f64_arith_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                      int32_t left_ref, int32_t right_ref,
                                                      int32_t ta, int32_t op_kind);
extern int32_t glue_try_emit_ptr_arith_scaled_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                   int32_t left_ref, int32_t right_ref,
                                                   int32_t ta, int32_t is_sub);
extern int32_t pipeline_asm_cmp_expr_lit_i32_at(void *arena, int32_t expr_ref, int32_t *out_imm);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern void glue_binop_var_slot_cache_invalidate_rbx(void);
extern void glue_binop_var_slot_cache_invalidate_rax(void);
extern int32_t backend_enc_mov_imm32_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t glue_emit_binop_sub_rbx_minus_rax_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                      int32_t left_ref, int32_t right_ref,
                                                      int32_t ta);
extern int32_t glue_emit_binop_sub_rax_minus_rbx_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                      int32_t left_ref, int32_t right_ref,
                                                      int32_t ta);
extern int32_t glue_var_expr_stack_off_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t backend_enc_load_rbp_to_rbx_arch(void *elf_ctx, int32_t off, int32_t ta);
extern int32_t backend_enc_load_rbp_to_rax_arch(void *elf_ctx, int32_t off, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rbx_arch(void *elf_ctx, int32_t ta);

int32_t pipeline_asm_emit_binop_sub_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                         int32_t right_ref, void *ctx, int32_t ta) {
    int32_t lit_slot[1];
    int32_t lit_imm;
    int32_t mixed_rc;
    int32_t ptr_rc;
    int32_t loff;
    int32_t roff;

    lit_slot[0] = 0;
    mixed_rc = glue_try_emit_mixed_f32_f64_arith_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta, 5);
    if (mixed_rc == 0) {
        return 0;
    }
    if (mixed_rc == -1) {
        return -1;
    }
    ptr_rc = glue_try_emit_ptr_arith_scaled_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta, 1);
    if (ptr_rc == 0) {
        return 0;
    }
    if (ptr_rc == -1) {
        return -1;
    }
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, left_ref, &lit_slot[0]) != 0) {
        lit_imm = lit_slot[0];
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rbx();
        if (backend_enc_mov_imm32_to_rbx_arch(elf_ctx, lit_imm, ta) != 0) {
            return -1;
        }
        return glue_emit_binop_sub_rbx_minus_rax_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
    }
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, right_ref, &lit_slot[0]) != 0) {
        lit_imm = lit_slot[0];
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rbx();
        if (backend_enc_mov_imm32_to_rbx_arch(elf_ctx, lit_imm, ta) != 0) {
            return -1;
        }
        return glue_emit_binop_sub_rax_minus_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
    }
    loff = glue_var_expr_stack_off_elf_c(arena, ctx, left_ref);
    roff = glue_var_expr_stack_off_elf_c(arena, ctx, right_ref);
    if (loff >= 0 && roff >= 0) {
        if (backend_enc_load_rbp_to_rbx_arch(elf_ctx, loff, ta) != 0) {
            return -1;
        }
        if (backend_enc_load_rbp_to_rax_arch(elf_ctx, roff, ta) != 0) {
            return -1;
        }
        return glue_emit_binop_sub_rbx_minus_rax_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
    }
    if (loff >= 0) {
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        glue_binop_var_slot_cache_invalidate_rbx();
        if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_load_rbp_to_rax_arch(elf_ctx, loff, ta) != 0) {
            return -1;
        }
        return glue_emit_binop_sub_rax_minus_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
    }
    if (roff >= 0) {
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_load_rbp_to_rax_arch(elf_ctx, roff, ta) != 0) {
            return -1;
        }
        return glue_emit_binop_sub_rbx_minus_rax_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
    }
    if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
        return -1;
    }
    if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
        return -1;
    }
    if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
        return -1;
    }
    if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
        return -1;
    }
    return glue_emit_binop_sub_rbx_minus_rax_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
}
