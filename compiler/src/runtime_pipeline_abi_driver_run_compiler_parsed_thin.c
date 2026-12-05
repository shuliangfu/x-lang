/* s336: official driver_run_compiler_parsed zeros locals then drops all
 * driver_parsed_* pack loads (input_path/out_path/lib_roots/n_lib/want_asm/
 * target/opt/use_lto). Product: bump_stack_limit then path=[fp+0x28]==0 →
 * early return 1, no diags → check CHK001 fallback. Authority
 * rt_run_compiler_parsed.x:1309. Broken T ~1368B → whole-function Darwin
 * host-cc LINK_WINNERS first-wins (same class as s327 emit_c dropped calls).
 * Do not invent diag_snap_load_usize as this UNIQUE. Do not unwind s285,
 * s295 G.7, s307-s335. Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdlib.h>

#if defined(__APPLE__)

void driver_bump_stack_limit(void);
uint8_t *driver_parsed_input_path(uint8_t *p);
uint8_t *driver_parsed_out_path(uint8_t *p);
uint8_t *driver_parsed_lib_roots(uint8_t *p);
int32_t driver_parsed_n_lib_roots(uint8_t *p);
int32_t driver_parsed_want_asm(uint8_t *p);
uint8_t *driver_parsed_target(uint8_t *p);
uint8_t *driver_parsed_opt_level(uint8_t *p);
int32_t driver_parsed_use_lto(uint8_t *p);
int32_t driver_check_only_get(void);
uint8_t *driver_asm_bind_lib_roots(uint8_t *lib, int32_t n, int32_t *n_out);
int32_t driver_run_asm_backend(uint8_t *path, uint8_t *outp, uint8_t *lib,
                               int32_t nlib, uint8_t *target, int32_t argc,
                               uint8_t *argv);
void driver_parsed_work_reset(void);
void driver_parsed_work_p_set(int32_t i, uint8_t *v);
void driver_parsed_work_i_set(int32_t i, int32_t v);
int32_t driver_parsed_work_i_get(int32_t i);
void driver_parsed_work_cleanup(void);
int32_t driver_asm_collect_defines(int32_t argc, uint8_t *argv);
uint8_t *driver_asm_defines_as_u8(void);
int32_t rt_cp_step_read_pp(void);
int32_t rt_cp_step_try_c(void);
int32_t rt_cp_step_parse(void);
int32_t rt_cp_step_load_deps(void);
int32_t rt_cp_step_open_out(void);
int32_t rt_cp_step_prerun(void);
int32_t rt_cp_step_pipeline(void);
int32_t rt_cp_step_finish(void);

/* work-slot indices from rt_run_compiler_parsed.x */
static int32_t pp_path(void) { return 0; }
static int32_t pp_out_path(void) { return 2; }
static int32_t pp_kind(void) { return 13; }
static int32_t pp_code(void) { return 14; }
static int32_t pp_msg(void) { return 15; }
static int32_t pp_lib(void) { return 16; }
static int32_t pp_opt(void) { return 17; }
static int32_t pp_argv(void) { return 18; }
static int32_t pp_target(void) { return 21; }
static int32_t pp_defs(void) { return 22; }
static int32_t pi_nlib(void) { return 0; }
static int32_t pi_want_asm(void) { return 4; }
static int32_t pi_ndef(void) { return 6; }
static int32_t pi_use_lto(void) { return 7; }
static int32_t pi_argc(void) { return 8; }
static int32_t pi_ec(void) { return 9; }

int32_t driver_run_compiler_parsed(uint8_t *p, int32_t argc, uint8_t *argv) {
  uint8_t *path;
  uint8_t *outp;
  uint8_t *lib;
  int32_t nlib;
  int32_t want_asm;
  uint8_t *target;
  uint8_t *opt;
  int32_t use_lto;
  int32_t ndef;
  uint8_t *defs;
  uint8_t *k;
  uint8_t *c;
  uint8_t *m;
  int32_t rc;

  if (p == 0)
    return 1;
  driver_bump_stack_limit();
  path = driver_parsed_input_path(p);
  outp = driver_parsed_out_path(p);
  lib = driver_parsed_lib_roots(p);
  nlib = driver_parsed_n_lib_roots(p);
  want_asm = driver_parsed_want_asm(p);
  target = driver_parsed_target(p);
  opt = driver_parsed_opt_level(p);
  use_lto = driver_parsed_use_lto(p);
  if (path == 0)
    return 1;
  if (driver_check_only_get() != 0)
    want_asm = 0;
  if (want_asm != 0) {
    lib = driver_asm_bind_lib_roots(lib, nlib, &nlib);
    return driver_run_asm_backend(path, outp, lib, nlib, target, argc, argv);
  }
  driver_parsed_work_reset();
  driver_parsed_work_p_set(pp_path(), path);
  driver_parsed_work_p_set(pp_out_path(), outp);
  driver_parsed_work_p_set(pp_target(), target);
  driver_parsed_work_p_set(pp_argv(), argv);
  driver_parsed_work_p_set(pp_opt(), opt);
  driver_parsed_work_i_set(pi_use_lto(), use_lto);
  driver_parsed_work_i_set(pi_argc(), argc);
  driver_parsed_work_i_set(pi_want_asm(), want_asm);
  lib = driver_asm_bind_lib_roots(lib, nlib, &nlib);
  driver_parsed_work_p_set(pp_lib(), lib);
  driver_parsed_work_i_set(pi_nlib(), nlib);
  ndef = driver_asm_collect_defines(argc, argv);
  defs = driver_asm_defines_as_u8();
  driver_parsed_work_i_set(pi_ndef(), ndef);
  driver_parsed_work_p_set(pp_defs(), defs);
  k = (uint8_t *)malloc(32);
  c = (uint8_t *)malloc(16);
  m = (uint8_t *)malloc(64);
  if (k == 0)
    return 1;
  if (c == 0) {
    free(k);
    return 1;
  }
  if (m == 0) {
    free(k);
    free(c);
    return 1;
  }
  driver_parsed_work_p_set(pp_kind(), k);
  driver_parsed_work_p_set(pp_code(), c);
  driver_parsed_work_p_set(pp_msg(), m);
  rc = rt_cp_step_read_pp();
  if (rc != 0) {
    driver_parsed_work_cleanup();
    return 1;
  }
  rc = rt_cp_step_try_c();
  if (rc == 2) {
    rc = driver_parsed_work_i_get(pi_ec());
    driver_parsed_work_cleanup();
    return rc;
  }
  if (rc != 0) {
    driver_parsed_work_cleanup();
    return 1;
  }
  rc = rt_cp_step_parse();
  if (rc != 0) {
    driver_parsed_work_cleanup();
    return 1;
  }
  rc = rt_cp_step_load_deps();
  if (rc != 0) {
    driver_parsed_work_cleanup();
    return 1;
  }
  rc = rt_cp_step_open_out();
  if (rc != 0) {
    driver_parsed_work_cleanup();
    return 1;
  }
  rc = rt_cp_step_prerun();
  if (rc != 0) {
    driver_parsed_work_cleanup();
    return 1;
  }
  rc = rt_cp_step_pipeline();
  if (rc == 2) {
    /* check-only success */
    driver_parsed_work_cleanup();
    return 0;
  }
  if (rc != 0) {
    driver_parsed_work_cleanup();
    return 1;
  }
  rc = rt_cp_step_finish();
  driver_parsed_work_cleanup();
  return rc;
}

#endif /* __APPLE__ */
