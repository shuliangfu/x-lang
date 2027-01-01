// Thin pure override: per-block call-arg spill budget for frame sizing.
// w1500 (终局待办 10.23): pure .x replacement for the former host-cc sidecar
// seeds/runtime_pipeline_abi_call_spill_overlay.c (w157 walk + w1497 exact
// per-arg GP units). Same exported symbols, same numbers:
//   glue_asm_sum_block_call_spill_bytes(arena, block_ref)
//     CALL(48): (args that are not EXPR_VAR + 1) * 8; on x86_64 each arg
//     counts its real GP units from glue_sysv_x86_call_arg_slot_c (1 or 2).
//     METHOD_CALL(49): (base + args + 1) * 8, doubled on x86_64.
//   glue_asm_last_call_max_gp_units_c() — widest outgoing GP unit count seen
//     by the last walk (-1 when the body has no call); compute_frame_size
//     reserves the Windows shadow + stack-arg area from it.
// Arguments are walked before the per-call units are counted; the sum is the
// same as the C order because every contribution is an addition.
// src/runtime_pipeline_abi.x and src/runtime_pipeline_abi_w157_sum_thin.x are
// not edited (pabi is not rebuilt; w157_sum_thin stays under the reinject ban).
// g05_relink_env.sh compiles this with the current product (pure asm, no host
// cc) and links it ahead of pabi (Linux first-wins over spill.o / pabi,
// Darwin pabi copies are weak, Windows weakens pabi_weak).
// PLATFORM: SHARED freestanding frame-size · MACOS|ARM64 · LINUX x86_64 · WINDOWS x86_64.

