/* s366: Darwin tip parser_asm_collect_imports_slice_c.
 * parser_asm_collect_imports_into_c returns when the next token is not
 * CONST, so a top-level `import Ident;` stays for parse_into_buf.
 * Under parse_strict that token is ok -2 and dep prerun reports XP008
 * (measured: codegen.x byte 1551, `import codegen_outbuf;`).
 * This wrapper calls the existing into_c for each CONST / ATTR_CFG run,
 * then records `import Ident ;` the same way a const-import is recorded
 * (kind 1, select_count 0, path spelling = the ident). A shape that is
 * not IDENT + SEMICOLON is left unmoved. Do not replace into_c. Do not
 * turn parse_strict off.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#if defined(__APPLE__)

struct parser_asm_lexer {
  size_t pos;
  int32_t line;
  int32_t col;
};

struct parser_asm_slice_u8 {
  uint8_t *data;
  size_t length;
};

struct parser_asm_collect_imports_result {
  struct parser_asm_lexer lex;
};

extern int32_t parser_asm_collect_imports_into_c(void *lex_inout, void *source,
                                                void *module, uint8_t *path_buf,
                                                uint8_t *bind_buf,
                                                int32_t *path_len);
extern int32_t parser_asm_lex_peek_kind_c(void *lex_inout, void *source);
extern int32_t parser_asm_lex_step_kind_c(void *lex_inout, void *source);
extern int32_t parser_asm_lex_peek_ident_len_c(void *lex_inout, void *source);
extern size_t parser_asm_lex_peek_token_start_c(void *lex_inout, void *source);
extern size_t parser_asm_lex_pos_c(void *lex);
extern void parser_asm_lex_set_pos_c(void *lex, size_t pos);
extern int32_t parser_asm_lex_line_c(void *lex);
extern void parser_asm_lex_set_line_c(void *lex, int32_t line);
extern int32_t parser_asm_lex_col_c(void *lex);
extern void parser_asm_lex_set_col_c(void *lex, int32_t col);
extern uint8_t *parser_asm_lex_source_data_c(void *source);
extern size_t parser_asm_lex_source_length_c(void *source);
extern void parser_asm_copy_slice_to_name64_buf_c(uint8_t *source,
                                                 int32_t source_len,
                                                 size_t start, int32_t nlen,
                                                 uint8_t *out);
extern int32_t parser_asm_stretch_import_path_validate_c(uint8_t *path,
                                                        int32_t path_len);
extern int32_t parser_asm_stretch_import_path_finalize_c(uint8_t *path_buf,
                                                        int32_t path_len,
                                                        uint8_t *source,
                                                        size_t source_len);
extern void parser_asm_collect_imports_park_commit_args(uint8_t *module,
                                                       uint8_t *path_buf,
                                                       int32_t *path_len,
                                                       uint8_t *bind_buf);
extern int32_t parser_asm_collect_imports_commit_parked(void);

/* token.h pins. Same numbers as pthin_imports.x. */
enum {
  S366_TOKEN_CONST = 3,
  S366_TOKEN_ATTR_CFG = 24,
  S366_TOKEN_IMPORT = 53,
  S366_TOKEN_IDENT = 59,
  S366_TOKEN_SEMICOLON = 95
};

static void s366_restore(void *lex, size_t pos, int32_t line, int32_t col) {
  parser_asm_lex_set_pos_c(lex, pos);
  parser_asm_lex_set_line_c(lex, line);
  parser_asm_lex_set_col_c(lex, col);
}

/* Record one `import Ident ;`. 1 recorded, 0 shape mismatch (lexer restored),
 * -1 commit failed after the semicolon (lexer already moved). */
