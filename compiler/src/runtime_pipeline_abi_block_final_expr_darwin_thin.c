/*
 * Darwin host-cc first-wins of glue_emit_block_final_expr_elf.
 *
 * The X body calls pipeline_asm_block_final_expr_ref_at and then
 * pipeline_asm_emit_expr_elf_rec. Those bl instructions land inside
 * w499_mega_emit_skip_heavy, so a block used as a struct field stores
 * the leftover register and the index panics. This object calls
 * ast_ast_block_final_expr_ref and the real rec.
 *
 * Tail join stays the thin.x gate: depth 0 and this block is the
 * current function body. A value block runs under if-arm depth, so it
 * does not jump. After that value, one hole (the probed sub of two
 * index-divs) is dropped. A literal block has hole 0.
 *
 * body_sync_let_order.o has an undefined glue_emit_block_final_expr_elf,
 * so LINK_WINNERS reaches this body. Do not edit the .x.
 * PLATFORM: MACOS|DARWIN.
 */
#include <stdint.h>

extern int32_t ast_ast_block_final_expr_ref(void *arena, int32_t block_ref);
extern int32_t glue_block_stmt_order_has_return(void *arena, int32_t block_ref);
extern void glue_block_body_bind_module_dep_from_ctx(void *ctx);
extern void glue_asm_ctx_set_scope_block(void *ctx, int32_t block_ref);
extern int32_t glue_index_scratch_spills_cleanup_all_elf_c(void *elf_ctx, int32_t ta);
extern int32_t pipeline_asm_emit_expr_elf_rec(void *arena, void *elf_ctx, int32_t expr_ref,
                                             void *ctx, int32_t ta);
extern int32_t pipeline_asm_emit_return_elf_impl(void *arena, void *elf_ctx, int32_t expr_ref,
                                                void *ctx, int32_t ta);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t glue_if_expr_arm_emit_depth_get(void);
extern void *pipeline_asm_emit_module_ref_c(void);
extern int32_t pipeline_asm_emit_func_index_c(void);
extern int32_t pipeline_module_func_body_ref_at(void *mod, int32_t fi);
extern void *pipeline_asm_ctx_layout(void *ctx);
extern int32_t pipe_load_i32_le(void *base, int32_t off);
extern int32_t backend_enc_jmp_arch(void *elf_ctx, void *name, int32_t name_len, int32_t ta);
extern int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);

/**
 * Emit a block's final expression on Darwin.
 * @param arena AST arena
 * @param elf_ctx encoder context
 * @param block_ref block id; <=0 is a no-op
 * @param ctx asm function context
 * @param ta target arch
 * @return 0 ok, -1 encoder failure
 */
int32_t glue_emit_block_final_expr_elf(void *arena, void *elf_ctx, int32_t block_ref, void *ctx,
                                      int32_t ta) {
    int32_t fref;
    int32_t rc;
    int32_t ko;
    int32_t depth;
    int32_t allow_tail_join;
    void *mod;
    int32_t fi;
    int32_t fb;
    uint8_t *ly;
    int32_t tj_len;
    uint8_t tj_lbl[256];
    int32_t tk;

    if (arena == 0 || elf_ctx == 0 || ctx == 0 || block_ref <= 0) {
        return 0;
    }
    fref = ast_ast_block_final_expr_ref(arena, block_ref);
    if (fref == 0) {
        return 0;
    }
    if (glue_block_stmt_order_has_return(arena, block_ref) != 0) {
        return 0;
    }
    glue_block_body_bind_module_dep_from_ctx(ctx);
    glue_asm_ctx_set_scope_block(ctx, block_ref);
    rc = glue_index_scratch_spills_cleanup_all_elf_c(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    ko = pipeline_expr_kind_ord_at(arena, fref);
    /* Kind 41 already jumps the function tail. Do not drop a hole here. */
    if (ko == 41) {
        rc = pipeline_asm_emit_return_elf_impl(arena, elf_ctx, fref, ctx, ta);
        if (rc != 0) {
            return -1;
        }
        return 0;
    }
    rc = pipeline_asm_emit_expr_elf_rec(arena, elf_ctx, fref, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    depth = glue_if_expr_arm_emit_depth_get();
    allow_tail_join = 0;
    if (depth <= 0) {
        mod = pipeline_asm_emit_module_ref_c();
        fi = pipeline_asm_emit_func_index_c();
        if (mod != 0 && fi >= 0) {
            fb = pipeline_module_func_body_ref_at(mod, fi);
            if (fb > 0 && fb == block_ref) {
                allow_tail_join = 1;
            }
        }
    }
    if (allow_tail_join != 0) {
        ly = (uint8_t *)pipeline_asm_ctx_layout(ctx);
        if (ly != 0) {
            tj_len = pipe_load_i32_le(ly, 1520);
            if (tj_len > 0) {
                for (tk = 0; tk < 256; tk++) {
                    tj_lbl[tk] = 0;
                }
                tk = 0;
                while (tk < tj_len && tk < 128) {
                    tj_lbl[tk] = ly[1392 + tk];
                    tk = tk + 1;
                }
                rc = backend_enc_jmp_arch(elf_ctx, tj_lbl, tj_len, ta);
                if (rc != 0) {
                    return -1;
                }
            }
        }
        return 0;
    }
    /* One hole is the probed net. The function-body path returned above. */
    if (s476_index_expr_hole_units_c(arena, fref) == 1) {
        if (backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta) != 0) {
            return -1;
        }
    }
    return 0;
}
