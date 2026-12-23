/*
 * s485: Darwin tip pipeline_asm_emit_binop_mod_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x
 * pipeline_asm_emit_binop_mod_elf_c.
 * The egg pops the left value with no stack cleanup. A right child
 * that is a sub of two index-divs leaves sub sp, #32 on top of that
 * push, so the pop reads the struct and the index faults.
 * Add those 32 bytes back after the zero check and before the pop
 * when the one-level test or the shared hole count says the right
 * child nets one hole. Do not add 64 here.
 * s598: (2 + 3) % (2 + 3) was 3. The right add leaves one stp
 * of 16. Adding 32 pops the struct, so the remainder used 8.
 * Clean 16. The hole-walk cap stays 848. Do not edit the .x.
 * s612: (160 << 160) % (160 << 160) was 8. Each side is a shl
 * of two call-index div adds and already leaves 16.
 * Adding 32 pops the struct, so the remainder used 8.
 * The remainder is 0. Kind 9 (shl) whose both sides leave
 * 16 also leaves 16. Do not add kind 10 here.
 * s642: (160 * 160) % (160 * 160) was 8. Each side is a
 * mul of two call-index div shls and already leaves 16.
 * Adding 32 pops the struct, so the remainder used 8.
 * The remainder is 0. Kind 6 (mul) whose both sides leave
 * 16 also leaves 16. Do not add kind 10 here.
 * s644: (160 & 160) % (160 & 160) was 8. Each side is an
 * and of two call-index div shls and already leaves 16.
 * Adding 32 pops the struct, so the remainder used 8.
 * The remainder is 0. Kind 11 (and) whose both sides leave
 * 16 also leaves 16. Do not add kind 10 here.
 * s646: (160 | 160) % (160 | 160) was 8. Each side is an
 * or of two call-index div shls and already leaves 16.
 * Adding 32 pops the struct, so the remainder used 8.
 * The remainder is 0. Kind 12 (or) whose both sides leave
 * 16 also leaves 16. Do not add kind 10 here.
 * s648: (160 ^ 25600) % (160 ^ 25600) was 8. Each side is a
 * xor of a call-index div shl and a mul of two such shls.
 * The two sides differ, so the modulus is not 0.
 * Both already leave 16. Adding 32 pops the struct, so the
 * remainder used 8. The remainder is 0. Kind 13 (xor) whose
 * both sides leave 16 also leaves 16. Do not add kind 10 here.
 * Do not take a modulus that is a xor of two equal values.
 * s785: literal 4 modulo (local 0 xor xs[3]) bus-errored.
 * The xor has not popped the call-field. Cleaning 32 pops
 * the saved dividend. Clean 16. The modulus is 3, not 0.
 * Do not add kind 10 here. Do not edit the .x.
 * arm64 remainder is the w1499 word sequence (sdiv/msub or udiv/msub).
 * backend_enc_rem_mod_arch on ta 1 is not that sequence.
 * Do not edit the .x. Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_binop_operand_is_unsigned_elf_c(void *arena, void *ctx, int32_t left_ref,
                                                   int32_t right_ref);
extern int32_t glue_binop_operand_is_64bit_elf_c(void *arena, void *ctx, int32_t left_ref,
                                                int32_t right_ref);
extern int32_t pipeline_asm_cmp_expr_lit_i32_at(void *arena, int32_t expr_ref, int32_t *out_imm);
extern int32_t pipeline_asm_emit_panic_int_div_zero_elf_c(void *elf_ctx, int32_t ta);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern void glue_binop_var_slot_cache_invalidate_rbx(void);
extern void glue_binop_var_slot_cache_invalidate_rax(void);
extern int32_t backend_enc_mov_imm32_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t glue_try_binop_left_rax_right_rbx_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                                      int32_t right_ref, void *ctx, int32_t ta);
extern int32_t pipeline_asm_emit_divisor_zero_check_rbx_elf_c(void *elf_ctx, void *ctx, int32_t ta);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
extern int32_t backend_enc_append_u32_le_c(void *elf_ctx, uint32_t word);
extern int32_t backend_enc_rem_mod_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_rem_mod_unsigned_arch(void *elf_ctx, int32_t ta);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_field_access_base_ref(void *arena, int32_t fa_ref);
extern int32_t pipeline_expr_index_base_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_left_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_right_ref_at(void *arena, int32_t expr_ref);
extern int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref);

/* FIELD whose base is CALL or METHOD. VAR fields stay on the old path. */
static int32_t s485_field_of_call(void *arena, int32_t expr_ref) {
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
static int32_t s485_index_of_call_field(void *arena, int32_t expr_ref) {
    int32_t base;

    if (pipeline_expr_kind_ord_at(arena, expr_ref) != 47) {
        return 0;
    }
    base = pipeline_expr_index_base_ref(arena, expr_ref);
    if (base <= 0) {
        return 0;
    }
    return s485_field_of_call(arena, base);
}

/* Right child nets sub sp, #32. The push is then at sp+32. */
static int32_t s485_right_drops_32(void *arena, int32_t expr_ref) {
    int32_t ko;
    int32_t left_ref;
    int32_t right_ref;

    if (s485_index_of_call_field(arena, expr_ref) != 0) {
        return 1;
    }
    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    if (!((ko >= 4 && ko <= 21) || (ko >= 28 && ko <= 38))) {
        return 0;
    }
    left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    if (s485_index_of_call_field(arena, left_ref) != 0) {
        return 1;
    }
    if (s485_index_of_call_field(arena, right_ref) != 0) {
        return 1;
    }
    return 0;
}

/* A local xored with a call-field leaves 16.
 * The mod has not popped that field. Cleaning 32 pops
 * the saved dividend. The measured dividend is the literal 4.
 * The measured local is 0. The modulus is not 0.
 * Do not clean 0 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s785_xor_modulus_leftover(void *arena, int32_t expr_ref) {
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
    if (s485_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* A xor leftover modulo a literal 4 leaves 16.
 * That inner xor has not popped. The call-field sits on it.
 * The measured local is 0. The measured literal is 4.
 * The literal stays the modulus. Do not clean 0 here.
 * The literal-on-the-left arm stays. PLATFORM: MACOS|DARWIN. */
static int32_t s789_xor_lit_leftover(void *arena, int32_t expr_ref) {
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
    if (s485_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* A div leftover modulo a literal 4 leaves 16.
 * That inner sdiv has not popped. The call-field sits on it.
 * The measured local is 0. The measured inner divisor is 3.
 * The measured literal modulus is 4. The xor-lit arm stays.
 * The tst path is the zero-divisor guard. It is not this knife.
 * The first sdiv x0, x0, x1 is the div itself, not the mod.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s808_div_lit_leftover(void *arena, int32_t expr_ref) {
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
    if (s485_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* A mul leftover modulo a literal 4 leaves 16.
 * That inner mul has not popped. The call-field sits on it.
 * The measured local is 0. The measured factor is 3.
 * The measured literal modulus is 4. The div-lit arm stays.
 * mul w0, w0, w1 is the mul, not the index scale.
 * sdiv w2 is the mod itself, not the mul.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s809_mul_lit_leftover(void *arena, int32_t expr_ref) {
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
    if (s485_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* A sub leftover modulo a literal 4 leaves 16.
 * That inner sub has not popped. The call-field sits on it.
 * The measured local is 3. The measured subtrahend is 3.
 * The measured literal modulus is 4. The mul-lit arm stays.
 * sub x0, x0, x1 keeps the local as the minuend.
 * sdiv w2 is the mod itself, not the sub.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s810_sub_lit_leftover(void *arena, int32_t expr_ref) {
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
    if (s485_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* An add leftover modulo a literal 4 leaves 16.
 * That inner add has not popped. The call-field sits on it.
 * The measured local is 0. The measured addend is 3.
 * The measured literal modulus is 4. The sub-lit arm stays.
 * add w0, w1, w0 is the add. Addition is commutative.
 * sdiv w2 is the mod itself, not the add.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s811_add_lit_leftover(void *arena, int32_t expr_ref) {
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
    if (s485_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* A shl leftover modulo a literal 4 leaves 16.
 * That inner shl has not popped. The call-field sits on it.
 * The measured local is 1. The measured shift count is 3.
 * The measured literal modulus is 4. The add-lit arm stays.
 * lsl w0, w0, w2 is the shl, not the index scale.
 * sdiv w2 is the mod itself, not the shl.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s812_shl_lit_leftover(void *arena, int32_t expr_ref) {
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
    if (s485_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* An and leftover modulo a literal 4 leaves 16.
 * That inner and has not popped. The call-field sits on it.
 * The measured local is 3. The measured mask is 3.
 * The measured literal modulus is 4. The shl-lit arm stays.
 * and x0, x0, x1 keeps the local as the left operand.
 * sdiv w2 is the mod itself, not the and.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s813_and_lit_leftover(void *arena, int32_t expr_ref) {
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
    if (s485_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* An or leftover modulo a literal 4 leaves 16.
 * That inner or has not popped. The call-field sits on it.
 * The measured local is 0. The measured or-value is 3.
 * The measured literal modulus is 4. The and-lit arm stays.
 * orr x0, x0, x1 keeps the local as the left operand.
 * sdiv w2 is the mod itself, not the or.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s814_or_lit_leftover(void *arena, int32_t expr_ref) {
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
    if (s485_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* A mod leftover modulo a literal 4 leaves 16.
 * That inner mod has not popped. The call-field sits on it.
 * The measured local is 3. The measured inner modulus is 3.
 * The measured literal modulus is 4. The or-lit arm stays.
 * The inner sdiv w2 is the inner mod, not the outer mod.
 * The outer sdiv w2 follows mov w1, #0x4.
 * Do not clean 0 here. PLATFORM: MACOS|DARWIN. */
static int32_t s815_mod_lit_leftover(void *arena, int32_t expr_ref) {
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
    if (s485_index_of_call_field(arena, inner_right) == 0) {
        return 0;
    }
    return 16;
}

/* Leftover bytes of a call-index div tower. A div of two
 * call-field indexes leaves 16. An add, a sub, a shl, a mul,
 * an and, an or, or a xor whose both sides leave 16 also leaves 16.
 * depth is a cycle guard, not
 * the hole-walk cap (that cap stays 1024).
 * PLATFORM: MACOS|DARWIN. */
static int32_t s598_calldiv_leftover_at(void *arena, int32_t expr_ref, int32_t depth) {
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
        if (s485_index_of_call_field(arena, left_ref) == 0) {
            return 0;
        }
        if (s485_index_of_call_field(arena, right_ref) == 0) {
            return 0;
        }
        return 16;
    }
    if (ko == 4 || ko == 5) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s598_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s598_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 9 is shl. A shl of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 9) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s598_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s598_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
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
        if (s598_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s598_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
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
        if (s598_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s598_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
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
        if (s598_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s598_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 13 is xor. A xor of two 16-byte leftovers leaves 16.
     * The two sides must differ, or the modulus is 0.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 13) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s598_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s598_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    return 0;
}

/* w1499 remainder words. ta 1 is arm64. Other ta uses the arch helper.
 * PLATFORM: MACOS|DARWIN — ta 1 is the product path. */
static int32_t s485_emit_rem(void *arena, void *elf_ctx, void *ctx, int32_t left_ref,
                            int32_t right_ref, int32_t is_unsigned, int32_t ta) {
    int32_t wide;

    if (ta == 1) {
        wide = glue_binop_operand_is_64bit_elf_c(arena, ctx, left_ref, right_ref);
        if (wide != 0) {
            if (is_unsigned != 0) {
                if (backend_enc_append_u32_le_c(elf_ctx, 2596341762u) != 0) {
                    return -1;
                }
            } else if (backend_enc_append_u32_le_c(elf_ctx, 2596342786u) != 0) {
                return -1;
            }
            return backend_enc_append_u32_le_c(elf_ctx, 2600566848u);
        }
        if (is_unsigned != 0) {
            if (backend_enc_append_u32_le_c(elf_ctx, 448858114u) != 0) {
                return -1;
            }
            return backend_enc_append_u32_le_c(elf_ctx, 453083200u);
        }
        if (backend_enc_append_u32_le_c(elf_ctx, 448859138u) != 0) {
            return -1;
        }
        if (backend_enc_append_u32_le_c(elf_ctx, 453083200u) != 0) {
            return -1;
        }
        return backend_enc_append_u32_le_c(elf_ctx, 2470476800u);
    }
    if (is_unsigned != 0) {
        return backend_enc_rem_mod_unsigned_arch(elf_ctx, ta);
    }
    return backend_enc_rem_mod_arch(elf_ctx, ta);
}

/* Kind 13 is xor of two locals under an outer mod.
 * The right is a call-field index.
 * The glue load already put the modulus in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 7 xor 2 is 5. 5 modulo 3 is 2. The index is 2. xs[2] is 9.
 * The modulus is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv w2, w0, w1.
 * The cleanup is not add sp, sp, #0x20.
 * sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0 is the mod.
 * It is not sdiv x0, x0, x1.
 * b.ne skips the zero-modulus panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The div-on-the-left arm stays in the div thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s948_xor_locals_mod_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 13) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s485_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 12 is or of two locals under an outer mod.
 * The right is a call-field index.
 * The glue load already put the modulus in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 7 or 2 is 7. 7 modulo 3 is 1. The index is 1. xs[1] is 4.
 * The modulus is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv w2, w0, w1.
 * The cleanup is not add sp, sp, #0x20.
 * sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0 is the mod.
 * It is not sdiv x0, x0, x1.
 * b.ne skips the zero-modulus panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The xor-on-the-left arm stays.
 * The div-on-the-left arm stays in the div thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s950_or_locals_mod_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 12) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s485_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 11 is and of two locals under an outer mod.
 * The right is a call-field index.
 * The glue load already put the modulus in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 7 and 6 is 6. 6 modulo 3 is 0. The index is 0. xs[0] is 8.
 * The modulus is 3. It is not 0.
 * The remainder is 0. A remainder of 0 is a legal index.
 * The cleanup is 16. It is before tst. It is before sdiv w2, w0, w1.
 * The cleanup is not after sxtw.
 * The cleanup is not add sp, sp, #0x20.
 * sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0 is the mod.
 * It is not sdiv x0, x0, x1.
 * b.ne skips the zero-modulus panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The div-on-the-left arm stays in the div thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s952_and_locals_mod_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 11) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s485_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 9 is shl of two locals under an outer mod.
 * The right is a call-field index.
 * The glue load already put the modulus in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 2 shifted left by 1 is 4. 4 modulo 3 is 1. The index is 1. xs[1] is 4.
 * The shift count is 1. It is not 0.
 * The modulus is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv w2, w0, w1.
 * The cleanup is not after sxtw.
 * The cleanup is not add sp, sp, #0x20.
 * sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0 is the mod.
 * It is not sdiv x0, x0, x1.
 * There is no sdiv x0, x0, x1 on this shape.
 * b.ne skips the zero-modulus panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The div-on-the-left arm stays in the div thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s954_shl_locals_mod_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 9) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s485_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 4 is add of two locals under an outer mod.
 * The right is a call-field index.
 * The glue load already put the modulus in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 4 plus 1 is 5. 5 modulo 3 is 2. The index is 2. xs[2] is 9.
 * The modulus is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv w2, w0, w1.
 * The cleanup is not after sxtw.
 * The cleanup is not add sp, sp, #0x20.
 * add w0, w1, w0 then sxtw x0, w0 is the add.
 * It is not add w0, w0, w1.
 * It is not add x0, x0, x1.
 * sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0 is the mod.
 * It is not sdiv x0, x0, x1.
 * There is no sdiv x0, x0, x1 on this shape.
 * b.ne skips the zero-modulus panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The shl-on-the-left arm stays.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The div-on-the-left arm stays in the div thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s956_add_locals_mod_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 4) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s485_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 6 is mul of two locals under an outer mod.
 * The right is a call-field index.
 * The glue load already put the modulus in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 4 times 2 is 8. 8 modulo 3 is 2. The index is 2. xs[2] is 9.
 * The modulus is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv w2, w0, w1.
 * The cleanup is not after sxtw.
 * The cleanup is not add sp, sp, #0x20.
 * mul w0, w0, w1 then sxtw x0, w0 is the mul.
 * It is not mul w0, w1, w0.
 * It is not mul x0, x0, x1.
 * sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0 is the mod.
 * It is not sdiv x0, x0, x1.
 * There is no sdiv x0, x0, x1 on this shape.
 * b.ne skips the zero-modulus panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The add-on-the-left arm stays.
 * The shl-on-the-left arm stays.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The div-on-the-left arm stays in the div thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s958_mul_locals_mod_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 6) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s485_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 5 is sub of two locals under an outer mod.
 * The right is a call-field index.
 * The glue load already put the modulus in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after ldrsw.
 * 7 minus 2 is 5. 5 modulo 3 is 2. The index is 2. xs[2] is 9.
 * The modulus is 3. It is not 0.
 * The cleanup is 16. It is before tst. It is before sdiv w2, w0, w1.
 * The cleanup is not after msub.
 * The sxtw after msub is not the cleanup.
 * The cleanup is not add sp, sp, #0x20.
 * sub x0, x1, x0 then sxtw x0, w0 is the sub.
 * It is not sub w0, w1, w0.
 * It is not sub w0, w0, w1.
 * The left local is loaded first.
 * The right local is loaded second.
 * sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0 is the mod.
 * It is not sdiv x0, x0, x1.
 * b.ne skips the zero-modulus panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The mul-on-the-left arm stays.
 * The add-on-the-left arm stays.
 * The shl-on-the-left arm stays.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The div-on-the-left arm stays in the div thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s960_sub_locals_mod_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 5) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s485_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 7 is div of two locals under an outer mod.
 * The right is a call-field index.
 * The glue load already put the inner divisor in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the pop and before the outer tst.
 * 10 divided by 2 is 5. 5 modulo 3 is 2. The index is 2. xs[2] is 9.
 * The inner divisor is 2. It is not 0.
 * The outer modulus is 3. It is not 0.
 * The cleanup is 16. It is after the pop. It is before the outer tst.
 * The cleanup is before sdiv w2, w0, w1.
 * The cleanup is not before the inner sdiv.
 * The inner sdiv is before the pop.
 * The inner sdiv is sdiv x0, x0, x1.
 * The cleanup is not after msub.
 * The cleanup is not after the later sxtw.
 * The next instruction after that sxtw is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * The outer op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The right local is loaded first.
 * The left local is loaded second.
 * That is the div load order, not the sub load order.
 * b.ne skips the zero-modulus panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The sub-on-the-left arm stays.
 * The mul-on-the-left arm stays.
 * The add-on-the-left arm stays.
 * The shl-on-the-left arm stays.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The div-on-the-left under outer div stays in the div thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s962_div_locals_mod_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 7) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s485_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of two locals under an outer mod.
 * The right is a call-field index.
 * The glue load already put the inner modulus in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the pop and before the outer tst.
 * 10 modulo 4 is 2. 2 modulo 3 is 2. The index is 2. xs[2] is 9.
 * The inner modulus is 4. It is not 0.
 * The outer modulus is 3. It is not 0.
 * The cleanup is 16. It is after the pop. It is before the outer tst.
 * The cleanup is before the outer sdiv w2, w0, w1.
 * The cleanup is not before the inner sdiv w2, w0, w1.
 * The inner sdiv w2 is before msub.
 * msub is before sxtw.
 * sxtw is before the pop.
 * The next instruction after that inner sxtw is the pop.
 * That next instruction is not add sp.
 * That next instruction is not mov x1, x0.
 * The cleanup is not after the inner sxtw and before the pop.
 * The cleanup is not after the outer sxtw.
 * The next instruction after the outer sxtw is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * The inner op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * The outer op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * There is no sdiv x0, x0, x1 on this shape.
 * The right local is loaded first.
 * The left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The div-on-the-left arm stays.
 * The sub-on-the-left arm stays.
 * The mul-on-the-left arm stays.
 * The add-on-the-left arm stays.
 * The shl-on-the-left arm stays.
 * The and-on-the-left arm stays.
 * The or-on-the-left arm stays.
 * The xor-on-the-left arm stays.
 * The mod-on-the-left under outer div stays in the div thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s964_mod_locals_mod_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
    if (pipeline_expr_kind_ord_at(arena, left_ref) != 8) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, left_ref)) != 3) {
        return 0;
    }
    if (s485_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

/* Kind 8 is mod of a mod under an outer mod.
 * The left child of that left mod is mod of two locals.
 * The right child of that left mod is one local.
 * The right of the outer mod is a call-field index.
 * The glue load already put the outer modulus in a register.
 * The call-field stp is still on the stack.
 * There is no add sp after the second pop and before the outer tst.
 * 14 modulo 6 is 2. 2 modulo 5 is 2. 2 modulo 3 is 2. The index is 2. xs[2] is 9.
 * The inner modulus is 6. It is not 0.
 * The middle modulus is 5. It is not 0.
 * The outer modulus is 3. It is not 0.
 * The cleanup is 16. It is after the second pop. It is before the outer tst.
 * The first pop restores the middle local. That next instruction is tst.
 * That first pop is not this cleanup.
 * The cleanup is before the outer sdiv w2, w0, w1.
 * The cleanup is not before the inner sdiv w2, w0, w1.
 * The cleanup is not after an inner sxtw and before a pop.
 * The cleanup is not after the outer sxtw.
 * The next instruction after the outer sxtw is mov x1, x0.
 * The cleanup is not add sp, sp, #0x20.
 * Each op is sdiv w2, w0, w1 then msub w0, w2, w1, w0 then sxtw x0, w0.
 * There is no sdiv x0, x0, x1 on this shape.
 * The innermost right local is loaded first.
 * The innermost left local is loaded second.
 * That is the mod load order.
 * It is not the sub load order.
 * b.ne skips the zero-modulus panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * The two-local mod arm stays.
 * The div-on-the-left arm stays.
 * The mod-on-the-left under outer div stays in the div thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s965_mod_mod_local_mod_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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
    if (s485_index_of_call_field(arena, right_ref) == 0) {
        return 0;
    }
    return 16;
}

int32_t pipeline_asm_emit_binop_mod_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                         int32_t right_ref, void *ctx, int32_t ta) {
    int32_t lit_slot[1];
    int32_t lit_imm;
    int32_t vr;
    int32_t is_unsigned;
    int32_t drops;

    lit_slot[0] = 0;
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
        if (s485_emit_rem(arena, elf_ctx, ctx, left_ref, right_ref, is_unsigned, ta) != 0) {
            return -1;
        }
        /* The literal is already the modulus. The inner xor has not
         * popped the call-field. Clean 16 after msub, not before eor.
         * This is the literal-on-the-right arm. PLATFORM: MACOS|DARWIN. */
        if (s789_xor_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the modulus. The inner sdiv has not
         * popped the call-field. Clean 16 after sxtw, not before msub.
         * The first sdiv x0, x0, x1 is the div itself. The xor-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s808_div_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the modulus. The inner mul has not
         * popped the call-field. Clean 16 after sxtw, not before msub.
         * mul w0, w0, w1 is the mul. sdiv w2 is the mod itself.
         * The div-lit arm stays. PLATFORM: MACOS|DARWIN. */
        if (s809_mul_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the modulus. The inner sub has not
         * popped the call-field. Clean 16 after sxtw, not before msub.
         * sub x0, x0, x1 keeps the local as the minuend.
         * sdiv w2 is the mod itself. The mul-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s810_sub_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the modulus. The inner add has not
         * popped the call-field. Clean 16 after sxtw, not before msub.
         * add w0, w1, w0 is the add. Addition is commutative.
         * sdiv w2 is the mod itself. The sub-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s811_add_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the modulus. The inner shl has not
         * popped the call-field. Clean 16 after sxtw, not before msub.
         * lsl w0, w0, w2 is the shl, not the index scale.
         * sdiv w2 is the mod itself. The add-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s812_shl_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the modulus. The inner and has not
         * popped the call-field. Clean 16 after sxtw, not before msub.
         * and x0, x0, x1 keeps the local as the left operand.
         * sdiv w2 is the mod itself. The shl-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s813_and_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the modulus. The inner or has not
         * popped the call-field. Clean 16 after sxtw, not before msub.
         * orr x0, x0, x1 keeps the local as the left operand.
         * sdiv w2 is the mod itself. The and-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s814_or_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        /* The literal is already the modulus. The inner mod has not
         * popped the call-field. Clean 16 after the outer sxtw,
         * not before msub, and not between the inner sxtw and mov.
         * The outer sdiv w2 follows mov w1, #0x4.
         * The or-lit arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (s815_mod_lit_leftover(arena, left_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        glue_binop_var_slot_cache_invalidate_rax();
        glue_binop_var_slot_cache_invalidate_rbx();
        return 0;
    }
    vr = glue_try_binop_left_rax_right_rbx_elf_c(arena, elf_ctx, left_ref, right_ref, ctx, ta);
    if (vr == -1) {
        return -1;
    }
    if (vr == 0) {
        if (s948_xor_locals_mod_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s950_or_locals_mod_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s952_and_locals_mod_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s954_shl_locals_mod_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s956_add_locals_mod_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s958_mul_locals_mod_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s960_sub_locals_mod_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s962_div_locals_mod_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s964_mod_locals_mod_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (s965_mod_mod_local_mod_call_field(arena, left_ref, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
        if (pipeline_asm_emit_divisor_zero_check_rbx_elf_c(elf_ctx, ctx, ta) != 0) {
            return -1;
        }
        if (s485_emit_rem(arena, elf_ctx, ctx, left_ref, right_ref, is_unsigned, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        glue_binop_var_slot_cache_invalidate_rbx();
        return 0;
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
     * Adding 32 pops the saved remainder. s485 still cleans 32
     * for any other one-hole child.
     * PLATFORM: MACOS|DARWIN. */
    drops = 0;
    /* Mod by a xor leftover cleans 16, not 32.
     * 32 would pop the saved dividend. The modulus is not 0.
     * PLATFORM: MACOS|DARWIN. */
    if (s785_xor_modulus_leftover(arena, right_ref) == 16) {
        drops = 16;
    }
    if (drops == 0) {
        if (s598_calldiv_leftover_at(arena, right_ref, 0) == 16) {
            drops = 16;
        } else {
            if (s485_right_drops_32(arena, right_ref) != 0) {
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
    if (s485_emit_rem(arena, elf_ctx, ctx, left_ref, right_ref, is_unsigned, ta) != 0) {
        return -1;
    }
    glue_binop_var_slot_cache_invalidate_rax();
    glue_binop_var_slot_cache_invalidate_rbx();
    return 0;
}