static int32_t s366_take_bare(void *lex, void *source, uint8_t *module,
                             uint8_t *path_buf, uint8_t *bind_buf,
                             int32_t *path_len) {
  size_t pos0;
  size_t ts;
  size_t slen_us;
  int32_t line0;
  int32_t col0;
  int32_t n;
  int32_t pl;
  int32_t slen;
  int32_t zi;
  int32_t fin;
  uint8_t *data;

  if (parser_asm_lex_peek_kind_c(lex, source) != S366_TOKEN_IMPORT) {
    return 0;
  }
  pos0 = parser_asm_lex_pos_c(lex);
  line0 = parser_asm_lex_line_c(lex);
  col0 = parser_asm_lex_col_c(lex);
  parser_asm_lex_step_kind_c(lex, source);
  n = parser_asm_lex_peek_ident_len_c(lex, source);
  if (parser_asm_lex_peek_kind_c(lex, source) != S366_TOKEN_IDENT || n <= 0
      || n > 255) {
    s366_restore(lex, pos0, line0, col0);
    return 0;
  }
  ts = parser_asm_lex_peek_token_start_c(lex, source);
  data = parser_asm_lex_source_data_c(source);
  slen_us = parser_asm_lex_source_length_c(source);
  if (slen_us > 2147483647u) {
    slen = 2147483647;
  } else {
    slen = (int32_t)slen_us;
  }
  pl = n;
  if (pl > 127) {
    pl = 127;
  }
  for (zi = 0; zi < 128; zi++) {
    bind_buf[zi] = 0;
    path_buf[zi] = 0;
  }
  if (pl > 0 && data != 0) {
    parser_asm_copy_slice_to_name64_buf_c(data, slen, ts, pl, bind_buf);
    parser_asm_copy_slice_to_name64_buf_c(data, slen, ts, pl, path_buf);
  }
  parser_asm_lex_step_kind_c(lex, source);
  if (parser_asm_lex_peek_kind_c(lex, source) != S366_TOKEN_SEMICOLON) {
    s366_restore(lex, pos0, line0, col0);
    return 0;
  }
  if (parser_asm_stretch_import_path_validate_c(path_buf, pl) == 0) {
    s366_restore(lex, pos0, line0, col0);
    return 0;
  }
  fin = parser_asm_stretch_import_path_finalize_c(path_buf, pl, data, slen_us);
  if (fin <= 0) {
    s366_restore(lex, pos0, line0, col0);
    return 0;
  }
  path_len[0] = fin;
  parser_asm_lex_step_kind_c(lex, source);
  parser_asm_collect_imports_park_commit_args(module, path_buf, path_len,
                                             bind_buf);
  if (parser_asm_collect_imports_commit_parked() < 0) {
    return -1;
  }
  return 1;
}

void parser_asm_collect_imports_slice_c(struct parser_asm_lexer lex,
                                       struct parser_asm_slice_u8 *source,
                                       void *module,
                                       struct parser_asm_collect_imports_result *out) {
  struct parser_asm_lexer cur;
  uint8_t path_buf[128];
  uint8_t bind_buf[128];
  int32_t path_len;
  int32_t kind;
  int32_t rc;
  int32_t took;
  int32_t guard;
  size_t pos_before;

  if (source == 0 || out == 0 || module == 0) {
    return;
  }
  memset(path_buf, 0, sizeof(path_buf));
  memset(bind_buf, 0, sizeof(bind_buf));
  cur = lex;
  path_len = 0;
  for (guard = 0; guard < 100000; guard++) {
    kind = parser_asm_lex_peek_kind_c(&cur, source);
    if (kind == S366_TOKEN_IMPORT) {
      took = s366_take_bare(&cur, source, (uint8_t *)module, path_buf, bind_buf,
                           &path_len);
      if (took <= 0) {
        break;
      }
      continue;
    }
    if (kind != S366_TOKEN_CONST && kind != S366_TOKEN_ATTR_CFG) {
      break;
    }
    pos_before = parser_asm_lex_pos_c(&cur);
    rc = parser_asm_collect_imports_into_c(&cur, source, module, path_buf,
                                          bind_buf, &path_len);
    if (rc == 0) {
      break;
    }
    if (parser_asm_lex_pos_c(&cur) == pos_before) {
      break;
    }
  }
  out->lex = cur;
}

#endif
