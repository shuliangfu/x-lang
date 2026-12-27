/* Linux cold twin of w1521_emit_method_body and w1521_emit_var_self_zero_arg.
 * Authority: compiler/src/asm/backend_call_dispatch.x. Same algorithm.
 * The self-hosted UFCS tail reloads spill_off[0]. That slot stays 0, so
 * P::get is mov 0(%rbp), %rax; mov %rax, %rdi. primary_ident_heads then
 * exits with a stack address instead of 106. This dispatcher calls the
 * helper before the tail. The helper loads the named local's positive
 * rbp slot (p at 0x20, q at 0x50). Do not host-cc the tail. Do not add
 * a second emit path. Darwin s372 stays Apple-only and does not call
 * this helper. ta other than 0 returns 0 so ARM64 keeps its tail.
 * PLATFORM: LINUX — first-wins. True-cold has no ./xlang_asm. */
#include <stdint.h>

#if defined(__linux__)

int32_t backend_call_dispatch_w1521_emit_method_early(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx,
    int32_t ta);
int32_t backend_call_dispatch_w1521_try_emit_method_field_fn(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx,
    int32_t ta);
int32_t backend_call_dispatch_w1521_try_emit_import_method(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx,
    int32_t ta);
int32_t backend_call_dispatch_w1521_emit_method_body_tail(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx,
    int32_t ta);
int32_t backend_call_dispatch_w1521_method_base_kind_is_var(
    uint8_t *arena, int32_t expr_ref);
int32_t backend_call_dispatch_w1521_method_dep_is_dyn(
    uint8_t *arena, int32_t expr_ref);
int32_t backend_call_dispatch_w1521_method_rfn(
    uint8_t *arena, int32_t expr_ref);
uint8_t *backend_call_dispatch_w1521_method_mod_ref(uint8_t *ctx);
int32_t backend_call_dispatch_w1521_method_base_ref(
    uint8_t *arena, int32_t expr_ref);
int32_t pipeline_expr_method_call_num_args_at(uint8_t *arena, int32_t expr_ref);
int32_t pipeline_expr_call_resolved_dep_index_at(uint8_t *arena, int32_t call);
int32_t pipeline_module_func_num_params_at(uint8_t *m, int32_t fi);
int32_t pipeline_module_func_param_type_ref_at(uint8_t *m, int32_t fi, int32_t pi);
int32_t pipeline_type_kind_ord_at(uint8_t *arena, int32_t type_ref);
int32_t glue_sysv_arg_byte_size_c(
    uint8_t *arena, uint8_t *ctx, int32_t pty, int32_t arg_ref);
int32_t pipeline_asm_emit_call_sret_reg_shift_c(void);
int32_t glue_call_arg_resolve_var_stack_off_elf_c(
    uint8_t *arena, uint8_t *ctx, int32_t var_expr_ref);
int32_t backend_enc_load_rbp_to_rax_arch(uint8_t *elf, int32_t off, int32_t ta);
int32_t backend_enc_mov_rax_to_arg_reg_arch(uint8_t *elf, int32_t k, int32_t ta);
int32_t glue_asm_build_func_export_sym_c(
    uint8_t *m, uint8_t *a, int32_t func_ix, uint8_t *out, int32_t out_cap);
int32_t glue_asm_enc_call_redirected(
    uint8_t *elf_ctx, uint8_t *name, int32_t name_len, int32_t ta);
int32_t glue_asm_harvest_call_ret_to_gpr_c(
    uint8_t *arena, uint8_t *elf_ctx, int32_t call_expr_ref, int32_t ta);

