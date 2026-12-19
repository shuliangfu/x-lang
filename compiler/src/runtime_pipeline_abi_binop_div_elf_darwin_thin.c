/*
 * s393: Darwin tip pipeline_asm_emit_binop_div_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x
 * pipeline_asm_emit_binop_div_elf_c.
 * (a / b) / (c / d) makes glue_try return -2 (both sides are binops).
 * The fallback emit of each quotient was rewritten onto
 * pipeline_asm_emit_expr_elf_c__s295_loser_*. The loser emits nothing,
 * so divdiv(168, 2, 84, 4) is one sdiv of d and prints NO.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s389 or s392. Do not edit the .x.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_try_emit_mixed_f32_f64_arith_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                      int32_t left_ref, int32_t right_ref,
                                                      int32_t ta, int32_t op_kind);
extern int32_t glue_binop_operand_is_scalar_f64_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t glue_try_binop_left_rax_right_rbx_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                                      int32_t right_ref, void *ctx, int32_t ta);
extern int32_t backend_enc_divsd_rax_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t glue_binop_operand_is_scalar_f32_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t backend_enc_divss_rax_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t glue_binop_operand_is_unsigned_elf_c(void *arena, void *ctx, int32_t left_ref,
                                                   int32_t right_ref);
extern int32_t pipeline_asm_cmp_expr_lit_i32_at(void *arena, int32_t expr_ref, int32_t *out_imm);
extern int32_t pipeline_asm_emit_panic_int_div_zero_elf_c(void *elf_ctx, int32_t ta);
extern void glue_binop_var_slot_cache_invalidate_rbx(void);
extern int32_t backend_enc_mov_imm32_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t backend_enc_div_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_idiv_rbx_arch(void *elf_ctx, int32_t ta);
extern void glue_binop_var_slot_cache_invalidate_rax(void);
extern int32_t pipeline_asm_emit_divisor_zero_check_rbx_elf_c(void *elf_ctx, void *ctx, int32_t ta);

static int32_t binop_div_finish(void *elf_ctx, int32_t ta, int32_t is_unsigned) {
    if (is_unsigned != 0) {
        if (backend_enc_div_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
    } else {
        if (backend_enc_idiv_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
    }
    glue_binop_var_slot_cache_invalidate_rax();
    glue_binop_var_slot_cache_invalidate_rbx();
    return 0;
}

int32_t pipeline_asm_emit_binop_div_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                         int32_t right_ref, void *ctx, int32_t ta) {
    int32_t lit_slot[1];
    int32_t lit_ok_w149;
    int32_t lit_imm;
    int32_t vr;
    int32_t is_unsigned;
    int32_t mixed_rc;

    lit_slot[0] = 0;
    lit_ok_w149 = 0;
    (void)lit_ok_w149;
    mixed_rc = glue_try_emit_mixed_f32_f64_arith_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta, 7);
    if (mixed_rc == 0) {
        return 0;
    }
    if (mixed_rc == -1) {
        return -1;
    }
    if ((ta == 0 || ta == 1) &&
        glue_binop_operand_is_scalar_f64_elf_c(arena, ctx, left_ref) != 0 &&
        glue_binop_operand_is_scalar_f64_elf_c(arena, ctx, right_ref) != 0) {
        vr = glue_try_binop_left_rax_right_rbx_elf_c(arena, elf_ctx, left_ref, right_ref, ctx, ta);
        if (vr == -1) {
            return -1;
        }
        if (vr == 0) {
            return backend_enc_divsd_rax_rbx_arch(elf_ctx, ta);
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
        if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_pop_rax_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        return backend_enc_divsd_rax_rbx_arch(elf_ctx, ta);
    }
    if ((ta == 0 || ta == 1) &&
        glue_binop_operand_is_scalar_f32_elf_c(arena, ctx, left_ref) != 0 &&
        glue_binop_operand_is_scalar_f32_elf_c(arena, ctx, right_ref) != 0) {
        vr = glue_try_binop_left_rax_right_rbx_elf_c(arena, elf_ctx, left_ref, right_ref, ctx, ta);
        if (vr == -1) {
            return -1;
        }
        if (vr == 0) {
            return backend_enc_divss_rax_rbx_arch(elf_ctx, ta);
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
        if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_pop_rax_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        return backend_enc_divss_rax_rbx_arch(elf_ctx, ta);
    }
    is_unsigned = glue_binop_operand_is_unsigned_elf_c(arena, ctx, left_ref, right_ref);
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, right_ref, &lit_slot[0]) != 0) {
        lit_imm = lit_slot[0];
        if (lit_imm == 0) {
            return pipeline_asm_emit_panic_int_div_zero_elf_c(elf_ctx, ta);
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rbx();
        if (backend_enc_mov_imm32_to_rbx_arch(elf_ctx, lit_imm, ta) != 0) {
            return -1;
        }
        return binop_div_finish(elf_ctx, ta, is_unsigned);
    }
    vr = glue_try_binop_left_rax_right_rbx_elf_c(arena, elf_ctx, left_ref, right_ref, ctx, ta);
    if (vr == -1) {
        return -1;
    }
    if (vr == 0) {
        if (pipeline_asm_emit_divisor_zero_check_rbx_elf_c(elf_ctx, ctx, ta) != 0) {
            return -1;
        }
        return binop_div_finish(elf_ctx, ta, is_unsigned);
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
    if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
        return -1;
    }
    if (pipeline_asm_emit_divisor_zero_check_rbx_elf_c(elf_ctx, ctx, ta) != 0) {
        return -1;
    }
    if (backend_enc_pop_rax_arch(elf_ctx, ta) != 0) {
        return -1;
    }
    return binop_div_finish(elf_ctx, ta, is_unsigned);
}
