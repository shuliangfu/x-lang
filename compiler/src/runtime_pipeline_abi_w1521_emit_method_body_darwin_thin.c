/* s372: Darwin tip backend_call_dispatch_w1521_emit_method_body.
 * Authority: compiler/src/asm/backend_call_dispatch.x
 * w1521_emit_method_body.
 * The linked body calls emit_method_early, then jumps to
 * emit_method_body_tail. The calls to try_emit_method_field_fn and
 * try_emit_import_method are absent. fmt.println is an import method,
 * so the tail runs and hello -o exits 1 with CG002 asm_codegen failed.
 * This twin keeps the four-way dispatch. Do not re-fold s368-s371.
 * Does not claim hello green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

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
  return backend_call_dispatch_w1521_emit_method_body_tail(
      arena, elf_ctx, expr_ref, ctx, ta);
}

#endif
