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
 * s427: rows()[1] of a [2][2]i32 call leaves that row in x1. The
 * index result is still an array and the stride is 8, so the i32
 * prefix does not see it. Emit mov x0, x1. The inner literal 0
 * of that row is the low word already in w0, so emit nothing.
 * A stored xs[1][0] still loads.
 * s428: make2()[1] of a [2]i64 call is x1. Emit mov x0, x1 and
 * do not ldr that payload. A stored [2]i64 still loads.
 * s429: make2()[0] of that call is already in x0. Emit nothing.
 * s430: a non-literal index of that call already left the i64 in
 * x0, so emit nothing. A stored [2]i64 still loads.
 * s432: make2()[1] of a [2]u64 call is x1. Emit mov x0, x1.
 * u64 is kind 4. i64 paths stay. A stored [2]u64 still loads.
 * s433: make2()[0] of that call is already in x0. Emit nothing.
 * s434: a non-literal index of that call already left the u64 in
 * x0, so emit nothing. A stored [2]u64 still loads.
 * s435: make2()[0] of a [2]f64 call is already in x0. Emit nothing.
 * f64 is kind 15. u64 and i64 paths stay. A stored [2]f64 still loads.
 * s436: make2()[1] of that call is x1. Emit mov x0, x1.
 * s437: a non-literal index of that call already left the f64
 * in x0, so emit nothing. A stored [2]f64 still loads.
 * s438: make2()[1] of a [2]usize call is x1. Emit mov x0, x1.
 * usize is kind 6. f64 paths stay. A stored [2]usize still loads.
 * s439: make2()[0] of that call is already in x0. Emit nothing.
 * s440: a non-literal index of that call already left the usize
 * in x0, so emit nothing. A stored [2]usize still loads.
 * s441: make2()[1] of a [2]isize call is x1. Emit mov x0, x1.
 * isize is kind 7. usize paths stay. A stored [2]isize still loads.
 * s442: make2()[0] of that call is already in x0. Emit nothing.
 * Index 1 stays on s441. A stored [2]isize still loads.
 * s443: a non-literal index of that call already left the isize
 * in x0, so emit nothing. Literal indexes stay.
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

/* 1 when base is CALL/METHOD of [2] arrays and each row is 8 bytes.
 * [2]i64 is not this shape: its element is a scalar. */
static int32_t s427_base_is_two_row_call(void *arena, int32_t base_ref) {
    int32_t bko;
    int32_t bty;
    int32_t elem;
    int32_t n_arr;
    if (base_ref <= 0) {
        return 0;
    }
    bko = pipeline_expr_kind_ord_at(arena, base_ref);
    if (bko != 48 && bko != 49) {
        return 0;
    }
    bty = pipeline_expr_resolved_type_ref(arena, base_ref);
    if (bty <= 0 || pipeline_type_kind_ord_at(arena, bty) != 10) {
        return 0;
    }
    n_arr = pipeline_type_array_size_at(arena, bty);
    if (n_arr != 2) {
        return 0;
    }
    elem = pipeline_type_elem_ref_at(arena, bty);
    if (elem <= 0 || pipeline_type_kind_ord_at(arena, elem) != 10) {
        return 0;
    }
    if (glue_array_lit_force_esz_from_elem_type_c(arena, elem) != 8) {
        return 0;
    }
    return 1;
}

/* 1 when expr is the literal index 1 of that two-row call. */
static int32_t s427_is_second_row_lit(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t lit;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s427_base_is_two_row_call(arena, base_ref) == 0) {
        return 0;
    }
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 1) {
        return 0;
    }
    return 1;
}

/* 1 when this index is literal 0 of rows()[0] or rows()[1].
 * The row is already in x0. A VAR outer base is not this shape. */
static int32_t s427_low_word_of_selected_row(void *arena, int32_t outer_ix, int32_t idx_ref) {
    int32_t lit;
    int32_t outer_base;
    int32_t outer_idx;
    int32_t olit;
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 0) {
        return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, outer_ix) != 47) {
        return 0;
    }
    outer_base = pipeline_expr_index_base_ref(arena, outer_ix);
    outer_idx = pipeline_expr_index_index_ref(arena, outer_ix);
    if (outer_base <= 0 || outer_idx <= 0) {
        return 0;
    }
    if (s427_base_is_two_row_call(arena, outer_base) == 0) {
        return 0;
    }
    olit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, outer_idx, &olit) == 0) {
        return 0;
    }
    if (olit != 0 && olit != 1) {
        return 0;
    }
    return 1;
}

