/*
 * s396: Darwin tip pipeline_asm_emit_neg_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x pipeline_asm_emit_neg_elf_c.
 * -(a + b) emits the operand through pipeline_asm_emit_expr_elf_c.
 * That call was rewritten onto pipeline_asm_emit_expr_elf_c__s295_loser_*.
 * The loser emits no nested add, so negneg(3, 4) negates b and prints NO.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s395. Do not edit the .x.
 * Do not wire compiler/seeds/runtime_pipeline_abi.from_x.c.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t pipeline_expr_unary_operand_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t glue_binop_operand_is_scalar_f32_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t glue_binop_operand_is_scalar_f64_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t arch_arm64_enc_enc_u32_le(void *elf_ctx, int32_t word);
extern int32_t pipeline_elf_ctx_append_bytes(void *elf_ctx, void *bytes, int32_t n);
extern int32_t pipeline_expr_resolved_type_ref(void *arena, int32_t expr_ref);
extern int32_t glue_var_decl_type_ref_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int64_t pipeline_expr_int64_val_at(void *arena, int32_t expr_ref);
extern int32_t backend_enc_neg_eax_arch(void *elf_ctx, int32_t ta);
extern int32_t glue_enc_sxt_i32_result_to_rax_elf_c(void *elf_ctx, int32_t ta);
extern int32_t pipeline_type_named_name_into(void *arena, int32_t type_ref, uint8_t *out);

int32_t pipeline_asm_emit_neg_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                   int32_t ta) {
    int32_t op;
    int32_t rc;
    int32_t use_i64_neg;
    int32_t tr;
    int32_t kind_ord;
    int32_t tr_n;
    int32_t k_n;
    int32_t nlen;
    uint8_t nm[256];
    uint8_t btc32[4];
    uint8_t btc64[5];
    uint8_t neg_rax[3];
    uint8_t neg_x0[4];
    uint8_t and_ff[5];
    uint8_t and_ffff[5];
    int64_t v64;
    int64_t i32_min;
    int64_t i32_max;
    int32_t is_f32;
    int32_t is_f64;
    int32_t ko_op;
    int32_t i;

    op = 0;
    rc = 0;
    use_i64_neg = 0;
    tr = 0;
    kind_ord = -1;
    tr_n = 0;
    k_n = -1;
    nlen = 0;
    for (i = 0; i < 256; i = i + 1) {
        nm[i] = 0;
    }
    v64 = 0;
    i32_min = 0;
    i32_max = 0;
    is_f32 = 0;
    is_f64 = 0;
    ko_op = 0;
    if (arena == 0 || elf_ctx == 0 || ctx == 0 || expr_ref <= 0) {
        return -1;
    }
    op = pipeline_expr_unary_operand_ref_at(arena, expr_ref);
    if (op == 0) {
        return -1;
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, op, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    if (ta == 0 || ta == 1) {
        is_f32 = glue_binop_operand_is_scalar_f32_elf_c(arena, ctx, op);
        if (is_f32 != 0) {
            if (ta == 1) {
                rc = arch_arm64_enc_enc_u32_le(elf_ctx, 1387266049);
                if (rc != 0) {
                    return -1;
                }
                rc = arch_arm64_enc_enc_u32_le(elf_ctx, 1241579520);
                return rc;
            }
            btc32[0] = 0x0f;
            btc32[1] = 0xba;
            btc32[2] = 0xf8;
            btc32[3] = 0x1f;
            rc = pipeline_elf_ctx_append_bytes(elf_ctx, &btc32[0], 4);
            return rc;
        }
        is_f64 = glue_binop_operand_is_scalar_f64_elf_c(arena, ctx, op);
        if (is_f64 != 0) {
            if (ta == 1) {
                rc = arch_arm64_enc_enc_u32_le(elf_ctx, 0 - 756023295);
                if (rc != 0) {
                    return -1;
                }
                rc = arch_arm64_enc_enc_u32_le(elf_ctx, 0 - 905904128);
                return rc;
            }
            btc64[0] = 0x48;
            btc64[1] = 0x0f;
            btc64[2] = 0xba;
            btc64[3] = 0xf8;
            btc64[4] = 0x3f;
            rc = pipeline_elf_ctx_append_bytes(elf_ctx, &btc64[0], 5);
            return rc;
        }
    }
    tr = pipeline_expr_resolved_type_ref(arena, expr_ref);
    if (tr <= 0) {
        tr = pipeline_expr_resolved_type_ref(arena, op);
    }
    if (tr <= 0) {
        tr = glue_var_decl_type_ref_elf_c(arena, ctx, op);
    }
    if (tr > 0) {
        kind_ord = pipeline_type_kind_ord_at(arena, tr);
    }
    if (kind_ord == 4 || kind_ord == 5 || kind_ord == 6 || kind_ord == 7 || kind_ord == 9) {
        use_i64_neg = 1;
    }
    if (use_i64_neg == 0) {
        ko_op = pipeline_expr_kind_ord_at(arena, op);
        if (ko_op == 0) {
            v64 = pipeline_expr_int64_val_at(arena, op);
            i32_max = 2147483647;
            i32_min = (int64_t)0 - 2147483647 - 1;
            if (v64 < i32_min || v64 > i32_max) {
                use_i64_neg = 1;
            }
        }
    }
    if (use_i64_neg != 0) {
        if (ta == 0) {
            neg_rax[0] = 0x48;
            neg_rax[1] = 0xf7;
            neg_rax[2] = 0xd8;
            rc = pipeline_elf_ctx_append_bytes(elf_ctx, &neg_rax[0], 3);
            return rc;
        }
        if (ta == 1) {
            neg_x0[0] = 0xe0;
            neg_x0[1] = 0x03;
            neg_x0[2] = 0x00;
            neg_x0[3] = 0xcb;
            rc = pipeline_elf_ctx_append_bytes(elf_ctx, &neg_x0[0], 4);
            return rc;
        }
    }
    rc = backend_enc_neg_eax_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    tr_n = pipeline_expr_resolved_type_ref(arena, expr_ref);
    if (tr_n > 0) {
        k_n = pipeline_type_kind_ord_at(arena, tr_n);
    }
    if (k_n == 0) {
        return glue_enc_sxt_i32_result_to_rax_elf_c(elf_ctx, ta);
    }
    if (k_n == 2) {
        if (ta == 0) {
            and_ff[0] = 0x25;
            and_ff[1] = 0xff;
            and_ff[2] = 0x00;
            and_ff[3] = 0x00;
            and_ff[4] = 0x00;
            rc = pipeline_elf_ctx_append_bytes(elf_ctx, &and_ff[0], 5);
            return rc;
        }
    }
    if (k_n == 8) {
        nlen = pipeline_type_named_name_into(arena, tr_n, &nm[0]);
        if (nlen == 3 && nm[0] == 117 && nm[1] == 49 && nm[2] == 54) {
            if (ta == 0) {
                and_ffff[0] = 0x25;
                and_ffff[1] = 0xff;
                and_ffff[2] = 0xff;
                and_ffff[3] = 0x00;
                and_ffff[4] = 0x00;
                rc = pipeline_elf_ctx_append_bytes(elf_ctx, &and_ffff[0], 5);
                return rc;
            }
        }
    }
    return 0;
}
