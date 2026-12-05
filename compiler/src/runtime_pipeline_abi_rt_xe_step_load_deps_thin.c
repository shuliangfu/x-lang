/* s330: official rt_xe_step_load_deps typool body drops work_p_get /
 * work_i_get / work_z_get / driver_entry_dir_slot /
 * driver_x_emit_effective_lib_roots / asm_direct_import_only /
 * driver_ptr_table_calloc / driver_size_table_calloc — ds stays 0 →
 * early return 1. After s329, build -E clears parse and stops here.
 * Authority rt_run_x_emit.x:666. Broken T ~1444B → whole-function
 * Darwin host-cc LINK_WINNERS first-wins (same class as s327-s329).
 * Not the historical 3-vs-32 calloc residual unless proven; current
 * fail is dropped calls. Do not invent check CHK001 as this UNIQUE
 * unless pinned. Do not unwind s285, s295 G.7, s307-s329.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__APPLE__)
uint8_t *driver_x_emit_work_p_get(int32_t i);
void driver_x_emit_work_p_set(int32_t i, uint8_t *v);
int32_t driver_x_emit_work_i_get(int32_t i);
void driver_x_emit_work_i_set(int32_t i, int32_t v);
size_t driver_x_emit_work_z_get(int32_t i);
uint8_t *driver_entry_dir_slot(void);
void xlang_get_entry_dir(uint8_t *path, uint8_t *out, size_t out_sz);
void pipeline_set_entry_dir(uint8_t *dir);
uint8_t *driver_x_emit_effective_lib_roots(int32_t *n_out);
int32_t driver_x_emit_asm_direct_import_only(uint8_t *input_path);
uint8_t *driver_ptr_table_calloc(int32_t n);
void driver_ptr_table_free(uint8_t *t);
uint8_t *driver_ptr_table_get(uint8_t *t, int32_t i);
void driver_ptr_table_set(uint8_t *t, int32_t i, uint8_t *p);
uint8_t *driver_size_table_calloc(int32_t n);
void driver_typeck_ndep_set(int32_t n);
int32_t xlang_load_direct_imports_for_asm_layout(
    uint8_t *module, uint8_t *lib_roots, int32_t n_lib, uint8_t *entry_dir,
    uint8_t *defines, int32_t n_defines, uint8_t *dep_sources,
    uint8_t *dep_lens, uint8_t *dep_paths, int32_t *n_deps);
int32_t xlang_collect_dep_paths_transitive(
    uint8_t *module, size_t arena_sz, size_t module_sz, uint8_t *lib_roots,
    int32_t n_lib, uint8_t *entry_dir, uint8_t *defines, int32_t n_defines,
    uint8_t *cpaths, int32_t *n_closure);
int32_t xlang_merge_direct_then_transitive_dep_paths(
    uint8_t *module, int32_t n_imports, uint8_t *cpaths, int32_t n_closure,
    uint8_t *dep_paths, int32_t *n_deps);
void rt_xe_diag(uint8_t *path, int32_t kind_fn, int32_t code_fn, int32_t msg_fn);

static int32_t wp_path(void) { return 0; }
static int32_t wp_module(void) { return 4; }
static int32_t wp_entry(void) { return 5; }
static int32_t wp_dsrc(void) { return 6; }
static int32_t wp_dpath(void) { return 7; }
static int32_t wp_dlens(void) { return 8; }
static int32_t wp_dar(void) { return 9; }
static int32_t wp_dmod(void) { return 10; }
static int32_t wp_lib(void) { return 24; }
static int32_t wi_nlib(void) { return 1; }
static int32_t wi_ndeps(void) { return 2; }
static int32_t wi_asm(void) { return 3; }
static int32_t wi_nimp(void) { return 4; }
static int32_t wz_asz(void) { return 2; }
static int32_t wz_msz(void) { return 3; }

int32_t rt_xe_step_load_deps(void) {
  uint8_t *path;
  uint8_t *module;
  uint8_t *entry;
  uint8_t *lib;
  int32_t n_lib;
  int32_t n_imp;
  int32_t asm_d;
  uint8_t *ds;
  uint8_t *dp;
  uint8_t *dl;
  int32_t n_deps;
  uint8_t *cpaths;
  int32_t n_cl;
  size_t asz;
  size_t msz;
  uint8_t *da;
  uint8_t *dm;
  int32_t i;
  uint8_t *p;
  int32_t rc;

  path = driver_x_emit_work_p_get(wp_path());
  module = driver_x_emit_work_p_get(wp_module());
  n_imp = driver_x_emit_work_i_get(wi_nimp());
  asz = driver_x_emit_work_z_get(wz_asz());
  msz = driver_x_emit_work_z_get(wz_msz());
  entry = driver_entry_dir_slot();
  xlang_get_entry_dir(path, entry, 512);
  driver_x_emit_work_p_set(wp_entry(), entry);
  if (n_imp > 0) {
    pipeline_set_entry_dir(entry);
  }
  n_lib = 0;
  lib = driver_x_emit_effective_lib_roots(&n_lib);
  driver_x_emit_work_p_set(wp_lib(), lib);
  driver_x_emit_work_i_set(wi_nlib(), n_lib);
  asm_d = driver_x_emit_asm_direct_import_only(path);
  driver_x_emit_work_i_set(wi_asm(), asm_d);
  ds = driver_ptr_table_calloc(128);
  dp = driver_ptr_table_calloc(128);
  dl = driver_size_table_calloc(128);
  if (ds == 0) {
    return 1;
  }
  if (dp == 0) {
    driver_ptr_table_free(ds);
    return 1;
  }
  if (dl == 0) {
    driver_ptr_table_free(ds);
    driver_ptr_table_free(dp);
    return 1;
  }
  driver_x_emit_work_p_set(wp_dsrc(), ds);
  driver_x_emit_work_p_set(wp_dpath(), dp);
  driver_x_emit_work_p_set(wp_dlens(), dl);
  n_deps = 0;
  if (n_imp > 0) {
    if (n_imp <= 32) {
      if (asm_d != 0) {
        rc = xlang_load_direct_imports_for_asm_layout(
            module, lib, n_lib, entry, 0, 0, ds, dl, dp, &n_deps);
        if (rc != 0) {
          return 1;
        }
      } else {
        cpaths = driver_ptr_table_calloc(128);
        if (cpaths == 0) {
          return 1;
        }
        n_cl = 0;
        rc = xlang_collect_dep_paths_transitive(
            module, asz, msz, lib, n_lib, entry, 0, 0, cpaths, &n_cl);
        if (rc != 0) {
          driver_ptr_table_free(cpaths);
          return 1;
        }
        rc = xlang_merge_direct_then_transitive_dep_paths(
            module, n_imp, cpaths, n_cl, dp, &n_deps);
        driver_ptr_table_free(cpaths);
        if (rc != 0) {
          return 1;
        }
      }
    }
  }
  driver_x_emit_work_i_set(wi_ndeps(), n_deps);
  driver_typeck_ndep_set(0);
  da = driver_ptr_table_calloc(32);
  dm = driver_ptr_table_calloc(32);
  if (da == 0) {
    return 1;
  }
  if (dm == 0) {
    driver_ptr_table_free(da);
    return 1;
  }
  driver_x_emit_work_p_set(wp_dar(), da);
  driver_x_emit_work_p_set(wp_dmod(), dm);
  i = 0;
  while (i < n_deps) {
    p = (uint8_t *)malloc(asz);
    driver_ptr_table_set(da, i, p);
    p = (uint8_t *)malloc(msz);
    driver_ptr_table_set(dm, i, p);
    if (driver_ptr_table_get(da, i) == 0) {
      rc = 1;
    } else if (driver_ptr_table_get(dm, i) == 0) {
      rc = 1;
    } else {
      rc = 0;
    }
    if (rc != 0) {
      rt_xe_diag(0, 3, 5, 6);
      return 1;
    }
    memset(driver_ptr_table_get(da, i), 0, asz);
    memset(driver_ptr_table_get(dm, i), 0, msz);
    i = i + 1;
  }
  return 0;
}
#endif
