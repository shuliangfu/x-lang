// Copyright (C) 2026 ShuLiangfu <admin@shuliangfu.com>
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// Pure emit/argv flag helpers (G.9 English; body is authoritative).
// Pure emit/argv flag helpers (G.9 English; body is authoritative).
// Pure emit/argv flag helpers (G.9 English; body is authoritative).
// Pure emit/argv flag helpers (G.9 English; body is authoritative).
// Pure emit/argv flag helpers (G.9 English; body is authoritative).

/* Field layout matches compile.x DriverCompileState / seed SU. */
export struct RtEmitFlagsState {
  path_buf: u8[512];
  path_len: i32;
  out_path_buf: u8[512];
  out_path_len: i32;
  use_asm_backend: i32;
  target_arch: i32;
  target_buf: u8[512];
  target_len: i32;
  opt_level_buf: u8[8];
  opt_level_len: i32;
  use_lto: i32;
  backend_asm_explicit: i32;
  use_freestanding: i32;
  parse_saw_target: i32;
  target_cpu_buf: u8[128];
  target_cpu_len: i32;
  target_cpu_features: i32;
  print_target_cpu: i32;
  parse_saw_target_cpu: i32;
}

/** Slot load for an argv table passed as *u8. PLATFORM: SHARED. */
export extern "C" function driver_argv_at(argv: *u8, i: i32): *u8;

/** Return 1 iff NUL-terminated argv token `s` is exactly the two-byte flag "-E".
 * Compares bytes: 45 ('-'), 69 ('E'), 0. Null `s` is not a match.
 * Track-L: #[no_mangle] keeps surface short name (not rt_emit_flags_rt_argv_is_minus_E).
 * PLATFORM: SHARED — link-name contract; dual-host prove. */
#[no_mangle]
export function rt_argv_is_minus_E(s: *u8): i32 {
  if (s == 0 as *u8) {
    return 0;
  }
  // Exact match for "-E\0" via explicit byte checks (no strcmp).
  if (s[0] != 45) {
    return 0;
  }
  if (s[1] != 69) {
    return 0;
  }
  if (s[2] != 0) {
    return 0;
  }
  return 1;
}

/** Return 1 iff argv token `s` is exactly "-E-extern" (emit-extern flag).
 * Byte sequence: '-' 'E' '-' 'e' 'x' 't' 'e' 'r' 'n' NUL (45,69,45,101,120,116,101,114,110,0).
 * Track-L: #[no_mangle] keeps surface short name (not module-prefixed mangle).
 * PLATFORM: SHARED — link-name contract; dual-host prove. */
#[no_mangle]
export function rt_argv_is_minus_E_extern(s: *u8): i32 {
  if (s == 0 as *u8) {
    return 0;
  }
  // Exact match for "-E-extern\0" — nine payload bytes + terminator.
  if (s[0] != 45) {
    return 0;
  }
  if (s[1] != 69) {
    return 0;
  }
  if (s[2] != 45) {
    return 0;
  }
  if (s[3] != 101) {
    return 0;
  }
  if (s[4] != 120) {
    return 0;
  }
  if (s[5] != 116) {
    return 0;
  }
  if (s[6] != 101) {
    return 0;
  }
  if (s[7] != 114) {
    return 0;
  }
  if (s[8] != 110) {
    return 0;
  }
  if (s[9] != 0) {
    return 0;
  }
  return 1;
}

/** Scan argv[i..argc) for -E or -E-extern; return 1 if either appears.
 * Uses tail recursion with `i` as a parameter (not a local while-index) so codegen
 * does not mis-lift argv indexing into init_globals.
 * Track-L: #[no_mangle] keeps surface short name (not rt_emit_flags_rt_scan_argv_emit).
 * PLATFORM: SHARED — link-name contract; dual-host prove. */
#[no_mangle]
export function rt_scan_argv_emit(argc: i32, argv: *u8, i: i32): i32 {
  let s: *u8 = 0 as *u8;
  if (i >= argc) {
    return 0;
  }
  // Slot load stays in driver_argv_at. PLATFORM: SHARED.
  unsafe {
    s = driver_argv_at(argv, i);
  }
  if (rt_argv_is_minus_E(s) != 0) {
    return 1;
  }
  if (rt_argv_is_minus_E_extern(s) != 0) {
    return 1;
  }
  return rt_scan_argv_emit(argc, argv, i + 1);
}

/** Emit/argv flag helper; see signature and body for contracts. */
#[no_mangle]
export function driver_argv_has_emit_c_flag(argc: i32, argv: *u8): i32 {
  if (argc < 2) {
    return 0;
  }
  return rt_scan_argv_emit(argc, argv, 1);
}

/** Exported function `driver_compile_argv_set_use_lto_c`.
 * Implements `driver_compile_argv_set_use_lto_c`.
 * @param state *RtEmitFlagsState
 * @return void
 */
#[no_mangle]
export function driver_compile_argv_set_use_lto_c(state: *RtEmitFlagsState): void {
  if (state == 0 as *RtEmitFlagsState) {
    return;
  }
  state.use_lto = 1;
}

/** Exported function `driver_compile_argv_set_print_target_cpu_c`.
 * Implements `driver_compile_argv_set_print_target_cpu_c`.
 * @param state *RtEmitFlagsState
 * @return void
 */
#[no_mangle]
export function driver_compile_argv_set_print_target_cpu_c(state: *RtEmitFlagsState): void {
  if (state == 0 as *RtEmitFlagsState) {
    return;
  }
  state.print_target_cpu = 1;
}
