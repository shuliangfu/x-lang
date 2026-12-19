/* s329: official rt_xe_step_parse typool body drops work_p_get /
 * work_z_get / pipeline_sizeof_* / malloc / driver_parse_into_buf_rc —
 * arena/module/src stay 0 → early rt_xe_diag return 1. After s328,
 * build -E clears read_pp and stops here. Authority rt_run_x_emit.x:569.
 * Broken T ~1048B → whole-function Darwin host-cc LINK_WINNERS first-wins
 * (same class as s327/s328). Do not invent check CHK001 as this UNIQUE
 * unless pinned. Do not unwind s285, s295 G.7, s307-s328.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__APPLE__)
uint8_t *driver_x_emit_work_p_get(int32_t i);
void driver_x_emit_work_p_set(int32_t i, uint8_t *v);
size_t driver_x_emit_work_z_get(int32_t i);
void driver_x_emit_work_z_set(int32_t i, size_t v);
void driver_x_emit_work_i_set(int32_t i, int32_t v);
size_t pipeline_sizeof_arena(void);
size_t pipeline_sizeof_module(void);
void parser_parse_into_init(uint8_t *module, uint8_t *arena);
int32_t driver_parse_into_buf_rc(uint8_t *arena, uint8_t *module, uint8_t *data,
                                 int32_t len, int32_t *out_main_idx);
int32_t runtime_report_precise_parse_failure_if_known(uint8_t *input_path,
                                                      uint8_t *src,
                                                      size_t src_len);
void parser_parse_into_set_main_index(uint8_t *module, int32_t main_idx);
int32_t driver_get_module_num_funcs(uint8_t *m);
int32_t driver_parser_diag_fail_tok_kind(uint8_t *src, size_t len);
int32_t parser_get_module_num_imports(uint8_t *module);
void rt_xe_diag(uint8_t *path, int32_t kind_fn, int32_t code_fn, int32_t msg_fn);

static int32_t wp_path(void) { return 0; }
static int32_t wp_src(void) { return 1; }
static int32_t wp_arena(void) { return 3; }
static int32_t wp_module(void) { return 4; }
static int32_t wz_slen(void) { return 0; }
static int32_t wz_asz(void) { return 2; }
static int32_t wz_msz(void) { return 3; }
static int32_t wi_nimp(void) { return 4; }
static int32_t wi_main(void) { return 5; }

int32_t rt_xe_step_parse(void) {
  uint8_t *path;
  uint8_t *src;
  size_t src_len;
  uint8_t *arena;
  uint8_t *module;
  size_t asz;
  size_t msz;
  int32_t main_idx;
  int32_t pr_ok;
  int32_t rc;
  int32_t fail_tok;

  path = driver_x_emit_work_p_get(wp_path());
  src = driver_x_emit_work_p_get(wp_src());
  src_len = driver_x_emit_work_z_get(wz_slen());
  asz = pipeline_sizeof_arena();
  msz = pipeline_sizeof_module();
  arena = (uint8_t *)malloc(asz);
  module = (uint8_t *)malloc(msz);

  if (arena == 0) {
    rt_xe_diag(0, 3, 5, 3);
    return 1;
  }
  if (module == 0) {
    free(arena);
    rt_xe_diag(0, 3, 5, 3);
    return 1;
  }
  if (src_len > (size_t)2147483647) {
    free(arena);
    free(module);
    rt_xe_diag(path, 3, 7, 4);
    return 1;
  }

  memset(arena, 0, asz);
  memset(module, 0, msz);
  parser_parse_into_init(module, arena);
  main_idx = -1;
  pr_ok = driver_parse_into_buf_rc(arena, module, src, (int32_t)src_len, &main_idx);
  if (pr_ok != 0) {
    rc = runtime_report_precise_parse_failure_if_known(path, src, src_len);
    if (rc != 0) {
      free(arena);
      free(module);
      return 1;
    }
    free(arena);
    free(module);
    rt_xe_diag(path, 4, 9, 5);
    return 1;
  }

  parser_parse_into_set_main_index(module, main_idx);
  rc = driver_get_module_num_funcs(module);
  if (rc <= 0) {
    fail_tok = driver_parser_diag_fail_tok_kind(src, src_len);
    if (fail_tok == 130) {
      free(arena);
      free(module);
      rt_xe_diag(path, 4, 9, 12);
      return 1;
    }
  }

  driver_x_emit_work_p_set(wp_arena(), arena);
  driver_x_emit_work_p_set(wp_module(), module);
  driver_x_emit_work_z_set(wz_asz(), asz);
  driver_x_emit_work_z_set(wz_msz(), msz);
  driver_x_emit_work_i_set(wi_main(), main_idx);
  rc = parser_get_module_num_imports(module);
  driver_x_emit_work_i_set(wi_nimp(), rc);
  return 0;
}
#endif
