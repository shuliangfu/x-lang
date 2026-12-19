/* s378: Darwin tip backend_call_dispatch_glue_asm_try_emit_fmt_string_lit_import_call_body.
 * Authority: compiler/src/asm/backend_call_dispatch.x
 * glue_asm_try_emit_fmt_string_lit_import_call_body.
 * The linked body spills field_name to [x29,#0x48], then stores 0
 * over that slot before field_name[0]. hello -o dies on ldrb [x0]
 * at address 0. The caller passed a live stack name ("println").
 * This twin keeps that pointer through the byte checks and calls the
 * existing expr and emit helpers.
 * Do not re-fold s368-s377.
 * Does not claim hello green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>
#include <string.h>

#if defined(__APPLE__)

extern int32_t glue_asm_prefix_is_fmt_or_debug(uint8_t *pre, int32_t pre_len);
extern int32_t pipeline_expr_kind_ord_at(uint8_t *arena, int32_t expr_ref);
extern int32_t pipeline_expr_method_call_num_args_at(uint8_t *arena, int32_t expr_ref);
extern int32_t pipeline_expr_method_call_arg_ref(uint8_t *arena, int32_t expr_ref, int32_t idx);
extern int32_t pipeline_expr_call_num_args_at(uint8_t *arena, int32_t expr_ref);
extern int32_t pipeline_expr_call_arg_ref(uint8_t *arena, int32_t expr_ref, int32_t idx);
extern int32_t glue_asm_string_lit_len(uint8_t *arena, int32_t expr_ref);
extern void pipeline_expr_var_name_into(uint8_t *arena, int32_t expr_ref, uint8_t *out64);
extern int32_t pipeline_expr_var_name_len_for_string_lit_c(uint8_t *arena, int32_t expr_ref);
extern int32_t pipeline_expr_int_val_at(uint8_t *arena, int32_t expr_ref);
extern int32_t glue_asm_build_import_binding_call_sym(uint8_t *pre, int32_t plen, uint8_t *field, int32_t flen, uint8_t *out);
extern int32_t glue_asm_emit_jmp_skip_string_then_lea(uint8_t *ctx_bytes, int32_t ta, int32_t reg_k, uint8_t *sbuf, int32_t slen);
extern int32_t backend_enc_mov_imm32_to_rbx_arch(uint8_t *elf_ctx, int32_t imm32, int32_t ta);
extern int32_t backend_enc_mov_imm32_to_w0_arch(uint8_t *elf_ctx, int32_t imm32, int32_t ta);
extern int32_t backend_enc_mov_rax_to_arg_reg_arch(uint8_t *elf_ctx, int32_t k, int32_t ta);
extern int32_t glue_asm_enc_call_redirected(uint8_t *elf_ctx, uint8_t *name, int32_t name_len, int32_t ta);

static int32_t s378_bytes_eq(uint8_t *s, const uint8_t *lit, int32_t n) {
  int32_t i;
  i = 0;
  while (i < n) {
    if (s[i] != lit[i]) {
      return 0;
    }
    i = i + 1;
  }
  return 1;
}

int32_t backend_call_dispatch_glue_asm_try_emit_fmt_string_lit_import_call_body(
    uint8_t *arena, uint8_t *elf_ctx, int32_t call_expr_ref, uint8_t *ctx, int32_t ta,
    uint8_t *pre_buf, int32_t pre_len, uint8_t *field_name, int32_t field_len) {
  int32_t is_ln;
  int32_t expr_ko;
  int32_t nargs;
  int32_t arg_ref;
  int32_t slen;
  uint8_t sbuf[4096];
  int32_t copied;
  int32_t cur;
  uint8_t sym_flat[256];
  int32_t sym_len;
  static const uint8_t println_b[7] = {112, 114, 105, 110, 116, 108, 110};
  static const uint8_t print_b[5] = {112, 114, 105, 110, 116};
  if (arena == 0) {
    return 0;
  }
  if (elf_ctx == 0) {
    return 0;
  }
  if (ctx == 0) {
    return 0;
  }
  if (call_expr_ref <= 0) {
    return 0;
  }
  if (ta != 0) {
    if (ta != 1) {
      return 0;
    }
  }
  if (glue_asm_prefix_is_fmt_or_debug(pre_buf, pre_len) == 0) {
    return 0;
  }
  is_ln = 0;
  if (field_len == 7) {
    if (s378_bytes_eq(field_name, println_b, 7) == 0) {
      return 0;
    }
    is_ln = 1;
  } else {
    if (field_len == 5) {
      if (s378_bytes_eq(field_name, print_b, 5) == 0) {
        return 0;
      }
      is_ln = 0;
    } else {
      return 0;
    }
  }
  expr_ko = pipeline_expr_kind_ord_at(arena, call_expr_ref);
  nargs = 0;
  arg_ref = 0;
  if (expr_ko == 49) {
    nargs = pipeline_expr_method_call_num_args_at(arena, call_expr_ref);
    if (nargs == 1) {
      arg_ref = pipeline_expr_method_call_arg_ref(arena, call_expr_ref, 0);
    }
  } else {
    nargs = pipeline_expr_call_num_args_at(arena, call_expr_ref);
    if (nargs == 1) {
      arg_ref = pipeline_expr_call_arg_ref(arena, call_expr_ref, 0);
    }
  }
  if (nargs != 1) {
    return 0;
  }
  if (arg_ref <= 0) {
    return 0;
  }
  if (pipeline_expr_kind_ord_at(arena, arg_ref) != 59) {
    return 0;
  }
  slen = glue_asm_string_lit_len(arena, arg_ref);
  if (slen < 0) {
    return -1;
  }
  if (slen > 4095) {
    return -1;
  }
  memset(sbuf, 0, sizeof(sbuf));
  copied = 0;
  cur = arg_ref;
  while (copied < slen && cur > 0) {
    uint8_t chunk[256];
    int32_t n;
    int32_t i;
    memset(chunk, 0, sizeof(chunk));
    n = 0;
    i = 0;
    pipeline_expr_var_name_into(arena, cur, chunk);
    if (cur == arg_ref) {
      n = slen;
      if (n > 127) {
        n = 127;
      }
    } else {
      n = pipeline_expr_var_name_len_for_string_lit_c(arena, cur);
    }
    if (n < 0) {
      n = 0;
    }
    if (n > slen - copied) {
      n = slen - copied;
    }
    while (i < n) {
      sbuf[copied + i] = chunk[i];
      i = i + 1;
    }
    copied = copied + n;
    cur = pipeline_expr_int_val_at(arena, cur);
  }
  if (copied != slen) {
    return -1;
  }
  memset(sym_flat, 0, sizeof(sym_flat));
  sym_len = glue_asm_build_import_binding_call_sym(pre_buf, pre_len, field_name, field_len, sym_flat);
  if (sym_len <= 0) {
    return -1;
  }
  if (is_ln == 0) {
  }
  if (glue_asm_emit_jmp_skip_string_then_lea(elf_ctx, ta, 0, sbuf, slen) != 0) {
    return -1;
  }
  if (ta == 1) {
    if (backend_enc_mov_imm32_to_rbx_arch(elf_ctx, slen, ta) != 0) {
      return -1;
    }
  } else {
    if (backend_enc_mov_imm32_to_w0_arch(elf_ctx, slen, ta) != 0) {
      return -1;
    }
    if (backend_enc_mov_rax_to_arg_reg_arch(elf_ctx, 1, ta) != 0) {
      return -1;
    }
  }
  if (glue_asm_enc_call_redirected(elf_ctx, sym_flat, sym_len, ta) != 0) {
    return -1;
  }
  return 1;
}

#endif
