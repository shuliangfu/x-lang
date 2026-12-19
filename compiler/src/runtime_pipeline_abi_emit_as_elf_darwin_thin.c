/*
 * s398: Darwin tip pipeline_asm_emit_as_elf_impl.
 * Authority: compiler/src/runtime_pipeline_abi.x pipeline_asm_emit_as_elf_impl.
 * (a + b) as i64 emits the operand through pipeline_asm_emit_expr_elf_c.
 * That call was rewritten onto pipeline_asm_emit_expr_elf_c__s295_loser_*.
 * The loser emits no nested add, so castadd(3, 4) stores b and prints NO.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s395, s396, or s397. Do not edit the .x.
 * Do not wire compiler/seeds/runtime_pipeline_abi.from_x.c.
 * The wrapper pipeline_asm_emit_as_elf_c only calls this impl.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_expr_is_await_at_c(void *arena, int32_t expr_ref);
extern int32_t pipeline_asm_emit_await_sync_elf_impl(void *arena, void *elf_ctx, int32_t expr_ref,
                                                    void *ctx, int32_t ta);
extern int32_t pipeline_expr_as_operand_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_as_target_type_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t glue_emit_float_lit_to_rax_elf_c(void *arena, void *elf_ctx, int32_t expr_ref,
                                               int32_t ta, int32_t force_ty_ref,
                                               int32_t call_abi_widen_f64);
extern int32_t pipeline_expr_resolved_type_ref(void *arena, int32_t expr_ref);
extern int32_t glue_binop_operand_is_scalar_f64_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t backend_enc_cvttss2si_eax_from_f32_bits_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cvttsd2si_eax_from_f64_bits_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cvttss2si_rax_from_f32_bits_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cvttsd2si_rax_from_f64_bits_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cvtsi2ss_eax_from_i32_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cvtsi2ss_eax_from_i64_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cvtsi2ss_eax_from_u64_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cvtsd2ss_eax_from_f64_bits_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cvtsi2sd_rax_from_u64_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cvtsi2sd_rax_from_i64_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cvtsi2sd_rax_from_i32_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_cvtss2sd_rax_from_f32_bits_arch(void *elf_ctx, int32_t ta);
extern int32_t pipeline_elf_ctx_append_bytes(void *elf_ctx, void *bytes, int32_t n);
extern int32_t glue_var_expr_stack_off_elf_c(void *arena, void *ctx, int32_t var_expr_ref);
extern int32_t pipeline_expr_var_name_len(void *arena, int32_t expr_ref);
extern void pipeline_expr_var_name_into(void *arena, int32_t expr_ref, uint8_t *out);
extern void *glue_emit_module_from_ctx(void *ctx);
extern int32_t glue_module_func_index_by_name_c(void *mod, uint8_t *name, int32_t name_len);
extern int32_t pipe_modlet_lea_fn_sym_to_rax(void *elf_ctx, uint8_t *name, int32_t name_len,
                                            int32_t ta);

int32_t pipeline_asm_emit_as_elf_impl(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                     int32_t ta) {
    int32_t op;
    int32_t tgt;
    int32_t tgt_kind;
    int32_t src_tr;
    int32_t src_kind;
    int32_t op_ko;
    int32_t src_is_f32;
    int32_t src_is_f64;
    int32_t rc;
    uint8_t mov_eax[2];
    int32_t fnptr_off;
    int32_t fnptr_vlen;
    int32_t fnptr_fi;
    void *fnptr_mod;
    uint8_t fnptr_vname[256];
    int32_t zi;

    op = 0;
    tgt = 0;
    tgt_kind = 0;
    src_tr = 0;
    src_kind = 0;
    op_ko = 0;
    src_is_f32 = 0;
    src_is_f64 = 0;
    rc = 0;
    fnptr_off = 0;
    fnptr_vlen = 0;
    fnptr_fi = 0;
    fnptr_mod = 0;
    for (zi = 0; zi < 256; zi++) {
        fnptr_vname[zi] = 0;
    }
    if (glue_expr_is_await_at_c(arena, expr_ref) != 0) {
        return pipeline_asm_emit_await_sync_elf_impl(arena, elf_ctx, expr_ref, ctx, ta);
    }
    op = pipeline_expr_as_operand_ref_at(arena, expr_ref);
    if (op == 0) {
        return -1;
    }
    tgt = pipeline_expr_as_target_type_ref_at(arena, expr_ref);
    if (tgt > 0) {
        tgt_kind = pipeline_type_kind_ord_at(arena, tgt);
        op_ko = pipeline_expr_kind_ord_at(arena, op);
        if (tgt_kind == 14 && op_ko == 1) {
            return glue_emit_float_lit_to_rax_elf_c(arena, elf_ctx, op, ta, tgt, 0);
        }
    }
    if (tgt > 0) {
        tgt_kind = pipeline_type_kind_ord_at(arena, tgt);
        src_tr = pipeline_expr_resolved_type_ref(arena, op);
        if (src_tr > 0) {
            src_kind = pipeline_type_kind_ord_at(arena, src_tr);
        } else {
            src_kind = -1;
        }
        op_ko = pipeline_expr_kind_ord_at(arena, op);
        src_is_f32 = 0;
        src_is_f64 = 0;
        if (src_kind == 14) {
            src_is_f32 = 1;
        }
        if (src_kind == 15 || (src_kind <= 0 && op_ko == 1)) {
            src_is_f64 = 1;
        }
        if (src_is_f64 == 0) {
            if (glue_binop_operand_is_scalar_f64_elf_c(arena, ctx, op) != 0) {
                src_is_f64 = 1;
            }
        }
        if (src_is_f32 != 0 || src_is_f64 != 0) {
            if (tgt_kind == 0 || tgt_kind == 3) {
                rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                if (rc != 0) {
                    return -1;
                }
                if (src_is_f32 != 0) {
                    rc = backend_enc_cvttss2si_eax_from_f32_bits_arch(elf_ctx, ta);
                    return rc;
                }
                rc = backend_enc_cvttsd2si_eax_from_f64_bits_arch(elf_ctx, ta);
                return rc;
            }
            if (tgt_kind == 4 || tgt_kind == 5 || tgt_kind == 6 || tgt_kind == 7) {
                rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                if (rc != 0) {
                    return -1;
                }
                if (src_is_f32 != 0) {
                    rc = backend_enc_cvttss2si_rax_from_f32_bits_arch(elf_ctx, ta);
                    return rc;
                }
                rc = backend_enc_cvttsd2si_rax_from_f64_bits_arch(elf_ctx, ta);
                return rc;
            }
        }
    }
    if (tgt > 0) {
        tgt_kind = pipeline_type_kind_ord_at(arena, tgt);
        if (tgt_kind == 14) {
            src_tr = pipeline_expr_resolved_type_ref(arena, op);
            if (src_tr > 0) {
                src_kind = pipeline_type_kind_ord_at(arena, src_tr);
                if (src_kind == 0 || src_kind == 2 || src_kind == 8) {
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = backend_enc_cvtsi2ss_eax_from_i32_arch(elf_ctx, ta);
                    return rc;
                }
                if (src_kind == 3) {
                    mov_eax[0] = 137;
                    mov_eax[1] = 192;
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = pipeline_elf_ctx_append_bytes(elf_ctx, &mov_eax[0], 2);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = backend_enc_cvtsi2ss_eax_from_i64_arch(elf_ctx, ta);
                    return rc;
                }
                if (src_kind == 4 || src_kind == 6) {
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = backend_enc_cvtsi2ss_eax_from_u64_arch(elf_ctx, ta);
                    return rc;
                }
                if (src_kind == 5 || src_kind == 7) {
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = backend_enc_cvtsi2ss_eax_from_i64_arch(elf_ctx, ta);
                    return rc;
                }
                if (src_kind == 15) {
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = backend_enc_cvtsd2ss_eax_from_f64_bits_arch(elf_ctx, ta);
                    return rc;
                }
                if (glue_binop_operand_is_scalar_f64_elf_c(arena, ctx, op) != 0) {
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = backend_enc_cvtsd2ss_eax_from_f64_bits_arch(elf_ctx, ta);
                    return rc;
                }
            }
        }
    }
    if (tgt > 0) {
        tgt_kind = pipeline_type_kind_ord_at(arena, tgt);
        if (tgt_kind == 15) {
            src_tr = pipeline_expr_resolved_type_ref(arena, op);
            if (src_tr > 0) {
                src_kind = pipeline_type_kind_ord_at(arena, src_tr);
                if (src_kind == 4 || src_kind == 6) {
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = backend_enc_cvtsi2sd_rax_from_u64_arch(elf_ctx, ta);
                    return rc;
                }
                if (src_kind == 5 || src_kind == 7) {
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = backend_enc_cvtsi2sd_rax_from_i64_arch(elf_ctx, ta);
                    return rc;
                }
                if (src_kind == 3) {
                    mov_eax[0] = 137;
                    mov_eax[1] = 192;
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = pipeline_elf_ctx_append_bytes(elf_ctx, &mov_eax[0], 2);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = backend_enc_cvtsi2sd_rax_from_i64_arch(elf_ctx, ta);
                    return rc;
                }
                if (src_kind == 0 || src_kind == 2 || src_kind == 8) {
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = backend_enc_cvtsi2sd_rax_from_i32_arch(elf_ctx, ta);
                    return rc;
                }
                if (src_kind == 14) {
                    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
                    if (rc != 0) {
                        return -1;
                    }
                    rc = backend_enc_cvtss2sd_rax_from_f32_bits_arch(elf_ctx, ta);
                    return rc;
                }
            }
        }
    }
    if (tgt > 0) {
        tgt_kind = pipeline_type_kind_ord_at(arena, tgt);
        op_ko = pipeline_expr_kind_ord_at(arena, op);
        if ((tgt_kind == 9 || tgt_kind == 18) && op_ko == 3) {
            fnptr_off = glue_var_expr_stack_off_elf_c(arena, ctx, op);
            if (fnptr_off < 0) {
                fnptr_vlen = pipeline_expr_var_name_len(arena, op);
                if (fnptr_vlen > 0 && fnptr_vlen < 128) {
                    pipeline_expr_var_name_into(arena, op, &fnptr_vname[0]);
                    fnptr_mod = glue_emit_module_from_ctx(ctx);
                    if (fnptr_mod != 0) {
                        fnptr_fi = glue_module_func_index_by_name_c(fnptr_mod, &fnptr_vname[0],
                                                                   fnptr_vlen);
                        if (fnptr_fi >= 0) {
                            rc = pipe_modlet_lea_fn_sym_to_rax(elf_ctx, &fnptr_vname[0], fnptr_vlen,
                                                              ta);
                            return rc;
                        }
                    }
                }
            }
        }
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
    return rc;
}
