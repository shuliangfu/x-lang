// Copyright (C) 2026 ShuLiangfu <admin@shuliangfu.com>
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// runtime_process_argv_windows.x — Windows x86_64 whole body of
// runtime_process_argv.o.
//
// One pure-asm shot. No seed rest, no gcc -E, no host cc, no retry.
// Getters prefer a codegen store in the globals. When those are still
// clear, they read kernel32 GetCommandLineA. That string is the official
// process command line, so argc is at least 1 when it is non-empty and
// argv[0] is that pointer. There is no constructor and no file-level
// store: this compiler drops those. Codegen in another translation
// unit may still store the globals.
//
// This file does not call malloc and does not put a buffer on the stack.
// process_args_count_c and process_arg_c are weakened after emit so
// std/process strong faces win.
//
// PLATFORM: WINDOWS x86_64. This file is compiled only on Windows.

/**
 * Argument count. Codegen may store here. This file never stores it.
 * PLATFORM: WINDOWS x86_64.
 */
export let xlang_process_argc: i32 = 0;

/**
 * Argument vector. Codegen may store here. This file never stores it.
 * The table is one pointer. Slot load is driver_argv_at.
 * PLATFORM: WINDOWS x86_64.
 */
export let xlang_process_argv: *u8 = 0 as *u8;

/**
 * Load argv[i] as an 8-byte little-endian pointer.
 * User links push this object without runtime_link_abi.o, so the load
 * cannot call driver_argv_at (that symbol is only in the compiler TU).
 * @param argv *u8 — process argv table; null → 0
 * @param i i32 — slot index; negative → 0
 * @return i64 — pointer bits, or 0
 * PLATFORM: WINDOWS x86_64.
 */
function process_argv_slot_i64(argv: *u8, i: i32): i64 {
  let off: i32 = 0;
  if (argv == 0 as *u8) {
    return 0;
  }
  if (i < 0) {
    return 0;
  }
  off = i * 8;
  unsafe {
    // Same LE cell as driver_abi_load_usize_le. Parens on the lit cast:
    // the Windows tip rejects a bare lit-as on the let RHS.
    let m: i64 = (256 as i64);
    let m2: i64 = m * m;
    let m4: i64 = m2 * m2;
    let a0: i64 = (argv[off] as i64);
    let a1: i64 = a0 + (argv[off + 1] as i64) * m;
    let a2: i64 = a1 + (argv[off + 2] as i64) * m2;
    let a3: i64 = a2 + (argv[off + 3] as i64) * (m2 * m);
    let a4: i64 = a3 + (argv[off + 4] as i64) * m4;
    let a5: i64 = a4 + (argv[off + 5] as i64) * (m4 * m);
    let a6: i64 = a5 + (argv[off + 6] as i64) * (m4 * m2);
    let a7: i64 = a6 + (argv[off + 7] as i64) * (m4 * m2 * m);
    return a7;
  }
  return 0;
}

/**
 * Doc anchor for this translation unit.
 * @return i32 — always 0
 * PLATFORM: WINDOWS x86_64.
 */
#[no_mangle]
export function runtime_process_argv_x_doc_anchor(): i32 {
  return 0;
}

/**
 * Wave anchor. g05 rejects an object that lacks this symbol, so a
 * host-cc of the C seed cannot be linked in its place.
 * @return i32 — always 0
 * PLATFORM: WINDOWS x86_64.
 */
#[no_mangle]
export function runtime_process_argv_x_w1529_anchor(): i32 {
  return 0;
}

/**
 * Official process command line. kernel32, not a guessed CRT global.
 * @return *u8 — command line, or null
 * PLATFORM: WINDOWS x86_64.
 */
export extern "C" function GetCommandLineA(): *u8;

/**
 * Public bind name. Windows has no constructor here, and this compiler
 * drops a store to the file-level argc/argv lets, so the bind stays a
 * no-op. The getters read GetCommandLineA when the globals are clear.
 * @return void
 * PLATFORM: WINDOWS x86_64.
 */
#[no_mangle]
export function xlang_process_argv_bind_from_crt_impl(): void {
  return;
}

/**
 * Public bind. Same no-op as the _impl.
 * @return void
 * PLATFORM: WINDOWS x86_64.
 */
#[no_mangle]
export function xlang_process_argv_bind_from_crt(): void {
  xlang_process_argv_bind_from_crt_impl();
}

/**
 * Read the process argc. Load the global into a local first: a bare
 * `return xlang_process_argc` folds to movabs $0, and the ensure rename
 * treats the first Lxml relocation in this function as the count.
 * A positive global with a non-null vector wins (codegen store).
 * Otherwise a non-empty GetCommandLineA means argc is at least 1.
 * @return i32 — argument count, or 0 when unset
 * PLATFORM: WINDOWS x86_64.
 */
#[no_mangle]
export function process_xlang_argc_get(): i32 {
  let n: i32 = 0;
  let bound: *u8 = 0;
  let cmd: *u8 = 0;
  let b: u8 = 0;
  n = xlang_process_argc;
  bound = xlang_process_argv;
  if (n > 0 && bound != 0 as *u8) {
    return n;
  }
  unsafe {
    cmd = GetCommandLineA();
  }
  if (cmd == 0 as *u8) {
    return 0;
  }
  b = cmd[0];
  if (b == 0) {
    return 0;
  }
  return 1;
}

/**
 * Read argv[i]. A negative index returns 0. When the globals are
 * already bound, the slot load is local. Otherwise index 0 is the
 * GetCommandLineA pointer and any other index is 0.
 * @param i i32 — argument index; negative is rejected
 * @return i64 — argument pointer bits in rax, or 0; link name unchanged
 * PLATFORM: WINDOWS — the installed product cannot asm-emit this *u8 return.
 */
#[no_mangle]
export function process_xlang_argv_get(i: i32): i64 {
  let n: i32 = 0;
  let bound: *u8 = 0;
  let cmd: *u8 = 0;
  let b: u8 = 0;
  if (i < 0) {
    return 0;
  }
  n = xlang_process_argc;
  bound = xlang_process_argv;
  if (n > 0 && bound != 0 as *u8) {
    if (i >= n) {
      return 0;
    }
    return process_argv_slot_i64(bound, i);
  }
  if (i != 0) {
    return 0;
  }
  unsafe {
    cmd = GetCommandLineA();
  }
  if (cmd == 0 as *u8) {
    return 0;
  }
  b = cmd[0];
  if (b == 0) {
    return 0;
  }
  return cmd as i64;
}

/**
 * Weak fallback for std/process/process.x process_args_count_c.
 * The ensure path weakens this name so the strong process.x body wins.
 * @return i32 — process_xlang_argc_get
 * PLATFORM: WINDOWS x86_64.
 */
#[no_mangle]
export function process_args_count_c(): i32 {
  return process_xlang_argc_get();
}

/**
 * Weak fallback for std/process/process.x process_arg_c.
 * The ensure path weakens this name so the strong process.x body wins.
 * @param i i32 — argument index
 * @return i64 — argument pointer bits in rax, or 0; link name unchanged
 * PLATFORM: WINDOWS — the installed product cannot asm-emit this *u8 return.
 */
#[no_mangle]
export function process_arg_c(i: i32): i64 {
  return process_xlang_argv_get(i);
}