/* 1 when base is CALL/METHOD of [2]i64. TYPE_I64 is kind 5. */
static int32_t s428_base_is_i64_pair(void *arena, int32_t base_ref) {
    int32_t bko;
    int32_t bty;
    int32_t elem;
    int32_t n_arr;
    if (base_ref <= 0) {
        return 0;
    }
    bko = pipeline_expr_kind_ord_at(arena, base_ref);
    if (bko != 48 && bko != 49) {
        return 0;
    }
    bty = pipeline_expr_resolved_type_ref(arena, base_ref);
    if (bty <= 0 || pipeline_type_kind_ord_at(arena, bty) != 10) {
        return 0;
    }
    n_arr = pipeline_type_array_size_at(arena, bty);
    if (n_arr != 2) {
        return 0;
    }
    elem = pipeline_type_elem_ref_at(arena, bty);
    if (elem <= 0 || pipeline_type_kind_ord_at(arena, elem) != 5) {
        return 0;
    }
    if (glue_array_lit_force_esz_from_elem_type_c(arena, elem) != 8) {
        return 0;
    }
    return 1;
}

/* 1 when expr is literal index 1 of that [2]i64 call. */
static int32_t s428_is_i64_index1(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t lit;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s428_base_is_i64_pair(arena, base_ref) == 0) {
        return 0;
    }
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 1) {
        return 0;
    }
    return 1;
}

/* 1 when base is CALL/METHOD of [2]u64. TYPE_U64 is kind 4.
 * PLATFORM: MACOS|DARWIN — i64 stays on s428. f64 stays off. */
static int32_t s432_base_is_u64_pair(void *arena, int32_t base_ref) {
    int32_t bko;
    int32_t bty;
    int32_t elem;
    int32_t n_arr;
    if (base_ref <= 0) {
        return 0;
    }
    bko = pipeline_expr_kind_ord_at(arena, base_ref);
    if (bko != 48 && bko != 49) {
        return 0;
    }
    bty = pipeline_expr_resolved_type_ref(arena, base_ref);
    if (bty <= 0 || pipeline_type_kind_ord_at(arena, bty) != 10) {
        return 0;
    }
    n_arr = pipeline_type_array_size_at(arena, bty);
    if (n_arr != 2) {
        return 0;
    }
    elem = pipeline_type_elem_ref_at(arena, bty);
    if (elem <= 0 || pipeline_type_kind_ord_at(arena, elem) != 4) {
        return 0;
    }
    if (glue_array_lit_force_esz_from_elem_type_c(arena, elem) != 8) {
        return 0;
    }
    return 1;
}

/* 1 when expr is literal index 1 of that [2]u64 call. Element 1 is x1. */
static int32_t s432_is_u64_index1(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t lit;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s432_base_is_u64_pair(arena, base_ref) == 0) {
        return 0;
    }
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 1) {
        return 0;
    }
    return 1;
}

/* 1 when expr is literal index 0 of a [2]u64 call. Element 0 is x0.
 * PLATFORM: MACOS|DARWIN — i64 index 0 stays on s429. */
static int32_t s433_is_u64_index0(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t lit;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s432_base_is_u64_pair(arena, base_ref) == 0) {
        return 0;
    }
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 0) {
        return 0;
    }
    return 1;
}

/* 1 when base is CALL/METHOD of [2]f64. TYPE_F64 is kind 15.
 * PLATFORM: MACOS|DARWIN — u64 stays on s432. i64 stays on s428. */
