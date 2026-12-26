// Copyright (C) 2026 ShuLiangfu <admin@shuliangfu.com>
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// See implementation.
// See implementation.
//   seeds/simd_enc.from_x.c (-DXLANG_SIMD_ENC_FROM_X) ld -r → src/asm/simd_enc.o
// See implementation.
// See implementation.
// See implementation.
//
// See implementation.
// See implementation.
// See implementation.
// simd_enc_x_doc_anchor: see function docblock below.

/** Exported function `simd_enc_x_doc_anchor`.
 * Implements `simd_enc_x_doc_anchor`.
 * @return i32
 */
#[no_mangle]
export function simd_enc_x_doc_anchor(): i32 {
  return 0;
}

// simd_arm64_ins_v1_from_v0_s: see function docblock below.

/** Exported function `simd_arm64_ins_v1_from_v0_s`.
 * Implements `simd_arm64_ins_v1_from_v0_s`.
 * @param dst_lane i32
 * @param src_lane i32
 * @return u32
 */
#[no_mangle]
export function simd_arm64_ins_v1_from_v0_s(dst_lane: i32, src_lane: i32): u32 {
  // Encoding: 0x6E040000 | ((dst_lane&3)<<19) | ((src_lane&3)<<13) | 0x401
  // 1845755904 is 0x6E040000 (INS.s). 1846018048 is 0x6E080000 (INS.d):
  // that base collapses a dword permute into a duplicated mov.d lane swap.
  // PLATFORM: SHARED — AArch64 Advanced SIMD element insert.
  let d: i32 = dst_lane & 3;
  let s: i32 = src_lane & 3;
  let enc: i32 = 1845755904 | (d << 19) | (s << 13) | 1025;
  return enc;
}

// simd_arm64_rbp_lea_off_128half: see function docblock below.

/**
 * ARM64 128-bit half-frame offset for ld1/st1 {v.4s}.
 * @param slot i32 — lane0 home (ARM64 vector let-init low-end = base_off)
 * @param half i32 — 0 = lanes 0..3, 1 = lanes 4..7
 * @param esz i32 — lane bytes (4 for i32/f32)
 * @return i32 — lea_rbp offset of that 16B half; unchanged if slot/half/esz invalid
 * PLATFORM: MACOS|ARM64 — product home is low-end (lane0 at slot, INDEX
 *   [base+lane*esz]). half1 = slot+16. Historic slot-16 assumed high-end
 *   home; lea_rbp clamps negative to 0 so half1 loaded [x29] (r8[4] leftover).
 * G.7: same +16 direction as x86 `ds+16` address space / C-order lanes.
 */
#[no_mangle]
export function simd_arm64_rbp_lea_off_128half(slot: i32, half: i32, esz: i32): i32 {
  if (slot < 0) { return slot; }
  if (esz <= 0) { return slot; }
  if (half < 0) { return slot; }
  return slot + half * 4 * esz;
}

// simd_append_disp32: see function docblock below.

/** Exported function `simd_append_disp32`.
 * Implements `simd_append_disp32`.
 * @param elf *u8
 * @param disp i32
 * @return i32
 */
#[no_mangle]
export function simd_append_disp32(elf: *u8, disp: i32): i32 {
  let r: i32 = 0;
  unsafe { r = simd_append_u32_le(elf, disp as u32); }
  return r;
}

// See implementation.

export extern "C" function pipeline_elf_ctx_append_bytes(ctx: *u8, ptr: *u8, n: i32): i32;

/** Exported function `simd_append`.
 * Implements `simd_append`.
 * @param elf *u8
 * @param bytes *u8
 * @param n i32
 * @return i32
 */
#[no_mangle]
export function simd_append(elf: *u8, bytes: *u8, n: i32): i32 {
  if (elf == 0) { return 0 - 1; }
  if (bytes == 0) { return 0 - 1; }
  if (n <= 0) { return 0 - 1; }
  let r: i32 = 0;
  unsafe { r = pipeline_elf_ctx_append_bytes(elf, bytes, n); }
  return r;
}

/** Exported function `simd_append_u32_le`.
 * Implements `simd_append_u32_le`.
 * @param elf *u8
 * @param word u32
 * @return i32
 */
#[no_mangle]
export function simd_append_u32_le(elf: *u8, word: u32): i32 {
  let b0: u8 = (word & 255) as u8;
  let b1: u8 = ((word / 256) & 255) as u8;
  let b2: u8 = ((word / 65536) & 255) as u8;
  let b3: u8 = ((word / 16777216) & 255) as u8;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  return r;
}

// simd_x86_addps_xmm0_xmm1: see function docblock below.

/** Exported function `simd_x86_addps_xmm0_xmm1`.
 * Implements `simd_x86_addps_xmm0_xmm1`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_addps_xmm0_xmm1(elf: *u8): i32 {
  let b0: u8 = 15;
  let b1: u8 = 88;
  let b2: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_mulps_xmm0_xmm1`.
 * Implements `simd_x86_mulps_xmm0_xmm1`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_mulps_xmm0_xmm1(elf: *u8): i32 {
  let b0: u8 = 15;
  let b1: u8 = 89;
  let b2: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_subps_xmm0_xmm1`.
 * SSE subps xmm0, xmm1 — lane-wise f32 subtract (0F 5C C1).
 * @param elf *u8 — ELF codegen ctx
 * @return i32 — 0 on success, -1 on append failure
 * PLATFORM: LINUX+MACOS x86_64 SSE.
 */
#[no_mangle]
export function simd_x86_subps_xmm0_xmm1(elf: *u8): i32 {
  let b0: u8 = 15;
  let b1: u8 = 92;
  let b2: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_paddd_xmm0_xmm1`.
 * Implements `simd_x86_paddd_xmm0_xmm1`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_paddd_xmm0_xmm1(elf: *u8): i32 {
  let b0: u8 = 102;
  let b1: u8 = 15;
  let b2: u8 = 254;
  let b3: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_psubd_xmm0_xmm1`.
 * Implements `simd_x86_psubd_xmm0_xmm1`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_psubd_xmm0_xmm1(elf: *u8): i32 {
  let b0: u8 = 102;
  let b1: u8 = 15;
  let b2: u8 = 250;
  let b3: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_pmulld_xmm0_xmm1`.
 * Implements `simd_x86_pmulld_xmm0_xmm1`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_pmulld_xmm0_xmm1(elf: *u8): i32 {
  let b0: u8 = 102;
  let b1: u8 = 15;
  let b2: u8 = 56;
  let b3: u8 = 64;
  let b4: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_vaddps_ymm0_ymm1`.
 * AVX vaddps ymm0, ymm1, ymm0 — 8-wide lane-wise f32 add.
 * @param elf *u8 — ELF codegen ctx
 * @return i32 — 0 on success, -1 on append failure
 * PLATFORM: LINUX+MACOS x86_64 AVX (256-bit).
 */
#[no_mangle]
export function simd_x86_vaddps_ymm0_ymm1(elf: *u8): i32 {
  let b0: u8 = 197;
  let b1: u8 = 252;
  let b2: u8 = 88;
  let b3: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_vmulps_ymm0_ymm1`.
 * AVX vmulps ymm0, ymm1, ymm0 — 8-wide f32 multiply.
 * @param elf *u8 — ELF codegen ctx
 * @return i32 — 0 on success, -1 on append failure
 * PLATFORM: LINUX+MACOS x86_64 AVX (256-bit).
 */
#[no_mangle]
export function simd_x86_vmulps_ymm0_ymm1(elf: *u8): i32 {
  let b0: u8 = 197;
  let b1: u8 = 252;
  let b2: u8 = 89;
  let b3: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_vsubps_ymm0_ymm1`.
 * AVX vsubps ymm0, ymm1, ymm0 — 8-wide f32 subtract.
 * @param elf *u8 — ELF codegen ctx
 * @return i32 — 0 on success, -1 on append failure
 * PLATFORM: LINUX+MACOS x86_64 AVX (256-bit).
 */
#[no_mangle]
export function simd_x86_vsubps_ymm0_ymm1(elf: *u8): i32 {
  let b0: u8 = 197;
  let b1: u8 = 252;
  let b2: u8 = 92;
  let b3: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_vpaddd_ymm0_ymm1`.
 * Implements `simd_x86_vpaddd_ymm0_ymm1`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_vpaddd_ymm0_ymm1(elf: *u8): i32 {
  let b0: u8 = 197;
  let b1: u8 = 253;
  let b2: u8 = 254;
  let b3: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_vpsubd_ymm0_ymm1`.
 * Implements `simd_x86_vpsubd_ymm0_ymm1`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_vpsubd_ymm0_ymm1(elf: *u8): i32 {
  let b0: u8 = 197;
  let b1: u8 = 253;
  let b2: u8 = 250;
  let b3: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_vpmulld_ymm0_ymm1`.
 * Implements `simd_x86_vpmulld_ymm0_ymm1`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_vpmulld_ymm0_ymm1(elf: *u8): i32 {
  let b0: u8 = 197;
  let b1: u8 = 253;
  let b2: u8 = 64;
  let b3: u8 = 193;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Encode vfmadd231ps xmm0, xmm1, xmm2 (xmm0 = xmm1 * xmm2 + xmm0).
 * VEX.128.66.0F38.W0 B8 /r — opcode B8 is packed 231PS; ModRM C2 is rm=xmm2.
 * Do not emit A9/C1: A9 is vfmadd213ss (scalar) and C1 is rm=xmm1.
 * @param elf *u8 — ElfCodegenCtx; null rejected by simd_append
 * @return i32 — 0 ok, -1 append fail
 * PLATFORM: LINUX+MACOS x86 FMA3 encoding (SysV xmm).
 */
#[no_mangle]
export function simd_x86_vfmadd231ps_xmm0_xmm1_xmm2(elf: *u8): i32 {
  let b0: u8 = 196;
  let b1: u8 = 226;
  let b2: u8 = 113;
  let b3: u8 = 184;
  let b4: u8 = 194;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_movups_xmm0_to_rbx_rax4`.
 * Implements `simd_x86_movups_xmm0_to_rbx_rax4`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_movups_xmm0_to_rbx_rax4(elf: *u8): i32 {
  let b0: u8 = 197;
  let b1: u8 = 248;
  let b2: u8 = 17;
  let b3: u8 = 4;
  let b4: u8 = 131;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_movups_xmm0_from_rbx_rax4`.
 * Implements `simd_x86_movups_xmm0_from_rbx_rax4`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_movups_xmm0_from_rbx_rax4(elf: *u8): i32 {
  let b0: u8 = 197;
  let b1: u8 = 248;
  let b2: u8 = 16;
  let b3: u8 = 4;
  let b4: u8 = 131;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Encode `vmovups xmm1, [rbx+rax*4]` (VEX.128.0F.WIG 10 /r).
 * Dest is ModRM.reg=xmm1 (`0C`), not VEX.vvvv — vmovups is 2-operand so vvvv must be 1111
 * (`C5 F8`). Old `C5 F0 10 04 83` put dest in vvvv and SIGILL'd the integer strip remainder.
 * @param elf *u8 — ELF codegen ctx; null rejected by simd_append
 * @return i32 — 0 on success, -1 on append failure
 * PLATFORM: LINUX+MACOS x86_64 — AVX VEX form of SSE movups; lanes==4 strip path.
 */
#[no_mangle]
export function simd_x86_movups_xmm1_from_rbx_rax4(elf: *u8): i32 {
  let b0: u8 = 197;
  let b1: u8 = 248;
  let b2: u8 = 16;
  let b3: u8 = 12;
  let b4: u8 = 131;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Encode `vmovups ymm0, [rbx+rax*4]` (VEX.256.0F.WIG 10 /r = `C4 E1 7C 10 04 83`).
 * Map must be 0F (not 0F38). Same-pattern twin of the xmm1 dest-in-ModRM fix.
 * @param elf *u8 — ELF codegen ctx; null rejected by simd_append
 * @return i32 — 0 on success, -1 on append failure
 * PLATFORM: LINUX+MACOS x86_64 AVX2 — lanes==8 indexed strip/peel.
 */
#[no_mangle]
export function simd_x86_vmovups_ymm0_from_rbx_rax4(elf: *u8): i32 {
  let b0: u8 = 196;
  let b1: u8 = 225;
  let b2: u8 = 124;
  let b3: u8 = 16;
  let b4: u8 = 4;
  let b5: u8 = 131;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b5, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Encode `vmovups ymm1, [rbx+rax*4]` (VEX.256.0F.WIG 10 /r = `C4 E1 7C 10 0C 83`).
 * Dest is ModRM.reg=ymm1; vvvv=1111; map=0F. Old `C4 E2 75 10 04 83` was 0F38+vvvv dest.
 * @param elf *u8 — ELF codegen ctx; null rejected by simd_append
 * @return i32 — 0 on success, -1 on append failure
 * PLATFORM: LINUX+MACOS x86_64 AVX2 — lanes==8 indexed strip/peel.
 */
#[no_mangle]
export function simd_x86_vmovups_ymm1_from_rbx_rax4(elf: *u8): i32 {
  let b0: u8 = 196;
  let b1: u8 = 225;
  let b2: u8 = 124;
  let b3: u8 = 16;
  let b4: u8 = 12;
  let b5: u8 = 131;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b5, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Encode `vmovups [rbx+rax*4], ymm0` (VEX.256.0F.WIG 11 /r = `C4 E1 7C 11 04 83`).
 * @param elf *u8 — ELF codegen ctx; null rejected by simd_append
 * @return i32 — 0 on success, -1 on append failure
 * PLATFORM: LINUX+MACOS x86_64 AVX2 — lanes==8 indexed strip/peel store.
 */
#[no_mangle]
export function simd_x86_vmovups_ymm0_to_rbx_rax4(elf: *u8): i32 {
  let b0: u8 = 196;
  let b1: u8 = 225;
  let b2: u8 = 124;
  let b3: u8 = 17;
  let b4: u8 = 4;
  let b5: u8 = 131;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b5, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_movups_xmm0_from_rbp`.
 * Implements `simd_x86_movups_xmm0_from_rbp`.
 * @param elf *u8
 * @param disp i32
 * @return i32
 */
#[no_mangle]
export function simd_x86_movups_xmm0_from_rbp(elf: *u8, disp: i32): i32 {
  let b0: u8 = 15;
  let b1: u8 = 16;
  let b2: u8 = 133;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append_disp32(elf, disp); }
  return r;
}

/** Exported function `simd_x86_movups_xmm1_from_rbp`.
 * Implements `simd_x86_movups_xmm1_from_rbp`.
 * @param elf *u8
 * @param disp i32
 * @return i32
 */
#[no_mangle]
export function simd_x86_movups_xmm1_from_rbp(elf: *u8, disp: i32): i32 {
  let b0: u8 = 15;
  let b1: u8 = 16;
  let b2: u8 = 141;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append_disp32(elf, disp); }
  return r;
}

/** Exported function `simd_x86_movups_xmm0_to_rbp`.
 * Implements `simd_x86_movups_xmm0_to_rbp`.
 * @param elf *u8
 * @param disp i32
 * @return i32
 */
#[no_mangle]
export function simd_x86_movups_xmm0_to_rbp(elf: *u8, disp: i32): i32 {
  let b0: u8 = 15;
  let b1: u8 = 17;
  let b2: u8 = 133;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append_disp32(elf, disp); }
  return r;
}

/** Exported function `simd_x86_vmovups_ymm0_from_rbp`.
 * Implements `simd_x86_vmovups_ymm0_from_rbp`.
 * @param elf *u8
 * @param disp i32
 * @return i32
 */
#[no_mangle]
export function simd_x86_vmovups_ymm0_from_rbp(elf: *u8, disp: i32): i32 {
  /* VEX.256 vmovups ymm0, [rbp+disp32] = C4 E1 7C 10 85 disp32 */
  let b0: u8 = 196;
  let b1: u8 = 225;
  let b2: u8 = 124;
  let b3: u8 = 16;
  let b4: u8 = 133;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append_disp32(elf, disp); }
  return r;
}

/** Exported function `simd_x86_vmovups_ymm1_from_rbp`.
 * Implements `simd_x86_vmovups_ymm1_from_rbp`.
 * @param elf *u8
 * @param disp i32
 * @return i32
 */
#[no_mangle]
export function simd_x86_vmovups_ymm1_from_rbp(elf: *u8, disp: i32): i32 {
  /* VEX.256 vmovups ymm1, [rbp+disp32] = C4 E1 7C 10 8D disp32 */
  let b0: u8 = 196;
  let b1: u8 = 225;
  let b2: u8 = 124;
  let b3: u8 = 16;
  let b4: u8 = 141;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append_disp32(elf, disp); }
  return r;
}

/** Exported function `simd_x86_vmovups_ymm0_to_rbp`.
 * Implements `simd_x86_vmovups_ymm0_to_rbp`.
 * @param elf *u8
 * @param disp i32
 * @return i32
 */
#[no_mangle]
export function simd_x86_vmovups_ymm0_to_rbp(elf: *u8, disp: i32): i32 {
  /* VEX.256 vmovups [rbp+disp32], ymm0 = C4 E1 7C 11 85 disp32 */
  let b0: u8 = 196;
  let b1: u8 = 225;
  let b2: u8 = 124;
  let b3: u8 = 17;
  let b4: u8 = 133;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append_disp32(elf, disp); }
  return r;
}

