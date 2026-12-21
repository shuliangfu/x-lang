/*
 * s389: Darwin tip glue_try_binop_left_rax_right_rbx_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x
 * glue_try_binop_left_rax_right_rbx_elf_c.
 * (a / b) / c loads the VAR divisor, then this try emits the left binop.
 * Same-TU s295 G.7 redefine rewrote that emit onto
 * pipeline_asm_emit_expr_elf_c__s295_loser_*. The loser emits nothing and
 * returns 0, so the idiv is one sdiv of c and div3(168, 2, 2) prints NO.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s386, s387, or s388. Do not edit the .x.
 * s467: make().xs[3] / make().xs[0] loads the right index into rbx,
 * pushes it, then the left index does sub sp, #0x20. The pop
 * reads the struct and sdiv divides by that. Add those 32 bytes
 * back before the pop when the expr between the push and the pop
 * is an index of a call-field. Do not swap the divisor. The same
 * pop feeds the shift amount, so xs[2] << xs[0] was 6 only because
 * the struct's first word is 1.
 * s587: make().xs[0] / make().xs[1] spills with stp [sp, #-16]!.
 * Adding 32 pops the struct, so sdiv's divisor is that word and
 * the quotient is 0. Clean 16. Do not edit the .x.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_try_binop_load_operand_elf_c(void *arena, void *elf_ctx, int32_t expr_ref,
                                                void *ctx, int32_t ta, int32_t to_rbx);
extern int32_t glue_binop_operand_index_addr_clobbers_rbx_elf_c(void *arena, int32_t expr_ref);
extern int32_t glue_binop_preserve_rbx_for_index_elf_c(void *elf_ctx, int32_t ta);
extern int32_t glue_binop_restore_rbx_after_index_elf_c(void *elf_ctx, int32_t ta);
extern int32_t glue_expr_emit_may_clobber_rbx_elf_c(void *arena, int32_t expr_ref);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t glue_binop_preserve_rax_for_rbx_load_elf_c(void *elf_ctx, int32_t ta, void *ctx);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t glue_binop_restore_rax_after_rbx_load_elf_c(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_field_access_base_ref(void *arena, int32_t fa_ref);
extern int32_t pipeline_expr_index_base_ref(void *arena, int32_t expr_ref);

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

/* PLATFORM: MACOS|DARWIN — a call-field index spills with
 * stp [sp, #-16]!. Cleaning 32 pops the saved divisor. */
static int32_t s467_pop_rbx_after_call_index(void *arena, void *elf_ctx, int32_t mid_ref,
                                            int32_t ta) {
    if (s463_index_of_call_field(arena, mid_ref) != 0) {
        if (backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta) != 0) {
            return -1;
        }
    }
    return glue_binop_restore_rbx_after_index_elf_c(elf_ctx, ta);
}

int32_t glue_try_binop_left_rax_right_rbx_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                               int32_t right_ref, void *ctx, int32_t ta) {
    int32_t r;

    r = 0;
    if (arena == 0 || elf_ctx == 0 || ctx == 0) {
        return -2;
    }
    r = glue_try_binop_load_operand_elf_c(arena, elf_ctx, right_ref, ctx, ta, 1);
    if (r == 0) {
        int32_t save_rbx;

        save_rbx = glue_binop_operand_index_addr_clobbers_rbx_elf_c(arena, left_ref);
        if (save_rbx != 0 && glue_binop_preserve_rbx_for_index_elf_c(elf_ctx, ta) != 0) {
            return -1;
        }
        r = glue_try_binop_load_operand_elf_c(arena, elf_ctx, left_ref, ctx, ta, 0);
        if (save_rbx != 0 && s467_pop_rbx_after_call_index(arena, elf_ctx, left_ref, ta) != 0) {
            return -1;
        }
        if (r != -2) {
            return r;
        }
        {
            int32_t save_rbx_emit;

            save_rbx_emit = glue_expr_emit_may_clobber_rbx_elf_c(arena, left_ref);
            if (save_rbx_emit != 0 && glue_binop_preserve_rbx_for_index_elf_c(elf_ctx, ta) != 0) {
                return -1;
            }
            if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
                return -1;
            }
            if (save_rbx_emit != 0 && s467_pop_rbx_after_call_index(arena, elf_ctx, left_ref, ta) != 0) {
                return -1;
            }
        }
        return 0;
    } else if (r == -1) {
        return -1;
    }
    r = glue_try_binop_load_operand_elf_c(arena, elf_ctx, left_ref, ctx, ta, 0);
    if (r == 0) {
        int32_t save_rbx;

        save_rbx = glue_binop_operand_index_addr_clobbers_rbx_elf_c(arena, right_ref);
        if (save_rbx != 0 && glue_binop_preserve_rbx_for_index_elf_c(elf_ctx, ta) != 0) {
            return -1;
        }
        r = glue_try_binop_load_operand_elf_c(arena, elf_ctx, right_ref, ctx, ta, 1);
        if (save_rbx != 0 && s467_pop_rbx_after_call_index(arena, elf_ctx, right_ref, ta) != 0) {
            return -1;
        }
        if (r != -2) {
            return r;
        }
        if (glue_binop_preserve_rax_for_rbx_load_elf_c(elf_ctx, ta, ctx) != 0) {
            return -1;
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
            return -1;
        }
        if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
        if (glue_binop_restore_rax_after_rbx_load_elf_c(elf_ctx, ta) != 0) {
            return -1;
        }
        return 0;
    }
    if (r == -1) {
        return -1;
    }
    r = glue_try_binop_load_operand_elf_c(arena, elf_ctx, right_ref, ctx, ta, 1);
    if (r == 0) {
        int32_t save_rbx_emit;

        save_rbx_emit = glue_expr_emit_may_clobber_rbx_elf_c(arena, left_ref);
        if (save_rbx_emit != 0 && glue_binop_preserve_rbx_for_index_elf_c(elf_ctx, ta) != 0) {
            return -1;
        }
        if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
            return -1;
        }
        if (save_rbx_emit != 0 && s467_pop_rbx_after_call_index(arena, elf_ctx, left_ref, ta) != 0) {
            return -1;
        }
        return 0;
    }
    if (r == -1) {
        return -1;
    }
    return -2;
}
