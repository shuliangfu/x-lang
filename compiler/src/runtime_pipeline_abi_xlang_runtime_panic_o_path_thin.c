/* s310: official xlang_runtime_panic_o_path typool typool-correct
 * increments L/si/i/j/k in the path ladder; the landed official
 * Darwin body drops the argv0 last-sep i increment and the
 * last_sep_i store (back-edge 0x100214850 -> 0x1002147d4,
 * infinite when argv0[0] != 0). typool typool-first T typool typool-on
 * typool typool-this typool typool-path typool typool-is typool typool-this typool typool-face.
 * Official durable buffers typool typool-shown typool typool-not typool typool-exported
 * on the product; this twin keeps its own 512/4096 statics so it
 * does not invent a second strong T. LINK_WINNERS first-wins so
 * s308 G.7 retarget binds rewritten same-TU refs to this short
 * name. Do not unwind s285, s295 G.7, s307, s308, or s309.
 * Do not invent sibling ladders as this UNIQUE.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>
#include <unistd.h>

#if defined(__APPLE__)
uint8_t *xlang_runtime_o_realpath_if_exists(uint8_t *path, uint8_t *resolved);
uint8_t *asm_link_obj_skip_missing(uint8_t *path);

static uint8_t g_s310_panic_o_path_buf[512];
static uint8_t g_s310_panic_o_path_resolved[4096];

uint8_t *xlang_runtime_panic_o_path(uint8_t *argv0) {
  uint8_t *hit;
  uint8_t cwd[512];
  uint8_t *gp;
  int32_t L;
  uint8_t *suf;
  int32_t si;
  int32_t i;
  int32_t last_sep_i;
  int32_t n;
  int32_t j;
  uint8_t *leaf;
  int32_t k;
  uint8_t *sm;

  g_s310_panic_o_path_buf[0] = 0;
  g_s310_panic_o_path_resolved[0] = 0;
  hit = 0;

  hit = xlang_runtime_o_realpath_if_exists((uint8_t *)"runtime_panic.o",
                                           &g_s310_panic_o_path_resolved[0]);
  if (hit != 0) {
    return hit;
  }

  hit = xlang_runtime_o_realpath_if_exists((uint8_t *)"compiler/runtime_panic.o",
                                           &g_s310_panic_o_path_resolved[0]);
  if (hit != 0) {
    return hit;
  }

  gp = (uint8_t *)getcwd((char *)&cwd[0], 488);
  if (gp != 0) {
    L = 0;
    while (cwd[L] != 0) {
      L = L + 1;
    }
    if (L + 24 < 512) {
      suf = (uint8_t *)"/compiler/runtime_panic.o";
      si = 0;
      while (si <= 24) {
        cwd[L + si] = suf[si];
        si = si + 1;
      }
      hit = xlang_runtime_o_realpath_if_exists(&cwd[0],
                                               &g_s310_panic_o_path_resolved[0]);
      if (hit != 0) {
        return hit;
      }
    }
  }

  if (argv0 != 0) {
    if (argv0[0] != 0) {
      i = 0;
      last_sep_i = -1;
      while (argv0[i] != 0) {
        if (argv0[i] == 47) {
          last_sep_i = i;
        }
        i = i + 1;
      }
      n = 0;
      if (last_sep_i >= 0) {
        if (last_sep_i >= 512 - 20) {
          return &g_s310_panic_o_path_buf[0];
        }
        j = 0;
        while (j < last_sep_i) {
          g_s310_panic_o_path_buf[j] = argv0[j];
          j = j + 1;
        }
        g_s310_panic_o_path_buf[last_sep_i] = 0;
        n = last_sep_i;
      } else {
        g_s310_panic_o_path_buf[0] = 46;
        g_s310_panic_o_path_buf[1] = 0;
        n = 1;
      }
      if (n + 18 < 512) {
        leaf = (uint8_t *)"/runtime_panic.o";
        k = 0;
        while (leaf[k] != 0) {
          g_s310_panic_o_path_buf[n + k] = leaf[k];
          k = k + 1;
        }
        g_s310_panic_o_path_buf[n + k] = 0;
        hit = xlang_runtime_o_realpath_if_exists(&g_s310_panic_o_path_buf[0],
                                                 &g_s310_panic_o_path_resolved[0]);
        if (hit != 0) {
          return hit;
        }
        sm = asm_link_obj_skip_missing(&g_s310_panic_o_path_buf[0]);
        if (sm != 0) {
          return &g_s310_panic_o_path_buf[0];
        }
      }
    }
  }
  return &g_s310_panic_o_path_buf[0];
}

#endif