// simd_x86_movups_xmm2_from_rbp: see function docblock below.

/** Exported function `simd_x86_movups_xmm2_from_rbp`.
 * Implements `simd_x86_movups_xmm2_from_rbp`.
 * @param elf *u8
 * @param disp i32
 * @return i32
 */
#[no_mangle]
export function simd_x86_movups_xmm2_from_rbp(elf: *u8, disp: i32): i32 {
  let b0: u8 = 15;
  let b1: u8 = 16;
  let b2: u8 = 149;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append_disp32(elf, disp); }
  return r;
}

/** Exported function `simd_x86_pshufd_xmm0_imm8`.
 * Implements `simd_x86_pshufd_xmm0_imm8`.
 * @param elf *u8
 * @param imm8 i32
 * @return i32
 */
#[no_mangle]
export function simd_x86_pshufd_xmm0_imm8(elf: *u8, imm8: i32): i32 {
  let b0: u8 = 0x66;
  let b1: u8 = 0x0f;
  let b2: u8 = 0x70;
  let b3: u8 = 0xc0;
  let ib: u8 = (imm8 & 255) as u8;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &ib, 1); }
  return r;
}


/**
 * Emit AVX2 `vpshufd ymm0, ymm0, imm8` as VEX 2-byte `C5 FD 70 C0 imm8`.
 * VEX.pp must be 01 (66-prefix vpshufd). pp=10 (F3, byte 0xFE) encodes
 * `vpshufhw` and breaks Vec8i shuffle (L4 gold roundtrip exit=5).
 * @param elf *u8 — ElfCodegenCtx; null rejected by simd_append
 * @param imm8 i32 — pshufd control in the low 8 bits
 * @return i32 — 0 on success, -1 if any append fails
 * PLATFORM: SHARED emit / x86 AVX2
 */
#[no_mangle]
export function simd_x86_vpshufd_ymm0_imm8(elf: *u8, imm8: i32): i32 {
  let b0: u8 = 0xc5;
  let b1: u8 = 0xfd;
  let b2: u8 = 0x70;
  let b3: u8 = 0xc0;
  let ib: u8 = (imm8 & 255) as u8;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &ib, 1); }
  return r;
}


/**
 * Emit AVX `vmovups ymm2, [rbp+disp32]` as VEX.256.0F `C4 E1 7C 10 95 disp32`.
 * Same 3-byte VEX as ymm0/ymm1 from_rbp. C5 FE 10 (pp=F3) is vmovss and #UD
 * when L=1 — L4/L2 gold select SIGILL after Vec8i shuffle.
 * @param elf *u8 — ElfCodegenCtx
 * @param disp i32 — rbp displacement
 * @return i32 — 0 on success, -1 if any append fails
 * PLATFORM: SHARED emit / x86 AVX
 */
#[no_mangle]
export function simd_x86_vmovups_ymm2_from_rbp(elf: *u8, disp: i32): i32 {
  let b0: u8 = 196;
  let b1: u8 = 225;
  let b2: u8 = 124;
  let b3: u8 = 16;
  let b4: u8 = 149;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append_disp32(elf, disp); }
  return r;
}

