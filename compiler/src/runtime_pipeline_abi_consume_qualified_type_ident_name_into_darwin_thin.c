/*
 * s572: Darwin host-cc twin of
 * parser_asm_consume_qualified_type_ident_name_into_c.
 * Authority: compiler/src/asm/pthin_type_ref.x
 * parser_asm_consume_qualified_type_ident_name_into_c.
 * Same-TU leftover after s295: the .x object's relocation was renamed
 * onto parser_asm_lex_source_data_c__s295_loser_cde41a30. That loser
 * returns the parked entry buffer whenever the park is non-null, so a
 * dep Buffer[4] element is spelled with entry bytes at the dep cursor
 * (e: usi). The winner parser_asm_lex_source_data_c reads the caller's
 * fat pointer. This twin calls that plain winner, and the plain
 * source_length winner, from its own object.
 * Do not edit the .x. Do not retarget the demoted callees. Do not
 * re-fold s571. Does not claim three-end L4 / check-green / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#if defined(__APPLE__)
#include <stddef.h>
#include <stdint.h>

enum { TOKEN_IDENT = 59, TOKEN_DOT = 92 };

extern uint8_t *parser_asm_lex_source_data_c(void *source);
extern size_t parser_asm_lex_source_length_c(void *source);
extern size_t parser_asm_lex_pos_c(void *lex_inout);
extern int32_t parser_asm_lex_peek_kind_c(void *lex_inout, void *source);
extern int32_t parser_asm_lex_step_kind_c(void *lex_inout, void *source);
extern int32_t parser_asm_lex_peek_ident_len_c(void *lex_inout, void *source);
extern void parser_asm_copy_slice_to_name64_at_end_buf_c(uint8_t *source, int32_t source_len,
                                                        size_t end_pos, int32_t nlen, uint8_t *out);

/*
 * Copy a.b.Type into out. First IDENT is already consumed.
 * Returns 0 on success, -1 on failure.
 * PLATFORM: MACOS|DARWIN.
 */
int32_t parser_asm_consume_qualified_type_ident_name_into_c(void *source, void *lex_inout,
                                                           uint8_t *out, int32_t *out_len,
                                                           int32_t first_ident_len) {
    uint8_t *data;
    int32_t slen;
    int32_t seg_len;
    int32_t total;
    int32_t kind;
    int32_t zi;
    size_t start;
    uint8_t *dest_base;
    uint8_t *src_base;

    if (source == 0 || lex_inout == 0 || out == 0 || out_len == 0 || first_ident_len <= 0) {
        return -1;
    }
    data = parser_asm_lex_source_data_c(source);
    slen = (int32_t)parser_asm_lex_source_length_c(source);
    if (data == 0) {
        return -1;
    }
    seg_len = first_ident_len;
    if (seg_len > 255) {
        seg_len = 255;
    }
    parser_asm_copy_slice_to_name64_at_end_buf_c(data, slen, parser_asm_lex_pos_c(lex_inout), seg_len, out);
    total = seg_len;
    for (;;) {
        kind = parser_asm_lex_peek_kind_c(lex_inout, source);
        if (kind != TOKEN_DOT) {
            *out_len = total;
            return 0;
        }
        if (total >= 255) {
            return -1;
        }
        out[total] = 46;
        total = total + 1;
        kind = parser_asm_lex_step_kind_c(lex_inout, source);
        kind = parser_asm_lex_peek_kind_c(lex_inout, source);
        if (kind != TOKEN_IDENT) {
            return -1;
        }
        seg_len = parser_asm_lex_peek_ident_len_c(lex_inout, source);
        if (seg_len <= 0) {
            return -1;
        }
        if (total + seg_len > 255) {
            seg_len = 255 - total;
        }
        if (seg_len <= 0) {
            return -1;
        }
        kind = parser_asm_lex_step_kind_c(lex_inout, source);
        zi = 0;
        start = parser_asm_lex_pos_c(lex_inout) - (size_t)seg_len;
        dest_base = out + (size_t)total;
        src_base = data + start;
        while (zi < seg_len) {
            if (total + zi >= 256) {
                return -1;
            }
            if (start + (size_t)zi < (size_t)slen) {
                dest_base[zi] = src_base[zi];
            }
            zi = zi + 1;
        }
        total = total + seg_len;
    }
}
#endif
