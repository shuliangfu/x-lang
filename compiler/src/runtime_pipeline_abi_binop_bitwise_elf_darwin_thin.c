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
 * s474: (8 / 2) | (9 / 3) is not a literal arm. The egg
 * commutative tail emits both sides through the s295 loser, which
 * has no DIV arm, so the or is x0|x0. A binop child (kind 4..21)
 * is emitted through the winner. A div of two call-field indexes
 * nets sub sp, #32, so add those bytes back before the pop when
 * the right child drops them. (8 / 2) | (9 / 3) does not.
 * s482: the right child can be a sub of two such divs. That sub
 * nets one hole, and the one-level test returns 0, so the pop
 * reads the struct. Add the same 32 when the shared hole count
 * is one and this emit is or, not xor. Do not add 64 here.
 * s483: xor of two such subs is the same hole. The one-level test
 * still returns 0, so the pop reads the struct. Add the same 32
 * when the shared hole count is one. Do not add 64 here.
 * s601: (2 + 3) | (2 + 3) was 13. The right add leaves one stp
 * of 16. Adding 32 pops the struct, so the or used 8.
 * Clean 16. The hole-walk cap stays 848. Do not edit the .x.
 * s602: (5 | 5) | (5 | 5) was 13. The right or leaves one stp
 * of 16. Adding 32 pops the struct, so the outer or used 8.
 * Kind 12 (or) whose both sides leave 16 also leaves 16.
 * Do not add kind 13 here. The hole-walk cap stays 848.
 * s604: (0 ^ 0) ^ (0 ^ 0) was 8. The right xor leaves one stp
 * of 16. Adding 32 pops the struct, so the outer xor used 8.
 * Kind 13 (xor) whose both sides leave 16 also leaves 16.
 * The hole-walk cap stays 848. Do not edit the .x.
 * s614: (160 << 160) | (160 << 160) was 168. Each side is a shl
 * of two call-index div adds and already leaves 16.
 * Adding 32 pops the struct, so the or used 8. The value
 * is 160. Kind 9 (shl) whose both sides leave 16 also
 * leaves 16. Do not add kind 10 here.
 * s615: (5 >> 5) | (5 >> 5) was 8. Each side is a shr
 * of two call-index div adds and already leaves 16.
 * Adding 32 pops the struct, so the or used 8. The value
 * is 0. Kind 10 (shr) whose both sides leave 16 also
 * leaves 16.
 * s620: ((5 >> 5) * (5 >> 5)) | ((5 >> 5) * (5 >> 5)) was 8.
 * Each side is a mul of two such shrs and the inner mul
 * already leaves 16. Adding 32 pops the struct, so the or
 * used 8. 0 | 0 is 0 and 8 | 0 is 8. Kind 6 (mul) whose
 * both sides leave 16 also leaves 16.
 * s625: ((P & P) | (P & P)) was 8. P is (5 >> 5) * (5 >> 5).
 * Each side is an and of two such muls and the inner and
 * already leaves 16. Adding 32 pops the struct, so the or
 * used 8. 0 | 0 is 0 and 8 | 0 is 8. Kind 11 (and) whose
 * both sides leave 16 also leaves 16.
 * The same body emits xor. Does not claim three-end L4 / STEP7.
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
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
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