static int32_t s435_base_is_f64_pair(void *arena, int32_t base_ref) {
    int32_t bko;
    int32_t bty;
    int32_t elem;
    int32_t n_arr;
    if (base_ref <= 0) {
        return 0;
    }
    bko = pipeline_expr_kind_ord_at(arena, base_ref);
    if (bko != 48 && bko != 49) {
        return 0;
    }
    bty = pipeline_expr_resolved_type_ref(arena, base_ref);
    if (bty <= 0 || pipeline_type_kind_ord_at(arena, bty) != 10) {
        return 0;
    }
    n_arr = pipeline_type_array_size_at(arena, bty);
    if (n_arr != 2) {
        return 0;
    }
    elem = pipeline_type_elem_ref_at(arena, bty);
    if (elem <= 0 || pipeline_type_kind_ord_at(arena, elem) != 15) {
        return 0;
    }
    if (glue_array_lit_force_esz_from_elem_type_c(arena, elem) != 8) {
        return 0;
    }
    return 1;
}

/* 1 when expr is literal index 0 of a [2]f64 call. Element 0 is x0.
 * PLATFORM: MACOS|DARWIN — u64 index 0 stays on s433. */
static int32_t s435_is_f64_index0(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t lit;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s435_base_is_f64_pair(arena, base_ref) == 0) {
        return 0;
    }
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 0) {
        return 0;
    }
    return 1;
}

/* 1 when expr is literal index 1 of a [2]f64 call. Element 1 is x1.
 * PLATFORM: MACOS|DARWIN — u64 index 1 stays on s432. Index 0 stays on s435. */
static int32_t s436_is_f64_index1(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t lit;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s435_base_is_f64_pair(arena, base_ref) == 0) {
        return 0;
    }
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 1) {
        return 0;
    }
    return 1;
}

/* 1 when the index of a [2]f64 call is not a literal. Scale left the f64 in x0.
 * PLATFORM: MACOS|DARWIN — u64 variable index stays on s434. i64 stays on s430. */
static int32_t s437_is_f64_var_index(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t ko;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s435_base_is_f64_pair(arena, base_ref) == 0) {
        return 0;
    }
    ko = pipeline_expr_kind_ord_at(arena, idx_ref);
    if (ko == 0) {
        return 0;
    }
    return 1;
}

/* 1 when base is CALL/METHOD of [2]isize. TYPE_ISIZE is kind 7.
 * PLATFORM: MACOS|DARWIN — usize stays on s438. f64 stays on s435. */
static int32_t s441_base_is_isize_pair(void *arena, int32_t base_ref) {
    int32_t bko;
    int32_t bty;
    int32_t elem;
    int32_t n_arr;
    if (base_ref <= 0) {
        return 0;
    }
    bko = pipeline_expr_kind_ord_at(arena, base_ref);
    if (bko != 48 && bko != 49) {
        return 0;
    }
    bty = pipeline_expr_resolved_type_ref(arena, base_ref);
    if (bty <= 0 || pipeline_type_kind_ord_at(arena, bty) != 10) {
        return 0;
    }
    n_arr = pipeline_type_array_size_at(arena, bty);
    if (n_arr != 2) {
        return 0;
    }
    elem = pipeline_type_elem_ref_at(arena, bty);
    if (elem <= 0 || pipeline_type_kind_ord_at(arena, elem) != 7) {
        return 0;
    }
    if (glue_array_lit_force_esz_from_elem_type_c(arena, elem) != 8) {
        return 0;
    }
    return 1;
}

/* 1 when expr is literal index 1 of a [2]isize call. Element 1 is x1.
 * PLATFORM: MACOS|DARWIN — usize index 1 stays on s438. */
static int32_t s441_is_isize_index1(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t lit;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s441_base_is_isize_pair(arena, base_ref) == 0) {
        return 0;
    }
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 1) {
        return 0;
    }
    return 1;
}

/* 1 when expr is literal index 0 of a [2]isize call. Element 0 is x0.
 * PLATFORM: MACOS|DARWIN — index 1 stays on s441. usize index 0 stays on s439. */
static int32_t s442_is_isize_index0(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t lit;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s441_base_is_isize_pair(arena, base_ref) == 0) {
        return 0;
    }
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 0) {
        return 0;
    }
    return 1;
}

/* 1 when the index of a [2]isize call is not a literal. Scale left the isize in x0.
 * PLATFORM: MACOS|DARWIN — usize variable index stays on s440. Index 0 stays on s442. */
