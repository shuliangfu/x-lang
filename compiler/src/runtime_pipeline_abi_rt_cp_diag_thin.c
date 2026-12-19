/* s348: Darwin product rt_cp_diag drops work_p_get for kind/code/msg slots
 * (~1136B). Authority rt_run_compiler_parsed.x:531. k stays 0 → early return
 * with no diag_report; check then surfaces empty error at :1:1 via lsp print
 * after parse_into returns -2. Host-cc twin restores pack loads + fillers +
 * diag_report_with_code(path,0,0,...). Does not invent stubs; does not claim
 * the underlying parse -2 is fixed. Do not re-fold s330/s336-s347.
 * Does not claim check green / 跑通 / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

uint8_t *driver_parsed_work_p_get(int32_t i);
void rt_cp_fill_kind_io(uint8_t *k);
void rt_cp_fill_kind_pp(uint8_t *k);
void rt_cp_fill_kind_pipe(uint8_t *k);
void rt_cp_fill_kind_parse(uint8_t *k);
void rt_cp_fill_code_io001(uint8_t *c);
void rt_cp_fill_code_pp002(uint8_t *c);
void rt_cp_fill_code_xp003(uint8_t *c);
void rt_cp_fill_code_xp005(uint8_t *c);
void rt_cp_fill_code_xp006(uint8_t *c);
void rt_cp_fill_code_xp007(uint8_t *c);
void rt_cp_fill_code_xp008(uint8_t *c);
void rt_cp_fill_code_p001(uint8_t *c);
void rt_cp_msg_cannot_read(uint8_t *m);
void rt_cp_msg_pp_failed(uint8_t *m);
void rt_cp_msg_alloc(uint8_t *m);
void rt_cp_msg_src_large(uint8_t *m);
void rt_cp_msg_parse(uint8_t *m);
void rt_cp_msg_dep_alloc(uint8_t *m);
void rt_cp_msg_out_ctx(uint8_t *m);
void rt_cp_msg_dep_prerun(uint8_t *m);
void rt_cp_msg_pipe(uint8_t *m);
void diag_report_with_code(uint8_t *file, int32_t line, int32_t col, uint8_t *kind,
                           uint8_t *code, uint8_t *msg, uint8_t *detail);

static int32_t pp_kind(void) { return 13; }
static int32_t pp_code(void) { return 14; }
static int32_t pp_msg(void) { return 15; }

void rt_cp_diag(uint8_t *path, int32_t kind_fn, int32_t code_fn, int32_t msg_fn) {
  uint8_t *k;
  uint8_t *c;
  uint8_t *m;

  k = driver_parsed_work_p_get(pp_kind());
  c = driver_parsed_work_p_get(pp_code());
  m = driver_parsed_work_p_get(pp_msg());
  if (k == 0) {
    return;
  }
  if (kind_fn == 1) { rt_cp_fill_kind_io(k); }
  if (kind_fn == 2) { rt_cp_fill_kind_pp(k); }
  if (kind_fn == 3) { rt_cp_fill_kind_pipe(k); }
  if (kind_fn == 4) { rt_cp_fill_kind_parse(k); }
  if (code_fn == 1) { rt_cp_fill_code_io001(c); }
  if (code_fn == 2) { rt_cp_fill_code_pp002(c); }
  if (code_fn == 3) { rt_cp_fill_code_xp003(c); }
  if (code_fn == 5) { rt_cp_fill_code_xp005(c); }
  if (code_fn == 6) { rt_cp_fill_code_xp006(c); }
  if (code_fn == 7) { rt_cp_fill_code_xp007(c); }
  if (code_fn == 8) { rt_cp_fill_code_xp008(c); }
  if (code_fn == 9) { rt_cp_fill_code_p001(c); }
  if (msg_fn == 1) { rt_cp_msg_cannot_read(m); }
  if (msg_fn == 2) { rt_cp_msg_pp_failed(m); }
  if (msg_fn == 3) { rt_cp_msg_alloc(m); }
  if (msg_fn == 4) { rt_cp_msg_src_large(m); }
  if (msg_fn == 5) { rt_cp_msg_parse(m); }
  if (msg_fn == 6) { rt_cp_msg_dep_alloc(m); }
  if (msg_fn == 7) { rt_cp_msg_out_ctx(m); }
  if (msg_fn == 8) { rt_cp_msg_dep_prerun(m); }
  if (msg_fn == 9) { rt_cp_msg_pipe(m); }
  diag_report_with_code(path, 0, 0, k, c, m, 0);
}

#endif /* __APPLE__ */
