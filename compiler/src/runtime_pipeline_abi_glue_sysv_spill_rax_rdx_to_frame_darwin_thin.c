/* s384: Darwin tip backend_call_dispatch_glue_sysv_spill_rax_rdx_to_frame_c.
 * Authority: compiler/src/asm/backend_call_dispatch.x
 * glue_sysv_spill_rax_rdx_to_frame_c. The linked symbol carries the module prefix.
 * The linked body drops off = cur + step and the off < 16 floor, then calls
 * backend_enc_store_rax_to_rbp_arch with the still-zero off local. Both
 * integer args of add(20, 22) land at frame offset 0.
 * This twin keeps off = cur + step, the floor at 16, and both cursor stores.
 * Do not re-fold s368-s383. Do not edit the .x.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

#if defined(__APPLE__)

extern int32_t call_dispatch_load_i32_le(uint8_t *p, int32_t off);
extern void call_dispatch_store_i32_le(uint8_t *p, int32_t off, int32_t v);
extern int32_t backend_enc_store_rax_to_rbp_arch(uint8_t *elf, int32_t off, int32_t ta);
extern int32_t backend_enc_store_rdx_to_rbp_arch(uint8_t *elf, int32_t off, int32_t ta);
extern int32_t backend_enc_store_x_reg_to_rbp_arch(uint8_t *elf, int32_t reg, int32_t off, int32_t ta);

int32_t backend_call_dispatch_glue_sysv_spill_rax_rdx_to_frame_c(
    uint8_t *elf, uint8_t *ctx, int32_t ta, int32_t gp_units) {
    int32_t cur;
    int32_t off;
    int32_t step;

    if (elf == 0) {
        return 0 - 1;
    }
    if (ctx == 0) {
        return 0 - 1;
    }
    if (ta != 0) {
        if (ta != 1) {
            return 0 - 1;
        }
    }
    /* AsmFuncCtx.next_offset is the second i32 (offset 4). */
    cur = call_dispatch_load_i32_le(ctx, 4);
    off = 0;
    step = 8;
    if (gp_units >= 2) {
        step = 16;
    }
    off = cur + step;
    if (off < 16) {
        off = 16;
    }
    if (backend_enc_store_rax_to_rbp_arch(elf, off, ta) != 0) {
        return 0 - 1;
    }
    if (gp_units >= 2) {
        if (ta == 0) {
            if (backend_enc_store_rdx_to_rbp_arch(elf, off - 8, ta) != 0) {
                return 0 - 1;
            }
        } else {
            if (backend_enc_store_x_reg_to_rbp_arch(elf, 1, off + 8, ta) != 0) {
                return 0 - 1;
            }
        }
    }
    /* ta == 0 stores next_offset = off. ta == 1 stores off + step. */
    if (ta == 0) {
        call_dispatch_store_i32_le(ctx, 4, off);
    } else {
        call_dispatch_store_i32_le(ctx, 4, off + step);
    }
    return off;
}

#endif
