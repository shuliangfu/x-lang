/*
 * s399: Darwin tip glue_emit_index_eff_addr_scaled_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi_index_eff_addr_scaled_thin.x
 * glue_emit_index_eff_addr_scaled_elf_c.
 * The live Darwin product links the phase1 hollow weak stub
 * (mov w0, #0; ret). pipeline_asm_emit_index_elf_c then loads i32
 * through x0 still holding the last stored immediate, so xs[2] and
 * xs[a+b] SIGSEGV.
 * This twin is the address math of that .x: base into rax, literal
 * index adds iv*esz, otherwise push / emit idx / mov rbx / pop / scale.
 * The idx emit calls the winner short name pipeline_asm_emit_expr_elf_c.
 * Do not unwind s295. Do not edit the .x. Do not wire the from_x.c seed.
 * s650: xs[(xs[0] / xs[1])] of [8, 4, 9, 3] was a bus error.
 * The quotient is 2, so the load is xs[2], which is 9.
 * The div of two call-field indexes leaves 16. A one-hole
 * cleanup of 32 pops the saved base. Clean 16 for that div.
 * The hole-walk cap stays 1024. Do not add kind 10 here.
 * Do not re-fold s395-s398.
 *
 * s411: call glue_emit_index_bounds_guard_elf_c before the base, as the
 * .x does. The guard twin panics on a fixed-array literal that is out
 * of range. It does not call the demoted slice-length symbol.
 * Do not claim three-end L4 / STEP7.
 *
 * s420: make()[1] of return [1, 2] is an 8-byte payload in x0, not a
 * pointer. Adding iv*esz (4) then ldrsw treats that payload as an
 * address. For ta == 1, esz == 4, index literal 1, and a CALL or
 * METHOD whose type is [2]i32, skip the add. s422: make4()[1] of
 * return [1, 2, 3, 4] keeps element 1 in the high word of that same
 * x0, so the same literal also skips the add. s423: index literal 2
 * of that [4]i32 is the low word of x1, so do not add 8 to x0.
 * s424: index literal 3 is the high word of x1, so do not add 12.
 * s425: a non-literal index of that [4]i32 selects a lane from x0/x1.
 * s426: a non-literal index of [2]i32 selects a lane from x0 alone.
 * s427: rows()[1] of a [2][2]i32 call is the second 8-byte row in x1.
 * Adding 8 treats the x0 payload as a pointer. Skip that add.
 * s428: make2()[1] of a [2]i64 call is the whole of x1. Skip that
 * add too. A stored [2]i64 still scales. Index literal 0
 * already skips because iv == 0. s430: a non-literal index of
 * that call selects x0 or x1 from bit 0. A stored [2]i64 still
 * scales. s432: make2()[1] of a [2]u64 call is the whole of x1.
 * Skip that add. u64 is kind 4. i64, f64, and a stored array
 * still use their own paths. s434: a non-literal index of that
 * call selects x0 or x1 the same way an i64 pair does. A stored
 * [2]u64 still scales. s436: make2()[1] of a [2]f64 call is
 * the whole of x1. Skip that add. f64 is kind 15.
 * s437: a non-literal index of that call selects x0 or x1.
 * A stored [2]f64 still scales.
 * s438: make2()[1] of a [2]usize call is the whole of x1.
 * Skip that add. usize is kind 6. f64 stays on s436.
 * s440: a non-literal index of that call selects x0 or x1.
 * A stored [2]usize still scales.
 * s441: make2()[1] of a [2]isize call is the whole of x1.
 * Skip that add. isize is kind 7. usize stays on s438.
 * s443: a non-literal index of that call selects x0 or x1.
 * A stored [2]isize still scales.
 * s444: make2()[1] of a [2] named 8-byte struct. Element 1 is
 * the whole of x1. Field a is the low word. Field b is the
 * high word. Spill x1 and point x0 at it. mov w0, w1 would
 * clear field b. The field load still ldrsw's x0, and adds
 * 4 for field b. Do not add 8. isize stays on s441.
 * s445: make2()[0] of that call. Element 0 is already in x0.
 * Spill that register and point x0 at it. Field a is the
 * low word. Field b is four bytes later.
 * s446: index 1 keeps the high word. Same spill as index 0.
 * s447: a non-literal index selects x0 or x1, then spills that
 * register. The field load still ldrsw's. Literals stay.
 * A stored array still scales.
 * s449: make().xs[1] on Hold { xs: [2]i64 } is a field of a
 * 16-byte named struct call. The call leaves 1 in x0 and 2
 * in x1. The field is at offset 0, so the base emit does
 * not add. The fallthrough then adds 8 and the caller loads,
 * which treats the integer 1 as a pointer. Spill the pair
 * and point x0 at that slot before the add. A stored field
 * stays a memory address. A struct bigger than 16 bytes is
 * indirect: the caller must pass a slot in x8. That case is
 * s459. [2]i64 and the named 8-byte pair stay on s428 and
 * s444. Do not edit the .x.
 * s450: make().xs[1] on Hold32 { xs: [2]i32 } is a field of an
 * 8-byte named struct call. The call leaves both i32s in x0
 * and does not write x1. The fallthrough adds 4 and the
 * caller ldrsw's, so the packed payload is used as a pointer.
 * Spill x0 alone and point x0 at that slot before the add.
 * Do not stp x1. A 16-byte struct stays on s449. A direct
 * [2]i32 call stays on s420.
 * s451: Tail { a: i64, xs: [2]i32 }. The field is at offset 8.
 * The base emitter adds 8 to x0, which still holds field a.
 * Emit the call here, spill the pair, then add the field
 * offset to that address. Offset 0 stays on the base emitter.
 * s452: Neck { a: i32, xs: [2]i16 } is 12 bytes in x0 and x1.
 * A named miss is 4, so sizes other than 8 or 9..16 stay out.
 * Spill the pair before the field add. Do not treat x0 as a pointer.
 * s459: make().xs[0] on Flag { a: i32, xs: [4]bool } is a field of a
 * named struct call bigger than 16 bytes. The callee copies the home
 * to the caller's x8 and returns that pointer. This path never set
 * x8, so the later add and ldrb used a stale register. Allocate a
 * 16-aligned slot, move it to x8, emit the call, then add the field
 * offset. Leave the slot live. The user epilogue moves sp back from
 * x29, and the locals in that frame are x29-relative. Do not add sp
 * back before the load. Do not store through x8. 8 and 9..16 stay
 * on s450 and s449.
 * s476: a local array indexed by a sub of two index-divs pushes the
 * base, then emits the index. Each index-div nets one unmatched
 * sub sp, #32. The sub adds 32 back only for its right div, so the
 * whole index still nets one hole. The pop then reads the wrong
 * slot. Add those 32 bytes back after the index emit and before
 * the pop, only when that net is exactly one. A sub of two such
 * subs is also one: the sub emitter puts the right child's hole
 * back, and the count includes that restore. Do not add 64 here.
 * A literal index and (8/2)-(9/3) net zero. Do not add sp on the
 * x8 path above.
 * Do not edit the pair arms.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_emit_index_eff_addr_base_elf_c(void *arena, void *elf_ctx, int32_t ix_ref,
                                                  void *ctx, int32_t ta);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_unary_operand_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_as_operand_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_call_arg_ref(void *arena, int32_t expr_ref, int32_t idx);
extern int32_t pipeline_expr_int_val_at(void *arena, int32_t expr_ref);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t glue_emit_index_rax_plus_rbx_scaled_elf_c(void *elf_ctx, int32_t esz, int32_t ta);
extern int32_t backend_enc_add_imm_to_rax_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t glue_emit_index_bounds_guard_elf_c(void *arena, void *elf_ctx, void *ctx,
                                                 int32_t ta, int32_t ix_ref, int32_t base_ref,
                                                 int32_t idx_ref);
extern int32_t pipeline_expr_resolved_type_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_array_size_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_elem_ref_at(void *arena, int32_t type_ref);
extern int32_t glue_array_lit_force_esz_from_elem_type_c(void *arena, int32_t elem);
extern int32_t backend_enc_append_u32_le_c(void *elf_ctx, uint32_t word);
extern int32_t pipeline_expr_field_access_base_ref(void *arena, int32_t fa_ref);
extern int32_t pipeline_expr_field_access_layout_offset(void *arena, void *mod, int32_t fa_ref);
extern int32_t pipeline_expr_field_access_is_enum_variant(void *arena, int32_t fa_ref);
extern void *pipeline_asm_emit_module_ref_c(void);
extern void *glue_asm_ctx_module_ref_c(void *asm_ctx);
extern int32_t glue_type_size_simple(void *module, void *arena, int32_t ty_ref, int32_t depth);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
extern int32_t pipeline_expr_index_base_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_left_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_right_ref_at(void *arena, int32_t expr_ref);

/* 2 or 4 when base is a CALL or METHOD of that many i32 elements. 0 otherwise. */
static int32_t s420_base_is_ret8_i32_pair(void *arena, int32_t base_ref) {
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
    if (n_arr != 2 && n_arr != 4) {
        return 0;
    }
    elem = pipeline_type_elem_ref_at(arena, bty);
    if (glue_array_lit_force_esz_from_elem_type_c(arena, elem) != 4) {
        return 0;
    }
    return n_arr;
}

/* 1 when base is CALL/METHOD of [2] arrays and each row is 8 bytes.
 * [2]i64 has element size 8 too, but that element is not an array. */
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

/* 1 when base is CALL/METHOD of [2]i64. Element kind 5, eight bytes.
 * A stored local is not a call. An array row stays on s427. */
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
    /* TYPE_I64 = 5. u64 is 4 and f64 is 15. */
    if (elem <= 0 || pipeline_type_kind_ord_at(arena, elem) != 5) {
        return 0;
    }
    if (glue_array_lit_force_esz_from_elem_type_c(arena, elem) != 8) {
        return 0;
    }
    return 1;
}

/* 1 when base is CALL/METHOD of [2]u64. Element kind 4, eight bytes.
 * A stored local is not a call. i64 stays on s428. f64 stays off.
 * PLATFORM: MACOS|DARWIN */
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
    /* TYPE_U64 = 4. i64 is 5 and f64 is 15. */
    if (elem <= 0 || pipeline_type_kind_ord_at(arena, elem) != 4) {
        return 0;
    }
    if (glue_array_lit_force_esz_from_elem_type_c(arena, elem) != 8) {
        return 0;
    }
    return 1;
}

/* 1 when base is CALL/METHOD of [2]f64. TYPE_F64 is kind 15.
 * PLATFORM: MACOS|DARWIN — u64 stays on s432. i64 stays on s428. */