/** Exported function `simd_x86_pxor_xmm3_xmm3`.
 * Implements `simd_x86_pxor_xmm3_xmm3`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_pxor_xmm3_xmm3(elf: *u8): i32 {
  let b0: u8 = 102;
  let b1: u8 = 15;
  let b2: u8 = 239;
  let b3: u8 = 219;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_pcmpgtd_xmm2_xmm3`.
 * Comparison/utility `simd_x86_pcmpgtd_xmm2_xmm3`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_pcmpgtd_xmm2_xmm3(elf: *u8): i32 {
  let b0: u8 = 102;
  let b1: u8 = 15;
  let b2: u8 = 102;
  let b3: u8 = 211;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_pand_xmm0_xmm2`.
 * Implements `simd_x86_pand_xmm0_xmm2`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_pand_xmm0_xmm2(elf: *u8): i32 {
  let b0: u8 = 102;
  let b1: u8 = 15;
  let b2: u8 = 219;
  let b3: u8 = 194;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_pandn_xmm2_xmm1`.
 * Implements `simd_x86_pandn_xmm2_xmm1`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_pandn_xmm2_xmm1(elf: *u8): i32 {
  let b0: u8 = 102;
  let b1: u8 = 15;
  let b2: u8 = 223;
  let b3: u8 = 209;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_por_xmm0_xmm2`.
 * Implements `simd_x86_por_xmm0_xmm2`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_por_xmm0_xmm2(elf: *u8): i32 {
  let b0: u8 = 102;
  let b1: u8 = 15;
  let b2: u8 = 235;
  let b3: u8 = 194;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_xorps_xmm3_xmm3`.
 * Implements `simd_x86_xorps_xmm3_xmm3`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_xorps_xmm3_xmm3(elf: *u8): i32 {
  let b0: u8 = 15;
  let b1: u8 = 87;
  let b2: u8 = 219;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_cmpgtps_xmm2_xmm3`.
 * Comparison/utility `simd_x86_cmpgtps_xmm2_xmm3`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_cmpgtps_xmm2_xmm3(elf: *u8): i32 {
  /* cmpps xmm2, xmm3, 6 (GT) = 0F C2 D3 06. Not 0F 55 (andnps). */
  let b0: u8 = 15;
  let b1: u8 = 194;
  let b2: u8 = 211;
  let b3: u8 = 6;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_andps_xmm0_xmm2`.
 * Implements `simd_x86_andps_xmm0_xmm2`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_andps_xmm0_xmm2(elf: *u8): i32 {
  let b0: u8 = 15;
  let b1: u8 = 84;
  let b2: u8 = 194;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_andnps_xmm2_xmm1`.
 * Implements `simd_x86_andnps_xmm2_xmm1`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_andnps_xmm2_xmm1(elf: *u8): i32 {
  let b0: u8 = 15;
  let b1: u8 = 85;
  let b2: u8 = 209;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_orps_xmm0_xmm2`.
 * Implements `simd_x86_orps_xmm0_xmm2`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_orps_xmm0_xmm2(elf: *u8): i32 {
  let b0: u8 = 15;
  let b1: u8 = 86;
  let b2: u8 = 194;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Emit AVX2 `vpxor ymm3, ymm3, ymm3` as VEX 2-byte `C5 E5 EF DB`.
 * Opcode must be 0xEF (PXOR). 0x77 is EMMS/VZEROUPPER and is #UD under
 * VEX.256.66 — L2 gold Vec8i select SIGILL after ymm2 vmovups.
 * VEX.vvvv = ymm3 (byte 0xE5), not ymm1 (0xF5).
 * @param elf *u8 — ElfCodegenCtx; null rejected by simd_append
 * @return i32 — 0 on success, -1 if any append fails
 * PLATFORM: SHARED emit / x86 AVX2
 */
#[no_mangle]
export function simd_x86_vpxor_ymm3_ymm3(elf: *u8): i32 {
  let b0: u8 = 0xc5;
  let b1: u8 = 0xe5;
  let b2: u8 = 0xef;
  let b3: u8 = 0xdb;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_vpcmpgtd_ymm2_ymm3`.
 * Comparison/utility `simd_x86_vpcmpgtd_ymm2_ymm3`.
 * @param elf *u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_vpcmpgtd_ymm2_ymm3(elf: *u8): i32 {
  let b0: u8 = 197;
  let b1: u8 = 237;
  let b2: u8 = 102;
  let b3: u8 = 211;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Emit AVX2 `vpand ymm0, ymm0, ymm2` as VEX 2-byte `C5 FD DB C2`.
 * VEX.vvvv must be ymm0 (0xFD). 0xE5 encodes vvvv=ymm3 so `a & mask`
 * becomes `0 & mask` after vpxor ymm3=0 and select always yields b.
 * @param elf *u8 — ElfCodegenCtx; null rejected by simd_append
 * @return i32 — 0 on success, -1 if any append fails
 * PLATFORM: SHARED emit / x86 AVX2
 */
#[no_mangle]
export function simd_x86_vpand_ymm0_ymm2(elf: *u8): i32 {
  let b0: u8 = 0xc5;
  let b1: u8 = 0xfd;
  let b2: u8 = 0xdb;
  let b3: u8 = 0xc2;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Emit AVX2 `vpandn ymm2, ymm2, ymm1` as VEX 2-byte `C5 ED DF D1`
 * (`ymm2 = ~ymm2 & ymm1`). VEX.vvvv must be ymm2 (0xED), not ymm3 (0xE5).
 * @param elf *u8 — ElfCodegenCtx; null rejected by simd_append
 * @return i32 — 0 on success, -1 if any append fails
 * PLATFORM: SHARED emit / x86 AVX2
 */
#[no_mangle]
export function simd_x86_vpandn_ymm2_ymm1(elf: *u8): i32 {
  let b0: u8 = 0xc5;
  let b1: u8 = 0xed;
  let b2: u8 = 0xdf;
  let b3: u8 = 0xd1;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Emit AVX2 `vpor ymm0, ymm0, ymm2` as VEX 2-byte `C5 FD EB C2`.
 * VEX.vvvv must be ymm0 (0xFD), not ymm3 (0xE5).
 * @param elf *u8 — ElfCodegenCtx; null rejected by simd_append
 * @return i32 — 0 on success, -1 if any append fails
 * PLATFORM: SHARED emit / x86 AVX2
 */
#[no_mangle]
export function simd_x86_vpor_ymm0_ymm2(elf: *u8): i32 {
  let b0: u8 = 0xc5;
  let b1: u8 = 0xfd;
  let b2: u8 = 0xeb;
  let b3: u8 = 0xc2;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Emit AVX `vxorps ymm3, ymm3, ymm3` as VEX 2-byte `C5 E4 57 DB`.
 * VEX.vvvv must be ymm3 (0xE4), L=1 (256-bit ymm).
 * @param elf *u8 — ElfCodegenCtx; null rejected by simd_append
 * @return i32 — 0 on success, -1 if any append fails
 * PLATFORM: SHARED emit / x86 AVX
 */
#[no_mangle]
export function simd_x86_vxorps_ymm3_ymm3(elf: *u8): i32 {
  let b0: u8 = 0xc5;
  let b1: u8 = 0xe4;
  let b2: u8 = 0x57;
  let b3: u8 = 0xdb;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Emit AVX `vcmpgtps ymm2, ymm2, ymm3` as VEX 2-byte `C5 EC C2 D3 0E`
 * (`vcmpps ymm2, ymm2, ymm3, 14`). VEX.vvvv=ymm2, L=1 (256-bit ymm),
 * opcode 0xC2 (CMPPS), imm 0x0E (GT_OQ).
 * @param elf *u8 — ElfCodegenCtx; null rejected by simd_append
 * @return i32 — 0 on success, -1 if any append fails
 * PLATFORM: SHARED emit / x86 AVX
 */
#[no_mangle]
export function simd_x86_vcmpgtps_ymm2_ymm3(elf: *u8): i32 {
  let b0: u8 = 0xc5;
  let b1: u8 = 0xec;
  let b2: u8 = 0xc2;
  let b3: u8 = 0xd3;
  let b4: u8 = 0x0e;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b4, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Emit AVX `vandps ymm0, ymm0, ymm2` as VEX 2-byte `C5 FC 54 C2`.
 * VEX.vvvv must be ymm0 (0xFC), not ymm3 (0xE0); L=1 (256-bit ymm).
 * @param elf *u8 — ElfCodegenCtx; null rejected by simd_append
 * @return i32 — 0 on success, -1 if any append fails
 * PLATFORM: SHARED emit / x86 AVX
 */
#[no_mangle]
export function simd_x86_vandps_ymm0_ymm2(elf: *u8): i32 {
  let b0: u8 = 0xc5;
  let b1: u8 = 0xfc;
  let b2: u8 = 0x54;
  let b3: u8 = 0xc2;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Emit AVX `vandnps ymm2, ymm2, ymm1` as VEX 2-byte `C5 EC 55 D1`
 * (`ymm2 = ~ymm2 & ymm1`). VEX.vvvv must be ymm2 (0xEC), L=1 (256-bit ymm).
 * @param elf *u8 — ElfCodegenCtx; null rejected by simd_append
 * @return i32 — 0 on success, -1 if any append fails
 * PLATFORM: SHARED emit / x86 AVX
 */
#[no_mangle]
export function simd_x86_vandnps_ymm2_ymm1(elf: *u8): i32 {
  let b0: u8 = 0xc5;
  let b1: u8 = 0xec;
  let b2: u8 = 0x55;
  let b3: u8 = 0xd1;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/**
 * Emit AVX `vorps ymm0, ymm0, ymm2` as VEX 2-byte `C5 FC 56 C2`.
 * VEX.vvvv must be ymm0 (0xFC), not ymm3 (0xE0); L=1 (256-bit ymm).
 * @param elf *u8 — ElfCodegenCtx; null rejected by simd_append
 * @return i32 — 0 on success, -1 if any append fails
 * PLATFORM: SHARED emit / x86 AVX
 */
#[no_mangle]
export function simd_x86_vorps_ymm0_ymm2(elf: *u8): i32 {
  let b0: u8 = 0xc5;
  let b1: u8 = 0xfc;
  let b2: u8 = 0x56;
  let b3: u8 = 0xc2;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b3, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = 0; }
  return r;
}

/** Exported function `simd_x86_pshufd_xmm1_xmm0`.
 * Implements `simd_x86_pshufd_xmm1_xmm0`.
 * @param elf *u8
 * @param imm u8
 * @return i32
 */
#[no_mangle]
export function simd_x86_pshufd_xmm1_xmm0(elf: *u8, imm: u8): i32 {
  let b0: u8 = 0x66;
  let b1: u8 = 0x0f;
  let b2: u8 = 0x70;
  let modrm: u8 = 0xc8;
  let ib: u8 = imm;
  let r: i32 = 0;
  unsafe { r = simd_append(elf, &b0, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b1, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &b2, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &modrm, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append(elf, &ib, 1); }
  return r;
}

/* ---- G-02f-211：try_hw vector + x86 short shells ---- */

// feature bits from target_cpu.h
// SSE2=1 SSE41=2 AVX2=8 FMA=128

export extern "C" function backend_enc_load_rbp_to_rax_arch(elf_ctx: *u8, offset: i32, ta: i32): i32;
export extern "C" function backend_enc_lea_rbp_to_rbx_arch(elf_ctx: *u8, offset: i32, ta: i32): i32;

// simd_rbp_disp32: see function docblock below.
/** Exported function `simd_rbp_disp32`.
 * Implements `simd_rbp_disp32`.
 * @param slot_off i32
 * @param lanes i32
 * @param esz i32
 * @return i32
 */
#[no_mangle]
export function simd_rbp_disp32(slot_off: i32, lanes: i32, esz: i32): i32 {
  if (slot_off < 0) { return 0; }
  return 0 - slot_off;
}

// simd_enc_try_hw_vector_iadd_isub_rbp: see function docblock below.
/** Exported function `simd_enc_try_hw_vector_iadd_isub_rbp`.
 * Implements `simd_enc_try_hw_vector_iadd_isub_rbp`.
 * @param elf_ctx *u8
 * @param slot_off_a i32
 * @param slot_off_b i32
 * @param slot_off_dst i32
 * @param lanes i32
 * @param esz i32
 * @param ta i32
 * @param cpu_features u32
 * @param is_sub i32
 * @return i32
 */
#[no_mangle]
export function simd_enc_try_hw_vector_iadd_isub_rbp(elf_ctx: *u8, slot_off_a: i32, slot_off_b: i32, slot_off_dst: i32, lanes: i32, esz: i32, ta: i32, cpu_features: u32, is_sub: i32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (slot_off_a < 0) { return 0 - 1; }
  if (slot_off_b < 0) { return 0 - 1; }
  if (slot_off_dst < 0) { return 0 - 1; }
  if (esz != 4) { return 0 - 1; }
  if (ta == 1) {
    if ((cpu_features & 512) != 0) {
      let ib_s: i32 = 0;
      if (is_sub != 0) { ib_s = 2; }
      if (lanes == 4) {
        let la_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
        let lb_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
        let ld_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
        return simd_arm64_sve_ibinop_i32x4_rbp(elf_ctx, la_s, lb_s, ld_s, ib_s, ta);
      }
      if (lanes == 8) {
        let la0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
        let lb0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
        let ld0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
        let la1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 1, esz);
        let lb1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 1, esz);
        let ld1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, esz);
        if (simd_arm64_sve_ibinop_i32x4_rbp(elf_ctx, la0s, lb0s, ld0s, ib_s, ta) != 0) { return 0 - 1; }
        if (simd_arm64_sve_ibinop_i32x4_rbp(elf_ctx, la1s, lb1s, ld1s, ib_s, ta) != 0) { return 0 - 1; }
        return 0;
      }
    }
    if ((cpu_features & 256) == 0) { return 0 - 1; }
    let ib: i32 = 0;
    if (is_sub != 0) { ib = 2; }
    if (lanes == 4) {
      let la: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      return simd_arm64_ibinop_128_rbp(elf_ctx, la, lb, ld, ib, ta);
    }
    if (lanes == 8) {
      let la0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      let la1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 1, esz);
      let lb1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 1, esz);
      let ld1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, esz);
      if (simd_arm64_ibinop_128_rbp(elf_ctx, la0, lb0, ld0, ib, ta) != 0) { return 0 - 1; }
      if (simd_arm64_ibinop_128_rbp(elf_ctx, la1, lb1, ld1, ib, ta) != 0) { return 0 - 1; }
      return 0;
    }
    return 0 - 1;
  }
  if (ta != 0) { return 0 - 1; }
  let da: i32 = simd_rbp_disp32(slot_off_a, lanes, esz);
  let db: i32 = simd_rbp_disp32(slot_off_b, lanes, esz);
  let dd: i32 = simd_rbp_disp32(slot_off_dst, lanes, esz);
  // AVX2 = 8
  if (lanes == 8) {
    if ((cpu_features & 8) != 0) {
      if (simd_x86_vmovups_ymm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (is_sub != 0) {
        if (simd_x86_vpsubd_ymm0_ymm1(elf_ctx) != 0) { return 0 - 1; }
      } else {
        if (simd_x86_vpaddd_ymm0_ymm1(elf_ctx) != 0) { return 0 - 1; }
      }
      if (simd_x86_vmovups_ymm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      return 0;
    }
    /* Vec8i without AVX2: two SSE2 128-bit paddd/psubd (s4 pshufd pattern).
     * Pending feats are often SSE2-only so detect_host is skipped. */
    if ((cpu_features & 1) != 0) {
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (is_sub != 0) {
        if (simd_x86_psubd_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      } else {
        if (simd_x86_paddd_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da + 16) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db + 16) != 0) { return 0 - 1; }
      if (is_sub != 0) {
        if (simd_x86_psubd_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      } else {
        if (simd_x86_paddd_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd + 16) != 0) { return 0 - 1; }
      return 0;
    }
  }
  // SSE2 = 1
  if (lanes == 4) {
    if ((cpu_features & 1) != 0) {
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (is_sub != 0) {
        if (simd_x86_psubd_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      } else {
        if (simd_x86_paddd_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      return 0;
    }
  }
  return 0 - 1;
}

/** Exported function `simd_enc_try_hw_vector_iadd_rbp`.
 * Implements `simd_enc_try_hw_vector_iadd_rbp`.
 * @param elf_ctx *u8
 * @param slot_off_a i32
 * @param slot_off_b i32
 * @param slot_off_dst i32
 * @param lanes i32
 * @param esz i32
 * @param ta i32
 * @param cpu_features u32
 * @return i32
 */
#[no_mangle]
export function simd_enc_try_hw_vector_iadd_rbp(elf_ctx: *u8, slot_off_a: i32, slot_off_b: i32, slot_off_dst: i32, lanes: i32, esz: i32, ta: i32, cpu_features: u32): i32 {
  return simd_enc_try_hw_vector_iadd_isub_rbp(elf_ctx, slot_off_a, slot_off_b, slot_off_dst, lanes, esz, ta, cpu_features, 0);
}

/** Exported function `simd_enc_try_hw_vector_isub_rbp`.
 * Implements `simd_enc_try_hw_vector_isub_rbp`.
 * @param elf_ctx *u8
 * @param slot_off_a i32
 * @param slot_off_b i32
 * @param slot_off_dst i32
 * @param lanes i32
 * @param esz i32
 * @param ta i32
 * @param cpu_features u32
 * @return i32
 */
#[no_mangle]
export function simd_enc_try_hw_vector_isub_rbp(elf_ctx: *u8, slot_off_a: i32, slot_off_b: i32, slot_off_dst: i32, lanes: i32, esz: i32, ta: i32, cpu_features: u32): i32 {
  return simd_enc_try_hw_vector_iadd_isub_rbp(elf_ctx, slot_off_a, slot_off_b, slot_off_dst, lanes, esz, ta, cpu_features, 1);
}

/** Exported function `simd_enc_try_hw_vector_imul_rbp`.
 * Implements `simd_enc_try_hw_vector_imul_rbp`.
 * @param elf_ctx *u8
 * @param slot_off_a i32
 * @param slot_off_b i32
 * @param slot_off_dst i32
 * @param lanes i32
 * @param esz i32
 * @param ta i32
 * @param cpu_features u32
 * @return i32
 */
#[no_mangle]
export function simd_enc_try_hw_vector_imul_rbp(elf_ctx: *u8, slot_off_a: i32, slot_off_b: i32, slot_off_dst: i32, lanes: i32, esz: i32, ta: i32, cpu_features: u32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (slot_off_a < 0) { return 0 - 1; }
  if (slot_off_b < 0) { return 0 - 1; }
  if (slot_off_dst < 0) { return 0 - 1; }
  if (esz != 4) { return 0 - 1; }
  if (ta == 1) {
    if ((cpu_features & 512) != 0) {
      if (lanes == 4) {
        let la_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
        let lb_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
        let ld_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
        return simd_arm64_sve_ibinop_i32x4_rbp(elf_ctx, la_s, lb_s, ld_s, 1, ta);
      }
      if (lanes == 8) {
        let la0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
        let lb0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
        let ld0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
        let la1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 1, esz);
        let lb1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 1, esz);
        let ld1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, esz);
        if (simd_arm64_sve_ibinop_i32x4_rbp(elf_ctx, la0s, lb0s, ld0s, 1, ta) != 0) { return 0 - 1; }
        if (simd_arm64_sve_ibinop_i32x4_rbp(elf_ctx, la1s, lb1s, ld1s, 1, ta) != 0) { return 0 - 1; }
        return 0;
      }
    }
    if ((cpu_features & 256) == 0) { return 0 - 1; }
    if (lanes == 4) {
      let la: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      return simd_arm64_ibinop_128_rbp(elf_ctx, la, lb, ld, 1, ta);
    }
    if (lanes == 8) {
      let la0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      let la1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 1, esz);
      let lb1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 1, esz);
      let ld1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, esz);
      if (simd_arm64_ibinop_128_rbp(elf_ctx, la0, lb0, ld0, 1, ta) != 0) { return 0 - 1; }
      if (simd_arm64_ibinop_128_rbp(elf_ctx, la1, lb1, ld1, 1, ta) != 0) { return 0 - 1; }
      return 0;
    }
    return 0 - 1;
  }
  if (ta != 0) { return 0 - 1; }
  let da: i32 = simd_rbp_disp32(slot_off_a, lanes, esz);
  let db: i32 = simd_rbp_disp32(slot_off_b, lanes, esz);
  let dd: i32 = simd_rbp_disp32(slot_off_dst, lanes, esz);
  if (lanes == 8) {
    if ((cpu_features & 8) != 0) {
      if (simd_x86_vmovups_ymm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (simd_x86_vpmulld_ymm0_ymm1(elf_ctx) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      return 0;
    }
    /* Vec8i without AVX2: two 128-bit pmulld (SSE4.1 opcode).
     * Pending is often SSE2-only; gold x86_64 has SSE4.1. PLATFORM: LINUX gold. */
    if ((cpu_features & 1) != 0 || (cpu_features & 2) != 0) {
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (simd_x86_pmulld_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da + 16) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db + 16) != 0) { return 0 - 1; }
      if (simd_x86_pmulld_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd + 16) != 0) { return 0 - 1; }
      return 0;
    }
  }
  // SSE41 = 2
  if (lanes == 4) {
    if ((cpu_features & 2) != 0) {
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (simd_x86_pmulld_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      return 0;
    }
  }
  return 0 - 1;
}

/** Exported function `simd_enc_try_hw_vector_fadd_rbp`.
 * Implements `simd_enc_try_hw_vector_fadd_rbp`.
 * @param elf_ctx *u8
 * @param slot_off_a i32
 * @param slot_off_b i32
 * @param slot_off_dst i32
 * @param lanes i32
 * @param esz i32
 * @param ta i32
 * @param cpu_features u32
 * @return i32
 */
#[no_mangle]
export function simd_enc_try_hw_vector_fadd_rbp(elf_ctx: *u8, slot_off_a: i32, slot_off_b: i32, slot_off_dst: i32, lanes: i32, esz: i32, ta: i32, cpu_features: u32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (slot_off_a < 0) { return 0 - 1; }
  if (slot_off_b < 0) { return 0 - 1; }
  if (slot_off_dst < 0) { return 0 - 1; }
  if (esz != 4) { return 0 - 1; }
  if (ta == 1) {
    if ((cpu_features & 512) != 0 && lanes == 4) {
      let la_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      return simd_arm64_sve_fbinop_f32x4_rbp(elf_ctx, la_s, lb_s, ld_s, 0, ta);
    }
    if ((cpu_features & 512) != 0 && lanes == 8) {
      let la0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      let la1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 1, esz);
      let lb1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 1, esz);
      let ld1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, esz);
      if (simd_arm64_sve_fbinop_f32x4_rbp(elf_ctx, la0s, lb0s, ld0s, 0, ta) != 0) { return 0 - 1; }
      if (simd_arm64_sve_fbinop_f32x4_rbp(elf_ctx, la1s, lb1s, ld1s, 0, ta) != 0) { return 0 - 1; }
      return 0;
    }
    if ((cpu_features & 256) == 0) { return 0 - 1; }
    if (lanes == 4) {
      let la: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      return simd_arm64_fbinop_128_rbp(elf_ctx, la, lb, ld, 0, ta);
    }
    if (lanes == 8) {
      let la0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      let la1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 1, esz);
      let lb1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 1, esz);
      let ld1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, esz);
      if (simd_arm64_fbinop_128_rbp(elf_ctx, la0, lb0, ld0, 0, ta) != 0) { return 0 - 1; }
      if (simd_arm64_fbinop_128_rbp(elf_ctx, la1, lb1, ld1, 0, ta) != 0) { return 0 - 1; }
      return 0;
    }
    return 0 - 1;
  }
  if (ta != 0) { return 0 - 1; }
  let da: i32 = simd_rbp_disp32(slot_off_a, lanes, esz);
  let db: i32 = simd_rbp_disp32(slot_off_b, lanes, esz);
  let dd: i32 = simd_rbp_disp32(slot_off_dst, lanes, esz);
  if (lanes == 8) {
    if ((cpu_features & 8) != 0) {
      if (simd_x86_vmovups_ymm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (simd_x86_vaddps_ymm0_ymm1(elf_ctx) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      return 0;
    }
    /* f32x8 without AVX2: dual 128-bit addps (SSE). PLATFORM: LINUX gold fallback. */
    if ((cpu_features & 1) != 0) {
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (simd_x86_addps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da + 16) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db + 16) != 0) { return 0 - 1; }
      if (simd_x86_addps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd + 16) != 0) { return 0 - 1; }
      return 0;
    }
  }
  if (lanes != 4) { return 0 - 1; }
  if ((cpu_features & 1) == 0) { return 0 - 1; }
  if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
  if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
  if (simd_x86_addps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
  return 0;
}

