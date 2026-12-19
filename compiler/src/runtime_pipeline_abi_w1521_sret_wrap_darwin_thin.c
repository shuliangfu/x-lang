/* s371: Darwin tip backend_call_dispatch_w1521_sret_wrap.
 * Authority: compiler/src/asm/backend_call_dispatch.x w1521_sret_wrap.
 * The linked arm64 path (ta == 1) saves w1521_x8_st, restores it, and
 * returns 0. The call to w1521_body is absent, so a call statement
 * emits no bl. hello -o _main is then mov w0, #0; ret.
 * This twin calls the real body. The >16-byte x8 home stays in the
 * typool static, which this file does not own. Void and small results
 * do not need that home. Do not re-fold s368-s370.
 * Does not claim hello green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

int32_t backend_call_dispatch_w1521_win_fwd_ret_call(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx,
    int32_t ta, int32_t is_m);
int32_t backend_call_dispatch_w1545_win_mid_ret_call(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx,
    int32_t ta, int32_t is_m);
int32_t backend_call_dispatch_w1521_body(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx,
    int32_t ta, int32_t is_m);

int32_t backend_call_dispatch_w1521_sret_wrap(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx,
    int32_t ta, int32_t is_m) {
  int32_t rc;

  if (ta == 0 && arena != 0 && elf_ctx != 0 && ctx != 0) {
    rc = backend_call_dispatch_w1521_win_fwd_ret_call(
        arena, elf_ctx, expr_ref, ctx, ta, is_m);
    if (rc < 0) {
      return -1;
    }
    if (rc > 0) {
      return 0;
    }
    rc = backend_call_dispatch_w1545_win_mid_ret_call(
        arena, elf_ctx, expr_ref, ctx, ta, is_m);
    if (rc < 0) {
      return -1;
    }
    if (rc > 0) {
      return 0;
    }
  }
  return backend_call_dispatch_w1521_body(
      arena, elf_ctx, expr_ref, ctx, ta, is_m);
}

#endif
