/* s337: official rt_cp_step_read_pp typool body drops
 * path = driver_parsed_work_p_get(pp_path()) and
 * runtime_read_file_malloc / xlang_preprocess_with_path — path/raw stay 0,
 * so it hits raw==0 → rt_cp_diag + return 1. After s336, check enters this
 * step and still CHK001. Authority rt_run_compiler_parsed.x:573. Broken T
 * ~440B → whole-function Darwin host-cc LINK_WINNERS first-wins (same class
 * as s328 rt_xe_step_read_pp, separate check-lane face). Do not invent
 * diag_snap_load_usize as this UNIQUE. Do not unwind s285, s295 G.7,
 * s307-s336. Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdlib.h>

#if defined(__APPLE__)

uint8_t *driver_parsed_work_p_get(int32_t i);
void driver_parsed_work_p_set(int32_t i, uint8_t *v);
int32_t driver_parsed_work_i_get(int32_t i);
void driver_parsed_work_z_set(int32_t i, size_t v);
uint8_t *runtime_read_file_malloc(uint8_t *path, size_t *out_len);
uint8_t *xlang_preprocess_with_path(uint8_t *data, size_t len, uint8_t *path,
                                    uint8_t *defines, int32_t n_defines,
                                    size_t *out_len);
void pipeline_diag_emitted_reset(void);
int32_t pipeline_diag_emitted_get(void);
void diag_set_file(uint8_t *path, uint8_t *src, size_t len);
void rt_cp_diag(uint8_t *path, int32_t kind_fn, int32_t code_fn, int32_t msg_fn);
void driver_parsed_maybe_dump_prep(uint8_t *path, uint8_t *src, size_t len);

static int32_t pp_path(void) { return 0; }
static int32_t pp_src(void) { return 1; }
static int32_t pp_defs(void) { return 22; }
static int32_t pi_ndef(void) { return 6; }
static int32_t pz_slen(void) { return 0; }

int32_t rt_cp_step_read_pp(void) {
  uint8_t *path;
  uint8_t *raw;
  size_t raw_len;
  uint8_t *src;
  size_t src_len;
  int32_t em;
  int32_t ndef;
  uint8_t *defs;

  path = driver_parsed_work_p_get(pp_path());
  raw_len = 0;
  raw = runtime_read_file_malloc(path, &raw_len);
  ndef = driver_parsed_work_i_get(pi_ndef());
  defs = driver_parsed_work_p_get(pp_defs());
  if (raw == 0) {
    rt_cp_diag(path, 1, 1, 1);
    return 1;
  }
  pipeline_diag_emitted_reset();
  src_len = 0;
  src = xlang_preprocess_with_path(raw, raw_len, path, defs, ndef, &src_len);
  free(raw);
  if (src == 0) {
    em = pipeline_diag_emitted_get();
    if (em == 0) {
      rt_cp_diag(path, 2, 2, 2);
    }
    return 1;
  }
  diag_set_file(path, src, src_len);
  driver_parsed_work_p_set(pp_src(), src);
  driver_parsed_work_z_set(pz_slen(), src_len);
  driver_parsed_maybe_dump_prep(path, src, src_len);
  return 0;
}

#endif /* __APPLE__ */
