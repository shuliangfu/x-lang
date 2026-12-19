/* s383: Darwin tip backend_call_dispatch_glue_aapcs64_call_n_stack_c.
 * Authority: compiler/src/asm/backend_call_dispatch.x
 * glue_aapcs64_call_n_stack_c. The linked symbol carries the module prefix.
 * The linked while (j < nargs) calls glue_sysv_arg_byte_size_c, then
 * when glue_apple_va_force_stack_c is non-zero branches to the compare
 * with no nw store and no j = j + 1. The loop-end back edge also
 * stores no j increment. add(20, 22) -o sits on that loop.
 * This twin keeps both j increments and the nw / gp / fp stores.
 * Do not re-fold s368-s382. Do not edit the .x.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

#if defined(__APPLE__)

extern int32_t glue_asm_call_reg_max(int32_t ta);
extern int32_t pipeline_expr_call_arg_ref(uint8_t *arena, int32_t call, int32_t j);
extern int32_t glue_call_param_type_ref_at(uint8_t *arena, int32_t call, int32_t j);
extern int32_t glue_sysv_arg_byte_size_c(uint8_t *arena, uint8_t *ctx, int32_t pty, int32_t arg_ref);
extern int32_t backend_call_dispatch_glue_apple_va_force_stack_c(uint8_t *arena, int32_t call, int32_t j);
extern int32_t backend_call_dispatch_glue_aapcs64_arg_is_byref_c(
    uint8_t *arena, uint8_t *ctx, int32_t pty, int32_t sz);
extern int32_t backend_call_dispatch_glue_aapcs64_hfa_nregs_c(
    uint8_t *arena, uint8_t *ctx, int32_t pty);
extern int32_t backend_call_dispatch_glue_arg_ref_is_f64_width_c(
    uint8_t *arena, uint8_t *ctx, int32_t ar, int32_t pty);
extern int32_t backend_call_dispatch_glue_arg_ref_is_sse_float_c(uint8_t *arena, int32_t ar, int32_t pty);
extern int32_t glue_sysv_arg_gp_units_from_size_c(int32_t sz);
extern int32_t backend_call_dispatch_glue_sysv_arg_stack_words_c(int32_t sz, int32_t gp_units);

int32_t backend_call_dispatch_glue_aapcs64_call_n_stack_c(
    uint8_t *arena, uint8_t *ctx, int32_t call, int32_t nargs) {
    int32_t nw;
    int32_t gp;
    int32_t fp;
    int32_t j;
    int32_t reg_max;
    int32_t ar;
    int32_t pty;
    int32_t sz;
    int32_t hn_s;
    int32_t u;
    int32_t w;
    int32_t f64_w;
    int32_t sse_w;

    nw = 0;
    gp = 0;
    fp = 0;
    j = 0;
    reg_max = glue_asm_call_reg_max(1);
    while (j < nargs) {
        ar = pipeline_expr_call_arg_ref(arena, call, j);
        pty = glue_call_param_type_ref_at(arena, call, j);
        sz = glue_sysv_arg_byte_size_c(arena, ctx, pty, ar);
        if (backend_call_dispatch_glue_apple_va_force_stack_c(arena, call, j) != 0) {
            nw = nw + 1;
            j = j + 1;
            continue;
        }
        if (backend_call_dispatch_glue_aapcs64_arg_is_byref_c(arena, ctx, pty, sz) != 0) {
            if (gp + 1 <= reg_max) {
                gp = gp + 1;
            } else {
                nw = nw + 1;
            }
        } else if (backend_call_dispatch_glue_aapcs64_hfa_nregs_c(arena, ctx, pty) != 0) {
            hn_s = backend_call_dispatch_glue_aapcs64_hfa_nregs_c(arena, ctx, pty);
            if (fp + hn_s <= 8) {
                fp = fp + hn_s;
            } else {
                nw = nw + hn_s;
            }
        } else {
            f64_w = backend_call_dispatch_glue_arg_ref_is_f64_width_c(arena, ctx, ar, pty);
            sse_w = 0;
            if (f64_w == 0) {
                if (pty <= 0) {
                    sse_w = backend_call_dispatch_glue_arg_ref_is_sse_float_c(arena, ar, pty);
                }
            }
            if (f64_w != 0 || sse_w != 0) {
                if (fp < 8) {
                    fp = fp + 1;
                } else {
                    nw = nw + 1;
                }
            } else {
                u = glue_sysv_arg_gp_units_from_size_c(sz);
                w = backend_call_dispatch_glue_sysv_arg_stack_words_c(sz, u);
                if (u < 1) {
                    u = 1;
                }
                if (u > 2) {
                    u = 2;
                }
                if (u > 0 && gp + u <= reg_max) {
                    gp = gp + u;
                } else if (w > 0) {
                    nw = nw + w;
                } else {
                    nw = nw + 1;
                }
            }
        }
        j = j + 1;
    }
    return nw;
}

#endif
