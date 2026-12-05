/* s350: Darwin product typool driver_lib_roots_from_key (~236B @0x100379f30)
 * drops the driver_emit_lib_root_count call; local n stays 0 → always
 * driver_lib_root_default(".") and return 1. check injects three -L into
 * emit sidecar (emit_lib_root_count=3) but emit→parsed handoff via
 * driver_dispatch_lib_roots_from_key / from_key never sees them → BIND
 * n_lib=1 "." → IMP001 cannot open import codegen_outbuf.x.
 * Authority rt_lib_root.x:163. Host-cc twin restores count + fill rows
 * via emit len/copy. Do not re-fold s349 validate / s348 diag / s344
 * parse. Do not invent -L src/codegen stub. Prefer-M2 / STALE LEAF is
 * not this fold. Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

extern int32_t driver_emit_lib_root_count(uint8_t *state);
extern int32_t driver_emit_lib_root_len(uint8_t *state, int32_t i);
extern void driver_emit_lib_root_copy(uint8_t *state, int32_t i, uint8_t *dst,
                                     int32_t cap);
extern void driver_lib_root_default(char *root_buf);

static void rt_lib_root_write_dot_host(char *row) {
  row[0] = 46;
  row[1] = 0;
}

static void rt_lib_root_one_row_host(uint8_t *lib_key, const char **out_arr,
                                    char *bufs, int32_t i) {
  char *row;
  int32_t llen;

  row = bufs + (i * 512);
  llen = driver_emit_lib_root_len(lib_key, i);
  if (llen <= 0 || llen >= 512) {
    rt_lib_root_write_dot_host(row);
  } else {
    driver_emit_lib_root_copy(lib_key, i, (uint8_t *)row, 512);
    row[llen] = 0;
  }
  out_arr[i] = row;
}

int32_t driver_lib_roots_from_key(uint8_t *lib_key, const char **out_arr,
                                 char *bufs) {
  int32_t n;
  int32_t i;

  n = driver_emit_lib_root_count(lib_key);
  if (n <= 0) {
    driver_lib_root_default(bufs);
    out_arr[0] = bufs;
    return 1;
  }
  if (n > 16)
    n = 16;
  i = 0;
  while (i < n) {
    rt_lib_root_one_row_host(lib_key, out_arr, bufs, i);
    i = i + 1;
  }
  return n;
}

#endif /* __APPLE__ */
