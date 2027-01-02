/* s373: Darwin tip backend_call_dispatch_w1521_try_emit_import_method.
 * Authority: compiler/src/asm/backend_call_dispatch.x
 * w1521_try_emit_import_method.
 * The linked while compared j with nimp and, when bind_eq returned 0,
 * branched back to that test. j = j + 1 was absent, so hello -o stayed
 * on import 0. This twin keeps the scan and the increment.
 * The match body stays w1521_emit_import_method_matched.
 * Do not re-fold s368-s372.
 * Does not claim hello green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

#if defined(__APPLE__)

/* The new .x symbol is not in the prebuilt backend_call_dispatch.o.
 * This object defines the linked match body: prefix, fmt string lit,
 * fmt any, then the general import-method mangle and spill-then-load.
 * Returning 0 after a fmt miss dropped driver.f(1) into the method
 * tail, which returns -1 (CG002). Authority is
 * w1521_emit_import_method_matched after the two fmt tries.
 * The unread .x local x_callee_m is not copied.
 * PLATFORM: MACOS|DARWIN — same first-wins object as s373. */

int32_t backend_call_dispatch_w1521_method_mod_ref_nz(uint8_t *ctx);
int32_t backend_call_dispatch_w1521_method_base_gt0(uint8_t *arena, int32_t expr_ref);
int32_t backend_call_dispatch_w1521_method_base_kind_is_var(uint8_t *arena, int32_t expr_ref);
int32_t backend_call_dispatch_w1521_method_base_len_in_255(uint8_t *arena, int32_t expr_ref);
uint8_t *backend_call_dispatch_w1521_method_mod_ref(uint8_t *ctx);
int32_t pipeline_expr_method_call_name_len(uint8_t *arena, int32_t expr_ref);
int32_t pipeline_expr_method_call_num_args_at(uint8_t *arena, int32_t expr_ref);
int32_t parser_get_module_num_imports(uint8_t *mod_ref);
int32_t backend_call_dispatch_w1521_method_import_bind_eq(
    uint8_t *arena, int32_t expr_ref, uint8_t *mod_ref, int32_t j);
void pipeline_expr_method_call_name_into(uint8_t *arena, int32_t expr_ref, uint8_t *out);
int32_t glue_asm_fill_c_prefix_from_module_import(uint8_t *mod_ref, int32_t j, uint8_t *pre);
int32_t glue_asm_try_emit_fmt_string_lit_import_call_elf_c(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx, int32_t ta,
    uint8_t *pre, int32_t pre_len, uint8_t *name, int32_t name_len);
int32_t glue_asm_try_emit_fmt_any_import_call_elf_c(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx, int32_t ta,
    uint8_t *pre, int32_t pre_len, uint8_t *name, int32_t name_len);
/*
 * PLATFORM: MACOS|DARWIN — stack int32s are int64_t so Darwin packing
 * places is_method and sym_flat in the same 8-byte slots the product
 * mangler callers use. The host-cc twin reads those slots as int64_t.
 */
int32_t glue_asm_mangle_import_binding_call_sym_c(
    uint8_t *arena, uint8_t *ctx, int32_t expr_ref, uint8_t *mod_ref, int32_t imp_j,
    uint8_t *pre_buf, int32_t pre_len, uint8_t *field_name, int64_t field_len,
    int64_t is_method, uint8_t *sym_flat);
int32_t pipeline_codegen_call_num_args_override(
    uint8_t *pre, int32_t plen, uint8_t *field, int32_t flen, int32_t nargs);
int32_t glue_asm_call_reg_max(int32_t ta);
int32_t pipeline_asm_emit_call_sret_reg_shift_c(void);
int32_t backend_call_dispatch_w1545_pend_is(int32_t expr_ref);
int32_t backend_call_dispatch_w1546_park_call_sret_arg0(
    uint8_t *elf_ctx, uint8_t *ctx, int32_t ta);
