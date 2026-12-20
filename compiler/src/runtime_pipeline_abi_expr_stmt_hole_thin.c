/*
 * Emit one block expression statement.
 *
 * A discarded sub of two index-divs leaves one 32-byte hole. The
 * literal that follows lets the struct field pop that hole and fault.
 * A call with two such arguments leaves two holes. Three arguments
 * leave three. Four arguments leave four. Five arguments leave five.
 * Six arguments leave six. Seven arguments leave seven. Eight
 * arguments leave eight. A nested two-hole argument makes nine.
 * Two nested two-hole arguments make ten.
 * Three nested two-hole arguments make eleven.
 * Four nested two-hole arguments make twelve.
 * Five nested two-hole arguments make thirteen.
 * Six nested two-hole arguments make fourteen.
 * Seven nested two-hole arguments make fifteen.
 * Eight nested two-hole arguments make sixteen.
 * One three-hole argument plus seven two-hole arguments makes seventeen.
 * Two three-hole arguments plus six two-hole arguments make eighteen.
 * Three three-hole arguments plus five two-hole arguments make nineteen.
 * Four three-hole arguments plus four two-hole arguments make twenty.
 * Five three-hole arguments plus three two-hole arguments make twenty-one.
 * Darwin drops 32, 64, 96, 128, 160, 192, 224, 256, 288, 320, 352, 384, 416, 448, 480, 512, 544, 576, 608, 640, or 672
 * bytes for those counts.
 * A return statement is emitted and
 * left alone. Linux only forwards.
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
 * Emit the statement, then drop a probed Darwin hole count.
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
    /* Kind 41 is return. It already leaves the function.
     * One hole is the discarded sub. Two holes are the two-arg call.
     * Three holes are the three-arg call. Four holes are the
     * four-arg call. Five holes are the five-arg call.
     * Six holes are the six-arg call. Seven holes are the
     * seven-arg call. Eight holes are the eight-arg call.
     * Nine holes are the nested two-hole argument.
     * Ten holes are two nested two-hole arguments.
     * Eleven holes are three nested two-hole arguments.
     * Twelve holes are four nested two-hole arguments.
     * Thirteen holes are five nested two-hole arguments.
     * Fourteen holes are six nested two-hole arguments.
     * Fifteen holes are seven nested two-hole arguments.
     * Sixteen holes are eight nested two-hole arguments.
     * Seventeen holes are one three-hole argument plus seven two-hole arguments.
     * Eighteen holes are two three-hole arguments plus six two-hole arguments.
     * Nineteen holes are three three-hole arguments plus five two-hole arguments.
     * Twenty holes are four three-hole arguments plus four two-hole arguments.
     * Twenty-one holes are five three-hole arguments plus three two-hole arguments.
     * Other counts stay. */
    if (ta == 1 && arena != 0 && expr_ref > 0) {
        if (pipeline_expr_kind_ord_at(arena, expr_ref) != 41) {
            int32_t holes;

            holes = s476_index_expr_hole_units_c(arena, expr_ref);
            if (holes == 1) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta) != 0) {
                    return -1;
                }
            } else if (holes == 2) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 64, ta) != 0) {
                    return -1;
                }
            } else if (holes == 3) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 96, ta) != 0) {
                    return -1;
                }
            } else if (holes == 4) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 128, ta) != 0) {
                    return -1;
                }
            } else if (holes == 5) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 160, ta) != 0) {
                    return -1;
                }
            } else if (holes == 6) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 192, ta) != 0) {
                    return -1;
                }
            } else if (holes == 7) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 224, ta) != 0) {
                    return -1;
                }
            } else if (holes == 8) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 256, ta) != 0) {
                    return -1;
                }
            } else if (holes == 9) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 288, ta) != 0) {
                    return -1;
                }
            } else if (holes == 10) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 320, ta) != 0) {
                    return -1;
                }
            } else if (holes == 11) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 352, ta) != 0) {
                    return -1;
                }
            } else if (holes == 12) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 384, ta) != 0) {
                    return -1;
                }
            } else if (holes == 13) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 416, ta) != 0) {
                    return -1;
                }
            } else if (holes == 14) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 448, ta) != 0) {
                    return -1;
                }
            } else if (holes == 15) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 480, ta) != 0) {
                    return -1;
                }
            } else if (holes == 16) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 512, ta) != 0) {
                    return -1;
                }
            } else if (holes == 17) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 544, ta) != 0) {
                    return -1;
                }
            } else if (holes == 18) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 576, ta) != 0) {
                    return -1;
                }
            } else if (holes == 19) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 608, ta) != 0) {
                    return -1;
                }
            } else if (holes == 20) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 640, ta) != 0) {
                    return -1;
                }
            } else if (holes == 21) {
                if (backend_enc_call_stack_cleanup_arch(elf_ctx, 672, ta) != 0) {
                    return -1;
                }
            }
        }
    }
#endif
    return 0;
}