/** Exported function `simd_enc_try_hw_vector_fmul_rbp`.
 * Implements `simd_enc_try_hw_vector_fmul_rbp`.
 * @param elf_ctx *u8
 * @param slot_off_a i32
 * @param slot_off_b i32
 * @param slot_off_dst i32
 * @param lanes i32
 * @param esz i32
 * @param ta i32
 * @param cpu_features u32
 * @return i32
 */
#[no_mangle]
export function simd_enc_try_hw_vector_fmul_rbp(elf_ctx: *u8, slot_off_a: i32, slot_off_b: i32, slot_off_dst: i32, lanes: i32, esz: i32, ta: i32, cpu_features: u32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (slot_off_a < 0) { return 0 - 1; }
  if (slot_off_b < 0) { return 0 - 1; }
  if (slot_off_dst < 0) { return 0 - 1; }
  if (esz != 4) { return 0 - 1; }
  if (ta == 1) {
    if ((cpu_features & 512) != 0 && lanes == 4) {
      let la_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      return simd_arm64_sve_fbinop_f32x4_rbp(elf_ctx, la_s, lb_s, ld_s, 1, ta);
    }
    if ((cpu_features & 512) != 0 && lanes == 8) {
      let la0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      let la1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 1, esz);
      let lb1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 1, esz);
      let ld1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, esz);
      if (simd_arm64_sve_fbinop_f32x4_rbp(elf_ctx, la0s, lb0s, ld0s, 1, ta) != 0) { return 0 - 1; }
      if (simd_arm64_sve_fbinop_f32x4_rbp(elf_ctx, la1s, lb1s, ld1s, 1, ta) != 0) { return 0 - 1; }
      return 0;
    }
    if ((cpu_features & 256) == 0) { return 0 - 1; }
    if (lanes == 4) {
      let la: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      return simd_arm64_fbinop_128_rbp(elf_ctx, la, lb, ld, 1, ta);
    }
    if (lanes == 8) {
      let la0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      let la1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 1, esz);
      let lb1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 1, esz);
      let ld1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, esz);
      if (simd_arm64_fbinop_128_rbp(elf_ctx, la0, lb0, ld0, 1, ta) != 0) { return 0 - 1; }
      if (simd_arm64_fbinop_128_rbp(elf_ctx, la1, lb1, ld1, 1, ta) != 0) { return 0 - 1; }
      return 0;
    }
    return 0 - 1;
  }
  if (ta != 0) { return 0 - 1; }
  let da: i32 = simd_rbp_disp32(slot_off_a, lanes, esz);
  let db: i32 = simd_rbp_disp32(slot_off_b, lanes, esz);
  let dd: i32 = simd_rbp_disp32(slot_off_dst, lanes, esz);
  if (lanes == 8) {
    if ((cpu_features & 8) != 0) {
      if (simd_x86_vmovups_ymm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (simd_x86_vmulps_ymm0_ymm1(elf_ctx) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      return 0;
    }
    /* f32x8 without AVX2: dual 128-bit mulps. PLATFORM: LINUX gold fallback. */
    if ((cpu_features & 1) != 0) {
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (simd_x86_mulps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da + 16) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db + 16) != 0) { return 0 - 1; }
      if (simd_x86_mulps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd + 16) != 0) { return 0 - 1; }
      return 0;
    }
  }
  if (lanes != 4) { return 0 - 1; }
  if ((cpu_features & 1) == 0) { return 0 - 1; }
  if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
  if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
  if (simd_x86_mulps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
  return 0;
}

/** Exported function `simd_enc_try_hw_vector_fsub_rbp`.
 * HW f32 vector subtract for stack-slot operands (SSE subps lanes==4; AVX2 vsubps lanes==8).
 * @param elf_ctx *u8 — ELF codegen ctx
 * @param slot_off_a i32 — rbp-relative home of operand a
 * @param slot_off_b i32 — rbp-relative home of operand b
 * @param slot_off_dst i32 — rbp-relative dest home
 * @param lanes i32 — 4 (xmm) or 8 (ymm / dual-half SSE)
 * @param esz i32 — must be 4 (f32)
 * @param ta i32 — target arch (0 = x86_64)
 * @param cpu_features u32 — SSE2 required; AVX2 bit for lanes==8 fast path
 * @return i32 — 0 handled, -1 fall back / error
 * PLATFORM: LINUX+MACOS x86_64 SSE/AVX.
 */
#[no_mangle]
export function simd_enc_try_hw_vector_fsub_rbp(elf_ctx: *u8, slot_off_a: i32, slot_off_b: i32, slot_off_dst: i32, lanes: i32, esz: i32, ta: i32, cpu_features: u32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (slot_off_a < 0) { return 0 - 1; }
  if (slot_off_b < 0) { return 0 - 1; }
  if (slot_off_dst < 0) { return 0 - 1; }
  if (esz != 4) { return 0 - 1; }
  if (lanes != 4 && lanes != 8) { return 0 - 1; }
  if (ta == 1) {
    if ((cpu_features & 512) != 0 && lanes == 4) {
      let la_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      return simd_arm64_sve_fbinop_f32x4_rbp(elf_ctx, la_s, lb_s, ld_s, 2, ta);
    }
    if ((cpu_features & 512) != 0 && lanes == 8) {
      let la0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld0s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      let la1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 1, esz);
      let lb1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 1, esz);
      let ld1s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, esz);
      if (simd_arm64_sve_fbinop_f32x4_rbp(elf_ctx, la0s, lb0s, ld0s, 2, ta) != 0) { return 0 - 1; }
      if (simd_arm64_sve_fbinop_f32x4_rbp(elf_ctx, la1s, lb1s, ld1s, 2, ta) != 0) { return 0 - 1; }
      return 0;
    }
    if ((cpu_features & 256) == 0) { return 0 - 1; }
    if (lanes == 4) {
      let la: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let ld: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      return simd_arm64_fbinop_128_rbp(elf_ctx, la, lb, ld, 2, ta);
    }
    let la0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
    let lb0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
    let ld0: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
    let la1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 1, esz);
    let lb1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 1, esz);
    let ld1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, esz);
    if (simd_arm64_fbinop_128_rbp(elf_ctx, la0, lb0, ld0, 2, ta) != 0) { return 0 - 1; }
    if (simd_arm64_fbinop_128_rbp(elf_ctx, la1, lb1, ld1, 2, ta) != 0) { return 0 - 1; }
    return 0;
  }
  if (ta != 0) { return 0 - 1; }
  if ((cpu_features & 1) == 0) { return 0 - 1; }
  if (lanes == 8) {
    let da8: i32 = simd_rbp_disp32(slot_off_a, lanes, esz);
    let db8: i32 = simd_rbp_disp32(slot_off_b, lanes, esz);
    let dd8: i32 = simd_rbp_disp32(slot_off_dst, lanes, esz);
    if ((cpu_features & 4) != 0) {
      if (simd_x86_vmovups_ymm0_from_rbp(elf_ctx, da8) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm1_from_rbp(elf_ctx, db8) != 0) { return 0 - 1; }
      if (simd_x86_vsubps_ymm0_ymm1(elf_ctx) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm0_to_rbp(elf_ctx, dd8) != 0) { return 0 - 1; }
      return 0;
    }
    let da_lo: i32 = simd_rbp_disp32(slot_off_a, 4, esz);
    let db_lo: i32 = simd_rbp_disp32(slot_off_b, 4, esz);
    let dd_lo: i32 = simd_rbp_disp32(slot_off_dst, 4, esz);
    let da_hi: i32 = da_lo + 16;
    let db_hi: i32 = db_lo + 16;
    let dd_hi: i32 = dd_lo + 16;
    if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da_lo) != 0) { return 0 - 1; }
    if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db_lo) != 0) { return 0 - 1; }
    if (simd_x86_subps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
    if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd_lo) != 0) { return 0 - 1; }
    if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da_hi) != 0) { return 0 - 1; }
    if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db_hi) != 0) { return 0 - 1; }
    if (simd_x86_subps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
    if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd_hi) != 0) { return 0 - 1; }
    return 0;
  }
  let da: i32 = simd_rbp_disp32(slot_off_a, lanes, esz);
  let db: i32 = simd_rbp_disp32(slot_off_b, lanes, esz);
  let dd: i32 = simd_rbp_disp32(slot_off_dst, lanes, esz);
  if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
  if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
  if (simd_x86_subps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
  return 0;
}

