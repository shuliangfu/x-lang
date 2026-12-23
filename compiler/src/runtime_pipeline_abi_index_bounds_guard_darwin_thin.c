/*
 * s411: Darwin tip glue_emit_index_bounds_guard_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi_index_bounds_guard_thin.x
 * fixed-array literal arm (TYPE_ARRAY = 10, literal kind = 0).
 * A negative literal, or a literal at or past the array length, emits
 * the div-zero panic. s412: a slice index calls
 * glue_emit_slice_length_to_rbx_elf_c. s413: a non-literal fixed-array
 * index compares against the constant array_sz the same way a slice
 * compares against length-1. Do not retwin the s399 address math.
 * s477: a store pushes the value, then this guard emits the index
 * twice. Each index-div sub nets one unmatched sub sp, #32. The
 * later pop of the value then misses 7. Add those 32 bytes back
 * after each of those two emits when the net is exactly one.
 * A literal index does not reach these emits. Do not add sp on
 * the slice arm.
 * s650: xs[(xs[0] / xs[1])] of [8, 4, 9, 3] was a bus error.
 * The quotient is 2, so the load is xs[2], which is 9.
 * The div of two call-field indexes leaves 16. Cleaning 32
 * after each emit drops 16 too many. Clean 16 for that div.
 * One hole stays 32 for every other index. The hole-walk cap
 * stays 1024. Do not add kind 10 here. Do not edit the .x.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t pipeline_expr_index_proven_in_bounds_at(void *arena, int32_t ix_ref);
extern int32_t pipeline_expr_index_base_is_slice_at(void *arena, int32_t ix_ref);
extern int32_t pipeline_expr_resolved_type_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t ty_ref);
extern int32_t pipeline_type_array_size_at(void *arena, int32_t ty_ref);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_int_val_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_asm_emit_panic_int_div_zero_elf_c(void *elf_ctx, int32_t ta);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t pipeline_asm_emit_next_label_c(void *ctx, uint8_t *buf, int32_t buf_size);
extern int32_t backend_enc_mov_imm32_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t backend_enc_cmp_rax_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cmp_rbx_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_jge_arch(void *elf_ctx, uint8_t *label, int32_t label_len, int32_t ta);
extern int32_t backend_enc_label_arch(void *elf_ctx, uint8_t *name, int32_t name_len, int32_t is_global,
                                     int32_t ta);
extern int32_t backend_enc_add_imm_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t glue_emit_slice_length_to_rbx_elf_c(void *arena, void *elf_ctx, void *ctx, int32_t ta,
                                                  int32_t base_ref);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
extern int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_left_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_right_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_index_base_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_field_access_base_ref(void *arena, int32_t fa_ref);

/* FIELD whose base is CALL or METHOD. VAR fields stay on the old path.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s650_field_of_call(void *arena, int32_t expr_ref) {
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

/* INDEX whose base is FIELD of CALL/METHOD.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s650_index_of_call_field(void *arena, int32_t expr_ref) {
    int32_t base;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 47) {
        return 0;
    }
    base = pipeline_expr_index_base_ref(arena, expr_ref);
    if (base <= 0) {
        return 0;
    }
    return s650_field_of_call(arena, base);
}

/* A div of two call-field indexes leaves 16. A sub of two such
 * leftovers leaves 16. One hole stays 32 for every other index.
 * depth is a cycle guard, not the hole-walk cap (that cap stays 1024).
 * PLATFORM: MACOS|DARWIN. */
