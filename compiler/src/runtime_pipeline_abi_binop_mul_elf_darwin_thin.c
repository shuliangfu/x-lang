/*
 * s388: Darwin tip pipeline_asm_emit_binop_mul_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x pipeline_asm_emit_binop_mul_elf_c.
 * Same-TU s295 G.7 redefine of pipeline_asm_emit_expr_elf_c rewrote the
 * left-assoc call onto pipeline_asm_emit_expr_elf_c__s295_loser_*. That
 * loser rec never emits a nested binop, so (a * b) * c is c * c.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s386 or s387.
 * s407: p.a * p.b makes commutative return -1 with the code buffer
 * unchanged. Emit each field, push/pop, then multiply. Same sequence
 * as the sub fallback. Scalar mul still uses the commutative hit.
 * s472: (8 / 2) * (9 / 3) is not a literal arm. The egg
 * commutative tail emits both sides through the s295 loser, which
 * has no DIV arm, so the mul is x0*x0. A binop child (kind 4..21)
 * is emitted through the winner. A div of two call-field indexes
 * nets sub sp, #32, so add those bytes back before the pop when
 * the right child drops them. (8 / 2) * (9 / 3) does not.
 * s480: the right child can be a sub of two such divs. That sub
 * nets one hole, and the one-level test returns 0, so the pop
 * reads the struct. Add the same 32 when the shared hole count
 * is one. Do not add 64 here.
 * s596: (2 + 3) * (2 + 3) was 40. The right add leaves one stp
 * of 16. Adding 32 pops the struct, so the product used 8.
 * Clean 16. The hole-walk cap stays 848. Do not edit the .x.
 * s617: (160 << 160) * (160 << 160) stayed rc 0. Each side
 * is a shl of two call-index div adds and already leaves 16.
 * Adding 32 pops the struct, so the product used 8.
 * 160 * 160 and 8 * 160 both exit 0. The outer cleanup
 * was add sp, #0x20, then mul w0, w0, w1. Kind 9 (shl)
 * whose both sides leave 16 also leaves 16. Do not add
 * kind 10 here.
 * s618: (5 >> 5) * (5 >> 5) stayed rc 0. Each side is a shr
 * of two call-index div adds and already leaves 16.
 * Adding 32 pops the struct, so the product used 8.
 * 0 * 0 and 8 * 0 both exit 0. The outer cleanup was
 * add sp, #0x20, then mul w0, w0, w1. Kind 10 (shr) whose
 * both sides leave 16 also leaves 16.
 * s619: ((5 >> 5) * (5 >> 5)) * ((5 >> 5) * (5 >> 5)) stayed
 * rc 0. Each side is a mul of two such shrs and the inner
 * mul already leaves 16. Adding 32 pops the struct, so the
 * outer product used 8. 0 * 0 and 8 * 0 both exit 0.
 * The outer cleanup was add sp, #0x20, then mul w0, w0, w1.
 * Kind 6 (mul) whose both sides leave 16 also leaves 16.
 * s630: ((P & P) * (P & P)) stayed rc 0. P is (5 >> 5) * (5 >> 5).
 * Each side is an and of two such muls and the inner and
 * already leaves 16. Adding 32 pops the struct, so the
 * product used 8. 0 * 0 and 8 * 0 both exit 0. The outer
 * cleanup was add sp, #0x20, then mul w0, w0, w1. Kind 11
 * (and) whose both sides leave 16 also leaves 16.
 * s636: ((P | P) * (P | P)) stayed rc 0. P is (5 >> 5) * (5 >> 5).
 * Each side is an or of two such muls and the inner or
 * already leaves 16. Adding 32 pops the struct, so the
 * product used 8. 0 * 0 and 8 * 0 both exit 0. The outer
 * cleanup was add sp, #0x20, then mul w0, w0, w1. Kind 12
 * (or) whose both sides leave 16 also leaves 16.
 * s639: ((P ^ P) * (P ^ P)) stayed rc 0. P is (5 >> 5) * (5 >> 5).
 * Each side is a xor of two such muls and the inner xor
 * already leaves 16. Adding 32 pops the struct, so the
 * product used 8. 0 * 0 and 8 * 0 both exit 0. The outer
 * cleanup was add sp, #0x20, then mul w0, w0, w1. Kind 13
 * (xor) whose both sides leave 16 also leaves 16.
 * The hole-walk cap stays 1024. Do not edit the .x.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_try_emit_mixed_f32_f64_arith_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                      int32_t left_ref, int32_t right_ref,
                                                      int32_t ta, int32_t op_kind);
extern int32_t pipeline_asm_cmp_expr_lit_i32_at(void *arena, int32_t expr_ref, int32_t *out_imm);
extern int32_t glue_binop_operand_is_scalar_f64_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t glue_binop_operand_is_scalar_f32_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern void glue_binop_var_slot_cache_invalidate_rbx(void);
extern void glue_binop_var_slot_cache_invalidate_rax(void);
extern int32_t backend_enc_mov_imm32_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t glue_emit_binop_mul_rax_rbx_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                int32_t left_ref, int32_t right_ref, int32_t ta);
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
extern int32_t glue_finish_binop_commutative_slow_rax_rbx_elf_c(void *arena, void *elf_ctx,
                                                              int32_t left_ref, int32_t right_ref,
                                                              void *ctx, int32_t ta);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
extern int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_field_access_base_ref(void *arena, int32_t fa_ref);
extern int32_t pipeline_expr_index_base_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_left_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_right_ref_at(void *arena, int32_t expr_ref);
extern void glue_binop_var_slot_cache_clear(void);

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

/* Binop child. The egg commutative emit stub is the s295 loser. */
static int32_t s472_binop_child(void *arena, int32_t expr_ref) {
    int32_t ko;

    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    if (ko >= 4 && ko <= 21) {
        return 1;
    }
    return 0;
}

