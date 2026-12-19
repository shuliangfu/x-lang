/*
 * s394: Darwin tip pipeline_asm_emit_binop_shift_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x
 * pipeline_asm_emit_binop_shift_elf_c.
 * (a << b) << (c << d) makes glue_try return -2 (both sides are binops).
 * The fallback emit of each shift was rewritten onto
 * pipeline_asm_emit_expr_elf_c__s295_loser_*. The loser emits nothing,
 * so shlshl(1, 2, 1, 2) is one lsl of d and prints NO.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s392 or s393. Do not edit the .x.
 * The from_x.c seed uses pipeline_asm_expr_lit_i32_at_c. Do not wire it.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_binop_operand_is_64bit_elf_c(void *arena, void *ctx, int32_t left_ref,
                                                 int32_t right_ref);
extern int32_t glue_binop_operand_is_unsigned_elf_c(void *arena, void *ctx, int32_t left_ref,
                                                   int32_t right_ref);
extern int32_t pipeline_asm_cmp_expr_lit_i32_at(void *arena, int32_t expr_ref, int32_t *out_imm);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern void glue_binop_var_slot_cache_invalidate_rbx(void);
extern int32_t backend_enc_mov_imm32_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t glue_try_binop_left_rax_right_rbx_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                                      int32_t right_ref, void *ctx, int32_t ta);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rax_arch(void *elf_ctx, int32_t ta);
extern void glue_binop_var_slot_cache_clear(void);
extern int32_t backend_enc_mov_rbx_to_ecx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_shl_cl_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_shl_cl_eax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_shr_cl_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_shr_cl_eax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_sar_cl_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_sar_cl_eax_arch(void *elf_ctx, int32_t ta);

int32_t pipeline_asm_emit_binop_shift_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                           int32_t right_ref, void *ctx, int32_t ta, int32_t op) {
    int32_t lit_slot[1];
    int32_t lit_ok_w149;
    int32_t lit_imm;
    int32_t vr;
    int32_t is_64bit;
    int32_t is_unsigned;

    lit_slot[0] = 0;
    lit_ok_w149 = 0;
    (void)lit_ok_w149;
    is_64bit = glue_binop_operand_is_64bit_elf_c(arena, ctx, left_ref, right_ref);
    is_unsigned = glue_binop_operand_is_unsigned_elf_c(arena, ctx, left_ref, right_ref);
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, right_ref, &lit_slot[0]) != 0) {
        lit_imm = lit_slot[0];
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rbx();
        if (backend_enc_mov_imm32_to_rbx_arch(elf_ctx, lit_imm, ta) != 0) {
            return -1;
        }
    } else {
        vr = glue_try_binop_left_rax_right_rbx_elf_c(arena, elf_ctx, left_ref, right_ref, ctx, ta);
        if (vr == -1) {
            return -1;
        }
        if (vr == -2) {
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
        }
    }
    glue_binop_var_slot_cache_clear();
    if (backend_enc_mov_rbx_to_ecx_arch(elf_ctx, ta) != 0) {
        return -1;
    }
    if (op == 0) {
        if (is_64bit != 0) {
            return backend_enc_shl_cl_rax_arch(elf_ctx, ta);
        }
        return backend_enc_shl_cl_eax_arch(elf_ctx, ta);
    }
    if (is_unsigned != 0) {
        if (is_64bit != 0) {
            return backend_enc_shr_cl_rax_arch(elf_ctx, ta);
        }
        return backend_enc_shr_cl_eax_arch(elf_ctx, ta);
    }
    if (is_64bit != 0) {
        return backend_enc_sar_cl_rax_arch(elf_ctx, ta);
    }
    return backend_enc_sar_cl_eax_arch(elf_ctx, ta);
}