export extern function pipeline_expr_kind_ord_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_call_num_args_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_call_arg_ref(arena: *u8, expr_ref: i32, i: i32): i32;
export extern function pipeline_expr_method_call_base_ref_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_method_call_num_args_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_method_call_arg_ref(arena: *u8, expr_ref: i32, i: i32): i32;
export extern function pipeline_expr_binop_left_ref_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_binop_right_ref_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_unary_operand_ref_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_as_operand_ref_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_index_base_ref(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_index_index_ref(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_field_access_base_ref(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_array_lit_num_elems_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_array_lit_elem_ref(arena: *u8, expr_ref: i32, i: i32): i32;
export extern function pipeline_expr_struct_lit_num_fields(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_struct_lit_init_ref(arena: *u8, expr_ref: i32, i: i32): i32;
export extern function pipeline_expr_if_cond_ref_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_if_then_ref_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_if_else_ref_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_block_ref_at(arena: *u8, expr_ref: i32): i32;
export extern function ast_ast_block_num_consts(arena: *u8, block_ref: i32): i32;
export extern function ast_pipeline_block_const_init_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function ast_ast_block_num_lets(arena: *u8, block_ref: i32): i32;
export extern function ast_pipeline_block_let_init_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function ast_ast_block_num_expr_stmts(arena: *u8, block_ref: i32): i32;
export extern function ast_pipeline_block_expr_stmt_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function ast_ast_block_final_expr_ref(arena: *u8, block_ref: i32): i32;
export extern function ast_ast_block_num_if_stmts(arena: *u8, block_ref: i32): i32;
export extern function ast_pipeline_block_if_cond_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function ast_pipeline_block_if_then_body_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function ast_pipeline_block_if_else_body_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function ast_ast_block_num_loops(arena: *u8, block_ref: i32): i32;
export extern function ast_ast_block_while_cond_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function pipeline_block_while_body_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function ast_ast_block_num_for_loops(arena: *u8, block_ref: i32): i32;
export extern function ast_ast_block_for_init_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function ast_ast_block_for_cond_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function ast_ast_block_for_step_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function pipeline_block_for_body_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function ast_ast_block_num_regions(arena: *u8, block_ref: i32): i32;
export extern function pipeline_block_region_body_ref(arena: *u8, block_ref: i32, i: i32): i32;
export extern function pipeline_block_num_labeled_stmts(arena: *u8, block_ref: i32): i32;
export extern function pipeline_block_labeled_is_goto(arena: *u8, block_ref: i32, li: i32): i32;
export extern function pipeline_block_labeled_return_expr_ref(arena: *u8, block_ref: i32, li: i32): i32;
export extern function ast_ast_block_num_stmt_order(arena: *u8, block_ref: i32): i32;
export extern function ast_ast_block_stmt_order_kind(arena: *u8, block_ref: i32, si: i32): i32;
export extern function ast_ast_block_stmt_order_idx(arena: *u8, block_ref: i32, si: i32): i32;
export extern function glue_sysv_x86_call_arg_slot_c(arena: *u8, call_expr_ref: i32, nargs: i32, arg_index: i32, out_kind: *i32, out_reg_k: *i32, out_stack_k: *i32): void;
export extern function pipeline_asm_host_is_arm64_c(): i32;
export extern function pipeline_expr_match_num_arms_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_match_matched_ref_at(arena: *u8, expr_ref: i32): i32;
export extern function pipeline_expr_match_arm_result_ref(arena: *u8, expr_ref: i32, i: i32): i32;
export extern function pipeline_expr_match_arm_guard_ref(arena: *u8, expr_ref: i32, i: i32): i32;
export extern function pipeline_asm_emit_module_ref_c(): *u8;
export extern function pipeline_expr_struct_lit_value_bytes(a: *u8, m: *u8, expr_ref: i32): i32;
/**
 * Bytes the array-lit emitter will take from next_offset.
 * let_type_ref 0 uses the lit's own resolved type, then n * elem size.
 * PLATFORM: SHARED.
 */
export extern function glue_array_temp_bytes_for_let_init(arena: *u8, let_type_ref: i32, init_ref: i32): i32;
export extern function pipeline_asm_array_lit_elem_type_ref(arena: *u8, expr_ref: i32): i32;
export extern function glue_array_lit_force_esz_from_elem_type_c(arena: *u8, et: i32): i32;
export extern function glue_call_return_byte_size_c(arena: *u8, call_expr_ref: i32): i32;
/** w1521: Win64 by-ref >16B call-arg temp bytes (bcd). PLATFORM: WINDOWS x86_64. */
export extern function w1521_win_call_mem_temp_bytes_c(arena: *u8, call: i32, nargs: i32, is_method: i32): i32;
export extern function glue_aapcs64_call_mem_temp_bytes_c(arena: *u8, call: i32, nargs: i32, is_method: i32): i32;
export extern function glue_call_param_type_ref_at(arena: *u8, call_expr_ref: i32, param_index: i32): i32;
export extern function glue_sysv_arg_byte_size_c(arena: *u8, ctx: *u8, pty: i32, arg_ref: i32): i32;
export extern function glue_sysv_arg_gp_units_from_size_c(sz: i32): i32;
export extern function link_abi_host_is_windows(): i32;
export extern function pipeline_asm_emit_func_index_c(): i32;
export extern function pipeline_asm_emit_ctx_sret_ret_sz_get(): i32;
export extern function pipeline_module_func_return_type_at(m: *u8, func_index: i32): i32;
export extern function pipeline_type_kind_ord_at(arena: *u8, type_ref: i32): i32;
export extern function pipeline_type_array_size_at(arena: *u8, type_ref: i32): i32;
export extern function pipeline_type_elem_ref_at(arena: *u8, type_ref: i32): i32;
export extern function glue_is_vector_lane_scalar_binop_ko(ko: i32): i32;
export extern function vlet_lane_cmp_ko(ko: i32): i32;
export extern function glue_addr_simd_lane_type_c(arena: *u8, op: i32): i32;
export extern function asm_local_slot_bytes(arena: *u8, type_ref: i32): i32;
export extern function pipeline_expr_resolved_type_ref(arena: *u8, expr_ref: i32): i32;
export extern function asm_type_is_simd_vector_spelling(arena: *u8, type_ref: i32): i32;

// Walk state: [0] total bytes, [1] visits, [2] x86 flag, [3] widest GP units,
// [4] arm64 binop left-preserve frame homes (w1503),
// [5] STRUCT_LIT value temps (w1509), ARRAY_LIT rvalue temps,
//     arm64 wide named-return temps (kind 8, sret size above 16), and
//     arm64 address-of named-SIMD lane-binop, unary-minus, and
//     lane-compare temps.
// [6] arm64 sret CALL result temps + x8 save slot; Win64 by-ref arg copies (w1521);
//     Linux x86_64 SysV push-helper temps (w1587).
// [7] 1 only while this call is the direct initializer of a let or const.
//     The local slot is the sret destination, so the frame keeps the 16-byte
//     x8 save and not a second copy of the return value. Nested calls see 0.
//     2 only while this STRUCT_LIT is that same initializer, or the
//     operand of a return whose value is written straight into the sret
//     pointer. The frame does not also keep a value temp. Nested
//     STRUCT_LIT fields share that destination. Any other child sees 0
//     and may still take a temp. PLATFORM: SHARED.
let w1500_cs_st: i32[8] = [];

/** Record the widest outgoing GP unit count. PLATFORM: SHARED. */
function w1500_cs_note_gp(gp: i32): void {
  if (gp > w1500_cs_st[3]) {
    w1500_cs_st[3] = gp;
  }
}

/**
 * x86_64 CALL budget: per-arg GP units from the call packer (gp: distance to
 * the next gp arg, 1..2, last gp 2; xmm/stack 1). Adds (need+1)*8 to the
 * total and notes total_gp+1 (sret). Not recursive: the caller walked the
 * args already. PLATFORM: LINUX+WINDOWS x86_64.
 */
function w1500_cs_call_x86(arena: *u8, call: i32, n: i32): void {
  let kind: i32[96] = [];
  let reg: i32[96] = [];
  let i: i32 = 0;
  let j: i32 = 0;
  let u: i32 = 0;
  let k0: i32 = 0;
  let r0: i32 = 0;
  let s0: i32 = 0;
  let total_gp: i32 = 0;
  let need: i32 = 0;
  let arg_ref: i32 = 0;
  let found: i32 = 0;
  if (n > 96) {
    n = 96;
  }
  i = 0;
  while (i < n) {
    k0 = 2;
    r0 = 0;
    s0 = 0;
    unsafe {
      glue_sysv_x86_call_arg_slot_c(arena, call, n, i, &k0, &r0, &s0);
    }
    kind[i] = k0;
    reg[i] = r0;
    i = i + 1;
  }
  i = 0;
  while (i < n) {
    u = 1;
    if (kind[i] == 0) {
      u = 2;
      found = 0;
      j = i + 1;
      while (j < n && found == 0) {
        if (kind[j] == 0) {
          u = reg[j] - reg[i];
          found = 1;
        }
        j = j + 1;
      }
      if (u < 1) {
        u = 1;
      }
      if (u > 2) {
        u = 2;
      }
      if (reg[i] + u > total_gp) {
        total_gp = reg[i] + u;
      }
    }
    unsafe {
      arg_ref = pipeline_expr_call_arg_ref(arena, call, i);
    }
    if (arg_ref > 0) {
      let ak: i32 = 0;
      unsafe {
        ak = pipeline_expr_kind_ord_at(arena, arg_ref);
      }
      if (ak != 3) {
        need = need + u;
      } else if (u >= 2) {
        need = need + u;
      }
    }
    i = i + 1;
  }
  if (need > 0 || n == 0) {
    need = need + 1;
  }
  w1500_cs_st[0] = w1500_cs_st[0] + need * 8;
  // w1546: w1546_park_call_sret_arg0 spills the live arg0 (8 bytes) when
  // the global sret flag is set. The walk cannot see the flag, so every
  // x86 call reserves 16. The extra 8 covers glue_sysv_spill rounding a
  // cursor below 8 up to offset 16. Calls that do not park leave the
  // bytes unused. PLATFORM: LINUX+WINDOWS x86_64.
  w1500_cs_st[0] = w1500_cs_st[0] + 16;
  w1500_cs_note_gp(total_gp + 1);
}

/**
 * w1544: arm64 call-arg spill units for one argument (every argument).
 * The AAPCS64 packer (backend_call_dispatch.x, glue_sysv_spill_rax_rdx_to_frame_c)
 * spills each register-class argument to a fresh frame slot from next_offset
 * (16B per single-GP arg, 32B per dual-GP arg; the frame doubles these units).
 * Only a single-GP EXPR_VAR with a local stack home reuses that home, so a
 * 16-byte struct VAR, a slice/array VAR (LEA) or a VAR without a local home
 * still takes a slot. The old walk counted VAR args as zero: a pure-asm
 * lexer_next_into (lex: Lexer, data: u8[]) wrote its temps past the frame
 * into the caller's fp/lr. Counting every argument over-reserves at most one
 * 16B slot per scalar VAR arg. pty 0 = method call (no formal lookup).
 * @return i32 - GP units 1..2
 * PLATFORM: MACOS|ARM64.
 */
function w1544_cs_arm_units(arena: *u8, call: i32, i: i32, arg_ref: i32, is_method: i32): i32 {
  let pty: i32 = 0;
  let sz: i32 = 0;
  let u: i32 = 1;
  if (arg_ref <= 0) {
    return 0;
  }
  if (is_method == 0) {
    unsafe {
      pty = glue_call_param_type_ref_at(arena, call, i);
    }
  }
  unsafe {
    sz = glue_sysv_arg_byte_size_c(arena, 0 as *u8, pty, arg_ref);
    u = glue_sysv_arg_gp_units_from_size_c(sz);
  }
  if (u < 1) {
    u = 1;
  }
  if (u > 2) {
    u = 2;
  }
  return u;
}

/**
 * Bytes one argument takes from next_offset inside
 * pipeline_asm_push_sysv_memory_by_value_elf_c.
 * EXPR_VAR reuses its home. STRUCT_LIT is written into the slot the
 * struct-lit walk already records in st[5]. FIELD, INDEX, and DEREF
 * take an align8(sz) copy. A nested CALL or METHOD takes align8(sz)
 * plus 8 for the saved destination register.
 * @param arena *u8 — AST arena; null returns 0
 * @param pty i32 — formal type ref; 0 when the arg has no formal (method receiver)
 * @param arg_ref i32 — argument expr; <=0 returns 0
 * @return i32 — bytes the helper adds; 0 when this arg allocates no temp
 * PLATFORM: LINUX x86_64 SysV. The caller returns 0 on Windows.
 */
function w1587_linux_push_arg_bytes(arena: *u8, pty: i32, arg_ref: i32): i32 {
  let ak: i32 = 0;
  let sz: i32 = 0;
  let nbytes: i32 = 0;
  if (arena == (0 as *u8) || arg_ref <= 0) {
    return 0;
  }
  unsafe {
    ak = pipeline_expr_kind_ord_at(arena, arg_ref);
  }
  // 3 = EXPR_VAR (home). 45 = STRUCT_LIT (st[5] is that same temp).
  if (ak == 3 || ak == 45) {
    return 0;
  }
  // 44 FIELD, 47 INDEX, 52 DEREF, 48 CALL, 49 METHOD. The helper
  // rejects every other kind, so the frame does not reserve them.
  if (ak != 44 && ak != 47 && ak != 52 && ak != 48 && ak != 49) {
    return 0;
  }
  unsafe {
    sz = glue_sysv_arg_byte_size_c(arena, 0 as *u8, pty, arg_ref);
  }
  if (sz <= 16) {
    return 0;
  }
  nbytes = (sz + 7) & (0 - 8);
  if (ak == 48 || ak == 49) {
    nbytes = nbytes + 8;
  }
  return nbytes;
}

/**
 * Sum of w1587_linux_push_arg_bytes for one CALL or METHOD.
 * @param arena *u8 — AST arena; null returns 0
 * @param call i32 — CALL or METHOD_CALL expr ref; <=0 returns 0
 * @param nargs i32 — argument count, not counting a method receiver
 * @param is_method i32 — 1 also counts the method receiver
 * @return i32 — bytes to add on Linux x86_64; 0 on Windows
 * PLATFORM: LINUX x86_64 SysV. Windows by-ref copies stay in
 * w1521_win_call_mem_temp_bytes_c. Arm64 does not call this.
 */
function w1587_linux_push_temp_bytes(arena: *u8, call: i32, nargs: i32, is_method: i32): i32 {
  let win: i32 = 0;
  let j: i32 = 0;
  let tot: i32 = 0;
  let ar: i32 = 0;
  let pty: i32 = 0;
  if (arena == (0 as *u8) || call <= 0) {
    return 0;
  }
  unsafe {
    win = link_abi_host_is_windows();
  }
  if (win != 0) {
    return 0;
  }
  if (is_method != 0) {
    unsafe {
      ar = pipeline_expr_method_call_base_ref_at(arena, call);
    }
    tot = tot + w1587_linux_push_arg_bytes(arena, 0, ar);
  }
  if (nargs < 0) {
    nargs = 0;
  }
  if (nargs > 64) {
    nargs = 64;
  }
  j = 0;
  while (j < nargs) {
    pty = 0;
    unsafe {
      if (is_method != 0) {
        ar = pipeline_expr_method_call_arg_ref(arena, call, j);
      } else {
        ar = pipeline_expr_call_arg_ref(arena, call, j);
        pty = glue_call_param_type_ref_at(arena, call, j);
      }
    }
    tot = tot + w1587_linux_push_arg_bytes(arena, pty, ar);
    j = j + 1;
  }
  return tot;
}

/**
 * Count the arm64 temp a wide named return already allocates.
 *
 * pipeline_asm_emit_return_elf_impl calls glue_simd_alloc_vector_temp_slot_c
 * when the function return type is kind 8, the sret size is above 16 bytes,
 * and the operand is an int lit, a float lit, a bool lit, a kind-22 chain,
 * a kind-23 chain, a lane binop, or a lane compare. The allocator aligns
 * next_offset to 16 for that spelling, then adds asm_local_slot_bytes.
 * The sret home reserve is ret_sz plus 16 and ends at the saved x8.
 * The lane stores then pass the frame and overwrite the caller's saved
 * fp and lr (SIGBUS on the scored i32x16 add).
 *
 * The extra 8 is that 16-align slack. glue_align_next_offset has already
 * aligned to 8, so the slack is at most 8. 4096 is the same payload cap
 * the array-lit arm uses. Kind 13 is not counted here.
 *
 * @param arena *u8 - AST arena
 * @param op i32 - return operand; values <= 0 skip
 * @return void
 * PLATFORM: MACOS|ARM64. The x86 walk leaves this sum unchanged.
 */
function w1500_cs_wide_named_ret_temp(arena: *u8, op: i32): void {
  let opk: i32 = 0;
  let take: i32 = 0;
  let rsz: i32 = 0;
  let mod_p: *u8 = 0 as *u8;
  let fi: i32 = 0;
  let rty: i32 = 0;
  let rk: i32 = 0;
  let need: i32 = 0;
  if (w1500_cs_st[2] != 0) {
    return;
  }
  if (op <= 0) {
    return;
  }
  unsafe {
    opk = pipeline_expr_kind_ord_at(arena, op);
  }
  if (opk == 0) {
    take = 1;
  }
  if (opk == 1) {
    take = 1;
  }
  if (opk == 2) {
    take = 1;
  }
  if (opk == 22) {
    take = 1;
  }
  if (opk == 23) {
    take = 1;
  }
  unsafe {
    take = take + glue_is_vector_lane_scalar_binop_ko(opk);
  }
  unsafe {
    take = take + vlet_lane_cmp_ko(opk);
  }
  if (take == 0) {
    return;
  }
  unsafe {
    rsz = pipeline_asm_emit_ctx_sret_ret_sz_get();
  }
  if (rsz <= 16) {
    return;
  }
  unsafe {
    mod_p = pipeline_asm_emit_module_ref_c();
  }
  if (mod_p == (0 as *u8)) {
    return;
  }
  unsafe {
    fi = pipeline_asm_emit_func_index_c();
  }
  if (fi < 0) {
    return;
  }
  unsafe {
    rty = pipeline_module_func_return_type_at(mod_p, fi);
  }
  if (rty <= 0) {
    return;
  }
  unsafe {
    rk = pipeline_type_kind_ord_at(arena, rty);
  }
  if (rk != 8) {
    return;
  }
  unsafe {
    need = asm_local_slot_bytes(arena, rty);
  }
  if (need <= 0) {
    return;
  }
  if (need > 4096) {
    return;
  }
  need = ((need + 7) / 8) * 8 + 8;
  w1500_cs_st[5] = w1500_cs_st[5] + need;
}

/**
 * Count the arm64 temp an address-of lane value allocates.
 *
 * pipeline_asm_emit_addr_of_elf_c calls glue_simd_alloc_vector_temp_slot_c
 * when ta is arm64 and glue_addr_simd_lane_type_c returns a named
 * SIMD type. That helper accepts a lane binop, a unary minus, a
 * bitwise not, a lane compare, a logical and (kind 20), and a
 * logical or (kind 21), a logical not (kind 24), and a ternary
 * (kind 27). A compare
 * node is stamped bool, so the bytes are the left operand's
 * vector. Kind 20 and kind 21 walk left to that same vector.
 * Kind 24 steps to its unary operand, then that same walk.
 * Kind 27 keeps the named SIMD type on the ternary. A bitwise not uses
 * the operand's own named SIMD type. The allocator aligns next_offset to
 * 16, then adds
 * asm_local_slot_bytes. Without this sum the slot starts inside the
 * frame and runs past sp, over the saved x19 (SIGSEGV on a function
 * that has no other rvalue slack).
 *
 * Kind 51 is the classifier's remap-to-add and is not a binop here.
 * A kind-13 vector is not counted. The extra 8 is the
 * 16-align slack. 4096 is the array-lit payload cap. x86 does not
 * allocate this temp.
 *
 * @param arena *u8 - AST arena
 * @param op i32 - ADDR_OF operand; values <= 0 skip
 * @return void
 * PLATFORM: MACOS|ARM64. The x86 walk leaves this sum unchanged.
 */
function w1500_cs_addr_simd_binop_temp(arena: *u8, op: i32): void {
  let vty: i32 = 0;
  let need: i32 = 0;
  if (w1500_cs_st[2] != 0) {
    return;
  }
  if (op <= 0) {
    return;
  }
  unsafe {
    vty = glue_addr_simd_lane_type_c(arena, op);
  }
  if (vty == 0) {
    return;
  }
  unsafe {
    need = asm_local_slot_bytes(arena, vty);
  }
  if (need <= 0) {
    return;
  }
  if (need > 4096) {
    return;
  }
  need = ((need + 7) / 8) * 8 + 8;
  w1500_cs_st[5] = w1500_cs_st[5] + need;
}

/**
 * Reserve a private zero slot for an arm64 `return []` whose TYPE_ARRAY
 * is wider than 16 bytes.
 *
 * The durable helper leaves x0 = 0 so a struct field can memset instead
 * of copying the shared zero page. A direct return of that null is then
 * loaded by the caller. An 8-byte or 16-byte return is the value itself
 * and does not need this slot. A wider array needs an address the caller
 * can copy from. The slot is align8(nbytes) plus 8 bytes of alignment
 * slack, the same shape as a struct-literal temp, and it is added to
 * st[5]. Only an empty literal (element count 0) is counted. A field
 * `pad: []` is not the return operand, so it does not take a second slot.
 * The byte count is the function return type. Above 16777216 bytes the
 * frame is not reserved.
 *
 * @param arena *u8 — AST arena; null skips
 * @param op i32 — return operand; values <= 0 skip
 * @return void
 * PLATFORM: MACOS|ARM64. The caller already required st[2] == 0.
 */
function w1500_cs_empty_array_ret_temp(arena: *u8, op: i32): void {
  let opk: i32 = 0;
  let n: i32 = 0;
  let mod_p: *u8 = 0 as *u8;
  let fi: i32 = 0;
  let rty: i32 = 0;
  let rk: i32 = 0;
  let an: i32 = 0;
  let esz: i32 = 0;
  let nbytes: i32 = 0;
  let cap: i32 = 16777216;
  if (arena == (0 as *u8) || op <= 0) {
    return;
  }
  unsafe {
    opk = pipeline_expr_kind_ord_at(arena, op);
  }
  // EXPR_ARRAY_LIT = 46. A struct literal is 45 and is not this slot.
  if (opk != 46) {
    return;
  }
  unsafe {
    n = pipeline_expr_array_lit_num_elems_at(arena, op);
  }
  if (n != 0) {
    return;
  }
  unsafe {
    mod_p = pipeline_asm_emit_module_ref_c();
    fi = pipeline_asm_emit_func_index_c();
  }
  if (mod_p == (0 as *u8) || fi < 0) {
    return;
  }
  unsafe {
    rty = pipeline_module_func_return_type_at(mod_p, fi);
  }
  if (rty <= 0) {
    return;
  }
  unsafe {
    rk = pipeline_type_kind_ord_at(arena, rty);
  }
  // TYPE_ARRAY = 10. A slice return is a different arm.
  if (rk != 10) {
    return;
  }
  unsafe {
    an = pipeline_type_array_size_at(arena, rty);
    rk = pipeline_type_elem_ref_at(arena, rty);
    esz = glue_array_lit_force_esz_from_elem_type_c(arena, rk);
  }
  if (an <= 0 || esz <= 0 || esz > cap) {
    return;
  }
  if (an > cap / esz) {
    return;
  }
  nbytes = an * esz;
  if (nbytes <= 16 || nbytes > cap) {
    return;
  }
  nbytes = ((nbytes + 7) / 8) * 8 + 8;
  w1500_cs_st[5] = w1500_cs_st[5] + nbytes;
}

/** Count args that are not EXPR_VAR(3). PLATFORM: SHARED. */
function w1500_cs_non_var(arena: *u8, e: i32): i32 {
  let k: i32 = 0;
  if (e <= 0) {
    return 0;
  }
  unsafe {
    k = pipeline_expr_kind_ord_at(arena, e);
  }
  if (k != 3) {
    return 1;
  }
  return 0;
}

/** Recursive call-arg spill sum under one expression. PLATFORM: SHARED. */
function w1500_cs_expr(arena: *u8, expr_ref: i32): void {
  let ko: i32 = 0;
  let n: i32 = 0;
  let i: i32 = 0;
  let arg_ref: i32 = 0;
  let op: i32 = 0;
  let as_op: i32 = 0;
  let need: i32 = 0;
  let mod_p: *u8 = 0 as *u8;
  let et_w: i32 = 0;
  let esz_w: i32 = 0;
  let span_w: i32 = 0;
  let into_slot: i32 = 0;
  if (arena == (0 as *u8) || expr_ref <= 0) {
    return;
  }
  w1500_cs_st[1] = w1500_cs_st[1] + 1;
  /* note743y.6.7: 32768 allowed stack blow before trip; imported Split_u8
   * nested anon cycles SEGV in w1500_cs_expr. Cap nest depth. PLATFORM: SHARED. */
  if (w1500_cs_st[1] > 256) {
    return;
  }
  unsafe {
    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
  }
  if (ko == 48) {
    /* Remember a direct let/const dest, then hide it from arguments.
     * emit writes that call straight into the local (mov x8, x0) and
     * does not allocate a second result temp. A nested call still needs
     * its own temp. PLATFORM: SHARED. MACOS|ARM64 result temp. */
    into_slot = w1500_cs_st[7];
    w1500_cs_st[7] = 0;
    unsafe {
      n = pipeline_expr_call_num_args_at(arena, expr_ref);
    }
    if (n < 0) {
      n = 0;
    }
    if (n > 64) {
      n = 64;
    }
    i = 0;
    while (i < n) {
      unsafe {
        arg_ref = pipeline_expr_call_arg_ref(arena, expr_ref, i);
      }
      w1500_cs_expr(arena, arg_ref);
      if (w1500_cs_st[2] == 0) {
        // w1544: arm64 spills VAR args too (see w1544_cs_arm_units). MACOS|ARM64.
        need = need + w1544_cs_arm_units(arena, expr_ref, i, arg_ref, 0);
      } else {
        need = need + w1500_cs_non_var(arena, arg_ref);
      }
      i = i + 1;
    }
    if (w1500_cs_st[2] != 0) {
      // w1521 (10.57): Win64 by-reference >16B arg copies (0 off Windows).
      unsafe {
        // Call first into a local: Win x86 emit pushes the left operand then calls
        // without shadow space; the gcc-built callee homes rcx over that push.
        op = w1521_win_call_mem_temp_bytes_c(arena, expr_ref, n, 0);
        w1500_cs_st[6] = w1500_cs_st[6] + op;
        op = 0;
      }
      // w1587 (10.64): the SysV push helper's next_offset temp. 0 on Windows.
      // PLATFORM: LINUX x86_64.
      op = w1587_linux_push_temp_bytes(arena, expr_ref, n, 0);
      w1500_cs_st[6] = w1500_cs_st[6] + op;
      op = 0;
      w1500_cs_call_x86(arena, expr_ref, n);
      return;
    }
    // w1521 (终局待办 10.57): pipeline_asm_emit_call_elf_c takes a result
    // temp (align8(ret) bytes) plus an 8-byte x8 save slot from next_offset
    // for every CALL returning > 16 bytes. PLATFORM: MACOS|ARM64.
    unsafe {
      op = glue_call_return_byte_size_c(arena, expr_ref);
    }
    if (op > 16) {
      if (into_slot != 0) {
        /* x8 save only. The return bytes already live in the let slot. */
        w1500_cs_st[6] = w1500_cs_st[6] + 16;
      } else {
        w1500_cs_st[6] = w1500_cs_st[6] + ((op + 7) & (0 - 8)) + 16;
      }
    }
    op = 0;
    // w2060: AAPCS64 byref caller-copy temps (st[6]). PLATFORM: MACOS|ARM64.
    unsafe {
      op = glue_aapcs64_call_mem_temp_bytes_c(arena, expr_ref, n, 0);
      w1500_cs_st[6] = w1500_cs_st[6] + op;
      op = 0;
    }
    if (need > 0 || n == 0) {
      need = need + 1;
    }
    w1500_cs_st[0] = w1500_cs_st[0] + need * 8;
    return;
  }
  if (ko == 49) {
    unsafe {
      arg_ref = pipeline_expr_method_call_base_ref_at(arena, expr_ref);
    }
    w1500_cs_expr(arena, arg_ref);
    need = w1500_cs_non_var(arena, arg_ref);
    unsafe {
      n = pipeline_expr_method_call_num_args_at(arena, expr_ref);
    }
    if (n < 0) {
      n = 0;
    }
    if (n > 64) {
      n = 64;
    }
    i = 0;
    while (i < n) {
      unsafe {
        arg_ref = pipeline_expr_method_call_arg_ref(arena, expr_ref, i);
      }
      w1500_cs_expr(arena, arg_ref);
      if (w1500_cs_st[2] == 0) {
        // w1544: arm64 method args spill like CALL args. MACOS|ARM64.
        need = need + w1544_cs_arm_units(arena, expr_ref, i, arg_ref, 1);
      } else {
        need = need + w1500_cs_non_var(arena, arg_ref);
      }
      i = i + 1;
    }
    if (need > 0) {
      need = need + 1;
    }
    if (w1500_cs_st[2] != 0) {
      // w1521 (10.57): Win64 by-reference >16B arg copies (0 off Windows).
      unsafe {
        // Call first into a local: Win x86 emit pushes the left operand then calls
        // without shadow space; the gcc-built callee homes rcx over that push.
        op = w1521_win_call_mem_temp_bytes_c(arena, expr_ref, n, 1);
        w1500_cs_st[6] = w1500_cs_st[6] + op;
        op = 0;
      }
      // w1587 (10.64): same push-helper temp for a method arg list.
      // PLATFORM: LINUX x86_64.
      op = w1587_linux_push_temp_bytes(arena, expr_ref, n, 1);
      w1500_cs_st[6] = w1500_cs_st[6] + op;
      op = 0;
      need = need * 2;
      w1500_cs_note_gp(2 * (n + 1) + 1);
      // w1546: import METHOD and UFCS park arg0 the same way as CALL.
      // PLATFORM: LINUX+WINDOWS x86_64.
      w1500_cs_st[0] = w1500_cs_st[0] + 16;
    } else {
      // w2060: AAPCS64 byref caller-copy temps for METHOD. PLATFORM: MACOS|ARM64.
      unsafe {
        op = glue_aapcs64_call_mem_temp_bytes_c(arena, expr_ref, n, 1);
        w1500_cs_st[6] = w1500_cs_st[6] + op;
        op = 0;
      }
    }
    w1500_cs_st[0] = w1500_cs_st[0] + need * 8;
    return;
  }
  if (ko == 25) {
    unsafe {
      arg_ref = pipeline_expr_if_cond_ref_at(arena, expr_ref);
    }
    if (arg_ref > 0) {
      w1500_cs_expr(arena, arg_ref);
      unsafe {
        op = pipeline_expr_if_then_ref_at(arena, expr_ref);
      }
      w1500_cs_expr(arena, op);
      unsafe {
        op = pipeline_expr_if_else_ref_at(arena, expr_ref);
      }
      w1500_cs_expr(arena, op);
      return;
    }
  }
  if (ko == 26) {
    unsafe {
      op = pipeline_expr_block_ref_at(arena, expr_ref);
    }
    if (op > 0) {
      w1500_cs_block(arena, op, 40);
      return;
    }
  }
  if (ko == 43) {
    // w1503: MATCH scrutinee, guards and arm results (binops/calls inside
    // arms were not counted, so their frame homes were missing).
    unsafe {
      op = pipeline_expr_match_matched_ref_at(arena, expr_ref);
      n = pipeline_expr_match_num_arms_at(arena, expr_ref);
    }
    w1500_cs_expr(arena, op);
    if (n > 1024) {
      n = 1024;
    }
    i = 0;
    while (i < n) {
      unsafe {
        op = pipeline_expr_match_arm_guard_ref(arena, expr_ref, i);
        arg_ref = pipeline_expr_match_arm_result_ref(arena, expr_ref, i);
      }
      w1500_cs_expr(arena, op);
      w1500_cs_expr(arena, arg_ref);
      i = i + 1;
    }
    return;
  }
  if ((ko >= 4 && ko <= 21) || ko == 25 || ko == 26 || (ko >= 28 && ko <= 38)) {
    unsafe {
      arg_ref = pipeline_expr_binop_left_ref_at(arena, expr_ref);
      op = pipeline_expr_binop_right_ref_at(arena, expr_ref);
    }
    // w1503 (终局待办 10.31/10.27): on arm64 glue_binop_preserve_rax_for_rbx_load
    // parks the left value in a fresh frame home (next_offset += 8, never
    // released). Count one home per binop whose right side is not an int or
    // bool literal so compute_frame_size reserves them. MACOS|ARM64.
    if (w1500_cs_st[2] == 0 && ko >= 4 && ko <= 21 && op > 0) {
      unsafe {
        need = pipeline_expr_kind_ord_at(arena, op);
      }
      if (need != 0 && need != 2) {
        w1500_cs_st[4] = w1500_cs_st[4] + 1;
      }
      need = 0;
    }
    w1500_cs_expr(arena, arg_ref);
    w1500_cs_expr(arena, op);
    return;
  }
  if (ko == 22 || ko == 23 || ko == 24 || ko == 41 || ko == 51) {
    unsafe {
      op = pipeline_expr_unary_operand_ref_at(arena, expr_ref);
    }
    // Kind 41 is RETURN. The wide named slot is allocated here, not in
    // the operand emitter. PLATFORM: MACOS|ARM64.
    if (ko == 41) {
      w1500_cs_wide_named_ret_temp(arena, op);
    }
    // Arm64 `return Holder { ... }` is written into the sret pointer.
    // st[7] == 2 tells the STRUCT_LIT walk not to reserve another copy.
    // ret_sz is already set; the home slot is assigned after this walk.
    // PLATFORM: MACOS|ARM64.
    if (ko == 41 && w1500_cs_st[2] == 0 && op > 0) {
      need = 0;
      unsafe {
        need = pipeline_expr_kind_ord_at(arena, op);
      }
      if (need == 45) {
        unsafe {
          need = pipeline_asm_emit_ctx_sret_ret_sz_get();
        }
        if (need > 16 && need <= 16777216) {
          w1500_cs_st[7] = 2;
          w1500_cs_expr(arena, op);
          w1500_cs_st[7] = 0;
          return;
        }
      }
    }
    // Kind 51 is ADDR_OF. The named-SIMD lane slot is allocated
    // in the addr-of emitter, not in the operand. PLATFORM: MACOS|ARM64.
    if (ko == 51) {
      w1500_cs_addr_simd_binop_temp(arena, op);
    }
    // Empty TYPE_ARRAY wider than 16 bytes. The struct-literal arm
    // above already returned when the operand is kind 45.
    // PLATFORM: MACOS|ARM64.
    if (ko == 41 && w1500_cs_st[2] == 0 && op > 0) {
      w1500_cs_empty_array_ret_temp(arena, op);
    }
    w1500_cs_expr(arena, op);
    return;
  }
  unsafe {
    as_op = pipeline_expr_as_operand_ref_at(arena, expr_ref);
  }
  if (ko == 54 || as_op > 0) {
    op = as_op;
    if (op <= 0) {
      unsafe {
        op = pipeline_expr_unary_operand_ref_at(arena, expr_ref);
      }
    }
    w1500_cs_expr(arena, op);
    return;
  }
  if (ko == 47) {
    unsafe {
      arg_ref = pipeline_expr_index_base_ref(arena, expr_ref);
      op = pipeline_expr_index_index_ref(arena, expr_ref);
    }
    w1500_cs_expr(arena, arg_ref);
    w1500_cs_expr(arena, op);
    return;
  }
  if (ko == 44) {
    unsafe {
      op = pipeline_expr_field_access_base_ref(arena, expr_ref);
    }
    w1500_cs_expr(arena, op);
    return;
  }
  if (ko == 46) {
    // The arm64 array-lit emitter reserves align8(nbytes) at next_offset,
    // then may align that base up by at most 7. A named i32x16 return is
    // 64 bytes and is placed after the sret home. The home reserve is
    // ret_sz plus 16 and does not cover this temp, so the tail stores
    // past the frame onto the caller's saved fp/lr. The epilogue then
    // returns to a misaligned address (SIGBUS). Count the same rvalue
    // bucket the struct-lit walk fills. The extra 8 is that base-align
    // slack. The payload reserve matches the 16MB literal cap. A
    // 4104-byte literal was left at x29+16 in a 32-byte frame and the
    // stores crossed the saved fp/lr (SIGSEGV). The one-element spill
    // below still stops at 4096. PLATFORM: SHARED.
    // The overrun was measured on MACOS|ARM64.
    unsafe {
      need = glue_array_temp_bytes_for_let_init(arena, 0, expr_ref);
      et_w = pipeline_asm_array_lit_elem_type_ref(arena, expr_ref);
      esz_w = glue_array_lit_force_esz_from_elem_type_c(arena, et_w);
    }
    // Durable ARRAY_LIT of an element wider than 8 bytes
    // (glue_asm_emit_array_lit_durable_ptr_rax_elf_c) parks two 16-byte
    // pointer spills, then writes the element at temp_home. temp_home is
    // one aligned slot past the destination spill, so the store starts at
    // entry_next + 32 + align8(esz) and occupies another align8(esz).
    // Payload-only reserve left `return [w]` of a 16-byte Wrap on the
    // caller's saved fp/lr (SIGBUS). PLATFORM: MACOS|ARM64 · LINUX x86_64.
    if (esz_w <= 8 && et_w > 0) {
      unsafe {
        span_w = asm_local_slot_bytes(arena, et_w);
      }
      if (span_w > esz_w) {
        esz_w = span_w;
      }
    }
    if (esz_w > 8 && esz_w <= 4096) {
      span_w = (esz_w + 7) / 8 * 8;
      span_w = 32 + span_w + span_w;
      if (span_w > need) {
        need = span_w;
      }
    }
    if (need > 0) {
      if (need <= 16777216) {
        need = ((need + 7) / 8) * 8 + 8;
        w1500_cs_st[5] = w1500_cs_st[5] + need;
      }
    }
    unsafe {
      n = pipeline_expr_array_lit_num_elems_at(arena, expr_ref);
    }
    if (n > 1024) {
      n = 1024;
    }
    i = 0;
    while (i < n) {
      unsafe {
        arg_ref = pipeline_expr_array_lit_elem_ref(arena, expr_ref, i);
      }
      w1500_cs_expr(arena, arg_ref);
      i = i + 1;
    }
    return;
  }
  if (ko == 45) {
    unsafe {
      n = pipeline_expr_struct_lit_num_fields(arena, expr_ref);
    }
    if (n > 64) {
      n = 64;
    }
    // w1509 (终局待办 10.32): a STRUCT_LIT rvalue takes an 8-aligned temp
    // home from next_offset while the body is emitted (Windows leftover
    // pipeline_asm_emit_struct_lit_fields_elf_c, stack_slot_off -1). Count
    // max(value bytes, 8 per field) + 8 alignment so the frame covers it.
    // The emitter accepts a whole literal up to 16 MiB. Stopping the count
    // at 4096 left the temp past the frame: a 4112-byte return memset from
    // x29+4136 in a 4176-byte frame (SIGSEGV). PLATFORM: MACOS|ARM64.
    need = 0;
    unsafe {
      mod_p = pipeline_asm_emit_module_ref_c();
      if (mod_p != (0 as *u8)) {
        need = pipeline_expr_struct_lit_value_bytes(arena, mod_p, expr_ref);
      }
    }
    if (need < n * 8) {
      need = n * 8;
    }
    if (need < 8) {
      need = 8;
    }
    // st[7] == 2: this literal is a let or const init (or a STRUCT_LIT
    // field of one). pipeline_asm_emit_struct_let_init writes the bytes
    // into the local home and does not bump next_offset. Counting the
    // value here reserved a second copy: `let h = Holder { ... }` kept
    // a 2MB frame for a 1MB local. A return literal still has st[7] == 0
    // and still takes the temp. PLATFORM: SHARED.
    if (w1500_cs_st[7] != 2) {
      if (need <= 16777216) {
        need = ((need + 7) / 8) * 8 + 8;
        w1500_cs_st[5] = w1500_cs_st[5] + need;
      }
    }
    i = 0;
    while (i < n) {
      unsafe {
        arg_ref = pipeline_expr_struct_lit_init_ref(arena, expr_ref, i);
      }
      /* note743y.6.7: skip missing / self init_ref (cycle). PLATFORM: SHARED. */
      if (arg_ref <= 0 || arg_ref == expr_ref) {
        i = i + 1;
        continue;
      }
      // Hide the flag from a child that is not itself a STRUCT_LIT.
      // `Wrap { n: (Inner { ... }).n }` builds Inner in a real temp.
      // A nested STRUCT_LIT field stays on the parent home.
      // PLATFORM: SHARED.
      if (w1500_cs_st[7] == 2) {
        op = 0;
        if (arg_ref > 0) {
          unsafe {
            op = pipeline_expr_kind_ord_at(arena, arg_ref);
          }
        }
        if (op != 45) {
          w1500_cs_st[7] = 0;
          w1500_cs_expr(arena, arg_ref);
          w1500_cs_st[7] = 2;
        } else {
          w1500_cs_expr(arena, arg_ref);
        }
      } else {
        w1500_cs_expr(arena, arg_ref);
      }
      i = i + 1;
    }
    return;
  }
  unsafe {
    arg_ref = pipeline_expr_if_cond_ref_at(arena, expr_ref);
  }
  if (arg_ref > 0) {
    w1500_cs_expr(arena, arg_ref);
    unsafe {
      op = pipeline_expr_if_then_ref_at(arena, expr_ref);
    }
    w1500_cs_expr(arena, op);
    unsafe {
      op = pipeline_expr_if_else_ref_at(arena, expr_ref);
    }
    w1500_cs_expr(arena, op);
  }
}

/**
 * Walk one initializer. A direct CALL (kind 48) into a let or const
 * sets st[7] to 1 so the call reserves 16 bytes, not a second copy of
 * the return value. A direct STRUCT_LIT (kind 45) sets st[7] to 2 so
 * the literal is not counted as a value temp. The flag is cleared
 * before this function returns. The call walker clears 1 before
 * arguments. The literal walker clears 2 around a non-literal field.
 * @param arena *u8 — AST arena; null walks nothing
 * @param expr_ref i32 — initializer expression; <=0 walks nothing
 * PLATFORM: SHARED.
 */
function w1500_cs_expr_as_slot(arena: *u8, expr_ref: i32): void {
  let ko: i32 = 0;
  if (arena != (0 as *u8) && expr_ref > 0) {
    unsafe {
      ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    }
  }
  if (ko == 48) {
    w1500_cs_st[7] = 1;
  }
  if (ko == 45) {
    w1500_cs_st[7] = 2;
  }
  w1500_cs_expr(arena, expr_ref);
  w1500_cs_st[7] = 0;
}

/** One stmt_order entry. PLATFORM: SHARED. */
function w1500_cs_stmt(arena: *u8, cur: i32, sok: i32, soi: i32, depth: i32): void {
  let er: i32 = 0;
  let ch: i32 = 0;
  if (sok == 2) {
    unsafe {
      er = ast_pipeline_block_expr_stmt_ref(arena, cur, soi);
    }
    w1500_cs_expr(arena, er);
  } else if (sok == 1) {
    unsafe {
      er = ast_pipeline_block_let_init_ref(arena, cur, soi);
    }
    w1500_cs_expr_as_slot(arena, er);
  } else if (sok == 0) {
    unsafe {
      er = ast_pipeline_block_const_init_ref(arena, cur, soi);
    }
    w1500_cs_expr_as_slot(arena, er);
  } else if (sok == 5) {
    unsafe {
      er = ast_pipeline_block_if_cond_ref(arena, cur, soi);
    }
    w1500_cs_expr(arena, er);
    unsafe {
      ch = ast_pipeline_block_if_then_body_ref(arena, cur, soi);
    }
    if (ch > 0) {
      w1500_cs_block(arena, ch, depth - 1);
    }
    unsafe {
      ch = ast_pipeline_block_if_else_body_ref(arena, cur, soi);
    }
    if (ch > 0) {
      w1500_cs_block(arena, ch, depth - 1);
    }
  } else if (sok == 3) {
    unsafe {
      er = ast_ast_block_while_cond_ref(arena, cur, soi);
    }
    w1500_cs_expr(arena, er);
    unsafe {
      ch = pipeline_block_while_body_ref(arena, cur, soi);
    }
    if (ch > 0) {
      w1500_cs_block(arena, ch, depth - 1);
    }
  } else if (sok == 4) {
    unsafe {
      er = ast_ast_block_for_init_ref(arena, cur, soi);
    }
    w1500_cs_expr(arena, er);
    unsafe {
      er = ast_ast_block_for_cond_ref(arena, cur, soi);
    }
    w1500_cs_expr(arena, er);
    unsafe {
      er = ast_ast_block_for_step_ref(arena, cur, soi);
    }
    w1500_cs_expr(arena, er);
    unsafe {
      ch = pipeline_block_for_body_ref(arena, cur, soi);
    }
    if (ch > 0) {
      w1500_cs_block(arena, ch, depth - 1);
    }
  } else if (sok == 6) {
    unsafe {
      ch = pipeline_block_region_body_ref(arena, cur, soi);
    }
    if (ch > 0) {
      w1500_cs_block(arena, ch, depth - 1);
    }
  } else if (sok == 7) {
    let gt: i32 = 0;
    unsafe {
      gt = pipeline_block_labeled_is_goto(arena, cur, soi);
    }
    if (gt == 0) {
      unsafe {
        er = pipeline_block_labeled_return_expr_ref(arena, cur, soi);
      }
      if (er > 0) {
        w1500_cs_expr(arena, er);
      }
    }
  }
}

/** Legacy (no stmt_order) block walk. PLATFORM: SHARED. */
function w1500_cs_block_legacy(arena: *u8, cur: i32, depth: i32): void {
  let i: i32 = 0;
  let n: i32 = 0;
  let er: i32 = 0;
  let ch: i32 = 0;
  let gt: i32 = 0;
  unsafe {
    n = ast_ast_block_num_consts(arena, cur);
  }
  i = 0;
  while (i < n) {
    unsafe {
      er = ast_pipeline_block_const_init_ref(arena, cur, i);
    }
    w1500_cs_expr_as_slot(arena, er);
    i = i + 1;
  }
  unsafe {
    n = ast_ast_block_num_lets(arena, cur);
  }
  i = 0;
  while (i < n) {
    unsafe {
      er = ast_pipeline_block_let_init_ref(arena, cur, i);
    }
    w1500_cs_expr_as_slot(arena, er);
    i = i + 1;
  }
  unsafe {
    n = ast_ast_block_num_expr_stmts(arena, cur);
  }
  i = 0;
  while (i < n) {
    unsafe {
      er = ast_pipeline_block_expr_stmt_ref(arena, cur, i);
    }
    w1500_cs_expr(arena, er);
    i = i + 1;
  }
  unsafe {
    er = ast_ast_block_final_expr_ref(arena, cur);
  }
  if (er > 0) {
    w1500_cs_expr(arena, er);
  }
  unsafe {
    n = ast_ast_block_num_if_stmts(arena, cur);
  }
  i = 0;
  while (i < n) {
    w1500_cs_stmt(arena, cur, 5, i, depth);
    i = i + 1;
  }
  unsafe {
    n = ast_ast_block_num_loops(arena, cur);
  }
  i = 0;
  while (i < n) {
    w1500_cs_stmt(arena, cur, 3, i, depth);
    i = i + 1;
  }
  unsafe {
    n = ast_ast_block_num_for_loops(arena, cur);
  }
  i = 0;
  while (i < n) {
    w1500_cs_stmt(arena, cur, 4, i, depth);
    i = i + 1;
  }
  unsafe {
    n = ast_ast_block_num_regions(arena, cur);
  }
  i = 0;
  while (i < n) {
    unsafe {
      ch = pipeline_block_region_body_ref(arena, cur, i);
    }
    if (ch > 0) {
      w1500_cs_block(arena, ch, depth - 1);
    }
    i = i + 1;
  }
  unsafe {
    n = pipeline_block_num_labeled_stmts(arena, cur);
  }
  i = 0;
  while (i < n) {
    unsafe {
      gt = pipeline_block_labeled_is_goto(arena, cur, i);
    }
    if (gt == 0) {
      unsafe {
        er = pipeline_block_labeled_return_expr_ref(arena, cur, i);
      }
      if (er > 0) {
        w1500_cs_expr(arena, er);
      }
    }
    i = i + 1;
  }
}

/** Block walk: stmt_order path when present, else legacy. PLATFORM: SHARED. */
function w1500_cs_block(arena: *u8, cur: i32, depth: i32): void {
  let i: i32 = 0;
  let nso: i32 = 0;
  let sok: i32 = 0;
  let soi: i32 = 0;
  let fin: i32 = 0;
  if (arena == (0 as *u8) || cur <= 0 || depth <= 0) {
    return;
  }
  /* note743y.6.7: 32768 allowed stack blow before trip; imported Split_u8
   * nested anon cycles SEGV in w1500_cs_expr. Cap nest depth. PLATFORM: SHARED. */
  if (w1500_cs_st[1] > 256) {
    return;
  }
  unsafe {
    nso = ast_ast_block_num_stmt_order(arena, cur);
  }
  if (nso <= 0) {
    w1500_cs_block_legacy(arena, cur, depth);
    return;
  }
  i = 0;
  while (i < nso) {
    unsafe {
      sok = ast_ast_block_stmt_order_kind(arena, cur, i);
      soi = ast_ast_block_stmt_order_idx(arena, cur, i);
    }
    if (soi >= 0) {
      w1500_cs_stmt(arena, cur, sok, soi, depth);
    }
    i = i + 1;
  }
  unsafe {
    fin = ast_ast_block_final_expr_ref(arena, cur);
  }
  if (fin > 0) {
    w1500_cs_expr(arena, fin);
  }
}

/**
 * Sum permanent call-arg spill bytes for one function body.
 * @return bytes (0 for a leaf). PLATFORM: SHARED.
 */
#[no_mangle]
export function glue_asm_sum_block_call_spill_bytes(arena: *u8, block_ref: i32): i32 {
  let arm: i32 = 0;
  if (arena == (0 as *u8) || block_ref <= 0) {
    return 0;
  }
  w1500_cs_st[0] = 0;
  w1500_cs_st[1] = 0;
  w1500_cs_st[3] = 0 - 1;
  w1500_cs_st[4] = 0;
  w1500_cs_st[5] = 0;
  w1500_cs_st[6] = 0;
  w1500_cs_st[7] = 0;
  unsafe {
    arm = pipeline_asm_host_is_arm64_c();
  }
  if (arm == 0) {
    w1500_cs_st[2] = 1;
  } else {
    w1500_cs_st[2] = 0;
  }
  w1500_cs_block(arena, block_ref, 256);
  return w1500_cs_st[0];
}

/** Widest outgoing GP units from the last walk (-1 = no call). PLATFORM: SHARED. */
#[no_mangle]
export function glue_asm_last_call_max_gp_units_c(): i32 {
  return w1500_cs_st[3];
}

/** arm64 binop left-preserve frame homes from the last walk (w1503). PLATFORM: MACOS|ARM64. */
#[no_mangle]
export function glue_asm_last_binop_preserve_homes_c(): i32 {
  return w1500_cs_st[4];
}

/**
 * Rvalue temp bytes from the last walk.
 * STRUCT_LIT homes (w1509), ARRAY_LIT stack temps, arm64 wide
 * named-return temps, and arm64 address-of named-SIMD lane
 * temps, including a lane compare, a logical and, a logical
 * or, a logical not, and a ternary, share this sum.
 * The frame adder already reserves it on every host.
 * @return i32 - bytes; 0 when the last walk reserved none
 * PLATFORM: SHARED. MACOS|ARM64. LINUX x86_64. WINDOWS x86_64.
 */
#[no_mangle]
export function glue_asm_last_struct_lit_temp_bytes_c(): i32 {
  return w1500_cs_st[5];
}

/**
 * Last-walk st[6]. Arm64 sret CALL temps (w1521), Win64 by-ref copies
 * (w1521), and Linux SysV push-helper temps (w1587).
 * @return i32 — bytes; 0 when the last walk reserved none
 * PLATFORM: MACOS|ARM64 · WINDOWS x86_64 · LINUX x86_64.
 */
#[no_mangle]
export function glue_asm_last_sret_call_temp_bytes_c(): i32 {
  return w1500_cs_st[6];
}
