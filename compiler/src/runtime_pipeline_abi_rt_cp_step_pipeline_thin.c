/* s347: Darwin product rt_cp_step_pipeline drops pack loads (work_p/z/i_get,
 * driver_check_only_get) and key callees xlang_pipeline_run_x_pipeline_large_stack
 * / driver_codegen_outbuf_len / recovery+diag_emitted (~1244B). Authority
 * rt_run_compiler_parsed.x:1091. Locals stay 0 → check==0 && out_len==0 →
 * rt_cp_diag return 1 after s346 open_out. Host-cc twin restores loads +
 * pipeline_run + check-only return-2 path. Do not re-fold s330/s336-s346.
 * Do not invent check writing a real -o. Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <string.h>

#if defined(__APPLE__)

uint8_t *driver_parsed_work_p_get(int32_t i);
int32_t driver_parsed_work_i_get(int32_t i);
size_t driver_parsed_work_z_get(int32_t i);
void driver_typeck_ndep_set(int32_t n);
void driver_typeck_dep_ptrs_set(int32_t j, uint8_t *mod, uint8_t *arena);
uint8_t *driver_ptr_table_get(uint8_t *t, int32_t i);
void pipeline_set_dep_slots(uint8_t *arenas, uint8_t *modules);
void driver_dep_seed_slots(uint8_t *arenas, uint8_t *modules, int32_t n);
void codegen_set_dep_slots_for_x_pipeline(uint8_t *mods, uint8_t *paths, int32_t n);
void codegen_set_preamble_has_core_option_result(int32_t on);
void driver_parsed_apply_preamble_skip(uint8_t *dpath, int32_t n_deps);
void ast_pool_arena_release(uint8_t *arena);
void ast_pool_module_release(uint8_t *module);
void parser_parse_into_init(uint8_t *module, uint8_t *arena);
void driver_pipeline_dep_ctx_set_entry_already_parsed(uint8_t *pctx, int32_t v);
void driver_pipeline_dep_ctx_set_asm_entry_module_only(uint8_t *pctx, int32_t v);
int32_t driver_check_only_get(void);
int32_t driver_deps_are_std_core_closure_only(uint8_t *dep_paths, int32_t n);
int32_t xlang_pipeline_run_x_pipeline_large_stack(uint8_t *module, uint8_t *arena,
                                                  uint8_t *src, size_t src_len,
                                                  uint8_t *out_buf, uint8_t *pctx);
void driver_x_pipeline_skip_typeck_set(int32_t v);
void driver_dep_seeded_clear_all(void);
int32_t driver_codegen_outbuf_len(uint8_t *p);
void rt_cp_diag(uint8_t *path, int32_t kind_fn, int32_t code_fn, int32_t msg_fn);
int32_t runtime_report_parse_recovery_diagnostics(uint8_t *input_path, uint8_t *src,
                                                  size_t src_len);
int32_t driver_check_diag_emitted_get(void);
void driver_print_check_ok(uint8_t *input_path);

static int32_t pp_path(void) { return 0; }
static int32_t pp_src(void) { return 1; }
static int32_t pp_arena(void) { return 3; }
static int32_t pp_module(void) { return 4; }
static int32_t pp_dpath(void) { return 7; }
static int32_t pp_dar(void) { return 9; }
static int32_t pp_dmod(void) { return 10; }
static int32_t pp_out(void) { return 11; }
static int32_t pp_pctx(void) { return 12; }
static int32_t pi_ndeps(void) { return 1; }
static int32_t pi_want_asm(void) { return 4; }
static int32_t pz_slen(void) { return 0; }
static int32_t pz_asz(void) { return 1; }
static int32_t pz_msz(void) { return 2; }

int32_t rt_cp_step_pipeline(void) {
  uint8_t *path;
  uint8_t *src;
  size_t src_len;
  uint8_t *arena;
  uint8_t *module;
  size_t asz;
  size_t msz;
  int32_t n_deps;
  uint8_t *dar;
  uint8_t *dmod;
  uint8_t *dpath;
  uint8_t *out_buf;
  uint8_t *pctx;
  int32_t j;
  int32_t ec;
  int32_t out_len;
  int32_t check;
  int32_t want_asm;
  int32_t core_only;
  int32_t rec_n;
  int32_t diag_em;

  path = 0;
  src = 0;
  src_len = 0;
  arena = 0;
  module = 0;
  asz = 0;
  msz = 0;
  n_deps = 0;
  dar = 0;
  dmod = 0;
  dpath = 0;
  out_buf = 0;
  pctx = 0;
  j = 0;
  ec = 0;
  out_len = 0;
  check = 0;
  want_asm = 0;
  core_only = 0;

  path = driver_parsed_work_p_get(pp_path());
  src = driver_parsed_work_p_get(pp_src());
  src_len = driver_parsed_work_z_get(pz_slen());
  arena = driver_parsed_work_p_get(pp_arena());
  module = driver_parsed_work_p_get(pp_module());
  asz = driver_parsed_work_z_get(pz_asz());
  msz = driver_parsed_work_z_get(pz_msz());
  n_deps = driver_parsed_work_i_get(pi_ndeps());
  dar = driver_parsed_work_p_get(pp_dar());
  dmod = driver_parsed_work_p_get(pp_dmod());
  dpath = driver_parsed_work_p_get(pp_dpath());
  out_buf = driver_parsed_work_p_get(pp_out());
  pctx = driver_parsed_work_p_get(pp_pctx());
  check = driver_check_only_get();
  want_asm = driver_parsed_work_i_get(pi_want_asm());
  driver_typeck_ndep_set(n_deps);

  j = 0;
  while (j < n_deps) {
    driver_typeck_dep_ptrs_set(j, driver_ptr_table_get(dmod, j),
                               driver_ptr_table_get(dar, j));
    j = j + 1;
  }

  pipeline_set_dep_slots(dar, dmod);
  driver_dep_seed_slots(dar, dmod, n_deps);
  codegen_set_dep_slots_for_x_pipeline(dmod, dpath, n_deps);
  codegen_set_preamble_has_core_option_result(1);
  driver_parsed_apply_preamble_skip(dpath, n_deps);
  if (arena != 0) {
    ast_pool_arena_release(arena);
  }
  if (module != 0) {
    ast_pool_module_release(module);
  }
  memset(arena, 0, asz);
  memset(module, 0, msz);
  parser_parse_into_init(module, arena);
  driver_pipeline_dep_ctx_set_entry_already_parsed(pctx, 0);
  core_only = 0;
  if (n_deps > 0) {
    core_only = driver_deps_are_std_core_closure_only(dpath, n_deps);
  }
  if (n_deps > 0) {
    if (check == 0) {
      if (want_asm != 0) {
        if (core_only != 0) {
          driver_pipeline_dep_ctx_set_asm_entry_module_only(pctx, 1);
        }
      }
    }
  }

  ec = xlang_pipeline_run_x_pipeline_large_stack(module, arena, src, src_len,
                                                 out_buf, pctx);
  driver_x_pipeline_skip_typeck_set(0);
  driver_dep_seeded_clear_all();
  codegen_set_dep_slots_for_x_pipeline(0, 0, 0);
  out_len = driver_codegen_outbuf_len(out_buf);

  if (ec != 0) {
    rt_cp_diag(path, 3, 3, 9);
    return 1;
  }
  if (check == 0) {
    if (out_len == 0) {
      rt_cp_diag(path, 3, 3, 9);
      return 1;
    }
  }
  if (check != 0) {
    rec_n = 0;
    diag_em = 0;
    rec_n = runtime_report_parse_recovery_diagnostics(path, src, src_len);
    diag_em = driver_check_diag_emitted_get();
    if (rec_n > 0) {
      return 1;
    }
    if (diag_em != 0) {
      return 1;
    }
    driver_print_check_ok(path);
    return 2;
  }
  return 0;
}

#endif /* __APPLE__ */
