/* Source-faithful glue_emit_assign_rhs_* twins
 * (runtime_pipeline_abi_assign_thin.x / assign_rhsrax_arms_*_thin.x).
 *
 * s213 DIG: dig PE first-wins absolute ret0 stubs (3B xor+ret) at
 *   glue_emit_assign_rhs_elf_c / glue_emit_assign_load_lr_elf_c /
 *   glue_emit_assign_rhs_mod_elf_c (cluster ~0x14050554f). Callers of
 *   plain assign (ako==28) invoke glue_emit_assign_rhs_elf_c → stub
 *   returns 0 without emitting RHS → `i = i + 1` stores leftover rax
 *   (0) with no ADD. Real body lives as pipeline_glue_emit_assign_rhs_elf_c
 *   under a different name, so it never wins. Same class as s211/s212
 *   tipU first-wins (stub / pointer-as-value).
 *
 * Aside dig s213_assign_rhs: stub → jmp pipeline_glue → assign/while/
 * break probes emit ADD + loop jmps. Host-cc twins restore the named
 * symbols for tip LINK_WINNERS.
 *
 * docs-only .x overlays that tip-return-0 must not first-wins; do not idx8.
 * PLATFORM: SHARED host-cc first-wins.
 */
#include <stdint.h>

/* Plain assign RHS → value in rax (assign_thin.x authority). */
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx,
                                           int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_left_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_right_ref_at(void *arena, int32_t expr_ref);
extern int32_t glue_assign_lhs_f32_type_ref_elf_c(void *arena, void *ctx,
                                                 int32_t left_ref);
extern int32_t glue_emit_float_lit_to_rax_elf_c(void *arena, void *elf_ctx,
                                               int32_t expr_ref, int32_t ta,
                                               int32_t force_ty_ref,
                                               int32_t call_abi_widen_f64);
/* FIELD_ACCESS kind 44. Slice lhs (type kind 11) stays on the mega body. */
extern int32_t pipeline_asm_emit_var_field_access_elf_c(void *arena, void *elf_ctx,
                                                       int32_t expr_ref, void *ctx,
                                                       int32_t ta);
extern int32_t pipeline_expr_field_access_base_ref(void *arena, int32_t expr_ref);
extern int32_t glue_var_decl_type_ref_elf_c(void *arena, void *ctx,
                                           int32_t left_ref);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
/* Mega body after Darwin relink renames the egg symbol. PLATFORM: MACOS|DARWIN. */
extern int32_t glue_emit_assign_rhs_elf_c_mega(void *arena, void *elf_ctx,
                                              int32_t left_ref, int32_t right_ref,
                                              void *ctx, int32_t ta);

/* Compound load L/R (assign_rhsrax_arms_load_lr_thin.x). */
extern int32_t glue_try_binop_left_rax_right_rbx_elf_c(void *arena, void *elf_ctx,
                                                       int32_t left_ref,
                                                       int32_t right_ref,
                                                       void *ctx, int32_t ta);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rbx_arch(void *elf_ctx, int32_t ta);

/* Compound %= arm (assign_rhsrax_arms_mod_thin.x). */
extern int32_t pipeline_asm_emit_divisor_zero_check_rbx_elf_c(void *elf_ctx,
                                                             void *ctx,
                                                             int32_t ta);
extern int32_t backend_enc_rem_mod_arch(void *elf_ctx, int32_t ta);

