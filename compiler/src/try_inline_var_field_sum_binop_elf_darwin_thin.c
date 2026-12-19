/*
 * Host-gcc first-wins twin of try_inline_var_field_sum_binop_elf.
 *
 * DIG s406 (PLATFORM: MACOS|DARWIN):
 * The product loop never stores off_a or off_b. Both
 * `if (off < 0) off = layout_offset` arms jump to the same address,
 * and the name fallback store is dropped too.
 * lldb on the host-cc body: left base expr 1 and right base expr 3
 * are both VAR, name length 1 (`p.a + p.b`). Expr identity returns 0
 * before the offset loop. Same VAR name is one local.
 * Authority is backend_try_inline_dispatch.x, same name check.
 * Do not retwin s395-s405.
 */
#include <stdint.h>
#include <string.h>

extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_field_access_base_ref(void *arena, int32_t fa_ref);
extern uint8_t *g02f_load_ptr_at(uint8_t *p, int32_t off);
extern uint8_t *pipeline_asm_emit_dep_pipe_c(void);
extern int32_t pipeline_dep_ctx_ndep(void *pctx);
extern uint8_t *pipeline_dep_ctx_module_at(void *pctx, int32_t di);
extern int32_t pipeline_expr_field_access_layout_offset(void *arena, void *mod, int32_t fa);
extern int32_t pipeline_expr_field_access_name_len(void *arena, int32_t fa_ref);
extern void pipeline_expr_field_access_name_into(void *arena, int32_t fa_ref, uint8_t *out);
extern int32_t glue_dep_module_field_offset_by_name(void *pctx, uint8_t *field_name, int32_t flen);
extern int32_t pipeline_expr_var_name_len(void *arena, int32_t expr_ref);
extern void pipeline_expr_var_name_into(void *arena, int32_t expr_ref, uint8_t *out);
extern int32_t glue_try_inline_local_slot_off(void *ctx, void *arena, uint8_t *name, int32_t nlen);
extern int32_t glue_enc_local_slot_ptr_or_addr(void *arena, void *elf, int32_t arg_ref,
                                              int32_t slot_off, int32_t ta, void *asm_ctx);
extern int32_t backend_enc_push_rax_arch(void *elf, int32_t ta);
extern int32_t backend_enc_pop_rax_arch(void *elf, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf, int32_t ta);
extern int32_t backend_enc_add_rax_rbx_arch(void *elf, int32_t ta);
extern int32_t backend_enc_add_imm_to_rax_arch(void *elf, int32_t imm, int32_t ta);
extern int32_t backend_enc_load_32_from_rax_arch(void *elf, int32_t ta);

/**
 * Inline `p.a + p.b` when both sides are fields of the same local.
 *
 * @param arena ASTArena*; null returns 0
 * @param elf_ctx emit context; null returns 0
 * @param left_ref left FIELD expr; kind other than 44 returns 0
 * @param right_ref right FIELD expr; a different base returns 0
 * @param ctx AsmFuncCtx; null returns 0
 * @param ta target arch (1 arm64, 2 riscv, else x86_64)
 * @return 1 when both loads and the add were emitted, 0 on no match,
 *         -1 on an encode failure (CG002)
 * PLATFORM: MACOS|DARWIN host-cc. SHARED contract vs
 * backend_try_inline_dispatch.x try_inline_var_field_sum_binop_elf.
 */
