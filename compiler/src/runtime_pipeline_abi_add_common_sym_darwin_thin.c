/*
 * s416: Darwin tip pipeline_elf_ctx_add_common_sym.
 * Authority: compiler/src/runtime_pipeline_abi_elf_ctx_thin.x
 * pipeline_elf_ctx_add_common_sym, and the Darwin soft body
 * compiler/src/runtime_pipeline_abi_add_common_sym_soft.x.
 * The linked definition is the phase1 hollow mov w0, #0; ret.
 * glue_asm_emit_array_lit_durable_ptr_rax_elf_c treats that 0 as
 * success, then emits a reloc to Lxlang_al_0. The symbol is never
 * added, so ld reports undefined _Lxlang_al_0.
 * This twin calls the real pipeline_elf_ctx_add_sym (size stored as
 * the symbol offset, which the Mach-O writer uses as n_value) and
 * then stores shndx 65522 (SHN_COMMON). The writer already accepts
 * that shndx when the is_common sidecar misses.
 * Do not edit the .x. Do not retwin s415. Do not host-cc the writer.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern void pipe_elf_common_sidecar_reset(void *ctx);
extern int32_t pipeline_elf_ctx_add_sym(void *ctx, void *name, int32_t name_len, int32_t offset);
extern int32_t pipe_elf_off_num_syms(void);
extern int32_t pipe_load_i32_le(void *base, int32_t off);
extern int32_t pipe_elf_table_cap(void);
extern uint8_t *pipe_elf_sym_at(void *ctx, int32_t index);
extern int32_t pipe_elf_sym_off_shndx(void);
extern void pipe_store_i32_le(void *base, int32_t off, int32_t value);

/*
 * Record one SHN_COMMON symbol.
 * sym_align is part of the ABI. The Mach-O writer reads align from a
 * private sidecar and uses 8 when that sidecar is 0, so this twin does
 * not invent a second align table.
 * PLATFORM: MACOS|DARWIN.
 */
int32_t pipeline_elf_ctx_add_common_sym(void *ctx, void *name, int32_t name_len,
                                       int32_t sym_size, int32_t sym_align) {
    int32_t al = 0;
    int32_t nsyms = 0;
    int32_t si = 0;
    uint8_t *se = 0;
    if (ctx == 0 || name == 0 || name_len <= 0 || sym_size <= 0) {
        return -1;
    }
    al = sym_align;
    if (al <= 0) {
        al = 8;
    }
    (void)al;
    pipe_elf_common_sidecar_reset(ctx);
    if (pipeline_elf_ctx_add_sym(ctx, name, name_len, sym_size) != 0) {
        return -1;
    }
    nsyms = pipe_load_i32_le(ctx, pipe_elf_off_num_syms());
    si = nsyms - 1;
    if (si < 0 || si >= pipe_elf_table_cap()) {
        return -1;
    }
    se = pipe_elf_sym_at(ctx, si);
    if (se == 0) {
        return -1;
    }
    /* SHN_COMMON. Mach-O writer emits N_UNDF|N_EXT with n_value = size. */
    pipe_store_i32_le(se, pipe_elf_sym_off_shndx(), 65522);
    return 0;
}
