/*
 * s411: Darwin tip glue_emit_index_bounds_guard_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi_index_bounds_guard_thin.x
 * fixed-array literal arm (TYPE_ARRAY = 10, literal kind = 0).
 * xs[4] on a 4-element array adds the byte offset and loads. No compare.
 * A negative literal, or a literal at or past the array length, emits
 * the same panic as that arm. Slice bounds stay out: the length helper
 * exists only as glue_emit_slice_length_to_rbx_elf_c__demoted, so this
 * object does not call the short name. A slice index returns 0.
 * Do not edit the .x. Do not retwin the s399 address math.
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

int32_t glue_emit_index_bounds_guard_elf_c(void *arena, void *elf_ctx, void *ctx, int32_t ta,
                                          int32_t ix_ref, int32_t base_ref, int32_t idx_ref) {
    int32_t base_ty;
    int32_t bt_kind;
    int32_t is_slice;
    int32_t ko;
    int32_t lit_idx;
    int32_t array_sz;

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
    /* Slice length is only the demoted symbol. Skip, do not call it. */
    if (is_slice != 0) {
        return 0;
    }
    if (bt_kind != 10) {
        return 0;
    }
    ko = pipeline_expr_kind_ord_at(arena, idx_ref);
    if (ko != 0) {
        return 0;
    }
    lit_idx = pipeline_expr_int_val_at(arena, idx_ref);
    if (lit_idx < 0) {
        return pipeline_asm_emit_panic_int_div_zero_elf_c(elf_ctx, ta);
    }
    array_sz = pipeline_type_array_size_at(arena, base_ty);
    if (array_sz > 0 && lit_idx >= array_sz) {
        return pipeline_asm_emit_panic_int_div_zero_elf_c(elf_ctx, ta);
    }
    return 0;
}
