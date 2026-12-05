/* s342: Darwin product g02f_load_ptr_at / g02f_store_ptr_at drop the
 * multi-byte LE reconstruct. Authority backend_try_inline_dispatch.x
 * (shift/or load; mask/shift store). Product load is a single ldrb +
 * return (~136B vs historic ~0x2F0); product store writes the same
 * low byte to all 8 slots (a=a>>8 dropped).
 * Proof: asm -c fmt_check_cmd_thin.x SEGV at
 * pipeline_module_func_body_ref_at+60 with m=0x10 (low byte of a valid
 * Darwin heap module ptr). Path: try_inline_struct_lit_return_call_to_slot_elf
 * → glue_call_lookup_callee_mod_fi_arena (g02f_load_ptr_at(ctx,16) then
 * store/load through cm_slot) → glue_fold_func_returns_param_struct_lit
 * → glue_fold_func_return_operand_ref_module → body_ref_at.
 * Host-cc first-wins both faces (round-trip needs both). Do not
 * wholesale-fold glue_fold_func_return_operand_ref_module /
 * glue_block_body_emit_let_init / body_sync / mega / glue_tail.
 * Do not fold try_c=2 / diag_snap_load_usize / STALE LEAF. Does not
 * claim 跑通 / check green / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

void *g02f_load_ptr_at(uint8_t *p, int32_t off) {
  uint8_t *q;
  uint64_t bits;
  if (!p)
    return 0;
  q = p + (int64_t)off;
  bits = (uint64_t)q[0]
       | ((uint64_t)q[1] << 8)
       | ((uint64_t)q[2] << 16)
       | ((uint64_t)q[3] << 24)
       | ((uint64_t)q[4] << 32)
       | ((uint64_t)q[5] << 40)
       | ((uint64_t)q[6] << 48)
       | ((uint64_t)q[7] << 56);
  return (void *)(uintptr_t)bits;
}

void g02f_store_ptr_at(uint8_t *p, int32_t off, void *val) {
  uint8_t *q;
  uint64_t a;
  if (!p)
    return;
  q = p + (int64_t)off;
  a = (uint64_t)(uintptr_t)val;
  q[0] = (uint8_t)(a & 255u); a >>= 8;
  q[1] = (uint8_t)(a & 255u); a >>= 8;
  q[2] = (uint8_t)(a & 255u); a >>= 8;
  q[3] = (uint8_t)(a & 255u); a >>= 8;
  q[4] = (uint8_t)(a & 255u); a >>= 8;
  q[5] = (uint8_t)(a & 255u); a >>= 8;
  q[6] = (uint8_t)(a & 255u); a >>= 8;
  q[7] = (uint8_t)(a & 255u);
}

#endif /* __APPLE__ */