static int32_t s443_is_isize_var_index(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t ko;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s441_base_is_isize_pair(arena, base_ref) == 0) {
        return 0;
    }
    ko = pipeline_expr_kind_ord_at(arena, idx_ref);
    if (ko == 0) {
        return 0;
    }
    return 1;
}

/* 1 when base is CALL/METHOD of [2]usize. TYPE_USIZE is kind 6.
 * PLATFORM: MACOS|DARWIN — f64 stays on s435. u64 stays on s432. */
static int32_t s438_base_is_usize_pair(void *arena, int32_t base_ref) {
    int32_t bko;
    int32_t bty;
    int32_t elem;
    int32_t n_arr;
    if (base_ref <= 0) {
        return 0;
    }
    bko = pipeline_expr_kind_ord_at(arena, base_ref);
    if (bko != 48 && bko != 49) {
        return 0;
    }
    bty = pipeline_expr_resolved_type_ref(arena, base_ref);
    if (bty <= 0 || pipeline_type_kind_ord_at(arena, bty) != 10) {
        return 0;
    }
    n_arr = pipeline_type_array_size_at(arena, bty);
    if (n_arr != 2) {
        return 0;
    }
    elem = pipeline_type_elem_ref_at(arena, bty);
    if (elem <= 0 || pipeline_type_kind_ord_at(arena, elem) != 6) {
        return 0;
    }
    if (glue_array_lit_force_esz_from_elem_type_c(arena, elem) != 8) {
        return 0;
    }
    return 1;
}

/* 1 when expr is literal index 1 of a [2]usize call. Element 1 is x1.
 * PLATFORM: MACOS|DARWIN — f64 index 1 stays on s436. */
static int32_t s438_is_usize_index1(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t lit;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s438_base_is_usize_pair(arena, base_ref) == 0) {
        return 0;
    }
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 1) {
        return 0;
    }
    return 1;
}

/* 1 when expr is literal index 0 of a [2]usize call. Element 0 is x0.
 * PLATFORM: MACOS|DARWIN — index 1 stays on s438. f64 index 0 stays on s435. */
static int32_t s439_is_usize_index0(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t lit;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s438_base_is_usize_pair(arena, base_ref) == 0) {
        return 0;
    }
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 0) {
        return 0;
    }
    return 1;
}

/* 1 when the index of a [2]usize call is not a literal. Scale left the usize in x0.
 * PLATFORM: MACOS|DARWIN — f64 variable index stays on s437. Index 0 stays on s439. */
static int32_t s440_is_usize_var_index(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t ko;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s438_base_is_usize_pair(arena, base_ref) == 0) {
        return 0;
    }
    ko = pipeline_expr_kind_ord_at(arena, idx_ref);
    if (ko == 0) {
        return 0;
    }
    return 1;
}

/* 1 when expr is literal index 0 of a [2]i64 call. The value is x0. */
static int32_t s429_is_i64_index0(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t lit;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s428_base_is_i64_pair(arena, base_ref) == 0) {
        return 0;
    }
    lit = 0;
    if (pipeline_asm_cmp_expr_lit_i32_at(arena, idx_ref, &lit) == 0 || lit != 0) {
        return 0;
    }
    return 1;
}

/* 1 when the index of a [2]i64 call is not a literal. Scale left the i64 in x0. */
static int32_t s430_is_i64_var_index(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t ko;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s428_base_is_i64_pair(arena, base_ref) == 0) {
        return 0;
    }
    ko = pipeline_expr_kind_ord_at(arena, idx_ref);
    if (ko == 0) {
        return 0;
    }
    return 1;
}

/* 1 when the index of a [2]u64 call is not a literal. Scale left the u64 in x0.
 * PLATFORM: MACOS|DARWIN — i64 variable index stays on s430. */
