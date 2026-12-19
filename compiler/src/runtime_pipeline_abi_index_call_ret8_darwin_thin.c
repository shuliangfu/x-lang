/*
 * s419: Darwin index of an 8-byte CALL/METHOD array return.
 * make() of return [1, 2] already leaves 1 in the low word of x0
 * and 2 in the high word. glue_emit_index_load_arms_elf_c then
 * emits ldrsw x0, [x0], so main treats that payload as a pointer
 * and prints OTHER. For ta == 1, element size 4, index literal 0,
 * and an 8-byte TYPE_ARRAY call or method, emit nothing: the later
 * sxtw reads element 0. s420: the same shape with index literal 1
 * emits lsr x0, x0, #32 so sxtw reads element 1. The scale twin must
 * not have added 4 first. s421: index literal 0 of a 16-byte
 * [4]i32 call also leaves element 0 in the low word of x0, so emit
 * nothing. s422: index literal 1 of that return is the high word
 * of x0, so it uses the same lsr. s423: index literal 2 of
 * that return is the low word of x1, so emit mov w0, w1.
 * s424: index literal 3 is the high word of x1, so emit
 * lsr x0, x1, #32. s425: a non-literal index of that return
 * already left the lane in w0, so emit nothing.
 * s426: a non-literal index of [2]i32 did the same from x0 alone.
 * Every other shape calls the renamed arms
 * body. INDEX and DEREF stay on that body. Do not edit the .x.
 * Does not claim three-end L4.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_emit_index_load_arms_elf_c_s419_keep(
    void *arena, void *elf_ctx, int32_t expr_ref, int32_t ta, int32_t esz);
extern int32_t pipeline_expr_index_base_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_index_index_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_resolved_type_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_array_size_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_elem_ref_at(void *arena, int32_t type_ref);
extern int32_t glue_array_lit_force_esz_from_elem_type_c(void *arena, int32_t elem);
extern int32_t pipeline_asm_cmp_expr_lit_i32_at(void *arena, int32_t expr_ref, int32_t *out_imm);
extern int32_t backend_enc_append_u32_le_c(void *elf_ctx, uint32_t word);

int32_t glue_emit_index_load_arms_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, int32_t ta,
                                       int32_t esz) {
    int32_t base_ref = 0;
    int32_t idx_ref = 0;
    int32_t bko = 0;
    int32_t bty = 0;
    int32_t btk = 0;
    int32_t n_arr = 0;
    int32_t elem = 0;
    int32_t elem_esz = 0;
    int32_t lit_ok = 0;
    int32_t lit = 0;
    int32_t idx_ko = 0;
    if (ta != 1 || esz != 4 || arena == 0 || elf_ctx == 0 || expr_ref <= 0) {
        return glue_emit_index_load_arms_elf_c_s419_keep(arena, elf_ctx, expr_ref, ta, esz);
    }
    /* The INDEX expression itself resolving to an array is the old early return. */
    bty = pipeline_expr_resolved_type_ref(arena, expr_ref);
    if (bty > 0 && pipeline_type_kind_ord_at(arena, bty) == 10) {
        return glue_emit_index_load_arms_elf_c_s419_keep(arena, elf_ctx, expr_ref, ta, esz);
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return glue_emit_index_load_arms_elf_c_s419_keep(arena, elf_ctx, expr_ref, ta, esz);
    }
    bko = pipeline_expr_kind_ord_at(arena, base_ref);
    /* CALL=48, METHOD=49. A pointer base still needs the indirect load. */
    if (bko != 48 && bko != 49) {
        return glue_emit_index_load_arms_elf_c_s419_keep(arena, elf_ctx, expr_ref, ta, esz);
    }
    bty = pipeline_expr_resolved_type_ref(arena, base_ref);
    if (bty <= 0) {
        return glue_emit_index_load_arms_elf_c_s419_keep(arena, elf_ctx, expr_ref, ta, esz);
    }
    btk = pipeline_type_kind_ord_at(arena, bty);
    if (btk != 10) {
        return glue_emit_index_load_arms_elf_c_s419_keep(arena, elf_ctx, expr_ref, ta, esz);
    }
    n_arr = pipeline_type_array_size_at(arena, bty);
    elem = pipeline_type_elem_ref_at(arena, bty);
    elem_esz = glue_array_lit_force_esz_from_elem_type_c(arena, elem);
    /* [2]i32, or [4]i32 whose first two elements sit in x0. */
    if (elem_esz != 4 || (n_arr != 2 && n_arr != 4)) {
        return glue_emit_index_load_arms_elf_c_s419_keep(arena, elf_ctx, expr_ref, ta, esz);
    }
    lit_ok = pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit);
    idx_ko = pipeline_expr_kind_ord_at(arena, idx_ref);
    /* Variable index: scale left the i32 in w0. */
    if ((n_arr == 4 || n_arr == 2) && idx_ko != 0) {
        return 0;
    }
    /* Element 2 of [4]i32 is w1. Do not ldrsw x0. [2]i32 index 2 stays on keep. */
    if (n_arr == 4 && lit_ok != 0 && lit == 2) {
        if (backend_enc_append_u32_le_c(elf_ctx, 0x2A0103E0u) != 0) {
            return -1;
        }
        return 0;
    }
    /* Element 3 is the high word of x1. [2]i32 index 3 stays on keep. */
    if (n_arr == 4 && lit_ok != 0 && lit == 3) {
        if (backend_enc_append_u32_le_c(elf_ctx, 0xD360FC20u) != 0) {
            return -1;
        }
        return 0;
    }
    /* Index 0 stays a no-op. Index 1 shifts. Anything else stays on keep. */
    if (lit_ok == 0 || (lit != 0 && lit != 1)) {
        return glue_emit_index_load_arms_elf_c_s419_keep(arena, elf_ctx, expr_ref, ta, esz);
    }
    if (lit == 0) {
        /* Low word of x0 is element 0. Do not ldrsw it. */
        return 0;
    }
    /* lsr x0, x0, #32. High word is element 1. Later sxtw reads w0. */
    if (backend_enc_append_u32_le_c(elf_ctx, 0xD360FC00u) != 0) {
        return -1;
    }
    return 0;
}