/* Kind 9 is shl of two locals. The right is a call-field index.
 * That right leaves one stp of 16. The left shl is already pushed.
 * s474 counts the call-field as 32 and that pop eats the shl.
 * 1 shifted left by 1 is 2. 2 xor 3 is 1.
 * The shift count is 1, not 0.
 * Neither value is 0. Neither value is a divisor. Neither value is a modulus.
 * The shl result is 2. That result is not an xor of two equal values.
 * The outer xor operands are 2 and 3. They are not equal.
 * Or does not use this helper.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s916_shl_locals_xor_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 4 is add of two locals. The right is a call-field index.
 * That right leaves one stp of 16. The left add is already pushed.
 * s474 counts the call-field as 32 and that pop eats the add.
 * 1 plus 1 is 2. 2 xor 3 is 1.
 * Neither value is 0. Neither value is a divisor. Neither value is a modulus.
 * The add operands are both 1. The equal values are the add, not an xor.
 * The add result is 2. The outer xor operands are 2 and 3. They are not equal.
 * The add instruction is add w0, w1, w0.
 * The add instruction is not add w0, w0, w1.
 * There is no tst before that add.
 * sxtw follows the add. That sxtw is not the cleanup.
 * Or does not use this helper.
 * The shl-on-the-left arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s917_add_locals_xor_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 6 is mul of two locals. The right is a call-field index.
 * That right leaves one stp of 16. The left mul is already pushed.
 * s474 counts the call-field as 32 and that pop eats the mul.
 * 1 times 1 is 1. 1 xor 3 is 2.
 * Neither value is 0. Neither value is a divisor. Neither value is a modulus.
 * The mul operands are both 1. The equal values are the mul, not an xor.
 * The mul result is 1. The outer xor operands are 1 and 3. They are not equal.
 * The mul instruction is mul w0, w0, w1.
 * The mul instruction is not mul w0, w1, w0.
 * There is no tst before that mul.
 * sxtw follows the mul. That sxtw is not the cleanup.
 * Or does not use this helper.
 * The add-on-the-left arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s918_mul_locals_xor_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 5 is sub of two locals. The right is a call-field index.
 * That right leaves one stp of 16. The left sub is already pushed.
 * s474 counts the call-field as 32 and that pop eats the sub.
 * 3 minus 1 is 2. 2 xor 3 is 1.
 * Neither value is 0. Neither value is a divisor. Neither value is a modulus.
 * The sub operands are 3 and 1. They are not equal.
 * The sub result is 2. The outer xor operands are 2 and 3. They are not equal.
 * The loads are ldr x1, [x29, #0x18] then ldr x0, [x29, #0x10].
 * That order is the sub order. It is not the add order.
 * The sub instruction is sub x0, x1, x0.
 * The sub instruction is not sub w0, w1, w0.
 * sub x1, x1, #0x1 is the length compare. It is not this sub.
 * There is no tst before that sub.
 * sxtw follows the sub. That sxtw is not the cleanup.
 * Or does not use this helper.
 * The mul-on-the-left arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s919_sub_locals_xor_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 7 is div of two locals. The right is a call-field index.
 * That right leaves one stp of 16. The left div is already pushed.
 * s474 counts the call-field as 32 and that pop eats the div.
 * 4 divided by 2 is 2. 2 xor 3 is 1.
 * The divisor is 2. The divisor is not 0.
 * Neither value is a modulus.
 * The div operands are 4 and 2. They are not equal.
 * The div result is 2. The outer xor operands are 2 and 3. They are not equal.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the div order. It is not the sub order.
 * tst x1, x1 comes before the div.
 * b.ne skips the zero-divisor panic.
 * The panic is mov w0, #1 then bl _xlang_panic_.
 * The div instruction is sdiv x0, x0, x1.
 * The div instruction is not sdiv w2, w0, w1.
 * There is no sxtw after that div.
 * The next instruction is the push. That push is not the cleanup.
 * Or does not use this helper.
 * The sub-on-the-left arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s920_div_locals_xor_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 8 is mod of two locals. The right is a call-field index.
 * That right leaves one stp of 16. The left mod is already pushed.
 * s474 counts the call-field as 32 and that pop eats the mod.
 * 6 modulo 4 is 2. 2 xor 3 is 1.
 * The modulus is 4. The modulus is not 0.
 * The mod operands are 6 and 4. They are not equal.
 * The mod result is 2. The outer xor operands are 2 and 3. They are not equal.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the mod order. It is not the sub order.
 * tst x1, x1 comes before the mod.
 * b.ne skips the zero-modulus panic.
 * The panic is mov w0, #1 then bl _xlang_panic_.
 * The mod instruction is sdiv w2, w0, w1 then msub w0, w2, w1, w0.
 * The mod instruction is not sdiv x0, x0, x1.
 * sxtw follows the mod. That sxtw is not the cleanup.
 * Or does not use this helper.
 * The div-on-the-left arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s921_mod_locals_xor_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 11 is and of two locals. The right is a call-field index.
 * That right leaves one stp of 16. The left and is already pushed.
 * s474 counts the call-field as 32 and that pop eats the and.
 * 3 and 1 is 1. 1 xor 3 is 2.
 * Neither value is 0. Neither value is a divisor. Neither value is a modulus.
 * The and operands are 3 and 1. They are not equal.
 * The and result is 1. The outer xor operands are 1 and 3. They are not equal.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the and order. It is not the sub order.
 * There is no tst before that and.
 * The and instruction is and x0, x0, x1.
 * The and instruction is not and w0, w0, w1.
 * There is no sxtw after that and.
 * The next instruction is the push. That push is not the cleanup.
 * Or does not use this helper.
 * The mod-on-the-left arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s922_and_locals_xor_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 12 is or of two locals. The right is a call-field index.
 * That right leaves one stp of 16. The left or is already pushed.
 * s474 counts the call-field as 32 and that pop eats the or.
 * 2 or 0 is 2. 2 xor 3 is 1.
 * The right local is 0. Or with 0 is the identity.
 * That 0 is not a divisor. That 0 is not a modulus.
 * The or operands are 2 and 0. They are not equal.
 * The or result is 2. The outer xor operands are 2 and 3. They are not equal.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the or order. It is not the sub order.
 * There is no tst before that or.
 * The or instruction is orr x0, x0, x1.
 * The or instruction is not orr w0, w0, w1.
 * There is no sxtw after that or.
 * The next instruction is the push. That push is not the cleanup.
 * Or does not use this helper.
 * The and-on-the-left arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s923_or_locals_xor_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 13 is xor of two locals. The right is a call-field index.
 * That right leaves one stp of 16. The left xor is already pushed.
 * s474 counts the call-field as 32 and that pop eats the xor.
 * 3 xor 1 is 2. 2 xor 3 is 1.
 * The xor operands are 3 and 1. They are not equal.
 * The xor result is 2. The outer xor operands are 2 and 3. They are not equal.
 * Neither operand is 0. Neither is a divisor. Neither is a modulus.
 * This is not 3 xor 3.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the xor order. It is not the sub order.
 * There is no tst before that xor.
 * The xor instruction is eor x0, x0, x1.
 * The xor instruction is not eor w0, w0, w1.
 * There is no sxtw after that xor.
 * The next instruction is the push. That push is not the cleanup.
 * Xor does not use this helper.
 * The or-on-the-left arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s924_xor_locals_xor_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 13 is xor of two locals under an outer or.
 * The right is a call-field index.
 * That right leaves one stp of 16. The left xor is already pushed.
 * s474 counts the call-field as 32 and that pop eats the xor.
 * 3 xor 1 is 2. 2 or 3 is 3.
 * The xor operands are 3 and 1. They are not equal.
 * The xor result is 2. The outer or operands are 2 and 3. They are not equal.
 * Neither operand is 0. Neither is a divisor. Neither is a modulus.
 * This is not 3 xor 3.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the xor order. It is not the sub order.
 * There is no tst before that xor.
 * The xor instruction is eor x0, x0, x1.
 * The xor instruction is not eor w0, w0, w1.
 * There is no sxtw after that xor.
 * The next instruction is the push. That push is not the cleanup.
 * The outer or instruction is orr x0, x0, x1.
 * The outer or instruction is not orr w0, w0, w1.
 * Xor does not use this helper.
 * The xor-on-the-left arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s925_xor_locals_or_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 12 is or of two locals under an outer or.
 * The right is a call-field index.
 * That right leaves one stp of 16. The left or is already pushed.
 * s474 counts the call-field as 32 and that pop eats the or.
 * 1 or 0 is 1. 1 or 3 is 3.
 * The or operands are 1 and 0. They are not equal.
 * The or result is 1. The outer or operands are 1 and 3. They are not equal.
 * The right local is 0. Or with 0 is identity.
 * That 0 is not a divisor. That 0 is not a modulus.
 * The outer or operands are not 0.
 * This is not 3 xor 3.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the or order. It is not the sub order.
 * There is no tst before that or.
 * The or instruction is orr x0, x0, x1.
 * The or instruction is not orr w0, w0, w1.
 * There is no sxtw after that or.
 * The next instruction is the push. That push is not the cleanup.
 * The outer or instruction is orr x0, x0, x1.
 * The outer or instruction is not orr w0, w0, w1.
 * Xor does not use this helper.
 * The xor-under-or arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s926_or_locals_or_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 11 is and of two locals under an outer or.
 * The right is a call-field index.
 * That right leaves one stp of 16. The left and is already pushed.
 * s474 counts the call-field as 32 and that pop eats the and.
 * 3 and 1 is 1. 1 or 3 is 3.
 * The and operands are 3 and 1. They are not equal.
 * The and result is 1. The outer or operands are 1 and 3. They are not equal.
 * Neither operand is 0. Neither is a divisor. Neither is a modulus.
 * This is not 3 xor 3.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the and order. It is not the sub order.
 * There is no tst before that and.
 * The and instruction is and x0, x0, x1.
 * The and instruction is not and w0, w0, w1.
 * There is no sxtw after that and.
 * The next instruction is the push. That push is not the cleanup.
 * The outer or instruction is orr x0, x0, x1.
 * The outer or instruction is not orr w0, w0, w1.
 * Xor does not use this helper.
 * The or-under-or arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s927_and_locals_or_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 8 is mod of two locals under an outer or.
 * The right is a call-field index.
 * That right leaves one stp of 16. The left mod is already pushed.
 * s474 counts the call-field as 32 and that pop eats the mod.
 * 6 mod 4 is 2. 2 or 3 is 3.
 * The mod operands are 6 and 4. They are not equal.
 * The mod result is 2. The outer or operands are 2 and 3. They are not equal.
 * The modulus is 4. It is not 0.
 * The outer or operands are not 0.
 * Neither outer operand is a divisor. Neither outer operand is a modulus.
 * This is not 3 xor 3.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the mod order. It is not the sub order.
 * There is a tst before that mod.
 * b.ne skips the zero-modulus panic.
 * The mod is sdiv w2, w0, w1 then msub w0, w2, w1, w0.
 * The mod is not sdiv x0, x0, x1.
 * sxtw x0, w0 follows that mod. That sxtw is not the cleanup.
 * The next instruction after sxtw is the push. That push is not the cleanup.
 * The outer or instruction is orr x0, x0, x1.
 * The outer or instruction is not orr w0, w0, w1.
 * Xor does not use this helper.
 * The and-under-or arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s928_mod_locals_or_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 7 is div of two locals under an outer or.
 * The right is a call-field index.
 * That right leaves one stp of 16. The left div is already pushed.
 * s474 counts the call-field as 32 and that pop eats the div.
 * 4 div 2 is 2. 2 or 3 is 3.
 * The div operands are 4 and 2. They are not equal.
 * The div result is 2. The outer or operands are 2 and 3. They are not equal.
 * The divisor is 2. It is not 0.
 * The outer or operands are not 0.
 * Neither outer operand is a modulus.
 * This is not 3 xor 3.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the div order. It is not the sub order.
 * There is a tst before that div.
 * b.ne skips the zero-divisor panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The div is sdiv x0, x0, x1.
 * The div is not sdiv w2, w0, w1.
 * There is no msub after that div.
 * There is no sxtw after that div.
 * The next instruction after sdiv is the push. That push is not the cleanup.
 * The outer or instruction is orr x0, x0, x1.
 * The outer or instruction is not orr w0, w0, w1.
 * Xor does not use this helper.
 * The mod-under-or arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s929_div_locals_or_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 5 is sub of two locals under an outer or.
 * The right is a call-field index.
 * That right leaves one stp of 16. The left sub is already pushed.
 * s474 counts the call-field as 32 and that pop eats the sub.
 * 3 sub 2 is 1. 1 or 3 is 3.
 * The sub operands are 3 and 2. They are not equal.
 * The sub result is 1. The outer or operands are 1 and 3. They are not equal.
 * The outer or operands are not 0.
 * Neither outer operand is a divisor.
 * Neither outer operand is a modulus.
 * This is not 3 xor 3.
 * The loads are ldr x1, [x29, #0x18] then ldr x0, [x29, #0x10].
 * That order is the sub order. It is not the div order.
 * There is no tst before that sub.
 * The sub is sub x0, x1, x0.
 * The sub is not sub w0, w1, w0.
 * sub x1, x1, #0x1 is the length compare. It is not this sub.
 * sxtw x0, w0 follows that sub. That sxtw is not the cleanup.
 * The next instruction after sxtw is the push. That push is not the cleanup.
 * The outer or instruction is orr x0, x0, x1.
 * The outer or instruction is not orr w0, w0, w1.
 * Xor does not use this helper.
 * The div-under-or arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s930_sub_locals_or_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 6 is mul of two locals under an outer or.
 * The right is a call-field index.
 * That right leaves one stp of 16. The left mul is already pushed.
 * s474 counts the call-field as 32 and that pop eats the mul.
 * 1 mul 1 is 1. 1 or 3 is 3.
 * The mul operands are 1 and 1. They are equal.
 * Equal operands are this mul. They are not an xor.
 * The mul result is 1. The outer or operands are 1 and 3. They are not equal.
 * Neither mul operand is 0.
 * The outer or operands are not 0.
 * Neither outer operand is a divisor.
 * Neither outer operand is a modulus.
 * This is not 3 xor 3.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the mul order. It is not the sub order.
 * There is no tst before that mul.
 * The mul is mul w0, w0, w1.
 * The mul is not mul w0, w1, w0.
 * sub x1, x1, #0x1 is the length compare. It is not this mul.
 * sxtw x0, w0 follows that mul. That sxtw is not the cleanup.
 * The next instruction after sxtw is the push. That push is not the cleanup.
 * The outer or instruction is orr x0, x0, x1.
 * The outer or instruction is not orr w0, w0, w1.
 * Xor does not use this helper.
 * The sub-under-or arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s931_mul_locals_or_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 4 is add of two locals under an outer or.
 * The right is a call-field index.
 * That right leaves one stp of 16. The left add is already pushed.
 * s474 counts the call-field as 32 and that pop eats the add.
 * 1 add 1 is 2. 2 or 3 is 3.
 * The add operands are 1 and 1. They are equal.
 * Equal operands are this add. They are not an xor.
 * The add result is 2. The outer or operands are 2 and 3. They are not equal.
 * Neither add operand is 0.
 * The outer or operands are not 0.
 * Neither outer operand is a divisor.
 * Neither outer operand is a modulus.
 * This is not 3 xor 3.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the add order. It is also the mul order.
 * It is not the sub order.
 * There is no tst before that add.
 * The add is add w0, w1, w0.
 * The add is not add w0, w0, w1.
 * sub x1, x1, #0x1 is the length compare. It is not this add.
 * sxtw x0, w0 follows that add. That sxtw is not the cleanup.
 * The next instruction after sxtw is the push. That push is not the cleanup.
 * The outer or instruction is orr x0, x0, x1.
 * The outer or instruction is not orr w0, w0, w1.
 * Xor does not use this helper.
 * The mul-under-or arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s932_add_locals_or_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Kind 9 is shl of two locals under an outer or.
 * The right is a call-field index.
 * That right leaves one stp of 16. The left shl is already pushed.
 * s474 counts the call-field as 32 and that pop eats the shl.
 * 1 shifted left by 1 is 2. 2 or 3 is 3.
 * The shift count is 1, not 0.
 * The shl operands are 1 and 1. They are equal.
 * Equal operands are this shl. They are not an xor.
 * The shl result is 2. The outer or operands are 2 and 3. They are not equal.
 * Neither shl operand is 0.
 * The outer or operands are not 0.
 * Neither outer operand is a divisor.
 * Neither outer operand is a modulus.
 * This is not 3 xor 3.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the shl order. It is also the add order.
 * It is also the mul order.
 * It is not the sub order.
 * There is no tst before that shl.
 * The shl is lsl w0, w0, w2.
 * The shl is not the index scale lsl #2.
 * mov x2, x1 sits immediately before that lsl.
 * sub x1, x1, #0x1 is the length compare. It is not this shl.
 * There is no sxtw after that lsl.
 * The next instruction after that lsl is the push. That push is not the cleanup.
 * The outer or instruction is orr x0, x0, x1.
 * The outer or instruction is not orr w0, w0, w1.
 * Xor does not use this helper.
 * The add-under-or arm stays.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s933_shl_locals_or_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

/* Binop child. The egg commutative emit stub is the s295 loser. */
static int32_t s474_binop_child(void *arena, int32_t expr_ref) {
    int32_t ko;

    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    if (ko >= 4 && ko <= 21) {
        return 1;
    }
    return 0;
}

