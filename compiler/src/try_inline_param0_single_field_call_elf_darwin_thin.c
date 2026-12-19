/*
 * Host-gcc first-wins twin of try_inline_param0_single_field_call_elf.
 *
 * DIG s404 (PLATFORM: MACOS|DARWIN):
 * The product body drops both arms of
 * `if (ko == 49) arg_ref = method base else arg_ref = call arg`.
 * arg_ref stays 0, then `arg_ref <= 0` returns -1 and the call is CG002.
 * Fold already returned 1. Authority is backend_try_inline_dispatch.x.
 * Do not edit the .x. Do not retwin s395-s403.
 */
#include <stdint.h>
#include <string.h>

extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_method_call_num_args_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_call_num_args_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_method_call_base_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_call_arg_ref(void *arena, int32_t expr_ref, int32_t i);
extern int32_t pipeline_expr_resolved_type_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t glue_call_lookup_callee_mod_fi_arena(void *arena, int32_t call_ref, void *ctx,
                                                   uint8_t *out_ca, uint8_t *out_cm,
                                                   int32_t *out_fi);
extern uint8_t *g02f_load_ptr_at(uint8_t *p, int32_t off);
extern uint8_t *glue_asm_ctx_module_ref_c(void *asm_ctx);
extern int32_t backend_fold_func_returns_param0_single_field(void *arena, void *mod, int32_t fi);
extern int32_t glue_try_fold_func_return_operand_ref(void *arena, void *mod, int32_t fi);
extern int32_t pipeline_expr_field_access_layout_offset(void *arena, void *mod, int32_t fa);
extern int32_t pipeline_module_func_return_type_at(void *mod, int32_t fi);
extern int32_t pipeline_type_array_size_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_elem_ref_at(void *arena, int32_t type_ref);
extern int32_t glue_type_named_layout_size_any_module_elf_c(void *arena, int32_t ty_ref);
extern int32_t glue_array_lit_force_esz_from_elem_type_c(void *arena, int32_t et);
extern int32_t glue_inner_call_arg_for_field_access(void *arena, void *ctx, int32_t inner_call_ref,
                                                   int32_t outer_field_ref, int32_t *out_arg_ref);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf, int32_t er, void *ctx,
                                           int32_t ta);
extern int32_t pipeline_expr_var_name_len(void *arena, int32_t expr_ref);
extern void pipeline_expr_var_name_into(void *arena, int32_t expr_ref, uint8_t *out);
extern int32_t glue_try_inline_local_slot_off(void *ctx, void *arena, uint8_t *name, int32_t nlen);
extern int32_t glue_enc_local_slot_ptr_or_addr(void *arena, void *elf, int32_t arg_ref,
                                              int32_t slot_off, int32_t ta, void *asm_ctx);
extern int32_t backend_enc_add_imm_to_rax_arch(void *elf, int32_t imm, int32_t ta);
extern int32_t backend_enc_load_zext8_from_rax_arch(void *elf, int32_t ta);
extern int32_t backend_enc_load_64_from_rax_arch(void *elf, int32_t ta);
extern int32_t backend_enc_load_32_from_rax_arch(void *elf, int32_t ta);

/**
 * Inline `fieldparam(p)` when the callee is `return param0.field`.
 *
 * @param arena ASTArena*; null returns 0
 * @param elf_ctx emit context; null returns 0
 * @param expr_ref CALL(48) or METHOD_CALL(49); other kinds return 0
 * @param ctx AsmFuncCtx; null returns 0
 * @param ta target arch (1 arm64, 2 riscv, else x86_64)
 * @return 1 when the field load was emitted, 0 when the real call should
 *         run, -1 on an encode failure (CG002)
 * PLATFORM: MACOS|DARWIN host-cc. SHARED contract vs
 * backend_try_inline_dispatch.x try_inline_param0_single_field_call_elf.
 */
