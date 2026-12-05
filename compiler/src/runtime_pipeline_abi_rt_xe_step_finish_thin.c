/* s332: official rt_xe_step_finish typool body drops work_p_get /
 * work_z_get / work_i_get / xlang_pipeline_run_x_pipeline_large_stack /
 * outbuf_len / outbuf_data / get_module_num_funcs /
 * report_precise_parse_failure — locals stay 0 → out_len==0 →
 * rt_xe_diag(path=0, 4, 9, 10) return 1. After s331, build -E clears
 * prerun and stops here. Authority rt_run_x_emit.x:1043. Broken T
 * ~988B → whole-function Darwin host-cc LINK_WINNERS first-wins
 * (same class as s327-s331). Proven: large_stack never hit; diag
 * args 0/4/9/10. Do not invent check CHK001 as this UNIQUE unless
 * pinned. Do not unwind s285, s295 G.7, s307-s331.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <string.h>

#if defined(__APPLE__)
uint8_t *driver_x_emit_work_p_get(int32_t i);
int32_t driver_x_emit_work_i_get(int32_t i);
size_t driver_x_emit_work_z_get(int32_t i);
void driver_typeck_ndep_set(int32_t n);
void pipeline_set_dep_slots(uint8_t *arenas, uint8_t *modules);
void driver_dep_seed_slots(uint8_t *arenas, uint8_t *modules, int32_t n);
void codegen_set_dep_slots_for_x_pipeline(uint8_t *mods, uint8_t *paths,
                                          int32_t n);
uint8_t *driver_ptr_table_get(uint8_t *t, int32_t i);
void driver_typeck_dep_ptrs_set(int32_t j, uint8_t *mod, uint8_t *arena);
int32_t xlang_pipeline_run_x_pipeline_large_stack(uint8_t *module,
                                                  uint8_t *arena,
                                                  uint8_t *src, size_t src_len,
                                                  uint8_t *out_buf,
                                                  uint8_t *pctx);
int32_t driver_codegen_outbuf_len(uint8_t *p);
uint8_t *driver_codegen_outbuf_data(uint8_t *p);
void driver_print_x_smoke_summary(uint8_t *module, size_t codegen_len);
int32_t driver_x_emit_fwrite_stdout(uint8_t *data, int32_t len);
int32_t driver_get_module_num_funcs(uint8_t *m);
int32_t runtime_report_precise_parse_failure_if_known(uint8_t *input_path,
                                                      uint8_t *src,
                                                      size_t src_len);
void rt_xe_diag(uint8_t *path, int32_t kind_fn, int32_t code_fn, int32_t msg_fn);

static int32_t wp_path(void) { return 0; }
static int32_t wp_src(void) { return 1; }
static int32_t wp_arena(void) { return 3; }
static int32_t wp_module(void) { return 4; }
static int32_t wp_dpath(void) { return 7; }
static int32_t wp_dar(void) { return 9; }
static int32_t wp_dmod(void) { return 10; }
static int32_t wp_out(void) { return 11; }
static int32_t wp_pctx(void) { return 12; }
static int32_t wi_ndeps(void) { return 2; }
static int32_t wi_asm(void) { return 3; }
static int32_t wz_slen(void) { return 0; }
static int32_t wz_asz(void) { return 2; }
static int32_t wz_msz(void) { return 3; }

int32_t rt_xe_step_finish(void) {
  uint8_t *path;
  uint8_t *src;
  size_t src_len;
  uint8_t *arena;
  uint8_t *module;
  size_t asz;
  size_t msz;
  int32_t n_deps;
  int32_t asm_d;
  uint8_t *da;
  uint8_t *dm;
  uint8_t *dp;
  uint8_t *out_buf;
  uint8_t *pctx;
  int32_t j;
  int32_t ec;
  int32_t out_len;
  uint8_t *out_data;
  int32_t rc;

  path = driver_x_emit_work_p_get(wp_path());
  src = driver_x_emit_work_p_get(wp_src());
  src_len = driver_x_emit_work_z_get(wz_slen());
  arena = driver_x_emit_work_p_get(wp_arena());
  module = driver_x_emit_work_p_get(wp_module());
  asz = driver_x_emit_work_z_get(wz_asz());
  msz = driver_x_emit_work_z_get(wz_msz());
  n_deps = driver_x_emit_work_i_get(wi_ndeps());
  asm_d = driver_x_emit_work_i_get(wi_asm());
  da = driver_x_emit_work_p_get(wp_dar());
  dm = driver_x_emit_work_p_get(wp_dmod());
  dp = driver_x_emit_work_p_get(wp_dpath());
  out_buf = driver_x_emit_work_p_get(wp_out());
  pctx = driver_x_emit_work_p_get(wp_pctx());

  if (asm_d != 0) {
    driver_typeck_ndep_set(0);
    pipeline_set_dep_slots(da, dm);
    driver_dep_seed_slots(0, 0, 0);
    codegen_set_dep_slots_for_x_pipeline(0, 0, 0);
  } else {
    driver_typeck_ndep_set(n_deps);
    j = 0;
    while (j < n_deps) {
      driver_typeck_dep_ptrs_set(j, driver_ptr_table_get(dm, j),
                                 driver_ptr_table_get(da, j));
      j = j + 1;
    }
    pipeline_set_dep_slots(da, dm);
    driver_dep_seed_slots(da, dm, n_deps);
    codegen_set_dep_slots_for_x_pipeline(dm, dp, n_deps);
    pipeline_set_dep_slots(da, dm);
  }

  memset(arena, 0, asz);
  memset(module, 0, msz);
  ec = xlang_pipeline_run_x_pipeline_large_stack(module, arena, src, src_len,
                                                 out_buf, pctx);
  out_len = driver_codegen_outbuf_len(out_buf);
  out_data = driver_codegen_outbuf_data(out_buf);

  if (ec == 0) {
    if (out_len > 0) {
      driver_print_x_smoke_summary(module, (size_t)out_len);
      driver_x_emit_fwrite_stdout(out_data, out_len);
      return 0;
    }
    rc = driver_get_module_num_funcs(module);
    if (rc <= 0) {
      rc = runtime_report_precise_parse_failure_if_known(path, src, src_len);
      if (rc == 0) {
        rt_xe_diag(path, 4, 9, 10);
      }
      return 1;
    }
    rt_xe_diag(path, 5, 10, 11);
    return 1;
  }
  rt_xe_diag(path, 3, 3, 9);
  return 1;
}
#endif
