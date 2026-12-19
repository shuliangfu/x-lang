/*
 * s400: Darwin tip arch_arm64_enc_enc_store_rax_to_rbx_offset.
 * Authority: compiler/src/asm/backend_enc_dispatch_thin.x
 * arch_arm64_enc_enc_store_rax_to_rbx_offset.
 * store_size 4 must set imm12 = off>>2 and the STR W word 0xB9000000.
 * The linked body keeps the initial STR X word 0xF9000000 and the raw
 * byte offset, so ai*4 (0, 4, 8, 12) is encoded as str x0 at
 * 0, 0x20, 0x40, 0x60. xs[2] then loads the pad and prints NO.
 * This twin keeps those two stores. Do not edit the .x.
 * Do not re-fold s395-s399. base_bits 32 is x1, matching the .x.
 * Does not claim three-end L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS.
 */
#include <stdint.h>

extern int32_t arm64_enc_add_rd_rn_imm_chunks(void *elf_ctx, int32_t rd, int32_t rn, int32_t imm);
extern int32_t backend_enc_append_u32_le_c(void *elf_ctx, uint32_t word);

int32_t arch_arm64_enc_enc_store_rax_to_rbx_offset(void *elf_ctx, int32_t offset, int32_t store_size) {
    int32_t off;
    int32_t base_bits;
    int32_t residue;
    int32_t addend;
    int32_t src_reg;
    uint32_t u;
    int32_t imm_lo;
    int32_t imm_hi;
    int32_t imm12;
    uint32_t base;

    off = offset;
    /* 32 is x1 in bits 9:5. 608 is x19. 512 is x16. */
    base_bits = 32;
    if (off < 0) {
        off = 0;
    }
    if (store_size >= 16) {
        base_bits = 608;
    }
    if (off > 4095) {
        residue = off & 4095;
        addend = off - residue;
        src_reg = 1;
        if (store_size >= 16) {
            src_reg = 19;
        }
        if (arm64_enc_add_rd_rn_imm_chunks(elf_ctx, 16, src_reg, addend) != 0) {
            return -1;
        }
        off = residue;
        base_bits = 512;
    }
    u = (uint32_t)off;
    imm_lo = (int32_t)(u >> 3);
    imm_hi = (int32_t)((u + 8u) >> 3);
    imm12 = off;
    base = 0xF9000000u;
    if (store_size >= 16) {
        if (imm_lo > 4095 || imm_hi > 4095) {
            return -1;
        }
        if (backend_enc_append_u32_le_c(elf_ctx, 0xF9000000u | ((uint32_t)imm_lo * 1024u) | (uint32_t)base_bits) != 0) {
            return -1;
        }
        return backend_enc_append_u32_le_c(elf_ctx, 0xF9000000u | ((uint32_t)imm_hi * 1024u) | (uint32_t)base_bits | 1u);
    }
    if (store_size == 1) {
        if (imm12 > 4095) {
            return -1;
        }
        base = 0x39000000u;
    }
    if (store_size == 2) {
        imm12 = (int32_t)(u >> 1);
        if (imm12 > 4095) {
            return -1;
        }
        base = 0x79000000u;
    }
    if (store_size == 4) {
        imm12 = (int32_t)(u >> 2);
        if (imm12 > 4095) {
            return -1;
        }
        base = 0xB9000000u;
    }
    if (store_size != 1) {
        if (store_size != 2) {
            if (store_size != 4) {
                if ((off & 7) != 0) {
                    if ((off & 3) != 0) {
                        return -1;
                    }
                    imm12 = (int32_t)(u >> 2);
                    if (imm12 > 4095) {
                        return -1;
                    }
                    if (backend_enc_append_u32_le_c(elf_ctx, 0xB9000000u | ((uint32_t)imm12 * 1024u) | (uint32_t)base_bits) != 0) {
                        return -1;
                    }
                    /* lsr x0, x0, #32 */
                    if (backend_enc_append_u32_le_c(elf_ctx, 0xD360FC00u) != 0) {
                        return -1;
                    }
                    imm12 = (int32_t)((u + 4u) >> 2);
                    if (imm12 > 4095) {
                        return -1;
                    }
                    return backend_enc_append_u32_le_c(elf_ctx, 0xB9000000u | ((uint32_t)imm12 * 1024u) | (uint32_t)base_bits);
                }
                imm12 = (int32_t)(u >> 3);
                if (imm12 > 4095) {
                    return -1;
                }
                base = 0xF9000000u;
            }
        }
    }
    return backend_enc_append_u32_le_c(elf_ctx, base | ((uint32_t)imm12 * 1024u) | (uint32_t)base_bits);
}
