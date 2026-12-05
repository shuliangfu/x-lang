/*
 * Host-gcc twin of pipeline_asm_emit_block_if_stmt_elf (wave129 / runtime_pipeline_abi.x).
 * UNIQUE (s340): s295 G.7 --redefine-sym of pipeline_asm_emit_expr_elf_c inside
 * pabi_weak.o rewrote same-TU call sites in pipeline_asm_emit_block_if_stmt_elf
 * onto pipeline_asm_emit_expr_elf_c__s295_loser_* which returns -1 → CG002 on any
 * if-stmt (bare if / check_stats_add_file). This twin calls the winner short name
 * pipeline_asm_emit_expr_elf_c. Do not unwind s295 G.7.
 * Body ≡ current .x (then-first + jz / else / done + Slice11 diverged + live merge).
 * Build: gcc -c -O2 → build_asm/selfhost_pabi/block_if_stmt_hostcc.o
 * PLATFORM: MACOS Darwin LINK_WINNERS first-wins; LINUX/WIN not wired this knife.
 */
#include <stdint.h>
#include <string.h>

extern void glue_asm_ctx_set_scope_block(void *ctx, int32_t block_ref);
extern int32_t ast_pipeline_block_if_cond_ref(void *arena, int32_t cur_block, int32_t if_idx);
extern int32_t ast_pipeline_block_if_then_body_ref(void *arena, int32_t cur_block, int32_t if_idx);
extern int32_t ast_pipeline_block_if_else_body_ref(void *arena, int32_t cur_block, int32_t if_idx);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t pipeline_asm_emit_next_label_c(void *ctx, uint8_t *buf, int32_t buf_size);
extern int32_t glue_enc_jz_after_bool_in_eax(void *elf_ctx, uint8_t *label, int32_t label_len,
                                            int32_t ta);
extern void backend_ensure_block_local_slots(void *ctx, void *arena, int32_t block_ref);
extern void pipeline_asm_fill_block_locals_tree(void *ctx, void *arena, int32_t block_ref);
extern int32_t pipeline_asm_emit_block_body_sync_elf(void *arena, void *elf_ctx, int32_t block_ref,
                                                    void *ctx, int32_t ta);
extern void glue_block_fill_live_end_for_merge(void *arena, void *ctx, int32_t block_ref,
                                              uint8_t *live_out);
extern int32_t glue_block_stmt_order_has_return(void *arena, int32_t block_ref);
extern int32_t glue_asm_block_diverged_get(void);
extern void glue_asm_block_diverged_set(int32_t v);
extern int32_t backend_enc_jmp_arch(void *elf_ctx, uint8_t *label, int32_t label_len, int32_t ta);
extern int32_t backend_enc_label_arch(void *elf_ctx, uint8_t *name, int32_t name_len, int32_t is_global,
                                     int32_t ta);
extern void glue_live_fwd_copy_from_snap_before_if(uint8_t *dst);
extern void glue_asm_cache_invalidate_at_cfg_merge_selective(void *arena, void *ctx, int32_t then_ref,
                                                            int32_t else_ref);
extern void glue_asm_if_phi_invalidate_both_branch_defs(void *arena, void *ctx, int32_t then_ref,
                                                       int32_t else_ref);
extern void glue_asm_if_merge_live_union_from_ends(void *arena, void *ctx, uint8_t *then_live,
                                                  uint8_t *else_live);

