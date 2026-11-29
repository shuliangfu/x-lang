/* Host-gcc twin of xlang_output_want_exe and
 * xlang_output_is_elf_o (labi_path_pure.x / runtime_link_abi.x).
 * Official source increments n in `while (path[n] != 0) { n = n + 1; }`.
 * The landed src/runtime_link_abi.o body (mtime 2026-11-28) drops
 * the increment and branches back to the path[n] load. Official
 * -backend asm -c / run hung in rt_ab_step_open_out at
 * xlang_output_want_exe; after the want_exe keeper landed, the
 * same official probe hung in xlang_output_is_elf_o (sample 100%
 * at the path[n] load). Nov 7 keeps the increment on both faces.
 * Official try-labi-prefer skipped this leaf as up-to-date.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS.
 * Do not unwind s295 G.7 or s300 wrappers. */
#include <stdint.h>

int32_t xlang_output_want_exe(uint8_t *path) {
  int32_t n;

  if (path == 0) {
    return 0;
  }
  if (path[0] == 0) {
    return 0;
  }
  n = 0;
  while (path[n] != 0) {
    n = n + 1;
  }
  if (n >= 2) {
    if (path[n - 2] == 46) {
      if (path[n - 1] == 111) {
        return 0;
      }
      if (path[n - 1] == 79) {
        return 0;
      }
      if (path[n - 1] == 115) {
        return 0;
      }
    }
  }
  if (n >= 4) {
    if (path[n - 4] == 46) {
      if (path[n - 3] == 111) {
        if (path[n - 2] == 98) {
          if (path[n - 1] == 106) {
            return 0;
          }
        }
      }
    }
  }
  return 1;
}

int32_t xlang_output_is_elf_o(uint8_t *path) {
  int32_t n;

  if (path == 0) {
    return 0;
  }
  n = 0;
  while (path[n] != 0) {
    n = n + 1;
  }
  if (n >= 2) {
    if (path[n - 2] == 46) {
      if (path[n - 1] == 111) {
        return 1;
      }
      if (path[n - 1] == 79) {
        return 1;
      }
    }
  }
  if (n >= 4) {
    if (path[n - 4] == 46) {
      if (path[n - 3] == 111) {
        if (path[n - 2] == 98) {
          if (path[n - 1] == 106) {
            return 1;
          }
        }
      }
    }
  }
  return 0;
}