/* A literal 1 multiplied by a xor leftover leaves 16.
 * That inner xor has not popped. The call-field sits on it.
 * The measured literal is 1. The measured local is 0.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s783_lit_xor_leftover(void *arena, int32_t expr_ref) {
    int32_t inner_right;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 13) {
        return 0;
    }
    inner_right = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* A xor leftover multiplied by a literal 1 leaves 16.
 * That inner xor has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 1.
 * The literal-on-the-left arm stays. Do not clean 0 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s787_xor_lit_leftover(void *arena, int32_t expr_ref) {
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

/* An and leftover multiplied by a literal 1 leaves 16.
 * That inner and has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 1.
 * The literal stays on the right. The xor-lit arm stays.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s798_and_lit_leftover(void *arena, int32_t expr_ref) {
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

/* An or leftover multiplied by a literal 1 leaves 16.
 * That inner or has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 1.
 * The literal stays on the right. The and-lit arm stays.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s799_or_lit_leftover(void *arena, int32_t expr_ref) {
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

/* Leftover bytes of a call-index div tower. A div of two
 * call-field indexes leaves 16. An add, a sub, a shl, a shr,
 * a mul, an and, an or, or a xor whose both sides leave 16 also leaves 16.
 * depth is a cycle guard, not the hole-walk cap (that cap stays 1024).
 * PLATFORM: MACOS|DARWIN. */
static int32_t s596_calldiv_leftover_at(void *arena, int32_t expr_ref, int32_t depth) {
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
        if (s596_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s596_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 9 is shl. A shl of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 9) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s596_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s596_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 10 is shr. A shr of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 10) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s596_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s596_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 6 is mul. A mul of two 16-byte leftovers leaves 16.
     * A literal multiplied by a xor leftover also leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 6) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        /* The both-sides path below stays. PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
            if (s783_lit_xor_leftover(arena, right_ref) == 16) {
                return 16;
            }
        }
        if (s596_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s596_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 11 is and. An and of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 11) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s596_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s596_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 12 is or. An or of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 12) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s596_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s596_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 13 is xor. A xor of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 13) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s596_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s596_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    return 0;
}

/* Right child nets sub sp, #32. The push is then at sp+32. */
static int32_t s472_right_drops_32(void *arena, int32_t expr_ref) {
    int32_t ko;
    int32_t left_child;
    int32_t right_child;

    if (s463_index_of_call_field(arena, expr_ref) != 0) {
        return 1;
    }
    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    if (!((ko >= 4 && ko <= 21) || (ko >= 28 && ko <= 38))) {
        return 0;
    }
    left_child = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    right_child = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, left_child) != 0) {
        return 1;
    }
    if (s463_index_of_call_field(arena, right_child) != 0) {
        return 1;
    }
    return 0;
}

static int32_t binop_mul_either_float(void *arena, void *ctx, int32_t left_ref, int32_t right_ref) {
    if (glue_binop_operand_is_scalar_f64_elf_c(arena, ctx, left_ref) != 0) {
        return 1;
    }
    if (glue_binop_operand_is_scalar_f64_elf_c(arena, ctx, right_ref) != 0) {
        return 1;
    }
    if (glue_binop_operand_is_scalar_f32_elf_c(arena, ctx, left_ref) != 0) {
        return 1;
    }
    if (glue_binop_operand_is_scalar_f32_elf_c(arena, ctx, right_ref) != 0) {
        return 1;
    }
    return 0;
}

