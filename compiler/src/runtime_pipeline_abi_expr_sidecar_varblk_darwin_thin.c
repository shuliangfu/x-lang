/*
 * s414: Darwin tip glue_fill_var_block_refs_c and glue_var_blk_walk_expr.
 * Authority: compiler/src/runtime_pipeline_abi_expr_sidecar_thin.x
 * glue_var_blk_walk_expr (kind arms before the AS slot) and
 * glue_fill_var_block_refs_c (iterative 256-slot block stack).
 * The egg inlines the walk inside fill. That walk reads the AS slot
 * before kind 46 and recurses when the slot is only > 0, so a nested
 * array literal `[[1, 2], [3, 4]]` never returns (SIGSEGV). Linux
 * tip-peels the thin .x. This object is the same order for Darwin
 * first-wins. Do not edit the .x. Do not host-cc the whole sidecar.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

enum {
    S414_ARENA_NUM_BLOCKS = 8,
    S414_B_NUM_LOOPS = 24,
    S414_B_NUM_FOR_LOOPS = 32,
    S414_B_NUM_IF_STMTS = 40,
    S414_B_NUM_REGIONS = 48,
    S414_E_BLOCK_REF = 316
};

extern int32_t pipe_load_i32_le(void *base, int32_t off);
extern void pipe_store_i32_le(void *base, int32_t off, int32_t v);
extern void *pipeline_arena_expr_ptr(void *a, int32_t ref);
extern void *pipeline_arena_block_ptr(void *a, int32_t ref);
extern int32_t pipeline_expr_kind_ord_at(void *a, int32_t er);
extern int32_t pipeline_expr_binop_left_ref_at(void *a, int32_t er);
extern int32_t pipeline_expr_binop_right_ref_at(void *a, int32_t er);
extern int32_t pipeline_expr_unary_operand_ref_at(void *a, int32_t er);
extern int32_t pipeline_expr_field_access_base_ref(void *a, int32_t er);
extern int32_t pipeline_expr_array_lit_num_elems_at(void *a, int32_t er);
extern int32_t pipeline_expr_array_lit_elem_ref(void *a, int32_t er, int32_t i);
extern int32_t pipeline_expr_struct_lit_num_fields(void *a, int32_t er);
extern int32_t pipeline_expr_struct_lit_init_ref(void *a, int32_t er, int32_t i);
extern int32_t pipeline_expr_index_base_ref(void *a, int32_t er);
extern int32_t pipeline_expr_index_index_ref(void *a, int32_t er);
extern int32_t pipeline_expr_call_num_args_at(void *a, int32_t er);
extern int32_t pipeline_expr_call_arg_ref(void *a, int32_t er, int32_t i);
extern int32_t pipeline_expr_as_operand_ref_at(void *a, int32_t er);
extern int32_t ast_ast_block_num_expr_stmts(void *a, int32_t br);
extern int32_t pipeline_block_expr_stmt_ref(void *a, int32_t br, int32_t i);
extern int32_t ast_ast_block_final_expr_ref(void *a, int32_t br);
extern int32_t ast_ast_block_num_lets(void *a, int32_t br);
extern int32_t pipeline_block_let_init_ref(void *a, int32_t br, int32_t i);
extern int32_t ast_ast_block_num_consts(void *a, int32_t br);
extern int32_t pipeline_block_const_init_ref(void *a, int32_t br, int32_t i);
extern int32_t pipeline_block_while_body_ref(void *a, int32_t br, int32_t i);
extern int32_t pipeline_block_for_body_ref(void *a, int32_t br, int32_t i);
extern int32_t pipeline_block_if_then_body_ref(void *a, int32_t br, int32_t i);
extern int32_t pipeline_block_if_else_body_ref(void *a, int32_t br, int32_t i);
extern int32_t pipeline_block_region_body_ref(void *a, int32_t br, int32_t i);

static int32_t s414_load(void *p, int32_t off) {
    if (p == 0) {
        return 0;
    }
    return pipe_load_i32_le(p, off);
}

static void s414_store(void *p, int32_t off, int32_t v) {
    if (p == 0) {
        return;
    }
    pipe_store_i32_le(p, off, v);
}

static void *s414_expr(void *a, int32_t ref) {
    if (a == 0 || ref <= 0) {
        return 0;
    }
    return pipeline_arena_expr_ptr(a, ref);
}

static int32_t s414_walk_child(int32_t l, int32_t er) {
    return l > 0 && l != er;
}

/* Kind arms run before the AS getter. A stale AS slot that names this
 * same expr must not recurse. noinline keeps a T symbol so a caller
 * that is not fill does not bind a missing egg walk. */
