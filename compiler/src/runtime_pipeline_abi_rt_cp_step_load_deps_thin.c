/* s345: Darwin product rt_cp_step_load_deps drops pack loads and
 * driver_codegen_outbuf_calloc / driver_pipeline_dep_ctx_calloc (~1560B).
 * Authority rt_run_compiler_parsed.x:767. Product zero-inits nimp/out_buf;
 * nimp==0 skips collect; out_buf stays 0 → rt_cp_diag(3,6,7) return 1.
 * After s344 parse returns 0, check stops here (CHK001). Not the
 * historical 3-vs-32 calloc residual (s330 -E face also was not that).
 * Separate from s330 rt_xe_step_load_deps. Host-cc twin restores loads +
 * calloc(32) for dar/dmod when n_deps>0 + outbuf/pctx seed. Do not
 * re-fold s330/s336/s337/s343/s344. Do not fold STALE LEAF / dir_cap.
 * Does not claim check green / 跑通 / STEP7.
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
uint8_t *driver_ptr_table_calloc(int32_t n);
void driver_ptr_table_free(uint8_t *t);
void driver_ptr_table_set(uint8_t *t, int32_t i, uint8_t *p);
uint8_t *driver_size_table_calloc(int32_t n);
void driver_size_table_free(uint8_t *t);
int32_t xlang_collect_deps_transitive(uint8_t *module, size_t asz, size_t msz,
                                      uint8_t *lib, int32_t nlib, uint8_t *entry,
                                      uint8_t *defs, int32_t ndef, uint8_t *dsrc,
                                      uint8_t *dlens, uint8_t *dpath,
                                      int32_t *n_deps);
uint8_t *driver_codegen_outbuf_calloc(void);
void driver_codegen_outbuf_free(uint8_t *b);
uint8_t *driver_pipeline_dep_ctx_calloc(void);
void pipeline_dep_ctx_heap_destroy(uint8_t *pctx);
void xlang_pipeline_fill_ctx_path_buffers(uint8_t *pctx, uint8_t *entry,
                                          uint8_t *lib, int32_t nlib);
void xlang_pipeline_pctx_seed_dep_slots(uint8_t *pctx, uint8_t *dmod,
                                        uint8_t *dar, uint8_t *dpath,
                                        int32_t n_deps);
void driver_pipeline_dep_ctx_set_skip_codegen_dep_0(uint8_t *pctx, int32_t v);
void rt_cp_diag(uint8_t *path, int32_t kind_fn, int32_t code_fn, int32_t msg_fn);
void ast_pool_arena_release(uint8_t *arena);
void ast_pool_module_release(uint8_t *module);

static int32_t pp_module(void) { return 4; }
static int32_t pp_entry(void) { return 5; }
static int32_t pp_dsrc(void) { return 6; }
static int32_t pp_dpath(void) { return 7; }
static int32_t pp_dlens(void) { return 8; }
static int32_t pp_dar(void) { return 9; }
static int32_t pp_dmod(void) { return 10; }
static int32_t pp_out(void) { return 11; }
static int32_t pp_pctx(void) { return 12; }
static int32_t pp_lib(void) { return 16; }
static int32_t pp_defs(void) { return 22; }
static int32_t pi_nlib(void) { return 0; }
static int32_t pi_ndeps(void) { return 1; }
static int32_t pi_nimp(void) { return 2; }
static int32_t pi_ndef(void) { return 6; }
static int32_t pz_asz(void) { return 1; }
static int32_t pz_msz(void) { return 2; }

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

int32_t rt_cp_step_load_deps(void) {
  uint8_t *module;
  size_t asz;
  size_t msz;
  uint8_t *lib;
  int32_t nlib;
  uint8_t *entry;
  uint8_t *defs;
  int32_t ndef;
  int32_t nimp;
  uint8_t *dsrc;
  uint8_t *dpath;
  uint8_t *dlens;
  uint8_t *dar;
  uint8_t *dmod;
  int32_t n_deps;
  uint8_t *out_buf;
  uint8_t *pctx;
  int32_t j;
  int32_t rc;
  uint8_t *a;
  uint8_t *m;

  module = driver_parsed_work_p_get(pp_module());
  asz = driver_parsed_work_z_get(pz_asz());
  msz = driver_parsed_work_z_get(pz_msz());
  lib = driver_parsed_work_p_get(pp_lib());
  nlib = driver_parsed_work_i_get(pi_nlib());
  entry = driver_parsed_work_p_get(pp_entry());
  defs = driver_parsed_work_p_get(pp_defs());
  ndef = driver_parsed_work_i_get(pi_ndef());
  nimp = driver_parsed_work_i_get(pi_nimp());

  if (nimp > 0) {
    if (nimp <= 32) {
      dsrc = driver_ptr_table_calloc(128);
      dpath = driver_ptr_table_calloc(128);
      dlens = driver_size_table_calloc(128);
      if (dsrc == 0) {
        return 1;
      }
      if (dpath == 0) {
        driver_ptr_table_free(dsrc);
        return 1;
      }
      if (dlens == 0) {
        driver_ptr_table_free(dsrc);
        driver_ptr_table_free(dpath);
        return 1;
      }
      n_deps = 0;
      rc = xlang_collect_deps_transitive(module, asz, msz, lib, nlib, entry, defs,
                                         ndef, dsrc, dlens, dpath, &n_deps);
      if (rc != 0) {
        driver_ptr_table_free(dsrc);
        driver_ptr_table_free(dpath);
        driver_size_table_free(dlens);
        return 1;
      }
      driver_parsed_work_p_set(pp_dsrc(), dsrc);
      driver_parsed_work_p_set(pp_dpath(), dpath);
      driver_parsed_work_p_set(pp_dlens(), dlens);
      driver_parsed_work_i_set(pi_ndeps(), n_deps);
    }
  }

  n_deps = driver_parsed_work_i_get(pi_ndeps());
  if (n_deps > 0) {
    /* Match authority: calloc(32) — not n_deps — so seed walks are safe. */
    dar = driver_ptr_table_calloc(32);
    dmod = driver_ptr_table_calloc(32);
    if (dar == 0) {
      return 1;
    }
    if (dmod == 0) {
      driver_ptr_table_free(dar);
      return 1;
    }
    j = n_deps - 1;
    while (j >= 0) {
      a = (uint8_t *)malloc(asz);
      m = (uint8_t *)malloc(msz);
      if (a == 0) {
        release_am(0, m);
        rt_cp_diag(0, 3, 5, 6);
        driver_ptr_table_free(dar);
        driver_ptr_table_free(dmod);
        return 1;
      }
      if (m == 0) {
        release_am(a, 0);
        rt_cp_diag(0, 3, 5, 6);
        driver_ptr_table_free(dar);
        driver_ptr_table_free(dmod);
        return 1;
      }
      memset(a, 0, asz);
      memset(m, 0, msz);
      driver_ptr_table_set(dar, j, a);
      driver_ptr_table_set(dmod, j, m);
      j = j - 1;
    }
    driver_parsed_work_p_set(pp_dar(), dar);
    driver_parsed_work_p_set(pp_dmod(), dmod);
  }

  out_buf = driver_codegen_outbuf_calloc();
  pctx = driver_pipeline_dep_ctx_calloc();
  if (out_buf == 0) {
    if (pctx != 0) {
      pipeline_dep_ctx_heap_destroy(pctx);
    }
    rt_cp_diag(0, 3, 6, 7);
    return 1;
  }
  if (pctx == 0) {
    driver_codegen_outbuf_free(out_buf);
    rt_cp_diag(0, 3, 6, 7);
    return 1;
  }

  xlang_pipeline_fill_ctx_path_buffers(pctx, entry, lib, nlib);
  dmod = driver_parsed_work_p_get(pp_dmod());
  dar = driver_parsed_work_p_get(pp_dar());
  dpath = driver_parsed_work_p_get(pp_dpath());
  n_deps = driver_parsed_work_i_get(pi_ndeps());
  xlang_pipeline_pctx_seed_dep_slots(pctx, dmod, dar, dpath, n_deps);
  driver_pipeline_dep_ctx_set_skip_codegen_dep_0(pctx, 0);
  driver_parsed_work_p_set(pp_out(), out_buf);
  driver_parsed_work_p_set(pp_pctx(), pctx);
  return 0;
}

#endif /* __APPLE__ */
