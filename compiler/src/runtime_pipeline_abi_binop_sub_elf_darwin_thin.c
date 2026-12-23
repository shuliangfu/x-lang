/*
 * s387: Darwin tip pipeline_asm_emit_binop_sub_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x pipeline_asm_emit_binop_sub_elf_c.
 * Same-TU s295 G.7 redefine of pipeline_asm_emit_expr_elf_c rewrote the
 * left emit onto pipeline_asm_emit_expr_elf_c__s295_loser_*. That loser
 * rec never emits a nested binop, so (a - b) - c becomes c - c.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s386 or s368-s385. Do not edit the .x.
 * s464: make().b - make().xs[0] pushes b, then the index does
 * sub sp, #0x20, so the later pop reads the struct. Emit that
 * index first, push the loaded i32, then the field. Subtraction
 * is not commutative: rax holds the field and rbx holds the
 * index, so this arm calls rax-minus-rbx. Two indexes stay in
 * source order. Left index then a field stays on the old path.
 * s465: make().xs[3] - make().xs[0] pushes the left index, then
 * the right index does another sub sp, #0x20. The pop reads the
 * struct. Add those 32 bytes back, then the existing pop reads
 * the left i32. Do not swap the operands.
 * s471: (make().xs[3] / make().xs[0]) - (make().xs[3] / make().xs[1])
 * is not two indexes, so it uses the final push/pop. Each div of
 * a call-field index nets sub sp, #32. The pop then reads the
 * struct. Add those 32 bytes back only when the right child drops
 * them. (8 / 2) - (9 / 3) does not. Do not swap.
 * s478: the right child can be that whole sub. It nets one hole,
 * and the one-level test returns 0, so the pop reads the struct
 * again. Add the same 32 when the shared hole count is one.
 * Do not add 64 here. Do not swap.
 * s589: (make().xs[0] / make().xs[1]) - (make().xs[0] / make().xs[1])
 * is 2 - 2. The right div leaves one stp of 16. Adding 32 pops
 * the saved left quotient, so the difference was 6. Clean 16.
 * Do not edit the .x.
 * s591: that difference minus the other difference is 0 - 0.
 * The right sub leaves one stp of 16. Adding 32 pops the saved
 * left difference, so the result was 8. Clean 16.
 * Do not edit the .x.
 * s592: one more sub of those differences was still 8. Each
 * such sub leaves 16, at any depth of this shape. Clean that
 * 16. The hole-walk cap stays 848. Do not edit the .x.
 * s595: (2 + 3) - (2 + 3) was 3. The right add of two divs
 * leaves 16. Adding 32 pops the struct and subtracts from it.
 * Clean 16. Do not edit the .x.
 * s609: (0 >> 0) - (0 >> 0) was 8. Each side is a shr of two
 * call-index div adds and already leaves 16. Adding 32 pops
 * the struct, so the difference used 8. Kind 10 (shr) whose
 * both sides leave 16 also leaves 16.
 * s610: (160 << 160) - (160 << 160) was 104. Each side is a
 * shl of two call-index div adds and already leaves 16.
 * Adding 32 pops the struct, so the difference used 8 - 160.
 * The low 8 bits of -152 are 104. The i32 difference is 0.
 * Kind 9 (shl) whose both sides leave 16 also leaves 16.
 * The hole-walk cap stays 848. Do not edit the .x.
 * s622: ((5 >> 5) * (5 >> 5)) - ((5 >> 5) * (5 >> 5)) was 8.
 * Each side is a mul of two such shrs and the inner mul
 * already leaves 16. Adding 32 pops the struct, so the
 * difference used 8. 0 - 0 is 0 and 8 - 0 is 8. Kind 6
 * (mul) whose both sides leave 16 also leaves 16.
 * s628: ((P & P) - (P & P)) was 8. P is (5 >> 5) * (5 >> 5).
 * Each side is an and of two such muls and the inner and
 * already leaves 16. Adding 32 pops the struct, so the
 * difference used 8. 0 - 0 is 0 and 8 - 0 is 8. Kind 11
 * (and) whose both sides leave 16 also leaves 16.
 * s633: ((P ^ P) - (P ^ P)) was 8. P is (5 >> 5) * (5 >> 5).
 * Each side is a xor of two such muls and the inner xor
 * already leaves 16. Adding 32 pops the struct, so the
 * difference used 8. 0 - 0 is 0 and 8 - 0 is 8. Kind 13
 * (xor) whose both sides leave 16 also leaves 16.
 * s634: ((P | P) - (P | P)) was 8. P is (5 >> 5) * (5 >> 5).
 * Each side is an or of two such muls and the inner or
 * already leaves 16. Adding 32 pops the struct, so the
 * difference used 8. 0 - 0 is 0 and 8 - 0 is 8. Kind 12
 * (or) whose both sides leave 16 also leaves 16.
 * The hole-walk cap stays 1024. Do not edit the .x.
 * s786: literal 4 minus (local 0 xor xs[3]) returned 1.
 * The xor has not popped the call-field. The next pop
 * reads that hole. Clean 16 after the sub. The literal
 * stays on the left. Do not swap. Do not add kind 10.
 * Do not edit the .x.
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
extern int32_t pipeline_asm_cmp_expr_lit_i32_at(void *arena, int32_t expr_ref, int32_t *out_imm);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern void glue_binop_var_slot_cache_invalidate_rbx(void);
extern void glue_binop_var_slot_cache_invalidate_rax(void);
extern int32_t backend_enc_mov_imm32_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t glue_emit_binop_sub_rbx_minus_rax_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                      int32_t left_ref, int32_t right_ref,
                                                      int32_t ta);
extern int32_t glue_emit_binop_sub_rax_minus_rbx_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                      int32_t left_ref, int32_t right_ref,
                                                      int32_t ta);
extern int32_t glue_var_expr_stack_off_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t backend_enc_load_rbp_to_rbx_arch(void *elf_ctx, int32_t off, int32_t ta);
extern int32_t backend_enc_load_rbp_to_rax_arch(void *elf_ctx, int32_t off, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_field_access_base_ref(void *arena, int32_t fa_ref);
extern int32_t pipeline_expr_index_base_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_left_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_right_ref_at(void *arena, int32_t expr_ref);
extern int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref);

/* FIELD whose base is CALL or METHOD. Same kind test as the add twin.
 * Static: that copy is file-local, and this arm must not edit it.
 * PLATFORM: MACOS|DARWIN. */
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

