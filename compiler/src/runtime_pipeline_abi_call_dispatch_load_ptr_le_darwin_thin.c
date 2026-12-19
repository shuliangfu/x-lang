/* s374: Darwin tip call_dispatch_load_ptr_le.
 * Authority: compiler/src/asm/backend_call_dispatch.x
 * call_dispatch_load_ptr_le.
 * The linked body loads p[off] and p[off+4], shifts the second by 32,
 * and returns their sum. Bytes 1, 2, 3, 5, 6, and 7 are absent.
 * A heap module pointer 0x10b3615d0 therefore comes back as 0x1000000d0.
 * pipe_imp_find_slot misses that key, kind_at returns 0, and hello -o
 * falls into the method tail. This twin loads all eight little-endian
 * bytes, then adds the high half shifted by 32.
 * Do not re-fold s368-s373.
 * Does not claim hello green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

#if defined(__APPLE__)

uint8_t *call_dispatch_load_ptr_le(uint8_t *p, int32_t off) {
  uint64_t m;
  uint64_t m2;
  uint64_t m3;
  uint64_t lo;
  uint64_t hi;
  if (p == 0) {
    return 0;
  }
  m = 256;
  m2 = 65536;
  m3 = 16777216;
  lo = (uint64_t)p[off];
  lo = lo + ((uint64_t)p[off + 1] * m);
  lo = lo + ((uint64_t)p[off + 2] * m2);
  lo = lo + ((uint64_t)p[off + 3] * m3);
  hi = (uint64_t)p[off + 4];
  hi = hi + ((uint64_t)p[off + 5] * m);
  hi = hi + ((uint64_t)p[off + 6] * m2);
  hi = hi + ((uint64_t)p[off + 7] * m3);
  return (uint8_t *)(lo + (hi << 32));
}

#endif
