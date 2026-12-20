/*
 * Darwin tail of glue_store_retval_pair_to_rbp_elf_c.
 *
 * A scalar let stores the sub of two index-divs into its frame slot
 * and leaves that expression's one 32-byte hole. The struct field
 * then pops its destination from the hole and faults. The store body
 * stays in store_retval_pair_a64.o under the keep name. This object
 * calls that body, then drops exactly one hole.
 *
 * A literal init has hole 0. A wide copy and a slice store use the
 * same keep body; the drop still runs only when the counter is 1.
 * PLATFORM: MACOS|DARWIN.
 */
#include <stdint.h>

extern int32_t glue_store_retval_pair_to_rbp_elf_c__s497_keep(void *m, void *arena, void *elf_ctx,
                                                            int32_t ty_ref, int32_t slot_off, int32_t ta,
                                                            int32_t init_ref, void *ctx);
extern int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);

/**
 * Store the value, then drop one Darwin hole.
 * @param m module pointer; forwarded
 * @param arena AST arena; null skips the hole test
 * @param elf_ctx encoder context
 * @param ty_ref let type
 * @param slot_off frame slot
 * @param ta target arch; only 1 drops
 * @param init_ref init expr; hole 0 is left alone
 * @param ctx function context
 * @return 0 ok, -1 from the store or the cleanup
 */
int32_t glue_store_retval_pair_to_rbp_elf_c(void *m, void *arena, void *elf_ctx, int32_t ty_ref,
                                           int32_t slot_off, int32_t ta, int32_t init_ref, void *ctx) {
    int32_t rc;

    rc = glue_store_retval_pair_to_rbp_elf_c__s497_keep(m, arena, elf_ctx, ty_ref, slot_off, ta, init_ref,
                                                       ctx);
    if (rc != 0) {
        return rc;
    }
    /* One hole is the probed let init. Other counts stay. */
    if (ta == 1 && arena != 0 && init_ref > 0) {
        if (s476_index_expr_hole_units_c(arena, init_ref) == 1) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta) != 0) {
                return -1;
            }
        }
    }
    return 0;
}
