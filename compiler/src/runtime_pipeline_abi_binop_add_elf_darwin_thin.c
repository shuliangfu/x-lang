/*
 * s386: Darwin tip pipeline_asm_emit_binop_add_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x pipeline_asm_emit_binop_add_elf_c.
 * Same-TU s295 G.7 redefine of pipeline_asm_emit_expr_elf_c rewrote the
 * left-assoc call onto pipeline_asm_emit_expr_elf_c__s295_loser_*. That
 * loser rec never calls pipeline_asm_emit_binop_add_elf_c, so (a + b) + c
 * emits only the right addend. This twin calls the winner short name.
 * Do not unwind s295. Do not re-fold s340 or s368-s385. Do not edit the .x.
 * s461: make().a + make().a is two FIELD bases that are CALL.
 * glue_finish_binop_commutative_slow_rax_rbx_elf_c emits both sides
 * through pipeline_asm_emit_expr_elf_c__s295_loser_*, which returns
 * -1 (CG002, no binary). Emit both sides through the winner short
 * name, push the left i32, then pop it into rbx. make().a + 1 and
 * one() + two() stay on the paths above this gate.
 * s462: make().xs[0] + make().b is an INDEX of that same field, plus
 * a FIELD of CALL. The index is not kind 44, so the s461 test
 * missed it and the loser path returned -1. Treat that index like
 * the field. make().xs[0] + 1 stays on the literal arm.
 * s463: make().b + make().xs[3] pushes b, then the index does
 * sub sp, #0x20, so the later pop reads the struct. Emit that
 * index first, then push, then the field. Integer add is
 * commutative. Two indexes on one add stay in source order.
 * s466: make().xs[3] + make().xs[0] pushes the left index, then
 * the right index does another sub sp, #0x20. The pop reads the
 * struct. Add those 32 bytes back before the pop. xs[0] + xs[3]
 * looked green because the struct's first word equals the left
 * value. Do not swap two indexes.
 * s470: (make().xs[3] / make().xs[0]) + (make().xs[3] / make().xs[1]),
 * (8 / 2) + (9 / 3), and (a / b) + (c / d) are not s462 call values
 * and not literals. The egg commutative tail emits both sides
 * through pipeline_asm_emit_expr_elf_c__s295_loser_*. That rec has
 * no DIV arm, so each side returns 0 and the add is x0+x0. A binop
 * child (kind 4..21) is emitted through the winner short name.
 * (div) + 1 stays on the literal arm. Two indexes stay on s466.
 * A div of two call-field indexes still nets sub sp, #32 after
 * it returns. That hole sits between this push and the pop, so
 * add those 32 bytes back only when the right child drops them.
 * (8 / 2) + (9 / 3) does not.
 * s479: the right child can be a sub of two such divs. That sub
 * nets one hole, and the one-level test returns 0, so the pop
 * reads the struct. Add the same 32 when the shared hole count
 * is one. Do not add 64 here. Do not swap.
 * s582: c.b + d.b is two FIELD bases that are locals, not CALL.
 * The commutative tail emits both sides through the s295 loser,
 * which returns -1. Emit both through the winner, push the left
 * i32, then pop it into rbx. A local field load does not leave
 * a 32-byte hole. Call-field adds stay on s461. c.b + 1 stays
 * on the literal arm. Do not edit the .x.
 * s583: make().b + c.b is one call field and one local field.
 * Both-call stayed on s461 and both-local stayed on s582, so the
 * mixed pair fell through to the s295 loser and returned -1.
 * The same push/pop covers that pair. An index of a call field
 * still drops 32 bytes and stays on s463. Do not edit the .x.
 * s584: c.b + make().xs[0] emits the local field first, then the
 * index drops 32 bytes and the pop reads the struct. Emit the
 * index first, push that i32, then the local field. Add is
 * commutative. make().xs[0] + c.b already runs and stays put.
 * Do not edit the .x.
 * s585: c.xs[0] + make().b is a local index and a call field.
 * Neither s583 nor s584 matches, so it fell through to the s295
 * loser. Emit the local index before the push when it is on the
 * right. make().b + c.b stays on s583. Do not edit the .x.
 * s586: c.b + c.xs[0] is a local field and a local index.
 * The index on the right drops 32 bytes after the field was
 * pushed, so the pop reads the struct. Emit the index first.
 * c.xs[0] + c.b already runs and stays put. d.b + c.xs[0]
 * is the same shape. Do not edit the .x.
 * s588: (make().xs[0] / make().xs[1]) + (make().xs[2] / make().xs[3])
 * is 2 + 3. The right div leaves one stp of 16. Adding 32 pops
 * the saved left quotient, so the sum was 11. Clean 16.
 * Do not edit the .x.
 * s590: a sub of two such divs still leaves one stp of 16.
 * Adding 32 pops the saved left difference, so the sum was 8.
 * Clean 16. Each half alone is already 0. Do not edit the .x.
 * s593: two of those deeper subs added was still 8. The right
 * sub tower leaves 16 at any depth. Clean 16. The hole-walk
 * cap stays 848. Do not edit the .x.
 * s594: (2 + 3) + (2 + 3) was 13. The right add of two divs
 * leaves 16, the same as a sub. Adding 32 pops the struct.
 * Clean 16. Do not edit the .x.
 * s607: (160 << 160) + (160 << 160) was 168. Each side is a
 * shl of two call-index div adds and already leaves 16.
 * Adding 32 pops the struct, so the sum used 8 + 160.
 * The i32 sum is 320. The low 8 bits are 64. Kind 9 (shl)
 * whose both sides leave 16 also leaves 16.
 * s608: (0 >> 0) + (0 >> 0) was 8. Each side is a shr of
 * two call-index div adds and already leaves 16. Adding
 * 32 pops the struct, so the sum used 8. Kind 10 (shr)
 * whose both sides leave 16 also leaves 16. The hole-walk
 * cap stays 848. Do not edit the .x.
 * s621: ((5 >> 5) * (5 >> 5)) + ((5 >> 5) * (5 >> 5)) was 8.
 * Each side is a mul of two such shrs and the inner mul
 * already leaves 16. Adding 32 pops the struct, so the
 * sum used 8. 0 + 0 is 0 and 8 + 0 is 8. Kind 6 (mul)
 * whose both sides leave 16 also leaves 16.
 * s626: ((P & P) + (P & P)) was 8. P is (5 >> 5) * (5 >> 5).
 * Each side is an and of two such muls and the inner and
 * already leaves 16. Adding 32 pops the struct, so the
 * sum used 8. 0 + 0 is 0 and 8 + 0 is 8. Kind 11 (and)
 * whose both sides leave 16 also leaves 16.
 * s631: ((P | P) + (P | P)) was 8. P is (5 >> 5) * (5 >> 5).
 * Each side is an or of two such muls and the inner or
 * already leaves 16. Adding 32 pops the struct, so the
 * sum used 8. 0 + 0 is 0 and 8 + 0 is 8. Kind 12 (or)
 * whose both sides leave 16 also leaves 16.
 * s632: ((P ^ P) + (P ^ P)) was 8. P is (5 >> 5) * (5 >> 5).
 * Each side is a xor of two such muls and the inner xor
 * already leaves 16. Adding 32 pops the struct, so the
 * sum used 8. 0 + 0 is 0 and 8 + 0 is 8. Kind 13 (xor)
 * whose both sides leave 16 also leaves 16.
 * The hole-walk cap stays 1024. Do not edit the .x.
 * s633: a VAR field plus EXPR_AS (kind 54), `r.state + 1 as u64`
 * and `r.state + 0x9e3779b97f4a7c15 as u64`. The right side
 * is not an i32 lit, not a VAR, and not a field, so every
 * arm above misses and the commutative tail returns -1.
 * Sub already emits this shape with push/pop. A local field
 * load does not leave a 32-byte hole. i32 field plus a VAR
 * stays on the clobber arm. Do not edit the .x.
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
extern int32_t try_inline_var_field_sum_binop_elf(void *arena, void *elf_ctx, int32_t left_ref,
                                                 int32_t right_ref, void *ctx, int32_t ta);
extern int32_t pipeline_asm_cmp_expr_lit_i32_at(void *arena, int32_t expr_ref, int32_t *out_imm);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern void glue_binop_var_slot_cache_invalidate_rbx(void);
extern void glue_binop_var_slot_cache_invalidate_rax(void);
extern int32_t backend_enc_mov_imm32_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t glue_emit_binop_add_rax_rbx_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                int32_t left_ref, int32_t right_ref, int32_t ta);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_field_access_base_ref(void *arena, int32_t fa_ref);
extern int32_t pipeline_expr_binop_left_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_right_ref_at(void *arena, int32_t expr_ref);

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

extern int32_t pipeline_expr_index_base_ref(void *arena, int32_t expr_ref);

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

/* FIELD of CALL/METHOD, or INDEX of that field. VAR fields stay off. */
static int32_t s462_call_value(void *arena, int32_t expr_ref) {
    if (s461_field_of_call(arena, expr_ref) != 0) {
        return 1;
    }
    return s463_index_of_call_field(arena, expr_ref);
}

