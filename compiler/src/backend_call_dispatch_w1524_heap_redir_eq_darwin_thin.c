/*
 * s410: Darwin tip backend_call_dispatch_w1524_heap_redir_eq.
 * Authority: compiler/src/asm/backend_call_dispatch.x w1524_heap_redir_eq.
 * The linked body compares name[j] with s[j] and jumps back to the
 * loop head without j = j + 1. Equal length and an equal first byte
 * never return, so p.a as i64 does not finish compiling.
 * This twin keeps the increment. Do not edit the .x. Do not retwin s409.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

int32_t backend_call_dispatch_w1524_heap_redir_eq(uint8_t *name, int32_t nlen,
                                                 uint8_t *s, int32_t slen) {
    int32_t j;
    int32_t a;
    int32_t b;

    if (nlen != slen) {
        return 0;
    }
    j = 0;
    while (j < slen) {
        a = (int32_t)name[j];
        b = (int32_t)s[j];
        if (a != b) {
            return 0;
        }
        j = j + 1;
    }
    return 1;
}