int32_t try_inline_param0_single_field_call_elf(uint8_t *arena, uint8_t *elf_ctx,
                                               int32_t expr_ref, uint8_t *ctx, int32_t ta) {
  int32_t ko;
  int32_t recv_ref_guard;
  uint8_t ca_slot[8];
  uint8_t cm_slot[8];
  int32_t fi;
  uint8_t *callee_arena;
  uint8_t *callee_mod;
  uint8_t *caller_mod;
  int32_t ret_ref;
  int32_t off;
  int32_t ret_ty;
  int32_t arg_ref;
  int32_t ako;
  int32_t vlen;
  uint8_t vname[256];
  int32_t slot_off;
  int32_t load_ty;
  int32_t load_k;

  if (arena == 0) {
    return 0;
  }
  if (elf_ctx == 0) {
    return 0;
  }
  if (ctx == 0) {
    return 0;
  }
  if (expr_ref <= 0) {
    return 0;
  }
  ko = pipeline_expr_kind_ord_at(arena, expr_ref);
  /* CALL=48 METHOD_CALL=49. */
  if (ko != 48 && ko != 49) {
    return 0;
  }
  if (ko == 49) {
    if (pipeline_expr_method_call_num_args_at(arena, expr_ref) != 0) {
      return 0;
    }
  } else {
    if (pipeline_expr_call_num_args_at(arena, expr_ref) != 1) {
      return 0;
    }
  }
  /* TYPE_DYN=17 must not be inlined as a struct field load. */
  recv_ref_guard = 0;
  if (ko == 49) {
    recv_ref_guard = pipeline_expr_method_call_base_ref_at(arena, expr_ref);
  } else {
    recv_ref_guard = pipeline_expr_call_arg_ref(arena, expr_ref, 0);
  }
  if (recv_ref_guard > 0) {
    int32_t recv_ty_guard = pipeline_expr_resolved_type_ref(arena, recv_ref_guard);
    if (recv_ty_guard > 0) {
      int32_t recv_kind_guard = pipeline_type_kind_ord_at(arena, recv_ty_guard);
      if (recv_kind_guard == 17) {
        return 0;
      }
    }
  }
  memset(ca_slot, 0, sizeof(ca_slot));
  memset(cm_slot, 0, sizeof(cm_slot));
  fi = 0;
  if (glue_call_lookup_callee_mod_fi_arena(arena, expr_ref, ctx, ca_slot, cm_slot, &fi) == 0) {
    return 0;
  }
  callee_arena = g02f_load_ptr_at(ca_slot, 0);
  callee_mod = g02f_load_ptr_at(cm_slot, 0);
  if (callee_arena == 0) {
    return 0;
  }
  if (callee_mod == 0) {
    return 0;
  }
  caller_mod = glue_asm_ctx_module_ref_c(ctx);
  if (caller_mod != 0) {
    if (callee_mod != caller_mod) {
      return 0;
    }
  }
  if (backend_fold_func_returns_param0_single_field(callee_arena, callee_mod, fi) <= 0) {
    return 0;
  }
  ret_ref = glue_try_fold_func_return_operand_ref(callee_arena, callee_mod, fi);
  if (ret_ref <= 0) {
    return 0;
  }
  off = pipeline_expr_field_access_layout_offset(callee_arena, callee_mod, ret_ref);
  ret_ty = pipeline_module_func_return_type_at(callee_mod, fi);
  if (ret_ty > 0) {
    int32_t kord = pipeline_type_kind_ord_at(callee_arena, ret_ty);
    /* TYPE_PTR=9 TYPE_SLICE=11 stay on the real call. */
    if (kord == 9 || kord == 11) {
      return 0;
    }
    if (kord == 10) {
      int32_t an = 0;
      int32_t aet = 0;
      int32_t aes = 0;
      int32_t abytes = 0;
      an = pipeline_type_array_size_at(callee_arena, ret_ty);
      aet = pipeline_type_elem_ref_at(callee_arena, ret_ty);
      if (aet > 0) {
        aes = glue_type_named_layout_size_any_module_elf_c(callee_arena, aet);
        if (aes <= 0) {
          aes = glue_array_lit_force_esz_from_elem_type_c(callee_arena, aet);
        }
      }
      if (an > 0 && an <= 1024 && aes > 0 && aes <= 256) {
        abytes = an * aes;
      }
      if (abytes <= 0 || abytes > 8) {
        return 0;
      }
    }
  }
  {
    int32_t field_ty = pipeline_expr_resolved_type_ref(callee_arena, ret_ref);
    if (field_ty > 0) {
      int32_t field_k = pipeline_type_kind_ord_at(callee_arena, field_ty);
      if (field_k == 11) {
        return 0;
      }
    }
  }
  {
    int32_t nsz = 0;
    if (ret_ty > 0) {
      int32_t nk = pipeline_type_kind_ord_at(callee_arena, ret_ty);
      if (nk == 8) {
        nsz = glue_type_named_layout_size_any_module_elf_c(callee_arena, ret_ty);
      }
    }
    if (nsz <= 8) {
      int32_t nft = pipeline_expr_resolved_type_ref(callee_arena, ret_ref);
      if (nft > 0) {
        int32_t nfk = pipeline_type_kind_ord_at(callee_arena, nft);
        if (nfk == 8) {
          nsz = glue_type_named_layout_size_any_module_elf_c(callee_arena, nft);
        }
      }
    }
    /* Larger than 8 bytes is not this scalar load. */
    if (nsz > 8) {
      return 0;
    }
  }
  arg_ref = 0;
  if (ko == 49) {
    arg_ref = pipeline_expr_method_call_base_ref_at(arena, expr_ref);
  } else {
    arg_ref = pipeline_expr_call_arg_ref(arena, expr_ref, 0);
  }
  if (arg_ref <= 0) {
    return 0 - 1;
  }
  ako = pipeline_expr_kind_ord_at(arena, arg_ref);
  if (ako == 48 || ako == 49) {
    int32_t inner_arg = 0;
    if (glue_inner_call_arg_for_field_access(arena, ctx, arg_ref, ret_ref, &inner_arg) == 0) {
      return 0;
    }
    if (pipeline_asm_emit_expr_elf_c(arena, elf_ctx, inner_arg, ctx, ta) != 0) {
      return 0 - 1;
    }
    return 1;
  }
  if (pipeline_expr_kind_ord_at(arena, arg_ref) != 3) {
    return 0;
  }
  vlen = pipeline_expr_var_name_len(arena, arg_ref);
  if (vlen <= 0) {
    return 0;
  }
  memset(vname, 0, sizeof(vname));
  pipeline_expr_var_name_into(arena, arg_ref, vname);
  slot_off = glue_try_inline_local_slot_off(ctx, arena, vname, vlen);
  if (slot_off < 0) {
    return 0;
  }
  if (glue_enc_local_slot_ptr_or_addr(arena, elf_ctx, arg_ref, slot_off, ta, ctx) != 0) {
    return 0 - 1;
  }
  if (backend_enc_add_imm_to_rax_arch(elf_ctx, off, ta) != 0) {
    return 0 - 1;
  }
  load_ty = pipeline_expr_resolved_type_ref(callee_arena, ret_ref);
  if (load_ty <= 0) {
    load_ty = ret_ty;
  }
  load_k = 0;
  if (load_ty > 0) {
    load_k = pipeline_type_kind_ord_at(callee_arena, load_ty);
  }
  /* BOOL=1 U8=2 are one byte. U64/I64/USIZE/ISIZE/F64 are eight. */
  if (load_k == 1 || load_k == 2) {
    if (backend_enc_load_zext8_from_rax_arch(elf_ctx, ta) != 0) {
      return 0 - 1;
    }
  } else if (load_k == 4 || load_k == 5 || load_k == 6 || load_k == 7 || load_k == 15) {
    if (backend_enc_load_64_from_rax_arch(elf_ctx, ta) != 0) {
      return 0 - 1;
    }
  } else {
    int32_t named8 = 0;
    if (load_k == 8 && load_ty > 0) {
      named8 = glue_type_named_layout_size_any_module_elf_c(callee_arena, load_ty);
    }
    if (named8 == 8) {
      if (backend_enc_load_64_from_rax_arch(elf_ctx, ta) != 0) {
        return 0 - 1;
      }
    } else {
      if (backend_enc_load_32_from_rax_arch(elf_ctx, ta) != 0) {
        return 0 - 1;
      }
    }
  }
  return 1;
}
