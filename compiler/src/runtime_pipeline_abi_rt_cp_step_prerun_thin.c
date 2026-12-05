/* s357: Darwin tip/product rt_cp_step_prerun drops pack loads
 * (n_deps/entry/lib/dsrc/dpath/dlens/dar/dmod/check) — locals stay 0 →
 * n_deps<=0 early return 0. Dep modules never get
 * xlang_pipeline_dep_prerun_parse_only / typeck_only, so struct layouts
 * stay empty and check T001s "unknown field" on imported types
 * (peephole CodegenOutBuf, arch .x files, etc.). Authority
 * rt_run_compiler_parsed.x:967. Host-cc twin restores loads + loop +
 * parse_only (check) / typeck_only + publish_slot. Do not re-fold
 * s330/s336-s356 (incl. s345 load_deps / s346 open_out / s347 pipeline).
 * Do not invent -L or edit product source imports. Does not claim
 * check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__APPLE__)

uint8_t *driver_parsed_work_p_get(int32_t i);
int32_t driver_parsed_work_i_get(int32_t i);
int32_t driver_check_only_get(void);
void driver_dep_seeded_clear_all(void);
uint8_t *driver_pipeline_dep_ctx_calloc(void);
void pipeline_dep_ctx_heap_destroy(uint8_t *pctx);
uint8_t *driver_codegen_outbuf_calloc(void);
void driver_codegen_outbuf_free(uint8_t *b);
uint8_t *xlang_dep_prerun_entry_dir(uint8_t *main_entry_dir, uint8_t *lib_roots,
                                    int32_t n_lib_roots);
void xlang_pipeline_fill_ctx_path_buffers(uint8_t *pctx, uint8_t *entry,
                                          uint8_t *lib, int32_t nlib);
uint8_t *driver_ptr_table_get(uint8_t *t, int32_t i);
size_t driver_size_table_get(uint8_t *t, int32_t i);
void xlang_pipeline_one_ctx_for_dep_prerun(uint8_t *one, int32_t j,
                                           uint8_t *dmod, uint8_t *dar,
                                           uint8_t *dpath, int32_t n_deps,
                                           uint8_t *dep_src, size_t dep_len);
void driver_set_current_dep_path_for_codegen(uint8_t *p);
int32_t xlang_asm_user_std_dep_skip_x_typeck(uint8_t *p);
int32_t driver_deps_are_std_core_closure_only(uint8_t *dpath, int32_t n);
int32_t xlang_pipeline_dep_prerun_parse_only(uint8_t *dep_mod, uint8_t *dep_arena,
                                              uint8_t *src, int64_t len);
int32_t xlang_pipeline_dep_prerun_typeck_only(uint8_t *dep_mod, uint8_t *dep_arena,
                                               uint8_t *src, int64_t len,
                                               uint8_t *dep_out, uint8_t *one_ctx);
void ast_pool_drop_bodies_for_check(uint8_t *arena, uint8_t *module);
void rt_cp_diag(uint8_t *path, int32_t kind_fn, int32_t code_fn, int32_t msg_fn);
void driver_dep_publish_slot(int32_t j, uint8_t *arena, uint8_t *module,
                             uint8_t *path);

static int32_t pp_entry(void) { return 5; }
static int32_t pp_dsrc(void) { return 6; }
static int32_t pp_dpath(void) { return 7; }
static int32_t pp_dlens(void) { return 8; }
static int32_t pp_dar(void) { return 9; }
static int32_t pp_dmod(void) { return 10; }
static int32_t pp_lib(void) { return 16; }
static int32_t pi_nlib(void) { return 0; }
static int32_t pi_ndeps(void) { return 1; }

int32_t rt_cp_step_prerun(void) {
  int32_t n_deps;
  int32_t j;
  uint8_t *entry;
  uint8_t *lib;
  int32_t nlib;
  uint8_t *dsrc;
  uint8_t *dpath;
  uint8_t *dlens;
  uint8_t *dar;
  uint8_t *dmod;
  uint8_t *one;
  uint8_t *dep_out;
  uint8_t *dep_src;
  size_t dep_len;
  uint8_t *p;
  int32_t ec;
  int32_t check;
  int32_t skip;

  n_deps = driver_parsed_work_i_get(pi_ndeps());
  entry = driver_parsed_work_p_get(pp_entry());
  lib = driver_parsed_work_p_get(pp_lib());
  nlib = driver_parsed_work_i_get(pi_nlib());
  dsrc = driver_parsed_work_p_get(pp_dsrc());
  dpath = driver_parsed_work_p_get(pp_dpath());
  dlens = driver_parsed_work_p_get(pp_dlens());
  dar = driver_parsed_work_p_get(pp_dar());
  dmod = driver_parsed_work_p_get(pp_dmod());
  check = driver_check_only_get();
  driver_dep_seeded_clear_all();

  if (n_deps <= 0) {
    return 0;
  }

  j = n_deps - 1;
  while (j >= 0) {
    one = driver_pipeline_dep_ctx_calloc();
    dep_out = driver_codegen_outbuf_calloc();
    if (one == 0) {
      if (dep_out != 0) {
        driver_codegen_outbuf_free(dep_out);
      }
      rt_cp_diag(0, 3, 6, 7);
      return 1;
    }
    if (dep_out == 0) {
      pipeline_dep_ctx_heap_destroy(one);
      rt_cp_diag(0, 3, 6, 7);
      return 1;
    }

    p = xlang_dep_prerun_entry_dir(entry, lib, nlib);
    xlang_pipeline_fill_ctx_path_buffers(one, p, lib, nlib);
    dep_src = driver_ptr_table_get(dsrc, j);
    dep_len = driver_size_table_get(dlens, j);
    xlang_pipeline_one_ctx_for_dep_prerun(one, j, dmod, dar, dpath, n_deps,
                                          dep_src, dep_len);
    p = driver_ptr_table_get(dpath, j);
    driver_set_current_dep_path_for_codegen(p);

    skip = 0;
    if (check != 0) {
      skip = 1;
    }
    if (xlang_asm_user_std_dep_skip_x_typeck(p) != 0) {
      skip = 1;
    }
    if (driver_deps_are_std_core_closure_only(dpath, n_deps) != 0) {
      skip = 1;
    }

    if (skip != 0) {
      ec = xlang_pipeline_dep_prerun_parse_only(
          driver_ptr_table_get(dmod, j), driver_ptr_table_get(dar, j), dep_src,
          (int64_t)dep_len);
      if (ec == 0) {
        if (check != 0) {
          ast_pool_drop_bodies_for_check(driver_ptr_table_get(dar, j),
                                         driver_ptr_table_get(dmod, j));
        }
      }
    } else {
      ec = xlang_pipeline_dep_prerun_typeck_only(
          driver_ptr_table_get(dmod, j), driver_ptr_table_get(dar, j), dep_src,
          (int64_t)dep_len, dep_out, one);
    }

    driver_set_current_dep_path_for_codegen(0);
    pipeline_dep_ctx_heap_destroy(one);
    driver_codegen_outbuf_free(dep_out);

    if (ec != 0) {
      rt_cp_diag(p, 3, 8, 8);
      return 1;
    }

    driver_dep_publish_slot(j, driver_ptr_table_get(dar, j),
                            driver_ptr_table_get(dmod, j),
                            driver_ptr_table_get(dpath, j));
    j = j - 1;
  }
  return 0;
}

#endif /* __APPLE__ */
