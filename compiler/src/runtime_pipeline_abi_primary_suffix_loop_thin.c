/* Host-gcc twin of typool parser_asm_primary_suffix_loop_x_into_c
 * (pthin_expr_primary.x). typool first-wins W (fromsrc_s98 0x140477df0)
 * typool-wrongs the entry `pending_refs[pi] = 0` zeroing as
 * `lea -0x50(%rbp); lea (%rax,%rbx,8); mov $0,(%rbx)` at typool writer
 * RIP 0x140478172 — scale-8 through the ADDRESS of the pending_refs local
 * slot, not through the pointer value (and without a null check). Live
 * GDB on fromsrc_s98_noaslr check examples/hello.x (repo cwd):
 * SUFFIX_ENTER lex pos=206 (fmt. at byte 206); SMASH n=1..8 dest walks
 * &pending_slot..&lex_slot; AFTER_ZERO lex_slot=0 src_slot=0 out_ok=0;
 * then typool peek_kind rcx=0 → fill_eax=0 → kind=0 → NOT_DOT → early
 * return; advance_past_stmt_semicolon at pos=206 returns 0 →
 * set_onefunc_fail → P001 parse skip. typool tip / skip_function /
 * append_i32 / fputc / try_keyword_c / typool rec / typool body_into /
 * typool skip_ws / typool skip_comment wholesale are not in this thin.
 * Adapted from seeds/darwin_tip_pe_overrides/pthin_expr_primary_suffix_loop_override.c
 * (DOT method/field + LPAREN call). fromsrc_s113 residual: the deferred
 * LBRACKET arm left lex parked at `buf[` (kind=86) after typool leftover
 * parser_asm_parse_assign_x_into_c returned 1 for `buf[k] = s[k]` at
 * pos=1439 in core.fmt fmt_i32_to_buf (while body of if (x < 0 && u < 0)).
 * typool leftover advance_past_stmt_semicolon then peeked TOKEN_LBRACKET
 * and returned 0, so host-cc parse_block_into wrote out.ok=false without
 * next_lex and typool parse_block_ptr_into_c copied a zeroed result.
 * LBRACKET/INDEX is now hosted from typool pthin_expr_primary.x 1140-1168
 * (step `[`, parse_expr index, expect `]`, EXPR_INDEX via set_index_c).
 * TOKEN_LT is hosted from pthin_expr_primary.x 992-1139: generic struct
 * lit Type<T>{...} calls parser_finish_struct_lit_ptr_into_c, and
 * Type<T>( keeps the parsed refs as turbofish pending. Top-level LBRACE
 * stays deferred. typool source unchanged. typool leftover
 * assign / typool leftover ASI / typool leftover primary_ident / typool
 * leftover postfix_array / typool fputc / typool diag / typool rec are
 * not in this thin.
 * docs-only .x, do not idx8. Do not JMP typool rec T 0x140087de4. */
#include <stddef.h>
#include <stdint.h>

enum {
  TOKEN_TYPE = 20,
  TOKEN_PACKED = 21,
  TOKEN_SOA = 22,
  TOKEN_IDENT = 59,
  TOKEN_LPAREN = 82,
  TOKEN_RPAREN = 83,
  TOKEN_LBRACE = 84,
  TOKEN_LBRACKET = 86,
  TOKEN_RBRACKET = 87,
  TOKEN_COMMA = 90,
  TOKEN_DOT = 92,
  TOKEN_RSHIFT = 105,
  TOKEN_LT = 120,
  TOKEN_GT = 121,
  EXPR_VAR = 3,
  EXPR_FIELD_ACCESS = 44,
  EXPR_INDEX = 47,
  EXPR_CALL = 48,
  EXPR_METHOD_CALL = 49
};

