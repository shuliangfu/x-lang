/*
 * s414: Darwin tip pipeline_expr_append_array_lit_elem and
 * pipeline_expr_array_lit_elem_ref.
 * Authority: compiler/src/runtime_pipeline_abi_expr_sidecar_thin.x
 * The egg append stores the next element at base+index. A nested
 * literal appends into that same table first, so the parent write
 * replaces the child with the child expr. typeck_check_expr_array_lit
 * then calls elem_ref and checks that same array forever (SIGSEGV).
 * This append moves the parent's existing refs to the tail before the
 * store. elem_ref returns 0 when the slot names the parent.
 * Do not edit the .x. Do not host-cc the whole sidecar.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

enum {
    S414_GV_LEN = 12,
    S414_SC_ARRAY_ELEMS = 752,
    S414_E_ELEM_BASE = 1188,
    S414_E_NUM_ELEMS = 1192
};

extern void *arena_sidecar_get(void *key, int32_t create);
extern void *pipeline_arena_expr_ptr(void *a, int32_t ref);
extern void *grow_vec_at(void *v, int32_t idx);
extern int32_t grow_vec_push(void *v);
extern int32_t pipe_load_i32_le(void *p, int32_t off);
extern void pipe_store_i32_le(void *p, int32_t off, int32_t v);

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

static int32_t s414_gv_len(uint8_t *gv) {
    if (gv == 0) {
        return 0;
    }
    return pipe_load_i32_le(gv, S414_GV_LEN);
}

static int32_t s414_gv_ensure_abs(uint8_t *gv, int32_t abs) {
    int32_t rc;

    if (gv == 0) {
        return 0;
    }
    while (s414_gv_len(gv) <= abs) {
        rc = grow_vec_push(gv);
        if (rc < 0) {
            return 0;
        }
    }
    return 1;
}

/* create==0 does not grow. A slot past num_elems or the table length is null. */
static uint8_t *s414_elem_slot(void *a, int32_t expr_ref, int32_t idx, int32_t create) {
    uint8_t *sc;
    uint8_t *ex;
    uint8_t *gv;
    int32_t abs;

    if (a == 0 || expr_ref <= 0 || idx < 0) {
        return 0;
    }
    sc = (uint8_t *)arena_sidecar_get(a, create);
    ex = (uint8_t *)pipeline_arena_expr_ptr(a, expr_ref);
    if (sc == 0 || ex == 0) {
        return 0;
    }
    gv = sc + S414_SC_ARRAY_ELEMS;
    abs = pipe_load_i32_le(ex, S414_E_ELEM_BASE) + idx;
    if (create != 0) {
        if (s414_gv_ensure_abs(gv, abs) == 0) {
            return 0;
        }
    } else {
        if (idx >= pipe_load_i32_le(ex, S414_E_NUM_ELEMS) || abs >= s414_gv_len(gv)) {
            return 0;
        }
    }
    return (uint8_t *)grow_vec_at(gv, abs);
}

int32_t pipeline_expr_array_lit_elem_ref(void *a, int32_t expr_ref, int32_t idx) {
    uint8_t *slot;
    int32_t er;

    slot = s414_elem_slot(a, expr_ref, idx, 0);
    if (slot == 0) {
        return 0;
    }
    er = s414_load(slot, 0);
    if (er == expr_ref) {
        return 0;
    }
    return er;
}

int32_t pipeline_expr_append_array_lit_elem(void *a, int32_t expr_ref, int32_t elem_ref) {
    uint8_t *ex;
    uint8_t *sc;
    uint8_t *slot;
    uint8_t *gv;
    uint8_t *src;
    uint8_t *dst;
    int32_t idx;
    int32_t old_base;
    int32_t new_base;
    int32_t slot_i;
    int32_t val;

    if (a == 0 || expr_ref <= 0) {
        return -1;
    }
    sc = (uint8_t *)arena_sidecar_get(a, 1);
    ex = (uint8_t *)pipeline_arena_expr_ptr(a, expr_ref);
    if (sc == 0 || ex == 0) {
        return -1;
    }
    gv = sc + S414_SC_ARRAY_ELEMS;
    idx = s414_load(ex, S414_E_NUM_ELEMS);
    if (idx == 0) {
        s414_store(ex, S414_E_ELEM_BASE, s414_gv_len(gv));
    } else {
        old_base = s414_load(ex, S414_E_ELEM_BASE);
        new_base = s414_gv_len(gv);
        /* Child literals already consumed base+idx. Move our run to the tail. */
        if (old_base + idx != new_base) {
            slot_i = 0;
            while (slot_i < idx) {
                if (s414_gv_ensure_abs(gv, new_base + slot_i) == 0) {
                    return -1;
                }
                src = (uint8_t *)grow_vec_at(gv, old_base + slot_i);
                dst = (uint8_t *)grow_vec_at(gv, new_base + slot_i);
                if (src == 0 || dst == 0) {
                    return -1;
                }
                val = s414_load(src, 0);
                s414_store(dst, 0, val);
                slot_i = slot_i + 1;
            }
            s414_store(ex, S414_E_ELEM_BASE, new_base);
        }
    }
    slot = s414_elem_slot(a, expr_ref, idx, 1);
    if (slot == 0) {
        return -1;
    }
    s414_store(slot, 0, elem_ref);
    s414_store(ex, S414_E_NUM_ELEMS, idx + 1);
    return idx;
}
