/*
 * s415: Darwin tip glue_array_lit_emit_scalar_elem_to_rax_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi.x
 * glue_array_lit_emit_scalar_elem_to_rax_elf_c.
 * A non-float element must go through pipeline_asm_emit_expr_elf_c.
 * The linked body calls pipeline_asm_emit_expr_elf_c__s295_loser_*.
 * The loser emits an int literal and returns 0 for a binop without
 * emitting the add, so [1 + 1, 2] stores the array base and xs[0]
 * prints OTHER. This twin calls the winner short name.
 * Do not unwind s295. Do not edit the .x. Do not retwin s414.
 * Do not wire compiler/seeds/runtime_pipeline_abi.from_x.c.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_asm_array_lit_elem_type_ref(void *arena, int32_t array_lit_ref);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t glue_emit_float_lit_to_rax_elf_c(void *arena, void *elf_ctx, int32_t expr_ref,
                                               int32_t ta, int32_t force_ty_ref,
                                               int32_t call_abi_widen_f64);
extern int32_t pipeline_expr_float_bits_lo_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_float_bits_hi_at(void *arena, int32_t expr_ref);
extern int32_t glue_ieee_f64_bits_to_f32_bits(int32_t lo, int32_t hi);
extern int32_t backend_enc_mov_imm32_to_w0_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref,
                                           void *ctx, int32_t ta);

/*
 * Emit one ARRAY_LIT scalar element into rax.
 * Float-lit kind 1 keeps the f32/f64 pack. Every other kind calls
 * pipeline_asm_emit_expr_elf_c when ctx is non-null.
 * PLATFORM: MACOS|DARWIN.
 */
int32_t glue_array_lit_emit_scalar_elem_to_rax_elf_c(void *arena, void *elf_ctx,
                                                    int32_t array_lit_ref, int32_t elem_ref,
                                                    void *ctx, int32_t ta, int32_t force_esz) {
    int32_t eko = 0;
    int32_t ety = 0;
    int32_t ek = 0;
    int32_t lo = 0;
    int32_t hi = 0;
    int32_t fb = 0;
    int32_t rc = 0;
    if (arena == 0 || elf_ctx == 0 || elem_ref <= 0) {
        return -1;
    }
    eko = pipeline_expr_kind_ord_at(arena, elem_ref);
    /* EXPR_FLOAT_LIT = 1 */
    if (eko == 1) {
        ety = pipeline_asm_array_lit_elem_type_ref(arena, array_lit_ref);
        if (ety > 0) {
            ek = pipeline_type_kind_ord_at(arena, ety);
        } else {
            ek = -1;
        }
        /* TYPE_F32 = 14, TYPE_F64 = 15 */
        if (ek == 14 || ek == 15) {
            return glue_emit_float_lit_to_rax_elf_c(arena, elf_ctx, elem_ref, ta, ety, 0);
        }
        if (force_esz == 4) {
            lo = pipeline_expr_float_bits_lo_at(arena, elem_ref);
            hi = pipeline_expr_float_bits_hi_at(arena, elem_ref);
            fb = glue_ieee_f64_bits_to_f32_bits(lo, hi);
            rc = backend_enc_mov_imm32_to_w0_arch(elf_ctx, fb, ta);
            return rc;
        }
        return glue_emit_float_lit_to_rax_elf_c(arena, elf_ctx, elem_ref, ta, 0, 0);
    }
    if (ctx == 0) {
        return -1;
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, elem_ref, ctx, ta);
    return rc;
}
