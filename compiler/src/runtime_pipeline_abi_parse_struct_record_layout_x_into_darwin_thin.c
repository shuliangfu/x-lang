/* s363: Darwin tip parser_asm_parse_struct_record_layout_x_into_c (same-TU
 * leftover after s295 G.7) bls parser_asm_parse_type_ref_ptr_into_c__s295_loser_*
 * instead of the first-wins winner. The loser stores CodegenOutBuf's
 * length field as TYPE_NAMED of the struct being laid out (size 8, align 8)
 * and data as scalar TYPE_U8 (size 1), so typeck trailing pad is
 * max_align 8 - (9 % 8) = 7. Authority: src/asm/pthin_fn_block.x x_into
 * (token ords from that file; type_ref = parser_asm_parse_type_ref_ptr_into_c).
 * Host-cc twin restores the canonical external bl to the winner.
 * Do not re-fold s330/s336-s362. Do not invent allow(padding).
 * Does not claim check green / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stddef.h>
#include <stdint.h>

#if defined(__APPLE__)

/* Token ords copied from pthin_fn_block.x. Not a second token authority. */
enum {
  S363_TOKEN_LET = 2,
  S363_TOKEN_CONST = 3,
  S363_TOKEN_ALIGN = 46,
  S363_TOKEN_IDENT = 59,
  S363_TOKEN_INT = 80,
  S363_TOKEN_LPAREN = 82,
  S363_TOKEN_RPAREN = 83,
  S363_TOKEN_LBRACE = 84,
  S363_TOKEN_RBRACE = 85,
  S363_TOKEN_COMMA = 90,
  S363_TOKEN_COLON = 91,
  S363_TOKEN_SEMICOLON = 95
};

void parser_asm_struct_layout_pack_reset_c(void *pack);
int32_t parser_asm_lex_peek_kind_c(void *lex, void *source);
int32_t parser_asm_lex_peek_ident_len_c(void *lex, void *source);
size_t parser_asm_lex_peek_next_pos_c(void *lex, void *source);
int32_t parser_asm_struct_layout_pack_copy_sname_src_c(void *pack, void *source,
                                                      size_t next_pos,
                                                      int32_t ident_len);
int32_t parser_asm_lex_step_kind_c(void *lex, void *source);
int32_t skip_layout_angle_list(void *lex, void *source, void *pack);
uint8_t *parser_asm_lex_source_data_c(void *source);
size_t parser_asm_lex_source_length_c(void *source);
int32_t parser_asm_tok_is_modifier_packed_c(int32_t kind, int32_t ident_len,
                                           size_t next_pos, uint8_t *data,
                                           size_t length);
int32_t parser_asm_tok_is_modifier_soa_c(int32_t kind, int32_t ident_len,
                                        size_t next_pos, uint8_t *data,
                                        size_t length);
int32_t parser_asm_struct_layout_pack_name_exists_c(void *pack, void *module);
int32_t parser_asm_struct_layout_pack_placeholder_idx_c(void *pack, void *module);
int32_t parser_asm_struct_layout_pack_first_name_match_idx_c(void *pack,
                                                            void *module);
int32_t parser_asm_skip_balanced_braces_into_c(void *lex, void *source);
int32_t pipeline_module_struct_layout_alloc(void *module);
void pipeline_module_struct_layout_reset_slot(void *module, int32_t idx);
void parser_asm_struct_layout_pack_set_name_c(void *pack, void *module,
                                             int32_t layout_idx);
void parser_asm_struct_layout_pack_tp_commit_c(void *pack, void *module,
                                              int32_t layout_idx);
int32_t parser_asm_lex_peek_int_val_c(void *lex, void *source);
int32_t parser_asm_lex_peek_tok_line_c(void *lex, void *source);
int32_t parser_asm_lex_peek_tok_col_c(void *lex, void *source);
int32_t parser_asm_struct_layout_pack_copy_fname_c(void *pack, void *source,
                                                  int32_t kind, int32_t ident_len,
                                                  size_t next_pos);
int32_t parser_asm_struct_layout_pack_dup_field_c(void *pack, void *module,
                                                 int32_t layout_idx, int32_t nf,
                                                 int32_t line, int32_t col);
