/*
 * Host-gcc twin of glue_block_body_emit_let_init (w1010).
 * Root: tip PE stack u8[256] vn smashes when host-gcc body_sync calls tip
 *   emit_let_init (f32_f64 L2 regresses to CG002 code_len=17). BSS vn +
 *   plain if/else (no GNU statement-expressions — MinGW mishandled them).
 * Semantics mirror runtime_pipeline_abi.x glue_block_body_emit_let_init.
 * f32 store: inline mov [rbp],eax — tip store_eax returns -1 after
 *   host-gcc→tip float-lit on PE (observed code_len=17).
 * PLATFORM: WINDOWS — first-wins + win_patch jmp leftover W→T.
 */
#include <stdint.h>
#include <string.h>

static uint8_t g_w1010_emit_let_vn[256];
/* Prefer-M2 SoftCap A2 (10.84): bump-alloc distinct homes without idx gate. */
static int32_t g_p1084_softcap_home_bump;

extern int32_t pipeline_elf_ctx_append_bytes(uint8_t *elf_ctx, uint8_t *bytes, int32_t len);

/**
 * Encode mov [rbp+disp], eax (x86_64). Bypasses tip store_eax which
 * returns -1 after host-gcc float-lit emit on PE (code_len=17).
 * Same bytes as backend_enc_dispatch store_eax short/disp32 forms.
 * PLATFORM: WINDOWS.
 */
static int32_t w1010_store_eax_rbp(uint8_t *elf_ctx, int32_t offset) {
  int32_t disp;
  uint32_t u;
  uint8_t b[6];
  if (elf_ctx == 0) {
    return -1;
  }
  disp = 0 - offset;
  u = (uint32_t)disp;
  if (disp >= (0 - 128) && disp <= (0 - 1)) {
    b[0] = 137;
    b[1] = 69;
    b[2] = (uint8_t)(u & 255u);
    return pipeline_elf_ctx_append_bytes(elf_ctx, b, 3);
  }
  b[0] = 137;
  b[1] = 133;
  b[2] = (uint8_t)(u & 255u);
  b[3] = (uint8_t)((u / 256u) & 255u);
  b[4] = (uint8_t)((u / 65536u) & 255u);
  b[5] = (uint8_t)((u / 16777216u) & 255u);
  return pipeline_elf_ctx_append_bytes(elf_ctx, b, 6);
}

extern int32_t backend_asm_ctx_slot_offset(uint8_t *ctx, int32_t slot_idx);
extern int32_t asm_ctx_local_set_offset_by_name(uint8_t *ctx, uint8_t *name, int32_t name_len, int32_t offset);
extern int32_t asm_ctx_local_find_offset(uint8_t *ctx, uint8_t *name, int32_t name_len);
extern int32_t asm_ctx_local_find_offset_scoped(uint8_t *ctx, uint8_t *arena, uint8_t *name, int32_t name_len);
extern int32_t glue_lazy_append_block_let_local(uint8_t *arena, uint8_t *ctx, int32_t block_ref, int32_t let_idx, uint8_t *name, int32_t name_len);
extern int32_t backend_enc_store_eax_to_rbp_arch(uint8_t *elf_ctx, int32_t offset, int32_t ta);
extern int32_t backend_enc_store_rax_to_rbp_arch(uint8_t *elf_ctx, int32_t offset, int32_t ta);
extern int32_t glue_array_temp_bytes_for_let_init(uint8_t *arena, int32_t let_type_ref, int32_t init_ref);
extern void glue_binop_var_slot_cache_kill_def_at_slot(int32_t off);
extern int32_t glue_block_let_is_fixed_array_type(uint8_t *arena, int32_t block_ref, int32_t let_idx);
extern int32_t glue_block_let_is_simd_vector_type(uint8_t *arena, int32_t block_ref, int32_t let_idx);
extern int32_t glue_emit_array_let_empty_init(uint8_t *arena, uint8_t *elf_ctx, uint8_t *ctx, int32_t ta,
                                             int32_t stack_slot_off);
extern int32_t glue_emit_fixed_array_type_let_init_elf_c(uint8_t *arena, uint8_t *elf_ctx, int32_t init_ref,
                                                        uint8_t *ctx, int32_t ta, int32_t type_ref,
                                                        int32_t stack_slot_off);
