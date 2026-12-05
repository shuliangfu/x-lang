/* s344: Darwin product rt_cp_step_parse drops pack loads / sizeof /
 * malloc (~984B). Authority rt_run_compiler_parsed.x:688. Product
 * zero-inits arena/module/src then hits if (arena==0) return 1 — check
 * never parses after s343 try_c restored the path into this step →
 * CHK001. Host-cc twin restores loads + malloc + parse_into_buf_rc +
 * work slot stores. Separate from s329 rt_xe_step_parse (emit lane).
 * Do not re-fold s336/s337/s343. Do not fold STALE LEAF /
 * diag_snap_load_usize / dir_cap hang unless same unique. Does not
 * claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__APPLE__)

uint8_t *driver_parsed_work_p_get(int32_t i);
void driver_parsed_work_p_set(int32_t i, uint8_t *v);
int32_t driver_parsed_work_i_get(int32_t i);
void driver_parsed_work_i_set(int32_t i, int32_t v);
size_t driver_parsed_work_z_get(int32_t i);
void driver_parsed_work_z_set(int32_t i, size_t v);
size_t pipeline_sizeof_arena(void);
size_t pipeline_sizeof_module(void);
void parser_parse_into_init(uint8_t *module, uint8_t *arena);
int32_t driver_parse_into_buf_rc(uint8_t *arena, uint8_t *module, uint8_t *data,
                                 int32_t len, int32_t *out_main_idx);
int32_t runtime_report_precise_parse_failure_if_known(uint8_t *path, uint8_t *src,
                                                      size_t src_len);
int32_t runtime_report_parse_recovery_diagnostics(uint8_t *path, uint8_t *src,
                                                  size_t src_len);
void parser_parse_into_set_main_index(uint8_t *module, int32_t main_idx);
int32_t parser_get_module_num_imports(uint8_t *module);
uint8_t *driver_entry_dir_slot(void);
void xlang_get_entry_dir(uint8_t *path, uint8_t *out, size_t cap);
void pipeline_set_entry_dir(uint8_t *entry);
void rt_cp_diag(uint8_t *path, int32_t kind_fn, int32_t code_fn, int32_t msg_fn);
void ast_pool_arena_release(uint8_t *arena);
void ast_pool_module_release(uint8_t *module);

static int32_t pp_path(void) { return 0; }
static int32_t pp_src(void) { return 1; }
static int32_t pp_arena(void) { return 3; }
static int32_t pp_module(void) { return 4; }
static int32_t pp_entry(void) { return 5; }
static int32_t pz_slen(void) { return 0; }
static int32_t pz_asz(void) { return 1; }
static int32_t pz_msz(void) { return 2; }
static int32_t pi_nimp(void) { return 2; }
static int32_t pi_main(void) { return 3; }

static void release_am(uint8_t *arena, uint8_t *module) {
  if (arena) {
    ast_pool_arena_release(arena);
    free(arena);
  }
  if (module) {
    ast_pool_module_release(module);
    free(module);
  }
}

int32_t rt_cp_step_parse(void) {
  uint8_t *path;
  uint8_t *src;
  size_t src_len;
  size_t asz;
  size_t msz;
  uint8_t *arena;
  uint8_t *module;
  int32_t main_idx;
  int32_t pr;
  int32_t nimp;
  uint8_t *entry;
  int32_t rec_n;

  path = driver_parsed_work_p_get(pp_path());
  src = driver_parsed_work_p_get(pp_src());
  src_len = driver_parsed_work_z_get(pz_slen());
  asz = pipeline_sizeof_arena();
  msz = pipeline_sizeof_module();
  arena = (uint8_t *)malloc(asz);
  module = (uint8_t *)malloc(msz);

  if (arena == 0) {
    release_am(0, module);
    return 1;
  }
  if (module == 0) {
    release_am(arena, 0);
    return 1;
  }
  if (src_len > (size_t)2147483647) {
    rt_cp_diag(path, 3, 7, 4);
    release_am(arena, module);
    return 1;
  }

  memset(arena, 0, asz);
  memset(module, 0, msz);
  parser_parse_into_init(module, arena);
  main_idx = 0;
  pr = driver_parse_into_buf_rc(arena, module, src, (int32_t)src_len, &main_idx);
  if (pr != 0) {
    pr = runtime_report_precise_parse_failure_if_known(path, src, src_len);
    rec_n = 0;
    if (pr == 0) {
      rec_n = runtime_report_parse_recovery_diagnostics(path, src, src_len);
    }
    if (pr == 0 && rec_n == 0) {
      rt_cp_diag(path, 4, 9, 5);
    }
    release_am(arena, module);
    return 1;
  }

  parser_parse_into_set_main_index(module, main_idx);
  nimp = parser_get_module_num_imports(module);
  entry = driver_entry_dir_slot();
  xlang_get_entry_dir(path, entry, (size_t)512);
  if (nimp > 0) {
    pipeline_set_entry_dir(entry);
  }
  driver_parsed_work_p_set(pp_arena(), arena);
  driver_parsed_work_p_set(pp_module(), module);
  driver_parsed_work_p_set(pp_entry(), entry);
  driver_parsed_work_z_set(pz_asz(), asz);
  driver_parsed_work_z_set(pz_msz(), msz);
  driver_parsed_work_i_set(pi_main(), main_idx);
  driver_parsed_work_i_set(pi_nimp(), nimp);
  return 0;
}

#endif /* __APPLE__ */
