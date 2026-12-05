/* s346: Darwin product rt_cp_step_open_out drops pack loads, malloc, and
 * driver_parsed_open_out_file (~276B). Authority rt_run_compiler_parsed.x:932.
 * Product zero-inits tmp; tmp==0 → return 1 before any open. Check may pass
 * null out_path; open_out_file then sets emit_stdout and returns stdout — so
 * the product fail is not a legitimate check-only skip. Host-cc twin restores
 * work_p_get / malloc(256) / memset / open_out_file / work slot stores.
 * Do not re-fold s330/s336-s345. Do not invent check writing a real -o file.
 * Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__APPLE__)

uint8_t *driver_parsed_work_p_get(int32_t i);
void driver_parsed_work_p_set(int32_t i, uint8_t *v);
void driver_parsed_work_i_set(int32_t i, int32_t v);
uint8_t *driver_parsed_open_out_file(uint8_t *out_path, uint8_t *tmp_c_out64,
                                    int32_t *emit_stdout);

static int32_t pp_out_path(void) { return 2; }
static int32_t pp_cf(void) { return 19; }
static int32_t pp_tmpc(void) { return 20; }
static int32_t pi_emit_stdout(void) { return 5; }

int32_t rt_cp_step_open_out(void) {
  uint8_t *outp;
  uint8_t *tmp;
  uint8_t *cf;
  int32_t emit_stdout;

  outp = 0;
  tmp = 0;
  cf = 0;
  emit_stdout = 0;
  outp = driver_parsed_work_p_get(pp_out_path());
  tmp = (uint8_t *)malloc(256);
  if (tmp == 0) {
    return 1;
  }
  memset(tmp, 0, 256);
  cf = driver_parsed_open_out_file(outp, tmp, &emit_stdout);
  if (cf == 0) {
    free(tmp);
    return 1;
  }
  driver_parsed_work_p_set(pp_cf(), cf);
  driver_parsed_work_p_set(pp_tmpc(), tmp);
  driver_parsed_work_i_set(pi_emit_stdout(), emit_stdout);
  return 0;
}

#endif /* __APPLE__ */