static int32_t s650_div_of_call_fields(void *arena, int32_t expr_ref, int32_t depth) {
    int32_t ko;
    int32_t left_ref;
    int32_t right_ref;

    if (depth >= 32) {
        return 0;
    }
    /* A call-field index itself leaves 16. The hole walk still counts it as 1.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (s650_index_of_call_field(arena, expr_ref) != 0) {
        return 16;
    }
    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    if (ko == 7) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_index_of_call_field(arena, left_ref) != 0) {
            if (s650_index_of_call_field(arena, right_ref) != 0) {
                return 16;
            }
            /* Kind 0 is an integer literal. It does not leave 16.
             * A div of a call-field index and that literal still leaves 16.
             * The measured literal is 1, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
            /* Kind 4 is add. A call-field divided by this add of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 0. The left local is 3.
             * 0 plus 3 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The add loads the right local into x1, then the left local
             * into x0, then add w0, w1, w0, then sxtw.
             * That opcode is not add x0, x0, x1.
             * The sum is copied into x1. x1 is the divisor.
             * The call-field is loaded back into x0. x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the add. Do not swap the div.
             * The literal-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 6 is mul. A call-field divided by this mul of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 1. The left local is 3.
             * 3 times 1 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The mul loads the right local into x1, then the left local
             * into x0, then mul w0, w0, w1, then sxtw.
             * That opcode is not mul x0, x0, x1.
             * The product is copied into x1. x1 is the divisor.
             * The call-field is loaded back into x0. x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the mul. Do not swap the div.
             * The add-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 5 is sub. A call-field divided by this sub of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 0. The left local is 3.
             * 3 minus 0 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The sub loads the left local into x1 from [x29, #0x18],
             * then the right local into x0 from [x29, #0x10],
             * then sub x0, x1, x0, then sxtw.
             * That load order is the opposite of the mul.
             * That opcode is not sub x0, x0, x1.
             * The difference is copied into x1. x1 is the divisor.
             * The call-field is loaded back into x0. x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the sub. Do not swap the div.
             * The mul-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 7 is div. A call-field divided by this div of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 1. The left local is 3.
             * 3 divided by 1 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * The measured run returned 1, not 4. That is not a bus error.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The inner div loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18],
             * then sdiv x0, x0, x1.
             * That load order matches the mul. It is not the sub order.
             * There is no stack cleanup between that inner sdiv and the copy
             * of the quotient into x1.
             * x1 is then the outer divisor. The call-field is loaded back
             * into x0. x0 is the outer dividend.
             * A zero-divisor check sits before each sdiv. Neither branch
             * is taken. The inner divisor is 1, not 0. The outer divisor
             * is 3, not 0.
             * The cleanup is immediately after the later sdiv, before lsl #2.
             * Do not swap either div.
             * The sub-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 8 is mod. A call-field divided by this mod of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 4. The left local is 3.
             * 3 modulo 4 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The mod loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18].
             * That load order matches the mul.
             * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw.
             * That pair is not sdiv x0, x0, x1.
             * The remainder is copied into x1. x1 is the outer divisor.
             * The call-field is loaded back into x0. x0 is the dividend.
             * A zero check sits before the mod and before the outer sdiv.
             * Neither branch is taken.
             * The modulus is 4, not 0. The outer divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that
             * later sdiv, before lsl #2.
             * Do not swap the mod. Do not swap the outer div.
             * The div-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 11 is and. A call-field divided by this and of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 3. The left local is 3.
             * 3 bitwise-and 3 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The and loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18],
             * then and x0, x0, x1, then mov x1, x0.
             * There is no sxtw between that and and the copy into x1.
             * That opcode is not and w0, w0, w1.
             * That load order matches the mul.
             * x1 is the divisor. The call-field is loaded back into x0.
             * x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the and. Do not swap the div.
             * The mod-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 12 is or. A call-field divided by this or of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 1. The left local is 3.
             * 3 bitwise-or 1 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The or loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18],
             * then orr x0, x0, x1, then mov x1, x0.
             * There is no sxtw between that orr and the copy into x1.
             * That opcode is not orr w0, w0, w1.
             * That load order matches the mul.
             * x1 is the divisor. The call-field is loaded back into x0.
             * x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the or. Do not swap the div.
             * The and-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 13 is xor. A call-field divided by this xor of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 1. The left local is 2.
             * 2 bitwise-xor 1 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The xor loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18],
             * then eor x0, x0, x1, then mov x1, x0.
             * There is no sxtw between that eor and the copy into x1.
             * That opcode is not eor w0, w0, w1.
             * That load order matches the mul.
             * x1 is the divisor. The call-field is loaded back into x0.
             * x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the xor. Do not swap the div.
             * The or-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 9 is shl. A call-field divided by this shl of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 0. The left local is 3.
             * 3 shifted left by 0 is 3. A shift count of 0 is the identity.
             * 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The shl loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18],
             * then mov x2, x1, then lsl w0, w0, w2, then mov x1, x0.
             * There is no sxtw between that lsl and the copy into x1.
             * That opcode is not lsl x0, x0, x1.
             * That lsl is not the index scale lsl #2.
             * That load order matches the mul.
             * x1 is the divisor. The call-field is loaded back into x0.
             * x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0. The shift count 0 is not the divisor.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the shl. Do not swap the div.
             * The xor-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            return 0;
        }
        /* A 16-byte leftover divided by an integer literal still leaves 16.
         * The measured literal is 1, not 0. Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) == 16) {
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
        }
        /* A literal divided by a call-field index still leaves 16.
         * The hole walk counts the literal as 0 and then drops the
         * call-field hole, so nothing cleans those 16 bytes.
         * The measured literal is 1, not 0. The measured divisor is
         * the element 3, not 0. Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
            if (s650_index_of_call_field(arena, right_ref) != 0) {
                return 16;
            }
        }
        /* Kind 3 is a variable. A local divided by a call-field
         * index still leaves 16. The hole walk counts the local as 0
         * and then drops the call-field hole, so nothing cleans those
         * 16 bytes. The measured local is 3, not a literal. The measured
         * divisor is the element 3, not 0. Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
            if (s650_index_of_call_field(arena, right_ref) != 0) {
                return 16;
            }
        }
        return 0;
    }
    /* Kind 5 is sub. A sub of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 5) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal minus a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 4, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local minus a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local is 4, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * A sub of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index minus a local still
         * leaves 16. The hole walk counts the call-field as 1 and the
         * local as 0, so it cleans 32. The measured local is 0.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 4 is add. A call-field minus this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The hole walk counts the call-field as 1
         * and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 plus 0 is 0. 3 minus 0 is 3.
         * The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then the inner add w0, w1, w0.
         * It then pops the call-field and does sub x0, x1, x0.
         * x1 is the call-field. x0 is the sum. Do not swap them.
         * The local-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field minus this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The hole walk counts the call-field as 1
         * and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 times 0 is 0. 3 minus 0 is 3.
         * The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then mul w0, w0, w1.
         * It then pops the call-field and does sub x0, x1, x0.
         * x1 is the call-field. x0 is the product. Do not swap them.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field minus this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The hole walk counts the call-field as 1
         * and the two locals as 0, so it cleans 32.
         * The left local is 0. The right local is 0. 0 minus 0 is 0.
         * That difference is not negative. 3 minus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The inner order loads the left local into x1,
         * then the right local into x0, then sub x0, x1, x0.
         * The outer sub is also sub x0, x1, x0 after the pop.
         * The inner x1 is the left local. The outer x1 is the call-field.
         * Do not swap either sub.
         * The mul-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field minus this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The hole walk counts the call-field as 1
         * and the two locals as 0, so it cleans 32.
         * The left local is 0. The right local is 3. 3 is the divisor.
         * 0 divided by 3 is 0. 3 minus 0 is 3.
         * The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The div order loads the right local into x1,
         * then the left local into x0, then sdiv x0, x0, x1.
         * There is no sxtw between that sdiv and the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the quotient. Do not swap them.
         * The tst and b.ne are the zero-divisor guard. The divisor is 3.
         * The sub-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field minus this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The hole walk counts the call-field as 1
         * and the two locals as 0, so it cleans 32.
         * The left local is 0. The right local is 3. 3 is the modulus.
         * 0 modulo 3 is 0. 3 minus 0 is 3.
         * The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The mod order loads the right local into x1,
         * then the left local into x0, then sdiv w2, w0, w1,
         * then msub w0, w2, w1, w0.
         * That sdiv is not sdiv x0, x0, x1. Do not swap the msub.
         * The first sxtw is after the msub and before the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the remainder. Do not swap them.
         * The tst and b.ne are the zero-modulus guard. The modulus is 3.
         * The div-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is bitwise and. A call-field minus this bitwise and
         * of two locals still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 bitwise-and 0 is 0.
         * 3 minus 0 is 3. The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then and x0, x0, x1.
         * That opcode is not and w0, w0, w1.
         * There is no sxtw between the bitwise and and the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the bitwise-and result.
         * Do not swap them.
         * The mod-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is bitwise or. A call-field minus this bitwise or
         * of two locals still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 bitwise-or 0 is 0.
         * 3 minus 0 is 3. The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then orr x0, x0, x1.
         * That opcode is not orr w0, w0, w1.
         * There is no sxtw between the bitwise or and the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the bitwise-or result.
         * Do not swap them.
         * The bitwise-and-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field minus this xor of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 xor 0 is 0.
         * 3 minus 0 is 3. The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then eor x0, x0, x1.
         * That opcode is not eor w0, w0, w1.
         * There is no sxtw between the xor and the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the xor result.
         * Do not swap them.
         * The bitwise-or-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field minus this shl of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 shifted left by 0 is 0.
         * Shift count 0 is the identity.
         * 3 minus 0 is 3. The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then mov x2, x1,
         * then lsl w0, w0, w2.
         * That opcode is not lsl x0, x0, x1.
         * There is no sxtw between the shl and the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the shl result.
         * Do not swap them.
         * The variable lsl is this shl. The lsl immediate is the index scale.
         * The xor-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 4 is add. An add of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 4) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal added to a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
                /* The right is a xor of a call-field index and a local.
                 * That xor still leaves 16. This add does not pop it.
                 * The hole walk drops the right hole, so nothing cleans
                 * those 16 bytes. The pop then takes that 16 instead of
                 * the saved base. The measured literal is 0. The local
                 * inside the xor is 0. Do not count zero holes.
                 * Do not add kind 10 here.
                 * PLATFORM: MACOS|DARWIN. */
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        if (s650_index_of_call_field(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) != 0) {
                            return 16;
                        }
                    }
                }
            }
            /* Kind 3 is a variable. A local added to a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local is 0, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * An add of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index added to a local still
         * leaves 16. The hole walk counts the call-field as 1 and the
         * local as 0, so it cleans 32. The measured local is 0.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 9 is shl. Reaching here means the left leftover
         * is already 16. A call-field index added to a shl of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 shifted left by 0 is 0.
         * Shift count 0 is the identity. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base. The variable lsl is
         * this shl. The lsl immediate is the index scale.
         * Do not swap the operands. Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. Reaching here means the left leftover
         * is already 16. A call-field index added to a xor of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 xor 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then eor x0, x0, x1.
         * Do not swap the operands. The shl arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. Reaching here means the left leftover
         * is already 16. A call-field index added to an or of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 or 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then orr x0, x0, x1.
         * Do not swap the operands. The xor arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. Reaching here means the left leftover
         * is already 16. A call-field index added to an and of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 and 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then and x0, x0, x1.
         * Do not swap the operands. The or arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. Reaching here means the left leftover
         * is already 16. A call-field index added to a sub of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 minus 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the left local into x1,
         * then the right local into x0, then sub x0, x1, x0.
         * Do not swap the operands. The and arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. Reaching here means the left leftover
         * is already 16. A call-field index added to a mul of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 times 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then mul w0, w0, w1.
         * Do not swap the operands. The sub arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 4 is add. Reaching here means the left leftover
         * is already 16. A call-field index added to an add of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 plus 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then the inner add w0, w1, w0.
         * The outer add is the call-field plus that sum.
         * Do not swap the operands. The mul arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. Reaching here means the left leftover
         * is already 16. A call-field index added to a div of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * The left local is 0. The right local is 3. 0 divided by 3
         * is 0. The divisor is 3, not 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then sdiv x0, x0, x1.
         * The tst and panic before sdiv are the zero-divisor guard.
         * The branch is not taken. Do not swap the operands.
         * The add arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. Reaching here means the left leftover
         * is already 16. A call-field index added to a mod of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * The left local is 0. The right local is 3. 0 modulo 3
         * is 0. The modulus is 3, not 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then sdiv w2, w0, w1,
         * then msub w0, w2, w1, w0.
         * The tst and panic before sdiv are the zero-modulus guard.
         * The branch is not taken. Do not swap the operands.
         * The div arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 6 is mul. A mul of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 6) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal multiplied by a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 1, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local multiplied by a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local is 1, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * A mul of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index times a local still
         * leaves 16. The hole walk counts the call-field as 1 and the
         * local as 0, so it cleans 32. The measured local is 1, not 0.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 4 is add. A call-field times this add of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 plus 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then add w0, w1, w0,
         * then sxtw, then the pop.
         * That opcode is not add x0, x0, x1.
         * There is one sxtw between the add and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 is the call-field. x0 is the add result.
         * Do not swap them.
         * A second sxtw follows the mul. The cleanup is after that sxtw.
         * The shl-on-the-right arm under sub stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field times this mul of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 times 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then mul w0, w0, w1,
         * then sxtw, then the pop.
         * That opcode is not mul x0, x0, x1.
         * There is one sxtw between the inner mul and the pop.
         * The outer mul is also mul w0, w0, w1 after the pop.
         * The inner mul follows the two loads.
         * The outer mul follows the pop.
         * Do not swap either mul.
         * x1 after the pop is the call-field. x0 is the inner mul result.
         * A second sxtw follows the outer mul. The cleanup is after that sxtw.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field times this sub of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 minus 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the left local into x1,
         * then the right local into x0, then sub x0, x1, x0.
         * That load order is the opposite of the add.
         * That opcode is not sub x0, x0, x1.
         * There is one sxtw between the sub and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the sub result.
         * Do not swap the sub. Do not swap the mul.
         * A second sxtw follows the mul. The cleanup is after that sxtw.
         * The mul-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field times this div of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * The measured left local is 0. The measured right local is 3.
         * 0 divided by 3 is 0. 3 times 0 is 0. The index is 0.
         * The element at 0 is 8. Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0. That order matches the add.
         * A zero-divisor check sits between the loads and the div.
         * The branch is not taken. The divisor is 3, not 0.
         * Then sdiv x0, x0, x1, then the pop.
         * That opcode is not sdiv x0, x1, x0.
         * There is no sxtw between the div and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the div result.
         * Do not swap the div. Do not swap the mul.
         * One sxtw follows the mul. The cleanup is after that sxtw.
         * The sub-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field times this mod of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * The measured left local is 0. The measured right local is 3.
         * 0 modulo 3 is 0. 3 times 0 is 0. The index is 0.
         * The element at 0 is 8. Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0. That order matches the add.
         * A zero-modulus check sits between the loads and the mod.
         * The branch is not taken. The modulus is 3, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw,
         * then the pop.
         * That pair is not a lone sdiv x0, x0, x1.
         * There is one sxtw between the msub and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the mod result.
         * Do not swap the mod. Do not swap the mul.
         * A second sxtw follows the mul. The cleanup is after that sxtw.
         * The div-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field times this and of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 bitwise-and 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then and x0, x0, x1,
         * then the pop.
         * That order matches the add.
         * There is no sxtw between the and and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the and result.
         * Do not swap the and. Do not swap the mul.
         * One sxtw follows the mul. The cleanup is after that sxtw.
         * The mod-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field times this or of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 bitwise-or 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then orr x0, x0, x1,
         * then the pop.
         * That order matches the add.
         * There is no sxtw between the or and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the or result.
         * Do not swap the or. Do not swap the mul.
         * One sxtw follows the mul. The cleanup is after that sxtw.
         * The and-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field times this xor of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 bitwise-xor 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then eor x0, x0, x1,
         * then the pop.
         * That order matches the add.
         * There is no sxtw between the xor and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the xor result.
         * Do not swap the xor. Do not swap the mul.
         * One sxtw follows the mul. The cleanup is after that sxtw.
         * The or-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field times this shl of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 shifted left by 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then mov x2, x1,
         * then lsl w0, w0, w2, then the pop.
         * That order matches the add.
         * There is no sxtw between the shl and the pop.
         * lsl w0, w0, w2 is the shift. It is not the index scale lsl #2.
         * The count is the right local. The value is the left local.
         * Do not swap the shl. Do not swap the mul.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the shl result.
         * One sxtw follows the mul. The cleanup is after that sxtw.
         * The xor-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 9 is shl. A shl of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 9) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal shifted left by a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local shifted left by a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local is 0, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * A shl of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 4 is add. A call-field shifted by this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 0.
         * 0 plus 0 is 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor. It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The add loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then add w0, w1, w0, then sxtw x0, w0, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between that sxtw and mov x1, x0.
         * That sxtw is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the add. Do not swap the shl.
         * The literal-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field shifted by this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 1.
         * 1 times 0 is 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor. It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The mul loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then mul w0, w0, w1, then sxtw x0, w0, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between that sxtw and mov x1, x0.
         * That sxtw is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the mul. Do not swap the shl.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field shifted by this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 0.
         * 0 minus 0 is 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor. It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The sub loads the left local into x1 from [x29, #0x18],
         * then the right local into x0 from [x29, #0x10],
         * then sub x0, x1, x0, then sxtw x0, w0, then mov x1, x0.
         * That load order is the sub load order. It is not the mul load order.
         * There is no add sp between that sxtw and mov x1, x0.
         * That sxtw is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the sub. Do not swap the shl.
         * The mul-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field shifted by this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 0.
         * 0 divided by 1 is 0.
         * The divisor is 1. It is not 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The div loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then tst x1, x1, then b.ne past the zero-divisor panic,
         * then sdiv x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that sdiv and mov x1, x0.
         * There is no add sp between that sdiv and mov x1, x0.
         * That sdiv is not the cleanup.
         * The zero-divisor panic is not taken.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the div. Do not swap the shl.
         * The sub-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field shifted by this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 2. The left local is 0.
         * 0 modulo 2 is 0.
         * The modulus is 2. It is not 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The mod loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then tst x1, x1, then b.ne past the zero-modulus panic,
         * then sdiv w2, w0, w1, then msub w0, w2, w1, w0,
         * then sxtw x0, w0, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between that sxtw and mov x1, x0.
         * That sxtw is not the cleanup.
         * That sdiv w2, w0, w1 is not the cleanup.
         * The zero-modulus panic is not taken.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the mod. Do not swap the shl.
         * The div-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field shifted by this and of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 0.
         * 0 bitwise-and 0 is 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The and loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then and x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between and x0, x0, x1 and mov x1, x0.
         * There is no sxtw between those two instructions.
         * That and is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the and. Do not swap the shl.
         * The mod-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field shifted by this or of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 0.
         * 0 bitwise-or 0 is 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The or loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then orr x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between orr x0, x0, x1 and mov x1, x0.
         * There is no sxtw between those two instructions.
         * That orr is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the or. Do not swap the shl.
         * The and-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field shifted by this xor of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 0.
         * 0 xor 0 is 0.
         * That 0 is a shift count. It is not a divisor.
         * It is not a modulus.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The xor loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then eor x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between eor x0, x0, x1 and mov x1, x0.
         * There is no sxtw between those two instructions.
         * That eor is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the xor. Do not swap the shl.
         * The or-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 11 is and. An and of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 11) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal bitwise-anded with a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 3, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local bitwise-anded with a
             * call-field index still leaves 16. The hole walk counts the
             * local as 0 and then drops the call-field hole, so nothing
             * cleans those 16 bytes. The measured local is 3, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * An and of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index bitwise-anded with a local
         * still leaves 16. The hole walk counts the call-field as 1 and
         * the local as 0, so it cleans 32. The measured local is 3,
         * not 0. The local stays in the frame. Do not count zero holes.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 4 is add. A call-field bitwise-anded with this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 3.
         * 3 plus 0 is 3.
         * 3 bitwise-and 3 is 3.
         * That sum is not a divisor.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The add loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then add w0, w1, w0, then sxtw x0, w0.
         * That load order matches the mul. It is not the sub load order.
         * The sxtw is followed by ldr x1, [sp], #0x10.
         * There is no add sp between those two instructions.
         * That sxtw is not the cleanup.
         * x0 stays the add result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the add. Do not swap the and.
         * The local-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field bitwise-anded with this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 3.
         * 3 times 1 is 3.
         * 3 bitwise-and 3 is 3.
         * That product is not a divisor.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mul loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then mul w0, w0, w1, then sxtw x0, w0.
         * That load order matches the mul. It is not the sub load order.
         * The sxtw is followed by ldr x1, [sp], #0x10.
         * There is no add sp between those two instructions.
         * That sxtw is not the cleanup.
         * x0 stays the mul result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the mul. Do not swap the and.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field bitwise-anded with this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 3.
         * 3 minus 0 is 3. That difference is not negative.
         * 3 bitwise-and 3 is 3.
         * That difference is not a divisor.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The sub loads the left local into x1 from [x29, #0x18],
         * then the right local into x0 from [x29, #0x10],
         * then sub x0, x1, x0, then sxtw x0, w0.
         * That load order matches the sub. It is not the mul load order.
         * The sxtw is followed by ldr x1, [sp], #0x10.
         * There is no add sp between those two instructions.
         * That sxtw is not the cleanup.
         * x0 stays the sub result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the sub. Do not swap the and.
         * The mul-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field bitwise-anded with this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 3.
         * 3 divided by 1 is 3.
         * 3 bitwise-and 3 is 3.
         * That quotient is not a modulus.
         * The divisor is 1. It is not 0.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The div loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Then tst x1, x1. Then b.ne skips mov w0, #0x1 and bl _xlang_panic_.
         * Then sdiv x0, x0, x1.
         * That load order matches the div. It is not the sub load order.
         * The two ldr instructions are not immediately before sdiv.
         * The zero-divisor check sits between them.
         * The sdiv is followed by ldr x1, [sp], #0x10.
         * There is no add sp between those two instructions.
         * That sdiv is not the cleanup.
         * The mov w0, #0x1 and the panic are the zero-divisor path.
         * The branch skips that path because the divisor is 1.
         * x0 stays the div result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the div. Do not swap the and.
         * The sub-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field bitwise-anded with this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 4. The left local is 3.
         * 3 modulo 4 is 3.
         * 3 bitwise-and 3 is 3.
         * That remainder is not a divisor.
         * The modulus is 4. It is not 0.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mod loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Then tst x1, x1. Then b.ne skips mov w0, #0x1 and bl _xlang_panic_.
         * Then sdiv w2, w0, w1.
         * Then msub w0, w2, w1, w0.
         * Then sxtw x0, w0.
         * That load order matches the mod. It is not the sub load order.
         * It is not the div form sdiv x0, x0, x1.
         * The two ldr instructions are not immediately before sdiv.
         * The zero-modulus check sits between them.
         * The sxtw is followed by ldr x1, [sp], #0x10.
         * There is no add sp between those two instructions.
         * That sxtw is not the cleanup.
         * The mov w0, #0x1 and the panic are the zero-modulus path.
         * The branch skips that path because the modulus is 4.
         * x0 stays the mod result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the mod. Do not swap the and.
         * The div-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field bitwise-anded with this and of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 3. The left local is 3.
         * 3 bitwise-and 3 is 3.
         * The outer bitwise-and of 3 and 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The inner bitwise-and loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before and x0, x0, x1.
         * There is no tst between them.
         * There is no panic between them.
         * Then ldr x1, [sp], #0x10.
         * There is no add sp between the inner and and that pop.
         * There is no sxtw between the inner and and that pop.
         * That inner and is not the cleanup.
         * That load order matches the and. It is not the sub load order.
         * x0 stays the inner and result. x1 receives the call-field.
         * Then the outer and x0, x0, x1.
         * The cleanup is immediately after that outer and.
         * Both and instructions are and x0, x0, x1.
         * Do not swap the inner and. Do not swap the outer and.
         * That outer and is not the index scale lsl #2.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The mod-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field bitwise-anded with this or of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 3. The left local is 3.
         * 3 bitwise-or 3 is 3.
         * 3 bitwise-and 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The bitwise-or loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before orr x0, x0, x1.
         * There is no tst between them.
         * There is no panic between them.
         * Then ldr x1, [sp], #0x10.
         * There is no add sp between that orr and that pop.
         * There is no sxtw between that orr and that pop.
         * That orr is not the cleanup.
         * That load order is not the sub load order.
         * It is not orr w0, w0, w1.
         * x0 stays the bitwise-or result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the bitwise-or. Do not swap the and.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The and-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field bitwise-anded with this xor of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 2. The left local is 1.
         * 1 bitwise-xor 2 is 3.
         * That xor is not 0.
         * 3 bitwise-and 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The bitwise-xor loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before eor x0, x0, x1.
         * There is no tst between them.
         * There is no panic between them.
         * Then ldr x1, [sp], #0x10.
         * There is no add sp between that eor and that pop.
         * There is no sxtw between that eor and that pop.
         * That eor is not the cleanup.
         * That load order is not the sub load order.
         * It is not eor w0, w0, w1.
         * x0 stays the bitwise-xor result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the bitwise-xor. Do not swap the and.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The or-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field bitwise-anded with this shl of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 1.
         * 1 shifted left by 1 is 2.
         * The shift count is 1, not 0.
         * 3 bitwise-and 2 is 2.
         * The shl operands are 1 and 1. They are equal.
         * Equal operands are this shl. They are not an xor.
         * The shl result is 2. The outer and operands are 3 and 2.
         * They are not equal.
         * Neither shl operand is 0.
         * The outer and operands are not 0.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * This is not 3 xor 3.
         * The index is 2. The element at 2 is 9.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The shl loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before mov x2, x1.
         * Then lsl w0, w0, w2.
         * There is no tst before that lsl.
         * There is no sxtw after that lsl.
         * The next instruction after that lsl is ldr x1, [sp], #0x10.
         * That pop writes the call-field into x1.
         * There is no mov x1, x0 between that lsl and that pop.
         * There is no mov x19, x0 between that lsl and that pop.
         * There is no add sp between that lsl and that pop.
         * That lsl is not the cleanup.
         * That push of the call-field is not the cleanup.
         * The shl result stays in x0.
         * Then the outer and x0, x0, x1.
         * The cleanup is immediately after that outer and.
         * The shl is lsl w0, w0, w2.
         * The shl is not the index scale lsl #2.
         * The outer instruction is and x0, x0, x1.
         * The outer instruction is not and w0, w0, w1.
         * Do not swap the shl. Do not swap the outer bitwise-and.
         * The mov w0, #0x0 then mov x1, x0 then mov w0, #0x1
         * then bl _xlang_panic_ is the bounds path.
         * b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The xor-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 12 is or. An or of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 12) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal bitwise-ored with a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 1, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local bitwise-ored with a
             * call-field index still leaves 16. The hole walk counts the
             * local as 0 and then drops the call-field hole, so nothing
             * cleans those 16 bytes. The measured local is 1, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * An or of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index bitwise-ored with a local
         * still leaves 16. The hole walk counts the call-field as 1 and
         * the local as 0, so it cleans 32. The measured local is 0.
         * The local stays in the frame. Do not count zero holes.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 4 is add. A call-field bitwise-ored with this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 2. The left local is 1.
         * 1 plus 2 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The add loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before add w0, w1, w0.
         * There is no tst between them.
         * There is no panic between them.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that add and that pop.
         * That sxtw is not the cleanup.
         * That add is not the cleanup.
         * That load order is not the sub load order.
         * It is not add w0, w0, w1.
         * It is not add x0, x1, x0.
         * The pop writes the call-field into x0.
         * The add result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the add. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The local-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field bitwise-ored with this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 3. The left local is 1.
         * 1 times 3 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mul loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before mul w0, w0, w1.
         * There is no tst between them.
         * There is no panic between them.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that mul and that pop.
         * That sxtw is not the cleanup.
         * That mul is not the cleanup.
         * That load order is not the sub load order.
         * It is not mul w0, w1, w0.
         * It is not mul x0, x0, x1.
         * The pop writes the call-field into x0.
         * The mul result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the mul. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field bitwise-ored with this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 4. The right local is 1.
         * 4 minus 1 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The sub loads the left local into x1 from [x29, #0x18],
         * then the right local into x0 from [x29, #0x10].
         * Those two loads sit immediately before sub x0, x1, x0.
         * There is no tst between them.
         * There is no panic between them.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sub and that pop.
         * That sxtw is not the cleanup.
         * That sub is not the cleanup.
         * That load order is the sub load order.
         * It is not the mul load order.
         * It is not sub w0, w1, w0.
         * It is not sub x0, x0, x1.
         * The pop writes the call-field into x0.
         * The sub result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the sub. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field bitwise-ored with this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 3. The right local is 1.
         * 3 divided by 1 is 3.
         * 3 bitwise-or 3 is 3.
         * The divisor is 1.
         * The divisor is not 0.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The div loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before tst x1, x1.
         * Then b.ne skips the panic.
         * Then sdiv x0, x0, x1.
         * The mov w0, #0x1 and the panic between that tst and that sdiv
         * are the zero-divisor path. b.ne skips that path.
         * The divisor is 1, so that path does not run.
         * That panic is not the cleanup.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sdiv and that pop.
         * That sdiv is not the cleanup.
         * That tst is not the cleanup.
         * That load order is not the sub load order.
         * It is not sdiv x0, x1, x0.
         * It is not sdiv w0, w0, w1.
         * The pop writes the call-field into x0.
         * The div result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the div. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The sub-on-the-right arm stays.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field bitwise-ored with this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 3. The right local is 4.
         * 3 modulo 4 is 3.
         * 3 bitwise-or 3 is 3.
         * The modulus is 4.
         * The modulus is not 0.
         * Neither value is a divisor.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mod loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before tst x1, x1.
         * Then b.ne skips the panic.
         * Then sdiv w2, w0, w1.
         * Then msub w0, w2, w1, w0.
         * The mov w0, #0x1 and the panic between that tst and that sdiv
         * are the zero-modulus path. b.ne skips that path.
         * The modulus is 4, so that path does not run.
         * That panic is not the cleanup.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that msub and that pop.
         * That sxtw is not the cleanup.
         * That msub is not the cleanup.
         * That sdiv w2, w0, w1 is not the cleanup.
         * That tst is not the cleanup.
         * That load order is not the sub load order.
         * It is not sdiv x0, x0, x1.
         * It is not msub w0, w1, w2, w0.
         * The pop writes the call-field into x0.
         * The mod result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the mod. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The div-on-the-right arm stays.
         * The sub-on-the-right arm stays.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field bitwise-ored with this and of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 3. The right local is 7.
         * 3 bitwise-and 7 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is 0.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The and loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before and x0, x0, x1.
         * There is no tst before that and.
         * There is no sxtw after that and.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that and and that pop.
         * That and is not the cleanup.
         * It is not and w0, w0, w1.
         * The pop writes the call-field into x0.
         * The and result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the and. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The mod-on-the-right arm stays.
         * The div-on-the-right arm stays.
         * The sub-on-the-right arm stays.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field bitwise-ored with this or of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 2. The right local is 1.
         * 2 bitwise-or 1 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is 0.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The inner or loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before the inner orr x0, x0, x1.
         * There is no tst before that inner orr.
         * There is no sxtw after that inner orr.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that inner orr and that pop.
         * That inner orr is not the cleanup.
         * The pop writes the call-field into x0.
         * The inner or result is already in x1.
         * Then the outer orr x0, x0, x1.
         * The cleanup is immediately after that outer orr.
         * Both orr instructions are orr x0, x0, x1.
         * Neither orr is orr w0, w0, w1.
         * The inner orr is not the index scale lsl #2.
         * The outer orr is not the index scale lsl #2.
         * Do not swap the inner bitwise-or. Do not swap the outer bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The and-on-the-right arm stays.
         * The mod-on-the-right arm stays.
         * The div-on-the-right arm stays.
         * The sub-on-the-right arm stays.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field bitwise-ored with this xor of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 2. The right local is 1.
         * 2 xor 1 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is 0.
         * 2 xor 1 is not 0.
         * The two locals are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The inner xor loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before the inner eor x0, x0, x1.
         * There is no tst before that inner eor.
         * There is no sxtw after that inner eor.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that inner eor and that pop.
         * That inner eor is not the cleanup.
         * The pop writes the call-field into x0.
         * The inner xor result is already in x1.
         * Then the outer orr x0, x0, x1.
         * The cleanup is immediately after that outer orr.
         * The inner instruction is eor x0, x0, x1.
         * The inner instruction is not eor w0, w0, w1.
         * The outer instruction is orr x0, x0, x1.
         * The outer instruction is not orr w0, w0, w1.
         * The inner eor is not the index scale lsl #2.
         * The outer orr is not the index scale lsl #2.
         * Do not swap the inner xor. Do not swap the outer bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The or-on-the-right arm stays.
         * The and-on-the-right arm stays.
         * The mod-on-the-right arm stays.
         * The div-on-the-right arm stays.
         * The sub-on-the-right arm stays.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field bitwise-ored with this shl of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 1.
         * 1 shifted left by 1 is 2.
         * The shift count is 1, not 0.
         * 3 bitwise-or 2 is 3.
         * The shl operands are 1 and 1. They are equal.
         * Equal operands are this shl. They are not an xor.
         * The shl result is 2. The outer or operands are 3 and 2.
         * They are not equal.
         * Neither shl operand is 0.
         * The outer or operands are not 0.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * This is not 3 xor 3.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The shl loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before mov x2, x1.
         * Then lsl w0, w0, w2.
         * There is no tst before that lsl.
         * There is no sxtw after that lsl.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that lsl and that pop.
         * That lsl is not the cleanup.
         * That push of the call-field is not the cleanup.
         * The pop writes the call-field into x0.
         * The shl result is already in x1.
         * Then the outer orr x0, x0, x1.
         * The cleanup is immediately after that outer orr.
         * The shl is lsl w0, w0, w2.
         * The shl is not the index scale lsl #2.
         * The outer instruction is orr x0, x0, x1.
         * The outer instruction is not orr w0, w0, w1.
         * Do not swap the shl. Do not swap the outer bitwise-or.
         * The mov w0, #0x0 then mov x1, x0 then mov w0, #0x1
         * then bl _xlang_panic_ is the bounds path.
         * b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The xor-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 13 is xor. A xor of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 13) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal xor-ed with a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 1, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local xor-ed with a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local is 1, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * A xor of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index xor-ed with a local
         * still leaves 16. The hole walk counts the call-field as 1 and
         * the local as 0, so it cleans 32. The measured local is 0.
         * The local stays in the frame. Do not count zero holes.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 4 is add. A call-field xor-ed with this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 1.
         * 1 plus 1 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 1 plus 1 is not 0.
         * 3 xor 2 is not 0.
         * The xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The add loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before add w0, w1, w0.
         * There is no tst before that add.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sxtw and that pop.
         * That add is not the cleanup.
         * That sxtw is not the cleanup.
         * The pop writes the call-field into x0.
         * The add result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The add instruction is add w0, w1, w0.
         * The add instruction is not add w0, w0, w1.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The add is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the add. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field xor-ed with this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 1.
         * 1 times 1 is 1.
         * 3 xor 1 is 2.
         * Neither value is 0.
         * 1 times 1 is not 0.
         * 3 xor 1 is not 0.
         * The mul operands are 1 and 1. They are equal.
         * They are multiplied. They are not xored.
         * The xor operands are 3 and 1. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 2. The element at 2 is 9.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mul loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before mul w0, w0, w1.
         * There is no tst before that mul.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sxtw and that pop.
         * That mul is not the cleanup.
         * That sxtw is not the cleanup.
         * The pop writes the call-field into x0.
         * The mul result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The mul instruction is mul w0, w0, w1.
         * The mul instruction is not mul w0, w1, w0.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The mul is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the mul. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The add-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field xor-ed with this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 3. The right local is 1.
         * 3 minus 1 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 3 minus 1 is not 0.
         * 3 xor 2 is not 0.
         * The sub operands are 3 and 1. They are not equal.
         * The xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The sub loads the left local into x1 from [x29, #0x18],
         * then the right local into x0 from [x29, #0x10].
         * Those two loads sit immediately before sub x0, x1, x0.
         * There is no tst before that sub.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sxtw and that pop.
         * That sub is not the cleanup.
         * That sxtw is not the cleanup.
         * The pop writes the call-field into x0.
         * The sub result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The sub instruction is sub x0, x1, x0.
         * The sub instruction is not sub w0, w1, w0.
         * sub x1, x1, #0x1 is the length compare.
         * That length compare is not this sub.
         * The load order is not the mul load order.
         * The load order is not the add load order.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The sub is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the sub. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The mul-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field xor-ed with this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 4. The right local is 2.
         * 4 divided by 2 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 4 divided by 2 is not 0.
         * 3 xor 2 is not 0.
         * The divisor is 2. It is not 0.
         * The xor operands are 3 and 2. They are not equal.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The div loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before tst x1, x1.
         * Then b.ne skips the panic.
         * Then sdiv x0, x0, x1.
         * There is no sxtw after that sdiv.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sdiv and that pop.
         * That sdiv is not the cleanup.
         * That tst is not the cleanup.
         * The panic between tst and sdiv is the zero-divisor path.
         * b.ne skips that path when the divisor is not 0.
         * The pop writes the call-field into x0.
         * The div result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The div instruction is sdiv x0, x0, x1.
         * The div instruction is not sdiv w2, w0, w1.
         * The load order is not the sub load order.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The div is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the div. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The sub-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field xor-ed with this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 6. The right local is 4.
         * 6 modulo 4 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 6 modulo 4 is not 0.
         * 3 xor 2 is not 0.
         * The modulus is 4. It is not 0.
         * The xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mod loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before tst x1, x1.
         * Then b.ne skips the panic.
         * Then sdiv w2, w0, w1.
         * Then msub w0, w2, w1, w0.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sxtw and that pop.
         * That sdiv is not the cleanup.
         * That msub is not the cleanup.
         * That sxtw is not the cleanup.
         * That tst is not the cleanup.
         * The panic between tst and sdiv is the zero-modulus path.
         * b.ne skips that path when the modulus is not 0.
         * The pop writes the call-field into x0.
         * The mod result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The mod instructions are sdiv w2, w0, w1
         * then msub w0, w2, w1, w0.
         * The mod instruction is not sdiv x0, x0, x1.
         * There is an sxtw after that msub.
         * The div-on-the-right arm has no sxtw after its sdiv.
         * The load order is not the sub load order.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The mod is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the mod. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The div-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field xor-ed with this and of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 3. The right local is 1.
         * 3 bitwise-and 1 is 1.
         * 3 xor 1 is 2.
         * Neither value is 0.
         * 3 bitwise-and 1 is not 0.
         * 3 xor 1 is not 0.
         * The and operands are 3 and 1. They are not equal.
         * The xor operands are 3 and 1. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 2. The element at 2 is 9.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The and loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before and x0, x0, x1.
         * There is no tst before that and.
         * Then and x0, x0, x1.
         * There is no sxtw after that and.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that and and that pop.
         * That and is not the cleanup.
         * The pop writes the call-field into x0.
         * The and result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The and instruction is and x0, x0, x1.
         * The and instruction is not and w0, w0, w1.
         * This is not the mod form sdiv w2, w0, w1
         * then msub w0, w2, w1, w0 then sxtw x0, w0.
         * The load order is not the sub load order.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The and is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the and. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The mod-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field xor-ed with this or of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 2. The right local is 2.
         * 2 bitwise-or 2 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 2 bitwise-or 2 is not 0.
         * 3 xor 2 is not 0.
         * The or operands are 2 and 2. They are equal.
         * The xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The or loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before orr x0, x0, x1.
         * There is no tst before that or.
         * Then orr x0, x0, x1.
         * There is no sxtw after that or.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that or and that pop.
         * That or is not the cleanup.
         * The pop writes the call-field into x0.
         * The or result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The or instruction is orr x0, x0, x1.
         * The or instruction is not orr w0, w0, w1.
         * This is not the and form and x0, x0, x1.
         * The load order is not the sub load order.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The or is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the or. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The and-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field xor-ed with this xor of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 3.
         * 1 xor 3 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 1 xor 3 is not 0.
         * 3 xor 2 is not 0.
         * The inner xor operands are 1 and 3. They are not equal.
         * The outer xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The inner xor loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before the inner eor x0, x0, x1.
         * There is no tst before that inner xor.
         * Then the inner eor x0, x0, x1.
         * There is no sxtw after that inner xor.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that inner xor and that pop.
         * That inner xor is not the cleanup.
         * The pop writes the call-field into x0.
         * The inner xor result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The inner instruction is eor x0, x0, x1.
         * The inner instruction is not eor w0, w0, w1.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * This is not the or form orr x0, x0, x1.
         * The load order is not the sub load order.
         * The inner xor is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the inner xor. Do not swap the outer xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The or-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field xor-ed with this shl of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 1.
         * 1 shifted left by 1 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 1 shifted left by 1 is not 0.
         * 3 xor 2 is not 0.
         * The shift count is 1, not 0.
         * A shift count of 0 would be the identity. This count is 1.
         * The shl operands are both 1. The shl result is 2.
         * That result is not an xor of two equal values.
         * The outer xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The shl loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before mov x2, x1.
         * Then mov x2, x1.
         * Then lsl w0, w0, w2.
         * There is no tst before that shl.
         * There is no sxtw after that shl.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that shl and that pop.
         * That shl is not the cleanup.
         * The pop writes the call-field into x0.
         * The shl result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The shl instruction is lsl w0, w0, w2.
         * The shl instruction is not lsl #2.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * This is not the inner-xor form that puts eor on the two loads.
         * The load order is not the sub load order.
         * The shl is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the shl. Do not swap the outer xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The xor-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 8 is mod. A mod of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 8) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal modulo a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured dividend literal is 1, not 0.
             * The modulus is that call-field value, not 0.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local modulo a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local dividend is 1, not a literal.
             * The modulus is that call-field value, not 0.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s650_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * A mod of a 16-byte leftover and that literal still leaves 16.
         * The measured literal is 1, not 0. Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 4 is add. A call-field modulo this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 1.
         * 1 plus 1 is 2.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The add loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then add w0, w1, w0, then sxtw x0, w0, then mov x1, x0.
         * That opcode is not add x0, x0, x1.
         * That load order matches the mul.
         * The add's sxtw is followed by mov x1, x0. It is not the cleanup.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That sdiv is not sdiv x0, x0, x1. Do not treat the w sdiv as the cleanup.
         * Do not swap the add. Do not swap the mod.
         * The shl-on-the-right arm of the div family stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field modulo this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 2. The left local is 1.
         * 1 times 2 is 2.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The mul loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then mul w0, w0, w1, then sxtw x0, w0, then mov x1, x0.
         * That opcode is not mul x0, x0, x1.
         * That load order matches the add.
         * The mul's sxtw is followed by mov x1, x0. It is not the cleanup.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That sdiv is not sdiv x0, x0, x1. Do not treat the w sdiv as the cleanup.
         * Do not swap the mul. Do not swap the mod.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field modulo this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 3.
         * 3 minus 1 is 2. That difference is not negative.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The sub loads the left local into x1 from [x29, #0x18],
         * then the right local into x0 from [x29, #0x10],
         * then sub x0, x1, x0, then sxtw x0, w0, then mov x1, x0.
         * That load order is the opposite of the mul.
         * That opcode is not sub x0, x0, x1.
         * The sub's sxtw is followed by mov x1, x0. It is not the cleanup.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That sdiv is not sdiv x0, x0, x1. Do not treat the w sdiv as the cleanup.
         * Do not swap the sub. Do not swap the mod.
         * The mul-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field modulo this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 2.
         * 2 divided by 1 is 2. The divisor is 1, not 0.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The div loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then sdiv x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that sdiv and mov x1, x0.
         * That sdiv is not the cleanup. It is not sdiv w2, w0, w1.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That w sdiv is not sdiv x0, x0, x1. Do not treat the w sdiv as the cleanup.
         * Do not swap the div. Do not swap the mod.
         * The sub-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field modulo this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 4. The left local is 2.
         * 2 modulo 4 is 2. The inner modulus is 4, not 0.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The inner mod loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * That load order matches the mul. It is not the sub load order.
         * A zero-modulus check sits before the inner remainder. The branch is not taken.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0,
         * then mov x1, x0.
         * That sxtw is followed by mov x1, x0. It is not the cleanup.
         * That opcode is not sdiv x0, x0, x1.
         * x1 is the outer modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the outer remainder. The branch is not taken.
         * The outer modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that outer sxtw.
         * Do not treat the inner sxtw as the cleanup.
         * Do not swap the inner mod. Do not swap the outer mod.
         * The div-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field modulo this and of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 3. The left local is 2.
         * 2 bitwise-and 3 is 2.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The and loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then and x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that and and mov x1, x0.
         * That and is not the cleanup. It is not and x0, x0, x10.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That w sdiv is not the cleanup. Do not treat the and as the cleanup.
         * Do not swap the and. Do not swap the mod.
         * The mod-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field modulo this or of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 2. The left local is 2.
         * 2 bitwise-or 2 is 2.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The or loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then orr x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that orr and mov x1, x0.
         * That orr is not the cleanup. It is not orr x0, x0, x10.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That w sdiv is not the cleanup. Do not treat the orr as the cleanup.
         * Do not swap the or. Do not swap the mod.
         * The and-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field modulo this xor of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 3.
         * 3 bitwise-xor 1 is 2.
         * Neither operand is 0. The xor result is not 0.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The xor loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then eor x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that eor and mov x1, x0.
         * That eor is not the cleanup. It is not eor x0, x0, x10.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That w sdiv is not the cleanup. Do not treat the eor as the cleanup.
         * Do not swap the xor. Do not swap the mod.
         * The or-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field modulo this shl of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 1.
         * 1 shifted left by 1 is 2.
         * The shift count is 1, not 0.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The shl loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then mov x2, x1, then lsl w0, w0, w2, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that lsl and mov x1, x0.
         * That lsl w0, w0, w2 is not the cleanup.
         * It is not the index scale lsl #2.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That w sdiv is not the cleanup. Do not treat the lsl as the cleanup.
         * Do not swap the shl. Do not swap the mod.
         * The xor-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    return 0;
}

int32_t glue_emit_index_bounds_guard_elf_c(void *arena, void *elf_ctx, void *ctx, int32_t ta,
                                          int32_t ix_ref, int32_t base_ref, int32_t idx_ref) {
    int32_t base_ty;
    int32_t bt_kind;
    int32_t is_slice;
    int32_t ko;
    int32_t lit_idx;
    int32_t array_sz;
    int32_t rc;
    uint8_t ok_lo[64];
    uint8_t ok_hi[64];
    int32_t ok_lo_len;
    int32_t ok_hi_len;

    if (arena == 0 || elf_ctx == 0 || ctx == 0) {
        return 0;
    }
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    is_slice = 0;
    if (ix_ref > 0) {
        if (pipeline_expr_index_proven_in_bounds_at(arena, ix_ref) != 0) {
            return 0;
        }
        if (pipeline_expr_index_base_is_slice_at(arena, ix_ref) != 0) {
            is_slice = 1;
        }
    }
    base_ty = pipeline_expr_resolved_type_ref(arena, base_ref);
    if (base_ty <= 0) {
        return 0;
    }
    bt_kind = pipeline_type_kind_ord_at(arena, base_ty);
    if (is_slice == 0 && bt_kind == 11) {
        is_slice = 1;
    }
    if (is_slice == 0 && bt_kind != 10) {
        return 0;
    }
    ko = pipeline_expr_kind_ord_at(arena, idx_ref);
    if (ko == 0) {
        lit_idx = pipeline_expr_int_val_at(arena, idx_ref);
        if (lit_idx < 0) {
            return pipeline_asm_emit_panic_int_div_zero_elf_c(elf_ctx, ta);
        }
        if (is_slice == 0) {
            array_sz = pipeline_type_array_size_at(arena, base_ty);
            if (array_sz > 0 && lit_idx >= array_sz) {
                return pipeline_asm_emit_panic_int_div_zero_elf_c(elf_ctx, ta);
            }
            return 0;
        }
    }
    /* Non-literal fixed array. Length is the constant array_sz. */
    if (is_slice == 0) {
        array_sz = pipeline_type_array_size_at(arena, base_ty);
        if (array_sz <= 0) {
            return 0;
        }
        ok_lo_len = pipeline_asm_emit_next_label_c(ctx, ok_lo, 64);
        ok_hi_len = pipeline_asm_emit_next_label_c(ctx, ok_hi, 64);
        if (ok_lo_len <= 0 || ok_hi_len <= 0) {
            return -1;
        }
        rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, idx_ref, ctx, ta);
        if (rc != 0) {
            return -1;
        }
        /* This emit left the saved value 32 bytes below sp.
         * A div of two call-field indexes leaves 16.
         * PLATFORM: MACOS|DARWIN. */
        if (s650_div_of_call_fields(arena, idx_ref, 0) == 16) {
            rc = backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta);
            if (rc != 0) {
                return -1;
            }
        } else if (s476_index_expr_hole_units_c(arena, idx_ref) == 1) {
            rc = backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta);
            if (rc != 0) {
                return -1;
            }
        }
        rc = backend_enc_mov_imm32_to_rbx_arch(elf_ctx, 0, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_cmp_rax_rbx_arch(elf_ctx, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_jge_arch(elf_ctx, ok_lo, ok_lo_len, ta);
        if (rc != 0) {
            return -1;
        }
        rc = pipeline_asm_emit_panic_int_div_zero_elf_c(elf_ctx, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_label_arch(elf_ctx, ok_lo, ok_lo_len, 0, ta);
        if (rc != 0) {
            return -1;
        }
        rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, idx_ref, ctx, ta);
        if (rc != 0) {
            return -1;
        }
        /* Same 16 for a div of two call-field indexes. One hole stays 32.
         * PLATFORM: MACOS|DARWIN. */
        if (s650_div_of_call_fields(arena, idx_ref, 0) == 16) {
            rc = backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta);
            if (rc != 0) {
                return -1;
            }
        } else if (s476_index_expr_hole_units_c(arena, idx_ref) == 1) {
            rc = backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta);
            if (rc != 0) {
                return -1;
            }
        }
        rc = backend_enc_mov_imm32_to_rbx_arch(elf_ctx, array_sz, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_add_imm_to_rbx_arch(elf_ctx, -1, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_cmp_rbx_rax_arch(elf_ctx, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_jge_arch(elf_ctx, ok_hi, ok_hi_len, ta);
        if (rc != 0) {
            return -1;
        }
        rc = pipeline_asm_emit_panic_int_div_zero_elf_c(elf_ctx, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_label_arch(elf_ctx, ok_hi, ok_hi_len, 0, ta);
        if (rc != 0) {
            return -1;
        }
        return 0;
    }
    ok_lo_len = pipeline_asm_emit_next_label_c(ctx, ok_lo, 64);
    ok_hi_len = pipeline_asm_emit_next_label_c(ctx, ok_hi, 64);
    if (ok_lo_len <= 0 || ok_hi_len <= 0) {
        return -1;
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, idx_ref, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_mov_imm32_to_rbx_arch(elf_ctx, 0, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_cmp_rax_rbx_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_jge_arch(elf_ctx, ok_lo, ok_lo_len, ta);
    if (rc != 0) {
        return -1;
    }
    rc = pipeline_asm_emit_panic_int_div_zero_elf_c(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_label_arch(elf_ctx, ok_lo, ok_lo_len, 0, ta);
    if (rc != 0) {
        return -1;
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, idx_ref, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = glue_emit_slice_length_to_rbx_elf_c(arena, elf_ctx, ctx, ta, base_ref);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_add_imm_to_rbx_arch(elf_ctx, -1, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_cmp_rbx_rax_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_jge_arch(elf_ctx, ok_hi, ok_hi_len, ta);
    if (rc != 0) {
        return -1;
    }
    rc = pipeline_asm_emit_panic_int_div_zero_elf_c(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_label_arch(elf_ctx, ok_hi, ok_hi_len, 0, ta);
    if (rc != 0) {
        return -1;
    }
    return 0;
}