/**
 * Emit assign RHS into rax.
 * Scalar FIELD (`c = p.a`, `c = res.value`) loads through field_cap.
 * A local `i = i + 1` or `sum = sum + (arr[i] as i32)` goes through
 * pipeline_asm_emit_expr_elf_c. Mega's generic tail does not call that
 * emitter, so those assigns used to store leftover x0. An EXPR_ADD
 * assigned to a VAR uses emit_expr when the add's left is not a FIELD,
 * including `s = s + add_pair(p)` and `s = s + p.a + p.b`. Mega stored
 * the struct's low word for those. `h64 = s.seed + XXH64_PRIME5()` is
 * FIELD + CALL: emit_expr aborts the module (CG002) and mega already
 * emits it, so that shape stays on mega.
 * A FIELD lhs of EXPR_BITAND (`p.a = i & 1`) also uses emit_expr.
 * Mega stored the previous x0, so the loop returned 1.
 * An INDEX dest of EXPR_ADD (`arr[i] = a + b`) uses the same emit_expr
 * path when the add's left is not a FIELD. Mega left x0 as the right
 * var, so the element stored b. FIELD + CALL stays on mega.
 * The same leftover hits a VAR assign of SUB, MUL, or BITOR.
 * `rem = src_len - si`, `out_len = (src_len / 4) * 3`, and
 * `v = (a << 16) | (b << 8) | c` stored the previous x0.
 * A lone shift or bitwise does the same: after `if (rem == 1)` the
 * cset (1) is still in x0, so `v = (src[si] as u32) << 16` stores 1
 * and base64 of 97 encodes as 'A'. SHL=9, SHR=10, BITAND=11, BITXOR=13.
 * A plain `v = v / 10` is the same leftover: mega keeps the old x0, so
 * the digit loop runs to the cap. Compound /= and %= stay on their
 * arms. DIV=7 and MOD=8 of a plain assign use emit_expr.
 * emit_expr of those shapes is the value. A binop whose left is
 * FIELD stays on mega when the dest is a VAR (`h64 = s.seed + CALL`).
 * A FIELD dest of ADD, SUB, MUL, or BITOR is the other leftover.
 * Mega stores the previous x0: `s.length = s.length + 1` stores the
 * char just written (104), `s.length = n + 1` stores n, and the same
 * for `-` and `*`. `return s.length + 1` is already 4 via emit_expr,
 * so the FIELD dest uses that emitter unless either operand is CALL.
 * field_cap returns -99 when the base is not a VAR. An INDEX base
 * (`out[0].size = st[0].st_size`, `out.a = st[0].a`) is already a load
 * in emit_expr; mega returns -1 and the assign is CG002. A nested
 * FIELD base (`out_lex.pos = res.next_lex.pos`) is the same -99.
 * On Darwin the mega body calls the s295 loser emit_expr, which
 * returns -1, so parser.x CG002s in lexer_copy_from_parse_expr_result_into.
 * emit_expr loads the nested field. CALL and METHOD bases stay on mega.
 * @return 0 ok; -1 failure
 * PLATFORM: SHARED host-cc. Darwin relink renames the egg to _mega.
 */
