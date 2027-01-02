/* s343: Darwin product rt_cp_step_try_c drops all pack loads and the
 * driver_parsed_try_c_after_pp call. Authority rt_run_compiler_parsed.x:644.
 * Product T ~232B: zero-init locals, compare rc(0) to -2 (never eq), set
 * pi_ec=0, return 2. Caller then returns pi_ec (0) without parse → check
 * false green on .x (e.g. fmt_check_cmd_thin.x rc=0 empty while parse never
 * runs). Host-cc twin restores pack loads + try_c_after_pp; -2 → return 0
 * (continue .x), else set pi_ec and return 2. Do not fold STALE LEAF /
 * diag_snap_load_usize / wholesale glue parents. Does not claim check green
 * / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stddef.h>

#if defined(__APPLE__)

uint8_t *driver_parsed_work_p_get(int32_t i);
int32_t driver_parsed_work_i_get(int32_t i);
void driver_parsed_work_i_set(int32_t i, int32_t v);
size_t driver_parsed_work_z_get(int32_t i);
/*
 * PLATFORM: MACOS|DARWIN — the linked callee is the product body, which
 * reads each stack argument from its own 8-byte slot. Darwin gcc packs
 * use_lto and ndef as two int32s in one slot and then places defs 8 bytes
 * early. Declaring those two stack values int64_t makes this caller store
 * them in the slots the product callee reads. nlib and argc stay int32_t
 * because they are register arguments.
 */
int32_t driver_parsed_try_c_after_pp(uint8_t *path, uint8_t *src, size_t src_len,
                                    uint8_t *lib, int32_t nlib, uint8_t *outp,
                                    int32_t argc, uint8_t *argv, uint8_t *opt,
                                    int64_t use_lto, int64_t ndef, uint8_t *defs);

static int32_t pp_path(void) { return 0; }
static int32_t pp_src(void) { return 1; }
static int32_t pp_out_path(void) { return 2; }
static int32_t pp_lib(void) { return 16; }
static int32_t pp_opt(void) { return 17; }
static int32_t pp_argv(void) { return 18; }
static int32_t pp_defs(void) { return 22; }
static int32_t pi_nlib(void) { return 0; }
static int32_t pi_ndef(void) { return 6; }
static int32_t pi_use_lto(void) { return 7; }
static int32_t pi_argc(void) { return 8; }
static int32_t pi_ec(void) { return 9; }
static int32_t pz_slen(void) { return 0; }

int32_t rt_cp_step_try_c(void) {
  uint8_t *path;
  uint8_t *src;
  size_t src_len;
  uint8_t *lib;
  int32_t nlib;
  uint8_t *outp;
  int32_t argc;
  uint8_t *argv;
  uint8_t *opt;
  int32_t use_lto;
  int32_t ndef;
  uint8_t *defs;
  int32_t rc;

  path = driver_parsed_work_p_get(pp_path());
  src = driver_parsed_work_p_get(pp_src());
  src_len = driver_parsed_work_z_get(pz_slen());
  lib = driver_parsed_work_p_get(pp_lib());
  nlib = driver_parsed_work_i_get(pi_nlib());
  outp = driver_parsed_work_p_get(pp_out_path());
  argc = driver_parsed_work_i_get(pi_argc());
  argv = driver_parsed_work_p_get(pp_argv());
  opt = driver_parsed_work_p_get(pp_opt());
  use_lto = driver_parsed_work_i_get(pi_use_lto());
  ndef = driver_parsed_work_i_get(pi_ndef());
  defs = driver_parsed_work_p_get(pp_defs());
  rc = driver_parsed_try_c_after_pp(path, src, src_len, lib, nlib, outp, argc,
                                   argv, opt, (int64_t)use_lto, (int64_t)ndef, defs);
  if (rc == (0 - 2)) {
    return 0;
  }
  driver_parsed_work_i_set(pi_ec(), rc);
  return 2;
}

#endif /* __APPLE__ */
