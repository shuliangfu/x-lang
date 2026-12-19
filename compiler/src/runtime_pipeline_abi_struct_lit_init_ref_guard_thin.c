/* s356 kept the note743y.6.7 cycle guard (init_ref == expr_ref → 0).
 * s401: the demoted bag's field_at asks an unlabeled sidecar copy.
 * That copy returns null for `Pair { a: 7, b: 1 }`, so init_ref is 0
 * and win_emit returns -1 (CG002). The live arena sidecar for the same
 * lit has glen 2, field base 0, and num_fields 2.
 * This body calls the linked arena_sidecar_get, pipeline_arena_expr_ptr,
 * grow_vec_at, and pipe_load_i32_le, then keeps the s356 cycle guard.
 * Authority: runtime_pipeline_abi_expr_sidecar_thin.x
 * pipeline_expr_struct_lit_init_ref and expr_struct_lit_field_at.
 * Do not edit the .x. Do not re-fold s395-s400.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern void *arena_sidecar_get(void *key, int32_t create);
extern void *pipeline_arena_expr_ptr(void *a, int32_t ref);
extern void *grow_vec_at(void *v, int32_t idx);
extern int32_t pipe_load_i32_le(void *p, int32_t off);

enum {
    S401_FIELD_BASE = 1180,
    S401_NUM_FIELDS = 1184,
    S401_FIELDS_OFF = 720,
    S401_GV_LEN = 12,
    S401_INIT_REF = 260
};

int32_t pipeline_expr_struct_lit_init_ref(uint8_t *a, int32_t expr_ref, int32_t j) {
    uint8_t *sc;
    uint8_t *ex;
    uint8_t *fe;
    uint8_t *gv;
    int32_t abs;
    int32_t nf;
    int32_t glen;
    int32_t init_ref;

    if (a == 0 || expr_ref <= 0 || j < 0) {
        return 0;
    }
    sc = (uint8_t *)arena_sidecar_get(a, 0);
    ex = (uint8_t *)pipeline_arena_expr_ptr(a, expr_ref);
    if (sc == 0 || ex == 0) {
        return 0;
    }
    abs = pipe_load_i32_le(ex, S401_FIELD_BASE) + j;
    nf = pipe_load_i32_le(ex, S401_NUM_FIELDS);
    gv = sc + S401_FIELDS_OFF;
    glen = pipe_load_i32_le(gv, S401_GV_LEN);
    if (j >= nf) {
        return 0;
    }
    if (abs >= glen) {
        return 0;
    }
    fe = (uint8_t *)grow_vec_at(gv, abs);
    if (fe == 0) {
        return 0;
    }
    init_ref = pipe_load_i32_le(fe, S401_INIT_REF);
    if (init_ref == expr_ref) {
        return 0;
    }
    return init_ref;
}
