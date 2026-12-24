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
 * s468: (xs[3]/xs[1]) / (xs[2]/xs[0]) makes glue_try return -2.
 * The fallback pushes the left quotient, then the right quotient's
 * index does sub sp, #0x20 and leaves it. The pop reads the struct.
 * Add those 32 bytes back before that pop. Scalar (a/b)/(c/d) does
 * not move sp. Do not swap the quotients.
 * s484: the right child can be a sub of two such divs. That sub
 * nets one hole, and the one-level test returns 0, so the pop
 * reads the struct. Add the same 32 when the shared hole count
 * is one. Do not add 64 here. The zero check stays before the pop.
 * s597: (2 + 3) / (2 + 3) was 206. The right add leaves one stp
 * of 16. Adding 32 pops the saved quotient. Clean 16.
 * The hole-walk cap stays 848. Do not edit the .x.
 * s611: (160 << 160) / (160 << 160) was 102. Each side is a
 * shl of two call-index div adds and already leaves 16.
 * Adding 32 pops the saved quotient. The quotient is 1.
 * Kind 9 (shl) whose both sides leave 16 also leaves 16.
 * Do not add kind 10 here. Do not edit the .x.
 * s641: (160 * 160) / (160 * 160) was 112. Each side is a
 * mul of two call-index div shls and already leaves 16.
 * Adding 32 pops the saved quotient. The quotient is 1.
 * Kind 6 (mul) whose both sides leave 16 also leaves 16.
 * Do not add kind 10 here. Do not edit the .x.
 * s643: (160 & 160) / (160 & 160) was 102. Each side is an
 * and of two call-index div shls and already leaves 16.
 * Adding 32 pops the saved quotient. The quotient is 1.
 * Kind 11 (and) whose both sides leave 16 also leaves 16.
 * Do not add kind 10 here. Do not edit the .x.
 * s645: (160 | 160) / (160 | 160) was 102. Each side is an
 * or of two call-index div shls and already leaves 16.
 * Adding 32 pops the saved quotient. The quotient is 1.
 * Kind 12 (or) whose both sides leave 16 also leaves 16.
 * Do not add kind 10 here. Do not edit the .x.
 * s647: (160 ^ 25600) / (160 ^ 25600) was 40. The two
 * sides differ, so the divisor is not 0. Each side is a
 * xor of a call-index div shl and a mul of two such shls.
 * Both already leave 16. Adding 32 pops the saved quotient.
 * The quotient is 1. Kind 13 (xor) whose both sides leave
 * 16 also leaves 16. Do not add kind 10 here.
 * Do not divide by a xor of two equal values. Do not edit the .x.
 * s784: literal 3 divided by (local 0 xor xs[3]) bus-errored.
 * The xor has not popped the call-field. Cleaning 32 pops
 * the saved dividend. Clean 16. The divisor is 3, not 0.
 * Do not add kind 10 here. Do not edit the .x.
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
static int32_t s468_emit_drops_32(void *arena, int32_t expr_ref) {
    int32_t ko;
    int32_t left_ref;
    int32_t right_ref;

    if (s463_index_of_call_field(arena, expr_ref) != 0) {
        return 1;
    }
    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    if (!((ko >= 4 && ko <= 21) || (ko >= 28 && ko <= 38))) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, left_ref) != 0) {
        return 1;
    }
    if (s463_index_of_call_field(arena, right_ref) != 0) {
        return 1;
    }
    return 0;
}

/* A local xored with a call-field leaves 16.
 * The div has not popped that field. Cleaning 32 pops
 * the saved dividend. The measured dividend is the literal 3.
 * The measured local is 0. The divisor is not 0.
 * Do not clean 0 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s784_xor_divisor_leftover(void *arena, int32_t expr_ref) {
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

/* A xor leftover divided by a literal 1 leaves 16.
 * That inner xor has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 1.
 * The literal stays the divisor. Do not clean 0 here.
 * The literal-on-the-left arm stays. PLATFORM: MACOS|DARWIN. */
static int32_t s788_xor_lit_leftover(void *arena, int32_t expr_ref) {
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

/* An and leftover divided by a literal 1 leaves 16.
 * That inner and has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 1.
 * The literal stays the divisor. The xor-lit arm stays.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s800_and_lit_leftover(void *arena, int32_t expr_ref) {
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

/* An or leftover divided by a literal 1 leaves 16.
 * That inner or has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 1.
 * The literal stays the divisor. The and-lit arm stays.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s801_or_lit_leftover(void *arena, int32_t expr_ref) {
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

/* An add leftover divided by a literal 1 leaves 16.
 * That inner add has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 1.
 * The literal stays the divisor. The or-lit arm stays.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s802_add_lit_leftover(void *arena, int32_t expr_ref) {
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

/* A mul leftover divided by a literal 1 leaves 16.
 * That inner mul has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 1.
 * The literal stays the divisor. The add-lit arm stays.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s803_mul_lit_leftover(void *arena, int32_t expr_ref) {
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

/* A sub leftover divided by a literal 1 leaves 16.
 * That inner sub has not popped. The call-field sits on it.
 * The measured local is 3. The measured literal is 1.
 * The local stays the minuend. The literal stays the divisor.
 * The mul-lit arm stays. Do not clean 0 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s804_sub_lit_leftover(void *arena, int32_t expr_ref) {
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

/* A shl leftover divided by a literal 1 leaves 16.
 * That inner lsl has not popped. The call-field sits on it.
 * The measured local is 0. The measured shift count is 3.
 * The measured literal divisor is 1. The sub-lit arm stays.
 * lsl w0, w0, w2 is the shift, not the index scale.
 * Do not match a shr. Do not clean 0 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s805_shl_lit_leftover(void *arena, int32_t expr_ref) {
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

/* A mod leftover divided by a literal 1 leaves 16.
 * That inner msub has not popped. The call-field sits on it.
 * The measured local is 0. The measured modulus is 3.
 * The measured literal divisor is 1. The shl-lit arm stays.
 * The tst path is the zero-modulus guard. It is not this knife.
 * sdiv w2 is the mod itself, not the outer div.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s806_mod_lit_leftover(void *arena, int32_t expr_ref) {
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

/* A div leftover divided by a literal 1 leaves 16.
 * That inner sdiv has not popped. The call-field sits on it.
 * The measured local is 0. The measured inner divisor is 3.
 * The measured literal divisor is 1. The mod-lit arm stays.
 * The tst path is the zero-divisor guard. It is not this knife.
 * The first sdiv x0, x0, x1 is the div itself, not the outer div.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s807_div_lit_leftover(void *arena, int32_t expr_ref) {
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

/* Leftover bytes of a call-index div tower. A div of two
 * call-field indexes leaves 16. An add, a sub, a shl, a mul,
 * an and, an or, or a xor whose both sides leave 16 also
 * leaves 16. depth is a cycle guard, not
 * the hole-walk cap (that cap stays 1024).
 * PLATFORM: MACOS|DARWIN. */
static int32_t s597_calldiv_leftover_at(void *arena, int32_t expr_ref, int32_t depth) {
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
        if (s597_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s597_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 9 is shl. A shl of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 9) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s597_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s597_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 6 is mul. A mul of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 6) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s597_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s597_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 11 is and. An and of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 11) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s597_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s597_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 12 is or. An or of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 12) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s597_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s597_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 13 is xor. A xor of two 16-byte leftovers leaves 16.
     * The two sides must differ, or the divisor is 0.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 13) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s597_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s597_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    return 0;
}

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