/** Exported function `simd_enc_try_hw_vector_fma_rbp`.
 * Implements `simd_enc_try_hw_vector_fma_rbp`.
 * @param elf_ctx *u8
 * @param slot_off_a i32
 * @param slot_off_b i32
 * @param slot_off_c i32
 * @param slot_off_dst i32
 * @param lanes i32
 * @param esz i32
 * @param ta i32
 * @param cpu_features u32
 * @return i32
 */
#[no_mangle]
export function simd_enc_try_hw_vector_fma_rbp(elf_ctx: *u8, slot_off_a: i32, slot_off_b: i32, slot_off_c: i32, slot_off_dst: i32, lanes: i32, esz: i32, ta: i32, cpu_features: u32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (slot_off_a < 0) { return 0 - 1; }
  if (slot_off_b < 0) { return 0 - 1; }
  if (slot_off_c < 0) { return 0 - 1; }
  if (slot_off_dst < 0) { return 0 - 1; }
  if (esz != 4) { return 0 - 1; }
  if (lanes != 4) { return 0 - 1; }
  /* slice9 NEON / 10.5.2 slice1 SVE: dest = a + b*c. Prefer SVE when feat 512. */
  if (ta == 1) {
    if ((cpu_features & 512) != 0) {
      let la_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
      let lb_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
      let lc_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_c, 0, esz);
      let ld_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
      return simd_arm64_sve_fma_f32x4_rbp(elf_ctx, la_s, lb_s, lc_s, ld_s, ta);
    }
    if ((cpu_features & 256) == 0) { return 0 - 1; }
    let la: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, esz);
    let lb: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, esz);
    let lc: i32 = simd_arm64_rbp_lea_off_128half(slot_off_c, 0, esz);
    let ld: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, esz);
    return simd_arm64_fma_128_rbp(elf_ctx, la, lb, lc, ld, ta);
  }
  if (ta != 0) { return 0 - 1; }
  if ((cpu_features & 1) == 0) { return 0 - 1; }
  let da: i32 = simd_rbp_disp32(slot_off_a, lanes, esz);
  let db: i32 = simd_rbp_disp32(slot_off_b, lanes, esz);
  let dc: i32 = simd_rbp_disp32(slot_off_c, lanes, esz);
  let dd: i32 = simd_rbp_disp32(slot_off_dst, lanes, esz);
  // FMA = 128
  if ((cpu_features & 128) != 0) {
    if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
    if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
    if (simd_x86_movups_xmm2_from_rbp(elf_ctx, dc) != 0) { return 0 - 1; }
    if (simd_x86_vfmadd231ps_xmm0_xmm1_xmm2(elf_ctx) != 0) { return 0 - 1; }
  } else {
    if (simd_x86_movups_xmm0_from_rbp(elf_ctx, dc) != 0) { return 0 - 1; }
    if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
    if (simd_x86_mulps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
    if (simd_x86_movups_xmm1_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
    if (simd_x86_addps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
  }
  if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
  return 0;
}

// G-02f-211：xorps xmm0,xmm0
/** Exported function `simd_enc_x86_xorps_xmm0_zero`.
 * Implements `simd_enc_x86_xorps_xmm0_zero`.
 * @param elf_ctx *u8
 * @return i32
 */
#[no_mangle]
export function simd_enc_x86_xorps_xmm0_zero(elf_ctx: *u8): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  unsafe {
    let insn: u8[3] = [];
    insn[0] = 15; insn[1] = 87; insn[2] = 192;
    return simd_append(elf_ctx, &insn[0], 3);
  }
  return 0 - 1;
}

/** Exported function `simd_enc_x86_movups_xmm1_rbp_disp`.
 * Implements `simd_enc_x86_movups_xmm1_rbp_disp`.
 * @param elf_ctx *u8
 * @param disp i32
 * @return i32
 */
#[no_mangle]
export function simd_enc_x86_movups_xmm1_rbp_disp(elf_ctx: *u8, disp: i32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  return simd_x86_movups_xmm1_from_rbp(elf_ctx, disp);
}

/** Exported function `simd_enc_x86_addps_xmm0_xmm1`.
 * Implements `simd_enc_x86_addps_xmm0_xmm1`.
 * @param elf_ctx *u8
 * @return i32
 */
#[no_mangle]
export function simd_enc_x86_addps_xmm0_xmm1(elf_ctx: *u8): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  return simd_x86_addps_xmm0_xmm1(elf_ctx);
}

/** Exported function `simd_enc_x86_horizontal_addps_xmm0`.
 * Implements `simd_enc_x86_horizontal_addps_xmm0`.
 * @param elf_ctx *u8
 * @return i32
 */
#[no_mangle]
export function simd_enc_x86_horizontal_addps_xmm0(elf_ctx: *u8): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  // 0xee=238, 0x55=85
  if (simd_x86_pshufd_xmm1_xmm0(elf_ctx, 238 as u8) != 0) { return 0 - 1; }
  if (simd_x86_addps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_pshufd_xmm1_xmm0(elf_ctx, 85 as u8) != 0) { return 0 - 1; }
  return simd_x86_addps_xmm0_xmm1(elf_ctx);
}

/**
 * Hardware f32x4 horizontal sum into xmm0/s0 lane0.
 * x86: movups + pshufd/addps. aarch64: ld1 + faddp×2 → s0.
 * @param elf_ctx *u8 — ElfCodegenCtx*
 * @param slot_off i32 — Vec4f stack home (frame offset)
 * @param ta i32 — 0=x86_64 · 1=aarch64
 * @param cpu_features u32 — bit0 SSE · bit8 NEON · bit9 SVE
 * @return i32 — 0 ok; -1 unavailable/error
 * PLATFORM: LINUX|x86_64 SSE · LINUX|aarch64 NEON|SVE
 */
#[no_mangle]
export function simd_enc_try_hw_vector_hsum_f32x4_rbp(
  elf_ctx: *u8, slot_off: i32, ta: i32, cpu_features: u32
): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (slot_off < 0) { return 0 - 1; }
  if (ta == 1) {
    if ((cpu_features & 512) != 0) {
      let la_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off, 0, 4);
      return simd_arm64_sve_hsum_f32x4_to_s0_rbp(elf_ctx, la_s, ta);
    }
    if ((cpu_features & 256) == 0) { return 0 - 1; }
    let la: i32 = simd_arm64_rbp_lea_off_128half(slot_off, 0, 4);
    return simd_arm64_hsum_f32x4_to_s0_rbp(elf_ctx, la, ta);
  }
  if (ta != 0) { return 0 - 1; }
  if ((cpu_features & 1) == 0) { return 0 - 1; }
  let d: i32 = simd_rbp_disp32(slot_off, 4, 4);
  if (simd_x86_movups_xmm0_from_rbp(elf_ctx, d) != 0) { return 0 - 1; }
  return simd_enc_x86_horizontal_addps_xmm0(elf_ctx);
}

/**
 * Hardware f32x4 dot product into xmm0/s0 lane0.
 * @param elf_ctx *u8 — ElfCodegenCtx*
 * @param slot_off_a i32 — first Vec4f stack home
 * @param slot_off_b i32 — second Vec4f stack home
 * @param ta i32 — 0=x86_64 · 1=aarch64
 * @param cpu_features u32 — bit0 SSE · bit8 NEON · bit9 SVE
 * @return i32 — 0 ok; -1 unavailable/error
 * PLATFORM: LINUX|x86_64 SSE · LINUX|aarch64 NEON|SVE
 */
#[no_mangle]
export function simd_enc_try_hw_vector_dot_f32x4_rbp(
  elf_ctx: *u8, slot_off_a: i32, slot_off_b: i32, ta: i32, cpu_features: u32
): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (slot_off_a < 0) { return 0 - 1; }
  if (slot_off_b < 0) { return 0 - 1; }
  if (ta == 1) {
    if ((cpu_features & 512) != 0) {
      let la_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, 4);
      let lb_s: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, 4);
      return simd_arm64_sve_dot_f32x4_to_s0_rbp(elf_ctx, la_s, lb_s, ta);
    }
    if ((cpu_features & 256) == 0) { return 0 - 1; }
    let la: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, 4);
    let lb: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, 4);
    return simd_arm64_dot_f32x4_to_s0_rbp(elf_ctx, la, lb, ta);
  }
  if (ta != 0) { return 0 - 1; }
  if ((cpu_features & 1) == 0) { return 0 - 1; }
  let da: i32 = simd_rbp_disp32(slot_off_a, 4, 4);
  let db: i32 = simd_rbp_disp32(slot_off_b, 4, 4);
  if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
  if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
  if (simd_x86_mulps_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
  return simd_enc_x86_horizontal_addps_xmm0(elf_ctx);
}

/** Exported function `simd_enc_x86_movss_xmm0_rbp_disp`.
 * Implements `simd_enc_x86_movss_xmm0_rbp_disp`.
 * @param elf_ctx *u8
 * @param disp i32
 * @return i32
 */
#[no_mangle]
export function simd_enc_x86_movss_xmm0_rbp_disp(elf_ctx: *u8, disp: i32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  let prefix: u8[3] = [];
  prefix[0] = 243; prefix[1] = 15; prefix[2] = 17;
  let r: i32 = 0;
  unsafe { r = simd_append(elf_ctx, &prefix[0], 3); }
  if (r != 0) { return 0 - 1; }
  let modrm: u8 = 133;
  unsafe { r = simd_append(elf_ctx, &modrm, 1); }
  if (r != 0) { return 0 - 1; }
  unsafe { r = simd_append_disp32(elf_ctx, disp); }
  return r;
}

/** Exported function `simd_enc_f32_soa_col_movups_xmm1_at_idx`.
 * Implements `simd_enc_f32_soa_col_movups_xmm1_at_idx`.
 * @param elf_ctx *u8
 * @param off_col0 i32
 * @param off_i i32
 * @param ta i32
 * @return i32
 */
#[no_mangle]
export function simd_enc_f32_soa_col_movups_xmm1_at_idx(elf_ctx: *u8, off_col0: i32, off_i: i32, ta: i32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (off_col0 < 0) { return 0 - 1; }
  if (off_i < 0) { return 0 - 1; }
  if (ta != 0) { return 0 - 1; }
  let re1: i32 = 0;
  unsafe { re1 = backend_enc_load_rbp_to_rax_arch(elf_ctx, off_i, ta); }
  if (re1 != 0) { return 0 - 1; }
  let re2: i32 = 0;
  unsafe { re2 = backend_enc_lea_rbp_to_rbx_arch(elf_ctx, off_col0, ta); }
  if (re2 != 0) { return 0 - 1; }
  let insn: u8[4] = [];
  insn[0] = 15; insn[1] = 16; insn[2] = 12; insn[3] = 131;
  let r: i32 = 0;
  unsafe { r = simd_append(elf_ctx, &insn[0], 4); }
  if (r != 0) { return 0 - 1; }
  return 0;
}

/* ---- G-02f-212：binop@idx / pshufd / select ---- */

export extern "C" function backend_enc_lea_rbp_to_rax_arch(elf_ctx: *u8, offset: i32, ta: i32): i32;

// feature: SSE2=1 SSE41=2 AVX2=8 NEON=256 FMA=128