extern int32_t glue_emit_float_lit_to_rax_elf_c(uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, int32_t ta,
                                               int32_t force_ty_ref, int32_t call_abi_widen_f64);
extern uint8_t *glue_emit_module_from_ctx(uint8_t *ctx);
extern int32_t glue_emit_slice_from_array_let_init_elf_c(uint8_t *arena, uint8_t *elf_ctx, int32_t block_ref,
                                                        int32_t let_idx, int32_t init_ref, int32_t let_type_ref,
                                                        uint8_t *ctx, int32_t ta, int32_t slice_slot_off);
extern int32_t glue_emit_struct_type_let_init_elf_c(uint8_t *arena, uint8_t *elf_ctx, int32_t init_ref,
                                                    uint8_t *ctx, int32_t ta, int32_t let_ty_ref,
                                                    int32_t stack_slot_off);
extern int32_t glue_emit_vector_type_let_init_elf_c(uint8_t *arena, uint8_t *elf_ctx, int32_t init_ref,
                                                    uint8_t *ctx, int32_t ta, int32_t stack_slot_off,
                                                    int32_t type_ref);
extern int32_t glue_float_promote_src_ty_ref_c(uint8_t *arena, int32_t expr_ref);
extern void glue_index_assign_addr_cache_clear(void);
extern int32_t glue_init_is_empty_array_lit(uint8_t *arena, int32_t init_ref);
extern void glue_live_fwd_forward_after_def(uint8_t *arena, uint8_t *ctx, int32_t def_off, int32_t gen_expr);
extern int32_t glue_maybe_demote_f64_to_f32_eax_elf_c(uint8_t *arena, uint8_t *elf_ctx, uint8_t *ctx,
                                                     int32_t dest_ty_ref, int32_t src_expr_ref, int32_t ta);
extern int32_t glue_maybe_promote_f32_to_f64_rax_elf_c(uint8_t *arena, uint8_t *elf_ctx, int32_t dest_ty_ref,
                                                      int32_t src_ty_ref, int32_t ta);
extern int32_t glue_store_retval_pair_to_rbp_elf_c(uint8_t *m, uint8_t *arena, uint8_t *elf_ctx, int32_t ty_ref,
                                                  int32_t slot_off, int32_t ta, int32_t init_ref, uint8_t *ctx);
extern int32_t glue_try_block_let_index_init_from_assign_cache_elf_c(uint8_t *arena, uint8_t *elf_ctx,
                                                                    uint8_t *ctx, int32_t init_ref, int32_t ta);
extern void pipeline_asm_bump_next_offset_after_let_init(uint8_t *arena, int32_t block_ref, int32_t let_idx,
                                                        int32_t init_ref, uint8_t *ctx);
extern int32_t pipeline_asm_emit_expr_elf_rec(uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx,
                                              int32_t ta);
extern int32_t pipeline_asm_try_emit_dyn_coerce_let(uint8_t *arena, uint8_t *elf_ctx, int32_t block_ref,
                                                    int32_t idx, int32_t init_ref, int32_t slot_off, uint8_t *ctx,
                                                    int32_t ta);
extern int32_t pipeline_block_let_type_ref(uint8_t *arena, int32_t block_ref, int32_t let_idx);
extern int32_t pipeline_block_resolve_var_type_ref(uint8_t *arena, int32_t block_ref, uint8_t *vname, int32_t vlen);
extern int32_t pipeline_expr_kind_ord_at(uint8_t *arena, int32_t expr_ref);
extern void pipeline_expr_var_name_into(uint8_t *arena, int32_t expr_ref, uint8_t *out64);
extern int32_t pipeline_expr_var_name_len(uint8_t *arena, int32_t expr_ref);
extern int32_t pipeline_type_kind_ord_at(uint8_t *arena, int32_t ref);
extern int32_t glue_type_size_simple(uint8_t *m, uint8_t *a, int32_t ty_ref, int32_t depth);
extern int32_t glue_type_named_layout_size_any_module_elf_c(uint8_t *arena, int32_t ty_ref);
extern int32_t glue_copy_large_struct_from_rax_ptr_elf_c(uint8_t *elf_ctx, int32_t slot_off, int32_t sz, int32_t ta);