/* Leftover bytes of a call-index div tower. A div of two
 * call-field indexes leaves the right stp of 16. An add, a
 * sub, a shr, a shl, a mul, an and, an or, or a xor whose both sides leave 16 also
 * leaves 16.
 * depth is a
 * cycle guard,
 * not the hole-walk cap (that cap stays 1024).
 * PLATFORM: MACOS|DARWIN. */
static int32_t s592_calldiv_leftover_at(void *arena, int32_t expr_ref, int32_t depth) {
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
        if (s592_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s592_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 10 is shr. A shr of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 10) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s592_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s592_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 9 is shl. A shl of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 9) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s592_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s592_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 6 is mul. A mul of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 6) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s592_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s592_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 11 is and. An and of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 11) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s592_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s592_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 12 is or. An or of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 12) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s592_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s592_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 13 is xor. A xor of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 13) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s592_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s592_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    return 0;
}

/* Right child nets sub sp, #32. The push is then at sp+32. */
static int32_t s471_right_drops_32(void *arena, int32_t expr_ref) {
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

/* A local xored with a call-field leaves 16.
 * The sub has not popped that field. The measured
 * literal is 4. The measured local is 0.
 * Do not clean 0 here. Do not swap the operands.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s786_lit_xor_leftover(void *arena, int32_t expr_ref) {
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

/* Kind 13 is xor of two locals under an outer sub.
 * The right is a call-field index.
 * That right leaves one stp of 16. The left xor is already pushed.
 * s471 counts the call-field as 32 and that pop eats the xor.
 * 7 xor 2 is 5. 5 minus 3 is 2. The index is 2. xs[2] is 9.
 * The loads are ldr x1, [x29, #0x10] then ldr x0, [x29, #0x18].
 * That order is the xor order. It is not the sub order.
 * There is no tst before that xor.
 * There is no and on this shape.
 * There is no orr on this shape.
 * There is no sdiv on this shape.
 * There is no msub on this shape.
 * The xor is eor x0, x0, x1.
 * The xor is not eor w0, w0, w1.
 * The next instruction after that xor is the push. That push is not the cleanup.
 * The cleanup is immediately after ldrsw.
 * The cleanup is before sub x0, x1, x0.
 * The cleanup is not after that sub.
 * The cleanup is not after sxtw x0, w0.
 * sxtw x0, w0 stays after the sub.
 * The outer sub instruction is sub x0, x1, x0.
 * The outer sub instruction is not sub w0, w1, w0.
 * b.ge skips the bounds panic.
 * That panic is mov w0, #0x0 then mov x1, x0 then mov w0, #0x1 then bl _xlang_panic_.
 * sub x1, x1, #0x1 is the length compare. It is not this xor and it is not this sub.
 * The and-on-the-left arm stays in the and thin.
 * Do not add kind 10 here.
 * PLATFORM: MACOS|DARWIN. */
static int32_t s945_xor_locals_sub_call_field(void *arena, int32_t left_ref, int32_t right_ref) {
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

int32_t pipeline_asm_emit_binop_sub_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                         int32_t right_ref, void *ctx, int32_t ta) {
    int32_t lit_slot[1];
    int32_t lit_imm;
    int32_t mixed_rc;
    int32_t ptr_rc;
    int32_t loff;
    int32_t roff;
    int32_t drops;

    lit_slot[0] = 0;
    mixed_rc = glue_try_emit_mixed_f32_f64_arith_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta, 5);
    if (mixed_rc == 0) {
        return 0;
    }
    if (mixed_rc == -1) {
        return -1;
    }
    ptr_rc = glue_try_emit_ptr_arith_scaled_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta, 1);
    if (ptr_rc == 0) {
        return 0;
    }
    if (ptr_rc == -1) {
        return -1;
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
        if (glue_emit_binop_sub_rbx_minus_rax_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta) != 0) {
            return -1;
        }
        /* The literal is already in the sub. The inner xor has not
         * popped the call-field. Clean 16 after the sub, not before it.
         * Subtraction is not commutative. PLATFORM: MACOS|DARWIN. */
        if (s786_lit_xor_leftover(arena, right_ref) == 16) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
                return -1;
            }
        }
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
        return glue_emit_binop_sub_rax_minus_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
    }
    loff = glue_var_expr_stack_off_elf_c(arena, ctx, left_ref);
    roff = glue_var_expr_stack_off_elf_c(arena, ctx, right_ref);
    if (loff >= 0 && roff >= 0) {
        if (backend_enc_load_rbp_to_rbx_arch(elf_ctx, loff, ta) != 0) {
            return -1;
        }
        if (backend_enc_load_rbp_to_rax_arch(elf_ctx, roff, ta) != 0) {
            return -1;
        }
        return glue_emit_binop_sub_rbx_minus_rax_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
    }
    if (loff >= 0) {
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
            return -1;
        }
        glue_binop_var_slot_cache_invalidate_rax();
        glue_binop_var_slot_cache_invalidate_rbx();
        if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_load_rbp_to_rax_arch(elf_ctx, loff, ta) != 0) {
            return -1;
        }
        return glue_emit_binop_sub_rax_minus_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
    }
    if (roff >= 0) {
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_load_rbp_to_rax_arch(elf_ctx, roff, ta) != 0) {
            return -1;
        }
        return glue_emit_binop_sub_rbx_minus_rax_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
    }
    /* Each index subtracts 32 and leaves it. The push is then at sp+32. */
    if (s463_index_of_call_field(arena, left_ref) != 0 &&
        s463_index_of_call_field(arena, right_ref) != 0) {
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta) != 0) {
            return -1;
        }
        if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        return glue_emit_binop_sub_rbx_minus_rax_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
    }
    /* Right index lowers sp for the whole rest of the function. Push
     * after that lower, then emit the field into rax. */
    if (s463_index_of_call_field(arena, right_ref) != 0 &&
        s461_field_of_call(arena, left_ref) != 0) {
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
        return glue_emit_binop_sub_rax_minus_rbx_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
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
    /* Right side left a hole on top of the pushed left value.
     * A div of two call-field indexes already cleaned its left
     * spill. The right index's stp is 16 bytes. Adding 32 pops
     * the saved quotient. A tower of those subs leaves the
     * same 16 at every depth. A shr or a shl of two such
     * leftovers leaves the same 16. A mul of two such leftovers
     * leaves the same 16. An and of two such leftovers
     * leaves the same 16. A xor of two such leftovers
     * leaves the same 16. An or of two such leftovers
     * leaves the same 16. s478 still cleans 32 for any
     * other one-hole child.
     * PLATFORM: MACOS|DARWIN. */
    drops = 0;
    if (s592_calldiv_leftover_at(arena, right_ref, 0) == 16) {
        drops = 16;
    } else {
        if (s471_right_drops_32(arena, right_ref) != 0) {
            drops = 32;
        }
        if (s476_index_expr_hole_units_c(arena, right_ref) == 1) {
            drops = 32;
        }
    }
    if (s945_xor_locals_sub_call_field(arena, left_ref, right_ref) == 16) {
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
    return glue_emit_binop_sub_rbx_minus_rax_elf_c(arena, elf_ctx, ctx, left_ref, right_ref, ta);
}