static int32_t s436_base_is_f64_pair(void *arena, int32_t base_ref) {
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

/* 1 when base is CALL/METHOD of [2]isize. TYPE_ISIZE is kind 7.
 * PLATFORM: MACOS|DARWIN — usize stays on s438. f64 stays on s436. */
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

/* 1 when base is CALL/METHOD of [2]T and T is a named 8-byte struct.
 * TYPE_NAMED is kind 8. PLATFORM: MACOS|DARWIN — isize stays on s441.
 * A stored array is not a call. */
static int32_t s444_base_is_named8_pair(void *arena, int32_t base_ref) {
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
    if (elem <= 0 || pipeline_type_kind_ord_at(arena, elem) != 8) {
        return 0;
    }
    if (glue_array_lit_force_esz_from_elem_type_c(arena, elem) != 8) {
        return 0;
    }
    return 1;
}

/* 1 when base is CALL/METHOD of [2]usize. TYPE_USIZE is kind 6.
 * PLATFORM: MACOS|DARWIN — f64 stays on s436. u64 stays on s432. */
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

/* Leave the selected i32 in w0. x0 holds elements 0 and 1. x1 holds 2 and 3. */
static int32_t s425_extract_i32_lane(void *arena, void *elf_ctx, int32_t idx_ref, void *ctx,
                                     int32_t ta) {
    int32_t rc;
    /* stp x0, x1, [sp, #-16]! */
    if (backend_enc_append_u32_le_c(elf_ctx, 0xA9BF07E0u) != 0) {
        return -1;
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, idx_ref, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    /* mov x4, x0. Then ldp the pair back and pick the lane. */
    if (backend_enc_append_u32_le_c(elf_ctx, 0xAA0003E4u) != 0) {
        return -1;
    }
    /* ldp x2, x3, [sp], #16 */
    if (backend_enc_append_u32_le_c(elf_ctx, 0xA8C10FE2u) != 0) {
        return -1;
    }
    /* tst w4, #2; csel x2, x3, x2, ne. Bit 1 selects the high pair. */
    if (backend_enc_append_u32_le_c(elf_ctx, 0x721F009Fu) != 0) {
        return -1;
    }
    if (backend_enc_append_u32_le_c(elf_ctx, 0x9A821062u) != 0) {
        return -1;
    }
    /* lsr x3, x2, #32; tst w4, #1; csel x0, x3, x2, ne. */
    if (backend_enc_append_u32_le_c(elf_ctx, 0xD360FC43u) != 0) {
        return -1;
    }
    if (backend_enc_append_u32_le_c(elf_ctx, 0x7200009Fu) != 0) {
        return -1;
    }
    if (backend_enc_append_u32_le_c(elf_ctx, 0x9A821060u) != 0) {
        return -1;
    }
    return 0;
}

/* [2]i32 call: both elements are in x0. Bit 0 of the index picks the high word. */
static int32_t s426_extract_i32_pair(void *arena, void *elf_ctx, int32_t idx_ref, void *ctx,
                                     int32_t ta) {
    int32_t rc;
    /* str x0, [sp, #-16]! */
    if (backend_enc_append_u32_le_c(elf_ctx, 0xF81F0FE0u) != 0) {
        return -1;
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, idx_ref, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    /* mov x4, x0 */
    if (backend_enc_append_u32_le_c(elf_ctx, 0xAA0003E4u) != 0) {
        return -1;
    }
    /* ldr x2, [sp], #16 */
    if (backend_enc_append_u32_le_c(elf_ctx, 0xF84107E2u) != 0) {
        return -1;
    }
    /* tst w4, #1; lsr x3, x2, #32; csel x0, x3, x2, ne */
    if (backend_enc_append_u32_le_c(elf_ctx, 0x7200009Fu) != 0) {
        return -1;
    }
    if (backend_enc_append_u32_le_c(elf_ctx, 0xD360FC43u) != 0) {
        return -1;
    }
    if (backend_enc_append_u32_le_c(elf_ctx, 0x9A821060u) != 0) {
        return -1;
    }
    return 0;
}

/* [2]i64 call: element 0 is x0 and element 1 is x1. Bit 0 picks x1. */
static int32_t s430_extract_i64_pair(void *arena, void *elf_ctx, int32_t idx_ref, void *ctx,
                                     int32_t ta) {
    int32_t rc;
    /* stp x0, x1, [sp, #-16]! */
    if (backend_enc_append_u32_le_c(elf_ctx, 0xA9BF07E0u) != 0) {
        return -1;
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, idx_ref, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    /* mov x4, x0 */
    if (backend_enc_append_u32_le_c(elf_ctx, 0xAA0003E4u) != 0) {
        return -1;
    }
    /* ldp x2, x3, [sp], #16 */
    if (backend_enc_append_u32_le_c(elf_ctx, 0xA8C10FE2u) != 0) {
        return -1;
    }
    /* tst w4, #1; csel x0, x3, x2, ne */
    if (backend_enc_append_u32_le_c(elf_ctx, 0x7200009Fu) != 0) {
        return -1;
    }
    if (backend_enc_append_u32_le_c(elf_ctx, 0x9A821060u) != 0) {
        return -1;
    }
    return 0;
}

/* 16 or 8 when base is a field of a CALL/METHOD that returns a
 * named struct of that size. Writes the field offset when out_off
 * is set, and the call expr when out_recv is set. 16 means x0/x1
 * hold the struct. 8 means only x0 does. 0 means no match.
 * PLATFORM: MACOS|DARWIN — s444's [2] named-8 pair is not a field.
 * A direct array call stays on s420 or s428. An enum variant stays
 * on the base emitter. */
static int32_t s449_reg_struct_field_size(void *arena, void *ctx, int32_t base_ref, int32_t *out_off,
                                         int32_t *out_recv) {
    int32_t bko;
    int32_t recv;
    int32_t rko;
    int32_t rty;
    int32_t off;
    int32_t sz;
    void *mod;
    if (base_ref <= 0 || arena == 0) {
        return 0;
    }
    bko = pipeline_expr_kind_ord_at(arena, base_ref);
    /* FIELD = 44. A direct [2]i64 call stays on s428. */
    if (bko != 44) {
        return 0;
    }
    if (pipeline_expr_field_access_is_enum_variant(arena, base_ref) != 0) {
        return 0;
    }
    recv = pipeline_expr_field_access_base_ref(arena, base_ref);
    if (recv <= 0) {
        return 0;
    }
    rko = pipeline_expr_kind_ord_at(arena, recv);
    if (rko != 48 && rko != 49) {
        return 0;
    }
    rty = pipeline_expr_resolved_type_ref(arena, recv);
    /* TYPE_NAMED = 8. An array return is a different gate. */
    if (rty <= 0 || pipeline_type_kind_ord_at(arena, rty) != 8) {
        return 0;
    }
    mod = pipeline_asm_emit_module_ref_c();
    if (mod == 0 && ctx != 0) {
        mod = glue_asm_ctx_module_ref_c(ctx);
    }
    if (mod == 0) {
        return 0;
    }
    sz = glue_type_size_simple(mod, arena, rty, 0);
    /* 8 is x0 only. 9..16 still use x0 and x1. 4 is a named miss. */
    if (sz != 8 && (sz <= 8 || sz > 16)) {
        return 0;
    }
    off = pipeline_expr_field_access_layout_offset(arena, mod, base_ref);
    if (off < 0) {
        return 0;
    }
    if (out_off != 0) {
        *out_off = off;
    }
    if (out_recv != 0) {
        *out_recv = recv;
    }
    return sz;
}

/* stp x0, x1, [sp, #-16]! ; mov x0, sp. The caller then adds the index. */
static int32_t s449_spill_reg16_struct(void *elf_ctx) {
    if (backend_enc_append_u32_le_c(elf_ctx, 0xA9BF07E0u) != 0) {
        return -1;
    }
    if (backend_enc_append_u32_le_c(elf_ctx, 0x910003E0u) != 0) {
        return -1;
    }
    return 0;
}

/* str x0, [sp, #-16]! ; mov x0, sp. x1 is not part of this return. */
static int32_t s450_spill_reg8_struct(void *elf_ctx) {
    if (backend_enc_append_u32_le_c(elf_ctx, 0xF81F0FE0u) != 0) {
        return -1;
    }
    if (backend_enc_append_u32_le_c(elf_ctx, 0x910003E0u) != 0) {
        return -1;
    }
    return 0;
}

/* Spill the register payload. 8 uses x0 only. 9..16 use both. */
static int32_t s449_spill_sized(void *elf_ctx, int32_t zreg) {
    if (zreg > 8 && zreg <= 16) {
        return s449_spill_reg16_struct(elf_ctx);
    }
    if (zreg == 8) {
        return s450_spill_reg8_struct(elf_ctx);
    }
    return 0;
}

/* 1 when base is a field of a CALL or METHOD whose named return is
 * bigger than 16 bytes. That return is indirect. Writes the field
 * offset, the call expr, and the 16-aligned slot size. 0 leaves the
 * base emitter in charge. A stored field is not a call. An enum
 * variant stays on the base emitter. 8 and 9..16 stay on s449.
 * PLATFORM: MACOS|DARWIN — the slot is passed in x8. */
static int32_t s459_indirect_named_field(void *arena, void *ctx, int32_t base_ref, int32_t *out_off,
                                        int32_t *out_recv, int32_t *out_slot) {
    int32_t bko;
    int32_t recv;
    int32_t rko;
    int32_t rty;
    int32_t off;
    int32_t sz;
    int32_t n;
    void *mod;
    if (base_ref <= 0 || arena == 0) {
        return 0;
    }
    bko = pipeline_expr_kind_ord_at(arena, base_ref);
    /* FIELD = 44. */
    if (bko != 44) {
        return 0;
    }
    if (pipeline_expr_field_access_is_enum_variant(arena, base_ref) != 0) {
        return 0;
    }
    recv = pipeline_expr_field_access_base_ref(arena, base_ref);
    if (recv <= 0) {
        return 0;
    }
    rko = pipeline_expr_kind_ord_at(arena, recv);
    if (rko != 48 && rko != 49) {
        return 0;
    }
    rty = pipeline_expr_resolved_type_ref(arena, recv);
    /* TYPE_NAMED = 8. */
    if (rty <= 0 || pipeline_type_kind_ord_at(arena, rty) != 8) {
        return 0;
    }
    mod = pipeline_asm_emit_module_ref_c();
    if (mod == 0 && ctx != 0) {
        mod = glue_asm_ctx_module_ref_c(ctx);
    }
    if (mod == 0) {
        return 0;
    }
    sz = glue_type_size_simple(mod, arena, rty, 0);
    /* s449 owns 8 and 9..16. A named miss of 4 stays out. */
    if (sz <= 16) {
        return 0;
    }
    n = (sz + 15) & ~15;
    /* One unshifted sub immediate. 16-aligned, at most 4080. */
    if (n <= 16 || n > 4080) {
        return 0;
    }
    off = pipeline_expr_field_access_layout_offset(arena, mod, base_ref);
    if (off < 0) {
        return 0;
    }
    if (out_off != 0) {
        *out_off = off;
    }
    if (out_recv != 0) {
        *out_recv = recv;
    }
    if (out_slot != 0) {
        *out_slot = n;
    }
    return 1;
}

/* sub sp, sp, #n ; mov x8, sp. n is 16-aligned.
 * The user epilogue moves sp back from x29. Do not add sp back here:
 * the following load still reads this slot.
 * PLATFORM: MACOS|DARWIN — AAPCS64 keeps sp 16-aligned across the call. */
static int32_t s459_slot_to_x8(void *elf_ctx, int32_t n) {
    uint32_t word;
    if (n <= 16 || (n & 15) != 0 || n > 4080) {
        return -1;
    }
    /* sub sp, sp, #n */
    word = 0xD10003FFu | ((uint32_t)n << 10);
    if (backend_enc_append_u32_le_c(elf_ctx, word) != 0) {
        return -1;
    }
    /* add x8, sp, #0 */
    if (backend_enc_append_u32_le_c(elf_ctx, 0x910003E8u) != 0) {
        return -1;
    }
    return 0;
}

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

/* One-level: this node, or a binop child, is an index of a call field.
 * Not recursive. The sub of two index-divs returns 0 here. */
static int32_t s476_right_drops_32(void *arena, int32_t expr_ref) {
    int32_t ko;
    int32_t left_child;
    int32_t right_child;

    if (expr_ref <= 0) {
        return 0;
    }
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

/* Net unmatched sub sp, #32 units. An index of a call field is 1.
 * A binop sums its children, then subtracts 1 when its right child
 * already caused the emitter to add 32 back. A sub of two index-divs
 * is 1. s478: a sub of two such subs is 1 too. Kind 5 restores that
 * right-child hole even when the one-level test misses the sub.
 * s479: an add of two such subs is the same. Kind 4 restores it.
 * s480: a mul of two such subs is the same. Kind 6 restores it.
 * s481: an and of two such subs is the same. Kind 11 restores it.
 * s482: an or of two such subs is the same. Kind 12 restores it.
 * s483: a xor of two such subs is the same. Kind 13 restores it.
 * s484: a div of two such subs is the same. Kind 7 restores it.
 * s485: a mod of two such subs is the same. Kind 8 restores it.
 * s486: a shl of two such subs is the same. Kind 9 restores it.
 * s487: a shr of two such subs is the same. Kind 10 restores it.
 * s488: unary neg (kind 22) of that sub is still the operand's one hole.
 * The neg emitter does not pop a saved base.
 * s489: an i32 cast (kind 54) of that sub is still the operand's one hole.
 * The cast does not pop the saved base.
 * s490: bitwise not (kind 23) of that sub is still the operand's one hole.
 * mvn does not pop the saved base. Kind 24 stays 0.
 * s491: a call whose argument is that sub still has the argument hole.
 * The call stores the value, then bl. It does not add the 32 back.
 * A literal index is 0. Depth past 1024 stays 0.
 * One thousand twenty-one nested calls put the index leaves at depth 1024.
 * PLATFORM: MACOS|DARWIN — general scaled-index fallback only. */
static int32_t s476_hole_units_at(void *arena, int32_t expr_ref, int32_t depth) {
    int32_t ko;
    int32_t left_child;
    int32_t right_child;
    int32_t nr;
    int32_t n;
    int32_t arg;
    int32_t i;

    if (expr_ref <= 0 || depth > 1024) {
        return 0;
    }
    if (s463_index_of_call_field(arena, expr_ref) != 0) {
        return 1;
    }
    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    /* Unary neg and bitwise not do not pop. The operand hole stays open. */
    if (ko == 22 || ko == 23) {
        return s476_hole_units_at(arena, pipeline_expr_unary_operand_ref_at(arena, expr_ref), depth + 1);
    }
    /* i32 cast does not pop. The operand's open hole is still open. */
    if (ko == 54) {
        return s476_hole_units_at(arena, pipeline_expr_as_operand_ref_at(arena, expr_ref), depth + 1);
    }
    /* A call keeps each argument hole. Stop at the first missing arg. */
    if (ko == 48) {
        n = 0;
        for (i = 0; i < 8; i = i + 1) {
            arg = pipeline_expr_call_arg_ref(arena, expr_ref, i);
            if (arg <= 0) {
                return n;
            }
            n = n + s476_hole_units_at(arena, arg, depth + 1);
        }
        return n;
    }
    if (!((ko >= 4 && ko <= 21) || (ko >= 28 && ko <= 38))) {
        return 0;
    }
    left_child = pipeline_expr_binop_left_ref_at(arena, expr_ref);
    right_child = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    n = s476_hole_units_at(arena, left_child, depth + 1);
    nr = s476_hole_units_at(arena, right_child, depth + 1);
    n = n + nr;
    if (s476_right_drops_32(arena, right_child) != 0) {
        n = n - 1;
    } else if (nr == 1 && (ko >= 4 && ko <= 13)) {
        n = n - 1;
    }
    if (n < 0) {
        return 0;
    }
    /* Kind 7 is div. The div emitter already pops the call-field
     * slot and the pushed local before this cleanup. Counting the
     * call-field as 1 would clean 32 and drop the saved base.
     * The measured local is 3, not 0. A zero hole stays on the old pop.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 7) {
        if (s463_index_of_call_field(arena, left_child) != 0) {
            if (pipeline_expr_kind_ord_at(arena, right_child) == 3) {
                return 0;
            }
        }
    }
    /* Kind 8 is mod. The mod emitter already pops the call-field
     * slot and the pushed local before this cleanup. Counting the
     * call-field as 1 would clean 32 and drop the saved base.
     * The measured local is 3, not 0. A zero hole stays on the old pop.
     * Do not add kind 10 here. Do not return 16 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 8) {
        if (s463_index_of_call_field(arena, left_child) != 0) {
            if (pipeline_expr_kind_ord_at(arena, right_child) == 3) {
                return 0;
            }
        }
    }
    /* Kind 9 is shl. The shift emitter already pops the call-field
     * slot and the pushed local before this cleanup. Counting the
     * call-field as 1 would clean 32 and drop the saved base.
     * The measured local is 0. A zero hole stays on the old pop.
     * Do not add kind 10 here. Do not return 16 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 9) {
        if (s463_index_of_call_field(arena, left_child) != 0) {
            if (pipeline_expr_kind_ord_at(arena, right_child) == 3) {
                return 0;
            }
        }
    }
    return n;
}

/* Net unmatched sub sp, #32 units of an index expression.
 * The bounds guard calls this. Do not copy the walk.
 * PLATFORM: MACOS|DARWIN */
int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref) {
    return s476_hole_units_at(arena, expr_ref, 0);
}

/* A div of two call-field indexes leaves 16. A sub of two such
 * leftovers leaves 16. One hole is still 32 for every other index.
 * depth is a cycle guard, not the hole-walk cap (that cap stays 1024).
 * PLATFORM: MACOS|DARWIN. */
static int32_t s650_div_of_call_fields(void *arena, int32_t expr_ref, int32_t depth) {
    int32_t ko;
    int32_t left_ref;
    int32_t right_ref;

    if (depth >= 32) {
        return 0;
    }
    /* A call-field index itself leaves 16. The hole walk still counts it as 1.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (s463_index_of_call_field(arena, expr_ref) != 0) {
        return 16;
    }
    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    if (ko == 7) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s463_index_of_call_field(arena, left_ref) != 0) {
            if (s463_index_of_call_field(arena, right_ref) != 0) {
                return 16;
            }
            /* Kind 0 is an integer literal. It does not leave 16.
             * A div of a call-field index and that literal still leaves 16.
             * The measured literal is 1, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
            /* Kind 4 is add. A call-field divided by this add of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 0. The left local is 3.
             * 0 plus 3 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The add loads the right local into x1, then the left local
             * into x0, then add w0, w1, w0, then sxtw.
             * That opcode is not add x0, x0, x1.
             * The sum is copied into x1. x1 is the divisor.
             * The call-field is loaded back into x0. x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the add. Do not swap the div.
             * The literal-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 6 is mul. A call-field divided by this mul of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 1. The left local is 3.
             * 3 times 1 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The mul loads the right local into x1, then the left local
             * into x0, then mul w0, w0, w1, then sxtw.
             * That opcode is not mul x0, x0, x1.
             * The product is copied into x1. x1 is the divisor.
             * The call-field is loaded back into x0. x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the mul. Do not swap the div.
             * The add-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 5 is sub. A call-field divided by this sub of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 0. The left local is 3.
             * 3 minus 0 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The sub loads the left local into x1 from [x29, #0x18],
             * then the right local into x0 from [x29, #0x10],
             * then sub x0, x1, x0, then sxtw.
             * That load order is the opposite of the mul.
             * That opcode is not sub x0, x0, x1.
             * The difference is copied into x1. x1 is the divisor.
             * The call-field is loaded back into x0. x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the sub. Do not swap the div.
             * The mul-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 7 is div. A call-field divided by this div of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 1. The left local is 3.
             * 3 divided by 1 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * The measured run returned 1, not 4. That is not a bus error.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The inner div loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18],
             * then sdiv x0, x0, x1.
             * That load order matches the mul. It is not the sub order.
             * There is no stack cleanup between that inner sdiv and the copy
             * of the quotient into x1.
             * x1 is then the outer divisor. The call-field is loaded back
             * into x0. x0 is the outer dividend.
             * A zero-divisor check sits before each sdiv. Neither branch
             * is taken. The inner divisor is 1, not 0. The outer divisor
             * is 3, not 0.
             * The cleanup is immediately after the later sdiv, before lsl #2.
             * Do not swap either div.
             * The sub-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 8 is mod. A call-field divided by this mod of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 4. The left local is 3.
             * 3 modulo 4 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The mod loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18].
             * That load order matches the mul.
             * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw.
             * That pair is not sdiv x0, x0, x1.
             * The remainder is copied into x1. x1 is the outer divisor.
             * The call-field is loaded back into x0. x0 is the dividend.
             * A zero check sits before the mod and before the outer sdiv.
             * Neither branch is taken.
             * The modulus is 4, not 0. The outer divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that
             * later sdiv, before lsl #2.
             * Do not swap the mod. Do not swap the outer div.
             * The div-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 11 is and. A call-field divided by this and of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 3. The left local is 3.
             * 3 bitwise-and 3 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The and loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18],
             * then and x0, x0, x1, then mov x1, x0.
             * There is no sxtw between that and and the copy into x1.
             * That opcode is not and w0, w0, w1.
             * That load order matches the mul.
             * x1 is the divisor. The call-field is loaded back into x0.
             * x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the and. Do not swap the div.
             * The mod-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 12 is or. A call-field divided by this or of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 1. The left local is 3.
             * 3 bitwise-or 1 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The or loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18],
             * then orr x0, x0, x1, then mov x1, x0.
             * There is no sxtw between that orr and the copy into x1.
             * That opcode is not orr w0, w0, w1.
             * That load order matches the mul.
             * x1 is the divisor. The call-field is loaded back into x0.
             * x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the or. Do not swap the div.
             * The and-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 13 is xor. A call-field divided by this xor of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 1. The left local is 2.
             * 2 bitwise-xor 1 is 3. 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The xor loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18],
             * then eor x0, x0, x1, then mov x1, x0.
             * There is no sxtw between that eor and the copy into x1.
             * That opcode is not eor w0, w0, w1.
             * That load order matches the mul.
             * x1 is the divisor. The call-field is loaded back into x0.
             * x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the xor. Do not swap the div.
             * The or-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            /* Kind 9 is shl. A call-field divided by this shl of two locals
             * still leaves 16. The left is a call-field index.
             * The hole walk counts the call-field as 1 and the two locals
             * as 0, so it cleans 32.
             * The right local is 0. The left local is 3.
             * 3 shifted left by 0 is 3. A shift count of 0 is the identity.
             * 3 divided by 3 is 1.
             * The index is 1. The element at 1 is 4.
             * Cleaning 32 pops the saved base.
             * The call-field is stored at [x29, #0x30] on the index site.
             * The shl loads the right local into x1 from [x29, #0x10],
             * then the left local into x0 from [x29, #0x18],
             * then mov x2, x1, then lsl w0, w0, w2, then mov x1, x0.
             * There is no sxtw between that lsl and the copy into x1.
             * That opcode is not lsl x0, x0, x1.
             * That lsl is not the index scale lsl #2.
             * That load order matches the mul.
             * x1 is the divisor. The call-field is loaded back into x0.
             * x0 is the dividend.
             * A zero-divisor check sits before sdiv. The branch is not taken.
             * The divisor is 3, not 0. The shift count 0 is not the divisor.
             * Then sdiv x0, x0, x1. The cleanup is immediately after that sdiv.
             * Do not swap the shl. Do not swap the div.
             * The xor-on-the-right arm stays.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        return 16;
                    }
                }
            }
            return 0;
        }
        /* A 16-byte leftover divided by an integer literal still leaves 16.
         * The measured literal is 1, not 0. Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) == 16) {
            if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
                return 16;
            }
        }
        /* A literal divided by a call-field index still leaves 16.
         * The hole walk counts the literal as 0 and then drops the
         * call-field hole, so nothing cleans those 16 bytes.
         * The measured literal is 1, not 0. The measured divisor is
         * the element 3, not 0. Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
            if (s463_index_of_call_field(arena, right_ref) != 0) {
                return 16;
            }
        }
        /* Kind 3 is a variable. A local divided by a call-field
         * index still leaves 16. The hole walk counts the local as 0
         * and then drops the call-field hole, so nothing cleans those
         * 16 bytes. The measured local is 3, not a literal. The measured
         * divisor is the element 3, not 0. Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
            if (s463_index_of_call_field(arena, right_ref) != 0) {
                return 16;
            }
        }
        return 0;
    }
    /* Kind 5 is sub. A sub of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 5) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal minus a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 4, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local minus a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local is 4, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * A sub of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index minus a local still
         * leaves 16. The hole walk counts the call-field as 1 and the
         * local as 0, so it cleans 32. The measured local is 0.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 4 is add. A call-field minus this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The hole walk counts the call-field as 1
         * and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 plus 0 is 0. 3 minus 0 is 3.
         * The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then the inner add w0, w1, w0.
         * It then pops the call-field and does sub x0, x1, x0.
         * x1 is the call-field. x0 is the sum. Do not swap them.
         * The local-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field minus this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The hole walk counts the call-field as 1
         * and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 times 0 is 0. 3 minus 0 is 3.
         * The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then mul w0, w0, w1.
         * It then pops the call-field and does sub x0, x1, x0.
         * x1 is the call-field. x0 is the product. Do not swap them.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field minus this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The hole walk counts the call-field as 1
         * and the two locals as 0, so it cleans 32.
         * The left local is 0. The right local is 0. 0 minus 0 is 0.
         * That difference is not negative. 3 minus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The inner order loads the left local into x1,
         * then the right local into x0, then sub x0, x1, x0.
         * The outer sub is also sub x0, x1, x0 after the pop.
         * The inner x1 is the left local. The outer x1 is the call-field.
         * Do not swap either sub.
         * The mul-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field minus this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The hole walk counts the call-field as 1
         * and the two locals as 0, so it cleans 32.
         * The left local is 0. The right local is 3. 3 is the divisor.
         * 0 divided by 3 is 0. 3 minus 0 is 3.
         * The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The div order loads the right local into x1,
         * then the left local into x0, then sdiv x0, x0, x1.
         * There is no sxtw between that sdiv and the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the quotient. Do not swap them.
         * The tst and b.ne are the zero-divisor guard. The divisor is 3.
         * The sub-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field minus this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The hole walk counts the call-field as 1
         * and the two locals as 0, so it cleans 32.
         * The left local is 0. The right local is 3. 3 is the modulus.
         * 0 modulo 3 is 0. 3 minus 0 is 3.
         * The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The mod order loads the right local into x1,
         * then the left local into x0, then sdiv w2, w0, w1,
         * then msub w0, w2, w1, w0.
         * That sdiv is not sdiv x0, x0, x1. Do not swap the msub.
         * The first sxtw is after the msub and before the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the remainder. Do not swap them.
         * The tst and b.ne are the zero-modulus guard. The modulus is 3.
         * The div-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is bitwise and. A call-field minus this bitwise and
         * of two locals still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 bitwise-and 0 is 0.
         * 3 minus 0 is 3. The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then and x0, x0, x1.
         * That opcode is not and w0, w0, w1.
         * There is no sxtw between the bitwise and and the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the bitwise-and result.
         * Do not swap them.
         * The mod-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is bitwise or. A call-field minus this bitwise or
         * of two locals still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 bitwise-or 0 is 0.
         * 3 minus 0 is 3. The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then orr x0, x0, x1.
         * That opcode is not orr w0, w0, w1.
         * There is no sxtw between the bitwise or and the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the bitwise-or result.
         * Do not swap them.
         * The bitwise-and-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field minus this xor of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 xor 0 is 0.
         * 3 minus 0 is 3. The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then eor x0, x0, x1.
         * That opcode is not eor w0, w0, w1.
         * There is no sxtw between the xor and the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the xor result.
         * Do not swap them.
         * The bitwise-or-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field minus this shl of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 shifted left by 0 is 0.
         * Shift count 0 is the identity.
         * 3 minus 0 is 3. The difference is not negative.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then mov x2, x1,
         * then lsl w0, w0, w2.
         * That opcode is not lsl x0, x0, x1.
         * There is no sxtw between the shl and the pop.
         * The outer sub is sub x0, x1, x0 after the pop.
         * x1 is the call-field. x0 is the shl result.
         * Do not swap them.
         * The variable lsl is this shl. The lsl immediate is the index scale.
         * The xor-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 4 is add. An add of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 4) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal added to a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
                /* The right is a xor of a call-field index and a local.
                 * That xor still leaves 16. This add does not pop it.
                 * The hole walk drops the right hole, so nothing cleans
                 * those 16 bytes. The pop then takes that 16 instead of
                 * the saved base. The measured literal is 0. The local
                 * inside the xor is 0. Do not count zero holes.
                 * Do not add kind 10 here.
                 * PLATFORM: MACOS|DARWIN. */
                if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
                    if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                        if (s463_index_of_call_field(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) != 0) {
                            return 16;
                        }
                    }
                }
            }
            /* Kind 3 is a variable. A local added to a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local is 0, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * An add of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index added to a local still
         * leaves 16. The hole walk counts the call-field as 1 and the
         * local as 0, so it cleans 32. The measured local is 0.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 9 is shl. Reaching here means the left leftover
         * is already 16. A call-field index added to a shl of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 shifted left by 0 is 0.
         * Shift count 0 is the identity. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base. The variable lsl is
         * this shl. The lsl immediate is the index scale.
         * Do not swap the operands. Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. Reaching here means the left leftover
         * is already 16. A call-field index added to a xor of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 xor 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then eor x0, x0, x1.
         * Do not swap the operands. The shl arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. Reaching here means the left leftover
         * is already 16. A call-field index added to an or of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 or 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then orr x0, x0, x1.
         * Do not swap the operands. The xor arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. Reaching here means the left leftover
         * is already 16. A call-field index added to an and of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 and 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then and x0, x0, x1.
         * Do not swap the operands. The or arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. Reaching here means the left leftover
         * is already 16. A call-field index added to a sub of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 minus 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the left local into x1,
         * then the right local into x0, then sub x0, x1, x0.
         * Do not swap the operands. The and arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. Reaching here means the left leftover
         * is already 16. A call-field index added to a mul of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 times 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then mul w0, w0, w1.
         * Do not swap the operands. The sub arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 4 is add. Reaching here means the left leftover
         * is already 16. A call-field index added to an add of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 plus 0 is 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then the inner add w0, w1, w0.
         * The outer add is the call-field plus that sum.
         * Do not swap the operands. The mul arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. Reaching here means the left leftover
         * is already 16. A call-field index added to a div of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * The left local is 0. The right local is 3. 0 divided by 3
         * is 0. The divisor is 3, not 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then sdiv x0, x0, x1.
         * The tst and panic before sdiv are the zero-divisor guard.
         * The branch is not taken. Do not swap the operands.
         * The add arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. Reaching here means the left leftover
         * is already 16. A call-field index added to a mod of
         * two locals still leaves 16. The hole walk counts the
         * call-field as 1 and the two locals as 0, so it cleans 32.
         * The left local is 0. The right local is 3. 0 modulo 3
         * is 0. The modulus is 3, not 0. 3 plus 0 is 3.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then sdiv w2, w0, w1,
         * then msub w0, w2, w1, w0.
         * The tst and panic before sdiv are the zero-modulus guard.
         * The branch is not taken. Do not swap the operands.
         * The div arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 6 is mul. A mul of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 6) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal multiplied by a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 1, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local multiplied by a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local is 1, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * A mul of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index times a local still
         * leaves 16. The hole walk counts the call-field as 1 and the
         * local as 0, so it cleans 32. The measured local is 1, not 0.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 4 is add. A call-field times this add of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 plus 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then add w0, w1, w0,
         * then sxtw, then the pop.
         * That opcode is not add x0, x0, x1.
         * There is one sxtw between the add and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 is the call-field. x0 is the add result.
         * Do not swap them.
         * A second sxtw follows the mul. The cleanup is after that sxtw.
         * The shl-on-the-right arm under sub stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field times this mul of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 times 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then mul w0, w0, w1,
         * then sxtw, then the pop.
         * That opcode is not mul x0, x0, x1.
         * There is one sxtw between the inner mul and the pop.
         * The outer mul is also mul w0, w0, w1 after the pop.
         * The inner mul follows the two loads.
         * The outer mul follows the pop.
         * Do not swap either mul.
         * x1 after the pop is the call-field. x0 is the inner mul result.
         * A second sxtw follows the outer mul. The cleanup is after that sxtw.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field times this sub of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 minus 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the left local into x1,
         * then the right local into x0, then sub x0, x1, x0.
         * That load order is the opposite of the add.
         * That opcode is not sub x0, x0, x1.
         * There is one sxtw between the sub and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the sub result.
         * Do not swap the sub. Do not swap the mul.
         * A second sxtw follows the mul. The cleanup is after that sxtw.
         * The mul-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field times this div of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * The measured left local is 0. The measured right local is 3.
         * 0 divided by 3 is 0. 3 times 0 is 0. The index is 0.
         * The element at 0 is 8. Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0. That order matches the add.
         * A zero-divisor check sits between the loads and the div.
         * The branch is not taken. The divisor is 3, not 0.
         * Then sdiv x0, x0, x1, then the pop.
         * That opcode is not sdiv x0, x1, x0.
         * There is no sxtw between the div and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the div result.
         * Do not swap the div. Do not swap the mul.
         * One sxtw follows the mul. The cleanup is after that sxtw.
         * The sub-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field times this mod of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * The measured left local is 0. The measured right local is 3.
         * 0 modulo 3 is 0. 3 times 0 is 0. The index is 0.
         * The element at 0 is 8. Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0. That order matches the add.
         * A zero-modulus check sits between the loads and the mod.
         * The branch is not taken. The modulus is 3, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw,
         * then the pop.
         * That pair is not a lone sdiv x0, x0, x1.
         * There is one sxtw between the msub and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the mod result.
         * Do not swap the mod. Do not swap the mul.
         * A second sxtw follows the mul. The cleanup is after that sxtw.
         * The div-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field times this and of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 bitwise-and 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then and x0, x0, x1,
         * then the pop.
         * That order matches the add.
         * There is no sxtw between the and and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the and result.
         * Do not swap the and. Do not swap the mul.
         * One sxtw follows the mul. The cleanup is after that sxtw.
         * The mod-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field times this or of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 bitwise-or 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then orr x0, x0, x1,
         * then the pop.
         * That order matches the add.
         * There is no sxtw between the or and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the or result.
         * Do not swap the or. Do not swap the mul.
         * One sxtw follows the mul. The cleanup is after that sxtw.
         * The and-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field times this xor of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 bitwise-xor 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then eor x0, x0, x1,
         * then the pop.
         * That order matches the add.
         * There is no sxtw between the xor and the pop.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the xor result.
         * Do not swap the xor. Do not swap the mul.
         * One sxtw follows the mul. The cleanup is after that sxtw.
         * The or-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field times this shl of two locals
         * still leaves 16. Reaching here means the left
         * leftover is already 16. The hole walk counts the call-field
         * as 1 and the two locals as 0, so it cleans 32.
         * Both measured locals are 0. 0 shifted left by 0 is 0.
         * 3 times 0 is 0. The index is 0. The element at 0 is 8.
         * Cleaning 32 pops the saved base.
         * The emitted order loads the right local into x1,
         * then the left local into x0, then mov x2, x1,
         * then lsl w0, w0, w2, then the pop.
         * That order matches the add.
         * There is no sxtw between the shl and the pop.
         * lsl w0, w0, w2 is the shift. It is not the index scale lsl #2.
         * The count is the right local. The value is the left local.
         * Do not swap the shl. Do not swap the mul.
         * The outer mul is mul w0, w0, w1 after the pop.
         * That opcode is not mul x0, x0, x1.
         * x1 after the pop is the call-field. x0 is the shl result.
         * One sxtw follows the mul. The cleanup is after that sxtw.
         * The xor-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 9 is shl. A shl of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 9) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal shifted left by a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local shifted left by a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local is 0, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * A shl of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 4 is add. A call-field shifted by this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 0.
         * 0 plus 0 is 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor. It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The add loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then add w0, w1, w0, then sxtw x0, w0, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between that sxtw and mov x1, x0.
         * That sxtw is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the add. Do not swap the shl.
         * The literal-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field shifted by this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 1.
         * 1 times 0 is 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor. It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The mul loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then mul w0, w0, w1, then sxtw x0, w0, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between that sxtw and mov x1, x0.
         * That sxtw is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the mul. Do not swap the shl.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field shifted by this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 0.
         * 0 minus 0 is 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor. It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The sub loads the left local into x1 from [x29, #0x18],
         * then the right local into x0 from [x29, #0x10],
         * then sub x0, x1, x0, then sxtw x0, w0, then mov x1, x0.
         * That load order is the sub load order. It is not the mul load order.
         * There is no add sp between that sxtw and mov x1, x0.
         * That sxtw is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the sub. Do not swap the shl.
         * The mul-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field shifted by this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 0.
         * 0 divided by 1 is 0.
         * The divisor is 1. It is not 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The div loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then tst x1, x1, then b.ne past the zero-divisor panic,
         * then sdiv x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that sdiv and mov x1, x0.
         * There is no add sp between that sdiv and mov x1, x0.
         * That sdiv is not the cleanup.
         * The zero-divisor panic is not taken.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the div. Do not swap the shl.
         * The sub-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field shifted by this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 2. The left local is 0.
         * 0 modulo 2 is 0.
         * The modulus is 2. It is not 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The mod loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then tst x1, x1, then b.ne past the zero-modulus panic,
         * then sdiv w2, w0, w1, then msub w0, w2, w1, w0,
         * then sxtw x0, w0, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between that sxtw and mov x1, x0.
         * That sxtw is not the cleanup.
         * That sdiv w2, w0, w1 is not the cleanup.
         * The zero-modulus panic is not taken.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the mod. Do not swap the shl.
         * The div-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field shifted by this and of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 0.
         * 0 bitwise-and 0 is 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The and loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then and x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between and x0, x0, x1 and mov x1, x0.
         * There is no sxtw between those two instructions.
         * That and is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the and. Do not swap the shl.
         * The mod-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field shifted by this or of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 0.
         * 0 bitwise-or 0 is 0.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * It is not a divisor.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The or loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then orr x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between orr x0, x0, x1 and mov x1, x0.
         * There is no sxtw between those two instructions.
         * That orr is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the or. Do not swap the shl.
         * The and-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field shifted by this xor of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 0.
         * 0 xor 0 is 0.
         * That 0 is a shift count. It is not a divisor.
         * It is not a modulus.
         * 3 shifted left by 0 is 3.
         * The shift count is 0. That is the identity.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The xor loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then eor x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no add sp between eor x0, x0, x1 and mov x1, x0.
         * There is no sxtw between those two instructions.
         * That eor is not the cleanup.
         * x1 is the shift count. The call-field is loaded back into x0.
         * Then mov x2, x1, then lsl w0, w0, w2.
         * The cleanup is immediately after that lsl.
         * That lsl w0, w0, w2 is not the index scale lsl #2.
         * Do not swap the xor. Do not swap the shl.
         * The or-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 11 is and. An and of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 11) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal bitwise-anded with a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 3, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local bitwise-anded with a
             * call-field index still leaves 16. The hole walk counts the
             * local as 0 and then drops the call-field hole, so nothing
             * cleans those 16 bytes. The measured local is 3, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * An and of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index bitwise-anded with a local
         * still leaves 16. The hole walk counts the call-field as 1 and
         * the local as 0, so it cleans 32. The measured local is 3,
         * not 0. The local stays in the frame. Do not count zero holes.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 4 is add. A call-field bitwise-anded with this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 3.
         * 3 plus 0 is 3.
         * 3 bitwise-and 3 is 3.
         * That sum is not a divisor.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The add loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then add w0, w1, w0, then sxtw x0, w0.
         * That load order matches the mul. It is not the sub load order.
         * The sxtw is followed by ldr x1, [sp], #0x10.
         * There is no add sp between those two instructions.
         * That sxtw is not the cleanup.
         * x0 stays the add result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the add. Do not swap the and.
         * The local-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field bitwise-anded with this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 3.
         * 3 times 1 is 3.
         * 3 bitwise-and 3 is 3.
         * That product is not a divisor.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mul loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then mul w0, w0, w1, then sxtw x0, w0.
         * That load order matches the mul. It is not the sub load order.
         * The sxtw is followed by ldr x1, [sp], #0x10.
         * There is no add sp between those two instructions.
         * That sxtw is not the cleanup.
         * x0 stays the mul result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the mul. Do not swap the and.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field bitwise-anded with this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 0. The left local is 3.
         * 3 minus 0 is 3. That difference is not negative.
         * 3 bitwise-and 3 is 3.
         * That difference is not a divisor.
         * It is not a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The sub loads the left local into x1 from [x29, #0x18],
         * then the right local into x0 from [x29, #0x10],
         * then sub x0, x1, x0, then sxtw x0, w0.
         * That load order matches the sub. It is not the mul load order.
         * The sxtw is followed by ldr x1, [sp], #0x10.
         * There is no add sp between those two instructions.
         * That sxtw is not the cleanup.
         * x0 stays the sub result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the sub. Do not swap the and.
         * The mul-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field bitwise-anded with this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 3.
         * 3 divided by 1 is 3.
         * 3 bitwise-and 3 is 3.
         * That quotient is not a modulus.
         * The divisor is 1. It is not 0.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The div loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Then tst x1, x1. Then b.ne skips mov w0, #0x1 and bl _xlang_panic_.
         * Then sdiv x0, x0, x1.
         * That load order matches the div. It is not the sub load order.
         * The two ldr instructions are not immediately before sdiv.
         * The zero-divisor check sits between them.
         * The sdiv is followed by ldr x1, [sp], #0x10.
         * There is no add sp between those two instructions.
         * That sdiv is not the cleanup.
         * The mov w0, #0x1 and the panic are the zero-divisor path.
         * The branch skips that path because the divisor is 1.
         * x0 stays the div result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the div. Do not swap the and.
         * The sub-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field bitwise-anded with this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 4. The left local is 3.
         * 3 modulo 4 is 3.
         * 3 bitwise-and 3 is 3.
         * That remainder is not a divisor.
         * The modulus is 4. It is not 0.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mod loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Then tst x1, x1. Then b.ne skips mov w0, #0x1 and bl _xlang_panic_.
         * Then sdiv w2, w0, w1.
         * Then msub w0, w2, w1, w0.
         * Then sxtw x0, w0.
         * That load order matches the mod. It is not the sub load order.
         * It is not the div form sdiv x0, x0, x1.
         * The two ldr instructions are not immediately before sdiv.
         * The zero-modulus check sits between them.
         * The sxtw is followed by ldr x1, [sp], #0x10.
         * There is no add sp between those two instructions.
         * That sxtw is not the cleanup.
         * The mov w0, #0x1 and the panic are the zero-modulus path.
         * The branch skips that path because the modulus is 4.
         * x0 stays the mod result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the mod. Do not swap the and.
         * The div-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field bitwise-anded with this and of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 3. The left local is 3.
         * 3 bitwise-and 3 is 3.
         * The outer bitwise-and of 3 and 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The inner bitwise-and loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before and x0, x0, x1.
         * There is no tst between them.
         * There is no panic between them.
         * Then ldr x1, [sp], #0x10.
         * There is no add sp between the inner and and that pop.
         * There is no sxtw between the inner and and that pop.
         * That inner and is not the cleanup.
         * That load order matches the and. It is not the sub load order.
         * x0 stays the inner and result. x1 receives the call-field.
         * Then the outer and x0, x0, x1.
         * The cleanup is immediately after that outer and.
         * Both and instructions are and x0, x0, x1.
         * Do not swap the inner and. Do not swap the outer and.
         * That outer and is not the index scale lsl #2.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The mod-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field bitwise-anded with this or of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 3. The left local is 3.
         * 3 bitwise-or 3 is 3.
         * 3 bitwise-and 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The bitwise-or loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before orr x0, x0, x1.
         * There is no tst between them.
         * There is no panic between them.
         * Then ldr x1, [sp], #0x10.
         * There is no add sp between that orr and that pop.
         * There is no sxtw between that orr and that pop.
         * That orr is not the cleanup.
         * That load order is not the sub load order.
         * It is not orr w0, w0, w1.
         * x0 stays the bitwise-or result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the bitwise-or. Do not swap the and.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The and-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field bitwise-anded with this xor of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 2. The left local is 1.
         * 1 bitwise-xor 2 is 3.
         * That xor is not 0.
         * 3 bitwise-and 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The bitwise-xor loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before eor x0, x0, x1.
         * There is no tst between them.
         * There is no panic between them.
         * Then ldr x1, [sp], #0x10.
         * There is no add sp between that eor and that pop.
         * There is no sxtw between that eor and that pop.
         * That eor is not the cleanup.
         * That load order is not the sub load order.
         * It is not eor w0, w0, w1.
         * x0 stays the bitwise-xor result. x1 receives the call-field.
         * Then and x0, x0, x1.
         * The cleanup is immediately after that and.
         * That and is not the index scale lsl #2.
         * Do not swap the bitwise-xor. Do not swap the and.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The or-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field bitwise-anded with this shl of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 1.
         * 1 shifted left by 1 is 2.
         * The shift count is 1, not 0.
         * 3 bitwise-and 2 is 2.
         * The shl operands are 1 and 1. They are equal.
         * Equal operands are this shl. They are not an xor.
         * The shl result is 2. The outer and operands are 3 and 2.
         * They are not equal.
         * Neither shl operand is 0.
         * The outer and operands are not 0.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * This is not 3 xor 3.
         * The index is 2. The element at 2 is 9.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The shl loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before mov x2, x1.
         * Then lsl w0, w0, w2.
         * There is no tst before that lsl.
         * There is no sxtw after that lsl.
         * The next instruction after that lsl is ldr x1, [sp], #0x10.
         * That pop writes the call-field into x1.
         * There is no mov x1, x0 between that lsl and that pop.
         * There is no mov x19, x0 between that lsl and that pop.
         * There is no add sp between that lsl and that pop.
         * That lsl is not the cleanup.
         * That push of the call-field is not the cleanup.
         * The shl result stays in x0.
         * Then the outer and x0, x0, x1.
         * The cleanup is immediately after that outer and.
         * The shl is lsl w0, w0, w2.
         * The shl is not the index scale lsl #2.
         * The outer instruction is and x0, x0, x1.
         * The outer instruction is not and w0, w0, w1.
         * Do not swap the shl. Do not swap the outer bitwise-and.
         * The mov w0, #0x0 then mov x1, x0 then mov w0, #0x1
         * then bl _xlang_panic_ is the bounds path.
         * b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The xor-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 12 is or. An or of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 12) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal bitwise-ored with a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 1, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local bitwise-ored with a
             * call-field index still leaves 16. The hole walk counts the
             * local as 0 and then drops the call-field hole, so nothing
             * cleans those 16 bytes. The measured local is 1, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * An or of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index bitwise-ored with a local
         * still leaves 16. The hole walk counts the call-field as 1 and
         * the local as 0, so it cleans 32. The measured local is 0.
         * The local stays in the frame. Do not count zero holes.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 4 is add. A call-field bitwise-ored with this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 2. The left local is 1.
         * 1 plus 2 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The add loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before add w0, w1, w0.
         * There is no tst between them.
         * There is no panic between them.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that add and that pop.
         * That sxtw is not the cleanup.
         * That add is not the cleanup.
         * That load order is not the sub load order.
         * It is not add w0, w0, w1.
         * It is not add x0, x1, x0.
         * The pop writes the call-field into x0.
         * The add result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the add. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The local-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field bitwise-ored with this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 3. The left local is 1.
         * 1 times 3 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mul loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before mul w0, w0, w1.
         * There is no tst between them.
         * There is no panic between them.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that mul and that pop.
         * That sxtw is not the cleanup.
         * That mul is not the cleanup.
         * That load order is not the sub load order.
         * It is not mul w0, w1, w0.
         * It is not mul x0, x0, x1.
         * The pop writes the call-field into x0.
         * The mul result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the mul. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field bitwise-ored with this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 4. The right local is 1.
         * 4 minus 1 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The sub loads the left local into x1 from [x29, #0x18],
         * then the right local into x0 from [x29, #0x10].
         * Those two loads sit immediately before sub x0, x1, x0.
         * There is no tst between them.
         * There is no panic between them.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sub and that pop.
         * That sxtw is not the cleanup.
         * That sub is not the cleanup.
         * That load order is the sub load order.
         * It is not the mul load order.
         * It is not sub w0, w1, w0.
         * It is not sub x0, x0, x1.
         * The pop writes the call-field into x0.
         * The sub result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the sub. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That panic is not the cleanup.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field bitwise-ored with this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 3. The right local is 1.
         * 3 divided by 1 is 3.
         * 3 bitwise-or 3 is 3.
         * The divisor is 1.
         * The divisor is not 0.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The div loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before tst x1, x1.
         * Then b.ne skips the panic.
         * Then sdiv x0, x0, x1.
         * The mov w0, #0x1 and the panic between that tst and that sdiv
         * are the zero-divisor path. b.ne skips that path.
         * The divisor is 1, so that path does not run.
         * That panic is not the cleanup.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sdiv and that pop.
         * That sdiv is not the cleanup.
         * That tst is not the cleanup.
         * That load order is not the sub load order.
         * It is not sdiv x0, x1, x0.
         * It is not sdiv w0, w0, w1.
         * The pop writes the call-field into x0.
         * The div result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the div. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The sub-on-the-right arm stays.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field bitwise-ored with this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 3. The right local is 4.
         * 3 modulo 4 is 3.
         * 3 bitwise-or 3 is 3.
         * The modulus is 4.
         * The modulus is not 0.
         * Neither value is a divisor.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mod loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before tst x1, x1.
         * Then b.ne skips the panic.
         * Then sdiv w2, w0, w1.
         * Then msub w0, w2, w1, w0.
         * The mov w0, #0x1 and the panic between that tst and that sdiv
         * are the zero-modulus path. b.ne skips that path.
         * The modulus is 4, so that path does not run.
         * That panic is not the cleanup.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that msub and that pop.
         * That sxtw is not the cleanup.
         * That msub is not the cleanup.
         * That sdiv w2, w0, w1 is not the cleanup.
         * That tst is not the cleanup.
         * That load order is not the sub load order.
         * It is not sdiv x0, x0, x1.
         * It is not msub w0, w1, w2, w0.
         * The pop writes the call-field into x0.
         * The mod result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the mod. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The div-on-the-right arm stays.
         * The sub-on-the-right arm stays.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field bitwise-ored with this and of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 3. The right local is 7.
         * 3 bitwise-and 7 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is 0.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The and loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before and x0, x0, x1.
         * There is no tst before that and.
         * There is no sxtw after that and.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that and and that pop.
         * That and is not the cleanup.
         * It is not and w0, w0, w1.
         * The pop writes the call-field into x0.
         * The and result is already in x1.
         * Then orr x0, x0, x1.
         * The cleanup is immediately after that orr.
         * It is not orr w0, w0, w1.
         * That orr is not the index scale lsl #2.
         * Do not swap the and. Do not swap the bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The mod-on-the-right arm stays.
         * The div-on-the-right arm stays.
         * The sub-on-the-right arm stays.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field bitwise-ored with this or of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 2. The right local is 1.
         * 2 bitwise-or 1 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is 0.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The inner or loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before the inner orr x0, x0, x1.
         * There is no tst before that inner orr.
         * There is no sxtw after that inner orr.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that inner orr and that pop.
         * That inner orr is not the cleanup.
         * The pop writes the call-field into x0.
         * The inner or result is already in x1.
         * Then the outer orr x0, x0, x1.
         * The cleanup is immediately after that outer orr.
         * Both orr instructions are orr x0, x0, x1.
         * Neither orr is orr w0, w0, w1.
         * The inner orr is not the index scale lsl #2.
         * The outer orr is not the index scale lsl #2.
         * Do not swap the inner bitwise-or. Do not swap the outer bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The and-on-the-right arm stays.
         * The mod-on-the-right arm stays.
         * The div-on-the-right arm stays.
         * The sub-on-the-right arm stays.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field bitwise-ored with this xor of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 2. The right local is 1.
         * 2 xor 1 is 3.
         * 3 bitwise-or 3 is 3.
         * Neither value is 0.
         * 2 xor 1 is not 0.
         * The two locals are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The inner xor loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before the inner eor x0, x0, x1.
         * There is no tst before that inner eor.
         * There is no sxtw after that inner eor.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that inner eor and that pop.
         * That inner eor is not the cleanup.
         * The pop writes the call-field into x0.
         * The inner xor result is already in x1.
         * Then the outer orr x0, x0, x1.
         * The cleanup is immediately after that outer orr.
         * The inner instruction is eor x0, x0, x1.
         * The inner instruction is not eor w0, w0, w1.
         * The outer instruction is orr x0, x0, x1.
         * The outer instruction is not orr w0, w0, w1.
         * The inner eor is not the index scale lsl #2.
         * The outer orr is not the index scale lsl #2.
         * Do not swap the inner xor. Do not swap the outer bitwise-or.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The or-on-the-right arm stays.
         * The and-on-the-right arm stays.
         * The mod-on-the-right arm stays.
         * The div-on-the-right arm stays.
         * The sub-on-the-right arm stays.
         * The mul-on-the-right arm stays.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field bitwise-ored with this shl of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 1.
         * 1 shifted left by 1 is 2.
         * The shift count is 1, not 0.
         * 3 bitwise-or 2 is 3.
         * The shl operands are 1 and 1. They are equal.
         * Equal operands are this shl. They are not an xor.
         * The shl result is 2. The outer or operands are 3 and 2.
         * They are not equal.
         * Neither shl operand is 0.
         * The outer or operands are not 0.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * This is not 3 xor 3.
         * The index is 3. The element at 3 is 3.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The shl loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before mov x2, x1.
         * Then lsl w0, w0, w2.
         * There is no tst before that lsl.
         * There is no sxtw after that lsl.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that lsl and that pop.
         * That lsl is not the cleanup.
         * That push of the call-field is not the cleanup.
         * The pop writes the call-field into x0.
         * The shl result is already in x1.
         * Then the outer orr x0, x0, x1.
         * The cleanup is immediately after that outer orr.
         * The shl is lsl w0, w0, w2.
         * The shl is not the index scale lsl #2.
         * The outer instruction is orr x0, x0, x1.
         * The outer instruction is not orr w0, w0, w1.
         * Do not swap the shl. Do not swap the outer bitwise-or.
         * The mov w0, #0x0 then mov x1, x0 then mov w0, #0x1
         * then bl _xlang_panic_ is the bounds path.
         * b.ge skips that path.
         * That bounds panic is not the cleanup.
         * The xor-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 13 is xor. A xor of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 13) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal xor-ed with a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured literal is 1, not 0. Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local xor-ed with a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local is 1, not a literal.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * A xor of a 16-byte leftover and that literal still leaves 16.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 3 is a variable. Reaching here means the left leftover
         * is already 16. A call-field index xor-ed with a local
         * still leaves 16. The hole walk counts the call-field as 1 and
         * the local as 0, so it cleans 32. The measured local is 0.
         * The local stays in the frame. Do not count zero holes.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 3) {
            return 16;
        }
        /* Kind 4 is add. A call-field xor-ed with this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 1.
         * 1 plus 1 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 1 plus 1 is not 0.
         * 3 xor 2 is not 0.
         * The xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The add loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before add w0, w1, w0.
         * There is no tst before that add.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sxtw and that pop.
         * That add is not the cleanup.
         * That sxtw is not the cleanup.
         * The pop writes the call-field into x0.
         * The add result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The add instruction is add w0, w1, w0.
         * The add instruction is not add w0, w0, w1.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The add is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the add. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field xor-ed with this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 1.
         * 1 times 1 is 1.
         * 3 xor 1 is 2.
         * Neither value is 0.
         * 1 times 1 is not 0.
         * 3 xor 1 is not 0.
         * The mul operands are 1 and 1. They are equal.
         * They are multiplied. They are not xored.
         * The xor operands are 3 and 1. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 2. The element at 2 is 9.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mul loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before mul w0, w0, w1.
         * There is no tst before that mul.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sxtw and that pop.
         * That mul is not the cleanup.
         * That sxtw is not the cleanup.
         * The pop writes the call-field into x0.
         * The mul result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The mul instruction is mul w0, w0, w1.
         * The mul instruction is not mul w0, w1, w0.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The mul is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the mul. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The add-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field xor-ed with this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 3. The right local is 1.
         * 3 minus 1 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 3 minus 1 is not 0.
         * 3 xor 2 is not 0.
         * The sub operands are 3 and 1. They are not equal.
         * The xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The sub loads the left local into x1 from [x29, #0x18],
         * then the right local into x0 from [x29, #0x10].
         * Those two loads sit immediately before sub x0, x1, x0.
         * There is no tst before that sub.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sxtw and that pop.
         * That sub is not the cleanup.
         * That sxtw is not the cleanup.
         * The pop writes the call-field into x0.
         * The sub result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The sub instruction is sub x0, x1, x0.
         * The sub instruction is not sub w0, w1, w0.
         * sub x1, x1, #0x1 is the length compare.
         * That length compare is not this sub.
         * The load order is not the mul load order.
         * The load order is not the add load order.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The sub is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the sub. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The mul-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field xor-ed with this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 4. The right local is 2.
         * 4 divided by 2 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 4 divided by 2 is not 0.
         * 3 xor 2 is not 0.
         * The divisor is 2. It is not 0.
         * The xor operands are 3 and 2. They are not equal.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The div loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before tst x1, x1.
         * Then b.ne skips the panic.
         * Then sdiv x0, x0, x1.
         * There is no sxtw after that sdiv.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sdiv and that pop.
         * That sdiv is not the cleanup.
         * That tst is not the cleanup.
         * The panic between tst and sdiv is the zero-divisor path.
         * b.ne skips that path when the divisor is not 0.
         * The pop writes the call-field into x0.
         * The div result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The div instruction is sdiv x0, x0, x1.
         * The div instruction is not sdiv w2, w0, w1.
         * The load order is not the sub load order.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The div is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the div. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The sub-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field xor-ed with this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 6. The right local is 4.
         * 6 modulo 4 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 6 modulo 4 is not 0.
         * 3 xor 2 is not 0.
         * The modulus is 4. It is not 0.
         * The xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The mod loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before tst x1, x1.
         * Then b.ne skips the panic.
         * Then sdiv w2, w0, w1.
         * Then msub w0, w2, w1, w0.
         * Then sxtw x0, w0.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that sxtw and that pop.
         * That sdiv is not the cleanup.
         * That msub is not the cleanup.
         * That sxtw is not the cleanup.
         * That tst is not the cleanup.
         * The panic between tst and sdiv is the zero-modulus path.
         * b.ne skips that path when the modulus is not 0.
         * The pop writes the call-field into x0.
         * The mod result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The mod instructions are sdiv w2, w0, w1
         * then msub w0, w2, w1, w0.
         * The mod instruction is not sdiv x0, x0, x1.
         * There is an sxtw after that msub.
         * The div-on-the-right arm has no sxtw after its sdiv.
         * The load order is not the sub load order.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The mod is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the mod. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The div-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field xor-ed with this and of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 3. The right local is 1.
         * 3 bitwise-and 1 is 1.
         * 3 xor 1 is 2.
         * Neither value is 0.
         * 3 bitwise-and 1 is not 0.
         * 3 xor 1 is not 0.
         * The and operands are 3 and 1. They are not equal.
         * The xor operands are 3 and 1. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 2. The element at 2 is 9.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The and loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before and x0, x0, x1.
         * There is no tst before that and.
         * Then and x0, x0, x1.
         * There is no sxtw after that and.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that and and that pop.
         * That and is not the cleanup.
         * The pop writes the call-field into x0.
         * The and result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The and instruction is and x0, x0, x1.
         * The and instruction is not and w0, w0, w1.
         * This is not the mod form sdiv w2, w0, w1
         * then msub w0, w2, w1, w0 then sxtw x0, w0.
         * The load order is not the sub load order.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The and is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the and. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The mod-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field xor-ed with this or of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 2. The right local is 2.
         * 2 bitwise-or 2 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 2 bitwise-or 2 is not 0.
         * 3 xor 2 is not 0.
         * The or operands are 2 and 2. They are equal.
         * The xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The or loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before orr x0, x0, x1.
         * There is no tst before that or.
         * Then orr x0, x0, x1.
         * There is no sxtw after that or.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that or and that pop.
         * That or is not the cleanup.
         * The pop writes the call-field into x0.
         * The or result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The or instruction is orr x0, x0, x1.
         * The or instruction is not orr w0, w0, w1.
         * This is not the and form and x0, x0, x1.
         * The load order is not the sub load order.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * The or is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the or. Do not swap the xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The and-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field xor-ed with this xor of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 3.
         * 1 xor 3 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 1 xor 3 is not 0.
         * 3 xor 2 is not 0.
         * The inner xor operands are 1 and 3. They are not equal.
         * The outer xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The inner xor loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before the inner eor x0, x0, x1.
         * There is no tst before that inner xor.
         * Then the inner eor x0, x0, x1.
         * There is no sxtw after that inner xor.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that inner xor and that pop.
         * That inner xor is not the cleanup.
         * The pop writes the call-field into x0.
         * The inner xor result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The inner instruction is eor x0, x0, x1.
         * The inner instruction is not eor w0, w0, w1.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * This is not the or form orr x0, x0, x1.
         * The load order is not the sub load order.
         * The inner xor is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the inner xor. Do not swap the outer xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The or-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field xor-ed with this shl of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The left local is 1. The right local is 1.
         * 1 shifted left by 1 is 2.
         * 3 xor 2 is 1.
         * Neither value is 0.
         * 1 shifted left by 1 is not 0.
         * 3 xor 2 is not 0.
         * The shift count is 1, not 0.
         * A shift count of 0 would be the identity. This count is 1.
         * The shl operands are both 1. The shl result is 2.
         * That result is not an xor of two equal values.
         * The outer xor operands are 3 and 2. They are not equal.
         * Neither value is a divisor.
         * Neither value is a modulus.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is not stored at [x29, #0x30] on the index site.
         * The value 3 is pushed with str x0, [sp, #-0x10]!.
         * The shl loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * Those two loads sit immediately before mov x2, x1.
         * Then mov x2, x1.
         * Then lsl w0, w0, w2.
         * There is no tst before that shl.
         * There is no sxtw after that shl.
         * Then mov x1, x0.
         * Then mov x19, x0.
         * Then ldr x0, [sp], #0x10.
         * There is no add sp between that shl and that pop.
         * That shl is not the cleanup.
         * The pop writes the call-field into x0.
         * The shl result is already in x1.
         * Then the outer eor x0, x0, x1.
         * The cleanup is immediately after that outer eor.
         * The shl instruction is lsl w0, w0, w2.
         * The shl instruction is not lsl #2.
         * The outer instruction is eor x0, x0, x1.
         * The outer instruction is not eor w0, w0, w1.
         * This is not the inner-xor form that puts eor on the two loads.
         * The load order is not the sub load order.
         * The shl is not the index scale lsl #2.
         * The outer eor is not the index scale lsl #2.
         * Do not swap the shl. Do not swap the outer xor.
         * The mov w0, #0x1 and the panic before the make call
         * are the bounds path. b.ge skips that path.
         * That bounds panic is not the cleanup.
         * Do not add kind 10 here.
         * The xor-on-the-right arm stays.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    /* Kind 8 is mod. A mod of two 16-byte leftovers leaves 16.
     * Do not add kind 10 here.
     * PLATFORM: MACOS|DARWIN. */
    if (ko == 8) {
        left_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
        right_ref = pipeline_expr_binop_right_ref_at(arena, expr_ref);
        if (s650_div_of_call_fields(arena, left_ref, depth + 1) != 16) {
            /* A literal modulo a call-field index still leaves 16.
             * The hole walk counts the literal as 0 and then drops the
             * call-field hole, so nothing cleans those 16 bytes.
             * The measured dividend literal is 1, not 0.
             * The modulus is that call-field value, not 0.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 0) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            /* Kind 3 is a variable. A local modulo a call-field
             * index still leaves 16. The hole walk counts the local as 0
             * and then drops the call-field hole, so nothing cleans those
             * 16 bytes. The measured local dividend is 1, not a literal.
             * The modulus is that call-field value, not 0.
             * Do not add kind 10 here.
             * PLATFORM: MACOS|DARWIN. */
            if (pipeline_expr_kind_ord_at(arena, left_ref) == 3) {
                if (s463_index_of_call_field(arena, right_ref) != 0) {
                    return 16;
                }
            }
            return 0;
        }
        if (s650_div_of_call_fields(arena, right_ref, depth + 1) == 16) {
            return 16;
        }
        /* Kind 0 is an integer literal. It does not leave 16.
         * A mod of a 16-byte leftover and that literal still leaves 16.
         * The measured literal is 1, not 0. Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 0) {
            return 16;
        }
        /* Kind 4 is add. A call-field modulo this add of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 1.
         * 1 plus 1 is 2.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The add loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then add w0, w1, w0, then sxtw x0, w0, then mov x1, x0.
         * That opcode is not add x0, x0, x1.
         * That load order matches the mul.
         * The add's sxtw is followed by mov x1, x0. It is not the cleanup.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That sdiv is not sdiv x0, x0, x1. Do not treat the w sdiv as the cleanup.
         * Do not swap the add. Do not swap the mod.
         * The shl-on-the-right arm of the div family stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 4) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 6 is mul. A call-field modulo this mul of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 2. The left local is 1.
         * 1 times 2 is 2.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The mul loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then mul w0, w0, w1, then sxtw x0, w0, then mov x1, x0.
         * That opcode is not mul x0, x0, x1.
         * That load order matches the add.
         * The mul's sxtw is followed by mov x1, x0. It is not the cleanup.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That sdiv is not sdiv x0, x0, x1. Do not treat the w sdiv as the cleanup.
         * Do not swap the mul. Do not swap the mod.
         * The add-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 6) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 5 is sub. A call-field modulo this sub of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 3.
         * 3 minus 1 is 2. That difference is not negative.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The sub loads the left local into x1 from [x29, #0x18],
         * then the right local into x0 from [x29, #0x10],
         * then sub x0, x1, x0, then sxtw x0, w0, then mov x1, x0.
         * That load order is the opposite of the mul.
         * That opcode is not sub x0, x0, x1.
         * The sub's sxtw is followed by mov x1, x0. It is not the cleanup.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That sdiv is not sdiv x0, x0, x1. Do not treat the w sdiv as the cleanup.
         * Do not swap the sub. Do not swap the mod.
         * The mul-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 5) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 7 is div. A call-field modulo this div of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 2.
         * 2 divided by 1 is 2. The divisor is 1, not 0.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The div loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then sdiv x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that sdiv and mov x1, x0.
         * That sdiv is not the cleanup. It is not sdiv w2, w0, w1.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That w sdiv is not sdiv x0, x0, x1. Do not treat the w sdiv as the cleanup.
         * Do not swap the div. Do not swap the mod.
         * The sub-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 7) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 8 is mod. A call-field modulo this mod of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 4. The left local is 2.
         * 2 modulo 4 is 2. The inner modulus is 4, not 0.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The inner mod loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18].
         * That load order matches the mul. It is not the sub load order.
         * A zero-modulus check sits before the inner remainder. The branch is not taken.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0,
         * then mov x1, x0.
         * That sxtw is followed by mov x1, x0. It is not the cleanup.
         * That opcode is not sdiv x0, x0, x1.
         * x1 is the outer modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the outer remainder. The branch is not taken.
         * The outer modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that outer sxtw.
         * Do not treat the inner sxtw as the cleanup.
         * Do not swap the inner mod. Do not swap the outer mod.
         * The div-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 8) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 11 is and. A call-field modulo this and of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 3. The left local is 2.
         * 2 bitwise-and 3 is 2.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The and loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then and x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that and and mov x1, x0.
         * That and is not the cleanup. It is not and x0, x0, x10.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That w sdiv is not the cleanup. Do not treat the and as the cleanup.
         * Do not swap the and. Do not swap the mod.
         * The mod-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 11) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 12 is or. A call-field modulo this or of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 2. The left local is 2.
         * 2 bitwise-or 2 is 2.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The or loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then orr x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that orr and mov x1, x0.
         * That orr is not the cleanup. It is not orr x0, x0, x10.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That w sdiv is not the cleanup. Do not treat the orr as the cleanup.
         * Do not swap the or. Do not swap the mod.
         * The and-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 12) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 13 is xor. A call-field modulo this xor of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 3.
         * 3 bitwise-xor 1 is 2.
         * Neither operand is 0. The xor result is not 0.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The xor loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then eor x0, x0, x1, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that eor and mov x1, x0.
         * That eor is not the cleanup. It is not eor x0, x0, x10.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That w sdiv is not the cleanup. Do not treat the eor as the cleanup.
         * Do not swap the xor. Do not swap the mod.
         * The or-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 13) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        /* Kind 9 is shl. A call-field modulo this shl of two locals
         * still leaves 16. Reaching here means the left leftover
         * is already 16. The left is a call-field index.
         * The hole walk counts the call-field as 1 and the two locals
         * as 0, so it cleans 32.
         * The right local is 1. The left local is 1.
         * 1 shifted left by 1 is 2.
         * The shift count is 1, not 0.
         * 3 modulo 2 is 1.
         * The index is 1. The element at 1 is 4.
         * Cleaning 32 pops the saved base.
         * The call-field is stored at [x29, #0x30] on the index site.
         * The shl loads the right local into x1 from [x29, #0x10],
         * then the left local into x0 from [x29, #0x18],
         * then mov x2, x1, then lsl w0, w0, w2, then mov x1, x0.
         * That load order matches the mul. It is not the sub load order.
         * There is no sxtw between that lsl and mov x1, x0.
         * That lsl w0, w0, w2 is not the cleanup.
         * It is not the index scale lsl #2.
         * x1 is the modulus. The call-field is loaded back into x0.
         * x0 is the dividend.
         * A zero-modulus check sits before the remainder. The branch is not taken.
         * The modulus is 2, not 0.
         * Then sdiv w2, w0, w1, then msub w0, w2, w1, w0, then sxtw x0, w0.
         * The cleanup is immediately after that sxtw.
         * That w sdiv is not the cleanup. Do not treat the lsl as the cleanup.
         * Do not swap the shl. Do not swap the mod.
         * The xor-on-the-right arm stays.
         * Do not add kind 10 here.
         * PLATFORM: MACOS|DARWIN. */
        if (pipeline_expr_kind_ord_at(arena, right_ref) == 9) {
            if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_left_ref_at(arena, right_ref)) == 3) {
                if (pipeline_expr_kind_ord_at(arena, pipeline_expr_binop_right_ref_at(arena, right_ref)) == 3) {
                    return 16;
                }
            }
        }
        return 0;
    }
    return 0;
}