int32_t pipeline_expr_method_call_arg_ref(uint8_t *arena, int32_t expr_ref, int32_t idx);
int32_t glue_call_param_type_ref_at(uint8_t *arena, int32_t call, int32_t pix);
int32_t glue_sysv_arg_byte_size_c(uint8_t *arena, uint8_t *ctx, int32_t pty, int32_t arg_ref);
int32_t glue_sysv_arg_gp_units_from_size_c(int32_t sz);
int32_t backend_call_dispatch_glue_arg_ref_is_sse_float_c(
    uint8_t *arena, int32_t arg_ref, int32_t pty);
int32_t backend_call_dispatch_glue_arg_ref_is_f64_width_c(
    uint8_t *arena, uint8_t *ctx, int32_t arg_ref, int32_t pty);
int32_t link_abi_host_is_windows(void);
void w1547_win_place_float(int32_t *gp_inout, int32_t *out_use_xmm, int32_t *out_slot);
int32_t backend_call_dispatch_glue_sysv_arg_is_memory_by_value_c(int32_t sz);
int32_t backend_call_dispatch_glue_aapcs64_hfa_nregs_c(
    uint8_t *arena, uint8_t *ctx, int32_t ty);
int32_t backend_call_dispatch_glue_aapcs64_arg_is_byref_c(
    uint8_t *arena, uint8_t *ctx, int32_t ty, int32_t sz);
int32_t backend_enc_mov_imm32_to_w0_arch(uint8_t *elf_ctx, int32_t imm, int32_t ta);
int32_t backend_enc_push_rax_arch(uint8_t *elf_ctx, int32_t ta);
int32_t pipeline_asm_push_sysv_memory_by_value_elf_c(
    uint8_t *arena, uint8_t *elf_ctx, uint8_t *ctx, int32_t arg_ref, int32_t sz, int32_t ta);
int32_t glue_emit_one_call_arg_elf_c(
    uint8_t *arena, uint8_t *elf_ctx, int32_t call_expr_ref, int32_t arg_ref,
    int32_t arg_index, uint8_t *ctx, int32_t ta);
int32_t backend_call_dispatch_glue_sysv_push_int_stack_arg_elf_c(
    uint8_t *elf_ctx, int32_t ta, int32_t gp_units);
int32_t backend_call_dispatch_glue_emit_arm64_host_mem_arg_addr_to_rax_c(
    uint8_t *arena, uint8_t *elf_ctx, uint8_t *ctx, int32_t arg_ref, int32_t sz, int32_t ta);
int32_t backend_call_dispatch_glue_sysv_spill_rax_rdx_to_frame_c(
    uint8_t *elf_ctx, uint8_t *ctx, int32_t ta, int32_t gp_units);
int32_t backend_call_dispatch_glue_sysv_arg_stack_words_c(int32_t sz, int32_t gp_units);
int32_t backend_enc_call_stack_reserve_arch(uint8_t *elf_ctx, int32_t nbytes, int32_t ta);
int32_t pipeline_asm_store_memory_by_value_to_sp_elf_c(
    uint8_t *arena, uint8_t *elf_ctx, uint8_t *ctx, int32_t arg_ref, int32_t sz,
    int32_t ta, int32_t sp_off);
int32_t backend_call_dispatch_glue_call_stk_extra_align(int32_t pos, int32_t nbytes, int32_t ta);
int32_t backend_call_dispatch_glue_call_stk_extra_advance(int32_t pos, int32_t nbytes, int32_t ta);
int32_t backend_enc_store_arg_sp_offset_arch(
    uint8_t *elf_ctx, int32_t off_bytes, int32_t nbytes, int32_t ta);
int32_t backend_enc_load_rbp_to_rax_arch(uint8_t *elf_ctx, int32_t offset, int32_t ta);
int32_t backend_enc_mov_rax_to_xmm_arg_reg_arch(uint8_t *elf_ctx, int32_t k, int32_t ta);
int32_t backend_enc_mov_eax_to_xmm_arg_reg_arch(uint8_t *elf_ctx, int32_t k, int32_t ta);
int32_t backend_call_dispatch_glue_sysv_load_spill_to_arg_regs_elf_c(
    uint8_t *elf_ctx, int32_t ta, int32_t spill_off, int32_t gp, int32_t gp_units);
