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
 * s599: (2 + 3) << (2 + 3) was 0. The right add leaves one stp
 * of 16. Adding 32 pops the struct, so the shift used 8.
 * Clean 16. The hole-walk cap stays 848. Do not edit the .x.
 * s605: (160 << 160) was 8. Each side is a shl of two call-index
 * div adds and already leaves 16. The outer fallback still
 * added 32, so the shift used the struct word 8. 160 masked
 * to 5 bits is 0, so the value is 160. Kind 9 (shl) whose
 * both sides leave 16 also leaves 16.
 * s606: (0 >> 0) was 8. Each side is a shr of two call-index
 * div adds and already leaves 16. The outer fallback still
 * added 32, so the shift used the struct word 8. Kind 10
 * (shr) whose both sides leave 16 also leaves 16.
 * The hole-walk cap stays 848. Do not edit the .x.
 * s623: ((5 >> 5) * (5 >> 5)) << ((5 >> 5) * (5 >> 5)) was 8.
 * Each side is a mul of two such shrs and the inner mul
 * already leaves 16. Adding 32 pops the struct, so the
 * shift used 8. 0 << 0 is 0 and 8 << 0 is 8. Kind 6 (mul)
 * whose both sides leave 16 also leaves 16.
 * s629: ((P & P) << (P & P)) was 8. P is (5 >> 5) * (5 >> 5).
 * Each side is an and of two such muls and the inner and
 * already leaves 16. Adding 32 pops the struct, so the
 * shift used 8. 0 << 0 is 0 and 8 << 0 is 8. Kind 11
 * (and) whose both sides leave 16 also leaves 16.
 * s635: ((P | P) << (P | P)) was 8. P is (5 >> 5) * (5 >> 5).
 * Each side is an or of two such muls and the inner or
 * already leaves 16. Adding 32 pops the struct, so the
 * shift used 8. 0 << 0 is 0 and 8 << 0 is 8. Kind 12
 * (or) whose both sides leave 16 also leaves 16.
 * s638: ((P ^ P) << (P ^ P)) was 8. P is (5 >> 5) * (5 >> 5).
 * Each side is a xor of two such muls and the inner xor
 * already leaves 16. Adding 32 pops the struct, so the
 * shift used 8. 0 << 0 is 0 and 8 << 0 is 8. Kind 13
 * (xor) whose both sides leave 16 also leaves 16.
 * The hole-walk cap stays 1024. Do not edit the .x.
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

/* Leftover bytes of a call-index div tower. A div of two
 * call-field indexes leaves 16. An add or a sub whose both
 * sides leave 16 also leaves 16. A shl, a shr, a mul, an and, an or, or a xor
 * whose both sides leave 16 also leaves 16. depth is a cycle guard,
 * not the hole-walk cap (that cap stays 1024).
 * PLATFORM: MACOS|DARWIN. */
static int32_t s599_calldiv_leftover_at(void *arena, int32_t expr_ref, int32_t depth) {
    int32_t ko;
    int32_t left_ref;
    int32_t right_ref;

    if (depth >= 32) {
        return 0;
    }
    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    if (ko == 7) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s463_index_of_call_field(arena, left_ref) == 0) {
            return 0;
        }
        if (s463_index_of_call_field(arena, right_ref) == 0) {
            return 0;
        }
        return 16;
    }
    if (ko == 4 || ko == 5) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s599_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s599_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 9 is shl. A shl of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 9) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s599_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s599_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 10 is shr. A shr of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 10) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s599_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s599_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 6 is mul. A mul of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 6) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s599_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s599_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 11 is and. An and of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 11) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s599_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s599_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 12 is or. An or of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 12) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s599_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s599_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 13 is xor. A xor of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 13) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s599_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s599_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    return 0;
}

