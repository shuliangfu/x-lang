/* Host-gcc twin of driver_diag_append_i32
 * (runtime_driver_diagnostic_thin.x). Official source increments n
 * and divides tt in the digit-count loop, increments j / pow in the
 * power loop, and does at = at + 1 / i = i - 1 in the emit loop.
 * The landed official Darwin body drops all three (digit-count
 * back-edge with no n / tt update, infinite when v > 0), so official
 * run / -c hangs in driver_print_x_smoke_summary after the s305
 * emit-order count/at keepers made tiny-probe codegen succeed.
 * Same dropped-increment class as s301 / s302 / s303. Do not unwind
 * s285, s295 G.7, or s305. PLATFORM: Darwin official first-wins /
 * LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
int32_t driver_diag_append_i32(uint8_t *dst, int32_t cap, int32_t at, int32_t val) {
  int32_t v;
  int32_t n;
  int32_t tt;
  int32_t i;
  int32_t pow;
  int32_t j;
  int32_t q;
  int32_t dig;

  if (dst == 0) {
    return at;
  }
  if (at + 1 >= cap) {
    return at;
  }
  v = val;
  if (v < 0) {
    dst[at] = 45;
    at = at + 1;
    if (at + 1 >= cap) {
      return at;
    }
    v = 0 - v;
  }
  if (v == 0) {
    dst[at] = 48;
    at = at + 1;
    dst[at] = 0;
    return at;
  }
  n = 0;
  tt = v;
  while (tt > 0) {
    n = n + 1;
    tt = tt / 10;
  }
  i = n;
  while (i > 0) {
    if (at + 1 >= cap) {
      break;
    }
    pow = 1;
    j = 1;
    while (j < i) {
      pow = pow * 10;
      j = j + 1;
    }
    q = v / pow;
    dig = q;
    while (dig >= 10) {
      dig = dig - 10;
    }
    dst[at] = (uint8_t)(dig + 48);
    at = at + 1;
    i = i - 1;
  }
  dst[at] = 0;
  return at;
}
#endif