int32_t try_inline_var_field_sum_binop_elf(uint8_t *arena, uint8_t *elf_ctx,
                                          int32_t left_ref, int32_t right_ref,
                                          uint8_t *ctx, int32_t ta) {
  int32_t base_l;
  int32_t base_r;
  uint8_t *pctx;
  int32_t off_a;
  int32_t off_b;
  int32_t nd;
  int32_t di;
  int32_t vlen;
  uint8_t vname[256];
  int32_t slot_off;

  if (arena == 0) {
    return 0;
  }
  if (elf_ctx == 0) {
    return 0;
  }
  if (ctx == 0) {
    return 0;
  }
  if (left_ref <= 0) {
    return 0;
  }
  if (right_ref <= 0) {
    return 0;
  }
  /* FIELD=44. Both sides must be fields of one VAR. */
  if (pipeline_expr_kind_ord_at(arena, left_ref) != 44) {
    return 0;
  }
  if (pipeline_expr_kind_ord_at(arena, right_ref) != 44) {
    return 0;
  }
  base_l = pipeline_expr_field_access_base_ref(arena, left_ref);
  base_r = pipeline_expr_field_access_base_ref(arena, right_ref);
  if (base_l <= 0) {
    return 0;
  }
  /* p.a and p.b are two VAR exprs. Same name is one local. */
  if (base_r != base_l) {
    int32_t nlen_l;
    int32_t nlen_r;
    uint8_t name_l[256];
    uint8_t name_r[256];
    int32_t ni;
    if (pipeline_expr_kind_ord_at(arena, base_l) != 3) {
      return 0;
    }
    if (pipeline_expr_kind_ord_at(arena, base_r) != 3) {
      return 0;
    }
    nlen_l = pipeline_expr_var_name_len(arena, base_l);
    nlen_r = pipeline_expr_var_name_len(arena, base_r);
    if (nlen_l <= 0) {
      return 0;
    }
    if (nlen_r != nlen_l) {
      return 0;
    }
    if (nlen_l > 255) {
      return 0;
    }
    memset(name_l, 0, sizeof(name_l));
    memset(name_r, 0, sizeof(name_r));
    pipeline_expr_var_name_into(arena, base_l, name_l);
    pipeline_expr_var_name_into(arena, base_r, name_r);
    ni = 0;
    while (ni < nlen_l) {
      if (name_l[ni] != name_r[ni]) {
        return 0;
      }
      ni = ni + 1;
    }
  }
  /* VAR=3. */
  if (pipeline_expr_kind_ord_at(arena, base_l) != 3) {
    return 0;
  }
  pctx = g02f_load_ptr_at(ctx, 1384);
  if (pctx == 0) {
    pctx = pipeline_asm_emit_dep_pipe_c();
  }
  if (pctx == 0) {
    return 0;
  }
  off_a = 0 - 1;
  off_b = 0 - 1;
  nd = pipeline_dep_ctx_ndep(pctx);
  di = 0;
  while (di < nd) {
    if (off_a >= 0) {
      if (off_b >= 0) {
        break;
      }
    }
    {
      uint8_t *dm = pipeline_dep_ctx_module_at(pctx, di);
      if (dm != 0) {
        if (off_a < 0) {
          off_a = pipeline_expr_field_access_layout_offset(arena, dm, left_ref);
        }
        if (off_b < 0) {
          off_b = pipeline_expr_field_access_layout_offset(arena, dm, right_ref);
        }
      }
    }
    di = di + 1;
  }
  if (off_a < 0) {
    int32_t flen_a = pipeline_expr_field_access_name_len(arena, left_ref);
    if (flen_a > 0) {
      if (flen_a <= 63) {
        uint8_t fname_a[256];
        memset(fname_a, 0, sizeof(fname_a));
        pipeline_expr_field_access_name_into(arena, left_ref, fname_a);
        off_a = glue_dep_module_field_offset_by_name(pctx, fname_a, flen_a);
      }
    }
  }
  if (off_b < 0) {
    int32_t flen_b = pipeline_expr_field_access_name_len(arena, right_ref);
    if (flen_b > 0) {
      if (flen_b <= 63) {
        uint8_t fname_b[256];
        memset(fname_b, 0, sizeof(fname_b));
        pipeline_expr_field_access_name_into(arena, right_ref, fname_b);
        off_b = glue_dep_module_field_offset_by_name(pctx, fname_b, flen_b);
      }
    }
  }
  if (off_a < 0) {
    return 0;
  }
  if (off_b < 0) {
    return 0;
  }
  vlen = pipeline_expr_var_name_len(arena, base_l);
  if (vlen <= 0) {
    return 0;
  }
  memset(vname, 0, sizeof(vname));
  pipeline_expr_var_name_into(arena, base_l, vname);
  slot_off = glue_try_inline_local_slot_off(ctx, arena, vname, vlen);
  if (slot_off < 0) {
    return 0;
  }
  if (glue_enc_local_slot_ptr_or_addr(arena, elf_ctx, base_l, slot_off, ta, ctx) != 0) {
    return 0 - 1;
  }
  if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
    return 0 - 1;
  }
  if (backend_enc_add_imm_to_rax_arch(elf_ctx, off_a, ta) != 0) {
    return 0 - 1;
  }
  if (backend_enc_load_32_from_rax_arch(elf_ctx, ta) != 0) {
    return 0 - 1;
  }
  if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
    return 0 - 1;
  }
  if (backend_enc_pop_rax_arch(elf_ctx, ta) != 0) {
    return 0 - 1;
  }
  if (backend_enc_add_imm_to_rax_arch(elf_ctx, off_b, ta) != 0) {
    return 0 - 1;
  }
  if (backend_enc_load_32_from_rax_arch(elf_ctx, ta) != 0) {
    return 0 - 1;
  }
  if (backend_enc_add_rax_rbx_arch(elf_ctx, ta) != 0) {
    return 0 - 1;
  }
  return 1;
}
