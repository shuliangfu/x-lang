/*
 * s448: Darwin typeck_x_type_size_from_layout_glue is the m8 reloc stub
 * mov w0, #8; ret. glue_type_size_simple hits that stub for a named
 * layout, so [2]Quad stays esz 8 and the copy stores only field a.
 * Pair is also 8, so the stub matched Pair by accident.
 * This TU returns glue_struct_layout_metrics_c's size. The metrics twin
 * calls the winner field size, so two i64 fields total 16 and two i32
 * fields stay 8. Do not define the align glue. Do not edit the .x.
 * Do not retwin the index gates. Does not claim three-end L4.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_struct_layout_metrics_c(void *module, void *arena, int32_t li, int32_t depth,
                                            int32_t check_pad, int32_t *out_sz, int32_t *out_al);

int32_t typeck_x_type_size_from_layout_glue(void *module, void *arena, int32_t li, int32_t depth) {
    int32_t z2;
    int32_t al2;
    if (li < 0) {
        return 0;
    }
    z2 = 0;
    al2 = 1;
    if (glue_struct_layout_metrics_c(module, arena, li, depth, 0, &z2, &al2) != 0) {
        return 0;
    }
    return z2;
}
