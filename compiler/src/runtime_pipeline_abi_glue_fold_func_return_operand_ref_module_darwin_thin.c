/* s382: Darwin tip glue_fold_func_return_operand_ref_module.
 * Authority: compiler/src/asm/backend_try_inline_dispatch.x
 * glue_fold_func_return_operand_ref_module.
 * The linked while (ei < nes) calls ast_ast_block_expr_stmt_ref, then
 * branches back to the compare. ei, found, and op_ref are never stored.
 * add(20, 22) -o sits in that loop.
 * This twin keeps ei = ei + 1 and the found / op_ref stores.
 * Do not re-fold s368-s381.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

#if defined(__APPLE__)

extern int32_t pipeline_module_func_body_ref_at(uint8_t *mod, int32_t fi);
extern int32_t pipeline_asm_block_final_expr_ref_at(uint8_t *arena, int32_t block_ref);
extern int32_t pipeline_expr_kind_ord_at(uint8_t *arena, int32_t expr_ref);
extern int32_t pipeline_expr_unary_operand_ref_at(uint8_t *arena, int32_t expr_ref);
extern int32_t ast_ast_block_num_expr_stmts(uint8_t *arena, int32_t block_ref);
extern int32_t ast_ast_block_expr_stmt_ref(uint8_t *arena, int32_t block_ref, int32_t index);

int32_t glue_fold_func_return_operand_ref_module(uint8_t *arena, uint8_t *mod, int32_t fi) {
    int32_t body_ref;
    int32_t fin;
    int32_t op_e;
    int32_t nes;
    int32_t found;
    int32_t op_ref;
    int32_t ei;
    int32_t er;

    if (arena == 0) {
        return 0;
    }
    if (mod == 0) {
        return 0;
    }
    if (fi < 0) {
        return 0;
    }
    body_ref = pipeline_module_func_body_ref_at(mod, fi);
    if (body_ref <= 0) {
        return 0;
    }
    fin = pipeline_asm_block_final_expr_ref_at(arena, body_ref);
    if (fin != 0) {
        if (pipeline_expr_kind_ord_at(arena, fin) == 41) {
            op_e = pipeline_expr_unary_operand_ref_at(arena, fin);
            if (op_e != 0) {
                return op_e;
            }
        }
        return fin;
    }
    nes = ast_ast_block_num_expr_stmts(arena, body_ref);
    found = 0;
    op_ref = 0;
    ei = 0;
    while (ei < nes) {
        er = ast_ast_block_expr_stmt_ref(arena, body_ref, ei);
        if (er > 0) {
            if (pipeline_expr_kind_ord_at(arena, er) == 41) {
                op_e = pipeline_expr_unary_operand_ref_at(arena, er);
                if (op_e != 0) {
                    found = found + 1;
                    op_ref = op_e;
                }
            }
        }
        ei = ei + 1;
    }
    if (found == 1) {
        return op_ref;
    }
    return 0;
}

#endif
