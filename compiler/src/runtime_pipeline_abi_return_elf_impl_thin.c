/*
 * Host-gcc first-wins twin of pipeline_asm_emit_return_elf_impl (EXIT).
 *
 * DIG s259 Soft Cap (PLATFORM: WINDOWS host-cc):
 * Soft Cap return_sret.o already first-wins on Win, but tip-compiled
 * return_sret_thin carries a 0x7168 probe frame and SEGV (RIP=0) after
 * Soft Cap final_expr hands it a RETURN (kind 41). Match the small
 * EXIT shape from runtime_pipeline_abi_return_elf_impl_thin.x:
 * emit operand → scratch/cps cleanup → jmp layout tail_join.
 * Tip-land this host-cc twin ahead of return_sret + win_patch fold.
 *
 * G.7: complete existing emit_return EXIT authority; do not open a
 * second probe. The tip-compiled return_sret body stays folded because
 * its probe frame faults. This winner must still finish the Windows
 * hidden-return write that return_sret performs: emit_expr leaves a
 * >=16-byte aggregate address in rax, and the caller reads the buffer
 * passed in rcx. Skipping that copy makes every X function that returns
 * Expr or another large struct hand the caller an unchanged buffer.
 * PLATFORM: WINDOWS host-cc.
 */
#include <stdint.h>

extern void *pipeline_asm_ctx_layout(void *ctx);
extern int32_t pipeline_expr_unary_operand_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx, int32_t ta);
extern int32_t pipeline_asm_emit_lvalue_eff_addr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx, int32_t ta);
extern int32_t glue_index_scratch_spills_cleanup_all_elf_c(void *elf_ctx, int32_t ta);
extern int32_t glue_async_cps_emit_phase_reset(void *elf_ctx, int32_t ta);
extern int32_t pipe_load_i32_le(void *base, int32_t off);
extern int32_t backend_enc_jmp_arch(void *elf_ctx, void *name, int32_t name_len, int32_t ta);
extern int32_t pipeline_asm_emit_ctx_sret_active_get(void);
extern int32_t pipeline_asm_emit_ctx_sret_home_off_get(void);
extern int32_t pipeline_asm_emit_ctx_sret_ret_sz_get(void);
extern int32_t link_abi_host_is_windows(void);
extern int32_t pipeline_w1521_rs_copy_x86(void *elf_ctx, int32_t home, int32_t sz);

/* EXPR_VAR and EXPR_FIELD_ACCESS. A value load of either leaves only the
 * first word in rax, so the hidden-dest copy must start from the lvalue
 * address. Ordinals match return_sret_thin. PLATFORM: WINDOWS. */
enum {
  RET_OP_VAR = 3,
  RET_OP_FIELD = 44
};

/**
 * EXPR_RETURN ELF emit: evaluate the operand, and on Windows copy a
 * >=16-byte result into the hidden dest saved from rcx, then jmp
 * tail_join. Completes mega EXIT that tipU/return_sret huge frames
 * smash under Soft Cap DIG (Win let final_expr → emit_return).
 *
 * The sret snapshot is taken before the operand emit. A later helper
 * can reuse the same frame and overwrite the live sret cells.
 * VAR and FIELD use the lvalue address; other operands use the address
 * emit_expr leaves in rax. The copy helper is the return_sret authority
 * already linked from return_sret.o. A copy result of 1 means the
 * helper declined the size or home and is not an emit failure.
 *
 * @param arena ASTArena*
 * @param elf_ctx ElfCodegenCtx*
 * @param expr_ref EXPR_RETURN (kind 41)
 * @param ctx AsmFuncCtx*
 * @param ta 0 x86_64 / 1 arm64
 * @return 0 ok; -1 encoder/null/missing tail_join
 * PLATFORM: WINDOWS host-cc Soft Cap; SHARED EXIT contract.
 */
int32_t pipeline_asm_emit_return_elf_impl(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx, int32_t ta) {
  void *ly;
  int32_t ret_op;
  int32_t rc;
  int32_t tj_len;
  uint8_t tj_lbl[256];
  int32_t ti;
  int32_t sret_act;
  int32_t sret_home;
  int32_t sret_sz;
  int32_t win_sret;
  int32_t opk;
  int32_t forced;

  if (!arena || !elf_ctx || !ctx || expr_ref <= 0) {
    return -1;
  }
  ly = pipeline_asm_ctx_layout(ctx);
  ret_op = pipeline_expr_unary_operand_ref_at(arena, expr_ref);
  sret_act = 0;
  sret_home = -1;
  sret_sz = 0;
  win_sret = 0;
  forced = 0;
  if (ta == 0) {
    sret_act = pipeline_asm_emit_ctx_sret_active_get();
    sret_home = pipeline_asm_emit_ctx_sret_home_off_get();
    sret_sz = pipeline_asm_emit_ctx_sret_ret_sz_get();
    if (sret_act != 0 && sret_home > 0 && sret_sz >= 16 && link_abi_host_is_windows() != 0) {
      win_sret = 1;
    }
  }
  if (ret_op != 0) {
    if (win_sret != 0) {
      opk = pipeline_expr_kind_ord_at(arena, ret_op);
      if (opk == RET_OP_VAR || opk == RET_OP_FIELD) {
        rc = pipeline_asm_emit_lvalue_eff_addr_elf_c(arena, elf_ctx, ret_op, ctx, ta);
        if (rc == 0) {
          rc = pipeline_w1521_rs_copy_x86(elf_ctx, sret_home, sret_sz);
          if (rc < 0) {
            return -1;
          }
          forced = 1;
        }
      }
    }
    if (forced == 0) {
      rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, ret_op, ctx, ta);
      if (rc != 0) {
        return -1;
      }
      /* emit_expr of a large aggregate leaves the source address in rax.
       * Copy that value into the caller buffer before rax is reused. */
      if (win_sret != 0) {
        rc = pipeline_w1521_rs_copy_x86(elf_ctx, sret_home, sret_sz);
        if (rc < 0) {
          return -1;
        }
      }
    }
  }
  rc = glue_index_scratch_spills_cleanup_all_elf_c(elf_ctx, ta);
  if (rc != 0) {
    return -1;
  }
  rc = glue_async_cps_emit_phase_reset(elf_ctx, ta);
  if (rc != 0) {
    return -1;
  }
  if (!ly) {
    return -1;
  }
  /* AsmFuncCtxLayout: tail_join name at 1392, length i32 at 1520. */
  tj_len = pipe_load_i32_le(ly, 1520);
  if (tj_len <= 0) {
    return -1;
  }
  ti = 0;
  while (ti < tj_len && ti < 128) {
    tj_lbl[ti] = ((const uint8_t *)ly)[1392 + ti];
    ti = ti + 1;
  }
  return backend_enc_jmp_arch(elf_ctx, tj_lbl, tj_len, ta);
}