/* Binop child. The egg commutative emit stub is the s295 loser. */
static int32_t s470_binop_child(void *arena, int32_t expr_ref) {
    int32_t ko;

    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    if (ko >= 4 && ko <= 21) {
        return 1;
    }
    return 0;
}

/* Leftover bytes of a call-index div tower. Same shape as the
 * sub twin, which is file-local. A div of two call-field indexes
 * leaves 16. An add, a sub, a shl, a shr, a mul, an and, an or,
 * or a xor whose both sides leave 16 also leaves 16.
 * depth is a cycle guard, not the hole-walk cap (that stays 1024).
 * PLATFORM: MACOS|DARWIN. */
static int32_t s593_calldiv_leftover_at(void *arena, int32_t expr_ref, int32_t depth) {
    int32_t ko;
    int32_t left_ref;
    int32_t right_ref;

    if (depth >= 32) {
        return 0;
    }
    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    /* Kind 7 is div. Both sides being call-field indexes leaves 16.
     * A call-field index divided by a literal also leaves 16.
     * A literal divided by a call-field index also leaves 16.
     * A local divided by a call-field index also leaves 16.
     * That div does not pop the call-field. The measured literal is 6.
     * The measured local on the left is 3. Do not clean 0 for that dividend.
     * A call-field index divided by a local already popped both
     * slots. Do not return 16 for that local. The add cleans 0.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 7) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s463_index_of_call_field(arena, left_ref) != 0) {
            if (s463_index_of_call_field(arena, right_ref) != 0) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, right_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                return 16;
            }
        }
        return 0;
    }
    /* Kind 8 is mod. A call-field index modulo a literal leaves 16.
     * A literal modulo a call-field index also leaves 16.
     * A local modulo a call-field index also leaves 16.
     * That mod does not pop the call-field. The measured literal is 4.
     * The measured local on the left is 4. Do not clean 0 for that dividend.
     * A call-field index modulo a local already popped both slots.
     * Do not return 16 for that local. The add cleans 0.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 8) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s463_index_of_call_field(arena, left_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, right_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                return 16;
            }
        }
        return 0;
    }
    /* Kind 4 is add. An add of two 16-byte leftovers leaves 16.
     * A call-field index added to a local also leaves 16.
     * A call-field index added to a literal also leaves 16.
     * A literal added to a call-field index also leaves 16.
     * A local added to a call-field index also leaves 16.
     * A xor leftover added to a local also leaves 16.
     * That xor has not popped. The measured local on the right is 0.
     * A xor leftover added to a literal also leaves 16.
     * That xor has not popped. The measured literal on the right is 0.
     * An and leftover added to a literal also leaves 16.
     * That and has not popped. The measured literal on the right is 0.
     * An and leftover added to a local also leaves 16.
     * That and has not popped. The measured local on the right is 0.
     * An or leftover added to a local also leaves 16.
     * That or has not popped. The measured local on the right is 0.
     * An or leftover added to a literal also leaves 16.
     * That or has not popped. The measured literal on the right is 0.
     * A mul leftover added to a local also leaves 16.
     * That mul has not popped. The measured local on the right is 0.
     * A mul leftover added to a literal also leaves 16.
     * That mul has not popped. The measured literal on the right is 0.
     * A sub leftover added to a local also leaves 16.
     * That sub has not popped. The measured local on the right is 0.
     * A sub leftover added to a literal also leaves 16.
     * That sub has not popped. The measured literal on the right is 0.
     * A div leftover added to a local also leaves 16.
     * That div has not popped. The divisor is the call-field.
     * The measured local on the right is 0. Do not return 16 when
     * the divisor is a local. That shape already popped.
     * A div leftover added to a literal also leaves 16.
     * That div has not popped. The divisor is the call-field.
     * The measured literal on the right is 0. Do not return 16 when
     * the divisor is a local. That shape already popped.
     * A mod leftover added to a local also leaves 16.
     * That mod has not popped. The modulus is the call-field.
     * Do not return 16 when the modulus is a local. That shape
     * already popped.
     * A mod leftover added to a literal also leaves 16.
     * That mod has not popped. The modulus is the call-field.
     * The measured literal on the right is 0. Do not return 16 when
     * the modulus is a local. That shape already popped.
     * A shl leftover added to a local also leaves 16.
     * That shl has not popped. The shift count is the call-field.
     * Do not return 16 when the shift count is a local. That shape
     * already popped.
     * A shl leftover added to a literal also leaves 16.
     * That shl has not popped. The shift count is the call-field.
     * The measured literal on the right is 0. Do not return 16 when
     * the shift count is a local. That shape already popped.
     * An add leftover added to a literal also leaves 16.
     * That add has not popped. The call-field sits on that add.
     * The measured literal on the right is 0. Do not clean 0 here.
     * A literal added to an add leftover also leaves 16.
     * That add has not popped. The call-field sits on that add.
     * The measured literal on the left is 0. Do not clean 0 here.
     * A literal added to a shl leftover also leaves 16.
     * That shl has not popped. The shift count is the call-field.
     * The measured literal on the left is 0. Do not return 16 when
     * the shift count is a local. That shape already popped.
     * A literal added to a mod leftover also leaves 16.
     * That mod has not popped. The modulus is the call-field.
     * The measured literal on the left is 0. Do not return 16 when
     * the modulus is a local. That shape already popped.
     * A literal added to a div leftover also leaves 16.
     * That div has not popped. The divisor is the call-field.
     * The measured literal on the left is 0. Do not return 16 when
     * the divisor is a local. That shape already popped.
     * A literal added to a mul leftover also leaves 16.
     * That mul has not popped. The call-field sits on that mul.
     * The measured literal on the left is 0. Do not clean 0 here.
     * A literal added to a sub leftover also leaves 16.
     * That sub has not popped. The call-field sits on that sub.
     * The measured literal on the left is 0. The measured local is 4.
     * Do not clean 0 here.
     * A literal added to an or leftover also leaves 16.
     * That or has not popped. The call-field sits on that or.
     * The measured literal on the left is 0. The measured local is 0.
     * Do not clean 0 here.
     * A literal added to an and leftover also leaves 16.
     * That and has not popped. The call-field sits on that and.
     * The measured literal on the left is 0. The measured local is 0.
     * Do not clean 0 here.
     * A literal added to a xor leftover also leaves 16.
     * That xor has not popped. The call-field sits on that xor.
     * The measured literal on the left is 0. The measured local is 0.
     * Do not clean 0 here.
     * An add leftover added to a local also leaves 16.
     * That add has not popped. The call-field sits on that add.
     * The measured local on the right is 0.
     * The inner add does not pop that slot. The measured literal is 0.
     * The call-field on the right stays live. The outer add otherwise
     * cleans 32, which drops the pushed left operand.
     * The measured local is 0. Do not clean 0 here. Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 4) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s593_calldiv_leftover_at(arena, left_ref, depth + 1) == 16) {
            if (s593_calldiv_leftover_at(arena, right_ref, depth + 1) == 16) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 13) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 11) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 12) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 6) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 5) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 7) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 8) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 9) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 4) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
        }
        if (s463_index_of_call_field(arena, left_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, right_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                return 16;
            }
        }
        if (s593_calldiv_leftover_at(arena, right_ref, depth + 1) == 16) {
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 5 is sub. A sub of two 16-byte leftovers leaves 16.
     * A call-field index minus a local also leaves 16.
     * A call-field index minus a literal also leaves 16.
     * A literal minus a call-field index also leaves 16.
     * A local minus a call-field index also leaves 16.
     * A xor leftover minus a local also leaves 16.
     * That xor has not popped. The measured local on the right is 0.
     * A xor leftover minus a literal also leaves 16.
     * That xor has not popped. The measured literal on the right is 0.
     * A shl leftover minus a local also leaves 16.
     * That shl has not popped. The shift count is the call-field.
     * Do not return 16 when the shift count is a local. That shape
     * already popped.
     * A shl leftover minus a literal also leaves 16.
     * That shl has not popped. The measured literal on the right is 0.
     * A mod leftover minus a local also leaves 16.
     * That mod has not popped. The modulus is the call-field.
     * Do not return 16 when the modulus is a local. That shape
     * already popped.
     * A mod leftover minus a literal also leaves 16.
     * That mod has not popped. The measured literal on the right is 0.
     * A div leftover minus a local also leaves 16.
     * That div has not popped. The divisor is the call-field.
     * Do not return 16 when the divisor is a local. That shape
     * already popped.
     * A div leftover minus a literal also leaves 16.
     * That div has not popped. The measured literal on the right is 0.
     * A mul leftover minus a local also leaves 16.
     * That mul has not popped. The measured local on the right is 0.
     * A mul leftover minus a literal also leaves 16.
     * That mul has not popped. The measured literal on the right is 0.
     * An and leftover minus a local also leaves 16.
     * That and has not popped. The measured local on the right is 0.
     * An and leftover minus a literal also leaves 16.
     * That and has not popped. The measured literal on the right is 0.
     * An or leftover minus a local also leaves 16.
     * That or has not popped. The measured local on the right is 0.
     * An or leftover minus a literal also leaves 16.
     * That or has not popped. The measured literal on the right is 0.
     * A sub leftover minus a local also leaves 16.
     * That sub has not popped. The measured local on the right is 0.
     * A sub leftover minus a literal also leaves 16.
     * That sub has not popped. The measured literal on the right is 0.
     * An add leftover minus a local also leaves 16.
     * That add has not popped. The measured local on the right is 0.
     * An add leftover minus a literal also leaves 16.
     * That add has not popped. The measured literal on the right is 0.
     * The sub does not pop that slot. The measured literal is 4.
     * The call-field on the right stays live. The add otherwise
     * cleans 32, which drops the pushed left operand.
     * The measured local on the right is 0. The measured local on the left is 4.
     * Do not clean 0 here. Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 5) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s593_calldiv_leftover_at(arena, left_ref, depth + 1) == 16) {
            if (s593_calldiv_leftover_at(arena, right_ref, depth + 1) == 16) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 13) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 9) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 8) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 7) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 6) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 11) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 12) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 5) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 4) {
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                    return 16;
                }
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                    return 16;
                }
            }
        }
        if (s463_index_of_call_field(arena, left_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, right_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                return 16;
            }
        }
        return 0;
    }
    /* Kind 9 is shl. A shl of two 16-byte leftovers leaves 16.
     * A call-field index shifted by a literal also leaves 16.
     * A literal shifted left by a call-field index also leaves 16.
     * A local shifted left by a call-field index also leaves 16.
     * That shl does not pop the call-field. The measured local is 0.
     * The shift count is the call-field. A call-field index shifted
     * by a local already popped both slots. Do not return 16 for
     * that shift-count local. The add cleans 0. Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 9) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s593_calldiv_leftover_at(arena, left_ref, depth + 1) == 16) {
            if (s593_calldiv_leftover_at(arena, right_ref, depth + 1) == 16) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, left_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, right_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                return 16;
            }
        }
        return 0;
    }
    /* Kind 10 is shr. A shr of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 10) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s593_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s593_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 6 is mul. A mul of two 16-byte leftovers leaves 16.
     * A call-field index multiplied by a local also leaves 16.
     * A call-field index multiplied by a literal also leaves 16.
     * A literal multiplied by a call-field index also leaves 16.
     * A local multiplied by a call-field index also leaves 16.
     * The mul does not pop that slot. The measured literal is 1.
     * The call-field on the right stays live. The add otherwise
     * cleans 32, which drops the pushed left operand.
     * The measured local on the right is 0. The measured local on the left is 1.
     * Do not clean 0 here. Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 6) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s593_calldiv_leftover_at(arena, left_ref, depth + 1) == 16) {
            if (s593_calldiv_leftover_at(arena, right_ref, depth + 1) == 16) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, left_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, right_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                return 16;
            }
        }
        return 0;
    }
    /* Kind 11 is and. An and of two 16-byte leftovers leaves 16.
     * A call-field index bitwise-anded with a local also leaves 16.
     * A call-field index bitwise-anded with a literal also leaves 16.
     * A literal bitwise-anded with a call-field index also leaves 16.
     * A local bitwise-anded with a call-field index also leaves 16.
     * The and does not pop that slot. The measured local is 1.
     * The call-field on the right stays live. The add otherwise
     * cleans 32, which drops the pushed left operand.
     * Do not clean 0 here. Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 11) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s593_calldiv_leftover_at(arena, left_ref, depth + 1) == 16) {
            if (s593_calldiv_leftover_at(arena, right_ref, depth + 1) == 16) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, left_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, right_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                return 16;
            }
        }
        return 0;
    }
    /* Kind 12 is or. An or of two 16-byte leftovers leaves 16.
     * A call-field index bitwise-ored with a local also leaves 16.
     * A call-field index bitwise-ored with a literal also leaves 16.
     * A literal bitwise-ored with a call-field index also leaves 16.
     * A local bitwise-ored with a call-field index also leaves 16.
     * The or does not pop that slot. The measured local is 0.
     * The call-field on the right stays live. The add otherwise
     * cleans 32, which drops the pushed left operand.
     * Do not clean 0 here. Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 12) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s593_calldiv_leftover_at(arena, left_ref, depth + 1) == 16) {
            if (s593_calldiv_leftover_at(arena, right_ref, depth + 1) == 16) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, left_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, right_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                return 16;
            }
        }
        return 0;
    }
    /* Kind 13 is xor. A xor of two 16-byte leftovers leaves 16.
     * A call-field index xor a local also leaves 16.
     * A call-field index xor a literal also leaves 16.
     * A literal xor a call-field index also leaves 16.
     * A local xor a call-field index also leaves 16.
     * The xor does not pop that slot. The measured local is 2.
     * The call-field on the right stays live. The add otherwise
     * cleans 32, which drops the pushed left operand.
     * Do not clean 0 here. Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 13) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s593_calldiv_leftover_at(arena, left_ref, depth + 1) == 16) {
            if (s593_calldiv_leftover_at(arena, right_ref, depth + 1) == 16) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, left_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
        }
        if (s463_index_of_call_field(arena, right_ref) != 0) {
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                return 16;
            }
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                return 16;
            }
        }
        return 0;
    }
    return 0;
}

/* Kind 9 shl of a call-field index and a local already popped
 * the call-field slot and the shift count. s470 would still
 * clean 32 because that left child is a call-field, and that
 * drops the pushed add left. This shape contributes 0.
 * The measured local is 0. Do not return 16. Do not add kind 10.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s702_shl_already_popped(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 9) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, left_ref) == 0) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, right_ref) != 3) {
        return 0;
    }
    return 1;
}

/* Kind 7 div of a call-field index and a local already popped
 * the call-field slot and the divisor. s470 would still clean 32
 * because that left child is a call-field, and that drops the
 * pushed add left. This shape contributes 0. The measured
 * divisor is 2. Do not return 16. Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s705_div_already_popped(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 7) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, left_ref) == 0) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, right_ref) != 3) {
        return 0;
    }
    return 1;
}

/* Kind 8 mod of a call-field index and a local already popped
 * the call-field slot and the modulus. s470 would still clean 32
 * because that left child is a call-field, and that drops the
 * pushed add left. This shape contributes 0. The measured
 * modulus is 2. Do not return 16. Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s706_mod_already_popped(void *arena, int32_t expr_ref) {
    int32_t left_ref;
    int32_t right_ref;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 8) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s463_index_of_call_field(arena, left_ref) == 0) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, right_ref) != 3) {
        return 0;
    }
    return 1;
}

/* An add of two locals leaves 16 when it is the left of
 * another add whose right is a call-field index.
 * Both measured locals are 0. 0 plus 0 is 0.
 * The call-field is 3. 0 plus 3 is 3.
 * Cleaning 32 pops the saved sum.
 * Add is commutative. Do not swap the operands.
 * The emitted order loads the right local, then the left.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s830_two_local_add(void *arena, int32_t expr_ref) {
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
    if (pipeline_expr_kind_ord_at(arena, right_ref) != 3) {
        return 0;
    }
    return 16;
}

/* A mul of two locals leaves 16 when it is the left of
 * an add whose right is a call-field index.
 * Both measured locals are 0. 0 times 0 is 0.
 * The call-field is 3. 0 plus 3 is 3.
 * Cleaning 32 pops the saved product.
 * Mul is commutative. Do not swap the operands.
 * The emitted order loads the right local, then the left.
 * The two-local add arm stays. Do not edit it.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s832_two_local_mul(void *arena, int32_t expr_ref) {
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
    if (pipeline_expr_kind_ord_at(arena, right_ref) != 3) {
        return 0;
    }
    return 16;
}

/* A sub of two locals leaves 16 when it is the left of
 * an add whose right is a call-field index.
 * Both measured locals are 0. 0 minus 0 is 0.
 * The difference is not negative.
 * The call-field is 3. 0 plus 3 is 3.
 * Cleaning 32 pops the saved difference.
 * Sub is not commutative. Do not swap the operands.
 * The emitted order loads the left local into x1,
 * then the right local into x0, then sub x0, x1, x0.
 * The two-local mul arm stays. Do not edit it.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s833_two_local_sub(void *arena, int32_t expr_ref) {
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
    if (pipeline_expr_kind_ord_at(arena, right_ref) != 3) {
        return 0;
    }
    return 16;
}

/* A bitwise-and of two locals leaves 16 when it is the left of
 * an add whose right is a call-field index.
 * Both measured locals are 0. 0 and 0 is 0.
 * The call-field is 3. 0 plus 3 is 3.
 * Cleaning 32 pops the saved result.
 * Bitwise-and is commutative. Do not swap the operands.
 * The emitted order loads the right local, then the left,
 * then and x0, x0, x1.
 * The two-local sub arm stays. Do not edit it.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s834_two_local_bitand(void *arena, int32_t expr_ref) {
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
    if (pipeline_expr_kind_ord_at(arena, right_ref) != 3) {
        return 0;
    }
    return 16;
}

/* A bitwise-or of two locals leaves 16 when it is the left of
 * an add whose right is a call-field index.
 * Both measured locals are 0. 0 or 0 is 0.
 * The call-field is 3. 0 plus 3 is 3.
 * Cleaning 32 pops the saved result.
 * Bitwise-or is commutative. Do not swap the operands.
 * The emitted order loads the right local, then the left,
 * then orr x0, x0, x1.
 * The two-local bitwise-and arm stays. Do not edit it.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s835_two_local_bitor(void *arena, int32_t expr_ref) {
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
    if (pipeline_expr_kind_ord_at(arena, right_ref) != 3) {
        return 0;
    }
    return 16;
}

/* A xor of two locals leaves 16 when it is the left of
 * an add whose right is a call-field index.
 * Both measured locals are 0. 0 xor 0 is 0.
 * The call-field is 3. 0 plus 3 is 3.
 * Cleaning 32 pops the saved result.
 * Xor is commutative. Do not swap the operands.
 * The emitted order loads the right local, then the left,
 * then eor x0, x0, x1.
 * The two-local bitwise-or arm stays. Do not edit it.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s836_two_local_bitxor(void *arena, int32_t expr_ref) {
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
    if (pipeline_expr_kind_ord_at(arena, right_ref) != 3) {
        return 0;
    }
    return 16;
}

/* A shl of two locals leaves 16 when it is the left of
 * an add whose right is a call-field index.
 * Both measured locals are 0. 0 shifted left by 0 is 0.
 * Shift count 0 is the identity.
 * The call-field is 3. 0 plus 3 is 3.
 * Cleaning 32 pops the saved result.
 * Shl is not commutative. Do not swap the operands.
 * The emitted order loads the right local into x1,
 * then the left local into x0, then mov x2, x1,
 * then lsl w0, w0, w2.
 * The later lsl immediate is the index scale. Do not edit it.
 * The two-local xor arm stays. Do not edit it.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s837_two_local_shl(void *arena, int32_t expr_ref) {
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
    if (pipeline_expr_kind_ord_at(arena, right_ref) != 3) {
        return 0;
    }
    return 16;
}

/* Right child nets sub sp, #32. The push is then at sp+32. */
static int32_t s470_right_drops_32(void *arena, int32_t expr_ref) {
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

/* FIELD whose base is a local VAR. Call and method fields stay on s461.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s582_field_of_var(void *arena, int32_t expr_ref) {
    int32_t base;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 44) {
        return 0;
    }
    base = pipeline_expr_field_access_base_ref(arena, expr_ref);
    if (base <= 0) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, base) != 3) {
        return 0;
    }
    return 1;
}

/* INDEX whose base is a field of a local VAR. Call indexes stay on s463.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s585_index_of_var_field(void *arena, int32_t expr_ref) {
    int32_t base;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 47) {
        return 0;
    }
    base = pipeline_expr_index_base_ref(arena, expr_ref);
    if (base <= 0) {
        return 0;
    }
    return s582_field_of_var(arena, base);
}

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
extern void glue_binop_var_slot_cache_clear(void);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_mul_imm_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t backend_enc_rax_plus_rbx_scale1_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
extern int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref);
extern int32_t glue_expr_type_is_ptr_c(void *arena, int32_t expr_ref);
extern int32_t glue_ptr_expr_pointee_byte_sz_c(void *arena, int32_t ptr_expr_ref);

/* Pointer add when the pointer or the offset is a VAR field.
 * The egg calls the s295 loser and returns -1. Locals and indexes
 * return 1 so the egg still emits them. 0 means this arm emitted.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s634_ptr_field_add(void *arena, void *elf_ctx, void *ctx,
                                  int32_t left_ref, int32_t right_ref, int32_t ta) {
    int32_t lp;
    int32_t rp;
    int32_t ptr_ref;
    int32_t off_ref;
    int32_t esz;
    int32_t lit_imm;
    int32_t scaled;
    int32_t lit_slot[1];

    lp = glue_expr_type_is_ptr_c(arena, left_ref);
    rp = glue_expr_type_is_ptr_c(arena, right_ref);
    if (lp == rp) {
        return 1;
    }
    if (lp != 0) {
        ptr_ref = left_ref;
        off_ref = right_ref;
    } else {
        ptr_ref = right_ref;
        off_ref = left_ref;
    }
    if (s582_field_of_var(arena, ptr_ref) == 0 &&
        s582_field_of_var(arena, off_ref) == 0) {
        return 1;
    }
    esz = glue_ptr_expr_pointee_byte_sz_c(arena, ptr_ref);
    if (esz <= 0) {
        return -1;
    }
    if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, ptr_ref, ctx, ta) != 0) {
        return -1;
    }
    glue_binop_var_slot_cache_invalidate_rax();
    lit_slot[0] = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, off_ref, &lit_slot[0]) != 0) {
        lit_imm = lit_slot[0];
        scaled = lit_imm;
        if (esz != 1) {
            scaled = lit_imm * esz;
        }
        glue_binop_var_slot_cache_invalidate_rbx();
        if (backend_enc_mov_imm32_to_rbx_arch(elf_ctx, scaled, ta) != 0) {
            return -1;
        }
    } else {
        if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, off_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (esz > 1 && backend_enc_mul_imm_to_rbx_arch(elf_ctx, esz, ta) != 0) {
            return -1;
        }
        if (backend_enc_pop_rax_arch(elf_ctx, ta) != 0) {
            return -1;
        }
    }
    if (backend_enc_rax_plus_rbx_scale1_arch(elf_ctx, ta) != 0) {
        return -1;
    }
    glue_binop_var_slot_cache_invalidate_rax();
    return 0;
}

int32_t pipeline_asm_emit_binop_add_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                         int32_t right_ref, void *ctx, int32_t ta) {
    int32_t lit_slot[1];
    int32_t lit_imm;
    int32_t vr;
    int32_t inl;
    int32_t mixed_rc;
    int32_t ptr_rc;
    int32_t first_ref;
    int32_t second_ref;
    int32_t drops;

    lit_slot[0] = 0;
    mixed_rc = glue_try_emit_mixed_f32_f64_arith_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta, 4);
    if (mixed_rc == 0) {
        return 0;
    }
    if (mixed_rc == -1) {
        return -1;
    }
    /* VAR-field pointer add. The egg emits the other operand, then
     * the field through the s295 loser, and returns -1. Locals and
     * indexes stay on the egg. PLATFORM: MACOS|DARWIN. */
    ptr_rc = s634_ptr_field_add(arena, elf_ctx, ctx, left_ref, right_ref, ta);
    if (ptr_rc == 0) {
        return 0;
    }
    if (ptr_rc == -1) {
        return -1;
    }
    ptr_rc = glue_try_emit_ptr_arith_scaled_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta, 0);
    if (ptr_rc == 0) {
        return 0;
    }
    if (ptr_rc == -1) {
        return -1;
    }
    inl = try_inline_var_field_sum_binop_elf(arena, elf_ctx, left_ref, right_ref, ctx, ta);
    if (inl != 0) {
        if (inl < 0) {
            return -1;
        }
        return 0;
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
        if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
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
        if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    /* Right VAR and a left that may clobber rbx: emit left fully, then load right. */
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
        if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    if (s462_call_value(arena, left_ref) != 0 && s462_call_value(arena, right_ref) != 0) {
        first_ref = left_ref;
        second_ref = right_ref;
        if (s463_index_of_call_field(arena, right_ref) != 0 &&
            s463_index_of_call_field(arena, left_ref) == 0) {
            first_ref = right_ref;
            second_ref = left_ref;
        }
        glue_binop_var_slot_cache_clear();
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, first_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, second_ref, ctx, ta) != 0) {
            return -1;
        }
        /* Both indexes subtract 32. The push is then at sp+32. */
        if (s463_index_of_call_field(arena, first_ref) != 0 &&
            s463_index_of_call_field(arena, second_ref) != 0) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta) != 0) {
                return -1;
            }
        }
        if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    /* Either child is a binop. Do not call the egg commutative tail. */
    if (s470_binop_child(arena, left_ref) != 0 || s470_binop_child(arena, right_ref) != 0) {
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
         * A div of two call-field indexes already cleaned its left
         * spill. The right index's stp is 16 bytes. Adding 32 pops
         * the saved quotient. A sub tower of those divs leaves
         * the same 16 at every depth. A shl of two such
         * leftovers leaves the same 16. A shr of two such
         * leftovers leaves the same 16. A mul of two such
         * leftovers leaves the same 16. An and of two such
         * leftovers leaves the same 16. An or of two such
         * leftovers leaves the same 16. A xor of two such
         * leftovers leaves the same 16. s479 still cleans 32. */
        drops = 0;
        if (s593_calldiv_leftover_at(arena, right_ref, 0) == 16) {
            drops = 16;
        } else if (s702_shl_already_popped(arena, right_ref) != 0) {
            /* The shift already removed its 16. Cleaning 16 or 32
             * here drops the pushed left operand. */
            drops = 0;
        } else if (s705_div_already_popped(arena, right_ref) != 0) {
            /* The div already removed its 16 and the divisor.
             * Cleaning 16 or 32 here drops the pushed left operand. */
            drops = 0;
        } else if (s706_mod_already_popped(arena, right_ref) != 0) {
            /* The mod already removed its 16 and the modulus.
             * Cleaning 16 or 32 here drops the pushed left operand. */
            drops = 0;
        } else {
            /* An add of two locals plus a call-field leaves 16.
             * 32 would pop the saved sum. Both locals are 0.
             * 0 plus 0 is 0. The field is 3. 0 plus 3 is 3.
             * Do not swap the operands. The shift arm stays.
             * PLATFORM: MACOS|DARWIN. */
            if (s830_two_local_add(arena, left_ref) == 16) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    drops = 16;
                }
            }
            /* A mul of two locals plus a call-field leaves 16.
             * 32 would pop the saved product. Both locals are 0.
             * 0 times 0 is 0. The field is 3. 0 plus 3 is 3.
             * Do not swap the operands. The two-local add arm stays.
             * PLATFORM: MACOS|DARWIN. */
            if (s832_two_local_mul(arena, left_ref) == 16) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    drops = 16;
                }
            }
            /* A sub of two locals plus a call-field leaves 16.
             * 32 would pop the saved difference. Both locals are 0.
             * 0 minus 0 is 0. The field is 3. 0 plus 3 is 3.
             * Do not swap the operands. The two-local mul arm stays.
             * PLATFORM: MACOS|DARWIN. */
            if (s833_two_local_sub(arena, left_ref) == 16) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    drops = 16;
                }
            }
            /* A bitwise-and of two locals plus a call-field leaves 16.
             * 32 would pop the saved result. Both locals are 0.
             * 0 and 0 is 0. The field is 3. 0 plus 3 is 3.
             * Do not swap the operands. The two-local sub arm stays.
             * PLATFORM: MACOS|DARWIN. */
            if (s834_two_local_bitand(arena, left_ref) == 16) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    drops = 16;
                }
            }
            /* A bitwise-or of two locals plus a call-field leaves 16.
             * 32 would pop the saved result. Both locals are 0.
             * 0 or 0 is 0. The field is 3. 0 plus 3 is 3.
             * Do not swap the operands. The two-local bitwise-and arm stays.
             * PLATFORM: MACOS|DARWIN. */
            if (s835_two_local_bitor(arena, left_ref) == 16) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    drops = 16;
                }
            }
            /* A xor of two locals plus a call-field leaves 16.
             * 32 would pop the saved result. Both locals are 0.
             * 0 xor 0 is 0. The field is 3. 0 plus 3 is 3.
             * Do not swap the operands. The two-local bitwise-or arm stays.
             * PLATFORM: MACOS|DARWIN. */
            if (s836_two_local_bitxor(arena, left_ref) == 16) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    drops = 16;
                }
            }
            /* A shl of two locals plus a call-field leaves 16.
             * 32 would pop the saved result. Both locals are 0.
             * 0 shifted left by 0 is 0. Shift count 0 is the identity.
             * The field is 3. 0 plus 3 is 3.
             * Do not swap the operands. The two-local xor arm stays.
             * The variable lsl is this shl. The lsl immediate is the index.
             * PLATFORM: MACOS|DARWIN. */
            if (s837_two_local_shl(arena, left_ref) == 16) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    drops = 16;
                }
            }
            if (drops == 0) {
                if (s470_right_drops_32(arena, right_ref) != 0) {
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
        if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    /* Two local fields, or one local field and one call field.
     * The loser tail cannot emit them. An index stays off this arm. */
    if ((s582_field_of_var(arena, left_ref) != 0 || s461_field_of_call(arena, left_ref) != 0) &&
        (s582_field_of_var(arena, right_ref) != 0 || s461_field_of_call(arena, right_ref) != 0)) {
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
        if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    /* Local field plus an index of a call field. Emit the index
     * first so its 32-byte drop sits under the push. */
    if (s582_field_of_var(arena, left_ref) != 0 &&
        s463_index_of_call_field(arena, right_ref) != 0) {
        glue_binop_var_slot_cache_clear();
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    /* Local index plus a call field. Emit the index first when it
     * is on the right, so a 32-byte drop sits under the push. */
    if ((s585_index_of_var_field(arena, left_ref) != 0 && s461_field_of_call(arena, right_ref) != 0) ||
        (s461_field_of_call(arena, left_ref) != 0 && s585_index_of_var_field(arena, right_ref) != 0)) {
        first_ref = left_ref;
        second_ref = right_ref;
        if (s585_index_of_var_field(arena, right_ref) != 0) {
            first_ref = right_ref;
            second_ref = left_ref;
        }
        glue_binop_var_slot_cache_clear();
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, first_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, second_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    /* Local field plus a local index. Emit the index first so its
     * 32-byte drop sits under the push. The other order already runs. */
    if (s582_field_of_var(arena, left_ref) != 0 &&
        s585_index_of_var_field(arena, right_ref) != 0) {
        glue_binop_var_slot_cache_clear();
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    /* VAR field plus EXPR_AS (kind 54): `r.state + 1 as u64`.
     * The commutative tail returns -1. Emit like the sub hostcc:
     * left, push, right, pop into rbx, then the existing add.
     * Add is commutative, so a cast on the left is the same
     * sequence. A local field load does not leave a 32-byte hole.
     * i32 field plus a VAR stays on the clobber arm above.
     * PLATFORM: MACOS|DARWIN. */
    if ((s582_field_of_var(arena, left_ref) != 0 &&
         pipeline_expr_kind_ord_at(arena, right_ref) == 54) ||
        (s582_field_of_var(arena, right_ref) != 0 &&
         pipeline_expr_kind_ord_at(arena, left_ref) == 54)) {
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
        if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    vr = glue_try_binop_commutative_rax_rbx_elf_c(arena, elf_ctx, left_ref, right_ref, ctx, ta);
    if (vr == 0) {
        if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        return 0;
    }
    if (vr == -1) {
        return -1;
    }
    if (glue_finish_binop_commutative_slow_rax_rbx_elf_c(arena, elf_ctx, left_ref, right_ref, ctx, ta) != 0) {
        return -1;
    }
    if (glue_emit_binop_add_rax_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
        return -1;
    }
    glue_binop_var_slot_cache_invalidate_rax();
    return 0;
}