/* Kind 13 is xor of two locals under an outer mul.
 * The right is a call-field index.
 * That right leaves one stp of 16. The left xor is already pushed.
 * s472 counts the call-field as 32 and that pop eats the xor.
 * 3 xor 2 is 1. 1 times 3 is 3. The index is 3. xs[3] is 3.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the xor order. It is not the mul order.
 * There is no tst before that xor.
 * There is no and on this shape.
 * There is no orr on this shape.
 * There is no sdiv on this shape.
 * There is no msub on this shape.
 * There is no sub x0, x1, x0 on this shape.
 * The xor is eor x0, x0, x1.
 * The xor is not eor w0, w0, w1.
 * The next instruction after that xor is the push. That push is not the cleanup.
 * The cleanup is immediately after ldrsw.
 * The cleanup is before mul w0, w0, w1.
 * The cleanup is not after that mul.
 * The cleanup is not after sxtw x0, w0.
 * sxtw x0, w0 stays after the mul.
 * The outer mul instruction is mul w0, w0, w1.
 * The outer mul instruction is not mul w0, w1, w0.
 * b.ge skips the bounds panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * sub x1, x1, #0x1 is the length compare. It is not this xor and it is not this mul.
 * The sub-on-the-left arm stays in the sub thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s946_xor_locals_mul_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

int32_t pipeline_asm_emit_binop_mul_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                         int32_t right_ref, void *ctx, int32_t ta) {
    int32_t lit_slot[1];
    int32_t lit_imm;
    int32_t lit_ok;
    int32_t drops;
    int32_t vr;
    int32_t mixed_rc;

    lit_slot[0] = 0;
    mixed_rc = glue_try_emit_mixed_f32_f64_arith_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta, 6);
    if (mixed_rc == 0) {
        return 0;
    }
    if (mixed_rc == -1) {
        return -1;
    }
    lit_ok = pipeline_asm_cmp_expr_lit_i32_at(arena, left_ref, &lit_slot[0]);
    lit_imm = lit_slot[0];
    if (lit_ok != 0 && binop_mul_either_float(arena, ctx, left_ref, right_ref) == 0) {
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rbx();
        if (backend_enc_mov_imm32_to_rbx_arch(elf_ctx, lit_imm, ta) != 0) {
            return -1;
        }
        if (glue_emit_binop_mul_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        /* The literal is already in the mul. The inner xor has not
         * popped the call-field. Clean 16 after the mul, not before it.
         * PLATFORM: MACOS|DARWIN. */
        if (s783_lit_xor_leftover(arena, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    lit_ok = pipeline_asm_cmp_expr_lit_i32_at(arena, right_ref, &lit_slot[0]);
    lit_imm = lit_slot[0];
    if (lit_ok != 0 && binop_mul_either_float(arena, ctx, left_ref, right_ref) == 0) {
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rbx();
        if (backend_enc_mov_imm32_to_rbx_arch(elf_ctx, lit_imm, ta) != 0) {
            return -1;
        }
        if (glue_emit_binop_mul_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        /* The literal is already in the mul. The inner xor has not
         * popped the call-field. Clean 16 after the mul, not before it.
         * This is the literal-on-the-right arm. PLATFORM: MACOS|DARWIN. */
        if (s787_xor_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already in the mul. The inner and has not
         * popped the call-field. Clean 16 after the mul, not before and.
         * This is the literal-on-the-right arm. The xor-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s798_and_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already in the mul. The inner or has not
         * popped the call-field. Clean 16 after the mul, not before orr.
         * This is the literal-on-the-right arm. The and-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s799_or_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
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
        if (glue_emit_binop_mul_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    /* Either child is a binop. Do not call the egg commutative tail. */
    if (s472_binop_child(arena, left_ref) != 0 || s472_binop_child(arena, right_ref) != 0) {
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
        /* Right side left a hole on top of the pushed left value.
         * An add of two call-index divs leaves one stp of 16.
         * A shl of two such leftovers leaves the same 16.
         * A shr of two such leftovers leaves the same 16.
         * A mul of two such leftovers leaves the same 16.
         * An and of two such leftovers leaves the same 16.
         * An or of two such leftovers leaves the same 16.
         * A xor of two such leftovers leaves the same 16.
         * Adding 32 pops the saved product. s480 still cleans 32
         * for any other one-hole child.
         * PLATFORM: MACOS|DARWIN. */
        drops = 0;
        if (s596_calldiv_leftover_at(arena, right_ref, 0) == 16) {
            drops = 16;
        } else {
            if (s472_right_drops_32(arena, right_ref) != 0) {
                drops = 32;
            }
            if (s476_index_expr_hole_units_c(arena, right_ref) == 1) {
                drops = 32;
            }
        }
        if (s946_xor_locals_mul_call_field(arena, left_ref, right_ref) == 16) {
            drops = 16;
        }
        if (drops != 0) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, drops, ta) != 0) {
                return -1;
            }
        }
        if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (glue_emit_binop_mul_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    vr = glue_try_binop_commutative_rax_rbx_elf_c(arena, elf_ctx, left_ref, right_ref, ctx, ta);
    if (vr == 0) {
        if (glue_emit_binop_mul_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    /* Fields are not a var/var load. Commutative returns -1 and emits nothing. */
    if (vr == -1) {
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
        if (glue_emit_binop_mul_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    if (glue_finish_binop_commutative_slow_rax_rbx_elf_c(arena, elf_ctx, left_ref, right_ref, ctx, ta) != 0) {
        return -1;
    }
    if (glue_emit_binop_mul_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
        return -1;
    }
    glue_binop_var_slot_cache_invalidate_rax();
    return 0;
}
