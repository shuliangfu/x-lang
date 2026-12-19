/* s375: Darwin tip glue_asm_import_binding_name_equal.
 * Authority: compiler/src/asm/backend_call_dispatch.x
 * glue_asm_import_binding_name_equal.
 * The .x loop compares one binding-name byte, then stores i = i + 1.
 * The linked body branches back to the compare with no add, so the
 * first matching byte of "fmt" never returns and hello -o hangs.
 * This twin keeps that increment and calls the existing import-table
 * helpers. It does not reimplement the table, and it does not retwin
 * binding_name_byte_at, binding_name_len, or path_slice_equal.
 * Do not re-fold s368-s374.
 * Does not claim hello green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

#if defined(__APPLE__)

extern int32_t pipeline_module_import_binding_name_len(uint8_t *module, int32_t idx);
extern uint8_t pipeline_module_import_binding_name_byte_at(uint8_t *module, int32_t idx, int32_t off);

int32_t glue_asm_import_binding_name_equal(uint8_t *mod, int32_t ix, uint8_t *nm, int32_t nlen) {
  int32_t bl;
  int32_t i;
  uint8_t b;
  if (nm == 0) {
    return 0;
  }
  if (nlen <= 0) {
    return 0;
  }
  bl = pipeline_module_import_binding_name_len(mod, ix);
  if (bl != nlen) {
    return 0;
  }
  i = 0;
  while (i < nlen) {
    b = pipeline_module_import_binding_name_byte_at(mod, ix, i);
    if (b != nm[i]) {
      return 0;
    }
    i = i + 1;
  }
  return 1;
}

#endif