__attribute__((noinline, used))
void glue_var_blk_walk_expr(void *a, int32_t er, int32_t blk) {
    int32_t ko;
    int32_t l;
    int32_t i;
    int32_t n;
    void *ex;

    if (a == 0 || er <= 0) {
        return;
    }
    ko = pipeline_expr_kind_ord_at(a, er);
    if (ko == 3) {
        ex = s414_expr(a, er);
        if (ex != 0 && s414_load(ex, S414_E_BLOCK_REF) == 0) {
            s414_store(ex, S414_E_BLOCK_REF, blk);
        }
        return;
    }
    if ((ko >= 4 && ko <= 21) || (ko >= 28 && ko <= 38)) {
        l = pipeline_expr_binop_left_ref_at(a, er);
        if (s414_walk_child(l, er)) {
            glue_var_blk_walk_expr(a, l, blk);
        }
        l = pipeline_expr_binop_right_ref_at(a, er);
        if (s414_walk_child(l, er)) {
            glue_var_blk_walk_expr(a, l, blk);
        }
        return;
    }
    if (ko == 22 || ko == 23 || ko == 24 || ko == 41 || ko == 50 || ko == 51) {
        l = pipeline_expr_unary_operand_ref_at(a, er);
        if (s414_walk_child(l, er)) {
            glue_var_blk_walk_expr(a, l, blk);
        }
        return;
    }
    if (ko == 44) {
        l = pipeline_expr_field_access_base_ref(a, er);
        if (s414_walk_child(l, er)) {
            glue_var_blk_walk_expr(a, l, blk);
        }
        return;
    }
    if (ko == 46) {
        n = pipeline_expr_array_lit_num_elems_at(a, er);
        i = 0;
        while (i < n) {
            l = pipeline_expr_array_lit_elem_ref(a, er, i);
            if (s414_walk_child(l, er)) {
                glue_var_blk_walk_expr(a, l, blk);
            }
            i = i + 1;
        }
        return;
    }
    if (ko == 45) {
        n = pipeline_expr_struct_lit_num_fields(a, er);
        i = 0;
        while (i < n) {
            l = pipeline_expr_struct_lit_init_ref(a, er, i);
            if (s414_walk_child(l, er)) {
                glue_var_blk_walk_expr(a, l, blk);
            }
            i = i + 1;
        }
        return;
    }
    if (ko == 47) {
        l = pipeline_expr_index_base_ref(a, er);
        if (s414_walk_child(l, er)) {
            glue_var_blk_walk_expr(a, l, blk);
        }
        l = pipeline_expr_index_index_ref(a, er);
        if (s414_walk_child(l, er)) {
            glue_var_blk_walk_expr(a, l, blk);
        }
        return;
    }
    if (ko == 48 || ko == 49) {
        n = pipeline_expr_call_num_args_at(a, er);
        i = 0;
        while (i < n) {
            l = pipeline_expr_call_arg_ref(a, er, i);
            if (s414_walk_child(l, er)) {
                glue_var_blk_walk_expr(a, l, blk);
            }
            i = i + 1;
        }
        return;
    }
    l = pipeline_expr_as_operand_ref_at(a, er);
    if (s414_walk_child(l, er)) {
        glue_var_blk_walk_expr(a, l, blk);
    }
}

void glue_fill_var_block_refs_c(void *a, int32_t block_ref) {
    int32_t stack_blk[256];
    int32_t sp;
    int32_t cur;
    int32_t i;
    int32_t n;
    int32_t er;
    void *b;
    int32_t wb;
    int32_t fb;
    int32_t tb;
    int32_t eb;
    int32_t rgb;
    int32_t nblocks;

    if (a == 0 || block_ref <= 0) {
        return;
    }
    stack_blk[0] = block_ref;
    sp = 1;
    while (sp > 0) {
        sp = sp - 1;
        cur = stack_blk[sp];
        nblocks = s414_load(a, S414_ARENA_NUM_BLOCKS);
        if (cur <= 0 || cur > nblocks) {
            continue;
        }
        b = pipeline_arena_block_ptr(a, cur);
        if (b == 0) {
            continue;
        }
        n = ast_ast_block_num_expr_stmts(a, cur);
        i = 0;
        while (i < n) {
            er = pipeline_block_expr_stmt_ref(a, cur, i);
            glue_var_blk_walk_expr(a, er, cur);
            i = i + 1;
        }
        er = ast_ast_block_final_expr_ref(a, cur);
        if (er > 0) {
            glue_var_blk_walk_expr(a, er, cur);
        }
        n = ast_ast_block_num_lets(a, cur);
        i = 0;
        while (i < n) {
            er = pipeline_block_let_init_ref(a, cur, i);
            glue_var_blk_walk_expr(a, er, cur);
            i = i + 1;
        }
        n = ast_ast_block_num_consts(a, cur);
        i = 0;
        while (i < n) {
            er = pipeline_block_const_init_ref(a, cur, i);
            glue_var_blk_walk_expr(a, er, cur);
            i = i + 1;
        }
        n = s414_load(b, S414_B_NUM_LOOPS);
        i = 0;
        while (i < n) {
            wb = pipeline_block_while_body_ref(a, cur, i);
            if (wb > 0 && sp < 256) {
                stack_blk[sp] = wb;
                sp = sp + 1;
            }
            i = i + 1;
        }
        n = s414_load(b, S414_B_NUM_FOR_LOOPS);
        i = 0;
        while (i < n) {
            fb = pipeline_block_for_body_ref(a, cur, i);
            if (fb > 0 && sp < 256) {
                stack_blk[sp] = fb;
                sp = sp + 1;
            }
            i = i + 1;
        }
        n = s414_load(b, S414_B_NUM_IF_STMTS);
        i = 0;
        while (i < n) {
            tb = pipeline_block_if_then_body_ref(a, cur, i);
            if (tb > 0 && sp < 256) {
                stack_blk[sp] = tb;
                sp = sp + 1;
            }
            eb = pipeline_block_if_else_body_ref(a, cur, i);
            if (eb > 0 && sp < 256) {
                stack_blk[sp] = eb;
                sp = sp + 1;
            }
            i = i + 1;
        }
        n = s414_load(b, S414_B_NUM_REGIONS);
        i = 0;
        while (i < n) {
            rgb = pipeline_block_region_body_ref(a, cur, i);
            if (rgb > 0 && sp < 256) {
                stack_blk[sp] = rgb;
                sp = sp + 1;
            }
            i = i + 1;
        }
    }
}