// G-02f-212：arm64 pshufd-imm8 128-bit half
/** Exported function `simd_arm64_pshufd_imm8_128_rbp`.
 * Implements `simd_arm64_pshufd_imm8_128_rbp`.
 * @param elf_ctx *u8
 * @param lea_src i32
 * @param lea_dst i32
 * @param imm8 i32
 * @param ta i32
 * @return i32
 */
#[no_mangle]
export function simd_arm64_pshufd_imm8_128_rbp(elf_ctx: *u8, lea_src: i32, lea_dst: i32, imm8: i32, ta: i32): i32 {
  let re3: i32 = 0;
  unsafe { re3 = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_src, ta); }
  if (re3 != 0) { return 0 - 1; }
  // ld1 {v0.4s}, [x0]
  if (simd_append_u32_le(elf_ctx, 1279293440) != 0) { return 0 - 1; }
  // mov v1.16b, v0.16b
  if (simd_append_u32_le(elf_ctx, 1319115777) != 0) { return 0 - 1; }
  let li: i32 = 0;
  while (li < 4) {
    let shift: i32 = li * 2;
    let tmp: i32 = imm8;
    let k: i32 = 0;
    while (k < shift) {
      tmp = tmp / 2;
      k = k + 1;
    }
    let src_lane: i32 = tmp & 3;
    let ins: u32 = simd_arm64_ins_v1_from_v0_s(li, src_lane);
    if (simd_append_u32_le(elf_ctx, ins) != 0) { return 0 - 1; }
    li = li + 1;
  }
  let re4: i32 = 0;
  unsafe { re4 = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_dst, ta); }
  if (re4 != 0) { return 0 - 1; }
  // st1 {v1.4s}, [x0]
  if (simd_append_u32_le(elf_ctx, 1275099137) != 0) { return 0 - 1; }
  return 0;
}

// G-02f-212：arm64 select 128
/** Exported function `simd_arm64_select_128_rbp`.
 * Implements `simd_arm64_select_128_rbp`.
 * @param elf_ctx *u8
 * @param lea_mask i32
 * @param lea_a i32
 * @param lea_b i32
 * @param lea_dst i32
 * @param is_f32 i32
 * @param ta i32
 * @return i32
 */
#[no_mangle]
export function simd_arm64_select_128_rbp(elf_ctx: *u8, lea_mask: i32, lea_a: i32, lea_b: i32, lea_dst: i32, is_f32: i32, ta: i32): i32 {
  let re5: i32 = 0;
  unsafe { re5 = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_mask, ta); }
  if (re5 != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293440) != 0) { return 0 - 1; } // ld1 v0
  let re6: i32 = 0;
  unsafe { re6 = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_a, ta); }
  if (re6 != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293441) != 0) { return 0 - 1; } // ld1 v1
  let re7: i32 = 0;
  unsafe { re7 = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_b, ta); }
  if (re7 != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293442) != 0) { return 0 - 1; } // ld1 v2
  if (is_f32 != 0) {
    if (simd_append_u32_le(elf_ctx, 1319159811) != 0) { return 0 - 1; } // fcmgt v3.4s, v0.4s, #0.0
    /* PLATFORM: MACOS|ARM64 — same BSL as i32. BIT Vd,Vn,Vm uses Vm as the
     * predicate, so BIT v3,v1,v2 treated b (v2=0.5 bits) as the mask and
     * mixed a with leftover compare bits (sel4[0] neither 2.0 nor 0.5).
     * BSL Vd,Vn,Vm = (Vd AND Vn) OR (~Vd AND Vm): dest=fcmgt, n=a, m=b. */
    if (simd_append_u32_le(elf_ctx, 1851923491) != 0) { return 0 - 1; } // bsl v3.16b, v1.16b, v2.16b
  } else {
    if (simd_append_u32_le(elf_ctx, 1319143427) != 0) { return 0 - 1; } // cmgt
    if (simd_append_u32_le(elf_ctx, 1851923491) != 0) { return 0 - 1; } // bsl
  }
  let re8: i32 = 0;
  unsafe { re8 = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_dst, ta); }
  if (re8 != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1275099139) != 0) { return 0 - 1; } // st1 v3
  return 0;
}

/** Exported function `simd_arm64_fbinop_128_rbp`.
 * NEON 128-bit lane-wise f32 binop: ld1 v0/v1, fadd|fmul|fsub, st1 v0.
 * @param elf_ctx *u8 — ELF codegen ctx
 * @param lea_a i32 — lea_rbp offset for operand a 16B home (lane0 low-end)
 * @param lea_b i32 — lea_rbp offset for operand b
 * @param lea_dst i32 — lea_rbp offset for dest
 * @param binop i32 — 0=fadd 1=fmul 2=fsub
 * @param ta i32 — must be 1 (aarch64)
 * @return i32 — 0 ok, -1 append/lea error
 * PLATFORM: MACOS|ARM64 · LINUX aarch64 ELF emit.
 */
#[no_mangle]
export function simd_arm64_fbinop_128_rbp(elf_ctx: *u8, lea_a: i32, lea_b: i32, lea_dst: i32, binop: i32, ta: i32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (ta != 1) { return 0 - 1; }
  let re_a: i32 = 0;
  unsafe { re_a = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_a, ta); }
  if (re_a != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293440) != 0) { return 0 - 1; } // ld1 {v0.4s}, [x0]
  let re_b: i32 = 0;
  unsafe { re_b = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_b, ta); }
  if (re_b != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293441) != 0) { return 0 - 1; } // ld1 {v1.4s}, [x0]
  if (binop == 0) {
    if (simd_append_u32_le(elf_ctx, 1310839808) != 0) { return 0 - 1; } // fadd v0.4s, v0.4s, v1.4s
  } else if (binop == 1) {
    if (simd_append_u32_le(elf_ctx, 1847712768) != 0) { return 0 - 1; } // fmul v0.4s, v0.4s, v1.4s
  } else {
    if (simd_append_u32_le(elf_ctx, 1319228416) != 0) { return 0 - 1; } // fsub v0.4s, v0.4s, v1.4s
  }
  let re_d: i32 = 0;
  unsafe { re_d = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_dst, ta); }
  if (re_d != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1275099136) != 0) { return 0 - 1; } // st1 {v0.4s}, [x0]
  return 0;
}

/**
 * SVE f32x4 lane binop with fixed VL4 predicate (exactly 4×f32 / 16B home).
 * Sequence: ptrue p0.s,VL4; ld1w z0/z1; fadd|fmul|fsub; st1w z0.
 * @param elf_ctx *u8 — ELF codegen ctx
 * @param lea_a i32 — lea_rbp offset for a
 * @param lea_b i32 — lea_rbp offset for b
 * @param lea_dst i32 — lea_rbp offset for dest
 * @param binop i32 — 0=fadd 1=fmul 2=fsub
 * @param ta i32 — must be 1 (aarch64)
 * @return i32 — 0 ok, -1 error
 * PLATFORM: LINUX|aarch64 SVE cross-emit gold · MACOS|ARM64 when SVE present.
 */
#[no_mangle]
export function simd_arm64_sve_fbinop_f32x4_rbp(
  elf_ctx: *u8, lea_a: i32, lea_b: i32, lea_dst: i32, binop: i32, ta: i32
): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (ta != 1) { return 0 - 1; }
  let re: i32 = 0;
  /* ptrue p0.s, VL4 — 0x2598e080 (exactly 4 active 32-bit lanes). */
  if (simd_append_u32_le(elf_ctx, 630775936) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_a, ta); }
  if (re != 0) { return 0 - 1; }
  /* ld1w {z0.s}, p0/z, [x0] — 0xa540a000 */
  if (simd_append_u32_le(elf_ctx, 2772475904) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_b, ta); }
  if (re != 0) { return 0 - 1; }
  /* ld1w {z1.s}, p0/z, [x0] — 0xa540a001 */
  if (simd_append_u32_le(elf_ctx, 2772475905) != 0) { return 0 - 1; }
  if (binop == 0) {
    /* fadd z0.s, p0/m, z0.s, z1.s — 0x65808020 */
    if (simd_append_u32_le(elf_ctx, 1702920224) != 0) { return 0 - 1; }
  } else if (binop == 1) {
    /* fmul z0.s, p0/m, z0.s, z1.s — 0x65828020 */
    if (simd_append_u32_le(elf_ctx, 1703051296) != 0) { return 0 - 1; }
  } else {
    /* fsub z0.s, p0/m, z0.s, z1.s — 0x65818020 */
    if (simd_append_u32_le(elf_ctx, 1702985760) != 0) { return 0 - 1; }
  }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_dst, ta); }
  if (re != 0) { return 0 - 1; }
  /* st1w {z0.s}, p0, [x0] — 0xe540e000 */
  if (simd_append_u32_le(elf_ctx, 3846234112) != 0) { return 0 - 1; }
  return 0;
}

/**
 * SVE i32x4 integer binop: ptrue VL4, ld1w×2, add|mul|sub, st1w.
 * Encodings verified via llvm-mc -mattr=+sve (add/mul/sub z0.s,p0/m,z0.s,z1.s).
 * @param elf_ctx *u8 — ELF codegen ctx
 * @param lea_a i32 — lea_rbp offset for a
 * @param lea_b i32 — lea_rbp offset for b
 * @param lea_dst i32 — lea_rbp offset for dest
 * @param binop i32 — 0=add 1=mul 2=sub
 * @param ta i32 — must be 1 (aarch64)
 * @return i32 — 0 ok, -1 error
 * PLATFORM: LINUX|aarch64 SVE cross-emit gold · MACOS|ARM64 when SVE present.
 */
#[no_mangle]
export function simd_arm64_sve_ibinop_i32x4_rbp(
  elf_ctx: *u8, lea_a: i32, lea_b: i32, lea_dst: i32, binop: i32, ta: i32
): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (ta != 1) { return 0 - 1; }
  let re: i32 = 0;
  /* ptrue p0.s, VL4 — 0x2598e080 */
  if (simd_append_u32_le(elf_ctx, 630775936) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_a, ta); }
  if (re != 0) { return 0 - 1; }
  /* ld1w {z0.s}, p0/z, [x0] — 0xa540a000 */
  if (simd_append_u32_le(elf_ctx, 2772475904) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_b, ta); }
  if (re != 0) { return 0 - 1; }
  /* ld1w {z1.s}, p0/z, [x0] — 0xa540a001 */
  if (simd_append_u32_le(elf_ctx, 2772475905) != 0) { return 0 - 1; }
  if (binop == 0) {
    /* add z0.s, p0/m, z0.s, z1.s — 0x04800020 */
    if (simd_append_u32_le(elf_ctx, 75497504) != 0) { return 0 - 1; }
  } else if (binop == 1) {
    /* mul z0.s, p0/m, z0.s, z1.s — 0x04900020 */
    if (simd_append_u32_le(elf_ctx, 76546080) != 0) { return 0 - 1; }
  } else {
    /* sub z0.s, p0/m, z0.s, z1.s — 0x04810020 */
    if (simd_append_u32_le(elf_ctx, 75563040) != 0) { return 0 - 1; }
  }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_dst, ta); }
  if (re != 0) { return 0 - 1; }
  /* st1w {z0.s}, p0, [x0] — 0xe540e000 */
  if (simd_append_u32_le(elf_ctx, 3846234112) != 0) { return 0 - 1; }
  return 0;
}

/**
 * SVE f32x4 fused multiply-add: dest = a + b*c (ptrue VL4, ld1w×3, fmla, st1w).
 * Encodings verified via llvm-mc -mattr=+sve (fmla z0,p0/m,z1,z2 = 0x65a20020).
 * @param elf_ctx *u8 — ELF codegen ctx
 * @param lea_a i32 — lea_rbp offset for a
 * @param lea_b i32 — lea_rbp offset for b
 * @param lea_c i32 — lea_rbp offset for c
 * @param lea_dst i32 — lea_rbp offset for dest
 * @param ta i32 — must be 1 (aarch64)
 * @return i32 — 0 ok, -1 error
 * PLATFORM: LINUX|aarch64 SVE cross-emit gold · MACOS|ARM64 when SVE present.
 */
#[no_mangle]
export function simd_arm64_sve_fma_f32x4_rbp(
  elf_ctx: *u8, lea_a: i32, lea_b: i32, lea_c: i32, lea_dst: i32, ta: i32
): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (ta != 1) { return 0 - 1; }
  let re: i32 = 0;
  /* ptrue p0.s, VL4 — 0x2598e080 */
  if (simd_append_u32_le(elf_ctx, 630775936) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_a, ta); }
  if (re != 0) { return 0 - 1; }
  /* ld1w {z0.s}, p0/z, [x0] — 0xa540a000 */
  if (simd_append_u32_le(elf_ctx, 2772475904) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_b, ta); }
  if (re != 0) { return 0 - 1; }
  /* ld1w {z1.s}, p0/z, [x0] — 0xa540a001 */
  if (simd_append_u32_le(elf_ctx, 2772475905) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_c, ta); }
  if (re != 0) { return 0 - 1; }
  /* ld1w {z2.s}, p0/z, [x0] — 0xa540a002 */
  if (simd_append_u32_le(elf_ctx, 2772475906) != 0) { return 0 - 1; }
  /* fmla z0.s, p0/m, z1.s, z2.s — 0x65a20020 (z0 += z1*z2) */
  if (simd_append_u32_le(elf_ctx, 1705115680) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_dst, ta); }
  if (re != 0) { return 0 - 1; }
  /* st1w {z0.s}, p0, [x0] — 0xe540e000 */
  if (simd_append_u32_le(elf_ctx, 3846234112) != 0) { return 0 - 1; }
  return 0;
}