int32_t backend_call_dispatch_w1546_reload_call_sret_arg0(
    uint8_t *elf_ctx, int32_t park, int32_t ta);
int32_t backend_call_dispatch_w1545_pend_rcx_emit(uint8_t *elf_ctx, int32_t expr_ref);
int32_t glue_asm_enc_call_redirected(
    uint8_t *elf_ctx, uint8_t *name, int32_t name_len, int32_t ta);
int32_t glue_asm_call_stack_cleanup_bytes(int32_t ta, int32_t nargs);
int32_t backend_enc_call_stack_cleanup_arch(uint8_t *elf_ctx, int32_t nbytes, int32_t ta);
int32_t glue_asm_harvest_call_ret_to_gpr_c(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, int32_t ta);
int32_t pipeline_asm_call_return_type_kind_ord_c(uint8_t *arena, int32_t expr_ref);
int32_t backend_enc_mov_xmm_arg_reg_to_eax_arch(uint8_t *elf_ctx, int32_t k, int32_t ta);
int32_t backend_enc_mov_xmm_arg_reg_to_rax_arch(uint8_t *elf_ctx, int32_t k, int32_t ta);

/* General import METHOD after fmt misses. Return 1 emitted, -1 fail.
 * PLATFORM: MACOS|DARWIN caller; the helpers stay the linked winners. */
