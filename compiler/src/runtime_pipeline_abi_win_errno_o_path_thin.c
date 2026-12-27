/* Path of the user-link __errno_location object.
 * cwd compiler/ uses the bare leaf; repo-root probes use compiler/.
 * PLATFORM: WINDOWS. */
#include <stdio.h>

static int xlang_win_errno_o_readable(const char *path) {
    FILE *f = fopen(path, "rb");
    if (f == 0) {
        return 0;
    }
    fclose(f);
    return 1;
}

const char *xlang_win_errno_location_o_path(void) {
    static const char *leaf = "win_errno_location.o";
    static const char *nested = "compiler/win_errno_location.o";
    if (xlang_win_errno_o_readable(leaf)) {
        return leaf;
    }
    if (xlang_win_errno_o_readable(nested)) {
        return nested;
    }
    return nested;
}