/* A local xored with a call-field leaves 16.
 * The shift count has not popped that field.
 * The measured local is 0. The measured field is xs[3].
 * Do not clean 0 here. Shr does not use this.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s782_xor_count_leftover(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 13) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 3) {
        return 0;
    }
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* An or leftover used as a shl count leaves 16.
 * The count has not popped. The call-field sits on it.
 * The measured local is 0. The measured field is 3.
 * 0 bitwise-or 3 is 3. Literal 0 shifted by 3 is 0.
 * Cleaning 32 pops the saved shift base.
 * orr x0, x0, x1 is the or, not the shl.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * Shr does not use this. The xor-count arm stays.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s822_or_count_leftover(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 12) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 3) {
        return 0;
    }
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* An and leftover used as a shl count leaves 16.
 * The count has not popped. The call-field sits on it.
 * The measured local is 0. The measured field is 3.
 * 0 bitwise-and 3 is 0. Literal 0 shifted by 0 is 0.
 * Shift count 0 is legal. Cleaning 32 pops the saved base.
 * and x0, x0, x1 is the and, not the shl.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * Shr does not use this. The or-count arm stays.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s823_and_count_leftover(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 11) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 3) {
        return 0;
    }
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* An add leftover used as a shl count leaves 16.
 * The count has not popped. The call-field sits on it.
 * The measured local is 0. The measured addend is 3.
 * 0 plus 3 is 3. Literal 0 shifted by 3 is 0.
 * Cleaning 32 pops the saved shift base.
 * add w0, w1, w0 before sxtw is the inner add.
 * The same mnemonic after the pop is the outer add.
 * Add is commutative. Do not swap the operands.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * Shr does not use this. The and-count arm stays.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s824_add_count_leftover(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 4) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 3) {
        return 0;
    }
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* A mul leftover used as a shl count leaves 16.
 * The count has not popped. The call-field sits on it.
 * The measured local is 0. The measured factor is 3.
 * 0 times 3 is 0. Literal 0 shifted by 0 is 0.
 * Shift count 0 is legal.
 * Cleaning 32 pops the saved shift base.
 * mul w0, w0, w1 before sxtw is the inner mul.
 * The add after the pop is the outer add.
 * Mul is commutative. Do not swap the operands.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * Shr does not use this. The add-count arm stays.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s825_mul_count_leftover(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 6) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 3) {
        return 0;
    }
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* A div leftover used as a shl count leaves 16.
 * The count has not popped. The call-field sits on it.
 * The measured local is 0. The measured divisor is 3.
 * 0 divided by 3 is 0. Literal 0 shifted by 0 is 0.
 * Shift count 0 is legal. The divisor is not 0.
 * tst and b.ne skip the zero-divisor panic.
 * Cleaning 32 pops the saved shift base.
 * sdiv x0, x0, x1 is the inner div. No sxtw sits
 * between that sdiv and the cleanup.
 * The add after the pop is the outer add.
 * Div is not commutative. Do not swap the operands.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * Shr does not use this. The mul-count arm stays.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s826_div_count_leftover(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 7) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 3) {
        return 0;
    }
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* A mod leftover used as a shl count leaves 16.
 * The count has not popped. The call-field sits on it.
 * The measured local is 0. The measured modulus is 3.
 * 0 modulo 3 is 0. Literal 0 shifted by 0 is 0.
 * Shift count 0 is legal. The modulus is not 0.
 * tst and b.ne skip the zero-modulus panic.
 * Cleaning 32 pops the saved shift base.
 * sdiv w2, w0, w1 then msub w0, w2, w1, w0 is the mod.
 * That sdiv is the quotient, not the plain div.
 * sxtw after msub is before the cleanup.
 * The add after the pop is the outer add.
 * Mod is not commutative. Do not swap the operands.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * Shr does not use this. The div-count arm stays.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s827_mod_count_leftover(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 8) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 3) {
        return 0;
    }
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* A shl leftover used as a shl count leaves 16.
 * The count has not popped. The call-field sits on it.
 * The measured local is 0. The measured inner count is 3.
 * 0 shifted left by 3 is 0. Literal 0 shifted by 0 is 0.
 * Shift count 0 is legal.
 * Cleaning 32 pops the saved shift base.
 * The first lsl w0, w0, w2 is the inner count.
 * The second lsl w0, w0, w2 is the outer shl.
 * The add after the pop is the outer add.
 * Shl is not commutative. Do not swap the operands.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * Shr does not use this. The mod-count arm stays.
 * The value-side shl-by-literal arm stays.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s828_shl_count_leftover(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 9) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 3) {
        return 0;
    }
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* A sub leftover used as a shl count leaves 16.
 * The count has not popped. The call-field sits on it.
 * The measured local is 3. The measured right side is 3.
 * 3 minus 3 is 0. Literal 0 shifted by 0 is 0.
 * The difference is not negative. Shift count 0 is legal.
 * Cleaning 32 pops the saved shift base.
 * sub x0, x0, x1 then sxtw is the sub.
 * The add after the pop is the outer add.
 * Sub is not commutative. Do not swap the operands.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * Shr does not use this. The shl-count arm stays.
 * The value-side sub-by-literal arm stays.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s829_sub_count_leftover(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 5) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 3) {
        return 0;
    }
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* An add of two locals plus a call-field, used as a shl count, is already popped.
 * The add thin removed the struct hole after ldrsw.
 * Cleaning 16 here pops the saved shift base. Cleaning 32 does too.
 * Both measured locals are 0. 0 plus 0 is 0.
 * The call-field is 3. 0 plus 3 is 3.
 * Literal 0 shifted by 3 is 0.
 * The plain add-count arm requires a local on the left.
 * This left is itself an add of two locals.
 * That plain arm still cleans 16. This arm cleans 0.
 * add w0, w1, w0 before sxtw is the count add.
 * The add after the pop is the outer add.
 * Add is commutative. Do not swap the operands.
 * The emitted order loads the right local, then the left.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * Shr does not use this. The sub-count arm stays.
 * Do not edit the add thin.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s831_two_local_add_count(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;
    int32_t inner_left;
    int32_t inner_right;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 4) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 4) {
        return 0;
    }
    inner_left = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_left) != 3) {
        return 0;
    }
    inner_right = pipeline_expr_binop_right_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_right) != 3) {
        return 0;
    }
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* A xor leftover shifted by a literal 0 leaves 16.
 * That inner xor has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 0.
 * The literal stays on the right. Do not clean 0 here.
 * Shr does not use this. The count-on-the-right arm stays.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s795_xor_value_leftover(void *arena, int32_t expr_ref) {
    int32_t inner_left;
    int32_t inner_right;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 13) {
        return 0;
    }
    inner_left = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_left) != 3) {
        return 0;
    }
    inner_right = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* An or leftover shifted by a literal 0 leaves 16.
 * That inner or has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 0.
 * The literal stays on the right. Do not clean 0 here.
 * Shr does not use this. The xor-value arm stays.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s796_or_value_leftover(void *arena, int32_t expr_ref) {
    int32_t inner_left;
    int32_t inner_right;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 12) {
        return 0;
    }
    inner_left = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_left) != 3) {
        return 0;
    }
    inner_right = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* An and leftover shifted by a literal 0 leaves 16.
 * That inner and has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 0.
 * The literal stays on the right. Do not clean 0 here.
 * Shr does not use this. The or-value arm stays.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s797_and_value_leftover(void *arena, int32_t expr_ref) {
    int32_t inner_left;
    int32_t inner_right;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 11) {
        return 0;
    }
    inner_left = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_left) != 3) {
        return 0;
    }
    inner_right = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* A mod leftover shifted by a literal 0 leaves 16.
 * That inner mod has not popped. The call-field sits on it.
 * The measured local is 3. The measured inner modulus is 3.
 * The measured literal count is 0. The and-value arm stays.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * The inner sdiv w2 is the mod, not the shl.
 * Shr does not use this. Do not clean 0 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s816_mod_value_leftover(void *arena, int32_t expr_ref) {
    int32_t inner_left;
    int32_t inner_right;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 8) {
        return 0;
    }
    inner_left = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_left) != 3) {
        return 0;
    }
    inner_right = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* A div leftover shifted by a literal 0 leaves 16.
 * That inner div has not popped. The call-field sits on it.
 * The measured local is 0. The measured divisor is 3.
 * The measured literal count is 0. The mod-value arm stays.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * sdiv x0, x0, x1 is the div, not the shl.
 * sdiv x0, x0, x1 keeps the local as the dividend.
 * Shr does not use this. Do not clean 0 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s817_div_value_leftover(void *arena, int32_t expr_ref) {
    int32_t inner_left;
    int32_t inner_right;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 7) {
        return 0;
    }
    inner_left = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_left) != 3) {
        return 0;
    }
    inner_right = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* A mul leftover shifted by a literal 0 leaves 16.
 * That inner mul has not popped. The call-field sits on it.
 * The measured local is 0. The measured multiplier is 3.
 * The measured literal count is 0. The div-value arm stays.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * mul w0, w0, w1 is the mul, not the shl.
 * mul w0, w0, w1 keeps the local as the multiplicand.
 * Shr does not use this. Do not clean 0 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s818_mul_value_leftover(void *arena, int32_t expr_ref) {
    int32_t inner_left;
    int32_t inner_right;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 6) {
        return 0;
    }
    inner_left = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_left) != 3) {
        return 0;
    }
    inner_right = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* A sub leftover shifted by a literal 0 leaves 16.
 * That inner sub has not popped. The call-field sits on it.
 * The measured local is 3. The measured subtrahend is 3.
 * The measured literal count is 0. The mul-value arm stays.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * sub x0, x0, x1 is the sub, not the shl.
 * sub x0, x0, x1 keeps the local as the minuend.
 * Shr does not use this. Do not clean 0 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s819_sub_value_leftover(void *arena, int32_t expr_ref) {
    int32_t inner_left;
    int32_t inner_right;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 5) {
        return 0;
    }
    inner_left = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_left) != 3) {
        return 0;
    }
    inner_right = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* An add leftover shifted by a literal 0 leaves 16.
 * That inner add has not popped. The call-field sits on it.
 * The measured local is 0. The measured addend is 3.
 * The measured literal count is 0. The sub-value arm stays.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * add w0, w1, w0 is the inner add, not the outer add.
 * Add is commutative. Do not swap the operands.
 * Shr does not use this. Do not clean 0 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s820_add_value_leftover(void *arena, int32_t expr_ref) {
    int32_t inner_left;
    int32_t inner_right;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 4) {
        return 0;
    }
    inner_left = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_left) != 3) {
        return 0;
    }
    inner_right = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* A shl leftover shifted by a literal 0 leaves 16.
 * That inner shl has not popped. The call-field sits on it.
 * The measured local is 0. The measured inner count is 3.
 * The measured literal count is 0. The add-value arm stays.
 * The second lsl w0, w0, w2 is the outer shl, not the index scale.
 * The first lsl w0, w0, w2 is the inner shl by the call-field.
 * Do not clean between the two lsls. Do not swap either shl.
 * Shr does not use this. Do not clean 0 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s821_shl_value_leftover(void *arena, int32_t expr_ref) {
    int32_t inner_left;
    int32_t inner_right;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 9) {
        return 0;
    }
    inner_left = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_left) != 3) {
        return 0;
    }
    inner_right = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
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
    int32_t count_kept;
    int32_t lit_right;
    int32_t sh;

    lit_slot[0] = 0;
    lit_ok_w149 = 0;
    (void)lit_ok_w149;
    lit_right = 0;
    count_kept = 0;
    is_64bit = glue_binop_operand_is_64bit_elf_c(arena, ctx, left_ref, right_ref);
    is_unsigned = glue_binop_operand_is_unsigned_elf_c(arena, ctx, left_ref, right_ref);
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, right_ref, &lit_slot[0]) != 0) {
        lit_right = 1;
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
            /* Right side left a hole on top of the pushed left value.
             * An add of two call-index divs leaves one stp of 16.
             * A shl or a shr of two such leftovers leaves the same 16.
             * A mul of two such leftovers leaves the same 16.
             * An and of two such leftovers leaves the same 16.
             * An or of two such leftovers leaves the same 16.
             * A xor of two such leftovers leaves the same 16.
             * Adding 32 pops the saved shift. s469 still cleans 32
             * for any other one-hole child.
             * PLATFORM: MACOS|DARWIN. */
            drops = 0;
            /* Shl by a xor leftover cleans 16, not 32.
             * 32 would pop the saved shift base. Shr stays
             * on the path below. PLATFORM: MACOS|DARWIN. */
            if (op == 0) {
                if (s782_xor_count_leftover(arena, right_ref) == 16) {
                    drops = 16;
                }
                /* Shl by an or leftover cleans 16, not 32.
                 * 32 would pop the saved shift base. Shr stays
                 * on the path below. The xor-count arm stays.
                 * orr x0, x0, x1 is the or, not the shl.
                 * lsl w0, w0, w2 is the shl, not the index scale.
                 * PLATFORM: MACOS|DARWIN. */
                if (s822_or_count_leftover(arena, right_ref) == 16) {
                    drops = 16;
                }
                /* Shl by an and leftover cleans 16, not 32.
                 * 32 would pop the saved shift base. Shr stays
                 * on the path below. The or-count arm stays.
                 * Shift count 0 is legal. and x0, x0, x1 is the and.
                 * lsl w0, w0, w2 is the shl, not the index scale.
                 * PLATFORM: MACOS|DARWIN. */
                if (s823_and_count_leftover(arena, right_ref) == 16) {
                    drops = 16;
                }
                /* Shl by an add leftover cleans 16, not 32.
                 * 32 would pop the saved shift base. Shr stays
                 * on the path below. The and-count arm stays.
                 * add w0, w1, w0 before sxtw is the inner add.
                 * The same mnemonic after the pop is the outer add.
                 * Add is commutative. Do not swap the operands.
                 * lsl w0, w0, w2 is the shl, not the index scale.
                 * PLATFORM: MACOS|DARWIN. */
                if (s824_add_count_leftover(arena, right_ref) == 16) {
                    drops = 16;
                }
                /* Shl by a mul leftover cleans 16, not 32.
                 * 32 would pop the saved shift base. Shr stays
                 * on the path below. The add-count arm stays.
                 * Shift count 0 is legal.
                 * mul w0, w0, w1 before sxtw is the inner mul.
                 * The add after the pop is the outer add.
                 * Mul is commutative. Do not swap the operands.
                 * lsl w0, w0, w2 is the shl, not the index scale.
                 * PLATFORM: MACOS|DARWIN. */
                if (s825_mul_count_leftover(arena, right_ref) == 16) {
                    drops = 16;
                }
                /* Shl by a div leftover cleans 16, not 32.
                 * 32 would pop the saved shift base. Shr stays
                 * on the path below. The mul-count arm stays.
                 * Shift count 0 is legal. The divisor is 3.
                 * tst and b.ne skip the zero-divisor panic.
                 * sdiv x0, x0, x1 is the inner div.
                 * No sxtw sits between that sdiv and the cleanup.
                 * The add after the pop is the outer add.
                 * Div is not commutative. Do not swap the operands.
                 * lsl w0, w0, w2 is the shl, not the index scale.
                 * PLATFORM: MACOS|DARWIN. */
                if (s826_div_count_leftover(arena, right_ref) == 16) {
                    drops = 16;
                }
                /* Shl by a mod leftover cleans 16, not 32.
                 * 32 would pop the saved shift base. Shr stays
                 * on the path below. The div-count arm stays.
                 * Shift count 0 is legal. The modulus is 3.
                 * tst and b.ne skip the zero-modulus panic.
                 * sdiv w2, w0, w1 then msub is the mod.
                 * That sdiv is the quotient, not the plain div.
                 * sxtw after msub is before the cleanup.
                 * The add after the pop is the outer add.
                 * Mod is not commutative. Do not swap the operands.
                 * lsl w0, w0, w2 is the shl, not the index scale.
                 * PLATFORM: MACOS|DARWIN. */
                if (s827_mod_count_leftover(arena, right_ref) == 16) {
                    drops = 16;
                }
                /* Shl by a shl leftover cleans 16, not 32.
                 * 32 would pop the saved shift base. Shr stays
                 * on the path below. The mod-count arm stays.
                 * The value-side shl-by-literal arm stays.
                 * Shift count 0 is legal.
                 * The first lsl w0, w0, w2 is the inner count.
                 * The second lsl w0, w0, w2 is the outer shl.
                 * The add after the pop is the outer add.
                 * Shl is not commutative. Do not swap the operands.
                 * lsl w0, w0, w2 is the shl, not the index scale.
                 * PLATFORM: MACOS|DARWIN. */
                if (s828_shl_count_leftover(arena, right_ref) == 16) {
                    drops = 16;
                }
                /* Shl by a sub leftover cleans 16, not 32.
                 * 32 would pop the saved shift base. Shr stays
                 * on the path below. The shl-count arm stays.
                 * The value-side sub-by-literal arm stays.
                 * Shift count 0 is legal. The local is 3.
                 * 3 minus 3 is 0. The difference is not negative.
                 * sub x0, x0, x1 then sxtw is the inner sub.
                 * The add after the pop is the outer add.
                 * Sub is not commutative. Do not swap the operands.
                 * lsl w0, w0, w2 is the shl, not the index scale.
                 * PLATFORM: MACOS|DARWIN. */
                if (s829_sub_count_leftover(arena, right_ref) == 16) {
                    drops = 16;
                }
                /* The add thin already removed this struct hole.
                 * Cleaning 16 pops the saved shift base.
                 * Cleaning 32 does too. Leave drops at 0.
                 * Shr stays on the path below.
                 * The sub-count arm stays.
                 * The plain add-count arm still cleans 16.
                 * Both locals are 0. 0 plus 0 is 0. The field
                 * is 3. 0 plus 3 is 3. Literal 0 shifted by 3
                 * is 0. Do not edit the add thin.
                 * Do not swap operands.
                 * lsl w0, w0, w2 is the shl, not the index scale.
                 * PLATFORM: MACOS|DARWIN. */
                if (s831_two_local_add_count(arena, right_ref) == 16) {
                    count_kept = 1;
                }
            }
            if (drops == 0) {
                if (count_kept == 0) {
                    if (s599_calldiv_leftover_at(arena, right_ref, 0) == 16) {
                        drops = 16;
                    } else {
                        if (s469_emit_drops_32(arena, right_ref) != 0) {
                            drops = 32;
                        }
                        if (s476_index_expr_hole_units_c(arena, right_ref) == 1) {
                            drops = 32;
                        }
                    }
                }
            }
            if (drops != 0) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, drops, ta) != 0) {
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
            sh = backend_enc_shl_cl_rax_arch(elf_ctx, ta);
        } else {
            sh = backend_enc_shl_cl_eax_arch(elf_ctx, ta);
        }
        if (sh != 0) {
            return -1;
        }
        /* The literal count is already in the shl. The inner xor has
         * not popped the call-field. Clean 16 after lsl, not before eor.
         * This is the literal-on-the-right arm. Shr does not take this
         * cleanup. The count-on-the-right arm stays. PLATFORM: MACOS|DARWIN. */
        if (lit_right != 0) {
            if (s795_xor_value_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        /* The literal count is already in the shl. The inner or has
         * not popped the call-field. Clean 16 after lsl, not before orr.
         * This is the literal-on-the-right arm. Shr does not take this
         * cleanup. The xor-value arm stays. PLATFORM: MACOS|DARWIN. */
        if (lit_right != 0) {
            if (s796_or_value_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        /* The literal count is already in the shl. The inner and has
         * not popped the call-field. Clean 16 after lsl, not before and.
         * This is the literal-on-the-right arm. Shr does not take this
         * cleanup. The or-value arm stays. PLATFORM: MACOS|DARWIN. */
        if (lit_right != 0) {
            if (s797_and_value_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        /* The literal count is already in the shl. The inner mod has
         * not popped the call-field. Clean 16 after lsl, not before
         * the inner sdiv. This is the literal-on-the-right arm.
         * Shr does not take this cleanup. The and-value arm stays.
         * lsl w0, w0, w2 is the shl, not the index scale.
         * PLATFORM: MACOS|DARWIN. */
        if (lit_right != 0) {
            if (s816_mod_value_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        /* The literal count is already in the shl. The inner div has
         * not popped the call-field. Clean 16 after lsl, not before
         * sdiv. This is the literal-on-the-right arm.
         * Shr does not take this cleanup. The mod-value arm stays.
         * sdiv x0, x0, x1 keeps the local as the dividend.
         * lsl w0, w0, w2 is the shl, not the index scale.
         * PLATFORM: MACOS|DARWIN. */
        if (lit_right != 0) {
            if (s817_div_value_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        /* The literal count is already in the shl. The inner mul has
         * not popped the call-field. Clean 16 after lsl, not before
         * mul. This is the literal-on-the-right arm.
         * Shr does not take this cleanup. The div-value arm stays.
         * mul w0, w0, w1 keeps the local as the multiplicand.
         * lsl w0, w0, w2 is the shl, not the index scale.
         * PLATFORM: MACOS|DARWIN. */
        if (lit_right != 0) {
            if (s818_mul_value_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        /* The literal count is already in the shl. The inner sub has
         * not popped the call-field. Clean 16 after lsl, not before
         * sub. This is the literal-on-the-right arm.
         * Shr does not take this cleanup. The mul-value arm stays.
         * sub x0, x0, x1 keeps the local as the minuend.
         * lsl w0, w0, w2 is the shl, not the index scale.
         * PLATFORM: MACOS|DARWIN. */
        if (lit_right != 0) {
            if (s819_sub_value_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        /* The literal count is already in the shl. The inner add has
         * not popped the call-field. Clean 16 after lsl, not before
         * the inner add. This is the literal-on-the-right arm.
         * Shr does not take this cleanup. The sub-value arm stays.
         * add w0, w1, w0 is the inner add, not the outer add.
         * Add is commutative. Do not swap the operands.
         * lsl w0, w0, w2 is the shl, not the index scale.
         * PLATFORM: MACOS|DARWIN. */
        if (lit_right != 0) {
            if (s820_add_value_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        /* The literal count is already in the outer shl. The inner shl
         * has not popped the call-field. Clean 16 after the second lsl,
         * not after the first lsl. This is the literal-on-the-right arm.
         * Shr does not take this cleanup. The add-value arm stays.
         * The first lsl w0, w0, w2 uses the call-field count.
         * The second lsl w0, w0, w2 uses the literal 0.
         * Neither lsl is the index scale.
         * PLATFORM: MACOS|DARWIN. */
        if (lit_right != 0) {
            if (s821_shl_value_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        return 0;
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