int32_t glue_emit_assign_rhs_elf_c(void *arena, void *elf_ctx, int32_t left_ref,
                                   int32_t right_ref, void *ctx, int32_t ta) {
  int32_t rko;
  int32_t lko;
  int32_t decl_ty;
  int32_t decl_k;
  int32_t vr;
  int32_t add_l;
  int32_t add_lk;
  int32_t add_r;
  int32_t add_rk;
  if (arena == 0 || right_ref <= 0) {
    return -1;
  }
  rko = pipeline_expr_kind_ord_at(arena, right_ref);
  /* FIELD_ACCESS kind_ord == 44. TYPE_SLICE == 11. */
  if (rko == 44) {
    decl_ty = glue_var_decl_type_ref_elf_c(arena, ctx, left_ref);
    decl_k = 0;
    if (decl_ty > 0) {
      decl_k = pipeline_type_kind_ord_at(arena, decl_ty);
    }
    if (decl_k != 11) {
      vr = pipeline_asm_emit_var_field_access_elf_c(arena, elf_ctx, right_ref,
                                                   ctx, ta);
      if (vr != -99) {
        return vr;
      }
      /* EXPR_INDEX = 47. FIELD_ACCESS = 44. VAR-only field_cap
       * returns -99 for both. emit_expr loads p[0].field and the
       * nested base in out.pos = res.next_lex.pos. Mega's Darwin
       * body calls the s295 loser emit_expr and returns -1.
       * PLATFORM: SHARED. */
      {
        int32_t base_ref;
        int32_t bk;
        base_ref = pipeline_expr_field_access_base_ref(arena, right_ref);
        bk = 0;
        if (base_ref > 0) {
          bk = pipeline_expr_kind_ord_at(arena, base_ref);
        }
        if (bk == 47 || bk == 44) {
          return pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx,
                                             ta);
        }
      }
    }
  }
  /* EXPR_ADD=4, EXPR_SUB=5, EXPR_MUL=6, EXPR_DIV=7, EXPR_MOD=8,
   * EXPR_SHL=9, EXPR_SHR=10, EXPR_BITAND=11, EXPR_BITOR=12,
   * EXPR_BITXOR=13.
   * EXPR_VAR=3, EXPR_INDEX=47, FIELD_ACCESS=44.
   * A lone SHL/SHR/BITAND/BITXOR on a VAR stored the previous x0
   * (the compare cset). Plain DIV/MOD (`v = v / 10`) did the same.
   * Compound /= and %= are not this RHS kind.
   * PLATFORM: SHARED. */
  if (rko == 4 || rko == 5 || rko == 6 || rko == 7 || rko == 8 || rko == 9
      || rko == 10 || rko == 11 || rko == 12 || rko == 13) {
    lko = pipeline_expr_kind_ord_at(arena, left_ref);
    /* VAR or INDEX dest. FIELD + expr stays on mega: emit_expr CG002s
     * on `h64 = s.seed + XXH64_PRIME5()`. `s = s + p.a` has a VAR on
     * the add's left; `arr[i] = a + b` is INDEX and mega stored b.
     * SUB, MUL, and BITOR use the same gate. PLATFORM: SHARED. */
    if (lko == 3 || lko == 47) {
      add_l = pipeline_expr_binop_left_ref_at(arena, right_ref);
      add_lk = 0;
      if (add_l > 0) {
        add_lk = pipeline_expr_kind_ord_at(arena, add_l);
      }
      if (add_lk != 44) {
        return pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta);
      }
    }
    /* FIELD dest (kind 44). Mega emits no ADD/SUB/MUL/BITOR and the
     * store keeps the previous x0. emit_expr already computes
     * `s.length + 1`. CALL on either side stays on mega (CG002 on
     * FIELD+CALL). PLATFORM: SHARED. */
    if (lko == 44) {
      add_l = pipeline_expr_binop_left_ref_at(arena, right_ref);
      add_lk = 0;
      if (add_l > 0) {
        add_lk = pipeline_expr_kind_ord_at(arena, add_l);
      }
      add_r = pipeline_expr_binop_right_ref_at(arena, right_ref);
      add_rk = 0;
      if (add_r > 0) {
        add_rk = pipeline_expr_kind_ord_at(arena, add_r);
      }
      if (add_lk != 48 && add_rk != 48) {
        return pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta);
      }
    }
  }
  /* EXPR_BITAND = 11. FIELD lhs. Mega leaves the previous x0.
   * PLATFORM: SHARED. */
  lko = pipeline_expr_kind_ord_at(arena, left_ref);
  if (lko == 44 && rko == 11) {
    return pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta);
  }
  return glue_emit_assign_rhs_elf_c_mega(arena, elf_ctx, left_ref, right_ref,
                                        ctx, ta);
}

/**
 * Load LHS→rax and RHS→rbx for compound assign.
 * @return 0 ok; -1 fail
 */
int32_t glue_emit_assign_load_lr_elf_c(void *arena, void *elf_ctx,
                                      int32_t left_ref, int32_t right_ref,
                                      void *ctx, int32_t ta) {
  int32_t vr;
  if (arena == 0 || elf_ctx == 0 || ctx == 0) {
    return -1;
  }
  vr = glue_try_binop_left_rax_right_rbx_elf_c(arena, elf_ctx, left_ref,
                                               right_ref, ctx, ta);
  if (vr == -1) {
    return -1;
  }
  if (vr != -2) {
    return 0;
  }
  if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, left_ref, ctx, ta) != 0) {
    return -1;
  }
  if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
    return -1;
  }
  if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, right_ref, ctx, ta) != 0) {
    return -1;
  }
  if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
    return -1;
  }
  return 0;
}

/**
 * Compound %= arm — zero-check then rem/mod.
 * @return 0 ok; -1 fail
 */
int32_t glue_emit_assign_rhs_mod_elf_c(void *arena, void *elf_ctx,
                                      int32_t assign_expr_ref, int32_t left_ref,
                                      int32_t right_ref, void *ctx,
                                      int32_t ta) {
  (void)arena;
  (void)assign_expr_ref;
  (void)left_ref;
  (void)right_ref;
  if (elf_ctx == 0 || ctx == 0) {
    return -1;
  }
  if (pipeline_asm_emit_divisor_zero_check_rbx_elf_c(elf_ctx, ctx, ta) != 0) {
    return -1;
  }
  return backend_enc_rem_mod_arch(elf_ctx, ta);
}
