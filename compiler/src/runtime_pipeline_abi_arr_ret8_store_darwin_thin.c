/*
 * s417: Darwin 8-byte TYPE_ARRAY call/method return.
 * s418: the same twin also stores a 16-byte return. The callee
 * loads the two qwords into x0 and x1. The old body kept only
 * x0 and ldrsw'd it, so return [1, 2, 3, 4] printed OTHER.
 * nbytes == 16 stores x0 at the slot and x1 at slot+8.
 * Do not retwin the 8-byte path. Does not claim three-end L4.
 * The linked glue_struct_lit_store_fixed_array_field_elf_c lives in
 * build_asm/selfhost_pabi/fa_array_lit_a64.o (frame 0x5d0). Its
 * CALL/METHOD arm always spills x0 and then ldrsw's it as E*.
 * pipeline_asm_emit_return_elf_impl already loads an 8-byte array
 * literal into x0 (same value ABI as a local array return). make()
 * of return [1, 2] therefore puts 1 and 2 in x0, and main's ldrsw
 * reads that bit pattern as a pointer, so xs[0] prints OTHER.
 * This twin is only that decision. n*esz is 8 or 16, CALL or METHOD,
 * sret_direct == 0, foff == 0, ta == 1 (ARM64): emit the call, then
 * store the payload at the frame slot. Every other shape calls
 * the renamed fa_array_lit body. INDEX and DEREF stay on that body
 * (they still leave a pointer). Do not edit the .x. Do not retwin
 * s416. Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t glue_struct_lit_store_fixed_array_field_elf_c_s417_keep(
    void *arena, void *elf_ctx, int32_t init_ref, void *ctx, int32_t ta,
    int32_t sret_direct, int32_t base_off, int32_t foff, int32_t fty);
extern int32_t glue_peel_as_array_slice_ascription_c(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_type_array_size_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_elem_ref_at(void *arena, int32_t type_ref);
extern int32_t glue_array_lit_force_esz_from_elem_type_c(void *arena, int32_t elem);
extern int32_t glue_struct_field_frame_mag_c(int32_t base_off, int32_t foff, int32_t ta);
extern int32_t pipeline_asm_emit_expr_elf_c(void *arena, void *elf_ctx, int32_t expr_ref,
                                           void *ctx, int32_t ta);
extern int32_t backend_enc_store_rax_to_rbp_arch(void *elf_ctx, int32_t off, int32_t ta);
extern int32_t backend_enc_mov_rbx_to_rax_arch(void *elf_ctx, int32_t ta);

int32_t glue_struct_lit_store_fixed_array_field_elf_c(
    void *arena, void *elf_ctx, int32_t init_ref, void *ctx, int32_t ta,
    int32_t sret_direct, int32_t base_off, int32_t foff, int32_t fty) {
    int32_t src = 0;
    int32_t iko = 0;
    int32_t n_arr = 0;
    int32_t elem = 0;
    int32_t esz = 0;
    int32_t nbytes = 0;
    int32_t field_mag = 0;
    int32_t rc = 0;
    if (ta != 1 || sret_direct != 0 || foff != 0 || base_off < 0
        || arena == 0 || elf_ctx == 0 || ctx == 0 || init_ref <= 0 || fty <= 0) {
        return glue_struct_lit_store_fixed_array_field_elf_c_s417_keep(
            arena, elf_ctx, init_ref, ctx, ta, sret_direct, base_off, foff, fty);
    }
    src = glue_peel_as_array_slice_ascription_c(arena, init_ref);
    if (src <= 0) {
        src = init_ref;
    }
    iko = pipeline_expr_kind_ord_at(arena, src);
    /* CALL=48, METHOD=49. INDEX=47 and DEREF=52 still leave a pointer. */
    if (iko != 48 && iko != 49) {
        return glue_struct_lit_store_fixed_array_field_elf_c_s417_keep(
            arena, elf_ctx, init_ref, ctx, ta, sret_direct, base_off, foff, fty);
    }
    n_arr = pipeline_type_array_size_at(arena, fty);
    elem = pipeline_type_elem_ref_at(arena, fty);
    esz = glue_array_lit_force_esz_from_elem_type_c(arena, elem);
    if (n_arr <= 0 || n_arr > 16 || esz <= 0 || esz > 16) {
        return glue_struct_lit_store_fixed_array_field_elf_c_s417_keep(
            arena, elf_ctx, init_ref, ctx, ta, sret_direct, base_off, foff, fty);
    }
    nbytes = n_arr * esz;
    if (nbytes != 8 && nbytes != 16) {
        return glue_struct_lit_store_fixed_array_field_elf_c_s417_keep(
            arena, elf_ctx, init_ref, ctx, ta, sret_direct, base_off, foff, fty);
    }
    field_mag = glue_struct_field_frame_mag_c(base_off, foff, ta);
    if (field_mag < 0) {
        return glue_struct_lit_store_fixed_array_field_elf_c_s417_keep(
            arena, elf_ctx, init_ref, ctx, ta, sret_direct, base_off, foff, fty);
    }
    rc = pipeline_asm_emit_expr_elf_c(arena, elf_ctx, src, ctx, ta);
    if (rc != 0) {
        return -1;
    }
    rc = backend_enc_store_rax_to_rbp_arch(elf_ctx, field_mag, ta);
    if (rc != 0) {
        return -1;
    }
    /* 16-byte aggregate: x1 holds bytes [8, 16). STR X0 does not clobber x1. */
    if (nbytes == 16) {
        rc = backend_enc_mov_rbx_to_rax_arch(elf_ctx, ta);
        if (rc != 0) {
            return -1;
        }
        rc = backend_enc_store_rax_to_rbp_arch(elf_ctx, field_mag + 8, ta);
        if (rc != 0) {
            return -1;
        }
    }
    return 0;
}
