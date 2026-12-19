/*
 * s391: Darwin tip pipeline_asm_emit_binop_bitwise_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x pipeline_asm_emit_binop_bitwise_elf_c.
 * Same-TU s295 G.7 redefine of pipeline_asm_emit_expr_elf_c rewrote the
 * left-assoc call onto pipeline_asm_emit_expr_elf_c__s295_loser_*. That
 * loser rec never emits a nested binop, so (a | b) | c is c | c and
 * (a ^ b) ^ c is c ^ c.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s386-s390.
 * s409: p.a | p.b makes commutative return -1 with the code buffer
 * unchanged. Emit each field the same way as the slow path, then or
 * or xor. Scalar or and xor still use the commutative hit.
 * Do not retwin s391 or s408.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t pipeline_asm_cmp_expr_lit_i32_at(void *arena, int32_t expr_ref, int32_t *out_imm);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern void glue_binop_var_slot_cache_invalidate_rbx(void);
extern void glue_binop_var_slot_cache_invalidate_rax(void);
extern void glue_binop_var_slot_cache_clear(void);
extern int32_t backend_enc_mov_imm32_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t backend_enc_xor_rbx_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_or_rbx_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t glue_expr_emit_may_clobber_rbx_elf_c(void *arena, int32_t expr_ref);
extern void glue_asm73_left_assoc_spill_rbx_before_var_load_elf_c(void *arena, void *ctx,
                                                                 int32_t right_ref, int32_t ta,
                                                                 void *elf_ctx);
extern int32_t glue_try_binop_load_operand_elf_c(void *arena, void *elf_ctx, int32_t expr_ref,
                                                void *ctx, int32_t ta, int32_t to_rbx);
extern int32_t glue_try_binop_commutative_rax_rbx_elf_c(void *arena, void *elf_ctx,
                                                       int32_t left_ref, int32_t right_ref,
                                                       void *ctx, int32_t ta);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rax_arch(void *elf_ctx, int32_t ta);

static int32_t binop_bitwise_apply(void *elf_ctx, int32_t ta, int32_t is_xor) {
    if (is_xor != 0) {
        return backend_enc_xor_rbx_rax_arch(elf_ctx, ta);
    }
    return backend_enc_or_rbx_rax_arch(elf_ctx, ta);
}

int32_t pipeline_asm_emit_binop_bitwise_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                             int32_t right_ref, void *ctx, int32_t ta,
                                             int32_t is_xor) {
    int32_t lit_slot[1];
    int32_t lit_imm;
    int32_t lit_ok;
    int32_t vr;

    lit_slot[0] = 0;
    lit_ok = pipeline_asm_cmp_expr_lit_i32_at(arena, left_ref, &lit_slot[0]);
    lit_imm = lit_slot[0];
    if (lit_ok != 0) {
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rbx();
        if (backend_enc_mov_imm32_to_rbx_arch(elf_ctx, lit_imm, ta) != 0) {
            return -1;
        }
        if (binop_bitwise_apply(elf_ctx, ta, is_xor) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    lit_ok = pipeline_asm_cmp_expr_lit_i32_at(arena, right_ref, &lit_slot[0]);
    lit_imm = lit_slot[0];
    if (lit_ok != 0) {
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rbx();
        if (backend_enc_mov_imm32_to_rbx_arch(elf_ctx, lit_imm, ta) != 0) {
            return -1;
        }
        if (binop_bitwise_apply(elf_ctx, ta, is_xor) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, right_ref) == 3 &&
        (glue_expr_emit_may_clobber_rbx_elf_c(arena, left_ref) != 0)) {
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        glue_binop_var_slot_cache_invalidate_rbx();
        glue_asm73_left_assoc_spill_rbx_before_var_load_elf_c(arena, ctx, right_ref, ta, elf_ctx);
        if (glue_try_binop_load_operand_elf_c(arena, elf_ctx, right_ref, ctx, ta, 1) != 0) {
            return -1;
        }
        if (binop_bitwise_apply(elf_ctx, ta, is_xor) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    vr = glue_try_binop_commutative_rax_rbx_elf_c(arena, elf_ctx, left_ref, right_ref, ctx, ta);
    if (vr == 0) {
        if (binop_bitwise_apply(elf_ctx, ta, is_xor) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    /* Fields are not a var/var load. Commutative returns -1 and emits nothing. */
    if (vr == -1) {
        glue_binop_var_slot_cache_clear();
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_pop_rax_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (binop_bitwise_apply(elf_ctx, ta, is_xor) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_clear();
        return 0;
    }
    glue_binop_var_slot_cache_clear();
    if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
        return -1;
    }
    if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
        return -1;
    }
    if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
        return -1;
    }
    if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
        return -1;
    }
    if (backend_enc_pop_rax_arch(elf_ctx, ta) != 0) {
        return -1;
    }
    if (binop_bitwise_apply(elf_ctx, ta, is_xor) != 0) {
        return -1;
    }
    glue_binop_var_slot_cache_clear();
    return 0;
}
