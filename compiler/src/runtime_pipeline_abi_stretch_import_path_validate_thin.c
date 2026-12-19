/* s349: Darwin product typool parser_asm_stretch_import_path_validate_c
 * (~436B @0x1006b6bd0) indexes a mispointed char-class "table" that is
 * string litter (Lxml_*). Path "ast": a->nonzero junk, s->0 -> return 0.
 * consume_path then fails -> collect leaves mid-import -> check strict
 * parse_into -2 / P001. Authority pthin_stretch.x:113. Host-cc twin
 * inlines stretch_ident_continue_ok (range checks); no table. Do not
 * re-fold s344 rt_cp_step_parse / s348 rt_cp_diag / wholesale
 * parser_parse_into_buf. Prefer-M2 / STALE LEAF pthin_stretch.o is not
 * this fold. Does not claim check green / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

static int32_t stretch_ident_continue_ok(uint8_t c) {
  if (c == 95)
    return 1;
  if (c >= 48 && c <= 57)
    return 1;
  if (c >= 65 && c <= 90)
    return 1;
  if (c >= 97 && c <= 122)
    return 1;
  return 0;
}

int32_t parser_asm_stretch_import_path_validate_c(uint8_t *path, int32_t path_len) {
  int32_t i;
  uint8_t c;

  if (path == 0 || path_len <= 0)
    return 0;
  if (path_len > 63)
    path_len = 63;
  i = 0;
  while (i < path_len) {
    c = path[i];
    if (c == 0)
      break;
    if (c == 46 || c == 47) {
      i = i + 1;
      continue;
    }
    if (stretch_ident_continue_ok(c) == 0)
      return 0;
    i = i + 1;
  }
  return 1;
}

#endif /* __APPLE__ */
