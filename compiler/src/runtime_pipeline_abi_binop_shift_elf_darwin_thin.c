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
 * s469: (xs[3]/xs[0]) << (xs[2]/xs[1]) makes glue_try return -2.
 * The fallback pushes the left quotient, then the right quotient's
 * index does sub sp, #0x20 and leaves it. The pop reads the struct
 * and lsl shifts that. Add those 32 bytes back before the pop.
 * Scalar (a<<b)<< (c<<d) does not move sp. Do not swap the amount.
 * s486: a right child that is a sub of two index-divs is not one-level.
 * The one-level test returns 0. When this emit is shl (op 0) and the
 * shared hole count of that right child is one, add the same 32 once
 * before the pop. Do not add 64.
 * s487: signed shr of that same right child is asr and misses the
 * one-level test too. Add the same 32 once for shr and sar when the
 * hole count is one. Do not add 64. Do not edit the .x.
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
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_field_access_base_ref(void *arena, int32_t fa_ref);
extern int32_t pipeline_expr_index_base_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_left_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_right_ref_at(void *arena, int32_t expr_ref);
extern int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref);

/* FIELD whose base is CALL or METHOD. VAR fields stay on the old path. */
static int32_t s461_field_of_call(void *arena, int32_t expr_ref) {
    int32_t base;
    int32_t base_kind;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 44) {
        return 0;
    }
    base = pipeline_expr_field_access_base_ref(arena, expr_ref);
    if (base <= 0) {
        return 0;
    }
    base_kind = pipeline_expr_kind_ord_at(arena, base);
    if (base_kind == 48) {
        return 1;
    }
    if (base_kind == 49) {
        return 1;
    }
    return 0;
}

/* INDEX whose base is FIELD of CALL/METHOD. That emit uses sub sp. */
static int32_t s463_index_of_call_field(void *arena, int32_t expr_ref) {
    int32_t base;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 47) {
        return 0;
    }
    base = pipeline_expr_index_base_ref(arena, expr_ref);
    if (base <= 0) {
        return 0;
    }
    return s461_field_of_call(arena, base);
}

/* PLATFORM: MACOS|DARWIN — a call-field index subtracts 32 and the
 * binop that emits it does not put those bytes back. Scalar binops do not. */
static int32_t s469_emit_drops_32(void *arena, int32_t expr_ref) {
    int32_t ko;
    int32_t child_l;
    int32_t child_r;

    if (s463_index_of_call_field(arena, expr_ref) != 0) {
        return 1;
    }
    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    if (!((ko >= 4 && ko <= 21) || (ko >= 28 && ko <= 38))) {
        return 0;
    }
    child_l = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    child_r = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, child_l) != 0) {
        return 1;
    }
    if (s463_index_of_call_field(arena, child_r) != 0) {
        return 1;
    }
    return 0;
}

int32_t pipeline_asm_emit_binop_shift_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                           int32_t right_ref, void *ctx, int32_t ta, int32_t op) {
    int32_t lit_slot[1];
    int32_t lit_ok_w149;
    int32_t lit_imm;
    int32_t vr;
    int32_t is_64bit;
    int32_t is_unsigned;
    int32_t drops;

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
            /* Right side left one 32-byte hole on top of the pushed left
             * value. The one-level test sees an index or a div of indexes.
             * s486 sees a sub of those divs on shl. s487 sees the same
             * sub on shr and sar. Add 32 once. Two holes stay for a later probe. */
            drops = 0;
            if (s469_emit_drops_32(arena, right_ref) != 0) {
                drops = 1;
            }
            if (s476_index_expr_hole_units_c(arena, right_ref) == 1) {
                drops = 1;
            }
            if (drops != 0) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta) != 0) {
                    return -1;
                }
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
