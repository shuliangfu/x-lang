/*
 * Emit one block expression statement.
 *
 * A discarded sub of two index-divs leaves one 32-byte hole. The
 * literal that follows lets the struct field pop that hole and fault.
 * Darwin drops exactly that one hole after the expression emitter
 * returns. A return statement is emitted and left alone. Linux only
 * forwards, so the stack rule stays the expression emitter's.
 * PLATFORM: SHARED call / MACOS|DARWIN drop / LINUX forward.
 */
#include <stdint.h>

extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref,
                                           void *ctx, int32_t ta);

#if defined(__APPLE__)
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
#endif

/**
 * Emit the statement, then drop one Darwin hole.
 * @param arena AST arena; null skips the hole test
 * @param elf_ctx encoder context
 * @param expr_ref statement expression
 * @param ctx function context
 * @param ta target arch; only 1 drops
 * @return 0 ok, the emitter's code, or -1 from cleanup
 */
int32_t glue_emit_block_expr_stmt_elf(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                     int32_t ta) {
    int32_t rc;

    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, expr_ref, ctx, ta);
    if (rc != 0) {
        return rc;
    }
#if defined(__APPLE__)
    /* Kind 41 is return. It already leaves the function. One hole is
     * the probed discarded sub. Other counts stay. */
    if (ta == 1 && arena != 0 && expr_ref > 0) {
        if (pipeline_expr_kind_ord_at(arena, expr_ref) != 41) {
            if (s476_index_expr_hole_units_c(arena, expr_ref) == 1) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta) != 0) {
                    return -1;
                }
            }
        }
    }
#endif
    return 0;
}
