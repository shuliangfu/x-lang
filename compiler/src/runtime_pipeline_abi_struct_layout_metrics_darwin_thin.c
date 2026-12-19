/*
 * s448: Darwin glue_struct_layout_metrics_c lived in the same object as
 * the egg glue_type_size_simple. g05 renames that egg to
 * glue_type_size_simple__demoted and the metrics call follows, so a
 * named i64 field sizes as 4. Two i64 fields then total 8. The offset
 * thin calls the winner, so field b of Quad still sits at +8, and the
 * array stride stores only field a.
 * This TU calls the winner glue_type_size_simple and
 * glue_type_align_simple. Pair stays 8 (two i32). Do not edit the .x.
 * Do not retwin s417 or the index gates. Does not claim three-end L4.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t pipeline_module_num_struct_layouts_at(void *module);
extern int32_t pipeline_module_struct_layout_num_fields(void *module, int32_t li);
extern int32_t pipeline_module_struct_layout_allow_padding_at(void *module, int32_t li);
extern int32_t pipeline_module_struct_layout_name_len(void *module, int32_t li);
extern void pipeline_module_struct_layout_name_into(void *module, int32_t li, uint8_t *out);
extern int32_t pipeline_module_struct_layout_packed_at(void *module, int32_t li);
extern int32_t pipeline_module_struct_layout_field_type_ref(void *module, int32_t li, int32_t j);
extern int32_t pipeline_module_struct_layout_field_name_len(void *module, int32_t li, int32_t j);
extern void pipeline_module_struct_layout_field_name_into(void *module, int32_t li, int32_t j, uint8_t *out);
extern int32_t pipeline_module_struct_layout_field_align_at(void *module, int32_t li, int32_t j);
extern int32_t glue_type_size_simple(void *module, void *arena, int32_t ty_ref, int32_t depth);
extern int32_t glue_type_align_simple(void *module, void *arena, int32_t ty_ref, int32_t depth);
extern int32_t glue_type_is_empty_struct_c(void *module, void *arena, int32_t ty_ref, int32_t depth);
extern int32_t pipeline_driver_asm_build_skip_typeck(void);
extern void driver_diagnostic_typeck_struct_field_bad_size(uint8_t *layout_nm, int32_t layout_nlen,
                                                          uint8_t *field_nm, int32_t flen);
extern void driver_diagnostic_typeck_struct_padding_before(uint8_t *layout_nm, int32_t layout_nlen,
                                                          int32_t gap, uint8_t *field_nm, int32_t flen);
extern void driver_diagnostic_typeck_struct_padding_trailing(uint8_t *layout_nm, int32_t layout_nlen,
                                                            int32_t end_pad);

int32_t glue_struct_layout_metrics_c(void *module, void *arena, int32_t li, int32_t depth,
                                    int32_t check_pad, int32_t *out_sz, int32_t *out_al) {
    int32_t nf;
    int32_t allow;
    int32_t layout_nlen;
    int32_t current;
    int32_t max_align;
    int32_t j;
    int32_t packed;
    int32_t nlayouts;
    uint8_t layout_nm[256];
    uint8_t field_nm[256];
    if (module == 0 || arena == 0 || out_sz == 0 || out_al == 0) {
        return -1;
    }
    nlayouts = pipeline_module_num_struct_layouts_at(module);
    if (li < 0 || li >= nlayouts || depth > 64) {
        return -1;
    }
    nf = pipeline_module_struct_layout_num_fields(module, li);
    allow = pipeline_module_struct_layout_allow_padding_at(module, li);
    layout_nlen = pipeline_module_struct_layout_name_len(module, li);
    pipeline_module_struct_layout_name_into(module, li, layout_nm);
    packed = pipeline_module_struct_layout_packed_at(module, li);
    current = 0;
    max_align = 1;
    if (packed != 0) {
        for (j = 0; j < nf; j++) {
            int32_t ftr = pipeline_module_struct_layout_field_type_ref(module, li, j);
            int32_t flen = pipeline_module_struct_layout_field_name_len(module, li, j);
            int32_t fsize;
            pipeline_module_struct_layout_field_name_into(module, li, j, field_nm);
            fsize = glue_type_size_simple(module, arena, ftr, depth);
            if (fsize < 0 || (fsize == 0 && glue_type_is_empty_struct_c(module, arena, ftr, depth) == 0)) {
                if (pipeline_driver_asm_build_skip_typeck() == 0 && check_pad != 0) {
                    driver_diagnostic_typeck_struct_field_bad_size(layout_nm, layout_nlen, field_nm, flen);
                }
                return -1;
            }
            current += fsize;
        }
        *out_sz = current;
        *out_al = 1;
        return 0;
    }
    for (j = 0; j < nf; j++) {
        int32_t ftr = pipeline_module_struct_layout_field_type_ref(module, li, j);
        int32_t flen;
        int32_t fa;
        int32_t A;
        int32_t rem;
        int32_t gap;
        int32_t fsize;
        pipeline_module_struct_layout_field_name_into(module, li, j, field_nm);
        flen = pipeline_module_struct_layout_field_name_len(module, li, j);
        fa = pipeline_module_struct_layout_field_align_at(module, li, j);
        A = glue_type_align_simple(module, arena, ftr, depth);
        if (A <= 0) {
            A = 1;
        }
        if (fa > A) {
            A = fa;
        }
        rem = current % A;
        gap = (A - rem) % A;
        if (check_pad != 0 && gap > 0 && allow == 0) {
            driver_diagnostic_typeck_struct_padding_before(layout_nm, layout_nlen, gap, field_nm, flen);
            return -1;
        }
        current += gap;
        fsize = glue_type_size_simple(module, arena, ftr, depth);
        if (fsize < 0 || (fsize == 0 && glue_type_is_empty_struct_c(module, arena, ftr, depth) == 0)) {
            if (check_pad != 0 && pipeline_driver_asm_build_skip_typeck() == 0) {
                driver_diagnostic_typeck_struct_field_bad_size(layout_nm, layout_nlen, field_nm, flen);
            }
            return -1;
        }
        current += fsize;
        if (A > max_align) {
            max_align = A;
        }
    }
    if (max_align > 0 && (current % max_align) != 0) {
        int32_t end_pad = max_align - (current % max_align);
        if (check_pad != 0 && end_pad > 0 && allow == 0) {
            driver_diagnostic_typeck_struct_padding_trailing(layout_nm, layout_nlen, end_pad);
        }
        current += end_pad;
    }
    *out_sz = current;
    *out_al = max_align > 0 ? max_align : 1;
    return 0;
}