int32_t parser_asm_parse_type_ref_ptr_into_c(void *arena, void *lex, void *source);
int32_t pipeline_struct_layout_next_field_offset_ex(void *module, void *arena,
                                                   int32_t layout_idx,
                                                   int32_t new_field_type_ref,
                                                   int32_t field_align_req);
void parser_asm_struct_layout_pack_set_field_c(void *pack, void *module,
                                              int32_t layout_idx, int32_t nf,
                                              int32_t tr, int32_t field_off);
void pipeline_module_struct_layout_set_field_align(void *module, int32_t li,
                                                  int32_t j, int32_t al);
int32_t parser_asm_struct_field_continues_tok_kind_c(int32_t k);
void pipeline_module_struct_layout_set_num_fields(void *module, int32_t idx,
                                                 int32_t nf);
void pipeline_module_struct_layout_set_allow_padding(void *module, int32_t idx,
                                                    int32_t v);
void pipeline_module_struct_layout_set_soa(void *module, int32_t idx, int32_t v);
void pipeline_module_struct_layout_set_packed(void *module, int32_t idx, int32_t v);
void pipeline_module_struct_layout_set_repr_compatible(void *module, int32_t idx,
                                                      int32_t v);

int32_t parser_asm_parse_struct_record_layout_x_into_c(
    void *arena, void *module, void *lex_inout, void *source,
    int32_t allow_pad, int32_t force_soa, int32_t repr_compat, void *pack) {
  int32_t kind = 0;
  int32_t il = 0;
  size_t np = 0;
  uint8_t *data = 0;
  size_t slen = 0;
  int32_t is_soa = 0;
  int32_t is_packed = 0;
  int32_t dup = 0;
  int32_t weak_idx = 0;
  int32_t replace_idx = 0;
  int32_t layout_idx = 0;
  int32_t nf = 0;
  int32_t fields_done = 0;
  int32_t field_align_req = 0;
  int32_t fn_len = 0;
  int32_t tr = 0;
  int32_t field_off = 0;
  int32_t tl = 0;
  int32_t tc = 0;
  int32_t ival = 0;

  if (!arena || !module || !lex_inout || !source || !pack)
    return -1;
  parser_asm_struct_layout_pack_reset_c(pack);
  kind = parser_asm_lex_peek_kind_c(lex_inout, source);
  il = parser_asm_lex_peek_ident_len_c(lex_inout, source);
  if (kind != S363_TOKEN_IDENT || il <= 0 || il > 255)
    return -1;
  np = parser_asm_lex_peek_next_pos_c(lex_inout, source);
  if (parser_asm_struct_layout_pack_copy_sname_src_c(pack, source, np, il) == 0)
    return -1;
  parser_asm_lex_step_kind_c(lex_inout, source);
  skip_layout_angle_list(lex_inout, source, pack);
  data = parser_asm_lex_source_data_c(source);
  slen = parser_asm_lex_source_length_c(source);
  is_soa = force_soa;
  is_packed = 0;
  kind = parser_asm_lex_peek_kind_c(lex_inout, source);
  il = parser_asm_lex_peek_ident_len_c(lex_inout, source);
  np = parser_asm_lex_peek_next_pos_c(lex_inout, source);
  if (parser_asm_tok_is_modifier_packed_c(kind, il, np, data, slen) != 0) {
    is_packed = 1;
    parser_asm_lex_step_kind_c(lex_inout, source);
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    il = parser_asm_lex_peek_ident_len_c(lex_inout, source);
    np = parser_asm_lex_peek_next_pos_c(lex_inout, source);
  }
  if (parser_asm_tok_is_modifier_soa_c(kind, il, np, data, slen) != 0) {
    is_soa = 1;
    parser_asm_lex_step_kind_c(lex_inout, source);
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
  }
  if (is_packed != 0 && is_soa != 0)
    return -1;
  if (kind != S363_TOKEN_LBRACE)
    return -1;
  parser_asm_lex_step_kind_c(lex_inout, source);
  dup = parser_asm_struct_layout_pack_name_exists_c(pack, module);
  weak_idx = parser_asm_struct_layout_pack_placeholder_idx_c(pack, module);
  replace_idx = -1;
  if (dup != 0) {
    if (weak_idx < 0) {
      replace_idx = parser_asm_struct_layout_pack_first_name_match_idx_c(pack, module);
      if (replace_idx < 0) {
        parser_asm_skip_balanced_braces_into_c(lex_inout, source);
        return 0;
      }
    } else {
      replace_idx = weak_idx;
    }
  }
  layout_idx = replace_idx;
  if (layout_idx < 0) {
    layout_idx = pipeline_module_struct_layout_alloc(module);
    if (layout_idx < 0)
      return -1;
  }
  pipeline_module_struct_layout_reset_slot(module, layout_idx);
  parser_asm_struct_layout_pack_set_name_c(pack, module, layout_idx);
  parser_asm_struct_layout_pack_tp_commit_c(pack, module, layout_idx);
  nf = 0;
  fields_done = 0;
  while (fields_done == 0) {
    kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    field_align_req = 0;
    if (kind == S363_TOKEN_ALIGN) {
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (kind != S363_TOKEN_LPAREN)
        return -1;
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      ival = parser_asm_lex_peek_int_val_c(lex_inout, source);
      if (kind != S363_TOKEN_INT || ival <= 0)
        return -1;
      field_align_req = ival;
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (kind != S363_TOKEN_RPAREN)
        return -1;
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
    }
    if (kind == S363_TOKEN_RBRACE) {
      parser_asm_lex_step_kind_c(lex_inout, source);
      fields_done = 1;
    } else {
      if (kind == S363_TOKEN_LET || kind == S363_TOKEN_CONST) {
        parser_asm_lex_step_kind_c(lex_inout, source);
        kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      }
      il = parser_asm_lex_peek_ident_len_c(lex_inout, source);
      np = parser_asm_lex_peek_next_pos_c(lex_inout, source);
      tl = parser_asm_lex_peek_tok_line_c(lex_inout, source);
      tc = parser_asm_lex_peek_tok_col_c(lex_inout, source);
      fn_len = parser_asm_struct_layout_pack_copy_fname_c(pack, source, kind, il, np);
      if (fn_len < 0)
        return -1;
      if (parser_asm_struct_layout_pack_dup_field_c(pack, module, layout_idx, nf, tl, tc) != 0)
        return -1;
      parser_asm_lex_step_kind_c(lex_inout, source);
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (kind != S363_TOKEN_COLON)
        return -1;
      parser_asm_lex_step_kind_c(lex_inout, source);
      tr = parser_asm_parse_type_ref_ptr_into_c(arena, lex_inout, source);
      if (tr == 0)
        return -1;
      field_off = pipeline_struct_layout_next_field_offset_ex(
          module, arena, layout_idx, tr, field_align_req);
      parser_asm_struct_layout_pack_set_field_c(pack, module, layout_idx, nf, tr, field_off);
      if (field_align_req > 0)
        pipeline_module_struct_layout_set_field_align(module, layout_idx, nf, field_align_req);
      nf = nf + 1;
      kind = parser_asm_lex_peek_kind_c(lex_inout, source);
      if (kind == S363_TOKEN_SEMICOLON || kind == S363_TOKEN_COMMA) {
        parser_asm_lex_step_kind_c(lex_inout, source);
      } else if (kind == S363_TOKEN_RBRACE) {
        parser_asm_lex_step_kind_c(lex_inout, source);
        fields_done = 1;
      } else if (parser_asm_struct_field_continues_tok_kind_c(kind) != 0) {
        fields_done = 0;
      } else {
        return -1;
      }
    }
  }
  pipeline_module_struct_layout_set_num_fields(module, layout_idx, nf);
  pipeline_module_struct_layout_set_allow_padding(module, layout_idx, allow_pad);
  pipeline_module_struct_layout_set_soa(module, layout_idx, is_soa);
  pipeline_module_struct_layout_set_packed(module, layout_idx, is_packed);
  pipeline_module_struct_layout_set_repr_compatible(module, layout_idx, repr_compat);
  return 0;
}

#endif /* __APPLE__ */
