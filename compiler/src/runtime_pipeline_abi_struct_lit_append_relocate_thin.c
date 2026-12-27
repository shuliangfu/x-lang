/* Darwin first-wins for pipeline_expr_append_struct_lit_field.
 * Authority text: runtime_pipeline_abi_expr_sidecar_thin.x
 * (the glen != base+idx move). The egg body in
 * src/runtime_pipeline_abi.o only sets field_base when num_fields
 * is 0, so a second nested struct lit writes its first field into
 * the next parent slot and the parent append then overwrites it.
 * The cycle guard turns that self-ref into 0 and win_emit returns
 * -1 (CG002 on two nested STRUCT_LITs). Linux tip-peel already
 * keep-globals the .x. This host-cc is the Darwin link of that
 * same move. Do not add a second append. PLATFORM: MACOS|DARWIN.
 */
#include <stdint.h>
#include <string.h>

extern void *arena_sidecar_get(void *key, int32_t create);
extern void *pipeline_arena_expr_ptr(void *a, int32_t ref);
extern void *grow_vec_at(void *v, int32_t idx);
extern int32_t grow_vec_push(void *v);
extern int32_t pipe_load_i32_le(void *p, int32_t off);
extern void pipe_store_i32_le(void *p, int32_t off, int32_t v);

enum {
    SL_FIELD_BASE = 1180,
    SL_NUM_FIELDS = 1184,
    SL_FIELDS_OFF = 720,
    SL_GV_LEN = 12,
    SL_NAME_LEN = 256,
    SL_INIT_REF = 260,
    SL_FIELD_SZ = 264
};

static int32_t sl_ensure_abs(uint8_t *gv, int32_t abs_i) {
    int32_t rc;

    while (pipe_load_i32_le(gv, SL_GV_LEN) <= abs_i) {
        rc = grow_vec_push(gv);
        if (rc < 0) {
            return 0;
        }
    }
    return 1;
}

int32_t pipeline_expr_append_struct_lit_field(uint8_t *a, int32_t expr_ref,
                                              uint8_t *name_bytes, int32_t name_len,
                                              int32_t init_ref) {
    uint8_t *sc;
    uint8_t *ex;
    uint8_t *gv;
    uint8_t *fe;
    uint8_t *src;
    uint8_t *dst;
    uint8_t tmp[SL_FIELD_SZ];
    int32_t idx;
    int32_t base;
    int32_t glen;
    int32_t new_base;
    int32_t k;
    int32_t n;
    int32_t abs_i;

    if (a == 0 || expr_ref <= 0) {
        return -1;
    }
    sc = (uint8_t *)arena_sidecar_get(a, 1);
    ex = (uint8_t *)pipeline_arena_expr_ptr(a, expr_ref);
    if (sc == 0 || ex == 0) {
        return -1;
    }
    gv = sc + SL_FIELDS_OFF;
    idx = pipe_load_i32_le(ex, SL_NUM_FIELDS);
    base = pipe_load_i32_le(ex, SL_FIELD_BASE);
    glen = pipe_load_i32_le(gv, SL_GV_LEN);
    if (idx == 0) {
        pipe_store_i32_le(ex, SL_FIELD_BASE, glen);
    } else if (glen != base + idx) {
        /* Nested lit claimed the slots after this lit's run.
         * Copy this lit's fields to the end before the new write.
         * Take the bytes before push: push may realloc the vec.
         * PLATFORM: SHARED. */
        new_base = glen;
        for (k = 0; k < idx; k++) {
            src = (uint8_t *)grow_vec_at(gv, base + k);
            if (src == 0) {
                return -1;
            }
            memcpy(tmp, src, SL_FIELD_SZ);
            if (sl_ensure_abs(gv, new_base + k) == 0) {
                return -1;
            }
            dst = (uint8_t *)grow_vec_at(gv, new_base + k);
            if (dst == 0) {
                return -1;
            }
            memcpy(dst, tmp, SL_FIELD_SZ);
        }
        pipe_store_i32_le(ex, SL_FIELD_BASE, new_base);
    }
    idx = pipe_load_i32_le(ex, SL_NUM_FIELDS);
    base = pipe_load_i32_le(ex, SL_FIELD_BASE);
    abs_i = base + idx;
    if (sl_ensure_abs(gv, abs_i) == 0) {
        return -1;
    }
    fe = (uint8_t *)grow_vec_at(gv, abs_i);
    if (fe == 0) {
        return -1;
    }
    memset(fe, 0, SL_FIELD_SZ);
    n = name_len;
    if (n < 0) {
        n = 0;
    }
    if (n > 255) {
        n = 255;
    }
    if (name_bytes != 0 && n > 0) {
        memcpy(fe, name_bytes, (size_t)n);
    }
    pipe_store_i32_le(fe, SL_NAME_LEN, n);
    pipe_store_i32_le(fe, SL_INIT_REF, init_ref);
    pipe_store_i32_le(ex, SL_NUM_FIELDS, idx + 1);
    return idx;
}