/**
 * SVE f32x4 horizontal sum into s0: ptrue VL4, ld1w z0, faddv s0.
 * @param elf_ctx *u8 — ELF codegen ctx
 * @param lea_v i32 — lea_rbp offset for Vec4f home
 * @param ta i32 — must be 1
 * @return i32 — 0 ok, -1 error
 * PLATFORM: LINUX|aarch64 SVE cross-emit gold · MACOS|ARM64 when SVE present.
 */
#[no_mangle]
export function simd_arm64_sve_hsum_f32x4_to_s0_rbp(elf_ctx: *u8, lea_v: i32, ta: i32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (ta != 1) { return 0 - 1; }
  let re: i32 = 0;
  /* ptrue p0.s, VL4 — 0x2598e080 */
  if (simd_append_u32_le(elf_ctx, 630775936) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_v, ta); }
  if (re != 0) { return 0 - 1; }
  /* ld1w {z0.s}, p0/z, [x0] — 0xa540a000 */
  if (simd_append_u32_le(elf_ctx, 2772475904) != 0) { return 0 - 1; }
  /* faddv s0, p0, z0.s — 0x65802000 */
  if (simd_append_u32_le(elf_ctx, 1702895616) != 0) { return 0 - 1; }
  return 0;
}

/**
 * SVE f32x4 dot into s0: ptrue VL4, ld1w a/b, fmul, faddv.
 * @param elf_ctx *u8 — ELF codegen ctx
 * @param lea_a i32 — lea_rbp offset for a
 * @param lea_b i32 — lea_rbp offset for b
 * @param ta i32 — must be 1
 * @return i32 — 0 ok, -1 error
 * PLATFORM: LINUX|aarch64 SVE cross-emit gold · MACOS|ARM64 when SVE present.
 */
#[no_mangle]
export function simd_arm64_sve_dot_f32x4_to_s0_rbp(
  elf_ctx: *u8, lea_a: i32, lea_b: i32, ta: i32
): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (ta != 1) { return 0 - 1; }
  let re: i32 = 0;
  /* ptrue p0.s, VL4 — 0x2598e080 */
  if (simd_append_u32_le(elf_ctx, 630775936) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_a, ta); }
  if (re != 0) { return 0 - 1; }
  /* ld1w {z0.s}, p0/z, [x0] — 0xa540a000 */
  if (simd_append_u32_le(elf_ctx, 2772475904) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_b, ta); }
  if (re != 0) { return 0 - 1; }
  /* ld1w {z1.s}, p0/z, [x0] — 0xa540a001 */
  if (simd_append_u32_le(elf_ctx, 2772475905) != 0) { return 0 - 1; }
  /* fmul z0.s, p0/m, z0.s, z1.s — 0x65828020 */
  if (simd_append_u32_le(elf_ctx, 1703051296) != 0) { return 0 - 1; }
  /* faddv s0, p0, z0.s — 0x65802000 */
  if (simd_append_u32_le(elf_ctx, 1702895616) != 0) { return 0 - 1; }
  return 0;
}

/**
 * NEON f32x4 fma: dest = a + b*c (ld1 a/b/c, fmul v1*=v2, fadd v0+=v1, st1).
 * Reuses proven fmul/fadd opcodes from simd_arm64_fbinop_128_rbp.
 * @param elf_ctx *u8 — ELF codegen ctx
 * @param lea_a i32 — lea_rbp offset for a
 * @param lea_b i32 — lea_rbp offset for b
 * @param lea_c i32 — lea_rbp offset for c
 * @param lea_dst i32 — lea_rbp offset for dest
 * @param ta i32 — must be 1 (aarch64)
 * @return i32 — 0 ok, -1 error
 * PLATFORM: MACOS|ARM64 · LINUX aarch64 ELF emit.
 */
#[no_mangle]
export function simd_arm64_fma_128_rbp(
  elf_ctx: *u8, lea_a: i32, lea_b: i32, lea_c: i32, lea_dst: i32, ta: i32
): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (ta != 1) { return 0 - 1; }
  let re: i32 = 0;
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_a, ta); }
  if (re != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293440) != 0) { return 0 - 1; } // ld1 {v0.4s}, [x0]
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_b, ta); }
  if (re != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293441) != 0) { return 0 - 1; } // ld1 {v1.4s}, [x0]
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_c, ta); }
  if (re != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293442) != 0) { return 0 - 1; } // ld1 {v2.4s}, [x0]
  /* fmul v1.4s, v1.4s, v2.4s — 0x6E22DC21 */
  if (simd_append_u32_le(elf_ctx, 1847778337) != 0) { return 0 - 1; }
  /* fadd v0.4s, v0.4s, v1.4s — same as fbinop add */
  if (simd_append_u32_le(elf_ctx, 1310839808) != 0) { return 0 - 1; }
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_dst, ta); }
  if (re != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1275099136) != 0) { return 0 - 1; } // st1 {v0.4s}, [x0]
  return 0;
}

/**
 * NEON f32x4 horizontal sum into s0: ld1 v0; faddp v0.4s; faddp s0,v0.2s.
 * @param elf_ctx *u8 — ELF codegen ctx
 * @param lea_v i32 — lea_rbp offset for Vec4f home
 * @param ta i32 — must be 1
 * @return i32 — 0 ok, -1 error
 * PLATFORM: MACOS|ARM64 · LINUX aarch64 ELF emit.
 */
#[no_mangle]
export function simd_arm64_hsum_f32x4_to_s0_rbp(elf_ctx: *u8, lea_v: i32, ta: i32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (ta != 1) { return 0 - 1; }
  let re: i32 = 0;
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_v, ta); }
  if (re != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293440) != 0) { return 0 - 1; } // ld1 {v0.4s}, [x0]
  /* faddp v0.4s, v0.4s, v0.4s — 0x6E20D400 */
  if (simd_append_u32_le(elf_ctx, 1847596032) != 0) { return 0 - 1; }
  /* faddp s0, v0.2s — 0x7E30D800 */
  if (simd_append_u32_le(elf_ctx, 2117146624) != 0) { return 0 - 1; }
  return 0;
}

/**
 * NEON f32x4 dot into s0: ld1 a/b; fmul; faddp×2.
 * @param elf_ctx *u8 — ELF codegen ctx
 * @param lea_a i32 — lea_rbp offset for a
 * @param lea_b i32 — lea_rbp offset for b
 * @param ta i32 — must be 1
 * @return i32 — 0 ok, -1 error
 * PLATFORM: MACOS|ARM64 · LINUX aarch64 ELF emit.
 */
#[no_mangle]
export function simd_arm64_dot_f32x4_to_s0_rbp(
  elf_ctx: *u8, lea_a: i32, lea_b: i32, ta: i32
): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (ta != 1) { return 0 - 1; }
  let re: i32 = 0;
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_a, ta); }
  if (re != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293440) != 0) { return 0 - 1; } // ld1 {v0.4s}, [x0]
  unsafe { re = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_b, ta); }
  if (re != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293441) != 0) { return 0 - 1; } // ld1 {v1.4s}, [x0]
  if (simd_append_u32_le(elf_ctx, 1847712768) != 0) { return 0 - 1; } // fmul v0.4s, v0.4s, v1.4s
  if (simd_append_u32_le(elf_ctx, 1847596032) != 0) { return 0 - 1; } // faddp v0.4s, v0.4s, v0.4s
  if (simd_append_u32_le(elf_ctx, 2117146624) != 0) { return 0 - 1; } // faddp s0, v0.2s
  return 0;
}

/** Exported function `simd_arm64_ibinop_128_rbp`.
 * NEON 128-bit lane-wise i32 binop: ld1 v0/v1, add|mul|sub, st1 v0.
 * @param elf_ctx *u8 — ELF codegen ctx
 * @param lea_a i32 — lea_rbp offset for operand a 16B home (lane0 low-end)
 * @param lea_b i32 — lea_rbp offset for operand b
 * @param lea_dst i32 — lea_rbp offset for dest
 * @param binop i32 — 0=add 1=mul 2=sub
 * @param ta i32 — must be 1 (aarch64)
 * @return i32 — 0 ok, -1 append/lea error
 * PLATFORM: MACOS|ARM64 · LINUX aarch64 ELF emit.
 */
#[no_mangle]
export function simd_arm64_ibinop_128_rbp(elf_ctx: *u8, lea_a: i32, lea_b: i32, lea_dst: i32, binop: i32, ta: i32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (ta != 1) { return 0 - 1; }
  let re_a: i32 = 0;
  unsafe { re_a = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_a, ta); }
  if (re_a != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293440) != 0) { return 0 - 1; } // ld1 {v0.4s}, [x0]
  let re_b: i32 = 0;
  unsafe { re_b = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_b, ta); }
  if (re_b != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1279293441) != 0) { return 0 - 1; } // ld1 {v1.4s}, [x0]
  if (binop == 0) {
    if (simd_append_u32_le(elf_ctx, 1319207936) != 0) { return 0 - 1; } // add v0.4s, v0.4s, v1.4s
  } else if (binop == 1) {
    if (simd_append_u32_le(elf_ctx, 1319214080) != 0) { return 0 - 1; } // mul v0.4s, v0.4s, v1.4s
  } else {
    if (simd_append_u32_le(elf_ctx, 1856078848) != 0) { return 0 - 1; } // sub v0.4s, v0.4s, v1.4s
  }
  let re_d: i32 = 0;
  unsafe { re_d = backend_enc_lea_rbp_to_rax_arch(elf_ctx, lea_dst, ta); }
  if (re_d != 0) { return 0 - 1; }
  if (simd_append_u32_le(elf_ctx, 1275099136) != 0) { return 0 - 1; } // st1 {v0.4s}, [x0]
  return 0;
}

// G-02f-212：select seq
/** Exported function `simd_enc_emit_i32_select_xmm_seq`.
 * Implements `simd_enc_emit_i32_select_xmm_seq`.
 * @param elf_ctx *u8
 * @return i32
 */