int32_t pipeline_asm_emit_block_if_stmt_elf(void *arena, void *elf_ctx, int32_t cur_block,
                                            int32_t if_idx, void *ctx, int32_t ta, int32_t stmt_i) {
  int32_t cond_if = 0;
  int32_t then_ref = 0;
  int32_t else_ref = 0;
  uint8_t else_lbl[256];
  uint8_t done_lbl[256];
  int32_t else_len = 0;
  int32_t done_len = 0;
  uint8_t then_live[136];
  uint8_t else_live[136];
  int32_t rc = 0;
  int32_t has_ret = 0;
  int32_t then_div = 0;
  int32_t else_div = 0;
  (void)stmt_i;
  memset(else_lbl, 0, sizeof(else_lbl));
  memset(done_lbl, 0, sizeof(done_lbl));
  memset(then_live, 0, sizeof(then_live));
  memset(else_live, 0, sizeof(else_live));
  if (arena == 0 || elf_ctx == 0 || ctx == 0 || cur_block <= 0) {
    return -1;
  }
  glue_asm_ctx_set_scope_block(ctx, cur_block);
  cond_if = ast_pipeline_block_if_cond_ref(arena, cur_block, if_idx);
  then_ref = ast_pipeline_block_if_then_body_ref(arena, cur_block, if_idx);
  else_ref = ast_pipeline_block_if_else_body_ref(arena, cur_block, if_idx);
  if (cond_if == 0 || then_ref == 0) {
    return -1;
  }
  rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, cond_if, ctx, ta);
  if (rc != 0) {
    return -1;
  }
  else_len = pipeline_asm_emit_next_label_c(ctx, else_lbl, 64);
  done_len = pipeline_asm_emit_next_label_c(ctx, done_lbl, 64);
  if (else_len <= 0 || done_len <= 0) {
    return -1;
  }
  if (else_ref != 0) {
    rc = glue_enc_jz_after_bool_in_eax(elf_ctx, else_lbl, else_len, ta);
  } else {
    rc = glue_enc_jz_after_bool_in_eax(elf_ctx, done_lbl, done_len, ta);
  }
  if (rc != 0) {
    return -1;
  }
  backend_ensure_block_local_slots(ctx, arena, then_ref);
  pipeline_asm_fill_block_locals_tree(ctx, arena, then_ref);
  glue_asm_ctx_set_scope_block(ctx, then_ref);
  rc = pipeline_asm_emit_block_body_sync_elf(arena, elf_ctx, then_ref, ctx, ta);
  if (rc != 0) {
    return -1;
  }
  glue_block_fill_live_end_for_merge(arena, ctx, then_ref, then_live);
  has_ret = glue_block_stmt_order_has_return(arena, then_ref);
  then_div = glue_asm_block_diverged_get();
  if (has_ret == 0 && then_div == 0) {
    rc = backend_enc_jmp_arch(elf_ctx, done_lbl, done_len, ta);
    if (rc != 0) {
      return -1;
    }
  }
  if (else_ref != 0) {
    glue_asm_block_diverged_set(0);
    rc = backend_enc_label_arch(elf_ctx, else_lbl, else_len, 0, ta);
    if (rc != 0) {
      return -1;
    }
    backend_ensure_block_local_slots(ctx, arena, else_ref);
    pipeline_asm_fill_block_locals_tree(ctx, arena, else_ref);
    glue_asm_ctx_set_scope_block(ctx, else_ref);
    rc = pipeline_asm_emit_block_body_sync_elf(arena, elf_ctx, else_ref, ctx, ta);
    if (rc != 0) {
      return -1;
    }
    glue_block_fill_live_end_for_merge(arena, ctx, else_ref, else_live);
    else_div = glue_asm_block_diverged_get();
  } else {
    glue_live_fwd_copy_from_snap_before_if(else_live);
  }
  rc = backend_enc_label_arch(elf_ctx, done_lbl, done_len, 0, ta);
  if (rc != 0) {
    return -1;
  }
  if (else_ref != 0) {
    if (then_div != 0 && else_div != 0) {
      glue_asm_block_diverged_set(1);
    } else {
      glue_asm_block_diverged_set(0);
    }
  } else {
    glue_asm_block_diverged_set(0);
  }
  glue_asm_cache_invalidate_at_cfg_merge_selective(arena, ctx, then_ref, else_ref);
  glue_asm_if_phi_invalidate_both_branch_defs(arena, ctx, then_ref, else_ref);
  glue_asm_if_merge_live_union_from_ends(arena, ctx, then_live, else_live);
  glue_asm_ctx_set_scope_block(ctx, cur_block);
  return 0;
}
