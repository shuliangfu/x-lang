/* s379: Darwin tip glue_asm_build_import_binding_call_sym.
 * Authority: compiler/src/asm/backend_call_dispatch.x
 * glue_asm_build_import_binding_call_sym.
 * The linked prefix copy stores one byte then branches back to the
 * pi < plen compare. pos and pi stay 0. hello -o sits at +396/+440.
 * The field copy has the same back-edge with no pos or pi2 increment.
 * The redundant-prefix compare result is also never stored into skip_pre.
 * This twin keeps both increments and the skip_pre store, and calls the
 * existing codegen_c_prefix_redundant_with_name.
 * Do not re-fold s368-s378.
 * Does not claim hello green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

#if defined(__APPLE__)

extern int32_t codegen_c_prefix_redundant_with_name(
    uint8_t *prefix, int32_t prefix_len, uint8_t *name, int32_t name_len);

int32_t glue_asm_build_import_binding_call_sym(
    uint8_t *pre, int32_t plen, uint8_t *field, int32_t flen, uint8_t *out) {
    int32_t pos;
    int32_t skip_pre;
    int32_t pi;
    int32_t pi2;

    if (out == 0) {
        return -1;
    }
    if (field == 0) {
        return -1;
    }
    if (flen <= 0) {
        return -1;
    }
    pos = 0;
    skip_pre = 0;
    if (plen > 0) {
        if (codegen_c_prefix_redundant_with_name(pre, plen, field, flen) != 0) {
            skip_pre = 1;
        }
    }
    if (skip_pre == 0) {
        if (plen > 0) {
            pi = 0;
            while (pi < plen) {
                if (pos >= 255) {
                    break;
                }
                out[pos] = pre[pi];
                pos = pos + 1;
                pi = pi + 1;
            }
        }
    }
    pi2 = 0;
    while (pi2 < flen) {
        if (pos >= 255) {
            break;
        }
        out[pos] = field[pi2];
        pos = pos + 1;
        pi2 = pi2 + 1;
    }
    if (pos > 0) {
        return pos;
    }
    return -1;
}

#endif