#[no_mangle]
export function simd_enc_emit_i32_select_xmm_seq(elf_ctx: *u8): i32 {
  if (simd_x86_pxor_xmm3_xmm3(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_pcmpgtd_xmm2_xmm3(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_pand_xmm0_xmm2(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_pandn_xmm2_xmm1(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_por_xmm0_xmm2(elf_ctx) != 0) { return 0 - 1; }
  return 0;
}

/** Exported function `simd_enc_emit_f32_select_xmm_seq`.
 * Implements `simd_enc_emit_f32_select_xmm_seq`.
 * @param elf_ctx *u8
 * @return i32
 */
#[no_mangle]
export function simd_enc_emit_f32_select_xmm_seq(elf_ctx: *u8): i32 {
  if (simd_x86_xorps_xmm3_xmm3(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_cmpgtps_xmm2_xmm3(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_andps_xmm0_xmm2(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_andnps_xmm2_xmm1(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_orps_xmm0_xmm2(elf_ctx) != 0) { return 0 - 1; }
  return 0;
}

/** Exported function `simd_enc_emit_i32_select_ymm_seq`.
 * Implements `simd_enc_emit_i32_select_ymm_seq`.
 * @param elf_ctx *u8
 * @return i32
 */
#[no_mangle]
export function simd_enc_emit_i32_select_ymm_seq(elf_ctx: *u8): i32 {
  if (simd_x86_vpxor_ymm3_ymm3(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_vpcmpgtd_ymm2_ymm3(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_vpand_ymm0_ymm2(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_vpandn_ymm2_ymm1(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_vpor_ymm0_ymm2(elf_ctx) != 0) { return 0 - 1; }
  return 0;
}

/** Exported function `simd_enc_emit_f32_select_ymm_seq`.
 * Implements `simd_enc_emit_f32_select_ymm_seq`.
 * @param elf_ctx *u8
 * @return i32
 */
#[no_mangle]
export function simd_enc_emit_f32_select_ymm_seq(elf_ctx: *u8): i32 {
  if (simd_x86_vxorps_ymm3_ymm3(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_vcmpgtps_ymm2_ymm3(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_vandps_ymm0_ymm2(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_vandnps_ymm2_ymm1(elf_ctx) != 0) { return 0 - 1; }
  if (simd_x86_vorps_ymm0_ymm2(elf_ctx) != 0) { return 0 - 1; }
  return 0;
}

// G-02f-212：indexed binop
/** Exported function `simd_enc_try_hw_vector_binop_rbp_at_idx`.
 * Implements `simd_enc_try_hw_vector_binop_rbp_at_idx`.
 * @param elf_ctx *u8
 * @param off_a i32
 * @param off_b i32
 * @param off_d i32
 * @param off_i i32
 * @param array_n i32
 * @param binop_ko i32
 * @param lanes i32
 * @param esz i32
 * @param ta i32
 * @param cpu_features u32
 * @return i32
 */
#[no_mangle]
export function simd_enc_try_hw_vector_binop_rbp_at_idx(elf_ctx: *u8, off_a: i32, off_b: i32, off_d: i32, off_i: i32, array_n: i32, binop_ko: i32, lanes: i32, esz: i32, ta: i32, cpu_features: u32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (off_a < 0) { return 0 - 1; }
  if (off_b < 0) { return 0 - 1; }
  if (off_d < 0) { return 0 - 1; }
  if (off_i < 0) { return 0 - 1; }
  if (array_n <= 0) { return 0 - 1; }
  if (esz != 4) { return 0 - 1; }
  if (ta != 0) { return 0 - 1; }
  // Slot off_* is elem0 (array base), same convention as glue_emit_full_const_peel_c
  // (`off - start*esz`). Subtracting (n-1)*esz pointed at the last element so i=0
  // loaded padding and dst[0] stayed 0 (strip n=20 returned 0, not 6).
  let elem0_a: i32 = off_a;
  let elem0_b: i32 = off_b;
  let elem0_d: i32 = off_d;
  let re9: i32 = 0;
  unsafe { re9 = backend_enc_load_rbp_to_rax_arch(elf_ctx, off_i, ta); }
  if (re9 != 0) { return 0 - 1; }
  let re10: i32 = 0;
  unsafe { re10 = backend_enc_lea_rbp_to_rbx_arch(elf_ctx, elem0_a, ta); }
  if (re10 != 0) { return 0 - 1; }
  if (lanes == 8) {
    if ((cpu_features & 8) != 0) {
      if (simd_x86_vmovups_ymm0_from_rbx_rax4(elf_ctx) != 0) { return 0 - 1; }
      let re11: i32 = 0;
      unsafe { re11 = backend_enc_lea_rbp_to_rbx_arch(elf_ctx, elem0_b, ta); }
      if (re11 != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm1_from_rbx_rax4(elf_ctx) != 0) { return 0 - 1; }
      if (binop_ko == 5) {
        if (simd_x86_vpsubd_ymm0_ymm1(elf_ctx) != 0) { return 0 - 1; }
      } else if (binop_ko == 6) {
        if (simd_x86_vpmulld_ymm0_ymm1(elf_ctx) != 0) { return 0 - 1; }
      } else {
        if (simd_x86_vpaddd_ymm0_ymm1(elf_ctx) != 0) { return 0 - 1; }
      }
      let re12: i32 = 0;
      unsafe { re12 = backend_enc_lea_rbp_to_rbx_arch(elf_ctx, elem0_d, ta); }
      if (re12 != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm0_to_rbx_rax4(elf_ctx) != 0) { return 0 - 1; }
      return 0;
    }
  }
  if (lanes == 4) {
    if (binop_ko == 6) {
      if ((cpu_features & 2) == 0) { return 0 - 1; }
    } else {
      if ((cpu_features & 1) == 0) { return 0 - 1; }
    }
    if (simd_x86_movups_xmm0_from_rbx_rax4(elf_ctx) != 0) { return 0 - 1; }
    let re13: i32 = 0;
    unsafe { re13 = backend_enc_lea_rbp_to_rbx_arch(elf_ctx, elem0_b, ta); }
    if (re13 != 0) { return 0 - 1; }
    if (simd_x86_movups_xmm1_from_rbx_rax4(elf_ctx) != 0) { return 0 - 1; }
    if (binop_ko == 5) {
      if (simd_x86_psubd_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
    } else if (binop_ko == 6) {
      if (simd_x86_pmulld_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
    } else {
      if (simd_x86_paddd_xmm0_xmm1(elf_ctx) != 0) { return 0 - 1; }
    }
    let re14: i32 = 0;
    unsafe { re14 = backend_enc_lea_rbp_to_rbx_arch(elf_ctx, elem0_d, ta); }
    if (re14 != 0) { return 0 - 1; }
    if (simd_x86_movups_xmm0_to_rbx_rax4(elf_ctx) != 0) { return 0 - 1; }
    return 0;
  }
  return 0 - 1;
}

// G-02f-212：pshufd rbp
/** Exported function `simd_enc_try_pshufd_rbp`.
 * Implements `simd_enc_try_pshufd_rbp`.
 * @param elf_ctx *u8
 * @param slot_off_src i32
 * @param slot_off_dst i32
 * @param imm8 i32
 * @param lanes i32
 * @param ta i32
 * @param cpu_features u32
 * @return i32
 */
#[no_mangle]
export function simd_enc_try_pshufd_rbp(elf_ctx: *u8, slot_off_src: i32, slot_off_dst: i32, imm8: i32, lanes: i32, ta: i32, cpu_features: u32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (slot_off_src < 0) { return 0 - 1; }
  if (slot_off_dst < 0) { return 0 - 1; }
  let ds: i32 = simd_rbp_disp32(slot_off_src, lanes, 4);
  let dd: i32 = simd_rbp_disp32(slot_off_dst, lanes, 4);
  if (ta == 1) {
    // NEON = 256
    if ((cpu_features & 256) == 0) { return 0 - 1; }
    ds = simd_arm64_rbp_lea_off_128half(slot_off_src, 0, 4);
    dd = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, 4);
    if (lanes == 4) {
      return simd_arm64_pshufd_imm8_128_rbp(elf_ctx, ds, dd, imm8, ta);
    }
    if (lanes == 8) {
      let ds1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_src, 1, 4);
      let dd1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, 4);
      if (simd_arm64_pshufd_imm8_128_rbp(elf_ctx, ds, dd, imm8, ta) != 0) { return 0 - 1; }
      if (simd_arm64_pshufd_imm8_128_rbp(elf_ctx, ds1, dd1, imm8, ta) != 0) { return 0 - 1; }
      return 0;
    }
    return 0 - 1;
  }
  if (ta != 0) { return 0 - 1; }
  if (lanes == 8) {
    if ((cpu_features & 8) != 0) {
      if (simd_x86_vmovups_ymm0_from_rbp(elf_ctx, ds) != 0) { return 0 - 1; }
      if (simd_x86_vpshufd_ymm0_imm8(elf_ctx, imm8) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      return 0;
    }
    /* Symmetric Vec8i: two SSE2 pshufd (mask[i+4]==mask[i]+4). SSE2=1 */
    if ((cpu_features & 1) != 0) {
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, ds) != 0) { return 0 - 1; }
      if (simd_x86_pshufd_xmm0_imm8(elf_ctx, imm8) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, ds + 16) != 0) { return 0 - 1; }
      if (simd_x86_pshufd_xmm0_imm8(elf_ctx, imm8) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd + 16) != 0) { return 0 - 1; }
      return 0;
    }
  }
  if (lanes == 4) {
    if ((cpu_features & 1) != 0) {
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, ds) != 0) { return 0 - 1; }
      if (simd_x86_pshufd_xmm0_imm8(elf_ctx, imm8) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      return 0;
    }
  }
  return 0 - 1;
}

// G-02f-212：select rbp
/** Exported function `simd_enc_try_hw_vector_select_rbp`.
 * Implements `simd_enc_try_hw_vector_select_rbp`.
 * @param elf_ctx *u8
 * @param slot_off_mask i32
 * @param slot_off_a i32
 * @param slot_off_b i32
 * @param slot_off_dst i32
 * @param lanes i32
 * @param is_f32 i32
 * @param ta i32
 * @param cpu_features u32
 * @return i32
 */
#[no_mangle]
export function simd_enc_try_hw_vector_select_rbp(elf_ctx: *u8, slot_off_mask: i32, slot_off_a: i32, slot_off_b: i32, slot_off_dst: i32, lanes: i32, is_f32: i32, ta: i32, cpu_features: u32): i32 {
  if (elf_ctx == 0) { return 0 - 1; }
  if (slot_off_mask < 0) { return 0 - 1; }
  if (slot_off_a < 0) { return 0 - 1; }
  if (slot_off_b < 0) { return 0 - 1; }
  if (slot_off_dst < 0) { return 0 - 1; }
  let dm: i32 = simd_rbp_disp32(slot_off_mask, lanes, 4);
  let da: i32 = simd_rbp_disp32(slot_off_a, lanes, 4);
  let db: i32 = simd_rbp_disp32(slot_off_b, lanes, 4);
  let dd: i32 = simd_rbp_disp32(slot_off_dst, lanes, 4);
  if (ta == 1) {
    if ((cpu_features & 256) == 0) { return 0 - 1; }
    dm = simd_arm64_rbp_lea_off_128half(slot_off_mask, 0, 4);
    da = simd_arm64_rbp_lea_off_128half(slot_off_a, 0, 4);
    db = simd_arm64_rbp_lea_off_128half(slot_off_b, 0, 4);
    dd = simd_arm64_rbp_lea_off_128half(slot_off_dst, 0, 4);
    if (lanes == 4) {
      return simd_arm64_select_128_rbp(elf_ctx, dm, da, db, dd, is_f32, ta);
    }
    if (lanes == 8) {
      let dm1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_mask, 1, 4);
      let da1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_a, 1, 4);
      let db1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_b, 1, 4);
      let dd1: i32 = simd_arm64_rbp_lea_off_128half(slot_off_dst, 1, 4);
      if (simd_arm64_select_128_rbp(elf_ctx, dm, da, db, dd, is_f32, ta) != 0) { return 0 - 1; }
      if (simd_arm64_select_128_rbp(elf_ctx, dm1, da1, db1, dd1, is_f32, ta) != 0) { return 0 - 1; }
      return 0;
    }
    return 0 - 1;
  }
  if (ta != 0) { return 0 - 1; }
  if (lanes == 8) {
    if ((cpu_features & 8) != 0) {
      if (simd_x86_vmovups_ymm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (simd_x86_vmovups_ymm2_from_rbp(elf_ctx, dm) != 0) { return 0 - 1; }
      if (is_f32 != 0) {
        if (simd_enc_emit_f32_select_ymm_seq(elf_ctx) != 0) { return 0 - 1; }
      } else {
        if (simd_enc_emit_i32_select_ymm_seq(elf_ctx) != 0) { return 0 - 1; }
      }
      if (simd_x86_vmovups_ymm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      return 0;
    }
    /* Vec8i without AVX2: two SSE2 128-bit select seqs. */
    if ((cpu_features & 1) != 0) {
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm2_from_rbp(elf_ctx, dm) != 0) { return 0 - 1; }
      if (is_f32 != 0) {
        if (simd_enc_emit_f32_select_xmm_seq(elf_ctx) != 0) { return 0 - 1; }
      } else {
        if (simd_enc_emit_i32_select_xmm_seq(elf_ctx) != 0) { return 0 - 1; }
      }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da + 16) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db + 16) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm2_from_rbp(elf_ctx, dm + 16) != 0) { return 0 - 1; }
      if (is_f32 != 0) {
        if (simd_enc_emit_f32_select_xmm_seq(elf_ctx) != 0) { return 0 - 1; }
      } else {
        if (simd_enc_emit_i32_select_xmm_seq(elf_ctx) != 0) { return 0 - 1; }
      }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd + 16) != 0) { return 0 - 1; }
      return 0;
    }
  }
  if (lanes == 4) {
    if ((cpu_features & 1) != 0) {
      if (simd_x86_movups_xmm0_from_rbp(elf_ctx, da) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm1_from_rbp(elf_ctx, db) != 0) { return 0 - 1; }
      if (simd_x86_movups_xmm2_from_rbp(elf_ctx, dm) != 0) { return 0 - 1; }
      if (is_f32 != 0) {
        if (simd_enc_emit_f32_select_xmm_seq(elf_ctx) != 0) { return 0 - 1; }
      } else {
        if (simd_enc_emit_i32_select_xmm_seq(elf_ctx) != 0) { return 0 - 1; }
      }
      if (simd_x86_movups_xmm0_to_rbp(elf_ctx, dd) != 0) { return 0 - 1; }
      return 0;
    }
  }
  return 0 - 1;
}

/**
 * Slice presence marker for this translation unit.
 * w1525 (5.9): moved here from the host C seed rest; returns 0, the value
 * the former product rest returned. No product caller reads it. The ensure
 * nm gate only checks the symbol exists.
 * @return i32 — always 0
 * PLATFORM: SHARED — pure asm; no seed rest, no host cc.
 */
#[no_mangle]
export function simd_enc_slice_marker(): i32 {
  return 0;
}

/**
 * w1525 anchor: proves the object was built from this .x alone (no seed rest).
 * The ensure step and g05 refuse an object that lacks it.
 * @return i32 — always 1525
 * PLATFORM: SHARED — pure asm.
 */
#[no_mangle]
export function simd_enc_x_w1525_anchor(): i32 {
  return 1525;
}