static int32_t emit_import_method_matched_general(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx, int32_t ta,
    uint8_t *mod_ref, int32_t j, int32_t nargs, uint8_t *pre, int32_t pre_len,
    uint8_t *name, int32_t name_len) {
  uint8_t sym_flat[256];
  int32_t spill_off_m[96];
  int32_t gp_start_m[96];
  int32_t gp_units_m[96];
  int32_t is_mem_m[96];
  int32_t is_sse_m[96];
  int32_t is_f64_m[96];
  int32_t arg_sz_m[96];
  int32_t i_m;
  int32_t mem_stack_m;
  int32_t xmm_cur_m;
  int32_t reg_max_m;
  int32_t sret_sh_m;
  int32_t sret_park_m;
  int32_t gp_cur_m;
  int32_t sym_len;
  int32_t n_ov;
  int32_t k;

  if (nargs > 96) {
    return -1;
  }
  k = 0;
  while (k < 256) {
    sym_flat[k] = 0;
    k = k + 1;
  }
  sym_len = glue_asm_mangle_import_binding_call_sym_c(
      arena, ctx, expr_ref, mod_ref, j, pre, pre_len, name, (int64_t)name_len,
      (int64_t)1, sym_flat);
  if (sym_len <= 0) {
    return -1;
  }
  n_ov = pipeline_codegen_call_num_args_override(pre, pre_len, name, name_len, nargs);
  mem_stack_m = 0;
  xmm_cur_m = 0;
  reg_max_m = glue_asm_call_reg_max(ta);
  sret_sh_m = 0;
  sret_park_m = 0 - 2;
  if (ta == 0) {
    sret_sh_m = pipeline_asm_emit_call_sret_reg_shift_c();
    if (sret_sh_m == 0) {
      sret_sh_m = backend_call_dispatch_w1545_pend_is(expr_ref);
    }
    sret_park_m = backend_call_dispatch_w1546_park_call_sret_arg0(elf_ctx, ctx, ta);
    if (sret_park_m == (0 - 1)) {
      return -1;
    }
  }
  gp_cur_m = sret_sh_m;
  if (reg_max_m < 1) {
    reg_max_m = 6;
  }
  i_m = 0;
  while (i_m < nargs) {
    int32_t ar_m;
    int32_t pty_m;
    int32_t sz_m;
    int32_t u_m;
    ar_m = pipeline_expr_method_call_arg_ref(arena, expr_ref, i_m);
    pty_m = glue_call_param_type_ref_at(arena, expr_ref, i_m);
    sz_m = glue_sysv_arg_byte_size_c(arena, ctx, pty_m, ar_m);
    u_m = glue_sysv_arg_gp_units_from_size_c(sz_m);
    spill_off_m[i_m] = 0 - 1;
    is_mem_m[i_m] = 0;
    is_sse_m[i_m] = 0;
    is_f64_m[i_m] = 0;
    arg_sz_m[i_m] = sz_m;
    gp_start_m[i_m] = 0 - 1;
    gp_units_m[i_m] = 0;
    if (ta == 0 || ta == 1) {
      is_sse_m[i_m] = backend_call_dispatch_glue_arg_ref_is_sse_float_c(arena, ar_m, pty_m);
      is_f64_m[i_m] = backend_call_dispatch_glue_arg_ref_is_f64_width_c(arena, ctx, ar_m, pty_m);
    }
    if (is_sse_m[i_m] != 0) {
      int32_t win_m;
      win_m = 0;
      if (ta == 0) {
        if (link_abi_host_is_windows() != 0) {
          win_m = 1;
        }
      }
      if (win_m != 0) {
        int32_t use_xmm_m;
        int32_t slot_m;
        use_xmm_m = 0;
        slot_m = 0;
        w1547_win_place_float(&gp_cur_m, &use_xmm_m, &slot_m);
        gp_start_m[i_m] = slot_m;
        gp_units_m[i_m] = 1;
        if (use_xmm_m == 0) {
          is_sse_m[i_m] = 0;
        }
      } else {
        if (xmm_cur_m >= 8) {
          return -1;
        }
        gp_start_m[i_m] = xmm_cur_m;
        gp_units_m[i_m] = 1;
        xmm_cur_m = xmm_cur_m + 1;
      }
    } else {
      if (u_m < 1) {
        u_m = 1;
      }
      if (u_m > 2) {
        u_m = 2;
      }
      if (backend_call_dispatch_glue_sysv_arg_is_memory_by_value_c(sz_m) != 0) {
        if (ta == 0) {
          is_mem_m[i_m] = 1;
          gp_start_m[i_m] = 0 - 1;
          gp_units_m[i_m] = 0;
        } else {
          int32_t hn_m;
          hn_m = backend_call_dispatch_glue_aapcs64_hfa_nregs_c(arena, ctx, pty_m);
          if (hn_m != 0) {
            is_mem_m[i_m] = 0;
            is_sse_m[i_m] = 1;
            is_f64_m[i_m] = 1;
            if (xmm_cur_m + hn_m <= 8) {
              gp_start_m[i_m] = xmm_cur_m;
              gp_units_m[i_m] = hn_m;
              xmm_cur_m = xmm_cur_m + hn_m;
            } else {
              return -1;
            }
          } else if (backend_call_dispatch_glue_aapcs64_arg_is_byref_c(arena, ctx, pty_m, sz_m) != 0) {
            is_mem_m[i_m] = 2;
            if (gp_cur_m + 1 <= reg_max_m) {
              gp_start_m[i_m] = gp_cur_m;
              gp_units_m[i_m] = 1;
              gp_cur_m = gp_cur_m + 1;
            } else {
              gp_start_m[i_m] = 0 - 1;
              gp_units_m[i_m] = 1;
            }
          } else {
            return -1;
          }
        }
      } else if (gp_cur_m + u_m <= reg_max_m) {
        gp_start_m[i_m] = gp_cur_m;
        gp_units_m[i_m] = u_m;
        gp_cur_m = gp_cur_m + u_m;
      } else {
        gp_start_m[i_m] = 0 - 1;
        gp_units_m[i_m] = u_m;
      }
    }
    i_m = i_m + 1;
  }
  if (ta == 0) {
    int32_t raw_mem;
    int32_t pushed_total;
    raw_mem = 0;
    pushed_total = 0;
    i_m = 0;
    while (i_m < nargs) {
      if (is_mem_m[i_m] == 1) {
        raw_mem = raw_mem + ((arg_sz_m[i_m] + 7) & (0 - 8));
      } else if (gp_start_m[i_m] < 0) {
        if (gp_units_m[i_m] >= 2) {
          raw_mem = raw_mem + 16;
        } else {
          raw_mem = raw_mem + 8;
        }
      }
      i_m = i_m + 1;
    }
    while (((raw_mem + pushed_total) & 15) != 0) {
      if (backend_enc_mov_imm32_to_w0_arch(elf_ctx, 0, ta) != 0) {
        return -1;
      }
      if (backend_enc_push_rax_arch(elf_ctx, ta) != 0) {
        return -1;
      }
      pushed_total = pushed_total + 8;
    }
    i_m = nargs - 1;
    while (i_m >= 0) {
      if (is_mem_m[i_m] == 1) {
        int32_t arg_mem;
        int32_t pushed;
        arg_mem = pipeline_expr_method_call_arg_ref(arena, expr_ref, i_m);
        if (arg_mem == 0) {
          return -1;
        }
        pushed = pipeline_asm_push_sysv_memory_by_value_elf_c(
            arena, elf_ctx, ctx, arg_mem, arg_sz_m[i_m], ta);
        if (pushed < 0) {
          return -1;
        }
        pushed_total = pushed_total + pushed;
      } else if (gp_start_m[i_m] < 0) {
        int32_t arg_stk;
        arg_stk = pipeline_expr_method_call_arg_ref(arena, expr_ref, i_m);
        if (arg_stk != 0) {
          int32_t nb_m;
          if (glue_emit_one_call_arg_elf_c(arena, elf_ctx, expr_ref, arg_stk, i_m, ctx, ta) != 0) {
            return -1;
          }
          nb_m = backend_call_dispatch_glue_sysv_push_int_stack_arg_elf_c(
              elf_ctx, ta, gp_units_m[i_m]);
          if (nb_m < 0) {
            return -1;
          }
          pushed_total = pushed_total + nb_m;
        }
      }
      i_m = i_m - 1;
    }
    mem_stack_m = pushed_total;
  }
  i_m = 0;
  while (i_m < nargs) {
    if (gp_start_m[i_m] >= 0) {
      int32_t arg_ref_m;
      arg_ref_m = pipeline_expr_method_call_arg_ref(arena, expr_ref, i_m);
      if (arg_ref_m != 0) {
        int32_t so_m;
        if (is_mem_m[i_m] == 2) {
          if (backend_call_dispatch_glue_emit_arm64_host_mem_arg_addr_to_rax_c(
                  arena, elf_ctx, ctx, arg_ref_m, arg_sz_m[i_m], ta) != 0) {
            return -1;
          }
        } else if (glue_emit_one_call_arg_elf_c(
                       arena, elf_ctx, expr_ref, arg_ref_m, i_m, ctx, ta) != 0) {
          return -1;
        }
        so_m = backend_call_dispatch_glue_sysv_spill_rax_rdx_to_frame_c(
            elf_ctx, ctx, ta, gp_units_m[i_m]);
        if (so_m < 0) {
          return -1;
        }
        spill_off_m[i_m] = so_m;
      }
    }
    i_m = i_m + 1;
  }
  if (ta == 1) {
    int32_t stk_pos_m;
    int32_t nw_m;
    int32_t any3_m;
    stk_pos_m = 0;
    nw_m = 0;
    any3_m = 0;
    i_m = 0;
    while (i_m < nargs) {
      if (is_mem_m[i_m] == 3) {
        any3_m = 1;
        nw_m = nw_m + backend_call_dispatch_glue_sysv_arg_stack_words_c(arg_sz_m[i_m], 0);
      } else if (gp_start_m[i_m] < 0 && is_mem_m[i_m] != 2) {
        nw_m = nw_m + 1;
      }
      i_m = i_m + 1;
    }
    if (any3_m != 0) {
      mem_stack_m = (nw_m * 8 + 15) & (0 - 16);
      if (backend_enc_call_stack_reserve_arch(elf_ctx, mem_stack_m, ta) != 0) {
        return -1;
      }
    }
    i_m = 0;
    while (i_m < nargs) {
      if (is_mem_m[i_m] == 3) {
        int32_t arg_m3;
        int32_t moff_m3;
        int32_t st_m3;
        arg_m3 = pipeline_expr_method_call_arg_ref(arena, expr_ref, i_m);
        if (arg_m3 == 0) {
          return -1;
        }
        moff_m3 = backend_call_dispatch_glue_call_stk_extra_align(stk_pos_m, arg_sz_m[i_m], ta);
        st_m3 = pipeline_asm_store_memory_by_value_to_sp_elf_c(
            arena, elf_ctx, ctx, arg_m3, arg_sz_m[i_m], ta, moff_m3);
        if (st_m3 < 0) {
          return -1;
        }
        stk_pos_m = backend_call_dispatch_glue_call_stk_extra_advance(moff_m3, st_m3, ta);
      } else if (gp_start_m[i_m] < 0) {
        if (is_mem_m[i_m] != 2) {
          int32_t arg_stk_a;
          arg_stk_a = pipeline_expr_method_call_arg_ref(arena, expr_ref, i_m);
          if (arg_stk_a != 0) {
            int32_t aoff_m;
            if (glue_emit_one_call_arg_elf_c(
                    arena, elf_ctx, expr_ref, arg_stk_a, i_m, ctx, ta) != 0) {
              return -1;
            }
            aoff_m = backend_call_dispatch_glue_call_stk_extra_align(
                stk_pos_m, arg_sz_m[i_m], ta);
            if (backend_enc_store_arg_sp_offset_arch(elf_ctx, aoff_m, arg_sz_m[i_m], ta) != 0) {
              return -1;
            }
            stk_pos_m = backend_call_dispatch_glue_call_stk_extra_advance(
                aoff_m, arg_sz_m[i_m], ta);
          }
        }
      }
      i_m = i_m + 1;
    }
  }
  i_m = nargs - 1;
  while (i_m >= 0) {
    if (spill_off_m[i_m] >= 0) {
      if (is_sse_m[i_m] != 0) {
        if (backend_enc_load_rbp_to_rax_arch(elf_ctx, spill_off_m[i_m], ta) != 0) {
          return -1;
        }
        if (is_f64_m[i_m] != 0) {
          if (backend_enc_mov_rax_to_xmm_arg_reg_arch(elf_ctx, gp_start_m[i_m], ta) != 0) {
            return -1;
          }
        } else if (backend_enc_mov_eax_to_xmm_arg_reg_arch(elf_ctx, gp_start_m[i_m], ta) != 0) {
          return -1;
        }
      } else if (backend_call_dispatch_glue_sysv_load_spill_to_arg_regs_elf_c(
                     elf_ctx, ta, spill_off_m[i_m], gp_start_m[i_m], gp_units_m[i_m]) != 0) {
        return -1;
      }
    }
    i_m = i_m - 1;
  }
  if (backend_call_dispatch_w1546_reload_call_sret_arg0(elf_ctx, sret_park_m, ta) != 0) {
    return -1;
  }
  if (backend_call_dispatch_w1545_pend_rcx_emit(elf_ctx, expr_ref) != 0) {
    return -1;
  }
  if (glue_asm_enc_call_redirected(elf_ctx, sym_flat, sym_len, ta) != 0) {
    return -1;
  }
  {
    int32_t cln_m;
    cln_m = mem_stack_m;
    if (cln_m <= 0) {
      cln_m = glue_asm_call_stack_cleanup_bytes(ta, n_ov);
    }
    if (cln_m < 0) {
      return -1;
    }
    if (cln_m > 0) {
      if (backend_enc_call_stack_cleanup_arch(elf_ctx, cln_m, ta) != 0) {
        return -1;
      }
    }
  }
  if (glue_asm_harvest_call_ret_to_gpr_c(arena, elf_ctx, expr_ref, ta) != 0) {
    return -1;
  }
  if (ta == 1) {
    int32_t rk_m;
    rk_m = pipeline_asm_call_return_type_kind_ord_c(arena, expr_ref);
    if (rk_m == 14) {
      if (backend_enc_mov_xmm_arg_reg_to_eax_arch(elf_ctx, 0, ta) != 0) {
        return -1;
      }
    } else if (rk_m == 15) {
      if (backend_enc_mov_xmm_arg_reg_to_rax_arch(elf_ctx, 0, ta) != 0) {
        return -1;
      }
    }
  }
  return 1;
}