extern int32_t parser_asm_lex_peek_kind_c(void *lex_inout, void *source);
extern int32_t parser_asm_lex_peek_ident_len_c(void *lex_inout, void *source);
extern size_t parser_asm_lex_peek_token_start_c(void *lex_inout, void *source);
extern int32_t parser_asm_lex_peek_tok_line_c(void *lex_inout, void *source);
extern int32_t parser_asm_lex_peek_tok_col_c(void *lex_inout, void *source);
extern size_t parser_asm_lex_peek_next_pos_c(void *lex_inout, void *source);
extern uint8_t *parser_asm_lex_source_data_c(void *source);
extern size_t parser_asm_lex_source_length_c(void *source);
extern int32_t parser_asm_lex_step_kind_c(void *lex_inout, void *source);
extern size_t parser_asm_lex_pos_c(void *lex_inout);
extern void parser_asm_lex_set_pos_c(void *lex_inout, size_t pos);
extern void parser_asm_lex_set_line_c(void *lex_inout, int32_t line);
extern void parser_asm_lex_set_col_c(void *lex_inout, int32_t col);
extern size_t parser_asm_lex_at_token_pos_c(int32_t kind, size_t ts, int32_t il,
                                           size_t np);

extern int32_t ast_ast_arena_expr_alloc(void *arena);
extern void pipeline_expr_set_kind(void *arena, int32_t er, int32_t kind);
extern void pipeline_expr_set_line_col(void *arena, int32_t er, int32_t line,
                                      int32_t col);
extern void pipeline_expr_set_common_zeros_c(void *arena, int32_t er);
extern void pipeline_expr_set_method_call_c(void *arena, int32_t er,
                                           int32_t recv, uint8_t *name,
                                           int32_t nlen);
extern void pipeline_expr_set_field_access_c(void *arena, int32_t er,
                                            int32_t base, uint8_t *name,
                                            int32_t nlen);
extern void pipeline_expr_set_index_c(void *arena, int32_t er, int32_t base_ref,
                                     int32_t index_ref, int32_t is_slice);
extern void pipeline_expr_set_call_c(void *arena, int32_t er, int32_t callee,
                                    int32_t pending_n);
extern void pipeline_expr_init_call_resolve_at_ref(void *arena, int32_t er);
extern int32_t pipeline_expr_append_method_call_arg(void *arena, int32_t er,
                                                   int32_t arg);
extern int32_t pipeline_expr_append_call_arg(void *arena, int32_t er,
                                            int32_t arg);
extern int32_t pipeline_expr_append_call_type_arg(void *arena, int32_t er,
                                                 int32_t tr);
extern int32_t parser_parse_expr_ptr_into_c(void *arena, void *lex_inout,
                                           void *source, int32_t *out_ok,
                                           int32_t *out_expr_ref);
extern int32_t parser_asm_lex_line_c(void *lex);
extern int32_t parser_asm_lex_col_c(void *lex);
extern int32_t parser_asm_parse_type_ref_ptr_into_c(void *arena,
                                                   void *lex_inout,
                                                   void *source);
extern int32_t parser_asm_lbrace_looks_like_block_ptr_c(void *lex_inout,
                                                       void *source);
extern int32_t parser_asm_empty_ident_braces_prefer_block_ptr_c(
    void *lex_inout, void *source);
extern int32_t parser_asm_append_type_inst_mangle_c(void *arena, uint8_t *nm,
                                                   int32_t nlen, int32_t *refs,
                                                   int32_t nrefs, uint8_t *out,
                                                   int32_t cap);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t er);
extern int32_t pipeline_expr_var_name_len(void *arena, int32_t er);
extern void pipeline_expr_var_name_into(void *arena, int32_t er, uint8_t *dst);
extern void pipeline_expr_set_var_name(void *arena, int32_t er, uint8_t *nm,
                                      int32_t nlen);
extern void parser_finish_struct_lit_ptr_into_c(void *arena, int32_t lit_ref,
                                               void *lex_inout, void *source,
                                               int32_t *out_ok,
                                               int32_t *out_expr_ref);
extern void parser_asm_skip_angle_count_ptr_into_c(void *lex_inout,
                                                  void *source,
                                                  int32_t *out_count);

