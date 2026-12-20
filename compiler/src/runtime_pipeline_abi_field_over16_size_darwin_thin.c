/*
 * s460: Darwin glue_field_access_call_base_rvalue_elf_c in pabi_weak.o
 * asks glue_type_size_simple__demoted how big a call return is. That
 * body does not see a named struct in the current module, so Flag stays
 * at or under 16 bytes and the existing x8 arm is skipped. The store
 * that follows then copies from x0.
 * This TU returns the winner size when it is bigger than 16. A winner
 * size of 16 bytes or less is handed back to the demoted body, so
 * register returns stay on the old path. Link retargets only the one
 * size reloc inside that field function. Do not edit the .x. Do not
 * add LINK_WINNERS. Does not claim three-end L4.
 * PLATFORM: MACOS|DARWIN — AAPCS64 x8 slot for a return bigger than 16.
 */
#include <stdint.h>

extern int32_t glue_type_size_simple(void *module, void *arena, int32_t ty_ref, int32_t depth);
extern int32_t glue_type_size_simple__demoted(void *module, void *arena, int32_t ty_ref, int32_t depth);

int32_t glue_type_size_simple__s460_over16(void *module, void *arena, int32_t ty_ref, int32_t depth) {
    int32_t strong;

    strong = glue_type_size_simple(module, arena, ty_ref, depth);
    if (strong > 16) {
        return strong;
    }
    return glue_type_size_simple__demoted(module, arena, ty_ref, depth);
}
