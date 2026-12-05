/* s327: official driver_run_x_emit_c typool body drops the prologue
 * calls path = driver_x_emit_take_c_path(), typeck_set_allow_legacy_extern_calls(1),
 * take_want_extern, malloc for kind/code/msg, and all rt_xe_step_* (read_pp /
 * parse / load_deps / prerun / finish). Product stores path=0 then immediately
 * returns 1 — silent build -E rc=1 empty (~17ms), no hang. Authority
 * rt_run_x_emit.x:1155. Size of broken T ~936B so whole-function host-cc
 * first-wins is in-bounds (unlike s326 25KB parent peel). Do not invent
 * check CHK001 as this UNIQUE unless pinned. Do not unwind s285, s295 G.7,
 * s307-s326. Darwin-only; LINK_WINNERS first-wins.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdlib.h>

#if defined(__APPLE__)
int32_t typeck_set_allow_legacy_extern_calls(int32_t allow);
void driver_x_emit_work_reset(void);
uint8_t *driver_x_emit_take_c_path(void);
void driver_x_emit_work_p_set(int32_t i, uint8_t *v);
void driver_x_emit_stdout_set_unbuffered(void);
int32_t driver_x_emit_take_want_extern(void);
int32_t driver_x_emit_try_extern_via_cparser(uint8_t *path);
void driver_x_emit_work_cleanup(void);
int32_t rt_xe_step_read_pp(void);
int32_t rt_xe_step_parse(void);
int32_t rt_xe_step_load_deps(void);
int32_t rt_xe_step_prerun(void);
int32_t rt_xe_step_finish(void);
int32_t driver_typeck_hard_diag_count(void);

/* wp_* constants from rt_run_x_emit.x */
static int32_t wp_path(void) { return 0; }
static int32_t wp_kind(void) { return 19; }
static int32_t wp_code(void) { return 20; }
static int32_t wp_msg(void) { return 21; }

int32_t driver_run_x_emit_c(void) {
  uint8_t *path;
  int32_t want;
  uint8_t *k;
  uint8_t *c;
  uint8_t *m;
  int32_t rc;
  int32_t old_legacy;

  old_legacy = typeck_set_allow_legacy_extern_calls(1);
  driver_x_emit_work_reset();
  path = driver_x_emit_take_c_path();
  if (path == 0) {
    typeck_set_allow_legacy_extern_calls(old_legacy);
    return 1;
  }
  driver_x_emit_work_p_set(wp_path(), path);
  driver_x_emit_stdout_set_unbuffered();
  want = driver_x_emit_take_want_extern();
  if (want != 0) {
    rc = driver_x_emit_try_extern_via_cparser(path);
    typeck_set_allow_legacy_extern_calls(old_legacy);
    return rc;
  }
  k = (uint8_t *)malloc(32);
  c = (uint8_t *)malloc(16);
  m = (uint8_t *)malloc(64);
  if (k == 0) {
    typeck_set_allow_legacy_extern_calls(old_legacy);
    return 1;
  }
  if (c == 0) {
    free(k);
    typeck_set_allow_legacy_extern_calls(old_legacy);
    return 1;
  }
  if (m == 0) {
    free(k);
    free(c);
    typeck_set_allow_legacy_extern_calls(old_legacy);
    return 1;
  }
  driver_x_emit_work_p_set(wp_kind(), k);
  driver_x_emit_work_p_set(wp_code(), c);
  driver_x_emit_work_p_set(wp_msg(), m);

  rc = rt_xe_step_read_pp();
  if (rc != 0) {
    driver_x_emit_work_cleanup();
    typeck_set_allow_legacy_extern_calls(old_legacy);
    return 1;
  }
  rc = rt_xe_step_parse();
  if (rc != 0) {
    driver_x_emit_work_cleanup();
    typeck_set_allow_legacy_extern_calls(old_legacy);
    return 1;
  }
  rc = rt_xe_step_load_deps();
  if (rc != 0) {
    driver_x_emit_work_cleanup();
    typeck_set_allow_legacy_extern_calls(old_legacy);
    return 1;
  }
  rc = rt_xe_step_prerun();
  if (rc == 0 && driver_typeck_hard_diag_count() > 0) {
    rc = 1;
  }
  if (rc != 0) {
    driver_x_emit_work_cleanup();
    typeck_set_allow_legacy_extern_calls(old_legacy);
    return 1;
  }
  rc = rt_xe_step_finish();
  driver_x_emit_work_cleanup();
  typeck_set_allow_legacy_extern_calls(old_legacy);
  if (rc == 0 && driver_typeck_hard_diag_count() > 0) {
    rc = 1;
  }
  return rc;
}
#endif
