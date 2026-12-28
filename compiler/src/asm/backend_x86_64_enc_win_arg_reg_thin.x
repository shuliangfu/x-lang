// Windows Win64 arg-register moves.
// backend_x86_64_enc_c.x keeps these bodies behind cfg(target_os =
// "windows"). The Windows tip drops that tail of the TU, and
// asm_full_link_stubs.o then defines both names as return -1.
// Param home and every call that passes an argument hit those stubs.
// Each append is checked directly inside the exported function.
// A helper around the append compiles to an empty jump.
// g05 links this file ahead of the stubs. PE first-wins keeps it.
// PLATFORM: WINDOWS x86_64. Darwin and Linux do not link it.

export extern "C" function backend_enc_append_u8_c(elf_ctx: *u8, byte: i32): i32;

/**
 * Move incoming Win64 arg k into rax.
 * k=0..3 is rcx, rdx, r8, r9. k>=4 is mov rax, disp(%rbp)
 * with disp = 0x30 + 8*(k-4).
 * @param elf_ctx *u8 — emit context; null returns -1
 * @param k i32 — argument index, clamped to 0..63
 * @return i32 — 0 on success, -1 on failure
 * PLATFORM: WINDOWS x86_64.
 */
#[no_mangle]
export function arch_x86_64_enc_enc_mov_arg_reg_to_rax(elf_ctx: *u8, k: i32): i32 {
  let idx: i32 = k;
  let slot: i32 = 0;
  let off: i32 = 0;
  if (elf_ctx == 0) { return 0 - 1; }
  if (idx < 0) { idx = 0; }
  if (idx > 63) { idx = 63; }
  if (idx == 0) {
    // mov rax, rcx — 48 89 c8
    unsafe {
      if (backend_enc_append_u8_c(elf_ctx, 72) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 137) != 0) { return 0 - 1; }
      return backend_enc_append_u8_c(elf_ctx, 200);
    }
  }
  if (idx == 1) {
    // mov rax, rdx — 48 89 d0
    unsafe {
      if (backend_enc_append_u8_c(elf_ctx, 72) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 137) != 0) { return 0 - 1; }
      return backend_enc_append_u8_c(elf_ctx, 208);
    }
  }
  if (idx == 2) {
    // mov rax, r8 — 4c 89 c0
    unsafe {
      if (backend_enc_append_u8_c(elf_ctx, 76) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 137) != 0) { return 0 - 1; }
      return backend_enc_append_u8_c(elf_ctx, 192);
    }
  }
  if (idx == 3) {
    // mov rax, r9 — 4c 89 c8
    unsafe {
      if (backend_enc_append_u8_c(elf_ctx, 76) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 137) != 0) { return 0 - 1; }
      return backend_enc_append_u8_c(elf_ctx, 200);
    }
  }
  slot = idx - 4;
  off = 48 + slot * 8;
  if (off <= 127) {
    // mov rax, disp8(%rbp) — 48 8b 45 disp8
    unsafe {
      if (backend_enc_append_u8_c(elf_ctx, 72) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 139) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 69) != 0) { return 0 - 1; }
      return backend_enc_append_u8_c(elf_ctx, off & 255);
    }
  }
  // mov rax, disp32(%rbp) — 48 8b 85 disp32
  unsafe {
    if (backend_enc_append_u8_c(elf_ctx, 72) != 0) { return 0 - 1; }
    if (backend_enc_append_u8_c(elf_ctx, 139) != 0) { return 0 - 1; }
    if (backend_enc_append_u8_c(elf_ctx, 133) != 0) { return 0 - 1; }
    if (backend_enc_append_u8_c(elf_ctx, off & 255) != 0) { return 0 - 1; }
    if (backend_enc_append_u8_c(elf_ctx, (off / 256) & 255) != 0) { return 0 - 1; }
    if (backend_enc_append_u8_c(elf_ctx, (off / 65536) & 255) != 0) { return 0 - 1; }
    return backend_enc_append_u8_c(elf_ctx, (off / 16777216) & 255);
  }
}

/**
 * Move rax into outgoing Win64 arg k.
 * k=0..3 is rcx, rdx, r8, r9. k>=4 is mov disp(%rsp), rax
 * with disp = 0x20 + 8*(k-4).
 * @param elf_ctx *u8 — emit context; null returns -1
 * @param k i32 — argument index, clamped to 0..63
 * @return i32 — 0 on success, -1 on failure
 * PLATFORM: WINDOWS x86_64.
 */
#[no_mangle]
export function arch_x86_64_enc_enc_mov_rax_to_arg_reg(elf_ctx: *u8, k: i32): i32 {
  let idx: i32 = k;
  let slot: i32 = 0;
  let off: i32 = 0;
  if (elf_ctx == 0) { return 0 - 1; }
  if (idx < 0) { idx = 0; }
  if (idx > 63) { idx = 63; }
  if (idx == 0) {
    // mov rcx, rax — 48 89 c1
    unsafe {
      if (backend_enc_append_u8_c(elf_ctx, 72) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 137) != 0) { return 0 - 1; }
      return backend_enc_append_u8_c(elf_ctx, 193);
    }
  }
  if (idx == 1) {
    // mov rdx, rax — 48 89 c2
    unsafe {
      if (backend_enc_append_u8_c(elf_ctx, 72) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 137) != 0) { return 0 - 1; }
      return backend_enc_append_u8_c(elf_ctx, 194);
    }
  }
  if (idx == 2) {
    // mov r8, rax — 49 89 c0
    unsafe {
      if (backend_enc_append_u8_c(elf_ctx, 73) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 137) != 0) { return 0 - 1; }
      return backend_enc_append_u8_c(elf_ctx, 192);
    }
  }
  if (idx == 3) {
    // mov r9, rax — 49 89 c1
    unsafe {
      if (backend_enc_append_u8_c(elf_ctx, 73) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 137) != 0) { return 0 - 1; }
      return backend_enc_append_u8_c(elf_ctx, 193);
    }
  }
  slot = idx - 4;
  off = 32 + slot * 8;
  if (off <= 127) {
    // mov disp8(%rsp), rax — 48 89 44 24 disp8
    unsafe {
      if (backend_enc_append_u8_c(elf_ctx, 72) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 137) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 68) != 0) { return 0 - 1; }
      if (backend_enc_append_u8_c(elf_ctx, 36) != 0) { return 0 - 1; }
      return backend_enc_append_u8_c(elf_ctx, off & 255);
    }
  }
  // mov disp32(%rsp), rax — 48 89 84 24 disp32
  unsafe {
    if (backend_enc_append_u8_c(elf_ctx, 72) != 0) { return 0 - 1; }
    if (backend_enc_append_u8_c(elf_ctx, 137) != 0) { return 0 - 1; }
    if (backend_enc_append_u8_c(elf_ctx, 132) != 0) { return 0 - 1; }
    if (backend_enc_append_u8_c(elf_ctx, 36) != 0) { return 0 - 1; }
    if (backend_enc_append_u8_c(elf_ctx, off & 255) != 0) { return 0 - 1; }
    if (backend_enc_append_u8_c(elf_ctx, (off / 256) & 255) != 0) { return 0 - 1; }
    if (backend_enc_append_u8_c(elf_ctx, (off / 65536) & 255) != 0) { return 0 - 1; }
    return backend_enc_append_u8_c(elf_ctx, (off / 16777216) & 255);
  }
}
