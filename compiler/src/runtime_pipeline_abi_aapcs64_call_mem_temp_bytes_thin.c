/*
 * Host-gcc twin of glue_aapcs64_call_mem_temp_bytes_c
 * (asm/backend_call_dispatch.x).
 * UNIQUE (s341): tip/product typool body drops j = j + 1 (and arg-ref /
 * tot accumulate); while (j < nargs) back-edge is bare b to loop head →
 * hang on Darwin arm64 asm -c fmt_check_cmd_thin.x under
 * w499_mega_emit_frame → compute_frame_size / call-spill. Sample top was
 * this face. Do not wholesale-fold mega_emit_frame / glue_tail.
 * byref: sz>16 (HFA exclusion omitted — over-count stack only; hang fix).
 * PLATFORM: MACOS Darwin LINK_WINNERS first-wins.
 */
#include <stdint.h>

extern int32_t pipeline_expr_method_call_arg_ref(void *arena, int32_t call, int32_t j);
extern int32_t pipeline_expr_call_arg_ref(void *arena, int32_t call, int32_t j);
extern int32_t glue_call_param_type_ref_at(void *arena, int32_t call, int32_t j);
extern int32_t glue_sysv_arg_byte_size_c(void *arena, void *ctx, int32_t pty, int32_t ar);

int32_t glue_aapcs64_call_mem_temp_bytes_c(void *arena, int32_t call, int32_t nargs,
                                          int32_t is_method) {
  int32_t j = 0;
  int32_t tot = 0;
  if (arena == 0 || call <= 0) {
    return 0;
  }
  if (nargs <= 0) {
    return 0;
  }
  while (j < nargs) {
    int32_t ar = 0;
    int32_t pty = 0;
    int32_t sz = 0;
    if (is_method != 0) {
      ar = pipeline_expr_method_call_arg_ref(arena, call, j);
      pty = 0;
    } else {
      ar = pipeline_expr_call_arg_ref(arena, call, j);
      pty = glue_call_param_type_ref_at(arena, call, j);
    }
    if (ar > 0) {
      sz = glue_sysv_arg_byte_size_c(arena, 0, pty, ar);
      if (sz > 16) {
        tot = tot + ((sz + 7) & (0 - 8)) + 8;
      }
    }
    j = j + 1;
  }
  return tot;
}