int32_t backend_call_dispatch_w1521_emit_var_self_zero_arg(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx,
    int32_t ta) {
  int32_t nargs;
  int32_t r_fn;
  int32_t r_dep;
  int32_t np;
  int32_t p0;
  int32_t base;
  int32_t sz;
  int32_t off;
  int32_t sym_len;
  int32_t i;
  uint8_t *mod_ref;
  uint8_t sym[256];

  if (arena == 0 || elf_ctx == 0 || ctx == 0) {
    return 0;
  }
  /* Spill-0 is the Linux x86_64 UFCS reload. Other targets keep the tail. */
  if (ta != 0) {
    return 0;
  }
  nargs = pipeline_expr_method_call_num_args_at(arena, expr_ref);
  if (nargs != 0) {
    return 0;
  }
  if (backend_call_dispatch_w1521_method_base_kind_is_var(arena, expr_ref) == 0) {
    return 0;
  }
  if (backend_call_dispatch_w1521_method_dep_is_dyn(arena, expr_ref) != 0) {
    return 0;
  }
  r_fn = backend_call_dispatch_w1521_method_rfn(arena, expr_ref);
  if (r_fn < 0) {
    return 0;
  }
  r_dep = pipeline_expr_call_resolved_dep_index_at(arena, expr_ref);
  if (r_dep >= 0) {
    return 0;
  }
  mod_ref = backend_call_dispatch_w1521_method_mod_ref(ctx);
  if (mod_ref == 0) {
    return 0;
  }
  np = pipeline_module_func_num_params_at(mod_ref, r_fn);
  if (np != 1) {
    return 0;
  }
  p0 = pipeline_module_func_param_type_ref_at(mod_ref, r_fn, 0);
  if (p0 <= 0) {
    return 0;
  }
  /* TYPE_PTR = 9. A pointer self is the slot address, not the qword. */
  if (pipeline_type_kind_ord_at(arena, p0) == 9) {
    return 0;
  }
  base = backend_call_dispatch_w1521_method_base_ref(arena, expr_ref);
  if (base <= 0) {
    return 0;
  }
  sz = glue_sysv_arg_byte_size_c(arena, ctx, p0, base);
  if (sz <= 0 || sz > 8) {
    return 0;
  }
  if (pipeline_asm_emit_call_sret_reg_shift_c() != 0) {
    return 0;
  }
  off = glue_call_arg_resolve_var_stack_off_elf_c(arena, ctx, base);
  /* 0 is [rbp+0], the saved frame. Locals start at a positive slot. */
  if (off <= 0) {
    return 0;
  }
  if (backend_enc_load_rbp_to_rax_arch(elf_ctx, off, ta) != 0) {
    return -1;
  }
  if (backend_enc_mov_rax_to_arg_reg_arch(elf_ctx, 0, ta) != 0) {
    return -1;
  }
  for (i = 0; i < 256; i++) {
    sym[i] = 0;
  }
  sym_len = glue_asm_build_func_export_sym_c(mod_ref, arena, r_fn, sym, 256);
  if (sym_len <= 0) {
    return -1;
  }
  if (glue_asm_enc_call_redirected(elf_ctx, sym, sym_len, ta) != 0) {
    return -1;
  }
  if (glue_asm_harvest_call_ret_to_gpr_c(arena, elf_ctx, expr_ref, ta) != 0) {
    return -1;
  }
  return 1;
}

int32_t backend_call_dispatch_w1521_emit_method_body(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx,
    int32_t ta) {
  int32_t st;

  if (arena == 0 || elf_ctx == 0 || ctx == 0) {
    return -1;
  }
  st = backend_call_dispatch_w1521_emit_method_early(
      arena, elf_ctx, expr_ref, ctx, ta);
  if (st < 0) {
    return -1;
  }
  if (st > 0) {
    return 0;
  }
  st = backend_call_dispatch_w1521_try_emit_method_field_fn(
      arena, elf_ctx, expr_ref, ctx, ta);
  if (st < 0) {
    return -1;
  }
  if (st > 0) {
    return 0;
  }
  st = backend_call_dispatch_w1521_try_emit_import_method(
      arena, elf_ctx, expr_ref, ctx, ta);
  if (st < 0) {
    return -1;
  }
  if (st > 0) {
    return 0;
  }
  st = backend_call_dispatch_w1521_emit_var_self_zero_arg(
      arena, elf_ctx, expr_ref, ctx, ta);
  if (st < 0) {
    return -1;
  }
  if (st > 0) {
    return 0;
  }
  return backend_call_dispatch_w1521_emit_method_body_tail(
      arena, elf_ctx, expr_ref, ctx, ta);
}

#endif