/* Phase1 links s476 only. The emitter below calls the bounds guard,
 * which the cold seed does not provide. g05 compiles this file
 * without the define and keeps the full emitter.
 * PLATFORM: MACOS|DARWIN. */
#if !defined(XLANG_PHASE1_S476_ONLY)
int32_t glue_emit_index_eff_addr_scaled_elf_c(void *arena, void *elf_ctx, int32_t ix_ref,
                                             int32_t base_ref, int32_t idx_ref, void *ctx,
                                             int32_t ta, int32_t esz) {
    int32_t ko;
    int32_t iv;
    int32_t rc;
    int32_t off;
    int32_t foff;
    int32_t recv;
    int32_t zreg;
    int32_t slot;
    int32_t holes;

    if (arena == 0 || elf_ctx == 0 || ctx == 0) {
        return -1;
    }
    if (ix_ref < 1 || base_ref < 1 || idx_ref < 1) {
        return -1;
    }
    rc = glue_emit_index_bounds_guard_elf_c(arena, elf_ctx, ctx, ta, ix_ref, base_ref, idx_ref);
    if (rc != 0) {
        return -1;
    }
    foff = -1;
    recv = 0;
    zreg = 0;
    slot = 0;
    if (ta == 1) {
        zreg = s449_reg_struct_field_size(arena, ctx, base_ref, &foff, &recv);
        /* Size above 16 is not a register return. Ask for an x8 slot. */
        if (zreg == 0) {
            if (s459_indirect_named_field(arena, ctx, base_ref, &foff, &recv, &slot) == 0) {
                slot = 0;
            }
        }
    }
    /* Field is not at 0. Spill first, then add the field offset.
     * The base emitter would add that offset to the raw register. */
    if (ta == 1 && foff > 0 && recv > 0 && (zreg == 8 || (zreg > 8 && zreg <= 16))) {
        rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, recv, ctx, ta);
        if (rc != 0) {
            return -1;
        }
        if (s449_spill_sized(elf_ctx, zreg) != 0) {
            return -1;
        }
        rc = backend_enc_add_imm_to_rax_arch(elf_ctx, foff, ta);
        if (rc != 0) {
            return -1;
        }
    } else if (ta == 1 && slot > 16 && recv > 0 && foff >= 0) {
        /* Indirect named return. x8 must be the slot before the call.
         * The callee returns that pointer in x0. Then add the field. */
        if (s459_slot_to_x8(elf_ctx, slot) != 0) {
            return -1;
        }
        rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, recv, ctx, ta);
        if (rc != 0) {
            return -1;
        }
        if (foff > 0) {
            rc = backend_enc_add_imm_to_rax_arch(elf_ctx, foff, ta);
            if (rc != 0) {
                return -1;
            }
        }
    } else {
        rc = glue_emit_index_eff_addr_base_elf_c(arena, elf_ctx, ix_ref, ctx, ta);
        if (rc != 0) {
            return -1;
        }
    }
    ko = pipeline_expr_kind_ord_at(arena, idx_ref);
    if (ko == 0) {
        iv = pipeline_expr_int_val_at(arena, idx_ref);
        /* Payload is already in x0. Adding 4 would make the later lsr wrong. */
        if (ta == 1 && esz == 4 && iv == 1 && s420_base_is_ret8_i32_pair(arena, base_ref) != 0) {
            return 0;
        }
        /* Element 2 lives in x1. Adding 8 would treat the x0 payload as a pointer. */
        if (ta == 1 && esz == 4 && iv == 2 && s420_base_is_ret8_i32_pair(arena, base_ref) == 4) {
            return 0;
        }
        /* Element 3 is the high word of x1. Adding 12 would do the same. */
        if (ta == 1 && esz == 4 && iv == 3 && s420_base_is_ret8_i32_pair(arena, base_ref) == 4) {
            return 0;
        }
        /* Second row of [2][2]i32 sits in x1. Adding 8 treats x0 as a pointer. */
        if (ta == 1 && esz == 8 && iv == 1 && s427_base_is_two_row_call(arena, base_ref) != 0) {
            return 0;
        }
        /* Second i64 of [2]i64 is the whole of x1. Adding 8 does the same. */
        if (ta == 1 && esz == 8 && iv == 1 && s428_base_is_i64_pair(arena, base_ref) != 0) {
            return 0;
        }
        /* Second u64 of [2]u64 is the whole of x1. Adding 8 does the same. */
        if (ta == 1 && esz == 8 && iv == 1 && s432_base_is_u64_pair(arena, base_ref) != 0) {
            return 0;
        }
        /* Second f64 of [2]f64 is the whole of x1. Adding 8 does the same. */
        if (ta == 1 && esz == 8 && iv == 1 && s436_base_is_f64_pair(arena, base_ref) != 0) {
            return 0;
        }
        /* Second usize of [2]usize is the whole of x1. Adding 8 does the same. */
        if (ta == 1 && esz == 8 && iv == 1 && s438_base_is_usize_pair(arena, base_ref) != 0) {
            return 0;
        }
        /* Second isize of [2]isize is the whole of x1. Adding 8 does the same. */
        if (ta == 1 && esz == 8 && iv == 1 && s441_base_is_isize_pair(arena, base_ref) != 0) {
            return 0;
        }
        /* Element 1 is the whole of x1. Field a is the low word.
         * Field b is the high word. mov w0, w1 would clear it.
         * The caller ldrsw's x0 and adds the field offset. */
        if (ta == 1 && esz == 8 && iv == 1 &&
            s444_base_is_named8_pair(arena, base_ref) != 0) {
            /* mov x0, x1 */
            if (backend_enc_append_u32_le_c(elf_ctx, 0xAA0103E0u) != 0) {
                return -1;
            }
            /* str x0, [sp, #-16]! */
            if (backend_enc_append_u32_le_c(elf_ctx, 0xF81F0FE0u) != 0) {
                return -1;
            }
            /* mov x0, sp */
            if (backend_enc_append_u32_le_c(elf_ctx, 0x910003E0u) != 0) {
                return -1;
            }
            return 0;
        }
        /* Element 0 is already in x0. Field a is the low word.
         * The caller still ldrsw's x0, so leave the address of that word. */
        if (ta == 1 && esz == 8 && iv == 0 &&
            s444_base_is_named8_pair(arena, base_ref) != 0) {
            /* str x0, [sp, #-16]! */
            if (backend_enc_append_u32_le_c(elf_ctx, 0xF81F0FE0u) != 0) {
                return -1;
            }
            /* mov x0, sp */
            if (backend_enc_append_u32_le_c(elf_ctx, 0x910003E0u) != 0) {
                return -1;
            }
            return 0;
        }
        /* Offset 0: the base emit left the payload in registers. */
        if (ta == 1 && foff == 0) {
            zreg = s449_reg_struct_field_size(arena, ctx, base_ref, 0, 0);
            if (s449_spill_sized(elf_ctx, zreg) != 0) {
                return -1;
            }
        }
        if (esz != 0 && iv != 0) {
            off = iv * esz;
            rc = backend_enc_add_imm_to_rax_arch(elf_ctx, off, ta);
            if (rc != 0) {
                return -1;
            }
        }
        return 0;
    }
    /* Element lives in x0/x1. Adding a scaled index would treat that payload as a pointer. */
    if (ta == 1 && esz == 4 && s420_base_is_ret8_i32_pair(arena, base_ref) == 4) {
        return s425_extract_i32_lane(arena, elf_ctx, idx_ref, ctx, ta);
    }
    /* Both i32 elements sit in x0. A scaled add would treat that payload as a pointer. */
    if (ta == 1 && esz == 4 && s420_base_is_ret8_i32_pair(arena, base_ref) == 2) {
        return s426_extract_i32_pair(arena, elf_ctx, idx_ref, ctx, ta);
    }
    /* Both i64s are full registers. Bit 0 of the index picks x1. */
    if (ta == 1 && esz == 8 && s428_base_is_i64_pair(arena, base_ref) != 0) {
        return s430_extract_i64_pair(arena, elf_ctx, idx_ref, ctx, ta);
    }
    /* Both u64s are full registers. Same select. Do not widen the i64 gate. */
    if (ta == 1 && esz == 8 && s432_base_is_u64_pair(arena, base_ref) != 0) {
        return s430_extract_i64_pair(arena, elf_ctx, idx_ref, ctx, ta);
    }
    /* Both f64s are full registers. Same select. Do not widen the u64 gate. */
    if (ta == 1 && esz == 8 && s436_base_is_f64_pair(arena, base_ref) != 0) {
        return s430_extract_i64_pair(arena, elf_ctx, idx_ref, ctx, ta);
    }
    /* Both usizes are full registers. Same select. Do not widen the f64 gate. */
    if (ta == 1 && esz == 8 && s438_base_is_usize_pair(arena, base_ref) != 0) {
        return s430_extract_i64_pair(arena, elf_ctx, idx_ref, ctx, ta);
    }
    /* Both isizes are full registers. Same select. Do not widen the usize gate. */
    if (ta == 1 && esz == 8 && s441_base_is_isize_pair(arena, base_ref) != 0) {
        return s430_extract_i64_pair(arena, elf_ctx, idx_ref, ctx, ta);
    }
    /* Named 8-byte pair: select the register, then leave its address.
     * The field load still ldrsw's x0. Do not widen the isize gate. */
    if (ta == 1 && esz == 8 && s444_base_is_named8_pair(arena, base_ref) != 0) {
        rc = s430_extract_i64_pair(arena, elf_ctx, idx_ref, ctx, ta);
        if (rc != 0) {
            return -1;
        }
        /* str x0, [sp, #-16]! */
        if (backend_enc_append_u32_le_c(elf_ctx, 0xF81F0FE0u) != 0) {
            return -1;
        }
        /* mov x0, sp */
        if (backend_enc_append_u32_le_c(elf_ctx, 0x910003E0u) != 0) {
            return -1;
        }
        return 0;
    }
    /* Same spill for a non-literal index when the field is at offset 0. */
    if (ta == 1 && foff == 0) {
        zreg = s449_reg_struct_field_size(arena, ctx, base_ref, 0, 0);
        if (s449_spill_sized(elf_ctx, zreg) != 0) {
            return -1;
        }
    }
    rc = backend_enc_push_rax_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, idx_ref, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    /* Index left one unmatched sub sp, #32. The saved base is at sp+32.
     * A div of two call-field indexes leaves 16, so that pop would
     * read past the base. One hole stays 32 for every other index.
     * The hole-walk cap stays 1024. A zero hole stays on the old pop.
     * PLATFORM: MACOS|DARWIN. */
    holes = s476_hole_units_at(arena, idx_ref, 0);
    if (s650_div_of_call_fields(arena, idx_ref, 0) == 16) {
        rc = backend_enc_call_stack_cleanup_arch(elf_ctx, 16, ta);
        if (rc != 0) {
            return -1;
        }
    } else if (holes == 1) {
        rc = backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta);
        if (rc != 0) {
            return -1;
        }
    }
    rc = backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_pop_rax_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    return glue_emit_index_rax_plus_rbx_scaled_elf_c(elf_ctx, esz, ta);
}
#endif
