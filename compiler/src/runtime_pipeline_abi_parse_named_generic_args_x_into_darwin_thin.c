/*
 * s574: Darwin host-cc twin of
 * parser_asm_parse_named_generic_args_x_into_c.
 * Authority: compiler/src/asm/pthin_type_ref.x
 * parser_asm_parse_named_generic_args_x_into_c.
 * The linked .x bls
 * parser_asm_parse_type_ref_ptr_into_c__s295_loser_cde41a30
 * for each Name<T> argument. This twin calls the plain winner
 * parser_asm_parse_type_ref_ptr_into_c.
 * Do not edit the .x. Do not retarget the demoted callee.
 * PLATFORM: MACOS|DARWIN.
 */
#if defined(__APPLE__)
#include <stddef.h>
#include <stdint.h>

enum {
  S574_TOKEN_COMMA = 90,
  S574_TOKEN_RSHIFT = 105,
  S574_TOKEN_LT = 120,
  S574_TOKEN_GT = 121
};

extern int32_t parser_asm_lex_peek_kind_c(void *lex_inout, void *source);
extern int32_t parser_asm_lex_step_kind_c(void *lex_inout, void *source);
extern int32_t parser_asm_parse_type_ref_ptr_into_c(void *arena, void *lex_inout, void *source);
extern int32_t pipeline_type_append_type_arg(void *arena, int32_t type_ref, int32_t arg_ref);
extern size_t parser_asm_lex_pos_c(void *lex_inout);
extern int32_t parser_asm_lex_col_c(void *lex_inout);
extern void parser_asm_lex_set_pos_c(void *lex_inout, size_t pos);
extern void parser_asm_lex_set_col_c(void *lex_inout, int32_t col);
extern int32_t pipeline_type_set_elem_array_size_at(void *arena, int32_t ref, int32_t elem_ref, int32_t array_size);

int32_t parser_asm_parse_named_generic_args_x_into_c(void *arena, void *lex_inout, void *source, int32_t named_tr) {
  int32_t kind;
  int32_t ta_ref;
  int32_t first_ta;
  int32_t n_ta;
  int32_t done;
  size_t p;
  int32_t c;

  if (arena == 0) {
    return 0;
  }
  if (lex_inout == 0) {
    return 0;
  }
  if (source == 0) {
    return 0;
  }
  if (named_tr <= 0) {
    return 0;
  }
  kind = parser_asm_lex_peek_kind_c(lex_inout, source);
  if (kind != S574_TOKEN_LT) {
    return named_tr;
  }
  parser_asm_lex_step_kind_c(lex_inout, source);
  done = 0;
  first_ta = 0;
  n_ta = 0;
  while (done == 0) {
    ta_ref = parser_asm_parse_type_ref_ptr_into_c(arena, lex_inout, source);
    if (ta_ref == 0) {
      return 0;
    }
    if (n_ta == 0) {
      first_ta = ta_ref;
    }
    if (ta_ref > 0) {
      pipeline_type_append_type_arg(arena, named_tr, ta_ref);
    }
    n_ta = n_ta + 1;
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    if (kind == S574_TOKEN_COMMA) {
      parser_asm_lex_step_kind_c(lex_inout, source);
    } else {
      if (kind == S574_TOKEN_GT) {
        parser_asm_lex_step_kind_c(lex_inout, source);
        done = 1;
      } else {
        if (kind == S574_TOKEN_RSHIFT) {
          parser_asm_lex_step_kind_c(lex_inout, source);
          p = parser_asm_lex_pos_c(lex_inout);
          c = parser_asm_lex_col_c(lex_inout);
          if (p > 0) {
            p = p - 1;
          }
          if (c > 1) {
            c = c - 1;
          }
          parser_asm_lex_set_pos_c(lex_inout, p);
          parser_asm_lex_set_col_c(lex_inout, c);
          done = 1;
        } else {
          return 0;
        }
      }
    }
  }
  if (first_ta > 0) {
    pipeline_type_set_elem_array_size_at(arena, named_tr, first_ta, n_ta);
  }
  return named_tr;
}
#endif
