/*
 * s397: Darwin tip pipeline_asm_emit_bitnot_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x pipeline_asm_emit_bitnot_elf_c.
 * ~(a + b) emits the operand through pipeline_asm_emit_expr_elf_c.
 * That call was rewritten onto pipeline_asm_emit_expr_elf_c__s295_loser_*.
 * The loser emits no nested add, so bitnot(3, 4) mvn's b and prints NO.
 * This twin calls the winner short name. Do not unwind s295.
 * Do not re-fold s396. Do not edit the .x.
 * Do not wire compiler/seeds/runtime_pipeline_abi.from_x.c.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t pipeline_expr_unary_operand_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t pipeline_expr_resolved_type_ref(void *arena, int32_t expr_ref);
extern int32_t glue_var_decl_type_ref_elf_c(void *arena, void *ctx, int32_t expr_ref);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t pipeline_elf_ctx_append_bytes(void *elf_ctx, void *bytes, int32_t n);
extern int32_t backend_enc_not_eax_arch(void *elf_ctx, int32_t ta);
extern int32_t glue_enc_sxt_i32_result_to_rax_elf_c(void *elf_ctx, int32_t ta);

int32_t pipeline_asm_emit_bitnot_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                      int32_t ta) {
    int32_t op;
    int32_t rc;
    int32_t use_i64_not;
    int32_t tr;
    int32_t kind_ord;
    uint8_t not_rax[3];
    uint8_t mvn_x0[4];

    op = 0;
    rc = 0;
    use_i64_not = 0;
    tr = 0;
    kind_ord = -1;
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
        use_i64_not = 1;
    }
    if (use_i64_not != 0) {
        if (ta == 0) {
            not_rax[0] = 0x48;
            not_rax[1] = 0xf7;
            not_rax[2] = 0xd0;
            rc = pipeline_elf_ctx_append_bytes(elf_ctx, &not_rax[0], 3);
            return rc;
        }
        if (ta == 1) {
            mvn_x0[0] = 0xe0;
            mvn_x0[1] = 0x03;
            mvn_x0[2] = 0x20;
            mvn_x0[3] = 0xaa;
            rc = pipeline_elf_ctx_append_bytes(elf_ctx, &mvn_x0[0], 4);
            return rc;
        }
    }
    rc = backend_enc_not_eax_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    if (kind_ord == 0) {
        return glue_enc_sxt_i32_result_to_rax_elf_c(elf_ctx, ta);
    }
    return 0;
}