/**
 * Emit one block-let initializer into ELF (float-lit fast path + f32 store).
 * @return 0 ok; -1 fail
 * PLATFORM: WINDOWS — host-gcc twin; BSS vn avoids tip stack smash.
 */
int32_t glue_block_body_emit_let_init(uint8_t *arena, uint8_t *elf_ctx, int32_t block_ref, int32_t idx,
                                      int32_t init_ref, int32_t slot, uint8_t *ctx, int32_t ta, uint8_t *lnb,
                                      int32_t llen) {
  int32_t tref_empty = 0;
  int32_t slice_st = 0;
  int32_t arr_st = 0;
  int32_t vst = 0;
  int32_t st = 0;
  int32_t ix_init = 0;
  int32_t let_ty = 0;
  int32_t init_ko = 0;
  int32_t let_ty2 = 0;
  int32_t src_ty = 0;
  int32_t vl = 0;
  int32_t bt = 0;
  int32_t vtype_ref = 0;
  int32_t rc = 0;
  int32_t slot_off = 0;
  int32_t init_f32_lit = 0;
  int32_t name_hit = 0;
  slot_off = backend_asm_ctx_slot_offset(ctx, slot);
  /* Prefer-M2: name-find when llen>0 (SoftCap index may be torn).
   * Whole-table end scan returns the last sibling with this name. Two
   * `let b` in successive while bodies then store the first initializer
   * into the second slot, and scoped loads still read the first slot.
   * Scoped lookup starts at the block being emitted and stops on a hit.
   * If that misses, lazy-append the block-let local and re-find.
   * PLATFORM: SHARED — sibling lets, not an outer-shadow override. */
  if (llen > 0 && lnb != 0) {
    int32_t found = asm_ctx_local_find_offset_scoped(ctx, arena, lnb, llen);
    if (found < 0) {
      int32_t ap = glue_lazy_append_block_let_local(arena, ctx, block_ref, idx, lnb, llen);
      if (ap == 0) {
        found = asm_ctx_local_find_offset_scoped(ctx, arena, lnb, llen);
      }
    }
    if (found >= 0) {
      slot_off = found;
      name_hit = 1;
    }
  }
  /* Prefer-M2 SoftCap A2 (10.84): bump-alloc distinct homes WITHOUT idx!=0.
   * Dig SoftCap Prefer scalar lets keep idx/edi=0; BSS counter yields
   * 24,32,40... for clamp18 or a missed name whose |off|>4096.
   * A name-table hit above 4096 is a real x86_64 high-end slot (cur+sz).
   * u8[4096] after a 32-byte local lands at 4144. Remapping that hit onto
   * an 8-byte home at 24 makes &buf[0] lea -0x18(%rbp) and the store
   * smashes the saved return. x86 disp32 encodes 4144. Remap only a
   * missed name (or ta == 1, where arm64 imm12 cannot encode the offset).
   * A name-table hit of 24 is a real x86 home (rbp-0x18). Remapping it
   * after an earlier function left the bump nonzero stores this let on
   * the next local (fmt-wrap wrap_cases 6!=16). PLATFORM: WINDOWS host-cc.
   */
  {
    int32_t abs_off = slot_off;
    int32_t need_home = 0;
    if (abs_off < 0) {
      abs_off = 0 - abs_off;
    }
    if (abs_off > 4096 && (ta == 1 || name_hit == 0)) {
      need_home = 1;
    }
    if (slot_off == 24 && name_hit == 0) {
      need_home = 1;
    }
    if (need_home != 0) {
      slot_off = 24 + (g_p1084_softcap_home_bump * 8);
      g_p1084_softcap_home_bump = g_p1084_softcap_home_bump + 1;
      if (llen > 0 && lnb != NULL) {
        (void)asm_ctx_local_set_offset_by_name(ctx, lnb, llen, slot_off);
      }
    }
  }
  rc = pipeline_asm_try_emit_dyn_coerce_let(arena, elf_ctx, block_ref, idx, init_ref, slot_off, ctx, ta);
  if (rc == 1) {
    return 0;
  }
  if (rc < 0) {
    return -1;
  }

  if (glue_init_is_empty_array_lit(arena, init_ref) != 0) {
    tref_empty = pipeline_block_let_type_ref(arena, block_ref, idx);
    slice_st = glue_emit_slice_from_array_let_init_elf_c(arena, elf_ctx, block_ref, idx, init_ref, tref_empty,
                                                         ctx, ta, slot_off);
    if (slice_st == 1) {
      return 0;
    }
    if (slice_st < 0) {
      return -1;
    }
    if (glue_block_let_is_fixed_array_type(arena, block_ref, idx) != 0) {
      /* w2060: empty [] on fixed T[N] → zero-fill (glue_emit_fixed_array). */
      arr_st = glue_emit_fixed_array_type_let_init_elf_c(arena, elf_ctx, init_ref, ctx, ta,
                                                        tref_empty, slot_off);
      if (arr_st == 0) {
        return 0;
      }
      return -1;
    }
    if (glue_array_temp_bytes_for_let_init(arena, tref_empty, 0) > 0) {
      rc = glue_emit_array_let_empty_init(arena, elf_ctx, ctx, ta, slot_off);
      if (rc != 0) {
        return -1;
      }
      pipeline_asm_bump_next_offset_after_let_init(arena, block_ref, idx, 0, ctx);
    }
    return 0;
  }

  if (glue_block_let_is_fixed_array_type(arena, block_ref, idx) != 0) {
    arr_st = glue_emit_fixed_array_type_let_init_elf_c(arena, elf_ctx, init_ref, ctx, ta,
                                                      pipeline_block_let_type_ref(arena, block_ref, idx),
                                                      slot_off);
    if (arr_st == 0) {
      return 0;
    }
    return -1;
  }

  if (glue_block_let_is_simd_vector_type(arena, block_ref, idx) != 0) {
    vtype_ref = pipeline_block_let_type_ref(arena, block_ref, idx);
    vst = glue_emit_vector_type_let_init_elf_c(arena, elf_ctx, init_ref, ctx, ta, slot_off, vtype_ref);
    if (vst == 0) {
      return 0;
    }
    if (vst == -1) {
      return -1;
    }
    glue_index_assign_addr_cache_clear();
    rc = glue_emit_struct_type_let_init_elf_c(arena, elf_ctx, init_ref, ctx, ta, vtype_ref, slot_off);
    if (rc == 0) {
      return 0;
    }
    if (rc == -1) {
      return -1;
    }
    rc = pipeline_asm_emit_expr_elf_rec(arena, elf_ctx, init_ref, ctx, ta);
    if (rc != 0) {
      return -1;
    }
    rc = glue_store_retval_pair_to_rbp_elf_c(glue_emit_module_from_ctx(ctx), arena, elf_ctx, vtype_ref,
                                            slot_off, ta, init_ref, ctx);
    if (rc != 0) {
      return -1;
    }
    return 0;
  }

  slice_st = glue_emit_slice_from_array_let_init_elf_c(arena, elf_ctx, block_ref, idx, init_ref,
                                                       pipeline_block_let_type_ref(arena, block_ref, idx), ctx,
                                                       ta, slot_off);
  if (slice_st == 1) {
    return 0;
  }
  if (slice_st < 0) {
    return -1;
  }

  st = glue_emit_struct_type_let_init_elf_c(arena, elf_ctx, init_ref, ctx, ta,
                                           pipeline_block_let_type_ref(arena, block_ref, idx), slot_off);
  if (st == 0) {
    return 0;
  }
  if (st == -1) {
    return -1;
  }

  init_ko = pipeline_expr_kind_ord_at(arena, init_ref);
  /* ARRAY_LIT = 46 */
  if (init_ko == 46) {
    glue_index_assign_addr_cache_clear();
    rc = pipeline_asm_emit_expr_elf_rec(arena, elf_ctx, init_ref, ctx, ta);
    if (rc != 0) {
      return -1;
    }
    rc = backend_enc_store_rax_to_rbp_arch(elf_ctx, slot_off, ta);
    if (rc != 0) {
      return -1;
    }
    pipeline_asm_bump_next_offset_after_let_init(arena, block_ref, idx, init_ref, ctx);
    return 0;
  }

  ix_init = glue_try_block_let_index_init_from_assign_cache_elf_c(arena, elf_ctx, ctx, init_ref, ta);
  if (ix_init < 0) {
    return -1;
  }
  if (ix_init == 0) {
    glue_index_assign_addr_cache_clear();
    let_ty = pipeline_block_let_type_ref(arena, block_ref, idx);
    init_ko = pipeline_expr_kind_ord_at(arena, init_ref);
    /* GLUE_TYPE_KIND_F32_ORD = 14; EXPR_LIT = 1 */
    if (let_ty > 0 && pipeline_type_kind_ord_at(arena, let_ty) == 14 && init_ko == 1) {
      init_f32_lit = 1;
      rc = glue_emit_float_lit_to_rax_elf_c(arena, elf_ctx, init_ref, ta, let_ty, 0);
    } else {
      rc = pipeline_asm_emit_expr_elf_rec(arena, elf_ctx, init_ref, ctx, ta);
    }
    if (rc != 0) {
      return -1;
    }
  }

  let_ty2 = pipeline_block_let_type_ref(arena, block_ref, idx);
  if (let_ty2 > 0) {
    if (pipeline_type_kind_ord_at(arena, let_ty2) == 14) {
      if (ix_init == 0 && init_f32_lit == 0) {
        rc = glue_maybe_demote_f64_to_f32_eax_elf_c(arena, elf_ctx, ctx, let_ty2, init_ref, ta);
        if (rc != 0) {
          return -1;
        }
      }
      /* PE: tip store_eax fails after host-gcc float lit; inline encode. */
      rc = w1010_store_eax_rbp(elf_ctx, slot_off);
      (void)ta;
      if (rc != 0) {
        return -1;
      }
      glue_binop_var_slot_cache_kill_def_at_slot(slot_off);
      glue_live_fwd_forward_after_def(arena, ctx, slot_off, init_ref);
      return 0;
    }
  }

  src_ty = glue_float_promote_src_ty_ref_c(arena, init_ref);
  if (pipeline_expr_kind_ord_at(arena, init_ref) == 3) {
    vl = pipeline_expr_var_name_len(arena, init_ref);
    if (vl > 0 && vl <= 63) {
      pipeline_expr_var_name_into(arena, init_ref, &g_w1010_emit_let_vn[0]);
      bt = pipeline_block_resolve_var_type_ref(arena, block_ref, &g_w1010_emit_let_vn[0], vl);
      if (bt > 0) {
        src_ty = bt;
      }
    }
  }
  rc = glue_maybe_promote_f32_to_f64_rax_elf_c(arena, elf_ctx, let_ty2, src_ty, ta);
  if (rc != 0) {
    return -1;
  }
  /* w1509 (终局待办 10.32): a >16B STRUCT_LIT (45) leaves the address of its
   * frame temp in rax (pipeline_asm_emit_struct_lit_fields_elf_c, lea). The
   * PE twin of glue_store_retval_pair_to_rbp_elf_c only copies >16B for
   * CALL/METHOD/INDEX, so `let p: P = P { .. }` (24B) stored the pointer and
   * p.x read the pointer slot + 8. Copy the payload like the
   * runtime_pipeline_abi.x authority does. PLATFORM: WINDOWS. */
  if (let_ty2 > 0 && pipeline_expr_kind_ord_at(arena, init_ref) == 45) {
    int32_t big_sz = glue_type_size_simple(glue_emit_module_from_ctx(ctx), arena, let_ty2, 0);
    int32_t named_sz = glue_type_named_layout_size_any_module_elf_c(arena, let_ty2);
    if (named_sz > big_sz) {
      big_sz = named_sz;
    }
    if (big_sz > 16) {
      rc = glue_copy_large_struct_from_rax_ptr_elf_c(elf_ctx, slot_off, big_sz, ta);
      if (rc != 0) {
        return -1;
      }
      glue_binop_var_slot_cache_kill_def_at_slot(slot_off);
      glue_live_fwd_forward_after_def(arena, ctx, slot_off, init_ref);
      return 0;
    }
  }
  rc = glue_store_retval_pair_to_rbp_elf_c(glue_emit_module_from_ctx(ctx), arena, elf_ctx, let_ty2, slot_off, ta,
                                          init_ref, ctx);
  if (rc != 0) {
    return -1;
  }
  glue_binop_var_slot_cache_kill_def_at_slot(slot_off);
  glue_live_fwd_forward_after_def(arena, ctx, slot_off, init_ref);
  return 0;
}
