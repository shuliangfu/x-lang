/* s355: Darwin host-cc twin for typool lsp_diag_copy_text (runtime_lsp_glue.x).
 *
 * Prior Windows DIG (fromsrc_s86): typool compiled src[n]/dst[n] as scale-8
 * qword loads/stores through &src/&dst, and broke the NUL break; hang/SIGSEGV
 * inside lsp_diag_add_code after unused-private / parse-skip paths.
 *
 * Darwin tip (s355, md5 b9af7af4…): typool still wins. Disasm of product
 * _lsp_diag_copy_text shows n (#0x28) stored only at init (n=0); the
 * `n = n + 1` store is dropped — `n+1` is computed solely for the while
 * predicate. Loop body stores dst[0]=src[0] forever → hang. Proven on
 * check compiler/src/pipeline_phase_parse_only_alias.x (4KB, private
 * funcs): worker stuck in lsp_diag_copy_text ← lsp_diag_add_code ←
 * pipeline_report_unused_private ← pipeline_typeck_unused_private_funcs.
 * Same class as pipeline_run_bootstrap_trampoline / pipeline_run_impl_alias
 * check timeouts. Not Prefer-M2 dir_cap STALE LEAF.
 *
 * Host-cc indexes bytes through dst/src and keeps a real break + n++.
 * Authority: compiler/src/asm/runtime_lsp_glue.x lsp_diag_copy_text.
 * Do not wholesale-fold lsp_diag_add_code / pipeline_report_unused_private.
 * Do not re-fold s330 / s336–s353. Darwin LINK_WINNERS + DRIVER_SEED.
 */
#include <stdint.h>

void lsp_diag_copy_text(uint8_t *dst, int32_t cap, uint8_t *src) {
  int32_t n;
  uint8_t c;

  if (dst == 0) {
    return;
  }
  if (cap <= 0) {
    return;
  }
  if (src == 0) {
    dst[0] = 0;
    return;
  }
  n = 0;
  while (n + 1 < cap) {
    c = src[n];
    if (c == 0) {
      break;
    }
    dst[n] = c;
    n = n + 1;
  }
  dst[n] = 0;
}
