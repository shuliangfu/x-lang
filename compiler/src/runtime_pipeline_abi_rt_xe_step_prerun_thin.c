/* s331: official rt_xe_step_prerun typool body drops work_p_get /
 * work_i_get / driver_codegen_outbuf_calloc /
 * driver_pipeline_dep_ctx_calloc — out_buf stays 0 → early rt_xe_diag
 * return 1. After s330, build -E clears load_deps and stops here.
 * Authority rt_run_x_emit.x:828. Broken T ~2124B → whole-function
 * Darwin host-cc LINK_WINNERS first-wins (same class as s327-s330).
 * Do not invent check CHK001 as this UNIQUE unless pinned. Do not
 * unwind s285, s295 G.7, s307-s330.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__APPLE__)
uint8_t *driver_x_emit_work_p_get(int32_t i);
void driver_x_emit_work_p_set(int32_t i, uint8_t *v);
int32_t driver_x_emit_work_i_get(int32_t i);
uint8_t *driver_codegen_outbuf_calloc(void);
void driver_codegen_outbuf_free(uint8_t *p);
uint8_t *driver_pipeline_dep_ctx_calloc(void);
void pipeline_dep_ctx_heap_destroy(uint8_t *ctx);
void xlang_pipeline_fill_ctx_path_buffers(uint8_t *ctx, uint8_t *entry_dir,
                                          uint8_t *lib_roots, int32_t n_lib);
int32_t xlang_driver_x_emit_lib_name_into(uint8_t *out, int32_t cap);
void xlang_pipeline_pctx_set_entry_lib_prefix(uint8_t *ctx, uint8_t *name,
                                              int32_t name_len);
void xlang_pipeline_pctx_seed_dep_import_paths_only(uint8_t *ctx,
                                                    uint8_t *import_paths,
                                                    int32_t n);
void xlang_pipeline_pctx_seed_dep_slots(uint8_t *ctx, uint8_t *dep_mods,
                                        uint8_t *dep_ar, uint8_t *dep_paths,
                                        int32_t n);
void driver_pipeline_dep_ctx_set_use_asm(uint8_t *ctx, int32_t v);
void driver_dep_seeded_clear_all(void);
uint8_t *xlang_dep_prerun_entry_dir(uint8_t *entry_dir, uint8_t *lib_roots,
                                    int32_t n_lib);
uint8_t *driver_path_max_slot(void);
uint8_t *driver_ptr_table_get(uint8_t *t, int32_t i);
size_t driver_size_table_get(uint8_t *t, int32_t i);
void xlang_resolve_import_file_path_multi(uint8_t *lib_roots, int32_t n_lib,
                                          uint8_t *entry_dir,
                                          uint8_t *import_path,
                                          uint8_t *resolved,
                                          size_t resolved_sz);
uint8_t *runtime_read_file_malloc(uint8_t *path, size_t *out_len);
void pipeline_diag_import_open_fail_once(uint8_t *dep, uint8_t *resolved);
uint8_t *xlang_preprocess(uint8_t *data, size_t len, uint8_t *defines,
                          int32_t n_defines, size_t *out_len);
void xlang_pipeline_one_ctx_for_dep_prerun(uint8_t *ctx, int32_t j,
                                           uint8_t *dep_mods, uint8_t *dep_ar,
                                           uint8_t *dep_paths, int32_t n,
                                           uint8_t *dep_src, size_t dep_len);
void driver_set_current_dep_path_for_codegen(uint8_t *path);
uint8_t *driver_diag_snapshot_alloc(void);
void driver_diag_snapshot_free(uint8_t *s);
void driver_diag_push_file(uint8_t *snap, uint8_t *path, uint8_t *src,
                           size_t len);
void driver_diag_restore(uint8_t *snap);
int32_t driver_x_emit_asm_dep_parse_skip_typeck_ok(uint8_t *input_path,
                                                   uint8_t *dep_path);
int32_t driver_x_emit_asm_dep_parse_only_ok(uint8_t *input_path,
                                            uint8_t *dep_path);
int32_t xlang_pipeline_dep_prerun_parse_skip_typeck(uint8_t *mod, uint8_t *arena,
                                                    uint8_t *src, size_t len,
                                                    uint8_t *out, uint8_t *ctx);
int32_t xlang_pipeline_dep_prerun_parse_only(uint8_t *mod, uint8_t *arena,
                                             uint8_t *src, size_t len);
int32_t xlang_pipeline_dep_prerun_typeck_only(uint8_t *mod, uint8_t *arena,
                                              uint8_t *src, size_t len,
                                              uint8_t *out, uint8_t *ctx);
void driver_dep_publish_slot(int32_t j, uint8_t *arena, uint8_t *module,
                             uint8_t *path);
void rt_xe_diag(uint8_t *path, int32_t kind_fn, int32_t code_fn, int32_t msg_fn);

static int32_t wp_path(void) { return 0; }
static int32_t wp_entry(void) { return 5; }
static int32_t wp_dsrc(void) { return 6; }
static int32_t wp_dpath(void) { return 7; }
static int32_t wp_dlens(void) { return 8; }
static int32_t wp_dar(void) { return 9; }
static int32_t wp_dmod(void) { return 10; }
static int32_t wp_out(void) { return 11; }
static int32_t wp_pctx(void) { return 12; }
static int32_t wp_lib(void) { return 24; }
static int32_t wi_nlib(void) { return 1; }
static int32_t wi_ndeps(void) { return 2; }
static int32_t wi_asm(void) { return 3; }

int32_t rt_xe_step_prerun(void) {
  uint8_t *path;
  uint8_t *entry;
  uint8_t *lib;
  int32_t n_lib;
  int32_t n_deps;
  int32_t asm_d;
  uint8_t *da;
  uint8_t *dm;
  uint8_t *ds;
  uint8_t *dp;
  uint8_t *dl;
  uint8_t *out_buf;
  uint8_t *pctx;
  uint8_t *one;
  uint8_t *dep_out;
  uint8_t *dep_src;
  size_t dep_len;
  uint8_t *resolved;
  uint8_t *snap;
  uint8_t *dfile;
  int32_t j;
  uint8_t *p;
  int32_t rc;
  int32_t ec;
  uint8_t ln_buf[64];
  int32_t ln_len;

  path = driver_x_emit_work_p_get(wp_path());
  entry = driver_x_emit_work_p_get(wp_entry());
  lib = driver_x_emit_work_p_get(wp_lib());
  n_lib = driver_x_emit_work_i_get(wi_nlib());
  n_deps = driver_x_emit_work_i_get(wi_ndeps());
  asm_d = driver_x_emit_work_i_get(wi_asm());
  da = driver_x_emit_work_p_get(wp_dar());
  dm = driver_x_emit_work_p_get(wp_dmod());
  ds = driver_x_emit_work_p_get(wp_dsrc());
  dp = driver_x_emit_work_p_get(wp_dpath());
  dl = driver_x_emit_work_p_get(wp_dlens());
  out_buf = driver_codegen_outbuf_calloc();
  pctx = driver_pipeline_dep_ctx_calloc();
  if (out_buf == 0) {
    rt_xe_diag(0, 3, 6, 7);
    return 1;
  }
  if (pctx == 0) {
    driver_codegen_outbuf_free(out_buf);
    rt_xe_diag(0, 3, 6, 7);
    return 1;
  }
  driver_x_emit_work_p_set(wp_out(), out_buf);
  driver_x_emit_work_p_set(wp_pctx(), pctx);
  xlang_pipeline_fill_ctx_path_buffers(pctx, entry, lib, n_lib);
  ln_len = xlang_driver_x_emit_lib_name_into(&ln_buf[0], 64);
  if (ln_len > 0) {
    xlang_pipeline_pctx_set_entry_lib_prefix(pctx, &ln_buf[0], ln_len);
  }
  if (asm_d != 0) {
    xlang_pipeline_pctx_seed_dep_import_paths_only(pctx, dp, n_deps);
  } else {
    xlang_pipeline_pctx_seed_dep_slots(pctx, dm, da, dp, n_deps);
  }
  driver_pipeline_dep_ctx_set_use_asm(pctx, 0);
  driver_dep_seeded_clear_all();
  j = n_deps - 1;
  while (j >= 0) {
    one = driver_pipeline_dep_ctx_calloc();
    dep_out = driver_codegen_outbuf_calloc();
    if (one == 0) {
      driver_codegen_outbuf_free(dep_out);
      rt_xe_diag(0, 3, 6, 7);
      return 1;
    }
    if (dep_out == 0) {
      pipeline_dep_ctx_heap_destroy(one);
      rt_xe_diag(0, 3, 6, 7);
      return 1;
    }
    p = xlang_dep_prerun_entry_dir(entry, lib, n_lib);
    xlang_pipeline_fill_ctx_path_buffers(one, p, lib, n_lib);
    resolved = driver_path_max_slot();
    resolved[0] = 0;
    dep_src = 0;
    dep_len = 0;
    if (asm_d != 0) {
      dep_src = driver_ptr_table_get(ds, j);
      dep_len = driver_size_table_get(dl, j);
    } else {
      p = driver_ptr_table_get(dp, j);
      xlang_resolve_import_file_path_multi(lib, n_lib, entry, p, resolved, 4096);
      dep_src = runtime_read_file_malloc(resolved, &dep_len);
      if (dep_src == 0) {
        pipeline_diag_import_open_fail_once(p, resolved);
        pipeline_dep_ctx_heap_destroy(one);
        driver_codegen_outbuf_free(dep_out);
        return 1;
      }
      {
        uint8_t *raw = dep_src;
        dep_src = xlang_preprocess(raw, dep_len, 0, 0, &dep_len);
        free(raw);
      }
      if (dep_src == 0) {
        pipeline_dep_ctx_heap_destroy(one);
        driver_codegen_outbuf_free(dep_out);
        rt_xe_diag(resolved, 2, 2, 2);
        return 1;
      }
    }
    xlang_pipeline_one_ctx_for_dep_prerun(one, j, dm, da, dp, n_deps, dep_src,
                                          dep_len);
    p = driver_ptr_table_get(dp, j);
    driver_set_current_dep_path_for_codegen(p);
    snap = driver_diag_snapshot_alloc();
    dfile = p;
    if (asm_d == 0) {
      dfile = resolved;
    }
    driver_diag_push_file(snap, dfile, dep_src, dep_len);
    rc = driver_x_emit_asm_dep_parse_skip_typeck_ok(path, p);
    ec = 0;
    if (rc != 0) {
      ec = xlang_pipeline_dep_prerun_parse_skip_typeck(
          driver_ptr_table_get(dm, j), driver_ptr_table_get(da, j), dep_src,
          dep_len, dep_out, one);
    } else {
      rc = driver_x_emit_asm_dep_parse_only_ok(path, p);
      if (asm_d != 0) {
        rc = 1;
      }
      if (rc != 0) {
        ec = xlang_pipeline_dep_prerun_parse_only(
            driver_ptr_table_get(dm, j), driver_ptr_table_get(da, j), dep_src,
            dep_len);
      } else {
        ec = xlang_pipeline_dep_prerun_typeck_only(
            driver_ptr_table_get(dm, j), driver_ptr_table_get(da, j), dep_src,
            dep_len, dep_out, one);
      }
    }
    driver_diag_restore(snap);
    driver_diag_snapshot_free(snap);
    driver_set_current_dep_path_for_codegen(0);
    pipeline_dep_ctx_heap_destroy(one);
    driver_codegen_outbuf_free(dep_out);
    if (asm_d == 0) {
      free(dep_src);
    }
    if (ec != 0) {
      rt_xe_diag(dfile, 3, 8, 8);
      return 1;
    }
    driver_dep_publish_slot(j, driver_ptr_table_get(da, j),
                            driver_ptr_table_get(dm, j),
                            driver_ptr_table_get(dp, j));
    j = j - 1;
  }
  return 0;
}
#endif
