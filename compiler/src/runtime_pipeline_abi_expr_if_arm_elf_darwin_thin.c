/* PLATFORM: MACOS|DARWIN — if/ternary arm.
 * The pabi body calls pipeline_asm_emit_expr_elf_rec. s295 rewrites
 * that same-TU branch onto the loser. A literal arm still moves an
 * immediate. A sub arm emits nothing and leaves the condition in w0.
 * Non-block arms call the winner pipeline_asm_emit_expr_elf_c.
 * That arm can leave one unmatched 32-byte slot. The other arm
 * often leaves none. Drop only that probed net before the join
 * so both arms return the value in x0 at the same sp.
 * A block arm still runs body_sync. Do not edit the .x.
 */
#include <stdint.h>

extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_block_ref_at(void *arena, int32_t expr_ref);
extern void *pipeline_asm_ctx_layout(void *ctx);
extern int32_t pipe_asm_ctx_off_num_locals(void);
extern int32_t pipe_asm_ctx_off_next_offset(void);
extern int32_t pipe_load_i32_le(void *p, int32_t off);
extern void pipe_store_i32_le(void *p, int32_t off, int32_t v);
extern int32_t backend_ensure_block_local_slots(void *ctx, void *arena, int32_t block_ref);
extern int32_t glue_if_expr_arm_emit_depth_get(void);
extern void glue_if_expr_arm_emit_depth_set(int32_t depth);
extern int32_t pipeline_asm_emit_block_body_sync_elf(void *arena, void *elf_ctx, int32_t block_ref,
                                                    void *ctx, int32_t ta);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);

int32_t pipeline_asm_emit_expr_if_arm_elf_c(void *arena, void *elf_ctx, int32_t arm_ref, void *ctx,
                                           int32_t ta) {
    int32_t ko;
    int32_t br;
    int32_t sv_locs;
    int32_t sv_next;
    int32_t depth;
    int32_t r;
    void *ly;

    if (arm_ref <= 0) {
        return 0;
    }
    ly = pipeline_asm_ctx_layout(ctx);
    if (ly == 0) {
        return -1;
    }
    ko = pipeline_expr_kind_ord_at(arena, arm_ref);
    /* EXPR_BLOCK = 26. Same save/restore as the .x arm. */
    if (ko == 26) {
        br = pipeline_expr_block_ref_at(arena, arm_ref);
        if (br <= 0) {
            return -1;
        }
        sv_locs = pipe_load_i32_le(ly, pipe_asm_ctx_off_num_locals());
        sv_next = pipe_load_i32_le(ly, pipe_asm_ctx_off_next_offset());
        (void)backend_ensure_block_local_slots(ctx, arena, br);
        depth = glue_if_expr_arm_emit_depth_get();
        glue_if_expr_arm_emit_depth_set(depth + 1);
        r = pipeline_asm_emit_block_body_sync_elf(arena, elf_ctx, br, ctx, ta);
        depth = glue_if_expr_arm_emit_depth_get();
        glue_if_expr_arm_emit_depth_set(depth - 1);
        pipe_store_i32_le(ly, pipe_asm_ctx_off_num_locals(), sv_locs);
        pipe_store_i32_le(ly, pipe_asm_ctx_off_next_offset(), sv_next);
        return r;
    }
    r = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, arm_ref, ctx, ta);
    if (r != 0) {
        return r;
    }
    /* One hole is the probed sub-of-divs net. Other counts stay. */
    if (s476_index_expr_hole_units_c(arena, arm_ref) == 1) {
        if (backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta) != 0) {
            return -1;
        }
    }
    return 0;
}
