/*
 * s395: Darwin tip pipeline_asm_emit_cmp_elf.
 * Authority: compiler/src/runtime_pipeline_abi.x pipeline_asm_emit_cmp_elf.
 * (a + b) < (c + d) makes glue_try_binop_cmp return -2 (both sides are
 * binops). The fallback emit of each side was rewritten onto
 * pipeline_asm_emit_expr_elf_c__s295_loser_*. The loser emits nothing,
 * so cmpcmp(1, 2, 10, 20) is one cmp of d with d and prints NO.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s389 through s394. Do not edit the .x.
 * Do not wire compiler/seeds/runtime_pipeline_abi.from_x.c.
 * s475: a compare of two index-divs already emits both sdivs.
 * The right div nets sub sp, #32, so the pop reads the struct.
 * Add those bytes back before pop rbx only when the right child
 * drops them. (9 / 3) < (8 / 2) does not. Do not swap the cmp.
 * s649: (160 ^ 25600) == (160 ^ 25600) was 0. Each side is a
 * xor of a call-index div shl and a mul of two such shls.
 * The compare pushed the left value, then the right xor left
 * 16. The pop read that leftover, so the values compared unequal.
 * Clean 16 before the pop when the right side leaves 16.
 * Kinds on that walk are the div leaf, add, shl, mul, and xor.
 * Do not add kind 10 here. Do not edit the .x.
 * VAR > SUB. The egg loads the left var into x1 and treats a
 * right-side subtract as already in x0. `1 > len - pi` then
 * compares against the previous immediate (often 0) and takes
 * the true arm. emit_expr of that subtract is the difference.
 * Kind 5 is sub. Do not force this for add (kind 4): `n > a + b`
 * already compares the sum. Do not edit the .x.
 * Nested field on either side. `it.slot < it.inner.cap` and
 * `s.hdr.magic != MAGIC` fast-load the other operand, then
 * emit_expr of the nested field returns -1. A subtract wrapper
 * already takes this push/pop and compiles. A field whose base
 * is a VAR stays on the egg. Do not edit the .x.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t pipeline_expr_const_folded_valid_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_const_folded_val_at(void *arena, int32_t expr_ref);
extern int32_t backend_enc_mov_imm32_to_w0_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_left_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_right_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_resolved_type_ref(void *arena, int32_t expr_ref);
extern int32_t glue_var_expr_type_ref_with_decl_fallback_c(void *arena, int32_t expr_ref);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t glue_type_kind_is_64bit_int(int32_t kind);
extern int32_t pipeline_asm_call_return_type_kind_ord_c(void *arena, int32_t expr_ref);
extern int32_t pipeline_asm_cmp_expr_lit_i32_at(void *arena, int32_t expr_ref, int32_t *out_imm);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t pipeline_asm_cmp_cc_for_expr_kind_ord(int32_t ko);
extern int32_t glue_emit_rex_w_if_64bit(void *elf_ctx, int32_t is_64bit, int32_t ta);
extern int32_t backend_enc_test_eax_eax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cmp_setcc_movzbl_arch(void *elf_ctx, int32_t cc, int32_t ta);
extern int32_t pipeline_asm_cmp_enum_rhs_tag_c(void *arena, int32_t expr_ref);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t glue_emit_cmp_finish_rbx_rax_elf_c(void *arena, void *ctx, void *elf_ctx,
                                                 int32_t left_ref, int32_t right_ref,
                                                 int32_t is_cmp_64bit, int32_t cc, int32_t ta);
extern int32_t glue_binop_operand_is_scalar_f64_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t glue_binop_operand_is_scalar_f32_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t glue_var_expr_stack_off_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t glue_load_var_as_value_to_rax_rdx_elf_c(void *elf_ctx, void *arena, void *ctx,
                                                      int32_t expr_ref, int32_t var_off, int32_t ta);
extern int32_t backend_enc_load_rbp_to_rax_arch(void *elf_ctx, int32_t var_off, int32_t ta);
extern int32_t backend_enc_mov_imm32_to_rbx_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern void glue_binop_var_slot_cache_invalidate_rbx(void);
extern int32_t glue_try_binop_cmp_rbx_rax_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                               int32_t right_ref, void *ctx, int32_t ta);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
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

/* Right child nets sub sp, #32. The push is then at sp+32. */
static int32_t s475_right_drops_32(void *arena, int32_t expr_ref) {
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

/* Leftover bytes under a compare. A div of two call-field
 * indexes leaves 16. An add, a shl, a mul, or a xor whose
 * both sides leave 16 also leaves 16. depth is a cycle
 * guard, not the hole-walk cap (that cap stays 1024).
 * PLATFORM: MACOS|DARWIN. */
static int32_t s649_calldiv_leftover_at(void *arena, int32_t expr_ref, int32_t depth) {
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
    /* Kind 4 is add. An add of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 4) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s649_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s649_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 9 is shl. A shl of two 16-byte leftovers leaves 16.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 9) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s649_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s649_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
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
        if (s649_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s649_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    /* Kind 13 is xor. A xor of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 13) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s649_calldiv_leftover_at(arena, left_ref, depth + 1) != 16) {
            return 0;
        }
        if (s649_calldiv_leftover_at(arena, right_ref, depth + 1) != 16) {
            return 0;
        }
        return 16;
    }
    return 0;
}

int32_t pipeline_asm_emit_cmp_elf(void *arena, void *elf_ctx, int32_t cmp_expr_ref, void *ctx,
                                 int32_t ta) {
    int32_t right_ref;
    int32_t left_ref;
    int32_t lit_imm;
    int32_t lit_slot[1];
    int32_t cc;
    int32_t enum_tag;
    int32_t cmp_ko;
    int32_t is_cmp_64bit;
    int32_t lt_ref;
    int32_t lt_kind;
    int32_t rt_ref;
    int32_t rt_kind;
    int32_t rk;
    int32_t folded_v;
    int32_t folded_ok;
    int32_t rc;
    int32_t var_off;
    int32_t left_ref2;
    int32_t vr;
    int32_t ko;
    int32_t is_f64;
    int32_t is_f32;
    int32_t lit_ok;

    right_ref = 0;
    left_ref = 0;
    lit_imm = 0;
    lit_slot[0] = 0;
    cc = 0;
    enum_tag = 0;
    cmp_ko = 0;
    is_cmp_64bit = 0;
    lt_ref = 0;
    lt_kind = 0;
    rt_ref = 0;
    rt_kind = 0;
    rk = 0;
    folded_v = 0;
    folded_ok = 0;
    rc = 0;
    var_off = 0;
    left_ref2 = 0;
    vr = 0;
    ko = 0;
    is_f64 = 0;
    is_f32 = 0;
    lit_ok = 0;
    if (arena == 0 || cmp_expr_ref <= 0) {
        return -1;
    }
    folded_ok = pipeline_expr_const_folded_valid_at(arena, cmp_expr_ref);
    if (folded_ok != 0) {
        folded_v = pipeline_expr_const_folded_val_at(arena, cmp_expr_ref);
        rc = backend_enc_mov_imm32_to_w0_arch(elf_ctx, folded_v, ta);
        return rc;
    }
    cmp_ko = pipeline_expr_kind_ord_at(arena, cmp_expr_ref);
    left_ref = pipeline_expr_binop_left_ref_at(arena, cmp_expr_ref);
    right_ref = pipeline_expr_binop_right_ref_at(arena, cmp_expr_ref);
    is_cmp_64bit = 0;
    if (left_ref > 0) {
        lt_ref = pipeline_expr_resolved_type_ref(arena, left_ref);
        if (lt_ref <= 0) {
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                lt_ref = glue_var_expr_type_ref_with_decl_fallback_c(arena, left_ref);
            }
        }
        if (lt_ref > 0) {
            lt_kind = pipeline_type_kind_ord_at(arena, lt_ref);
            is_cmp_64bit = glue_type_kind_is_64bit_int(lt_kind);
        }
        ko = pipeline_expr_kind_ord_at(arena, left_ref);
        if (is_cmp_64bit == 0 && ko == 48) {
            rk = pipeline_asm_call_return_type_kind_ord_c(arena, left_ref);
            if (rk == 5 || rk == 4 || rk == 6 || rk == 7 || rk == 9) {
                is_cmp_64bit = 1;
            }
        }
    }
    if (is_cmp_64bit == 0 && right_ref > 0) {
        rt_ref = pipeline_expr_resolved_type_ref(arena, right_ref);
        if (rt_ref <= 0) {
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
                rt_ref = glue_var_expr_type_ref_with_decl_fallback_c(arena, right_ref);
            }
        }
        if (rt_ref > 0) {
            rt_kind = pipeline_type_kind_ord_at(arena, rt_ref);
            is_cmp_64bit = glue_type_kind_is_64bit_int(rt_kind);
        }
        ko = pipeline_expr_kind_ord_at(arena, right_ref);
        if (is_cmp_64bit == 0 && ko == 48) {
            rk = pipeline_asm_call_return_type_kind_ord_c(arena, right_ref);
            if (rk == 5 || rk == 4 || rk == 6 || rk == 7 || rk == 9) {
                is_cmp_64bit = 1;
            }
        }
    }
    if (left_ref > 0 && right_ref > 0) {
        ko = pipeline_expr_kind_ord_at(arena, left_ref);
        lit_ok = pipeline_asm_cmp_expr_lit_i32_at(arena, right_ref, &lit_slot[0]);
        lit_imm = lit_slot[0];
        if (ko == 48 && lit_ok != 0 && lit_imm == 0 && (cmp_ko == 14 || cmp_ko == 15)) {
            rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta);
            if (rc != 0) {
                return -1;
            }
            cc = pipeline_asm_cmp_cc_for_expr_kind_ord(cmp_ko);
            if (cc < 0) {
                return -1;
            }
            rc = glue_emit_rex_w_if_64bit(elf_ctx, is_cmp_64bit, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_test_eax_eax_arch(elf_ctx, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_cmp_setcc_movzbl_arch(elf_ctx, cc, ta);
            if (rc != 0) {
                return -1;
            }
            return 0;
        }
    }
    if (right_ref > 0) {
        enum_tag = pipeline_asm_cmp_enum_rhs_tag_c(arena, right_ref);
        if (enum_tag >= 0) {
            left_ref2 = pipeline_expr_binop_left_ref_at(arena, cmp_expr_ref);
            rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref2, ctx, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_mov_imm32_to_w0_arch(elf_ctx, enum_tag, ta);
            if (rc != 0) {
                return -1;
            }
            ko = pipeline_expr_kind_ord_at(arena, cmp_expr_ref);
            cc = pipeline_asm_cmp_cc_for_expr_kind_ord(ko);
            if (cc < 0) {
                return -1;
            }
            return glue_emit_cmp_finish_rbx_rax_elf_c(arena, ctx, elf_ctx, left_ref, right_ref,
                                                     is_cmp_64bit, cc, ta);
        }
    }
    if (left_ref > 0 && right_ref > 0) {
        ko = pipeline_expr_kind_ord_at(arena, left_ref);
        is_f64 = glue_binop_operand_is_scalar_f64_elf_c(arena, ctx, left_ref);
        is_f32 = glue_binop_operand_is_scalar_f32_elf_c(arena, ctx, left_ref);
        lit_ok = pipeline_asm_cmp_expr_lit_i32_at(arena, right_ref, &lit_slot[0]);
        lit_imm = lit_slot[0];
        if (ko == 3 && is_f64 == 0 && is_f32 == 0 && lit_ok != 0) {
            var_off = glue_var_expr_stack_off_elf_c(arena, ctx, left_ref);
            if (var_off >= 0) {
                cc = pipeline_asm_cmp_cc_for_expr_kind_ord(cmp_ko);
                if (cc < 0) {
                    return -1;
                }
                rc = glue_load_var_as_value_to_rax_rdx_elf_c(elf_ctx, arena, ctx, left_ref, var_off,
                                                            ta);
                if (rc != 0) {
                    return -1;
                }
                rc = backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta);
                if (rc != 0) {
                    return -1;
                }
                rc = backend_enc_mov_imm32_to_w0_arch(elf_ctx, lit_imm, ta);
                if (rc != 0) {
                    return -1;
                }
                return glue_emit_cmp_finish_rbx_rax_elf_c(arena, ctx, elf_ctx, left_ref, right_ref,
                                                         is_cmp_64bit, cc, ta);
            }
        }
    }
    if (right_ref != 0) {
        is_f64 = glue_binop_operand_is_scalar_f64_elf_c(arena, ctx, left_ref);
        is_f32 = glue_binop_operand_is_scalar_f32_elf_c(arena, ctx, left_ref);
        lit_ok = pipeline_asm_cmp_expr_lit_i32_at(arena, right_ref, &lit_slot[0]);
        lit_imm = lit_slot[0];
        if (is_f64 == 0 && is_f32 == 0 && lit_ok != 0) {
            left_ref2 = pipeline_expr_binop_left_ref_at(arena, cmp_expr_ref);
            rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref2, ctx, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_mov_imm32_to_w0_arch(elf_ctx, lit_imm, ta);
            if (rc != 0) {
                return -1;
            }
            ko = pipeline_expr_kind_ord_at(arena, cmp_expr_ref);
            cc = pipeline_asm_cmp_cc_for_expr_kind_ord(ko);
            if (cc < 0) {
                return -1;
            }
            return glue_emit_cmp_finish_rbx_rax_elf_c(arena, ctx, elf_ctx, left_ref, right_ref,
                                                     is_cmp_64bit, cc, ta);
        }
    }
    if (left_ref > 0 && right_ref > 0) {
        is_f64 = glue_binop_operand_is_scalar_f64_elf_c(arena, ctx, right_ref);
        is_f32 = glue_binop_operand_is_scalar_f32_elf_c(arena, ctx, right_ref);
        if (is_f64 == 0 && is_f32 == 0) {
            is_f64 = glue_binop_operand_is_scalar_f64_elf_c(arena, ctx, left_ref);
            is_f32 = glue_binop_operand_is_scalar_f32_elf_c(arena, ctx, left_ref);
            lit_ok = pipeline_asm_cmp_expr_lit_i32_at(arena, left_ref, &lit_slot[0]);
            lit_imm = lit_slot[0];
            if (is_f64 == 0 && is_f32 == 0 && lit_ok != 0) {
                var_off = -1;
                ko = pipeline_expr_kind_ord_at(arena, right_ref);
                if (ko == 3) {
                    var_off = glue_var_expr_stack_off_elf_c(arena, ctx, right_ref);
                }
                cc = pipeline_asm_cmp_cc_for_expr_kind_ord(cmp_ko);
                if (cc < 0) {
                    return -1;
                }
                if (var_off >= 0) {
                    rc = backend_enc_load_rbp_to_rax_arch(elf_ctx, var_off, ta);
                    if (rc != 0) {
                        return -1;
                    }
                } else {
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                }
                rc = backend_enc_mov_imm32_to_rbx_arch(elf_ctx, lit_imm, ta);
                if (rc != 0) {
                    return -1;
                }
                glue_binop_var_slot_cache_invalidate_rbx();
                return glue_emit_cmp_finish_rbx_rax_elf_c(arena, ctx, elf_ctx, left_ref, right_ref,
                                                         is_cmp_64bit, cc, ta);
            }
        }
    }
    left_ref2 = pipeline_expr_binop_left_ref_at(arena, cmp_expr_ref);
    /* INDEX < ADD. The egg try returns 0 after loading only the left
     * index, so `arr[1] < arr[0] + arr[1]` compares 10 with 10.
     * emit_expr of that add is the sum. The slow path below already
     * emits both sides. An add whose left is FIELD stays on the egg:
     * emit_expr CG002s on FIELD + CALL.
     * PLATFORM: MACOS|DARWIN. */
    vr = 0;
    if (pipeline_expr_kind_ord_at(arena, left_ref2) == 47
        && pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
        int32_t add_l;
        int32_t add_lk;

        add_l = pipeline_expr_binop_left_ref_at(arena, right_ref);
        add_lk = 0;
        if (add_l > 0) {
            add_lk = pipeline_expr_kind_ord_at(arena, add_l);
        }
        if (add_lk != 44) {
            vr = -2;
        }
    }
    /* ADD <= VAR. The egg try loads the right slot twice, so
     * `si + 3 <= n` is `n <= n` and a while on that compare never
     * exits. emit_expr of that add is the sum. FIELD + CALL stays
     * on the egg: emit_expr CG002s on that shape. FIELD + a literal
     * or cast (`out.pos + 1 < n`) must take the slow path; leaving
     * it on the egg makes `//` and block comments compare `n < n`.
     * PLATFORM: MACOS|DARWIN. */
    if (vr != -2 && pipeline_expr_kind_ord_at(arena, left_ref2) == 4) {
        int32_t add_l;
        int32_t add_lk;
        int32_t add_r;
        int32_t add_rk;

        add_l = pipeline_expr_binop_left_ref_at(arena, left_ref2);
        add_lk = 0;
        if (add_l > 0) {
            add_lk = pipeline_expr_kind_ord_at(arena, add_l);
        }
        add_r = 0;
        add_rk = 0;
        if (add_lk == 44) {
            add_r = pipeline_expr_binop_right_ref_at(arena, left_ref2);
            if (add_r > 0) {
                add_rk = pipeline_expr_kind_ord_at(arena, add_r);
            }
        }
        /* Kind 48 is CALL. Every other right side, including a
         * field plus a one-immediate, emits the sum. */
        if (add_lk != 44 || add_rk != 48) {
            vr = -2;
        }
    }
    /* VAR > SUB. The egg loads the left var into x1 and treats a
     * right-side subtract as already in x0. `1 > len - pi` then
     * compares against the previous immediate (often 0) and takes
     * the true arm. emit_expr of that subtract is the difference.
     * Kind 5 is sub. Add (kind 4) stays on the egg.
     * PLATFORM: MACOS|DARWIN. */
    if (vr != -2 && pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
        vr = -2;
    }
    /* Nested field (its base is a field) on either side.
     * The egg fast-loads the other operand, then emit_expr of the
     * nested field returns -1. Push the left and emit the right.
     * A field whose base is a VAR stays on the egg.
     * PLATFORM: MACOS|DARWIN. */
    if (vr != -2) {
        int32_t base;
        int32_t nested;

        nested = 0;
        if (pipeline_expr_kind_ord_at(arena, left_ref2) == 44) {
            base = pipeline_expr_field_access_base_ref(arena, left_ref2);
            if (base > 0 && pipeline_expr_kind_ord_at(arena, base) == 44) {
                nested = 1;
            }
        }
        if (nested == 0 && pipeline_expr_kind_ord_at(arena, right_ref) == 44) {
            base = pipeline_expr_field_access_base_ref(arena, right_ref);
            if (base > 0 && pipeline_expr_kind_ord_at(arena, base) == 44) {
                nested = 1;
            }
        }
        if (nested != 0) {
            vr = -2;
        }
    }
    if (vr != -2) {
        vr = glue_try_binop_cmp_rbx_rax_elf_c(arena, elf_ctx, left_ref2, right_ref, ctx, ta);
    }
    if (vr == -1) {
        return -1;
    }
    if (vr == -2) {
        rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref2, ctx, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_push_rax_arch(elf_ctx, ta);
        if (rc != 0) {
            return -1;
        }
        rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta);
        if (rc != 0) {
            return -1;
        }
        /* Right side left a hole on top of the pushed left value.
         * A xor of a call-index div shl and a mul of two such
         * shls leaves 16. Adding nothing lets the pop read that
         * leftover. s475 still cleans 32 for a call-field index.
         * PLATFORM: MACOS|DARWIN. */
        if (s649_calldiv_leftover_at(arena, right_ref, 0) == 16) {
            rc = backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta);
            if (rc != 0) {
                return -1;
            }
        } else if (s475_right_drops_32(arena, right_ref) != 0) {
            rc = backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta);
            if (rc != 0) {
                return -1;
            }
        }
        rc = backend_enc_pop_rbx_arch(elf_ctx, ta);
        if (rc != 0) {
            return -1;
        }
    }
    ko = pipeline_expr_kind_ord_at(arena, cmp_expr_ref);
    cc = pipeline_asm_cmp_cc_for_expr_kind_ord(ko);
    if (cc < 0) {
        return -1;
    }
    return glue_emit_cmp_finish_rbx_rax_elf_c(arena, ctx, elf_ctx, left_ref, right_ref, is_cmp_64bit,
                                             cc, ta);
}