static int32_t s434_is_u64_var_index(void *arena, int32_t expr_ref) {
    int32_t base_ref;
    int32_t idx_ref;
    int32_t ko;
    if (expr_ref <= 0) {
        return 0;
    }
    base_ref = pipeline_expr_index_base_ref(arena, expr_ref);
    idx_ref = pipeline_expr_index_index_ref(arena, expr_ref);
    if (base_ref <= 0 || idx_ref <= 0) {
        return 0;
    }
    if (s432_base_is_u64_pair(arena, base_ref) == 0) {
        return 0;
    }
    ko = pipeline_expr_kind_ord_at(arena, idx_ref);
    if (ko == 0) {
        return 0;
    }
    return 1;
}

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
    /* Second [2]i32 row is x1. esz is 8, so the i32 gate below misses it. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s427_is_second_row_lit(arena, expr_ref) != 0) {
        /* mov x0, x1 */
        if (backend_enc_append_u32_le_c(elf_ctx, 0xAA0103E0u) != 0) {
            return -1;
        }
        return 0;
    }
    /* Second i64 is x1. keep would ldr x0, [x0] and fault. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s428_is_i64_index1(arena, expr_ref) != 0) {
        /* mov x0, x1 */
        if (backend_enc_append_u32_le_c(elf_ctx, 0xAA0103E0u) != 0) {
            return -1;
        }
        return 0;
    }
    /* Second u64 is x1. keep would ldr x0, [x0] and fault. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s432_is_u64_index1(arena, expr_ref) != 0) {
        /* mov x0, x1 */
        if (backend_enc_append_u32_le_c(elf_ctx, 0xAA0103E0u) != 0) {
            return -1;
        }
        return 0;
    }
    /* Second f64 is x1. keep would add 8 and ldr. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s436_is_f64_index1(arena, expr_ref) != 0) {
        /* mov x0, x1 */
        if (backend_enc_append_u32_le_c(elf_ctx, 0xAA0103E0u) != 0) {
            return -1;
        }
        return 0;
    }
    /* Second usize is x1. keep would add 8 and ldr. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s438_is_usize_index1(arena, expr_ref) != 0) {
        /* mov x0, x1 */
        if (backend_enc_append_u32_le_c(elf_ctx, 0xAA0103E0u) != 0) {
            return -1;
        }
        return 0;
    }
    /* Second isize is x1. keep would add 8 and ldr. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s441_is_isize_index1(arena, expr_ref) != 0) {
        /* mov x0, x1 */
        if (backend_enc_append_u32_le_c(elf_ctx, 0xAA0103E0u) != 0) {
            return -1;
        }
        return 0;
    }
    /* Element 0 is already in x0. Do not ldr the payload. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s429_is_i64_index0(arena, expr_ref) != 0) {
        return 0;
    }
    /* u64 element 0 is already in x0. Do not ldr the payload. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s433_is_u64_index0(arena, expr_ref) != 0) {
        return 0;
    }
    /* f64 element 0 is already in x0. Do not ldr the payload. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s435_is_f64_index0(arena, expr_ref) != 0) {
        return 0;
    }
    /* usize element 0 is already in x0. Do not ldr the payload. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s439_is_usize_index0(arena, expr_ref) != 0) {
        return 0;
    }
    /* isize element 0 is already in x0. Do not ldr the payload. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s442_is_isize_index0(arena, expr_ref) != 0) {
        return 0;
    }
    /* Variable index: scale already selected x0 or x1. Do not ldr. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s430_is_i64_var_index(arena, expr_ref) != 0) {
        return 0;
    }
    /* Variable u64 index: scale already selected x0 or x1. Do not ldr. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s434_is_u64_var_index(arena, expr_ref) != 0) {
        return 0;
    }
    /* Variable f64 index: scale already selected x0 or x1. Do not ldr. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s437_is_f64_var_index(arena, expr_ref) != 0) {
        return 0;
    }
    /* Variable usize index: scale already selected x0 or x1. Do not ldr. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s440_is_usize_var_index(arena, expr_ref) != 0) {
        return 0;
    }
    /* Variable isize index: scale already selected x0 or x1. Do not ldr. */
    if (ta == 1 && esz == 8 && arena != 0 && elf_ctx != 0 &&
        s443_is_isize_var_index(arena, expr_ref) != 0) {
        return 0;
    }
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
    /* CALL=48, METHOD=49. A pointer base still needs the indirect load.
     * rows()[0][0] and rows()[1][0] already have the low word in w0. */
    if (bko != 48 && bko != 49) {
        if (s427_low_word_of_selected_row(arena, base_ref, idx_ref) != 0) {
            return 0;
        }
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
