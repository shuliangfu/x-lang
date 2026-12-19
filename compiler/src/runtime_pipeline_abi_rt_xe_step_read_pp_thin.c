/* s328: official rt_xe_step_read_pp typool body drops
 * path = driver_x_emit_work_p_get(wp_path()) and
 * runtime_read_file_malloc / xlang_preprocess_with_path — path/raw stay 0,
 * so it calls rt_xe_diag(null,…) and returns 1. After s327, build -E enters
 * this step and still fails. Authority rt_run_x_emit.x:528. Broken T ~400B
 * → whole-function Darwin host-cc LINK_WINNERS first-wins (same class as
 * s327 driver_run_x_emit_c). Do not invent check CHK001 as this UNIQUE
 * unless pinned. Do not unwind s285, s295 G.7, s307-s327.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdlib.h>

#if defined(__APPLE__)
uint8_t *driver_x_emit_work_p_get(int32_t i);
void driver_x_emit_work_p_set(int32_t i, uint8_t *v);
void driver_x_emit_work_z_set(int32_t i, size_t v);
uint8_t *runtime_read_file_malloc(uint8_t *path, size_t *out_len);
uint8_t *xlang_preprocess_with_path(uint8_t *data, size_t len, uint8_t *path,
                                    uint8_t *defines, int32_t n_defines,
                                    size_t *out_len);
void pipeline_diag_emitted_reset(void);
int32_t pipeline_diag_emitted_get(void);
void diag_set_file(uint8_t *path, uint8_t *src, size_t len);
void rt_xe_diag(uint8_t *path, int32_t kind_fn, int32_t code_fn, int32_t msg_fn);

static int32_t wp_path(void) { return 0; }
static int32_t wp_src(void) { return 1; }
static int32_t wz_slen(void) { return 0; }

int32_t rt_xe_step_read_pp(void) {
  uint8_t *path;
  uint8_t *raw;
  size_t raw_len;
  uint8_t *src;
  size_t src_len;
  int32_t rc;

  path = driver_x_emit_work_p_get(wp_path());
  raw_len = 0;
  raw = runtime_read_file_malloc(path, &raw_len);
  if (raw == 0) {
    rt_xe_diag(path, 1, 1, 1);
    return 1;
  }
  pipeline_diag_emitted_reset();
  src_len = 0;
  src = xlang_preprocess_with_path(raw, raw_len, path, 0, 0, &src_len);
  free(raw);
  if (src == 0) {
    rc = pipeline_diag_emitted_get();
    if (rc == 0) {
      rt_xe_diag(path, 2, 2, 2);
    }
    return 1;
  }
  driver_x_emit_work_p_set(wp_src(), src);
  driver_x_emit_work_z_set(wz_slen(), src_len);
  diag_set_file(path, src, src_len);
  return 0;
}
#endif