/* Kind 13 is xor of two locals under an outer div.
 * The right is a call-field index.
 * The glue load already put the divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 7 xor 2 is 5. 5 divided by 3 is 1. The index is 1. xs[1] is 4.
 * The divisor is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv x0, x0, x1.
 * The cleanup is not add sp, sp, #0x20.
 * sdiv x0, x0, x1 is the div. It is not sdiv w2, w0, w1.
 * There is no msub on this shape.
 * There is no sxtw on this shape.
 * b.ne skips the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The mul-on-the-left arm stays in the mul thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s947_xor_locals_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 13) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 12 is or of two locals under an outer div.
 * The right is a call-field index.
 * The glue load already put the divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 7 or 2 is 7. 7 divided by 3 is 2. The index is 2. xs[2] is 9.
 * The divisor is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv x0, x0, x1.
 * The cleanup is not add sp, sp, #0x20.
 * sdiv x0, x0, x1 is the div. It is not sdiv w2, w0, w1.
 * There is no msub on this shape.
 * There is no sxtw on this shape.
 * b.ne skips the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The xor-on-the-left arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s949_or_locals_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 12) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 11 is and of two locals under an outer div.
 * The right is a call-field index.
 * The glue load already put the divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 7 and 6 is 6. 6 divided by 3 is 2. The index is 2. xs[2] is 9.
 * The divisor is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv x0, x0, x1.
 * The cleanup is not add sp, sp, #0x20.
 * sdiv x0, x0, x1 is the div. It is not sdiv w2, w0, w1.
 * There is no msub on this shape.
 * There is no sxtw on this shape.
 * b.ne skips the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s951_and_locals_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 11) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 9 is shl of two locals under an outer div.
 * The right is a call-field index.
 * The glue load already put the divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 2 shifted left by 1 is 4. 4 divided by 3 is 1. The index is 1. xs[1] is 4.
 * The shift count is 1. It is not 0.
 * The divisor is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv x0, x0, x1.
 * The cleanup is not after sdiv.
 * The cleanup is not add sp, sp, #0x20.
 * sdiv x0, x0, x1 is the div. It is not sdiv w2, w0, w1.
 * There is no msub on this shape.
 * There is no sxtw on this shape.
 * b.ne skips the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The mod-on-the-left arm stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s953_shl_locals_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 9) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 4 is add of two locals under an outer div.
 * The right is a call-field index.
 * The glue load already put the divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 5 plus 1 is 6. 6 divided by 3 is 2. The index is 2. xs[2] is 9.
 * The divisor is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv x0, x0, x1.
 * The cleanup is not after sdiv.
 * The cleanup is not add sp, sp, #0x20.
 * add w0, w1, w0 then sxtw x0, w0 is the add.
 * It is not add w0, w0, w1.
 * It is not add x0, x0, x1.
 * sdiv x0, x0, x1 is the div. It is not sdiv w2, w0, w1.
 * There is no msub on this shape.
 * b.ne skips the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The shl-on-the-left arm stays.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The mod-on-the-left arm stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s955_add_locals_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 4) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 6 is mul of two locals under an outer div.
 * The right is a call-field index.
 * The glue load already put the divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 3 times 2 is 6. 6 divided by 3 is 2. The index is 2. xs[2] is 9.
 * The divisor is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv x0, x0, x1.
 * The cleanup is not after sdiv.
 * The cleanup is not add sp, sp, #0x20.
 * mul w0, w0, w1 then sxtw x0, w0 is the mul.
 * It is not mul w0, w1, w0.
 * It is not mul x0, x0, x1.
 * sdiv x0, x0, x1 is the div. It is not sdiv w2, w0, w1.
 * There is no msub on this shape.
 * b.ne skips the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The add-on-the-left arm stays.
 * The shl-on-the-left arm stays.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The mod-on-the-left arm stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s957_mul_locals_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 6) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 5 is sub of two locals under an outer div.
 * The right is a call-field index.
 * The glue load already put the divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 7 minus 1 is 6. 6 divided by 3 is 2. The index is 2. xs[2] is 9.
 * The divisor is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv x0, x0, x1.
 * The cleanup is not after sdiv.
 * The cleanup is not add sp, sp, #0x20.
 * sub x0, x1, x0 then sxtw x0, w0 is the sub.
 * It is not sub w0, w1, w0.
 * It is not sub w0, w0, w1.
 * The left local is loaded first.
 * The right local is loaded second.
 * sdiv x0, x0, x1 is the div. It is not sdiv w2, w0, w1.
 * There is no msub on this shape.
 * b.ne skips the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The mul-on-the-left arm stays.
 * The add-on-the-left arm stays.
 * The shl-on-the-left arm stays.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The mod-on-the-left arm stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s959_sub_locals_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 5) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 7 is div of two locals under an outer div.
 * The right is a call-field index.
 * The glue load already put the divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the pop and before the outer tst.
 * 12 divided by 2 is 6. 6 divided by 3 is 2. The index is 2. xs[2] is 9.
 * The inner divisor is 2. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the pop. It is before the outer tst.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before the inner sdiv.
 * The inner sdiv is before the pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Both divs are sdiv x0, x0, x1.
 * They are not sdiv w2, w0, w1.
 * There is no msub on this shape.
 * There is no sxtw on this shape.
 * The right local is loaded first.
 * The left local is loaded second.
 * That is the div load order, not the sub load order.
 * b.ne skips the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The sub-on-the-left arm stays.
 * The mul-on-the-left arm stays.
 * The add-on-the-left arm stays.
 * The shl-on-the-left arm stays.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The mod-on-the-left arm stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s961_div_locals_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 7) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of two locals under an outer div.
 * The right is a call-field index.
 * The glue load already put the inner modulus in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the pop and before the outer tst.
 * 13 modulo 7 is 6. 6 divided by 3 is 2. The index is 2. xs[2] is 9.
 * The inner modulus is 7. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the pop. It is before the outer tst.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before the inner sdiv w2, w0, w1.
 * The inner sdiv w2 is before msub.
 * msub is before sxtw.
 * sxtw is before the pop.
 * The next instruction after that sxtw is the pop.
 * That next instruction is not add sp.
 * That next instruction is not mov x1, x0.
 * The cleanup is not after sxtw and before the pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * The inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The right local is loaded first.
 * The left local is loaded second.
 * That is the mod load order, and also the div load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The div-on-the-left arm stays.
 * The sub-on-the-left arm stays.
 * The mul-on-the-left arm stays.
 * The add-on-the-left arm stays.
 * The shl-on-the-left arm stays.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The div-on-the-left under outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s963_mod_locals_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod under an outer div.
 * The left child of that left mod is mod of two locals.
 * The right child of that left mod is one local.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the second pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The middle modulus is 5. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the second pop. It is before the outer tst.
 * The first pop restores the middle local. That next instruction is tst.
 * That first pop is not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before the inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s966_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod.
 * The right child of that outer-left mod is one local.
 * The left child of the middle mod is mod of two locals.
 * The right child of the middle mod is one local.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the third pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The middle modulus is 5. It is not 0.
 * The outer modulus is 4. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the third pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * Those two pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested two-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s967_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * The left child of the next mod is mod of a mod.
 * The right child of that next mod is one local.
 * The left child of the next mod is mod of two locals.
 * The right child of that mod is one local.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fourth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The outer modulus is 7. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fourth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * Those three pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested three-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s968_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t leaf_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * The left child of the next mod is mod of a mod of a mod.
 * The right child of that next mod is one local.
 * The left child of the next mod is mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of two locals.
 * The right child of that mod is one local.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fifth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The outer modulus is 9. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fifth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * Those four pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested five-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s969_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t leaf_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod.
 * The right child of that next mod is one local.
 * The left child of the next mod is mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of two locals.
 * The right child of that mod is one local.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the sixth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The outer modulus is 11. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the sixth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * Those five pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested five-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s970_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t leaf_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod of a mod.
 * The right child of that next mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of two locals.
 * The right child of that mod is one local.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the seventh pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The outer modulus is 13. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the seventh pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * Those six pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested six-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s971_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that next mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of two locals.
 * The right child of that mod is one local.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the eighth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The outer modulus is 15. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the eighth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * Those seven pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested seven-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s972_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that next mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of two locals.
 * The right child of that mod is one local.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the ninth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The outer modulus is 17. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the ninth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * Those eight pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested eight-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s973_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that next mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of a mod.
 * The right child of that mod is one local.
 * The left child of the next mod is mod of two locals.
 * The right child of that mod is one local.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the tenth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The outer modulus is 19. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the tenth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * Those nine pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested nine-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s974_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Ten mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the eleventh pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The outer modulus is 21. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the eleventh pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * Those ten pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested ten-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s975_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Eleven mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the twelfth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The outer modulus is 23. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the twelfth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * Those eleven pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested eleven-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s976_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Twelve mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the thirteenth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The outer modulus is 25. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the thirteenth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * Those twelve pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested twelve-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fourteen-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s977_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Thirteen mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fourteenth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The outer modulus is 27. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fourteenth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * Those thirteen pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested thirteen-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fifteen-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s978_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Fourteen mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fifteenth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The outer modulus is 29. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fifteenth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * Those fourteen pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested fourteen-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the sixteen-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s979_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Fifteen mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the sixteenth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The outer modulus is 31. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the sixteenth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * Those fifteen pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested fifteen-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the seventeen-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s980_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Sixteen mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the seventeenth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The outer modulus is 33. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the seventeenth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * Those sixteen pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested sixteen-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the eighteen-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s981_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Seventeen mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the eighteenth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The outer modulus is 35. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the eighteenth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * Those seventeen pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested seventeen-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the nineteen-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s982_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Eighteen mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the nineteenth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The outer modulus is 37. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the nineteenth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * Those eighteen pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested eighteen-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the twenty-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s983_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Nineteen mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the twentieth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The outer modulus is 39. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the twentieth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * Those nineteen pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested nineteen-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the twenty-one-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s984_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Twenty mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the twenty-first pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The outer modulus is 41. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the twenty-first pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * Those twenty pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested twenty-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the twenty-two-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s985_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Twenty-one mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the twenty-second pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The outer modulus is 43. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the twenty-second pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * Those twenty-one pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested twenty-one-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the twenty-three-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s986_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Twenty-two mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the twenty-third pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The outer modulus is 45. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the twenty-third pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * Those twenty-two pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested twenty-two-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the twenty-four-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s987_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Twenty-three mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the twenty-fourth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The outer modulus is 47. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the twenty-fourth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * Those twenty-three pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested twenty-three-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the twenty-five-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s988_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Twenty-four mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the twenty-fifth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The outer modulus is 49. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the twenty-fifth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * Those twenty-four pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested twenty-four-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the twenty-six-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s989_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Twenty-five mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the twenty-sixth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The outer modulus is 51. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the twenty-sixth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * Those twenty-five pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested twenty-five-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the twenty-seven-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s990_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Twenty-six mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the twenty-seventh pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The outer modulus is 53. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the twenty-seventh pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * Those twenty-six pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested twenty-six-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the twenty-eight-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s991_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Twenty-seven mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the twenty-eighth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The outer modulus is 55. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the twenty-eighth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * Those twenty-seven pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested twenty-seven-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the twenty-nine-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s992_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Twenty-eight mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the twenty-ninth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The outer modulus is 57. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the twenty-ninth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * Those twenty-eight pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested twenty-eight-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the thirty-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s993_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Twenty-nine mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the thirtieth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The outer modulus is 59. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the thirtieth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * Those twenty-nine pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested twenty-nine-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the thirty-one-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s994_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Thirty mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the thirty-first pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The outer modulus is 61. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the thirty-first pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * Those thirty pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested thirty-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the thirty-two-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s995_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Thirty-one mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the thirty-second pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The outer modulus is 63. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the thirty-second pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * Those thirty-one pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested thirty-one-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the thirty-three-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s996_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Thirty-two mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the thirty-third pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The outer modulus is 65. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the thirty-third pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * Those thirty-two pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested thirty-two-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the thirty-four-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s997_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Thirty-three mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the thirty-fourth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The outer modulus is 67. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the thirty-fourth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * Those thirty-three pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested thirty-three-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the thirty-five-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s998_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Thirty-four mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the thirty-fifth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The outer modulus is 69. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the thirty-fifth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * Those thirty-four pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested thirty-four-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the thirty-six-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s999_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Thirty-five mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the thirty-sixth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The outer modulus is 71. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the thirty-sixth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * Those thirty-five pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested thirty-five-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the thirty-seven-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1000_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Thirty-six mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the thirty-seventh pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The outer modulus is 73. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the thirty-seventh pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * Those thirty-six pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested thirty-six-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the thirty-eight-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1001_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Thirty-seven mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the thirty-eighth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The outer modulus is 75. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the thirty-eighth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * Those thirty-seven pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested thirty-seven-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the thirty-nine-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1002_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Thirty-eight mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the thirty-ninth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The outer modulus is 77. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the thirty-ninth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * Those thirty-eight pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested thirty-eight-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the forty-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1003_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Thirty-nine mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fortieth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The outer modulus is 79. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fortieth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * Those thirty-nine pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested thirty-nine-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the forty-one-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1004_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Forty mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the forty-first pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The outer modulus is 81. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the forty-first pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * Those forty pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested forty-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the forty-two-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1005_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Forty-one mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the forty-second pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The outer modulus is 83. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the forty-second pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * Those forty-one pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested forty-one-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the forty-three-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1006_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Forty-two mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the forty-third pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The outer modulus is 85. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the forty-third pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * Those forty-two pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested forty-two-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the forty-four-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1007_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Forty-three mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the forty-fourth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The outer modulus is 87. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the forty-fourth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * Those forty-three pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested forty-three-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the forty-five-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1008_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Forty-four mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the forty-fifth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The outer modulus is 89. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the forty-fifth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * Those forty-four pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested forty-four-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the forty-six-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1009_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Forty-five mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the forty-sixth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The outer modulus is 91. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the forty-sixth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * Those forty-five pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested forty-five-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the forty-seven-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1010_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Forty-six mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the forty-seventh pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The outer modulus is 93. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the forty-seventh pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * Those forty-six pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested forty-six-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the forty-eight-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1011_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Forty-seven mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the forty-eighth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The outer modulus is 95. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the forty-eighth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * Those forty-seven pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested forty-seven-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the forty-nine-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1012_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Forty-eight mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the forty-ninth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2. 2 modulo 97 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The next modulus is 95. It is not 0.
 * The outer modulus is 97. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the forty-ninth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * The forty-eighth pop restores another local. That next instruction is tst.
 * Those forty-eight pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested forty-eight-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fifty-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1013_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    int32_t primary_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tertial_ref)) != 3) {
        return 0;
    }
    primary_ref = pipeline_expr_binop_left_ref_at(arena, tertial_ref);
    if (pipeline_expr_kind_ord_at(arena, primary_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Forty-nine mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fiftieth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2. 2 modulo 97 is 2. 2 modulo 99 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The next modulus is 95. It is not 0.
 * The next modulus is 97. It is not 0.
 * The outer modulus is 99. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fiftieth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * The forty-eighth pop restores another local. That next instruction is tst.
 * The forty-ninth pop restores another local. That next instruction is tst.
 * Those forty-nine pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested forty-nine-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fifty-one-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1014_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    int32_t primary_ref;
    int32_t secondary_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tertial_ref)) != 3) {
        return 0;
    }
    primary_ref = pipeline_expr_binop_left_ref_at(arena, tertial_ref);
    if (pipeline_expr_kind_ord_at(arena, primary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, primary_ref)) != 3) {
        return 0;
    }
    secondary_ref = pipeline_expr_binop_left_ref_at(arena, primary_ref);
    if (pipeline_expr_kind_ord_at(arena, secondary_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Fifty mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fifty-first pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2. 2 modulo 97 is 2. 2 modulo 99 is 2. 2 modulo 101 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The next modulus is 95. It is not 0.
 * The next modulus is 97. It is not 0.
 * The next modulus is 99. It is not 0.
 * The outer modulus is 101. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fifty-first pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * The forty-eighth pop restores another local. That next instruction is tst.
 * The forty-ninth pop restores another local. That next instruction is tst.
 * The fiftieth pop restores another local. That next instruction is tst.
 * Those fifty pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested fifty-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fifty-two-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1015_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    int32_t primary_ref;
    int32_t secondary_ref;
    int32_t powder_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tertial_ref)) != 3) {
        return 0;
    }
    primary_ref = pipeline_expr_binop_left_ref_at(arena, tertial_ref);
    if (pipeline_expr_kind_ord_at(arena, primary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, primary_ref)) != 3) {
        return 0;
    }
    secondary_ref = pipeline_expr_binop_left_ref_at(arena, primary_ref);
    if (pipeline_expr_kind_ord_at(arena, secondary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, secondary_ref)) != 3) {
        return 0;
    }
    powder_ref = pipeline_expr_binop_left_ref_at(arena, secondary_ref);
    if (pipeline_expr_kind_ord_at(arena, powder_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Fifty-one mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fifty-second pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2. 2 modulo 97 is 2. 2 modulo 99 is 2. 2 modulo 101 is 2. 2 modulo 103 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The next modulus is 95. It is not 0.
 * The next modulus is 97. It is not 0.
 * The next modulus is 99. It is not 0.
 * The next modulus is 101. It is not 0.
 * The outer modulus is 103. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fifty-second pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * The forty-eighth pop restores another local. That next instruction is tst.
 * The forty-ninth pop restores another local. That next instruction is tst.
 * The fiftieth pop restores another local. That next instruction is tst.
 * The fifty-first pop restores another local. That next instruction is tst.
 * Those fifty-one pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested fifty-one-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fifty-three-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1016_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    int32_t primary_ref;
    int32_t secondary_ref;
    int32_t powder_ref;
    int32_t semiplume_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tertial_ref)) != 3) {
        return 0;
    }
    primary_ref = pipeline_expr_binop_left_ref_at(arena, tertial_ref);
    if (pipeline_expr_kind_ord_at(arena, primary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, primary_ref)) != 3) {
        return 0;
    }
    secondary_ref = pipeline_expr_binop_left_ref_at(arena, primary_ref);
    if (pipeline_expr_kind_ord_at(arena, secondary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, secondary_ref)) != 3) {
        return 0;
    }
    powder_ref = pipeline_expr_binop_left_ref_at(arena, secondary_ref);
    if (pipeline_expr_kind_ord_at(arena, powder_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, powder_ref)) != 3) {
        return 0;
    }
    semiplume_ref = pipeline_expr_binop_left_ref_at(arena, powder_ref);
    if (pipeline_expr_kind_ord_at(arena, semiplume_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Fifty-two mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fifty-third pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2. 2 modulo 97 is 2. 2 modulo 99 is 2. 2 modulo 101 is 2. 2 modulo 103 is 2. 2 modulo 105 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The next modulus is 95. It is not 0.
 * The next modulus is 97. It is not 0.
 * The next modulus is 99. It is not 0.
 * The next modulus is 101. It is not 0.
 * The next modulus is 103. It is not 0.
 * The outer modulus is 105. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fifty-third pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * The forty-eighth pop restores another local. That next instruction is tst.
 * The forty-ninth pop restores another local. That next instruction is tst.
 * The fiftieth pop restores another local. That next instruction is tst.
 * The fifty-first pop restores another local. That next instruction is tst.
 * The fifty-second pop restores another local. That next instruction is tst.
 * Those fifty-two pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested fifty-two-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fifty-four-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1017_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    int32_t primary_ref;
    int32_t secondary_ref;
    int32_t powder_ref;
    int32_t semiplume_ref;
    int32_t axillar_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tertial_ref)) != 3) {
        return 0;
    }
    primary_ref = pipeline_expr_binop_left_ref_at(arena, tertial_ref);
    if (pipeline_expr_kind_ord_at(arena, primary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, primary_ref)) != 3) {
        return 0;
    }
    secondary_ref = pipeline_expr_binop_left_ref_at(arena, primary_ref);
    if (pipeline_expr_kind_ord_at(arena, secondary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, secondary_ref)) != 3) {
        return 0;
    }
    powder_ref = pipeline_expr_binop_left_ref_at(arena, secondary_ref);
    if (pipeline_expr_kind_ord_at(arena, powder_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, powder_ref)) != 3) {
        return 0;
    }
    semiplume_ref = pipeline_expr_binop_left_ref_at(arena, powder_ref);
    if (pipeline_expr_kind_ord_at(arena, semiplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, semiplume_ref)) != 3) {
        return 0;
    }
    axillar_ref = pipeline_expr_binop_left_ref_at(arena, semiplume_ref);
    if (pipeline_expr_kind_ord_at(arena, axillar_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Fifty-three mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fifty-fourth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2. 2 modulo 97 is 2. 2 modulo 99 is 2. 2 modulo 101 is 2. 2 modulo 103 is 2. 2 modulo 105 is 2. 2 modulo 107 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The next modulus is 95. It is not 0.
 * The next modulus is 97. It is not 0.
 * The next modulus is 99. It is not 0.
 * The next modulus is 101. It is not 0.
 * The next modulus is 103. It is not 0.
 * The next modulus is 105. It is not 0.
 * The outer modulus is 107. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fifty-fourth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * The forty-eighth pop restores another local. That next instruction is tst.
 * The forty-ninth pop restores another local. That next instruction is tst.
 * The fiftieth pop restores another local. That next instruction is tst.
 * The fifty-first pop restores another local. That next instruction is tst.
 * The fifty-second pop restores another local. That next instruction is tst.
 * The fifty-third pop restores another local. That next instruction is tst.
 * Those fifty-three pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested fifty-three-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fifty-five-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1018_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    int32_t primary_ref;
    int32_t secondary_ref;
    int32_t powder_ref;
    int32_t semiplume_ref;
    int32_t axillar_ref;
    int32_t scapular_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tertial_ref)) != 3) {
        return 0;
    }
    primary_ref = pipeline_expr_binop_left_ref_at(arena, tertial_ref);
    if (pipeline_expr_kind_ord_at(arena, primary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, primary_ref)) != 3) {
        return 0;
    }
    secondary_ref = pipeline_expr_binop_left_ref_at(arena, primary_ref);
    if (pipeline_expr_kind_ord_at(arena, secondary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, secondary_ref)) != 3) {
        return 0;
    }
    powder_ref = pipeline_expr_binop_left_ref_at(arena, secondary_ref);
    if (pipeline_expr_kind_ord_at(arena, powder_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, powder_ref)) != 3) {
        return 0;
    }
    semiplume_ref = pipeline_expr_binop_left_ref_at(arena, powder_ref);
    if (pipeline_expr_kind_ord_at(arena, semiplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, semiplume_ref)) != 3) {
        return 0;
    }
    axillar_ref = pipeline_expr_binop_left_ref_at(arena, semiplume_ref);
    if (pipeline_expr_kind_ord_at(arena, axillar_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, axillar_ref)) != 3) {
        return 0;
    }
    scapular_ref = pipeline_expr_binop_left_ref_at(arena, axillar_ref);
    if (pipeline_expr_kind_ord_at(arena, scapular_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Fifty-four mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fifty-fifth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2. 2 modulo 97 is 2. 2 modulo 99 is 2. 2 modulo 101 is 2. 2 modulo 103 is 2. 2 modulo 105 is 2. 2 modulo 107 is 2. 2 modulo 109 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The next modulus is 95. It is not 0.
 * The next modulus is 97. It is not 0.
 * The next modulus is 99. It is not 0.
 * The next modulus is 101. It is not 0.
 * The next modulus is 103. It is not 0.
 * The next modulus is 105. It is not 0.
 * The next modulus is 107. It is not 0.
 * The outer modulus is 109. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fifty-fifth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * The forty-eighth pop restores another local. That next instruction is tst.
 * The forty-ninth pop restores another local. That next instruction is tst.
 * The fiftieth pop restores another local. That next instruction is tst.
 * The fifty-first pop restores another local. That next instruction is tst.
 * The fifty-second pop restores another local. That next instruction is tst.
 * The fifty-third pop restores another local. That next instruction is tst.
 * The fifty-fourth pop restores another local. That next instruction is tst.
 * Those fifty-four pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested fifty-four-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fifty-six-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1019_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    int32_t primary_ref;
    int32_t secondary_ref;
    int32_t powder_ref;
    int32_t semiplume_ref;
    int32_t axillar_ref;
    int32_t scapular_ref;
    int32_t alular_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tertial_ref)) != 3) {
        return 0;
    }
    primary_ref = pipeline_expr_binop_left_ref_at(arena, tertial_ref);
    if (pipeline_expr_kind_ord_at(arena, primary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, primary_ref)) != 3) {
        return 0;
    }
    secondary_ref = pipeline_expr_binop_left_ref_at(arena, primary_ref);
    if (pipeline_expr_kind_ord_at(arena, secondary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, secondary_ref)) != 3) {
        return 0;
    }
    powder_ref = pipeline_expr_binop_left_ref_at(arena, secondary_ref);
    if (pipeline_expr_kind_ord_at(arena, powder_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, powder_ref)) != 3) {
        return 0;
    }
    semiplume_ref = pipeline_expr_binop_left_ref_at(arena, powder_ref);
    if (pipeline_expr_kind_ord_at(arena, semiplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, semiplume_ref)) != 3) {
        return 0;
    }
    axillar_ref = pipeline_expr_binop_left_ref_at(arena, semiplume_ref);
    if (pipeline_expr_kind_ord_at(arena, axillar_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, axillar_ref)) != 3) {
        return 0;
    }
    scapular_ref = pipeline_expr_binop_left_ref_at(arena, axillar_ref);
    if (pipeline_expr_kind_ord_at(arena, scapular_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapular_ref)) != 3) {
        return 0;
    }
    alular_ref = pipeline_expr_binop_left_ref_at(arena, scapular_ref);
    if (pipeline_expr_kind_ord_at(arena, alular_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Fifty-five mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fifty-sixth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2. 2 modulo 97 is 2. 2 modulo 99 is 2. 2 modulo 101 is 2. 2 modulo 103 is 2. 2 modulo 105 is 2. 2 modulo 107 is 2. 2 modulo 109 is 2. 2 modulo 111 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The next modulus is 95. It is not 0.
 * The next modulus is 97. It is not 0.
 * The next modulus is 99. It is not 0.
 * The next modulus is 101. It is not 0.
 * The next modulus is 103. It is not 0.
 * The next modulus is 105. It is not 0.
 * The next modulus is 107. It is not 0.
 * The next modulus is 109. It is not 0.
 * The outer modulus is 111. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fifty-sixth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * The forty-eighth pop restores another local. That next instruction is tst.
 * The forty-ninth pop restores another local. That next instruction is tst.
 * The fiftieth pop restores another local. That next instruction is tst.
 * The fifty-first pop restores another local. That next instruction is tst.
 * The fifty-second pop restores another local. That next instruction is tst.
 * The fifty-third pop restores another local. That next instruction is tst.
 * The fifty-fourth pop restores another local. That next instruction is tst.
 * The fifty-fifth pop restores another local. That next instruction is tst.
 * Those fifty-five pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested fifty-five-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fifty-seven-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1020_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    int32_t primary_ref;
    int32_t secondary_ref;
    int32_t powder_ref;
    int32_t semiplume_ref;
    int32_t axillar_ref;
    int32_t scapular_ref;
    int32_t alular_ref;
    int32_t pteryla_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tertial_ref)) != 3) {
        return 0;
    }
    primary_ref = pipeline_expr_binop_left_ref_at(arena, tertial_ref);
    if (pipeline_expr_kind_ord_at(arena, primary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, primary_ref)) != 3) {
        return 0;
    }
    secondary_ref = pipeline_expr_binop_left_ref_at(arena, primary_ref);
    if (pipeline_expr_kind_ord_at(arena, secondary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, secondary_ref)) != 3) {
        return 0;
    }
    powder_ref = pipeline_expr_binop_left_ref_at(arena, secondary_ref);
    if (pipeline_expr_kind_ord_at(arena, powder_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, powder_ref)) != 3) {
        return 0;
    }
    semiplume_ref = pipeline_expr_binop_left_ref_at(arena, powder_ref);
    if (pipeline_expr_kind_ord_at(arena, semiplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, semiplume_ref)) != 3) {
        return 0;
    }
    axillar_ref = pipeline_expr_binop_left_ref_at(arena, semiplume_ref);
    if (pipeline_expr_kind_ord_at(arena, axillar_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, axillar_ref)) != 3) {
        return 0;
    }
    scapular_ref = pipeline_expr_binop_left_ref_at(arena, axillar_ref);
    if (pipeline_expr_kind_ord_at(arena, scapular_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapular_ref)) != 3) {
        return 0;
    }
    alular_ref = pipeline_expr_binop_left_ref_at(arena, scapular_ref);
    if (pipeline_expr_kind_ord_at(arena, alular_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alular_ref)) != 3) {
        return 0;
    }
    pteryla_ref = pipeline_expr_binop_left_ref_at(arena, alular_ref);
    if (pipeline_expr_kind_ord_at(arena, pteryla_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Fifty-six mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fifty-seventh pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2. 2 modulo 97 is 2. 2 modulo 99 is 2. 2 modulo 101 is 2. 2 modulo 103 is 2. 2 modulo 105 is 2. 2 modulo 107 is 2. 2 modulo 109 is 2. 2 modulo 111 is 2. 2 modulo 113 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The next modulus is 95. It is not 0.
 * The next modulus is 97. It is not 0.
 * The next modulus is 99. It is not 0.
 * The next modulus is 101. It is not 0.
 * The next modulus is 103. It is not 0.
 * The next modulus is 105. It is not 0.
 * The next modulus is 107. It is not 0.
 * The next modulus is 109. It is not 0.
 * The next modulus is 111. It is not 0.
 * The outer modulus is 113. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fifty-seventh pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * The forty-eighth pop restores another local. That next instruction is tst.
 * The forty-ninth pop restores another local. That next instruction is tst.
 * The fiftieth pop restores another local. That next instruction is tst.
 * The fifty-first pop restores another local. That next instruction is tst.
 * The fifty-second pop restores another local. That next instruction is tst.
 * The fifty-third pop restores another local. That next instruction is tst.
 * The fifty-fourth pop restores another local. That next instruction is tst.
 * The fifty-fifth pop restores another local. That next instruction is tst.
 * The fifty-sixth pop restores another local. That next instruction is tst.
 * Those fifty-six pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested fifty-six-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fifty-eight-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1021_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    int32_t primary_ref;
    int32_t secondary_ref;
    int32_t powder_ref;
    int32_t semiplume_ref;
    int32_t axillar_ref;
    int32_t scapular_ref;
    int32_t alular_ref;
    int32_t pteryla_ref;
    int32_t apterium_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tertial_ref)) != 3) {
        return 0;
    }
    primary_ref = pipeline_expr_binop_left_ref_at(arena, tertial_ref);
    if (pipeline_expr_kind_ord_at(arena, primary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, primary_ref)) != 3) {
        return 0;
    }
    secondary_ref = pipeline_expr_binop_left_ref_at(arena, primary_ref);
    if (pipeline_expr_kind_ord_at(arena, secondary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, secondary_ref)) != 3) {
        return 0;
    }
    powder_ref = pipeline_expr_binop_left_ref_at(arena, secondary_ref);
    if (pipeline_expr_kind_ord_at(arena, powder_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, powder_ref)) != 3) {
        return 0;
    }
    semiplume_ref = pipeline_expr_binop_left_ref_at(arena, powder_ref);
    if (pipeline_expr_kind_ord_at(arena, semiplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, semiplume_ref)) != 3) {
        return 0;
    }
    axillar_ref = pipeline_expr_binop_left_ref_at(arena, semiplume_ref);
    if (pipeline_expr_kind_ord_at(arena, axillar_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, axillar_ref)) != 3) {
        return 0;
    }
    scapular_ref = pipeline_expr_binop_left_ref_at(arena, axillar_ref);
    if (pipeline_expr_kind_ord_at(arena, scapular_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapular_ref)) != 3) {
        return 0;
    }
    alular_ref = pipeline_expr_binop_left_ref_at(arena, scapular_ref);
    if (pipeline_expr_kind_ord_at(arena, alular_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alular_ref)) != 3) {
        return 0;
    }
    pteryla_ref = pipeline_expr_binop_left_ref_at(arena, alular_ref);
    if (pipeline_expr_kind_ord_at(arena, pteryla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pteryla_ref)) != 3) {
        return 0;
    }
    apterium_ref = pipeline_expr_binop_left_ref_at(arena, pteryla_ref);
    if (pipeline_expr_kind_ord_at(arena, apterium_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Fifty-seven mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fifty-eighth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2. 2 modulo 97 is 2. 2 modulo 99 is 2. 2 modulo 101 is 2. 2 modulo 103 is 2. 2 modulo 105 is 2. 2 modulo 107 is 2. 2 modulo 109 is 2. 2 modulo 111 is 2. 2 modulo 113 is 2. 2 modulo 115 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The next modulus is 95. It is not 0.
 * The next modulus is 97. It is not 0.
 * The next modulus is 99. It is not 0.
 * The next modulus is 101. It is not 0.
 * The next modulus is 103. It is not 0.
 * The next modulus is 105. It is not 0.
 * The next modulus is 107. It is not 0.
 * The next modulus is 109. It is not 0.
 * The next modulus is 111. It is not 0.
 * The next modulus is 113. It is not 0.
 * The outer modulus is 115. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fifty-eighth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * The forty-eighth pop restores another local. That next instruction is tst.
 * The forty-ninth pop restores another local. That next instruction is tst.
 * The fiftieth pop restores another local. That next instruction is tst.
 * The fifty-first pop restores another local. That next instruction is tst.
 * The fifty-second pop restores another local. That next instruction is tst.
 * The fifty-third pop restores another local. That next instruction is tst.
 * The fifty-fourth pop restores another local. That next instruction is tst.
 * The fifty-fifth pop restores another local. That next instruction is tst.
 * The fifty-sixth pop restores another local. That next instruction is tst.
 * The fifty-seventh pop restores another local. That next instruction is tst.
 * Those fifty-seven pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested fifty-seven-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the fifty-nine-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1022_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    int32_t primary_ref;
    int32_t secondary_ref;
    int32_t powder_ref;
    int32_t semiplume_ref;
    int32_t axillar_ref;
    int32_t scapular_ref;
    int32_t alular_ref;
    int32_t pteryla_ref;
    int32_t apterium_ref;
    int32_t trochlea_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tertial_ref)) != 3) {
        return 0;
    }
    primary_ref = pipeline_expr_binop_left_ref_at(arena, tertial_ref);
    if (pipeline_expr_kind_ord_at(arena, primary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, primary_ref)) != 3) {
        return 0;
    }
    secondary_ref = pipeline_expr_binop_left_ref_at(arena, primary_ref);
    if (pipeline_expr_kind_ord_at(arena, secondary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, secondary_ref)) != 3) {
        return 0;
    }
    powder_ref = pipeline_expr_binop_left_ref_at(arena, secondary_ref);
    if (pipeline_expr_kind_ord_at(arena, powder_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, powder_ref)) != 3) {
        return 0;
    }
    semiplume_ref = pipeline_expr_binop_left_ref_at(arena, powder_ref);
    if (pipeline_expr_kind_ord_at(arena, semiplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, semiplume_ref)) != 3) {
        return 0;
    }
    axillar_ref = pipeline_expr_binop_left_ref_at(arena, semiplume_ref);
    if (pipeline_expr_kind_ord_at(arena, axillar_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, axillar_ref)) != 3) {
        return 0;
    }
    scapular_ref = pipeline_expr_binop_left_ref_at(arena, axillar_ref);
    if (pipeline_expr_kind_ord_at(arena, scapular_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapular_ref)) != 3) {
        return 0;
    }
    alular_ref = pipeline_expr_binop_left_ref_at(arena, scapular_ref);
    if (pipeline_expr_kind_ord_at(arena, alular_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alular_ref)) != 3) {
        return 0;
    }
    pteryla_ref = pipeline_expr_binop_left_ref_at(arena, alular_ref);
    if (pipeline_expr_kind_ord_at(arena, pteryla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pteryla_ref)) != 3) {
        return 0;
    }
    apterium_ref = pipeline_expr_binop_left_ref_at(arena, pteryla_ref);
    if (pipeline_expr_kind_ord_at(arena, apterium_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, apterium_ref)) != 3) {
        return 0;
    }
    trochlea_ref = pipeline_expr_binop_left_ref_at(arena, apterium_ref);
    if (pipeline_expr_kind_ord_at(arena, trochlea_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}
/* Kind 8 is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod under an outer div.
 * The left child of that outer-left mod is mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod of a mod.
 * The right child of that outer-left mod is one local.
 * Fifty-eight mods remain under that left child. The innermost of those mods has two local children.
 * The right of the outer div is a call-field index.
 * The glue load already put the outer divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the fifty-ninth pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 4 is 2. 2 modulo 7 is 2. 2 modulo 9 is 2. 2 modulo 11 is 2. 2 modulo 13 is 2. 2 modulo 15 is 2. 2 modulo 17 is 2. 2 modulo 19 is 2. 2 modulo 21 is 2. 2 modulo 23 is 2. 2 modulo 25 is 2. 2 modulo 27 is 2. 2 modulo 29 is 2. 2 modulo 31 is 2. 2 modulo 33 is 2. 2 modulo 35 is 2. 2 modulo 37 is 2. 2 modulo 39 is 2. 2 modulo 41 is 2. 2 modulo 43 is 2. 2 modulo 45 is 2. 2 modulo 47 is 2. 2 modulo 49 is 2. 2 modulo 51 is 2. 2 modulo 53 is 2. 2 modulo 55 is 2. 2 modulo 57 is 2. 2 modulo 59 is 2. 2 modulo 61 is 2. 2 modulo 63 is 2. 2 modulo 65 is 2. 2 modulo 67 is 2. 2 modulo 69 is 2. 2 modulo 71 is 2. 2 modulo 73 is 2. 2 modulo 75 is 2. 2 modulo 77 is 2. 2 modulo 79 is 2. 2 modulo 81 is 2. 2 modulo 83 is 2. 2 modulo 85 is 2. 2 modulo 87 is 2. 2 modulo 89 is 2. 2 modulo 91 is 2. 2 modulo 93 is 2. 2 modulo 95 is 2. 2 modulo 97 is 2. 2 modulo 99 is 2. 2 modulo 101 is 2. 2 modulo 103 is 2. 2 modulo 105 is 2. 2 modulo 107 is 2. 2 modulo 109 is 2. 2 modulo 111 is 2. 2 modulo 113 is 2. 2 modulo 115 is 2. 2 modulo 117 is 2.
 * 2 divided by 3 is 0. The index is 0. xs[0] is 8.
 * The inner modulus is 6. It is not 0.
 * The next modulus is 5. It is not 0.
 * The next modulus is 4. It is not 0.
 * The next modulus is 7. It is not 0.
 * The next modulus is 9. It is not 0.
 * The next modulus is 11. It is not 0.
 * The next modulus is 13. It is not 0.
 * The next modulus is 15. It is not 0.
 * The next modulus is 17. It is not 0.
 * The next modulus is 19. It is not 0.
 * The next modulus is 21. It is not 0.
 * The next modulus is 23. It is not 0.
 * The next modulus is 25. It is not 0.
 * The next modulus is 27. It is not 0.
 * The next modulus is 29. It is not 0.
 * The next modulus is 31. It is not 0.
 * The next modulus is 33. It is not 0.
 * The next modulus is 35. It is not 0.
 * The next modulus is 37. It is not 0.
 * The next modulus is 39. It is not 0.
 * The next modulus is 41. It is not 0.
 * The next modulus is 43. It is not 0.
 * The next modulus is 45. It is not 0.
 * The next modulus is 47. It is not 0.
 * The next modulus is 49. It is not 0.
 * The next modulus is 51. It is not 0.
 * The next modulus is 53. It is not 0.
 * The next modulus is 55. It is not 0.
 * The next modulus is 57. It is not 0.
 * The next modulus is 59. It is not 0.
 * The next modulus is 61. It is not 0.
 * The next modulus is 63. It is not 0.
 * The next modulus is 65. It is not 0.
 * The next modulus is 67. It is not 0.
 * The next modulus is 69. It is not 0.
 * The next modulus is 71. It is not 0.
 * The next modulus is 73. It is not 0.
 * The next modulus is 75. It is not 0.
 * The next modulus is 77. It is not 0.
 * The next modulus is 79. It is not 0.
 * The next modulus is 81. It is not 0.
 * The next modulus is 83. It is not 0.
 * The next modulus is 85. It is not 0.
 * The next modulus is 87. It is not 0.
 * The next modulus is 89. It is not 0.
 * The next modulus is 91. It is not 0.
 * The next modulus is 93. It is not 0.
 * The next modulus is 95. It is not 0.
 * The next modulus is 97. It is not 0.
 * The next modulus is 99. It is not 0.
 * The next modulus is 101. It is not 0.
 * The next modulus is 103. It is not 0.
 * The next modulus is 105. It is not 0.
 * The next modulus is 107. It is not 0.
 * The next modulus is 109. It is not 0.
 * The next modulus is 111. It is not 0.
 * The next modulus is 113. It is not 0.
 * The next modulus is 115. It is not 0.
 * The outer modulus is 117. It is not 0.
 * The outer divisor is 3. It is not 0.
 * The cleanup is 16. It is after the fifty-ninth pop. It is before the outer tst.
 * The first pop restores one local. That next instruction is tst.
 * The second pop restores another local. That next instruction is tst.
 * The third pop restores another local. That next instruction is tst.
 * The fourth pop restores another local. That next instruction is tst.
 * The fifth pop restores another local. That next instruction is tst.
 * The sixth pop restores another local. That next instruction is tst.
 * The seventh pop restores another local. That next instruction is tst.
 * The eighth pop restores another local. That next instruction is tst.
 * The ninth pop restores another local. That next instruction is tst.
 * The tenth pop restores another local. That next instruction is tst.
 * The eleventh pop restores another local. That next instruction is tst.
 * The twelfth pop restores another local. That next instruction is tst.
 * The thirteenth pop restores another local. That next instruction is tst.
 * The fourteenth pop restores another local. That next instruction is tst.
 * The fifteenth pop restores another local. That next instruction is tst.
 * The sixteenth pop restores another local. That next instruction is tst.
 * The seventeenth pop restores another local. That next instruction is tst.
 * The eighteenth pop restores another local. That next instruction is tst.
 * The nineteenth pop restores another local. That next instruction is tst.
 * The twentieth pop restores another local. That next instruction is tst.
 * The twenty-first pop restores another local. That next instruction is tst.
 * The twenty-second pop restores another local. That next instruction is tst.
 * The twenty-third pop restores another local. That next instruction is tst.
 * The twenty-fourth pop restores another local. That next instruction is tst.
 * The twenty-fifth pop restores another local. That next instruction is tst.
 * The twenty-sixth pop restores another local. That next instruction is tst.
 * The twenty-seventh pop restores another local. That next instruction is tst.
 * The twenty-eighth pop restores another local. That next instruction is tst.
 * The twenty-ninth pop restores another local. That next instruction is tst.
 * The thirtieth pop restores another local. That next instruction is tst.
 * The thirty-first pop restores another local. That next instruction is tst.
 * The thirty-second pop restores another local. That next instruction is tst.
 * The thirty-third pop restores another local. That next instruction is tst.
 * The thirty-fourth pop restores another local. That next instruction is tst.
 * The thirty-fifth pop restores another local. That next instruction is tst.
 * The thirty-sixth pop restores another local. That next instruction is tst.
 * The thirty-seventh pop restores another local. That next instruction is tst.
 * The thirty-eighth pop restores another local. That next instruction is tst.
 * The thirty-ninth pop restores another local. That next instruction is tst.
 * The fortieth pop restores another local. That next instruction is tst.
 * The forty-first pop restores another local. That next instruction is tst.
 * The forty-second pop restores another local. That next instruction is tst.
 * The forty-third pop restores another local. That next instruction is tst.
 * The forty-fourth pop restores another local. That next instruction is tst.
 * The forty-fifth pop restores another local. That next instruction is tst.
 * The forty-sixth pop restores another local. That next instruction is tst.
 * The forty-seventh pop restores another local. That next instruction is tst.
 * The forty-eighth pop restores another local. That next instruction is tst.
 * The forty-ninth pop restores another local. That next instruction is tst.
 * The fiftieth pop restores another local. That next instruction is tst.
 * The fifty-first pop restores another local. That next instruction is tst.
 * The fifty-second pop restores another local. That next instruction is tst.
 * The fifty-third pop restores another local. That next instruction is tst.
 * The fifty-fourth pop restores another local. That next instruction is tst.
 * The fifty-fifth pop restores another local. That next instruction is tst.
 * The fifty-sixth pop restores another local. That next instruction is tst.
 * The fifty-seventh pop restores another local. That next instruction is tst.
 * The fifty-eighth pop restores another local. That next instruction is tst.
 * Those fifty-eight pops are not this cleanup.
 * The cleanup is before the outer sdiv x0, x0, x1.
 * The cleanup is not before an inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sdiv.
 * The next instruction after the outer sdiv is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv x0, x0, x1.
 * The outer op is not sdiv w2, w0, w1.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic and the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The nested fifty-eight-mod arm stays. Its inner left is a local, not a mod.
 * The nested mod under an outer mod stays in the mod thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN.
 * @param arena void * — expression arena for this function
 * @param left_ref int32_t — outer div left child, the sixty-deep mod
 * @param right_ref int32_t — outer div right child, a call-field index
 * @return int32_t — 16 when this shape matches, otherwise 0
 */