int32_t backend_call_dispatch_w1521_emit_import_method_matched(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx, int32_t ta,
    uint8_t *mod_ref, int32_t j, int32_t nargs) {
  uint8_t name[256];
  uint8_t pre[128];
  int32_t i;
  int32_t name_len;
  int32_t pre_len;
  int32_t st;
  (void)nargs;
  if (arena == 0 || elf_ctx == 0 || ctx == 0 || mod_ref == 0) {
    return -1;
  }
  for (i = 0; i < 256; i = i + 1) {
    name[i] = 0;
  }
  for (i = 0; i < 128; i = i + 1) {
    pre[i] = 0;
  }
  name_len = pipeline_expr_method_call_name_len(arena, expr_ref);
  pipeline_expr_method_call_name_into(arena, expr_ref, name);
  pre_len = glue_asm_fill_c_prefix_from_module_import(mod_ref, j, pre);
  if (pre_len <= 0) {
    return -1;
  }
  st = glue_asm_try_emit_fmt_string_lit_import_call_elf_c(
      arena, elf_ctx, expr_ref, ctx, ta, pre, pre_len, name, name_len);
  if (st < 0) {
    return -1;
  }
  if (st > 0) {
    return 1;
  }
  st = glue_asm_try_emit_fmt_any_import_call_elf_c(
      arena, elf_ctx, expr_ref, ctx, ta, pre, pre_len, name, name_len);
  if (st < 0) {
    return -1;
  }
  if (st > 0) {
    return 1;
  }
  return emit_import_method_matched_general(
      arena, elf_ctx, expr_ref, ctx, ta, mod_ref, j, nargs, pre, pre_len, name, name_len);
}

