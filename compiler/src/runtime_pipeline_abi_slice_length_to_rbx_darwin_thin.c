/*
 * s412: Darwin tip glue_emit_slice_length_to_rbx_elf_c.
 * Authority: compiler/src/runtime_pipeline_abi_slice_length_to_rbx_thin.x
 * The short name is absent. The linked body is only
 * glue_emit_slice_length_to_rbx_elf_c__demoted, so a slice index
 * cannot load its length into rbx. s[4] then loads past the end.
 * This twin is that thin body. VAR locals use the slot length.
 * FIELD (44) keeps the fat home and loads length at +8.
 * A TYPE_SLICE rvalue on ARM64 (ta == 1) leaves the length in rbx
 * and only pops the saved index. Do not edit the .x.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_var_name_len(void *arena, int32_t expr_ref);
extern void pipeline_expr_var_name_into(void *arena, int32_t expr_ref, uint8_t *buf);
extern int32_t asm_ctx_local_find_offset_scoped(void *ctx, void *arena, uint8_t *name, int32_t len);
extern int32_t asm_ctx_local_find_offset(void *ctx, uint8_t *name, int32_t len);
extern int32_t glue_local_var_slot_needs_ptr_load_elf_c(void *arena, int32_t base_ref, int32_t off,
                                                       void *ctx);
extern int32_t glue_slice_dual_gp_length_off_c(int32_t off, int32_t ta);
extern int32_t backend_enc_push_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_load_rbp_to_rax_arch(void *elf_ctx, int32_t off, int32_t ta);
extern int32_t backend_enc_load_rbp_to_rbx_arch(void *elf_ctx, int32_t off, int32_t ta);
extern int32_t backend_enc_add_imm_to_rax_arch(void *elf_ctx, int32_t imm, int32_t ta);
extern int32_t backend_enc_load_64_from_rax_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_mov_arg_reg_to_rax_arch(void *elf_ctx, int32_t arg_reg, int32_t ta);
extern int32_t pipeline_asm_emit_lvalue_eff_addr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref,
                                                      void *ctx, int32_t ta);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                           int32_t ta);
extern int32_t pipeline_expr_resolved_type_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t ty_ref);
extern int32_t pipeline_asm_call_struct16_ret_needs_rax_deref_c(void *arena, int32_t expr_ref);

int32_t glue_emit_slice_length_to_rbx_elf_c(void *arena, void *elf_ctx, void *ctx, int32_t ta,
                                           int32_t base_ref) {
    int32_t base_ko;
    uint8_t vname[256];
    int32_t vlen;
    int32_t off;
    int32_t bty;
    int32_t btk;
    int32_t needs_ptr;
    int32_t len_off;
    int32_t nd;
    int32_t rc;

    base_ko = pipeline_expr_kind_ord_at(arena, base_ref);
    if (base_ko == 3) {
        vlen = pipeline_expr_var_name_len(arena, base_ref);
        if (vlen <= 0 || vlen > 255) {
            return -1;
        }
        pipeline_expr_var_name_into(arena, base_ref, vname);
        off = asm_ctx_local_find_offset_scoped(ctx, arena, vname, vlen);
        if (off < 0) {
            off = asm_ctx_local_find_offset(ctx, vname, vlen);
        }
        if (off < 0) {
            return -1;
        }
        needs_ptr = glue_local_var_slot_needs_ptr_load_elf_c(arena, base_ref, off, ctx);
        if (needs_ptr != 0) {
            rc = backend_enc_push_rax_arch(elf_ctx, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_load_rbp_to_rax_arch(elf_ctx, off, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_add_imm_to_rax_arch(elf_ctx, 8, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_load_64_from_rax_arch(elf_ctx, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_pop_rax_arch(elf_ctx, ta);
            if (rc != 0) {
                return -1;
            }
            return 0;
        }
        len_off = glue_slice_dual_gp_length_off_c(off, ta);
        return backend_enc_load_rbp_to_rbx_arch(elf_ctx, len_off, ta);
    }
    if (base_ko == 44) {
        rc = backend_enc_push_rax_arch(elf_ctx, ta);
        if (rc != 0) {
            return -1;
        }
        rc = pipeline_asm_emit_lvalue_eff_addr_elf_c(arena, elf_ctx, base_ref, ctx, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_add_imm_to_rax_arch(elf_ctx, 8, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_load_64_from_rax_arch(elf_ctx, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_pop_rax_arch(elf_ctx, ta);
        if (rc != 0) {
            return -1;
        }
        return 0;
    }
    rc = backend_enc_push_rax_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, base_ref, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    bty = pipeline_expr_resolved_type_ref(arena, base_ref);
    btk = 0;
    if (bty > 0) {
        btk = pipeline_type_kind_ord_at(arena, bty);
    }
    if (bty > 0 && btk == 11) {
        nd = 0;
        if (base_ko == 48) {
            nd = pipeline_asm_call_struct16_ret_needs_rax_deref_c(arena, base_ref);
        }
        if (nd == 0) {
            if (ta == 1) {
                rc = backend_enc_pop_rax_arch(elf_ctx, ta);
                if (rc != 0) {
                    return -1;
                }
                return 0;
            }
            rc = backend_enc_mov_arg_reg_to_rax_arch(elf_ctx, 2, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta);
            if (rc != 0) {
                return -1;
            }
            rc = backend_enc_pop_rax_arch(elf_ctx, ta);
            if (rc != 0) {
                return -1;
            }
            return 0;
        }
    }
    rc = backend_enc_add_imm_to_rax_arch(elf_ctx, 8, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_load_64_from_rax_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_pop_rax_arch(elf_ctx, ta);
    if (rc != 0) {
        return -1;
    }
    return 0;
}