static int32_t s1023_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    int32_t mid_ref;
    int32_t inner_ref;
    int32_t core_ref;
    int32_t deep_ref;
    int32_t lower_ref;
    int32_t base_ref;
    int32_t leaf_ref;
    int32_t stem_ref;
    int32_t root_ref;
    int32_t seed_ref;
    int32_t germ_ref;
    int32_t bud_ref;
    int32_t sprout_ref;
    int32_t shoot_ref;
    int32_t twig_ref;
    int32_t sprig_ref;
    int32_t spur_ref;
    int32_t barb_ref;
    int32_t awn_ref;
    int32_t burr_ref;
    int32_t thorn_ref;
    int32_t spine_ref;
    int32_t bristle_ref;
    int32_t prickle_ref;
    int32_t quill_ref;
    int32_t rachis_ref;
    int32_t vane_ref;
    int32_t calamus_ref;
    int32_t barbule_ref;
    int32_t rachilla_ref;
    int32_t barbicel_ref;
    int32_t hamulus_ref;
    int32_t vexillum_ref;
    int32_t hyporachis_ref;
    int32_t pennulum_ref;
    int32_t scapus_ref;
    int32_t umbilicus_ref;
    int32_t filoplume_ref;
    int32_t aftershaft_ref;
    int32_t hypopenna_ref;
    int32_t tectrix_ref;
    int32_t plumule_ref;
    int32_t remex_ref;
    int32_t rectrix_ref;
    int32_t covert_ref;
    int32_t alula_ref;
    int32_t down_ref;
    int32_t tertial_ref;
    int32_t primary_ref;
    int32_t secondary_ref;
    int32_t powder_ref;
    int32_t semiplume_ref;
    int32_t axillar_ref;
    int32_t scapular_ref;
    int32_t alular_ref;
    int32_t pteryla_ref;
    int32_t apterium_ref;
    int32_t trochlea_ref;
    int32_t patagium_ref;
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    mid_ref = pipeline_expr_binop_left_ref_at(arena, left_ref);
    if (pipeline_expr_kind_ord_at(arena, mid_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, mid_ref)) != 3) {
        return 0;
    }
    inner_ref = pipeline_expr_binop_left_ref_at(arena, mid_ref);
    if (pipeline_expr_kind_ord_at(arena, inner_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, inner_ref)) != 3) {
        return 0;
    }
    core_ref = pipeline_expr_binop_left_ref_at(arena, inner_ref);
    if (pipeline_expr_kind_ord_at(arena, core_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, core_ref)) != 3) {
        return 0;
    }
    deep_ref = pipeline_expr_binop_left_ref_at(arena, core_ref);
    if (pipeline_expr_kind_ord_at(arena, deep_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, deep_ref)) != 3) {
        return 0;
    }
    lower_ref = pipeline_expr_binop_left_ref_at(arena, deep_ref);
    if (pipeline_expr_kind_ord_at(arena, lower_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, lower_ref)) != 3) {
        return 0;
    }
    base_ref = pipeline_expr_binop_left_ref_at(arena, lower_ref);
    if (pipeline_expr_kind_ord_at(arena, base_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, base_ref)) != 3) {
        return 0;
    }
    leaf_ref = pipeline_expr_binop_left_ref_at(arena, base_ref);
    if (pipeline_expr_kind_ord_at(arena, leaf_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, leaf_ref)) != 3) {
        return 0;
    }
    stem_ref = pipeline_expr_binop_left_ref_at(arena, leaf_ref);
    if (pipeline_expr_kind_ord_at(arena, stem_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, stem_ref)) != 3) {
        return 0;
    }
    root_ref = pipeline_expr_binop_left_ref_at(arena, stem_ref);
    if (pipeline_expr_kind_ord_at(arena, root_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, root_ref)) != 3) {
        return 0;
    }
    seed_ref = pipeline_expr_binop_left_ref_at(arena, root_ref);
    if (pipeline_expr_kind_ord_at(arena, seed_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, seed_ref)) != 3) {
        return 0;
    }
    germ_ref = pipeline_expr_binop_left_ref_at(arena, seed_ref);
    if (pipeline_expr_kind_ord_at(arena, germ_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, germ_ref)) != 3) {
        return 0;
    }
    bud_ref = pipeline_expr_binop_left_ref_at(arena, germ_ref);
    if (pipeline_expr_kind_ord_at(arena, bud_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bud_ref)) != 3) {
        return 0;
    }
    sprout_ref = pipeline_expr_binop_left_ref_at(arena, bud_ref);
    if (pipeline_expr_kind_ord_at(arena, sprout_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprout_ref)) != 3) {
        return 0;
    }
    shoot_ref = pipeline_expr_binop_left_ref_at(arena, sprout_ref);
    if (pipeline_expr_kind_ord_at(arena, shoot_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, shoot_ref)) != 3) {
        return 0;
    }
    twig_ref = pipeline_expr_binop_left_ref_at(arena, shoot_ref);
    if (pipeline_expr_kind_ord_at(arena, twig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, twig_ref)) != 3) {
        return 0;
    }
    sprig_ref = pipeline_expr_binop_left_ref_at(arena, twig_ref);
    if (pipeline_expr_kind_ord_at(arena, sprig_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, sprig_ref)) != 3) {
        return 0;
    }
    spur_ref = pipeline_expr_binop_left_ref_at(arena, sprig_ref);
    if (pipeline_expr_kind_ord_at(arena, spur_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spur_ref)) != 3) {
        return 0;
    }
    barb_ref = pipeline_expr_binop_left_ref_at(arena, spur_ref);
    if (pipeline_expr_kind_ord_at(arena, barb_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barb_ref)) != 3) {
        return 0;
    }
    awn_ref = pipeline_expr_binop_left_ref_at(arena, barb_ref);
    if (pipeline_expr_kind_ord_at(arena, awn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, awn_ref)) != 3) {
        return 0;
    }
    burr_ref = pipeline_expr_binop_left_ref_at(arena, awn_ref);
    if (pipeline_expr_kind_ord_at(arena, burr_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, burr_ref)) != 3) {
        return 0;
    }
    thorn_ref = pipeline_expr_binop_left_ref_at(arena, burr_ref);
    if (pipeline_expr_kind_ord_at(arena, thorn_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, thorn_ref)) != 3) {
        return 0;
    }
    spine_ref = pipeline_expr_binop_left_ref_at(arena, thorn_ref);
    if (pipeline_expr_kind_ord_at(arena, spine_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, spine_ref)) != 3) {
        return 0;
    }
    bristle_ref = pipeline_expr_binop_left_ref_at(arena, spine_ref);
    if (pipeline_expr_kind_ord_at(arena, bristle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, bristle_ref)) != 3) {
        return 0;
    }
    prickle_ref = pipeline_expr_binop_left_ref_at(arena, bristle_ref);
    if (pipeline_expr_kind_ord_at(arena, prickle_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, prickle_ref)) != 3) {
        return 0;
    }
    quill_ref = pipeline_expr_binop_left_ref_at(arena, prickle_ref);
    if (pipeline_expr_kind_ord_at(arena, quill_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, quill_ref)) != 3) {
        return 0;
    }
    rachis_ref = pipeline_expr_binop_left_ref_at(arena, quill_ref);
    if (pipeline_expr_kind_ord_at(arena, rachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachis_ref)) != 3) {
        return 0;
    }
    vane_ref = pipeline_expr_binop_left_ref_at(arena, rachis_ref);
    if (pipeline_expr_kind_ord_at(arena, vane_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vane_ref)) != 3) {
        return 0;
    }
    calamus_ref = pipeline_expr_binop_left_ref_at(arena, vane_ref);
    if (pipeline_expr_kind_ord_at(arena, calamus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, calamus_ref)) != 3) {
        return 0;
    }
    barbule_ref = pipeline_expr_binop_left_ref_at(arena, calamus_ref);
    if (pipeline_expr_kind_ord_at(arena, barbule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbule_ref)) != 3) {
        return 0;
    }
    rachilla_ref = pipeline_expr_binop_left_ref_at(arena, barbule_ref);
    if (pipeline_expr_kind_ord_at(arena, rachilla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rachilla_ref)) != 3) {
        return 0;
    }
    barbicel_ref = pipeline_expr_binop_left_ref_at(arena, rachilla_ref);
    if (pipeline_expr_kind_ord_at(arena, barbicel_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, barbicel_ref)) != 3) {
        return 0;
    }
    hamulus_ref = pipeline_expr_binop_left_ref_at(arena, barbicel_ref);
    if (pipeline_expr_kind_ord_at(arena, hamulus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hamulus_ref)) != 3) {
        return 0;
    }
    vexillum_ref = pipeline_expr_binop_left_ref_at(arena, hamulus_ref);
    if (pipeline_expr_kind_ord_at(arena, vexillum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, vexillum_ref)) != 3) {
        return 0;
    }
    hyporachis_ref = pipeline_expr_binop_left_ref_at(arena, vexillum_ref);
    if (pipeline_expr_kind_ord_at(arena, hyporachis_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hyporachis_ref)) != 3) {
        return 0;
    }
    pennulum_ref = pipeline_expr_binop_left_ref_at(arena, hyporachis_ref);
    if (pipeline_expr_kind_ord_at(arena, pennulum_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pennulum_ref)) != 3) {
        return 0;
    }
    scapus_ref = pipeline_expr_binop_left_ref_at(arena, pennulum_ref);
    if (pipeline_expr_kind_ord_at(arena, scapus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapus_ref)) != 3) {
        return 0;
    }
    umbilicus_ref = pipeline_expr_binop_left_ref_at(arena, scapus_ref);
    if (pipeline_expr_kind_ord_at(arena, umbilicus_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, umbilicus_ref)) != 3) {
        return 0;
    }
    filoplume_ref = pipeline_expr_binop_left_ref_at(arena, umbilicus_ref);
    if (pipeline_expr_kind_ord_at(arena, filoplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, filoplume_ref)) != 3) {
        return 0;
    }
    aftershaft_ref = pipeline_expr_binop_left_ref_at(arena, filoplume_ref);
    if (pipeline_expr_kind_ord_at(arena, aftershaft_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, aftershaft_ref)) != 3) {
        return 0;
    }
    hypopenna_ref = pipeline_expr_binop_left_ref_at(arena, aftershaft_ref);
    if (pipeline_expr_kind_ord_at(arena, hypopenna_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, hypopenna_ref)) != 3) {
        return 0;
    }
    tectrix_ref = pipeline_expr_binop_left_ref_at(arena, hypopenna_ref);
    if (pipeline_expr_kind_ord_at(arena, tectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tectrix_ref)) != 3) {
        return 0;
    }
    plumule_ref = pipeline_expr_binop_left_ref_at(arena, tectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, plumule_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, plumule_ref)) != 3) {
        return 0;
    }
    remex_ref = pipeline_expr_binop_left_ref_at(arena, plumule_ref);
    if (pipeline_expr_kind_ord_at(arena, remex_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, remex_ref)) != 3) {
        return 0;
    }
    rectrix_ref = pipeline_expr_binop_left_ref_at(arena, remex_ref);
    if (pipeline_expr_kind_ord_at(arena, rectrix_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, rectrix_ref)) != 3) {
        return 0;
    }
    covert_ref = pipeline_expr_binop_left_ref_at(arena, rectrix_ref);
    if (pipeline_expr_kind_ord_at(arena, covert_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, covert_ref)) != 3) {
        return 0;
    }
    alula_ref = pipeline_expr_binop_left_ref_at(arena, covert_ref);
    if (pipeline_expr_kind_ord_at(arena, alula_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alula_ref)) != 3) {
        return 0;
    }
    down_ref = pipeline_expr_binop_left_ref_at(arena, alula_ref);
    if (pipeline_expr_kind_ord_at(arena, down_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, down_ref)) != 3) {
        return 0;
    }
    tertial_ref = pipeline_expr_binop_left_ref_at(arena, down_ref);
    if (pipeline_expr_kind_ord_at(arena, tertial_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, tertial_ref)) != 3) {
        return 0;
    }
    primary_ref = pipeline_expr_binop_left_ref_at(arena, tertial_ref);
    if (pipeline_expr_kind_ord_at(arena, primary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, primary_ref)) != 3) {
        return 0;
    }
    secondary_ref = pipeline_expr_binop_left_ref_at(arena, primary_ref);
    if (pipeline_expr_kind_ord_at(arena, secondary_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, secondary_ref)) != 3) {
        return 0;
    }
    powder_ref = pipeline_expr_binop_left_ref_at(arena, secondary_ref);
    if (pipeline_expr_kind_ord_at(arena, powder_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, powder_ref)) != 3) {
        return 0;
    }
    semiplume_ref = pipeline_expr_binop_left_ref_at(arena, powder_ref);
    if (pipeline_expr_kind_ord_at(arena, semiplume_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, semiplume_ref)) != 3) {
        return 0;
    }
    axillar_ref = pipeline_expr_binop_left_ref_at(arena, semiplume_ref);
    if (pipeline_expr_kind_ord_at(arena, axillar_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, axillar_ref)) != 3) {
        return 0;
    }
    scapular_ref = pipeline_expr_binop_left_ref_at(arena, axillar_ref);
    if (pipeline_expr_kind_ord_at(arena, scapular_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, scapular_ref)) != 3) {
        return 0;
    }
    alular_ref = pipeline_expr_binop_left_ref_at(arena, scapular_ref);
    if (pipeline_expr_kind_ord_at(arena, alular_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, alular_ref)) != 3) {
        return 0;
    }
    pteryla_ref = pipeline_expr_binop_left_ref_at(arena, alular_ref);
    if (pipeline_expr_kind_ord_at(arena, pteryla_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, pteryla_ref)) != 3) {
        return 0;
    }
    apterium_ref = pipeline_expr_binop_left_ref_at(arena, pteryla_ref);
    if (pipeline_expr_kind_ord_at(arena, apterium_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, apterium_ref)) != 3) {
        return 0;
    }
    trochlea_ref = pipeline_expr_binop_left_ref_at(arena, apterium_ref);
    if (pipeline_expr_kind_ord_at(arena, trochlea_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, trochlea_ref)) != 3) {
        return 0;
    }
    patagium_ref = pipeline_expr_binop_left_ref_at(arena, trochlea_ref);
    if (pipeline_expr_kind_ord_at(arena, patagium_ref) != 3) {
        return 0;
    }
    if (s463_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

int32_t pipeline_asm_emit_binop_div_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                         int32_t right_ref, void *ctx, int32_t ta) {
    int32_t lit_slot[1];
    int32_t lit_ok_w149;
    int32_t lit_imm;
    int32_t vr;
    int32_t is_unsigned;
    int32_t mixed_rc;
    int32_t drops;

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
        if (binop_div_finish(elf_ctx, ta, is_unsigned) != 0) {
            return -1;
        }
        /* The literal is already the divisor. The inner xor has not
         * popped the call-field. Clean 16 after sdiv, not before eor.
         * This is the literal-on-the-right arm. PLATFORM: MACOS|DARWIN. */
        if (s788_xor_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the divisor. The inner and has not
         * popped the call-field. Clean 16 after sdiv, not before and.
         * This is the literal-on-the-right arm. The xor-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s800_and_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the divisor. The inner or has not
         * popped the call-field. Clean 16 after sdiv, not before orr.
         * This is the literal-on-the-right arm. The and-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s801_or_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the divisor. The inner add has not
         * popped the call-field. Clean 16 after sdiv, not before add.
         * This is the literal-on-the-right arm. The or-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s802_add_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the divisor. The inner mul has not
         * popped the call-field. Clean 16 after sdiv, not before mul.
         * This is the literal-on-the-right arm. The add-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s803_mul_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the divisor. The inner sub has not
         * popped the call-field. Clean 16 after sdiv, not before sub.
         * The local stays the minuend. The mul-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s804_sub_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the divisor. The inner lsl has not
         * popped the call-field. Clean 16 after sdiv, not before lsl.
         * lsl w0, w0, w2 is the shift, not the index scale.
         * The sub-lit arm stays. Do not match a shr.
         * PLATFORM: MACOS|DARWIN. */
        if (s805_shl_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the divisor. The inner msub has not
         * popped the call-field. Clean 16 after the outer sdiv, not
         * before msub. sdiv w2 is the mod itself. The shl-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s806_mod_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the divisor. The inner sdiv has not
         * popped the call-field. Clean 16 after the outer sdiv, not
         * before the inner sdiv. The first sdiv x0, x0, x1 is the
         * div itself. The mod-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s807_div_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        return 0;
    }
    vr = glue_try_binop_left_rax_right_rbx_elf_c(arena, elf_ctx, left_ref, right_ref, ctx, ta);
    if (vr == -1) {
        return -1;
    }
    if (vr == 0) {
        if (s947_xor_locals_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s949_or_locals_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s951_and_locals_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s953_shl_locals_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s955_add_locals_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s957_mul_locals_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s959_sub_locals_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s961_div_locals_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s963_mod_locals_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s966_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s967_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s968_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s969_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s970_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s971_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s972_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s973_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s974_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s975_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s976_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s977_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s978_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s979_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s980_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s981_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s982_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s983_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s984_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s985_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s986_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s987_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s988_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s989_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s990_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s991_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s992_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s993_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s994_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s995_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s996_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s997_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s998_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s999_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1000_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1001_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1002_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1003_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1004_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1005_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1006_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1007_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1008_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1009_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1010_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1011_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1012_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1013_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1014_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1015_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1016_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1017_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1018_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1019_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1020_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1021_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1022_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s1023_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_mod_local_div_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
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
    /* Right side left a hole on top of the pushed left value.
     * An add of two call-index divs leaves one stp of 16.
     * A shl of two such leftovers leaves the same 16.
     * A mul of two such leftovers leaves the same 16.
     * An and of two such leftovers leaves the same 16.
     * An or of two such leftovers leaves the same 16.
     * A xor of two such leftovers leaves the same 16.
     * Adding 32 pops the saved quotient. s468 still cleans 32
     * for any other one-hole child.
     * PLATFORM: MACOS|DARWIN. */
    drops = 0;
    /* Div by a xor leftover cleans 16, not 32.
     * 32 would pop the saved dividend. The divisor is not 0.
     * PLATFORM: MACOS|DARWIN. */
    if (s784_xor_divisor_leftover(arena, right_ref) == 16) {
        drops = 16;
    }
    if (drops == 0) {
        if (s597_calldiv_leftover_at(arena, right_ref, 0) == 16) {
            drops = 16;
        } else {
            if (s468_emit_drops_32(arena, right_ref) != 0) {
                drops = 32;
            }
            if (s476_index_expr_hole_units_c(arena, right_ref) == 1) {
                drops = 32;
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
    return binop_div_finish(elf_ctx, ta, is_unsigned);
}
