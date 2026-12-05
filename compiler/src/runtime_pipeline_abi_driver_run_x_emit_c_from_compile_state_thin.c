/* s334: official driver_run_x_emit_c_from_compile_state seeds path/lib and
 * calls driver_run_x_emit_c, but never forwards state.out_path_* .
 * rt_xe_step_finish always driver_x_emit_fwrite_stdout (fd 1), so
 * `build -E -o PATH` writes C to stdout and leaves PATH empty.
 * Proven: at entry out_path_len>0 and out_path_buf holds -o; no BL uses it.
 * Authority rt_dispatch_impl.x:266. Broken T ~812B → whole-function Darwin
 * host-cc LINK_WINNERS: same setup, then if out_path_len>0 dup2 the file
 * onto fd 1 around driver_run_x_emit_c (smoke/diag stay on stderr).
 * Do not invent check CHK001 as this UNIQUE. Do not unwind s285, s295 G.7,
 * s307-s333. Not STEP7 / 跑通 by itself.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

#if defined(__APPLE__)

typedef struct RtDispatchState {
  uint8_t path_buf[512];
  int32_t path_len;
  uint8_t out_path_buf[512];
  int32_t out_path_len;
  /* remainder unused by this twin */
} RtDispatchState;

int32_t driver_run_x_emit_c_set_emit_extern(int32_t v);
int32_t driver_run_x_emit_c_set_path(uint8_t *path, int32_t path_len);
int32_t driver_run_x_emit_c_set_lib(int32_t i, uint8_t *buf, int32_t len);
int32_t driver_run_x_emit_c_set_n_lib_roots(int32_t n);
int32_t driver_run_x_emit_c(void);
uint8_t *driver_dispatch_lib_roots_from_key(uint8_t *lib_key, int32_t *n_out);
uint8_t *driver_dispatch_lib_root_at(uint8_t *roots, int32_t i);
int32_t rt_di_argv_has_e_extern(int32_t argc, uint8_t *argv);

int32_t driver_run_x_emit_c_from_compile_state(RtDispatchState *state,
                                               int32_t argc, uint8_t *argv) {
  int32_t want_extern;
  int32_t n;
  uint8_t *roots;
  int32_t k;
  uint8_t *row;
  size_t llen;
  uint8_t *dot;
  int32_t rc;
  int out_fd;
  int saved_fd;
  int32_t olen;

  if (state == 0)
    return 1;
  if (state->path_len <= 0)
    return 1;

  want_extern = rt_di_argv_has_e_extern(argc, argv);
  driver_run_x_emit_c_set_emit_extern(want_extern);
  driver_run_x_emit_c_set_path(&state->path_buf[0], state->path_len);
  n = 0;
  roots = driver_dispatch_lib_roots_from_key((uint8_t *)state, &n);
  if (n <= 0) {
    dot = (uint8_t *)malloc(4);
    if (dot == 0)
      return 1;
    dot[0] = 46;
    dot[1] = 0;
    driver_run_x_emit_c_set_lib(0, dot, 1);
    driver_run_x_emit_c_set_n_lib_roots(1);
    free(dot);
  } else {
    k = 0;
    while (k < n) {
      row = driver_dispatch_lib_root_at(roots, k);
      if (row == 0)
        llen = 0;
      else
        llen = strlen((const char *)row);
      driver_run_x_emit_c_set_lib(k, row, (int32_t)llen);
      k = k + 1;
    }
    driver_run_x_emit_c_set_n_lib_roots(n);
  }

  /* s334: honor -o by redirecting stdout (fwrite_stdout → fd 1). */
  out_fd = -1;
  saved_fd = -1;
  olen = state->out_path_len;
  if (olen > 0 && olen < 512) {
    state->out_path_buf[olen] = 0;
    out_fd = open((const char *)&state->out_path_buf[0],
                  O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out_fd < 0)
      return 1;
    saved_fd = dup(1);
    if (saved_fd < 0) {
      close(out_fd);
      return 1;
    }
    if (dup2(out_fd, 1) < 0) {
      close(out_fd);
      close(saved_fd);
      return 1;
    }
    close(out_fd);
    out_fd = -1;
  }

  rc = driver_run_x_emit_c();

  if (saved_fd >= 0) {
    fflush(stdout);
    (void)dup2(saved_fd, 1);
    close(saved_fd);
  }
  return rc;
}
#endif