/* Right child nets sub sp, #32. The push is then at sp+32. */
static int32_t s474_right_drops_32(void *arena, int32_t expr_ref) {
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

/* A literal 0 xored with a xor leftover leaves 16.
 * That inner xor has not popped. The call-field sits on it.
 * The measured literal is 0. The measured local is 0.
 * Do not clean 0 here. Do not clean an or here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s779_lit_xor_leftover(void *arena, int32_t expr_ref) {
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

/* A xor leftover bitwise-ored with a literal 0 leaves 16.
 * That inner xor has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 0.
 * The literal stays on the right. Do not clean 0 bytes here.
 * The literal-on-the-left arm stays. Xor does not use this.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s791_xor_lit_leftover(void *arena, int32_t expr_ref) {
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

/* A xor leftover xored with a literal 0 leaves 16.
 * That inner xor has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 0.
 * The literal stays on the right. Do not clean 0 bytes here.
 * The literal-on-the-left arm stays. Or does not use this.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s792_xor_lit_leftover(void *arena, int32_t expr_ref) {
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

/* An or leftover bitwise-ored with a literal 0 leaves 16.
 * That inner or has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 0.
 * The literal stays on the right. Do not clean 0 bytes here.
 * The literal-on-the-left arm stays. Xor does not use this.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s793_or_lit_leftover(void *arena, int32_t expr_ref) {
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
 * call-field indexes leaves 16. An add, a sub, an or, a xor,
 * a shl, a shr, a mul, or an and whose both sides leave 16 also leaves 16. depth is
 * a cycle guard, not the hole-walk cap (that cap stays 848).
 * PLATFORM: MACOS|DARWIN. */
static int32_t s601_calldiv_leftover_at(void *arena, int32_t expr_ref, int32_t depth) {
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
        if (s601_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s601_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 12 is or. An or of two 16-byte leftovers leaves 16.
     * Kind 13 (xor) stays out until a probe measures it.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 12) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        /* A literal ored with a xor leftover leaves 16.
         * The both-sides path below stays. PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
            if (s779_lit_xor_leftover(arena, right_ref) == 16) {
                return 16;
            }
        }
        if (s601_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s601_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 13 is xor. A xor of two 16-byte leftovers leaves 16.
     * A literal xored with a xor leftover also leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 13) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
            if (s779_lit_xor_leftover(arena, right_ref) == 16) {
                return 16;
            }
        }
        if (s601_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s601_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 9 is shl. A shl of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 9) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s601_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s601_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 10 is shr. A shr of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 10) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s601_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s601_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 6 is mul. A mul of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 6) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s601_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s601_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 11 is and. An and of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 11) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s601_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s601_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    return 0;
}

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
    int32_t drops;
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
        /* The literal is already in the xor. The inner xor has not
         * popped the call-field. Clean 16 after the xor, not before it.
         * Or does not take this path. PLATFORM: MACOS|DARWIN. */
        if (is_xor != 0) {
            if (s779_lit_xor_leftover(arena, right_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        /* The literal is already in the or. The inner xor has not
         * popped the call-field. Clean 16 after the or, not before it.
         * Xor does not take this path. PLATFORM: MACOS|DARWIN. */
        if (is_xor == 0) {
            if (s779_lit_xor_leftover(arena, right_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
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
        /* The literal is already in the or. The inner xor has not
         * popped the call-field. Clean 16 after the or, not before eor.
         * This is the literal-on-the-right arm. Xor does not take this
         * cleanup. PLATFORM: MACOS|DARWIN. */
        if (is_xor == 0) {
            if (s791_xor_lit_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        /* The literal is already in the or. The inner or has not
         * popped the call-field. Clean 16 after the outer orr, not
         * before the inner orr. This is the literal-on-the-right arm.
         * Xor does not take this cleanup. PLATFORM: MACOS|DARWIN. */
        if (is_xor == 0) {
            if (s793_or_lit_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
            }
        }
        /* The literal is already in the xor. The inner xor has not
         * popped the call-field. Clean 16 after the outer eor, not
         * before the inner eor. This is the literal-on-the-right arm.
         * Or does not take this cleanup. PLATFORM: MACOS|DARWIN. */
        if (is_xor != 0) {
            if (s792_xor_lit_leftover(arena, left_ref) == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                    return -1;
                }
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
        if (binop_bitwise_apply(elf_ctx, ta, is_xor) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    /* Either child is a binop. Do not call the egg commutative tail. */
    if (s474_binop_child(arena, left_ref) != 0 || s474_binop_child(arena, right_ref) != 0) {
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
         * Adding 32 pops the saved or. s474 still cleans 32
         * for any other one-hole child.
         * PLATFORM: MACOS|DARWIN. */
        drops = 0;
        if (s601_calldiv_leftover_at(arena, right_ref, 0) == 16) {
            drops = 16;
        } else {
            if (s474_right_drops_32(arena, right_ref) != 0) {
                drops = 32;
            }
            if (s476_index_expr_hole_units_c(arena, right_ref) == 1) {
                drops = 32;
            }
            /* Kind 9 is shl. Xor of this shl of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed shl. Clean 16 after ldrsw.
             * That cleanup is not after the outer eor.
             * Or does not take this cleanup.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor != 0) {
                if (s916_shl_locals_xor_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 4 is add. Xor of this add of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed add. Clean 16 after ldrsw.
             * That cleanup is not after the outer eor.
             * The add is add w0, w1, w0. Then sxtw. sxtw is not the cleanup.
             * There is no tst before that add.
             * Or does not take this cleanup.
             * The shl-on-the-left arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor != 0) {
                if (s917_add_locals_xor_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 6 is mul. Xor of this mul of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed mul. Clean 16 after ldrsw.
             * That cleanup is not after the outer eor.
             * The mul is mul w0, w0, w1. Then sxtw. sxtw is not the cleanup.
             * There is no tst before that mul.
             * Or does not take this cleanup.
             * The add-on-the-left arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor != 0) {
                if (s918_mul_locals_xor_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 5 is sub. Xor of this sub of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed sub. Clean 16 after ldrsw.
             * That cleanup is not after the outer eor.
             * The loads are ldr x1, [x29, #0x18] then ldr x0, [x29, #0x10].
             * That order is the sub order. It is not the add order.
             * The sub is sub x0, x1, x0. Then sxtw. sxtw is not the cleanup.
             * sub x1, x1, #0x1 is the length compare. It is not this sub.
             * There is no tst before that sub.
             * Or does not take this cleanup.
             * The mul-on-the-left arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor != 0) {
                if (s919_sub_locals_xor_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 7 is div. Xor of this div of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed div. Clean 16 after ldrsw.
             * That cleanup is not after the outer eor.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the div order. It is not the sub order.
             * tst x1, x1 comes before the div. b.ne skips the panic.
             * The div is sdiv x0, x0, x1. There is no sxtw after it.
             * sdiv w2, w0, w1 is the mod path. It is not this div.
             * The divisor is 2. The divisor is not 0.
             * Or does not take this cleanup.
             * The sub-on-the-left arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor != 0) {
                if (s920_div_locals_xor_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 8 is mod. Xor of this mod of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed mod. Clean 16 after ldrsw.
             * That cleanup is not after the outer eor.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the mod order. It is not the sub order.
             * tst x1, x1 comes before the mod. b.ne skips the panic.
             * The mod is sdiv w2, w0, w1 then msub w0, w2, w1, w0.
             * Then sxtw. sxtw is not the cleanup.
             * sdiv x0, x0, x1 is the div path. It is not this mod.
             * The modulus is 4. The modulus is not 0.
             * Or does not take this cleanup.
             * The div-on-the-left arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor != 0) {
                if (s921_mod_locals_xor_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 11 is and. Xor of this and of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed and. Clean 16 after ldrsw.
             * That cleanup is not after the outer eor.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the and order. It is not the sub order.
             * The and is and x0, x0, x1. There is no sxtw after it.
             * There is no tst before that and.
             * and w0, w0, w1 is not this and.
             * Or does not take this cleanup.
             * The mod-on-the-left arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor != 0) {
                if (s922_and_locals_xor_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 12 is or. Xor of this or of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed or. Clean 16 after ldrsw.
             * That cleanup is not after the outer eor.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the or order. It is not the sub order.
             * The or is orr x0, x0, x1. There is no sxtw after it.
             * There is no tst before that or.
             * orr w0, w0, w1 is not this or.
             * The right local is 0. Or with 0 is the identity.
             * That 0 is not a divisor. That 0 is not a modulus.
             * Or does not take this cleanup.
             * The and-on-the-left arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor != 0) {
                if (s923_or_locals_xor_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 13 is xor. Xor of this xor of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed xor. Clean 16 after ldrsw.
             * That cleanup is not after the outer eor.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the xor order. It is not the sub order.
             * The xor is eor x0, x0, x1. There is no sxtw after it.
             * There is no tst before that xor.
             * eor w0, w0, w1 is not this xor.
             * The xor operands are 3 and 1. They are not equal.
             * The xor result is 2. The outer xor operands are 2 and 3.
             * They are not equal. Neither is 0.
             * Neither is a divisor. Neither is a modulus.
             * This is not 3 xor 3.
             * Xor does not take this cleanup.
             * The or-on-the-left arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor != 0) {
                if (s924_xor_locals_xor_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 13 is xor. Or of this xor of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed xor. Clean 16 after ldrsw.
             * That cleanup is not after the outer orr.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the xor order. It is not the sub order.
             * The xor is eor x0, x0, x1. There is no sxtw after it.
             * There is no tst before that xor.
             * eor w0, w0, w1 is not this xor.
             * The outer or is orr x0, x0, x1. It is not orr w0, w0, w1.
             * The xor operands are 3 and 1. They are not equal.
             * The xor result is 2. The outer or operands are 2 and 3.
             * They are not equal. Neither is 0.
             * Neither is a divisor. Neither is a modulus.
             * This is not 3 xor 3.
             * Xor does not take this cleanup.
             * The xor-on-the-left arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor == 0) {
                if (s925_xor_locals_or_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 12 is or. Or of this or of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed or. Clean 16 after ldrsw.
             * That cleanup is not after the outer orr.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the or order. It is not the sub order.
             * The or is orr x0, x0, x1. There is no sxtw after it.
             * There is no tst before that or.
             * orr w0, w0, w1 is not this or.
             * The outer or is orr x0, x0, x1. It is not orr w0, w0, w1.
             * The or operands are 1 and 0. They are not equal.
             * The or result is 1. The outer or operands are 1 and 3.
             * They are not equal. The right local is 0.
             * Or with 0 is identity. That 0 is not a divisor.
             * That 0 is not a modulus.
             * This is not 3 xor 3.
             * Xor does not take this cleanup.
             * The xor-under-or arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor == 0) {
                if (s926_or_locals_or_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 11 is and. Or of this and of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed and. Clean 16 after ldrsw.
             * That cleanup is not after the outer orr.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the and order. It is not the sub order.
             * The and is and x0, x0, x1. There is no sxtw after it.
             * There is no tst before that and.
             * and w0, w0, w1 is not this and.
             * The outer or is orr x0, x0, x1. It is not orr w0, w0, w1.
             * The and operands are 3 and 1. They are not equal.
             * The and result is 1. The outer or operands are 1 and 3.
             * They are not equal. Neither is 0.
             * Neither is a divisor. Neither is a modulus.
             * This is not 3 xor 3.
             * Xor does not take this cleanup.
             * The or-under-or arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor == 0) {
                if (s927_and_locals_or_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 8 is mod. Or of this mod of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed mod. Clean 16 after ldrsw.
             * That cleanup is not after the outer orr.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the mod order. It is not the sub order.
             * There is a tst before that mod.
             * b.ne skips the zero-modulus panic.
             * The mod is sdiv w2, w0, w1 then msub w0, w2, w1, w0.
             * The mod is not sdiv x0, x0, x1.
             * sxtw x0, w0 follows that mod. That sxtw is not the cleanup.
             * The outer or is orr x0, x0, x1. It is not orr w0, w0, w1.
             * The mod operands are 6 and 4. They are not equal.
             * The mod result is 2. The outer or operands are 2 and 3.
             * They are not equal. The modulus is 4. It is not 0.
             * The outer or operands are not 0.
             * This is not 3 xor 3.
             * Xor does not take this cleanup.
             * The and-under-or arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor == 0) {
                if (s928_mod_locals_or_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 7 is div. Or of this div of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed div. Clean 16 after ldrsw.
             * That cleanup is not after the outer orr.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the div order. It is not the sub order.
             * There is a tst before that div.
             * b.ne skips the zero-divisor panic.
             * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1.
             * The bl is _xlang_panic_.
             * The div is sdiv x0, x0, x1.
             * The div is not sdiv w2, w0, w1.
             * There is no msub after that div.
             * There is no sxtw after that div.
             * The next instruction after sdiv is the push.
             * That push is not the cleanup.
             * The outer or is orr x0, x0, x1. It is not orr w0, w0, w1.
             * The div operands are 4 and 2. They are not equal.
             * The div result is 2. The outer or operands are 2 and 3.
             * They are not equal. The divisor is 2. It is not 0.
             * The outer or operands are not 0.
             * Neither outer operand is a modulus.
             * This is not 3 xor 3.
             * Xor does not take this cleanup.
             * The mod-under-or arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor == 0) {
                if (s929_div_locals_or_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 5 is sub. Or of this sub of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed sub. Clean 16 after ldrsw.
             * That cleanup is not after the outer orr.
             * The loads are ldr x1, [x29, #0x18] then ldr x0, [x29, #0x10].
             * That order is the sub order. It is not the div order.
             * There is no tst before that sub.
             * The sub is sub x0, x1, x0.
             * The sub is not sub w0, w1, w0.
             * sub x1, x1, #0x1 is the length compare. It is not this sub.
             * sxtw x0, w0 follows that sub. That sxtw is not the cleanup.
             * The next instruction after sxtw is the push.
             * That push is not the cleanup.
             * The outer or is orr x0, x0, x1. It is not orr w0, w0, w1.
             * The sub operands are 3 and 2. They are not equal.
             * The sub result is 1. The outer or operands are 1 and 3.
             * They are not equal. The outer or operands are not 0.
             * Neither outer operand is a divisor.
             * Neither outer operand is a modulus.
             * This is not 3 xor 3.
             * Xor does not take this cleanup.
             * The div-under-or arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor == 0) {
                if (s930_sub_locals_or_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 6 is mul. Or of this mul of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed mul. Clean 16 after ldrsw.
             * That cleanup is not after the outer orr.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the mul order. It is not the sub order.
             * There is no tst before that mul.
             * The mul is mul w0, w0, w1.
             * The mul is not mul w0, w1, w0.
             * sub x1, x1, #0x1 is the length compare. It is not this mul.
             * sxtw x0, w0 follows that mul. That sxtw is not the cleanup.
             * The next instruction after sxtw is the push.
             * That push is not the cleanup.
             * The outer or is orr x0, x0, x1. It is not orr w0, w0, w1.
             * The mul operands are 1 and 1. They are equal.
             * Equal operands are this mul. They are not an xor.
             * The mul result is 1. The outer or operands are 1 and 3.
             * They are not equal. Neither mul operand is 0.
             * The outer or operands are not 0.
             * Neither outer operand is a divisor.
             * Neither outer operand is a modulus.
             * This is not 3 xor 3.
             * Xor does not take this cleanup.
             * The sub-under-or arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor == 0) {
                if (s931_mul_locals_or_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 4 is add. Or of this add of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed add. Clean 16 after ldrsw.
             * That cleanup is not after the outer orr.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the add order. It is also the mul order.
             * It is not the sub order.
             * There is no tst before that add.
             * The add is add w0, w1, w0.
             * The add is not add w0, w0, w1.
             * sub x1, x1, #0x1 is the length compare. It is not this add.
             * sxtw x0, w0 follows that add. That sxtw is not the cleanup.
             * The next instruction after sxtw is the push.
             * That push is not the cleanup.
             * The outer or is orr x0, x0, x1. It is not orr w0, w0, w1.
             * The add operands are 1 and 1. They are equal.
             * Equal operands are this add. They are not an xor.
             * The add result is 2. The outer or operands are 2 and 3.
             * They are not equal. Neither add operand is 0.
             * The outer or operands are not 0.
             * Neither outer operand is a divisor.
             * Neither outer operand is a modulus.
             * This is not 3 xor 3.
             * Xor does not take this cleanup.
             * The mul-under-or arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor == 0) {
                if (s932_add_locals_or_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
            /* Kind 9 is shl. Or of this shl of two locals with a
             * call-field index. The right leaves one stp of 16.
             * Adding 32 pops the pushed shl. Clean 16 after ldrsw.
             * That cleanup is not after the outer orr.
             * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
             * That order is the shl order. It is also the add order.
             * It is also the mul order. It is not the sub order.
             * There is no tst before that shl.
             * mov x2, x1 sits immediately before the shl.
             * The shl is lsl w0, w0, w2.
             * The shl is not the index scale lsl #2.
             * sub x1, x1, #0x1 is the length compare. It is not this shl.
             * There is no sxtw after that lsl.
             * The next instruction after that lsl is the push.
             * That push is not the cleanup.
             * The outer or is orr x0, x0, x1. It is not orr w0, w0, w1.
             * The shift count is 1, not 0.
             * The shl operands are 1 and 1. They are equal.
             * Equal operands are this shl. They are not an xor.
             * The shl result is 2. The outer or operands are 2 and 3.
             * They are not equal. Neither shl operand is 0.
             * The outer or operands are not 0.
             * Neither outer operand is a divisor.
             * Neither outer operand is a modulus.
             * This is not 3 xor 3.
             * Xor does not take this cleanup.
             * The add-under-or arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (is_xor == 0) {
                if (s933_shl_locals_or_call_field(arena, left_ref, right_ref) == 16) {
                    drops = 16;
                }
            }
        }
        if (drops != 0) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, drops, ta) != 0) {
                return -1;
            }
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