void parser_asm_primary_suffix_loop_x_into_c(
    void *arena, void *source, void *lex_inout, int32_t *out_ok,
    int32_t *out_expr_ref, int32_t *mc_arg_buf, int32_t *arg_buf,
    int32_t *parsed_refs, int32_t *pending_refs, uint8_t *mangled,
    uint8_t *name_buf) {
  int32_t kind;
  int32_t k2;
  int32_t k3;
  size_t prev_pos;
  int32_t prev_kind;
  int32_t stall;
  int32_t mname_len;
  size_t mname_start;
  int32_t mc_ref;
  int32_t fa_ref;
  int32_t idx_ref;
  int32_t call_ref;
  int32_t callee_ref;
  int32_t base_ref;
  int32_t n;
  int32_t ai;
  int32_t ok2;
  int32_t eref2;
  uint8_t *data;
  int32_t pending_n;
  int32_t pi;
  size_t ts;
  int32_t il;
  size_t np;
  int32_t tl;
  int32_t tc;
  int32_t parse_ok;
  int32_t tr;
  int32_t lt_line;
  int32_t lt_col;
  int32_t prefer_block;
  int32_t tlen;
  int32_t mlen;
  int32_t count;
  size_t brace_pos;
  int32_t brace_line;
  int32_t brace_col;
  if (!arena || !source || !lex_inout || !out_ok || !out_expr_ref)
    return;
  data = parser_asm_lex_source_data_c(source);
  (void)parser_asm_lex_source_length_c(source);
  pending_n = 0;
  if (pending_refs) {
    for (pi = 0; pi < 8; pi++)
      pending_refs[pi] = 0;
  }
  prev_pos = 0;
  prev_kind = -1;
  stall = 0;
  for (;;) {
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    if (parser_asm_lex_pos_c(lex_inout) == prev_pos && kind == prev_kind) {
      stall++;
      if (stall >= 4096) {
        out_ok[0] = 0;
        return;
      }
    } else {
      stall = 0;
    }
    prev_pos = parser_asm_lex_pos_c(lex_inout);
    prev_kind = kind;
    if (kind == TOKEN_DOT) {
      parser_asm_lex_step_kind_c(lex_inout, source);
      k2 = parser_asm_lex_peek_kind_c(lex_inout, source);
      mname_len = -1;
      if (k2 == TOKEN_IDENT) {
        mname_len = parser_asm_lex_peek_ident_len_c(lex_inout, source);
        if (mname_len <= 0)
          mname_len = -1;
      } else if (k2 == TOKEN_TYPE) {
        mname_len = 4;
      } else if (k2 == TOKEN_SOA) {
        mname_len = 3;
      } else if (k2 == TOKEN_PACKED) {
        mname_len = 6;
      }
      if (mname_len < 0)
        return;
      if (mname_len > 255)
        mname_len = 127;
      mname_start = parser_asm_lex_peek_token_start_c(lex_inout, source);
      parser_asm_lex_step_kind_c(lex_inout, source);
      k3 = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (k3 == TOKEN_LPAREN) {
        mc_ref = ast_ast_arena_expr_alloc(arena);
        if (mc_ref == 0) {
          out_ok[0] = 0;
          return;
        }
        pipeline_expr_set_common_zeros_c(arena, mc_ref);
        pipeline_expr_set_kind(arena, mc_ref, EXPR_METHOD_CALL);
        pipeline_expr_set_method_call_c(arena, mc_ref, out_expr_ref[0],
                                       data + mname_start, mname_len);
        pipeline_expr_set_line_col(arena, mc_ref, 0, 0);
        out_expr_ref[0] = mc_ref;
        parser_asm_lex_step_kind_c(lex_inout, source);
        k2 = parser_asm_lex_peek_kind_c(lex_inout, source);
        if (k2 != TOKEN_RPAREN) {
          n = 0;
          for (;;) {
            if (n >= 256) {
              out_ok[0] = 0;
              return;
            }
            ok2 = 0;
            eref2 = 0;
            if (parser_parse_expr_ptr_into_c(arena, lex_inout, source, &ok2,
                                            &eref2) == 0) {
              out_ok[0] = 0;
              return;
            }
            if (ok2 == 0) {
              out_ok[0] = 0;
              return;
            }
            mc_arg_buf[n] = eref2;
            n++;
            k2 = parser_asm_lex_peek_kind_c(lex_inout, source);
            if (k2 == TOKEN_COMMA) {
              parser_asm_lex_step_kind_c(lex_inout, source);
              continue;
            }
            if (k2 == TOKEN_RPAREN) {
              parser_asm_lex_step_kind_c(lex_inout, source);
              for (ai = 0; ai < n; ai++) {
                if (pipeline_expr_append_method_call_arg(arena, mc_ref,
                                                        mc_arg_buf[ai]) < 0) {
                  out_ok[0] = 0;
                  return;
                }
              }
              break;
            }
            out_ok[0] = 0;
            return;
          }
        } else {
          parser_asm_lex_step_kind_c(lex_inout, source);
        }
      } else {
        fa_ref = ast_ast_arena_expr_alloc(arena);
        if (fa_ref == 0) {
          out_ok[0] = 0;
          return;
        }
        pipeline_expr_set_common_zeros_c(arena, fa_ref);
        pipeline_expr_set_kind(arena, fa_ref, EXPR_FIELD_ACCESS);
        pipeline_expr_set_field_access_c(arena, fa_ref, out_expr_ref[0],
                                        data + mname_start, mname_len);
        pipeline_expr_set_line_col(arena, fa_ref, 0, 0);
        out_expr_ref[0] = fa_ref;
        k2 = parser_asm_lex_peek_kind_c(lex_inout, source);
        ts = parser_asm_lex_peek_token_start_c(lex_inout, source);
        il = parser_asm_lex_peek_ident_len_c(lex_inout, source);
        np = parser_asm_lex_peek_next_pos_c(lex_inout, source);
        tl = parser_asm_lex_peek_tok_line_c(lex_inout, source);
        tc = parser_asm_lex_peek_tok_col_c(lex_inout, source);
        parser_asm_lex_set_pos_c(lex_inout,
                                parser_asm_lex_at_token_pos_c(k2, ts, il, np));
        parser_asm_lex_set_line_c(lex_inout, tl);
        parser_asm_lex_set_col_c(lex_inout, tc);
      }
      continue;
    }
    if (kind == TOKEN_LPAREN) {
      /* PLATFORM: DARWIN — a '(' on a later line ends this primary.
       * The cursor line is the end of the previous token, before
       * skip_ws. Peek line is next_lex.line after skip_ws, so a
       * newline '(' is strictly greater. Same-line foo( and
       * foo(\n args) stay calls. Do not consume the '('. DOT and
       * LBRACKET are unchanged. out_ok stays the caller's 1. */
      if (parser_asm_lex_peek_tok_line_c(lex_inout, source) >
          parser_asm_lex_line_c(lex_inout)) {
        return;
      }
      callee_ref = out_expr_ref[0];
      parser_asm_lex_step_kind_c(lex_inout, source);
      call_ref = ast_ast_arena_expr_alloc(arena);
      if (call_ref == 0) {
        out_ok[0] = 0;
        return;
      }
      pipeline_expr_set_common_zeros_c(arena, call_ref);
      pipeline_expr_set_kind(arena, call_ref, EXPR_CALL);
      pipeline_expr_set_line_col(arena, call_ref, 0, 0);
      pipeline_expr_init_call_resolve_at_ref(arena, call_ref);
      pipeline_expr_set_call_c(arena, call_ref, callee_ref, pending_n);
      if (pending_n > 0 && pending_refs && pending_refs[0] > 0) {
        for (ai = 0; ai < pending_n && ai < 8; ai++) {
          if (pending_refs[ai] <= 0)
            break;
          if (pipeline_expr_append_call_type_arg(arena, call_ref,
                                                pending_refs[ai]) < 0) {
            out_ok[0] = 0;
            return;
          }
        }
      }
      pending_n = 0;
      if (pending_refs) {
        for (pi = 0; pi < 8; pi++)
          pending_refs[pi] = 0;
      }
      n = 0;
      k2 = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (k2 != TOKEN_RPAREN) {
        for (;;) {
          if (n >= 256) {
            out_ok[0] = 0;
            return;
          }
          ok2 = 0;
          eref2 = 0;
          if (parser_parse_expr_ptr_into_c(arena, lex_inout, source, &ok2,
                                          &eref2) == 0) {
            out_ok[0] = 0;
            return;
          }
          if (ok2 == 0) {
            out_ok[0] = 0;
            return;
          }
          arg_buf[n] = eref2;
          n++;
          k2 = parser_asm_lex_peek_kind_c(lex_inout, source);
          if (k2 == TOKEN_COMMA) {
            parser_asm_lex_step_kind_c(lex_inout, source);
            continue;
          }
          if (k2 == TOKEN_RPAREN) {
            parser_asm_lex_step_kind_c(lex_inout, source);
            break;
          }
          out_ok[0] = 0;
          return;
        }
      } else {
        parser_asm_lex_step_kind_c(lex_inout, source);
      }
      for (ai = 0; ai < n; ai++) {
        if (pipeline_expr_append_call_arg(arena, call_ref, arg_buf[ai]) < 0) {
          out_ok[0] = 0;
          return;
        }
      }
      out_expr_ref[0] = call_ref;
      continue;
    }
    if (kind == TOKEN_LBRACKET) {
      base_ref = out_expr_ref[0];
      parser_asm_lex_step_kind_c(lex_inout, source);
      ok2 = 0;
      eref2 = 0;
      if (parser_parse_expr_ptr_into_c(arena, lex_inout, source, &ok2,
                                      &eref2) == 0) {
        out_ok[0] = 0;
        return;
      }
      if (ok2 == 0) {
        out_ok[0] = 0;
        return;
      }
      k2 = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (k2 != TOKEN_RBRACKET) {
        out_ok[0] = 0;
        return;
      }
      parser_asm_lex_step_kind_c(lex_inout, source);
      idx_ref = ast_ast_arena_expr_alloc(arena);
      if (idx_ref == 0) {
        out_ok[0] = 0;
        return;
      }
      pipeline_expr_set_common_zeros_c(arena, idx_ref);
      pipeline_expr_set_kind(arena, idx_ref, EXPR_INDEX);
      pipeline_expr_set_index_c(arena, idx_ref, base_ref, eref2, 0);
      pipeline_expr_set_line_col(arena, idx_ref, 0, 0);
      out_expr_ref[0] = idx_ref;
      continue;
    }
    if (kind == TOKEN_LT) {
      /* pthin_expr_primary.x 992-1139. prev_pos is already the '<' byte. */
      parse_ok = 1;
      n = 0;
      pi = 0;
      lt_line = parser_asm_lex_line_c(lex_inout);
      lt_col = parser_asm_lex_col_c(lex_inout);
      if (parsed_refs) {
        while (pi < 8) {
          parsed_refs[pi] = 0;
          pi++;
        }
      }
      parser_asm_lex_step_kind_c(lex_inout, source);
      k2 = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (k2 == TOKEN_GT || k2 == TOKEN_RSHIFT)
        parse_ok = 0;
      if (parse_ok != 0) {
        for (;;) {
          if (n >= 8) {
            parse_ok = 0;
            break;
          }
          tr = parser_asm_parse_type_ref_ptr_into_c(arena, lex_inout, source);
          if (tr <= 0) {
            parse_ok = 0;
            break;
          }
          if (!parsed_refs) {
            parse_ok = 0;
            break;
          }
          parsed_refs[n] = tr;
          n++;
          k2 = parser_asm_lex_peek_kind_c(lex_inout, source);
          if (k2 == TOKEN_COMMA) {
            parser_asm_lex_step_kind_c(lex_inout, source);
            continue;
          }
          if (k2 == TOKEN_GT) {
            parser_asm_lex_step_kind_c(lex_inout, source);
            break;
          }
          if (k2 == TOKEN_RSHIFT) {
            parser_asm_lex_set_pos_c(lex_inout,
                                    parser_asm_lex_pos_c(lex_inout) + 1);
            break;
          }
          parse_ok = 0;
          break;
        }
      }
      if (parse_ok != 0) {
        k2 = parser_asm_lex_peek_kind_c(lex_inout, source);
        if (k2 == TOKEN_LBRACE) {
          /* looks_like_block reads the token after '{'. The IDENT arm
           * (pthin_expr_primary.x 1381) steps first, then restores on
           * prefer-block. Calling looks while still on '{' returns 1. */
          if (pipeline_expr_kind_ord_at(arena, out_expr_ref[0]) != EXPR_VAR)
            return;
          if (pipeline_expr_var_name_len(arena, out_expr_ref[0]) <= 0)
            return;
          brace_pos = parser_asm_lex_pos_c(lex_inout);
          brace_line = parser_asm_lex_line_c(lex_inout);
          brace_col = parser_asm_lex_col_c(lex_inout);
          parser_asm_lex_step_kind_c(lex_inout, source);
          prefer_block = 0;
          if (parser_asm_lbrace_looks_like_block_ptr_c(lex_inout, source) != 0)
            prefer_block = 1;
          else if (parser_asm_empty_ident_braces_prefer_block_ptr_c(
                       lex_inout, source) == 1)
            prefer_block = 1;
          if (prefer_block != 0) {
            parser_asm_lex_set_pos_c(lex_inout, brace_pos);
            parser_asm_lex_set_line_c(lex_inout, brace_line);
            parser_asm_lex_set_col_c(lex_inout, brace_col);
            return;
          }
          tlen = pipeline_expr_var_name_len(arena, out_expr_ref[0]);
          pipeline_expr_var_name_into(arena, out_expr_ref[0], name_buf);
          mlen = parser_asm_append_type_inst_mangle_c(
              arena, name_buf, tlen, parsed_refs, n, mangled, 128);
          if (mlen <= 0 || mlen > 255) {
            out_ok[0] = 0;
            return;
          }
          pipeline_expr_set_var_name(arena, out_expr_ref[0], mangled, mlen);
          ok2 = 0;
          eref2 = 0;
          parser_finish_struct_lit_ptr_into_c(arena, out_expr_ref[0],
                                             lex_inout, source, &ok2, &eref2);
          if (ok2 == 0) {
            out_ok[0] = 0;
            return;
          }
          out_expr_ref[0] = eref2;
          pending_n = 0;
          if (pending_refs) {
            for (pi = 0; pi < 8; pi++)
              pending_refs[pi] = 0;
          }
          continue;
        }
        if (k2 != TOKEN_LPAREN) {
          parser_asm_lex_set_pos_c(lex_inout, prev_pos);
          parser_asm_lex_set_line_c(lex_inout, lt_line);
          parser_asm_lex_set_col_c(lex_inout, lt_col);
          return;
        }
        pending_n = n;
        if (pending_refs && parsed_refs) {
          pi = 0;
          while (pi < n && pi < 8) {
            pending_refs[pi] = parsed_refs[pi];
            pi++;
          }
          while (pi < 8) {
            pending_refs[pi] = 0;
            pi++;
          }
        }
        continue;
      }
      parser_asm_lex_set_pos_c(lex_inout, prev_pos);
      count = 0;
      parser_asm_skip_angle_count_ptr_into_c(lex_inout, source, &count);
      k2 = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (k2 != TOKEN_LPAREN) {
        parser_asm_lex_set_pos_c(lex_inout, prev_pos);
        parser_asm_lex_set_line_c(lex_inout, lt_line);
        parser_asm_lex_set_col_c(lex_inout, lt_col);
        return;
      }
      pending_n = count;
      if (pending_refs) {
        for (pi = 0; pi < 8; pi++)
          pending_refs[pi] = 0;
      }
      continue;
    }
    /* Top-level LBRACE stays deferred — non-suffix exit. */
    return;
  }
}