int32_t backend_call_dispatch_w1521_try_emit_import_method(
    uint8_t *arena, uint8_t *elf_ctx, int32_t expr_ref, uint8_t *ctx, int32_t ta) {
  int32_t name_len;
  int32_t nargs;
  int32_t nimp;
  int32_t j;
  uint8_t *mod_ref;
  if (arena == 0 || elf_ctx == 0 || ctx == 0) {
    return -1;
  }
  if (backend_call_dispatch_w1521_method_mod_ref_nz(ctx) == 0) {
    return 0;
  }
  if (backend_call_dispatch_w1521_method_base_gt0(arena, expr_ref) == 0) {
    return 0;
  }
  if (backend_call_dispatch_w1521_method_base_kind_is_var(arena, expr_ref) == 0) {
    return 0;
  }
  if (backend_call_dispatch_w1521_method_base_len_in_255(arena, expr_ref) == 0) {
    return 0;
  }
  mod_ref = backend_call_dispatch_w1521_method_mod_ref(ctx);
  if (mod_ref == 0) {
    return 0;
  }
  name_len = pipeline_expr_method_call_name_len(arena, expr_ref);
  if (name_len <= 0) {
    return 0;
  }
  if (name_len > 255) {
    return -1;
  }
  nargs = pipeline_expr_method_call_num_args_at(arena, expr_ref);
  if (nargs < 0) {
    return -1;
  }
  nimp = parser_get_module_num_imports(mod_ref);
  j = 0;
  while (j < nimp) {
    if (backend_call_dispatch_w1521_method_import_bind_eq(arena, expr_ref, mod_ref, j) != 0) {
      return backend_call_dispatch_w1521_emit_import_method_matched(
          arena, elf_ctx, expr_ref, ctx, ta, mod_ref, j, nargs);
    }
    j = j + 1;
  }
  return 0;
}

#endif
