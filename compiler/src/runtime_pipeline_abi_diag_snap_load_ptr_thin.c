/* s335: Darwin product diag_snap_load_ptr rebuilds LE pointer bytes via
 * m=256 / m2=m*m / m4=m2*m2 multiplies. Product typool collapses m4 to 0
 * (32-bit wrap on m2*m2), so bytes[4..7] never contribute → high 32 bits
 * of every loaded pointer are cleared.
 * Proof (s334 tip, build -E smoke): diag_set_file stores full path
 * 0x00000001089d1320 into diag_ctx_base()[0]; slot stays intact through
 * smoke; diag_ctx_get_file → diag_snap_load_ptr returns 0x00000000089d1320
 * (truncated). s333 readable-cstr guard then skips → smoke ` --> :0:0`.
 * Authority diag_thin.x:443 (byte rebuild). Broken T ~756B → whole-function
 * Darwin host-cc LINK_WINNERS first-wins: plain LE 64-bit load.
 * Do not invent check CHK001 as this UNIQUE (CHK001 is separate:
 * driver_run_compiler_parsed drops pack field loads → path==0 → rc=1).
 * Do not unwind s285, s295 G.7, s307-s334. Does not claim 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

int64_t diag_snap_load_ptr(uint8_t *snap, int32_t off) {
  uint8_t *q;
  uint64_t bits;
  if (!snap)
    return 0;
  q = snap + (int64_t)off;
  bits = (uint64_t)q[0]
       | ((uint64_t)q[1] << 8)
       | ((uint64_t)q[2] << 16)
       | ((uint64_t)q[3] << 24)
       | ((uint64_t)q[4] << 32)
       | ((uint64_t)q[5] << 40)
       | ((uint64_t)q[6] << 48)
       | ((uint64_t)q[7] << 56);
  return (int64_t)bits;
}

#endif /* __APPLE__ */
