/* s373: Darwin tip backend_call_dispatch_w1521_try_emit_import_method.
 * Authority: compiler/src/asm/backend_call_dispatch.x
 * w1521_try_emit_import_method.
 * The linked while compared j with nimp and, when bind_eq returned 0,
 * branched back to that test. j = j + 1 was absent, so hello -o stayed
 * on import 0. This twin keeps the scan and the increment.
 * The match body stays w1521_emit_import_method_matched.
 * Do not re-fold s368-s372.
 * Does not claim hello green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

#if defined(__APPLE__)

/* The new .x symbol is not in the prebuilt backend_call_dispatch.o.
 * This object defines the linked match body: prefix, fmt string lit,
 * then fmt any. The general mangle path stays in the .x function and
 * is not in this Darwin link. */

int32_t backend_call_dispatch_w1521_method_mod_ref_nz(uint8_t *ctx);
int32_t backend_call_dispatch_w1521_method_base_gt0(uint8_t *arena, int32_t expr_ref);
int32_t backend_call_dispatch_w1521_method_base_kind_is_var(uint8_t *arena, int32_t expr_ref);
int32_t backend_call_dispatch_w1521_method_base_len_in_255(uint8_t *arena, int32_t expr_ref);
uint8_t *backend_call_dispatch_w1521_method_mod_ref(uint8_t *ctx);
int32_t pipeline_expr_method_call_name_len(uint8_t *arena, int32_t expr_ref);
int32_t pipeline_expr_method_call_num_args_at(uint8_t *arena, int32_t expr_ref);
int32_t parser_get_module_num_imports(uint8_t *mod_ref);
int32_t backend_call_dispatch_w1521_method_import_bind_eq(
    uint8_t *arena, int32_t expr_ref, uint8_t *mod_ref, int32_t j);
void pipeline_expr_method_call_name_into(uint8_t *arena, int32_t expr_ref, uint8_t *out);
int32_t glue_asm_fill_c_prefix_from_module_import(uint8_t *mod_ref, int32_t j, uint8_t *pre);
int32_t glue_asm_try_emit_fmt_string_lit_import_call_elf_c(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx, int32_t ta,
    uint8_t *pre, int32_t pre_len, uint8_t *name, int32_t name_len);
int32_t glue_asm_try_emit_fmt_any_import_call_elf_c(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx, int32_t ta,
    uint8_t *pre, int32_t pre_len, uint8_t *name, int32_t name_len);

int32_t backend_call_dispatch_w1521_emit_import_method_matched(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx, int32_t ta,
    uint8_t *mod_ref, int32_t j, int32_t nargs) {
  uint8_t name[256];
  uint8_t pre[128];
  int32_t i;
  int32_t name_len;
  int32_t pre_len;
  int32_t st;
  (void)nargs;
  if (arena == 0 || elf_ctx == 0 || ctx == 0 || mod_ref == 0) {
    return -1;
  }
  for (i = 0; i < 256; i = i + 1) {
    name[i] = 0;
  }
  for (i = 0; i < 128; i = i + 1) {
    pre[i] = 0;
  }
  name_len = pipeline_expr_method_call_name_len(arena, expr_ref);
  pipeline_expr_method_call_name_into(arena, expr_ref, name);
  pre_len = glue_asm_fill_c_prefix_from_module_import(mod_ref, j, pre);
  if (pre_len <= 0) {
    return -1;
  }
  st = glue_asm_try_emit_fmt_string_lit_import_call_elf_c(
      arena, elf_ctx, expr_ref, ctx, ta, pre, pre_len, name, name_len);
  if (st < 0) {
    return -1;
  }
  if (st > 0) {
    return 1;
  }
  st = glue_asm_try_emit_fmt_any_import_call_elf_c(
      arena, elf_ctx, expr_ref, ctx, ta, pre, pre_len, name, name_len);
  if (st < 0) {
    return -1;
  }
  if (st > 0) {
    return 1;
  }
  return 0;
}

int32_t backend_call_dispatch_w1521_try_emit_import_method(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx, int32_t ta) {
  int32_t name_len;
  int32_t nargs;
  int32_t nimp;
  int32_t j;
  uint8_t *mod_ref;
  if (arena == 0 || elf_ctx == 0 || ctx == 0) {
    return -1;
  }
  if (backend_call_dispatch_w1521_method_mod_ref_nz(ctx) == 0) {
    return 0;
  }
  if (backend_call_dispatch_w1521_method_base_gt0(arena, expr_ref) == 0) {
    return 0;
  }
  if (backend_call_dispatch_w1521_method_base_kind_is_var(arena, expr_ref) == 0) {
    return 0;
  }
  if (backend_call_dispatch_w1521_method_base_len_in_255(arena, expr_ref) == 0) {
    return 0;
  }
  mod_ref = backend_call_dispatch_w1521_method_mod_ref(ctx);
  if (mod_ref == 0) {
    return 0;
  }
  name_len = pipeline_expr_method_call_name_len(arena, expr_ref);
  if (name_len <= 0) {
    return 0;
  }
  if (name_len > 255) {
    return -1;
  }
  nargs = pipeline_expr_method_call_num_args_at(arena, expr_ref);
  if (nargs < 0) {
    return -1;
  }
  nimp = parser_get_module_num_imports(mod_ref);
  j = 0;
  while (j < nimp) {
    if (backend_call_dispatch_w1521_method_import_bind_eq(arena, expr_ref, mod_ref, j) != 0) {
      return backend_call_dispatch_w1521_emit_import_method_matched(
          arena, elf_ctx, expr_ref, ctx, ta, mod_ref, j, nargs);
    }
    j = j + 1;
  }
  return 0;
}

#endif
