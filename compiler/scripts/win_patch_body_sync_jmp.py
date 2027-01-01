#!/usr/bin/env python3
"""
Post-link PE patch: leftover body_sync / emit_let_init / bake_array jmp to tip.

Root (w1010): Windows mega_body lives in the same egg runtime_pipeline_abi.o as
leftover body_sync (and tip emit_let_init). Same-TU REL32 keeps calling the
leftover even when a strong host-gcc twin is first-wins and leftover symbols are
weakened. Strip-symbol is refused while relocs name the symbol. Patching the
leftover entry to `jmp rel32` toward the strong T redirects mega without
rewriting the egg TU.

Also patches glue_block_body_emit_let_init: tip stack u8[256] vn smash breaks
f32 lets; host-gcc BSS twin is first-wins T but same-TU callers still hit W.

w1013: pipe_modlet_bake_array_lit_elems_to_data — egg has local e8 to Cap
residual bake; tip bake_elems first-wins T + weaken leftover; jmp W→T so
named i8 ARRAY packs at esz=1. Also patches *_cold local entry if present.

w1026: tip-compiled call_dispatch / enc_label publics first-win over Cap
residual `_impl` (or a later twin). Those fat .x bodies smash Win64 multi-arg
ABI and PE symbol values (2nd function Value=0; call reloc name truncated to
`t`). Cap residual `_impl` / later twin is correct. Patch earliest tip fat
entry to `jmp rel32` toward `_impl` (or the later twin). Do NOT swap in
backend_call_dispatch.o.bak (175735) — that cleared CG002 then SEGV/reloc
truncated at run. PLATFORM: WINDOWS tip bake stack.

w1027/w1028: call-surface fat→_impl jmp is OFF by default (w1521: Win
backend_call_dispatch.o uses the same full→thin tip ladder as POSIX; the
host-cc trampoline seed is gone). Re-enable with XLANG_WIN_FORCE_CALL_PATCH=1.
w1030: enc_label dual-T closed (authority only in enc_dispatch_thin; enc_c.x
no longer exports).
w1031: append_reloc dual-T closed (pabi_weak keeps earliest Cap EXTERNAL;
later tip-inject twin demoted STATIC via win_coff_keep_earliest_sym).
w1034: typed + absolute64 same demote; egg typed weakened when sidecar present.
PLATFORM: WINDOWS.

Usage (from compiler/ after g05 link):
  python3 scripts/win_patch_body_sync_jmp.py [xlang.exe]

PLATFORM: WINDOWS — no-op if not PE or symbols missing.
"""
from __future__ import annotations

import os
import struct
import subprocess
import sys
from pathlib import Path

# w1026/w1027/w1028: tip fat public → Cap residual _impl (call / string surface).
# w1027: host-cc thin trampolines first-win on Windows (ensure_win_call_dispatch_host_thin).
# w1028: call-surface jmp is OFF by default (trampoline already forwards to _impl).
# Escape: XLANG_WIN_FORCE_CALL_PATCH=1 re-enables fat→_impl jmp if tip fat reappears.
# w1030: enc_label removed from dual-T list (single T from enc_dispatch_thin).
# w1031: append_reloc removed (pabi_weak demotes later tip-inject twin).
# PLATFORM: WINDOWS.
_TIP_FAT_TO_IMPL: tuple[str, ...] = (
    "pipeline_asm_emit_call_elf_c",
    "pipeline_asm_emit_call_args_elf_c",
    "glue_asm_emit_call_with_cleanup",
    "glue_asm_emit_jmp_skip_string_then_lea",
    "glue_asm_emit_string_lit_ptr_rax_elf_c",
    "glue_emit_one_call_arg_elf_c",
    "glue_asm_string_lit_into",
    "glue_asm_try_emit_fmt_string_lit_import_call_elf_c",
    "glue_asm_enc_call_redirected",
    "glue_asm_build_call_export_sym_c",
)

# w1026 dual strong T table — enc_label (w1030) and append_reloc (w1031) closed.
# Empty: keep the helper for escape / future twins. PLATFORM: WINDOWS.
_TIP_FAT_EARLIEST_TO_LATER: tuple[str, ...] = ()

# w1497: names whose same-TU egg local (t) copy must jmp to the overlay T.
# PLATFORM: WINDOWS.
_STATIC_T_TO_OVERLAY: tuple[str, ...] = (
    "pipeline_asm_emit_param_home_elf_c",
    # w1499: 64-bit mul/mod/zero-check overlay (binop_wide.o).
    # w1546: f64×integer / f32↔f64 mixed arith, same object.
    "glue_emit_binop_mul_rax_rbx_elf_c",
    "pipeline_asm_emit_binop_mod_elf_c",
    "pipeline_asm_emit_divisor_zero_check_rbx_elf_c",
    "glue_emit_assign_rhs_mod_elf_c",
    "glue_try_emit_mixed_f32_f64_arith_elf_c",
    # w1501: module-let string pool baker overlay (modlet_strpool.o).
    "pipe_modlet_bake_string_lit_elem_to_data",
    # w1502: VAR assign gate overlay (assign_var_compound.o).
    "glue_emit_assign_var_elf_c",
    # w1510: STRUCT_LIT by-name field overlay (struct_lit_field.o).
    "pipeline_expr_struct_lit_field_offset_at",
    "pipeline_expr_struct_lit_field_type_ref_at",
    "glue_struct_lit_field_store_sz",
    # w1511: module-let scalar COMMON gate with f32 imm (modlet_float_imm.o).
    "pipe_modlet_scalar_init_common_imm",
    # w1521: >16B struct ABI (index_base_field.o, win_param_home.o, return_sret.o).
    "glue_emit_index_eff_addr_base_elf_c",
    "pipeline_asm_fill_param_slots",
    "pipeline_asm_emit_return_elf_impl",
    # w2060: widen_mixed arithmetic exports. demote-all-dual keeps the
    # cap-band external and leaves the earlier body as static t.
    # Same-TU relocs still enter that t, so fold it onto the overlay T
    # once the external has been weakened. glue_float_promote_src_ty_ref_c
    # has a single egg definition and stays out of this list.
    # PLATFORM: WINDOWS.
    "glue_emit_binop_add_rax_rbx_elf_c",
    "glue_emit_binop_sub_rbx_minus_rax_elf_c",
    "glue_emit_binop_sub_rax_minus_rbx_elf_c",
    # w2060: 9..16 named-field pair. The egg rec is dual T. demote keeps
    # the cap-band external and leaves the earlier body as static t.
    # Same-TU relocs still enter that t. Fold it onto the helpers T once
    # the external has been weakened. The private pair helper is not an
    # egg symbol and stays out of this list. PLATFORM: WINDOWS.
    "pipeline_asm_emit_expr_elf_rec",
    # DIG s261: Soft Cap call_arg_const_off host-cc; tip local t still
    # entered by emit_expr_elf_fast same-TU e8 → SEGV on return x.
    # PLATFORM: WINDOWS.
    "glue_call_arg_resolve_var_stack_off_elf_c",
    # DIG s262: Soft Cap load_var_dual_gp host-cc; tip local t still
    # entered by FAST same-TU e8 after VAROFF fold → SEGV on return x.
    # PLATFORM: WINDOWS.
    "glue_load_var_as_value_to_rax_rdx_elf_c",
    # DIG s263: Soft Cap needs_ptr_load host-cc; tip/typool 0x1168 SEGV.
    # PLATFORM: WINDOWS.
    "glue_local_var_slot_needs_ptr_load_elf_c",
    # DIG s264: Soft Cap holds_indirect_ptr host-cc; tip 0x8a8 SEGV.
    # PLATFORM: WINDOWS.
    "asm_local_var_slot_holds_indirect_ptr",
    # DIG s265: Soft Cap parse_body_lets_into host-cc; tip 0x11d8 P001.
    # PLATFORM: WINDOWS.
    "parser_parse_body_lets_into",
    # w2060: store-retval pair. The egg copy is dual T. demote keeps the
    # cap-band external and leaves the earlier body as static t. Same-TU
    # relocs still enter that t. Fold it onto this thin once the external
    # has been weakened. The private cell loader is not an egg symbol and
    # stays out of this list. PLATFORM: WINDOWS.
    "glue_store_retval_pair_to_rbp_elf_c",
    # The leftover rest addr_of returns unhandled when a VAR is not a
    # stack slot, so `return &g` of a module let fails CG002. The .x
    # body already leas the module-let cell. Same-TU egg calls still
    # enter the leftover t. Fold that t onto the .x T. The overlay
    # stays W because Windows lets the egg win. PLATFORM: WINDOWS.
    "pipeline_asm_emit_addr_of_elf_c",
)

# w1504 (10.30): egg copies of the i32 literal probe skip the wide check, so
# `a + 20000000000` loaded `mov $0xa817c800,%ebx` (low 32 bits). Fold every
# entry (T and same-TU t) onto the checked twin with the same signature
# (arena, expr_ref, out_imm) -> 1 only for an i32-fit INT/BOOL literal.
# PLATFORM: WINDOWS.
_ALIAS_TO_CHECKED: tuple[tuple[str, str], ...] = (
    ("pipeline_asm_expr_lit_i32_at_c", "pipeline_asm_cmp_expr_lit_i32_at"),
    # DIG s271: tip mega same-TU e8 still hits parser_parse_one_function_impl_tip
    # (parser_x.o redefine); Soft Cap first-wins the unprefixed name only.
    # Fold tip entry → Soft Cap; Soft Cap fallthrough calls tip+5 (skip this jmp).
    # PLATFORM: WINDOWS.
    ("parser_parse_one_function_impl_tip", "parser_parse_one_function_impl"),
    ("parse_one_function_impl_tip", "parser_parse_one_function_impl"),
)


def _nm(exe: Path) -> dict[str, list[tuple[int, str]]]:
    out = subprocess.check_output(["nm", str(exe)], text=True, errors="replace")
    syms: dict[str, list[tuple[int, str]]] = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[1] in "TtWw":
            syms.setdefault(parts[2], []).append((int(parts[0], 16), parts[1]))
    return syms


def _sections(exe: Path) -> list[tuple[int, int, int, str]]:
    out = subprocess.check_output(["objdump", "-h", str(exe)], text=True, errors="replace")
    secs: list[tuple[int, int, int, str]] = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 6 and parts[0].isdigit():
            try:
                secs.append(
                    (int(parts[3], 16), int(parts[5], 16), int(parts[2], 16), parts[1])
                )
            except ValueError:
                continue
    return secs


def _va_to_off(secs: list[tuple[int, int, int, str]], va: int) -> int:
    for vma, foff, size, _name in secs:
        if vma <= va < vma + size:
            return foff + (va - vma)
    raise SystemExit(f"win_patch_body_sync_jmp: VA {va:#x} not in sections")


def _patch_w_to_t(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    name: str,
    strong: list[int],
    weak: list[int],
) -> int:
    """Patch every weak entry to jmp the earliest strong T. Returns patch count."""
    if not strong or not weak:
        print(f"win_patch_body_sync_jmp: skip {name} (T/W missing)")
        return 0
    t_addr = min(strong)
    patched = 0
    for w_addr in weak:
        off = _va_to_off(secs, w_addr)
        disp = t_addr - (w_addr + 5)
        want = bytes([0xE9]) + struct.pack("<i", disp)
        if data[off : off + 5] == want:
            print(f"win_patch_body_sync_jmp: {name} already patched @{w_addr:#x}")
            continue
        data[off : off + 5] = want
        patched += 1
        print(f"win_patch_body_sync_jmp: {name} W={w_addr:#x} -> T={t_addr:#x}")
    return patched


def _patch_jmp(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    name: str,
    src: int,
    dst: int,
) -> int:
    """Write `jmp rel32` at src toward dst. Returns 1 if bytes changed."""
    if src == dst:
        return 0
    off = _va_to_off(secs, src)
    want = bytes([0xE9]) + struct.pack("<i", dst - (src + 5))
    if data[off : off + 5] == want:
        print(f"win_patch_body_sync_jmp: {name} already patched @{src:#x}")
        return 0
    data[off : off + 5] = want
    print(f"win_patch_body_sync_jmp: {name} @{src:#x} -> @{dst:#x}")
    return 1


def _patch_tip_fat_to_impl(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    syms: dict[str, list[tuple[int, str]]],
) -> int:
    """
    w1026: tip .x fat public first-wins over Cap residual `_impl`.
    Jump the earliest public T to `_impl`. PLATFORM: WINDOWS.

    w1028: OFF by default — host-cc thin trampolines already call `_impl`
    (w1027). Set XLANG_WIN_FORCE_CALL_PATCH=1 to re-enable. Legacy
    XLANG_WIN_SKIP_CALL_PATCH=1 still skips. w1030: enc_label dual-T closed.
    """
    force = os.environ.get("XLANG_WIN_FORCE_CALL_PATCH", "") == "1"
    skip = os.environ.get("XLANG_WIN_SKIP_CALL_PATCH", "") == "1"
    if skip or not force:
        print(
            "win_patch_body_sync_jmp: skip call-surface fat→_impl "
            "(default off; XLANG_WIN_FORCE_CALL_PATCH=1 to enable)"
        )
        return 0
    patched = 0
    for base in _TIP_FAT_TO_IMPL:
        impl = base + "_impl"
        pub = [a for a, k in syms.get(base, []) if k == "T"]
        dsts = [a for a, k in syms.get(impl, []) if k == "T"]
        if not pub or not dsts:
            print(f"win_patch_body_sync_jmp: skip {base} (T/_impl missing)")
            continue
        patched += _patch_jmp(data, secs, base, min(pub), min(dsts))
    return patched


def _patch_tip_fat_earliest_to_later(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    syms: dict[str, list[tuple[int, str]]],
) -> int:
    """
    w1026: dual strong T without `_impl` — earliest tip fat → later Cap twin.
    Opposite of bake_array fold (which keeps earliest). PLATFORM: WINDOWS.
    """
    patched = 0
    for name in _TIP_FAT_EARLIEST_TO_LATER:
        strong = sorted({a for a, k in syms.get(name, []) if k == "T"})
        if len(strong) < 2:
            print(f"win_patch_body_sync_jmp: skip {name} (need dual T)")
            continue
        patched += _patch_jmp(data, secs, name, strong[0], strong[1])
    return patched


def _patch_extra_t_to_primary(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    name: str,
    strong: list[int],
) -> int:
    """
    When weaken left multiple T (objcopy miss), keep the earliest-VA T as tip
    (PE first-wins → tip linked first → usually lowest address) and jmp remaining
    T entries to it. PLATFORM: WINDOWS bake_array / INDEX tip duplicates.
    """
    if len(strong) < 2:
        return 0
    t_addr = min(strong)
    patched = 0
    for extra in strong:
        if extra == t_addr:
            continue
        off = _va_to_off(secs, extra)
        disp = t_addr - (extra + 5)
        want = bytes([0xE9]) + struct.pack("<i", disp)
        if data[off : off + 5] == want:
            continue
        data[off : off + 5] = want
        patched += 1
        print(f"win_patch_body_sync_jmp: {name} extraT={extra:#x} -> T={t_addr:#x}")
    return patched


# w1486: binop VAR-slot cache. w1521 (10.57): the egg also carries two copies
# of the sret emit-ctx accessors (t + T, each with its own static). mega_body
# sets active/ret_sz/home_off through the t copy while the param_home /
# return_sret overlays read the T copy, so the callee never saw sret on Win
# (rcx taken as arg0, return did not copy to the hidden dest). Fold t onto T
# so there is one sret state. PLATFORM: WINDOWS.
_STATIC_STATE_FOLD_PREFIXES: tuple[str, ...] = (
    "glue_binop_var_slot_cache_",
    "pipeline_asm_emit_ctx_sret_",
)


def _patch_cache_static_to_global(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    syms: dict[str, list[tuple[int, str]]],
) -> int:
    """
    w1486: egg carries two binop VAR-slot caches — static wave210 copies (t,
    g_wave210_var_*) and global T copies (g_var_cache_*). Different egg
    glue_try_binop_load_operand copies call different sets, and the
    block-entry cache clear overlay can only reach the global T. Fold every
    static t entry onto its global T twin so there is one cache state.
    PLATFORM: WINDOWS.
    """
    patched = 0
    for name in sorted(syms):
        if not name.startswith(_STATIC_STATE_FOLD_PREFIXES):
            continue
        entries = syms[name]
        strong = [a for a, k in entries if k == "T"]
        local = [a for a, k in entries if k == "t"]
        if len(strong) != 1 or not local:
            continue
        for a in local:
            patched += _patch_jmp(data, secs, name + "(t)", a, strong[0])
    return patched


def _all_vas(syms: dict[str, list[tuple[int, str]]]) -> list[int]:
    return sorted({a for ents in syms.values() for a, k in ents if k in "TtWw"})


def _body_off(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    va: int,
    all_vas: list[int],
    cap: int,
) -> tuple[int, int] | None:
    """File span of va until the next symbol, capped. PLATFORM: WINDOWS."""
    end = va + cap
    for nxt in all_vas:
        if nxt > va:
            end = min(end, nxt)
            break
    if end <= va:
        return None
    try:
        off0 = _va_to_off(secs, va)
        off1 = _va_to_off(secs, end - 1) + 1
    except SystemExit:
        return None
    if off1 <= off0 or off1 > len(data):
        return None
    return off0, off1


def _replace_body(data: bytearray, off0: int, off1: int, old: bytes, new: bytes) -> int:
    if len(old) != len(new) or not old:
        return 0
    n = 0
    i = off0
    last = off1 - len(old)
    while i <= last:
        if data[i : i + len(old)] == old:
            data[i : i + len(old)] = new
            n += 1
            i += len(old)
        else:
            i += 1
    return n


def _entries(syms: dict[str, list[tuple[int, str]]], name: str) -> list[int]:
    return sorted({a for a, k in syms.get(name, []) if k in "Tt"})


def _body_calls(
    data: bytearray, off0: int, off1: int, va: int, dst: int
) -> bool:
    i = off0
    while i + 5 <= off1:
        if data[i] in (0xE8, 0xE9):
            rel = struct.unpack_from("<i", data, i + 1)[0]
            tgt = va + (i - off0) + 5 + rel
            if tgt == dst:
                return True
        i += 1
    return False


# cmp $0x10000,%rdx; jae. The replacement is jb + peel + jmp + nop pad.
# jmp rel32 sits at byte 0x13 and is rewritten to lexer_next_impl.
# PLATFORM: WINDOWS.
_NEXT_INTO_PREFIX = bytes.fromhex("4881fa0000010073")
_NEXT_INTO_BODY = (
    bytes.fromhex("4881fa00000100720a4d89c14c8b4208488b12e900000000")
    + b"\x90" * 24
)
_NEXT_INTO_JMP = 0x13

# mov (%rdx),%rax; mov 8(%rdx),%r10d; mov 0xc(%rdx),%r11d.
# Replacement keeps every internal branch inside the 288-byte leaf.
# PLATFORM: WINDOWS.
_PUNCT_PREFIX = bytes.fromhex("488b02448b5208448b5a0c")
_PUNCT_BODY = bytes.fromhex(
    "4889d04589c24d89c349c1eb20440fb64c24284589d84883c0014183c301"
    "4489ca41b90000000080fa28750b41b952000000e99000000080fa29750b"
    "41b953000000e98000000080fa7b750841b954000000eb7380fa7d750841"
    "b955000000eb6680fa3a750841b95b000000eb5980fa3b750841b95f0000"
    "00eb4c80fa5b750841b956000000eb3f80fa5d750841b957000000eb3280"
    "fa2c750841b95a000000eb2580fa3d750841b975000000eb1880fa2e7508"
    "41b95c000000eb0b80fa2a750641b962000000488901448951084489590c"
    "48c741100000000048c741180000000048c741200000000048c741280000"
    "000048c741300000000048c7413800000000448949104489511444894118"
    "4883e80148894140c3909090909090909090"
)


def _exact_body(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    va: int,
    all_vas: list[int],
    size: int,
) -> tuple[int, int] | None:
    """File span only when the next symbol is exactly size bytes later."""
    end = None
    for nxt in all_vas:
        if nxt > va:
            end = nxt
            break
    if end is None or end - va != size:
        return None
    try:
        off0 = _va_to_off(secs, va)
        off1 = _va_to_off(secs, end - 1) + 1
    except SystemExit:
        return None
    if off1 - off0 != size or off1 > len(data):
        return None
    return off0, off1


def _transplant_leaf(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    syms: dict[str, list[tuple[int, str]]],
    vas: list[int],
    name: str,
    prefix: bytes,
    body: bytes,
    jmp_off: int | None = None,
    jmp_sym: str | None = None,
) -> int:
    found: list[int] = []
    if jmp_sym is not None:
        found = [a for a, k in syms.get(jmp_sym, []) if k == "T"]
        if not found:
            print(f"win_patch_body_sync_jmp: skip {name} leaf ({jmp_sym} missing)")
            return 0
    n = 0
    for va in _entries(syms, name):
        span = _exact_body(data, secs, va, vas, len(body))
        if span is None:
            continue
        off0 = span[0]
        if data[off0 : off0 + len(prefix)] != prefix:
            continue
        dst = found[0] if len(found) == 1 else 0
        if jmp_off is not None and len(found) != 1:
            # The old leaf already branches to the live impl. Two T
            # copies exist; keep the one this leaf calls.
            j = off0
            while j + 5 <= off0 + len(body):
                if data[j] in (0xE8, 0xE9):
                    rel = struct.unpack_from("<i", data, j + 1)[0]
                    tgt = va + (j - off0) + 5 + rel
                    if tgt in found:
                        dst = tgt
                        break
                j += 1
            if dst == 0:
                print(f"win_patch_body_sync_jmp: skip {name} leaf @{va:#x} (impl not in body)")
                continue
        blob = bytearray(body)
        if jmp_off is not None:
            blob[jmp_off : jmp_off + 5] = bytes([0xE9]) + struct.pack("<i", dst - (va + jmp_off + 5))
        data[off0 : off0 + len(body)] = blob
        n += 1
        if jmp_off is None:
            print(f"win_patch_body_sync_jmp: {name} leaf @{va:#x}")
        else:
            print(f"win_patch_body_sync_jmp: {name} leaf @{va:#x} -> @{dst:#x}")
    return n


def _retarget_e8(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    src: int,
    dst: int,
) -> int:
    """Rewrite direct calls of src so they enter dst. PLATFORM: WINDOWS."""
    if src == dst:
        return 0
    n = 0
    for vma, foff, size, name in secs:
        if name != ".text":
            continue
        i = foff
        end = foff + size
        while i + 5 <= end and i + 5 <= len(data):
            if data[i] == 0xE8:
                rel = struct.unpack_from("<i", data, i + 1)[0]
                va = vma + (i - foff)
                if va + 5 + rel == src:
                    data[i + 1 : i + 5] = struct.pack("<i", dst - (va + 5))
                    n += 1
                    print(f"win_patch_body_sync_jmp: e8 @{va:#x} -> @{dst:#x}")
            i += 1
    return n


# X data[lex.pos] keeps rcx (the Lexer*) as the index: pos is offset 0.
# Callers pass rcx=*Lexer and rdx=*Slice {ptr,len}. The replacement loads
# [rcx]. advance_one is at byte 0x2f and xlang_panic_ at byte 0x48; both
# displacements are filled from the calls already in the old body.
# PLATFORM: WINDOWS.
_TAKE_BYTE_SIZE = 0xD0
_TAKE_BYTE_PREFIX = bytes.fromhex("554889e5534881ecd8010000")
_TAKE_BYTE_RAW = bytes.fromhex(
    "554889e553564883ec304889cb4889d6488b03488b56084839d07325"
    "488b160fb60402884424204889d90fb6542420e800000000"
    "0fb64424204883c4305e5b5dc3"
    "31d2b901000000e800000000"
)
_TAKE_BYTE_BODY = _TAKE_BYTE_RAW + b"\x90" * (_TAKE_BYTE_SIZE - len(_TAKE_BYTE_RAW))
_TAKE_BYTE_ADV = 0x2F
_TAKE_BYTE_PANIC = 0x48


def _e8_target_in(
    data: bytearray, off0: int, size: int, va: int, want: set[int]
) -> int | None:
    i = off0
    end = off0 + size
    while i + 5 <= end:
        if data[i] == 0xE8:
            rel = struct.unpack_from("<i", data, i + 1)[0]
            tgt = va + (i - off0) + 5 + rel
            if tgt in want:
                return tgt
        i += 1
    return None


def _patch_lexer_take_byte(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    syms: dict[str, list[tuple[int, str]]],
) -> int:
    """Rewrite each exact 0xD0 lexer_take_byte that still indexes by the pointer.

    PLATFORM: WINDOWS. A body that already starts with the replacement
    does not match the old prefix, so a second run changes nothing.
    """
    if len(_TAKE_BYTE_RAW) != 0x4D or len(_TAKE_BYTE_BODY) != _TAKE_BYTE_SIZE:
        print("win_patch_body_sync_jmp: skip lexer_take_byte (body size)")
        return 0
    vas = _all_vas(syms)
    adv_set = {a for a, k in syms.get("lexer_advance_one", []) if k in "Tt"}
    pan_set = {a for a, k in syms.get("xlang_panic_", []) if k in "TtWw"}
    n = 0
    for va in _entries(syms, "lexer_take_byte"):
        span = _exact_body(data, secs, va, vas, _TAKE_BYTE_SIZE)
        if span is None:
            print(f"win_patch_body_sync_jmp: skip lexer_take_byte @{va:#x} (span)")
            continue
        off0 = span[0]
        if data[off0 : off0 + len(_TAKE_BYTE_PREFIX)] != _TAKE_BYTE_PREFIX:
            continue
        adv = _e8_target_in(data, off0, _TAKE_BYTE_SIZE, va, adv_set)
        pan = _e8_target_in(data, off0, _TAKE_BYTE_SIZE, va, pan_set)
        if adv is None or pan is None:
            print(
                f"win_patch_body_sync_jmp: skip lexer_take_byte @{va:#x} "
                f"(adv={adv} pan={pan})"
            )
            continue
        blob = bytearray(_TAKE_BYTE_BODY)
        blob[_TAKE_BYTE_ADV : _TAKE_BYTE_ADV + 5] = bytes([0xE8]) + struct.pack(
            "<i", adv - (va + _TAKE_BYTE_ADV + 5)
        )
        blob[_TAKE_BYTE_PANIC : _TAKE_BYTE_PANIC + 5] = bytes([0xE8]) + struct.pack(
            "<i", pan - (va + _TAKE_BYTE_PANIC + 5)
        )
        data[off0 : off0 + _TAKE_BYTE_SIZE] = blob
        n += 1
        print(f"win_patch_body_sync_jmp: lexer_take_byte @{va:#x} -> pos load")
    return n


def _patch_lex_token_start(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    syms: dict[str, list[tuple[int, str]]],
) -> int:
    """Read LexerResult.token_start at byte 64, not at tok (byte 16).

    The Win asm body of peek_token_start does `lea -0x68(%rbp); add $0x10`
    and loads kind mixed with a smashed line. The filled buffer's qword
    at +64 is the source offset (hello.x `fmt` is 0x97). ident_ptr uses
    the same shape when the raw slot is also -0x68(%rbp). A body that
    already adds $0x40 does not match. PLATFORM: WINDOWS.
    """
    old = bytes.fromhex("488d459848894590488b4590480510000000488b00")
    new = bytes.fromhex("488d459848894590488b4590480540000000488b00")
    n = 0
    vas = _all_vas(syms)
    for name in (
        "parser_asm_lex_peek_token_start_c",
        "parser_asm_lex_peek_ident_ptr_c",
    ):
        for va in _entries(syms, name):
            span = _body_off(data, secs, va, vas, 0x800)
            if span is None:
                continue
            k = _replace_body(data, span[0], span[1], old, new)
            if k:
                n += k
                print(f"win_patch_body_sync_jmp: {name} token_start @64 x{k} @{va:#x}")
    return n


# 6-byte nop. Replaces one `mov %al, disp32(%rbx)` (88 83 xx xx xx xx).
# PLATFORM: WINDOWS.
_NOP6 = bytes.fromhex("660f1f440000")


def _nop_rbx_upward_zero(
    data: bytearray, off0: int, off1: int, opcode: bytes, step: int
) -> int:
    """Nop `mov %al/%eax, disp(%rbx)` once disp reaches saved rbp.

    opcode is `88 83` (byte, step 1) or `89 83` (dword, step 4). Each
    instruction is 6 bytes with a disp32. The base is `lea -0x18(%rbp)`,
    so disp >= 0x18 writes saved rbp and then the return address.
    Stores below that stay. A run already replaced with nops does not
    match. PLATFORM: WINDOWS.
    """
    n = 0
    i = off0
    while i + 6 <= off1:
        if data[i : i + 2] != opcode:
            i += 1
            continue
        disp = struct.unpack_from("<i", data, i + 2)[0]
        if disp != 0:
            i += 1
            continue
        j = i
        expect = 0
        while j + 6 <= off1 and data[j : j + 2] == opcode:
            d = struct.unpack_from("<i", data, j + 2)[0]
            if d != expect:
                break
            if d >= 0x18:
                data[j : j + 6] = _NOP6
                n += 1
            expect += step
            j += 6
        i = j if j > i else i + 1
    return n


def _patch_optional_exponent_calls(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    syms: dict[str, list[tuple[int, str]]],
) -> int:
    """Point baked exponent calls at the registers the callee homes.

    The PE body of lexer_apply_optional_exponent reads fval from xmm0,
    out_l from r9, and out_f from [rbp+0x30]. Call sites in the same
    image pass fval in xmm3 and both pointers on the stack, so the
    out_l store uses r9 (0) and f32 lex SIGSEGVs. Rewrite each site:
    movq xmm0, mov r9, and one stack word for out_f. A site already
    rewritten no longer matches. PLATFORM: WINDOWS.
    """
    targets = {va for va, _bind in syms.get("lexer_apply_optional_exponent", [])}
    if not targets:
        return 0
    prefix = bytes.fromhex("66480f6ed8")
    mov_rbp = bytes.fromhex("488b85")
    st20 = bytes.fromhex("4889442420")
    st28 = bytes.fromhex("4889442428")
    n = 0
    for vma, foff, size, _name in secs:
        end = min(foff + size, len(data))
        i = foff
        while i + 34 <= end:
            if data[i : i + 5] != prefix or data[i + 5 : i + 8] != mov_rbp:
                i += 1
                continue
            if data[i + 12 : i + 17] != st20 or data[i + 17 : i + 20] != mov_rbp:
                i += 1
                continue
            if data[i + 24 : i + 29] != st28 or data[i + 29] != 0xE8:
                i += 1
                continue
            va = vma + (i - foff)
            rel = struct.unpack_from("<i", data, i + 30)[0]
            dest = (va + 34 + rel) & 0xFFFFFFFFFFFFFFFF
            if dest not in targets:
                i += 1
                continue
            data[i + 4] = 0xC0
            data[i + 12 : i + 17] = bytes.fromhex("4989c19090")
            data[i + 28] = 0x20
            n += 1
            print(
                f"win_patch_body_sync_jmp: exponent call "
                f"@{va + 29:#x} -> {dest:#x}"
            )
            i += 34
    return n


def _patch_call_args_pad_zero(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    syms: dict[str, list[tuple[int, str]]],
) -> int:
    """Keep the call-args frame pad from zeroing the return address.

    The Win body of pipeline_asm_emit_expr_elf_for_call_args allocates
    the 16384-byte pad (chkstk 0xb318) but addresses it with
    `lea -0x18(%rbp)`. It unrolls a 256-byte `mov %al, disp(%rbx)` and
    a 128-dword `mov %eax, disp(%rbx)` from that slot. disp >= 0x18
    stores through saved rbp, the epilogue rets to a null PC, and
    println(1) / f32 SIGSEGV. The .x only stores pad[0].
    PLATFORM: WINDOWS.
    """
    name = "pipeline_asm_emit_expr_elf_for_call_args"
    n = 0
    vas = _all_vas(syms)
    for va in _entries(syms, name):
        span = _body_off(data, secs, va, vas, 0x8000)
        if span is None:
            continue
        off0, off1 = span
        b = _nop_rbx_upward_zero(data, off0, off1, bytes.fromhex("8883"), 1)
        d = _nop_rbx_upward_zero(data, off0, off1, bytes.fromhex("8983"), 4)
        if b or d:
            n += b + d
            print(
                f"win_patch_body_sync_jmp: {name} pad zero nop "
                f"byte x{b} dword x{d} @{va:#x}"
            )
    return n


def _patch_f64_as_classifier(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    syms: dict[str, list[tuple[int, str]]],
) -> int:
    """Redirect leftover f64-operand classifiers onto the EXPR_AS arm.

    glue_emit_binop_add_rax_rbx_elf_c calls
    glue_binop_operand_is_scalar_f64_elf_c with a relative e8 inside
    src/runtime_pipeline_abi.o. That call has no relocation, and g05
    does not rebuild the mega object, so a new T of the same name
    never runs. The cast `((dig - 48) as f64)` is EXPR_AS (kind 54).
    The leftover classifier has no EXPR_AS arm, so the add stays a
    32-bit integer add of the IEEE bits. Jump every T and local t
    entry to glue_binop_operand_is_scalar_f64_as_c before the old
    prologue. Args stay in rcx/rdx/r8. The new body must not call
    the old symbol. PLATFORM: WINDOWS.
    """
    dsts = [
        a
        for a, k in syms.get("glue_binop_operand_is_scalar_f64_as_c", [])
        if k == "T"
    ]
    srcs = _entries(syms, "glue_binop_operand_is_scalar_f64_elf_c")
    if not dsts or not srcs:
        print(
            "win_patch_body_sync_jmp: skip f64 as-class "
            f"(src={len(srcs)} dst={len(dsts)})"
        )
        return 0
    dst = min(dsts)
    n = 0
    for src in srcs:
        n += _patch_jmp(
            data, secs, "glue_binop_operand_is_scalar_f64_elf_c", src, dst
        )
    return n


def _patch_win_lex_coff_product(
    data: bytearray,
    secs: list[tuple[int, int, int, str]],
    syms: dict[str, list[tuple[int, str]]],
) -> int:
    """
    Same-TU X bodies stay on the PE after the Win64 leaf and the host
    post_parse are linked. Fix the bodies the user -o path actually
    enters. Skip a pattern that is already corrected.

    lexer_write_tok_into adds 8 before lexer_store_token; the token is
    at out+16. Do not jmp that body onto the .s memcpy leaf: the leaf
    copies a packed Token, and this body hands lexer_store_token an
    8-byte-stride image.

    lexer_emit_ident_token stores ident_len at local+0x30, one past the
    48-byte token (ident_len is +0x28). lexer_emit_int_token reads ival
    from the Win64 shadow at rbp+0x10; the stack arg is rbp+0x40, and
    the i64 field is token+0x10.

    driver_run_compiler_full_x_post_parse_impl_c reads use_asm at +0x20.
    driver_run_compiler_full_x_post_parse reads +0x408. Retarget the
    e8 that calls the impl. Do not overwrite the impl entry: that
    entry jmp faults this PE. Skip the retarget when the host body
    itself calls the impl.

    The first-wins lexer_next_into shim spills a by-value Lexer and
    passes a stack pointer. Callers pass the 16-byte Lexer in rdx+r8.
    Replace that exact 48-byte leaf with a peel that tail-jmps
    lexer_next_impl (the e9 displacement is filled from the symbol).
    The first-wins lexer_next_punct_into reads a Lexer pointer; the
    same callers pass pos/linecol in registers and the byte on the
    stack. Replace that exact 288-byte leaf. Both replacements are
    internal except the one filled jmp. A leaf that is already the
    replacement does not match the old prefix.

    mov $0x900000,%eax followed by mov %rax,slot is a length offset
    (named const 0 emitted as the previous const). The same immediate
    followed by cmp is the 9 MiB cap and must stay. The append store
    lea indexes len with no +4; payload bytes start at +4.
    PLATFORM: WINDOWS.
    """
    patched = 0
    vas = _all_vas(syms)
    patched += _transplant_leaf(
        data,
        secs,
        syms,
        vas,
        "lexer_next_into",
        _NEXT_INTO_PREFIX,
        _NEXT_INTO_BODY,
        _NEXT_INTO_JMP,
        "lexer_next_impl",
    )
    patched += _transplant_leaf(
        data,
        secs,
        syms,
        vas,
        "lexer_next_punct_into",
        _PUNCT_PREFIX,
        _PUNCT_BODY,
    )
    add8 = bytes.fromhex("480508000000")
    add16 = bytes.fromhex("480510000000")
    for va in _entries(syms, "lexer_write_tok_into"):
        span = _body_off(data, secs, va, vas, 0x200)
        if span is None:
            continue
        n = _replace_body(data, span[0], span[1], add8, add16)
        if n:
            patched += n
            print(f"win_patch_body_sync_jmp: lexer_write_tok_into +16 x{n} @{va:#x}")
    ident_old = bytes.fromhex("488b45d848985b53898330000000")
    ident_new = bytes.fromhex("488b45d848985b53898328000000")
    for va in _entries(syms, "lexer_emit_ident_token"):
        span = _body_off(data, secs, va, vas, 0x200)
        if span is None:
            continue
        n = _replace_body(data, span[0], span[1], ident_old, ident_new)
        if n:
            patched += n
            print(f"win_patch_body_sync_jmp: lexer_emit_ident_token ident_len x{n} @{va:#x}")
    ival_old = bytes.fromhex("488b45384898488945c0488b4510488945b8")
    ival_new = bytes.fromhex("488b45384898488945c0488b4540488945b8")
    st_old = bytes.fromhex("488b45b85b5348898318000000")
    st_new = bytes.fromhex("488b45b85b5348898310000000")
    for va in _entries(syms, "lexer_emit_int_token"):
        span = _body_off(data, secs, va, vas, 0x200)
        if span is None:
            continue
        n = _replace_body(data, span[0], span[1], ival_old, ival_new)
        n += _replace_body(data, span[0], span[1], st_old, st_new)
        if n:
            patched += n
            print(f"win_patch_body_sync_jmp: lexer_emit_int_token ival x{n} @{va:#x}")
    impls = _entries(syms, "driver_run_compiler_full_x_post_parse_impl_c")
    goods = [a for a, k in syms.get("driver_run_compiler_full_x_post_parse", []) if k == "T"]
    if len(impls) == 1 and len(goods) == 1:
        dst = goods[0]
        src = impls[0]
        span = _body_off(data, secs, dst, vas, 0x400)
        calls = False if span is None else _body_calls(data, span[0], span[1], dst, src)
        if calls:
            print("win_patch_body_sync_jmp: skip post_parse retarget (host body calls impl)")
        else:
            patched += _retarget_e8(data, secs, src, dst)
    else:
        print(
            "win_patch_body_sync_jmp: skip post_parse retarget "
            f"(impl={len(impls)} host={len(goods)})"
        )
    imm = b"\xb8\x00\x00\x90\x00"
    zero = b"\xb8\x00\x00\x00\x00"
    lea_old = bytes.fromhex("488b45d048984889c358488d0418")
    lea_new = bytes.fromhex("488b5dd083c30458488d04189090")
    for name, cap, do_lea in (
        ("uasb_out_append", 0x400, True),
        ("seed_platform_coff_write_coff_o_to_buf", 0x4000, False),
    ):
        for va in _entries(syms, name):
            span = _body_off(data, secs, va, vas, cap)
            if span is None:
                continue
            n = 0
            i = span[0]
            while i + 7 <= span[1]:
                if data[i : i + 5] == imm and data[i + 5] == 0x48 and data[i + 6] == 0x89:
                    data[i : i + 5] = zero
                    n += 1
                    i += 5
                else:
                    i += 1
            if do_lea:
                n += _replace_body(data, span[0], span[1], lea_old, lea_new)
            if n:
                patched += n
                print(f"win_patch_body_sync_jmp: {name} coff-out x{n} @{va:#x}")
    patched += _patch_lexer_take_byte(data, secs, syms)
    patched += _patch_lex_token_start(data, secs, syms)
    patched += _patch_call_args_pad_zero(data, secs, syms)
    patched += _patch_optional_exponent_calls(data, secs, syms)
    patched += _patch_f64_as_classifier(data, secs, syms)
    return patched


def main() -> int:
    exe = Path(sys.argv[1] if len(sys.argv) > 1 else "xlang.exe")
    if not exe.is_file():
        print(f"win_patch_body_sync_jmp: skip missing {exe}", file=sys.stderr)
        return 0
    # PE only — Mach-O/ELF tip objects do not need this.
    try:
        fmt = subprocess.check_output(["objdump", "-f", str(exe)], text=True, errors="replace")
    except Exception:
        return 0
    if "pei-x86-64" not in fmt and "pe-x86-64" not in fmt:
        return 0

    syms = _nm(exe)
    secs = _sections(exe)
    data = bytearray(exe.read_bytes())
    names = (
        "backend_emit_block_body_sync_elf",
        "pipeline_asm_emit_block_body_sync_elf",
        "glue_block_body_emit_let_init",
        # w1013/w1018 true-pack ARRAY i8 bake / INDEX load / assign / force_esz.
        # PLATFORM: WINDOWS.
        "pipe_modlet_bake_array_lit_elems_to_data",
        "pipeline_asm_index_elem_byte_sz_c",
        "glue_index_elem_byte_sz_from_type_ref_c",
        "pipeline_asm_index_elem_byte_sz",
        "pipeline_asm_emit_index_elf_c",
        "glue_emit_index_load_arms_elf_c",
        "glue_emit_assign_index_elf_c",
        "glue_array_lit_force_esz_from_elem_type_c",
        "pipeline_asm_array_lit_elem_byte_sz_c",
        "glue_fixed_array_total_bytes_c",
        # w1023 nested ARRAY_LIT local let-init. PLATFORM: WINDOWS.
        "pipeline_asm_emit_vector_let_init_elf_c_u8_ptr_u8_ptr_i32_u8_ptr_i32_i32_reti32",
        "pipeline_asm_emit_vector_let_init_elf_c",
        # w1024 module VAR → local fixed-array let-init. PLATFORM: WINDOWS.
        "glue_emit_fixed_array_type_let_init_elf_c",
        # w1032: leaf scratch floor skip overlay. PLATFORM: WINDOWS.
        "pipeline_asm_compute_frame_size_c",
        # w1041: call_spill (n+1)*8 overlay. PLATFORM: WINDOWS.
        "glue_asm_sum_block_call_spill_bytes",
        # w1487: egg tail-jmp peer → off overlay (return 0). PLATFORM: WINDOWS.
        "w499_mega_try_tail_jmp",
        # w1497: param_home canonicalize overlay. PLATFORM: WINDOWS.
        "pipeline_asm_emit_param_home_elf_c",
        # w1499: 64-bit mul/mod/zero-check overlay. PLATFORM: WINDOWS.
        # w1546: f64×integer / f32↔f64 mixed arith, same object.
        "glue_emit_binop_mul_rax_rbx_elf_c",
        "pipeline_asm_emit_binop_mod_elf_c",
        "pipeline_asm_emit_divisor_zero_check_rbx_elf_c",
        "glue_emit_assign_rhs_mod_elf_c",
        "glue_try_emit_mixed_f32_f64_arith_elf_c",
        # w1501: module-let string pool baker overlay. PLATFORM: WINDOWS.
        "pipe_modlet_bake_string_lit_elem_to_data",
        # w1502: VAR assign gate overlay. PLATFORM: WINDOWS.
        "glue_emit_assign_var_elf_c",
        # w1510: STRUCT_LIT by-name field overlay. PLATFORM: WINDOWS.
        "pipeline_expr_struct_lit_field_offset_at",
        "pipeline_expr_struct_lit_field_type_ref_at",
        "glue_struct_lit_field_store_sz",
        # w1511: module-let f32 imm COMMON gate overlay. PLATFORM: WINDOWS.
        "pipe_modlet_scalar_init_common_imm",
        # w1521: >16B struct ABI overlays. PLATFORM: WINDOWS.
        "glue_emit_index_eff_addr_base_elf_c",
        "pipeline_asm_fill_param_slots",
        "pipeline_asm_emit_return_elf_impl",
        # w2055: enum ns tag / cmp rhs tag thin (egg 32-byte base_buf).
        # PLATFORM: WINDOWS.
        "pipeline_expr_enum_namespace_field_tag",
        "pipeline_asm_cmp_enum_rhs_tag_c",
        # w2055: assign thin (egg deref assign stores rax only).
        # PLATFORM: WINDOWS.
        "pipeline_asm_emit_assign_elf_c",
        # w2055: w156 guard thin (egg INDEX assign-address cache hit).
        # PLATFORM: WINDOWS.
        "glue_index_assign_addr_cache_hit",
        "glue_emit_struct_type_let_init_elf_c",
        # w2060: call-arg packer thin (egg for_call_args predates the
        # fixed-array FIELD decay fix). PLATFORM: WINDOWS.
        "pipeline_asm_emit_expr_elf_for_call_args",
        # w2060: collect-imports thin. The egg T calls lexer_init; after
        # weaken, same-TU relocs still enter that body, so fold W onto the
        # tip T. Not a local-t name. PLATFORM: WINDOWS.
        "xlang_module_collect_imports_from_buf",
        # DIG s237: tipU rt_rec_next_tok / skip_ws_comment break-as-jmp hang.
        # Host-cc twins first-wins; fold leftover tipU T → earliest. PLATFORM: WINDOWS.
        "rt_rec_next_tok",
        "rt_rec_skip_ws_comment",
        # DIG s247: tipU generic_bound_scan EOF break→while hang after
        # FINISH_OK; host-cc twin first-wins; fold leftover tipU. PLATFORM: WINDOWS.
        "parser_asm_generic_bound_scan_into_c",
        # DIG s247 residual: tipU peek_kind uninit kind@EOF; Soft Cap memset.
        # PLATFORM: WINDOWS.
        "parser_asm_lex_peek_kind_c",
        # DIG s238: tipU alloc/parse_argv/init shallow-lea smash; fold
        # leftover tipU T → host-cc earliest. PLATFORM: WINDOWS.
        "driver_compile_state_alloc_c",
        "driver_compile_parse_argv_impl_c",
        "driver_compile_parse_argv_init_c",
        "cfg_sync_compile_target_from_state_c",
        "driver_compile_resolve_target_cpu_c",
        # DIG s239: tipU driver_check_only_get cmp-pointer-as-flag; fold
        # leftover tipU T → host-cc earliest. PLATFORM: WINDOWS.
        "driver_check_only_get",
        # DIG s252/s253: Soft Cap uasb_zero + coff_machine_ok; same-TU
        # coff_write e8 tipU — dual-T fold tipU → Soft Cap earliest.
        # PLATFORM: WINDOWS.
        "user_asm_seed_bridge_uasb_zero",
        "user_asm_seed_bridge_uasb_coff_machine_ok",
        # DIG s254: Soft Cap uasb_rd32/wr32 (full 64-bit p+off); tipU
        # truncates p to 32-bit under ASLR. PLATFORM: WINDOWS.
        "uasb_rd32",
        "user_asm_seed_bridge_uasb_wr32",
        # DIG s255: Soft Cap uasb_sym_at / sym_name_ptr (64-bit ctx+off);
        # tipU add %eax truncates. PLATFORM: WINDOWS.
        "user_asm_seed_bridge_uasb_sym_at",
        "user_asm_seed_bridge_uasb_sym_name_ptr",
        # DIG s256: Soft Cap driver_asm_mkstemp_fdopen (want-exe -o hang);
        # tipU sole T hangs on empty template. PLATFORM: WINDOWS.
        "driver_asm_mkstemp_fdopen",
        # DIG s257: Soft Cap invoke_ld_for_exe_impl (empty o → kept);
        # tipU/platform passes cleared tmp slot. PLATFORM: WINDOWS.
        "xlang_invoke_ld_for_exe_impl",
        # DIG s258: Soft Cap glue_emit_block_final_expr_elf (let -c SEGV);
        # tipU sole late T after Soft Cap body_sync. PLATFORM: WINDOWS.
        "glue_emit_block_final_expr_elf",
        # DIG s259: Soft Cap emit_return EXIT host-cc first-wins; fold of
        # tip-compiled return_sret (0x7168) stays via w1521 name below.
        # PLATFORM: WINDOWS.
        # DIG s260: Soft Cap emit_expr_elf_rec host-cc first-wins over Cap
        # soft tip 0x2bf8 probe; fold tipU/W via name below.
        # PLATFORM: WINDOWS.
        # DIG s261: Soft Cap call_arg_const_off host-cc; fold tip local t
        # (FAST same-TU) + late T → Soft Cap. PLATFORM: WINDOWS.
        "glue_call_arg_resolve_var_stack_off_elf_c",
        # DIG s262: Soft Cap load_var_dual_gp host-cc; fold tip local t
        # (FAST same-TU) + late T → Soft Cap. PLATFORM: WINDOWS.
        "glue_load_var_as_value_to_rax_rdx_elf_c",
        # DIG s263: Soft Cap needs_ptr_load host-cc; fold tip/typool
        # 0x1168 + late T → Soft Cap. PLATFORM: WINDOWS.
        "glue_local_var_slot_needs_ptr_load_elf_c",
        # DIG s264: Soft Cap holds_indirect_ptr host-cc; fold tip 0x8a8
        # → Soft Cap. PLATFORM: WINDOWS.
        "asm_local_var_slot_holds_indirect_ptr",
        # DIG s265: Soft Cap parse_body_lets_into host-cc; fold tip 0x11d8
        # → Soft Cap. PLATFORM: WINDOWS.
        "parser_parse_body_lets_into",
        # w2060: mixed-width add/sub and f32 promote. The three arithmetic
        # exports are dual T; demote keeps the cap-band external, and the
        # relink weaken turns that external into W. glue_float_promote is
        # a single W. The static twins are folded above. PLATFORM: WINDOWS.
        "glue_emit_binop_add_rax_rbx_elf_c",
        "glue_emit_binop_sub_rbx_minus_rax_elf_c",
        "glue_emit_binop_sub_rax_minus_rbx_elf_c",
        "glue_float_promote_src_ty_ref_c",
        # w2060: helpers expr rec. The cap-band egg copy becomes W after
        # weaken and still calls fast with one qword. Fold that W onto the
        # helpers T. The static twin is folded above. PLATFORM: WINDOWS.
        "pipeline_asm_emit_expr_elf_rec",
        # w2060: store-retval pair. The cap-band egg copy becomes W after
        # weaken and still copies only CALL, METHOD, and INDEX. Fold that W
        # onto this thin. The static twin is folded above. The private cell
        # loader stays out of this list. PLATFORM: WINDOWS.
        "glue_store_retval_pair_to_rbp_elf_c",
        # w2060: named-field aggregate load. The egg copy is one T, not a
        # static twin, so it stays out of _STATIC_T_TO_OVERLAY. It returns
        # 0 before sizing when no call argument is active. Three same-TU
        # calls enter that entry. After weaken, fold that W onto this thin.
        # The filename-prefixed cell loaders are not egg symbols and stay
        # out of this list. PLATFORM: WINDOWS.
        "glue_field_call_arg_try_load_agg_from_rax_elf_c",
        # w2060: module-array index base. The egg copy is one T, a 27-byte
        # entry that homes rcx/rdx/r8/r9 and returns -2. There is no static
        # twin, so it stays out of _STATIC_T_TO_OVERLAY. Eighteen same-TU
        # REL32 calls name that entry and still enter it after weaken.
        # Fold that W onto this thin. The assembled _rest symbol is not an
        # egg symbol and stays out of this list. PLATFORM: WINDOWS.
        "glue_try_index_var_or_field_base_to_rbx_elf_c",
        # w2060: parser EMIT_HEAVY thin-delegate predicate. The egg copy is
        # one external T above the demote cap, 168 bytes, and can return 1
        # from the 116-row table. There is no static twin, so it stays out
        # of _STATIC_T_TO_OVERLAY. One same-TU REL32 call inside
        # asm_skip_heavy_module_func_body still enters that entry after
        # weaken. Fold that W onto this thin, which returns 0.
        # PLATFORM: WINDOWS.
        "asm_parser_func_is_thin_delegate",
        # w2060: field-access load width. The egg copy is one external T
        # inside the demote cap, so demote leaves it external. There is no
        # static twin. Six same-TU REL32 calls enter it, including
        # glue_emit_assign_field_elf_c and
        # pipeline_asm_emit_field_access_elf_fast_c, which are not folded.
        # The field_cap thin is already linked ahead. After weaken, fold
        # that W onto the thin. The other field_cap exports have no
        # same-TU reloc and stay out of this list. PLATFORM: WINDOWS.
        "pipeline_expr_field_access_load_byte_sz",
        # w2060: param-pointer slot. The egg copy is one external T below
        # the demote cap, 826 bytes. There is no static twin, so it stays
        # out of _STATIC_T_TO_OVERLAY. Four same-TU REL32 calls name that
        # entry, from glue_emit_slice_length_to_rbx_elf_c,
        # glue_enc_local_slot_ptr_or_addr_rbx_elf_c,
        # glue_load_var_as_value_to_rax_rdx_elf_c, and
        # pipeline_asm_emit_var_field_access_elf_c. None of those owners
        # is folded. After weaken, fold that W onto this thin. The two
        # w189 helpers have no reloc. Their static twin stays out of both
        # lists. PLATFORM: WINDOWS.
        "glue_local_var_slot_needs_ptr_load_elf_c",
        # w1486: backend_emit_block_body_sync_elf cache-clear overlay is
        # already listed first (W→T). PLATFORM: WINDOWS.
    )
    patched = 0
    # w1026: tip fat call / enc_label / reloc surface → Cap residual. Do this
    # before bake W→T folds so call_dispatch tip bodies do not stay first-wins.
    patched += _patch_tip_fat_to_impl(data, secs, syms)
    patched += _patch_tip_fat_earliest_to_later(data, secs, syms)
    # w1486: single binop VAR-slot cache (static t → global T). PLATFORM: WINDOWS.
    patched += _patch_cache_static_to_global(data, secs, syms)
    # w1497: egg mega_body calls the same-TU local (t) leftover-PE
    # param_home; fold it onto the overlay T only when the egg T was
    # weakened (W present), i.e. the overlay is linked. PLATFORM: WINDOWS.
    for _ln in _STATIC_T_TO_OVERLAY:
        _ents = syms.get(_ln, [])
        _st = [a for a, k in _ents if k == "T"]
        _wk = [a for a, k in _ents if k == "W"]
        _lc = [a for a, k in _ents if k == "t"]
        # DIG s261/s262: Soft Cap host-cc + Cap soft + tip late T still
        # needs tip local t → earliest Soft Cap. Classic gate wants
        # exactly one T + W; allow multi-T Soft Cap DIG for these names.
        # PLATFORM: WINDOWS.
        if (
            _ln
            in (
                "glue_call_arg_resolve_var_stack_off_elf_c",
                "glue_load_var_as_value_to_rax_rdx_elf_c",
                "glue_local_var_slot_needs_ptr_load_elf_c",
                "asm_local_var_slot_holds_indirect_ptr",
                "parser_parse_body_lets_into",
            )
            and _st
            and _lc
        ):
            _dst = min(_st)
            for _a in _lc:
                patched += _patch_jmp(data, secs, _ln + "(t)", _a, _dst)
            continue
        if len(_st) != 1 or not _wk or not _lc:
            print(f"win_patch_body_sync_jmp: skip {_ln}(t) (overlay not linked)")
            continue
        for _a in _lc:
            patched += _patch_jmp(data, secs, _ln + "(t)", _a, _st[0])
    # w1504: unchecked i32 literal probe → checked twin. PLATFORM: WINDOWS.
    for _src, _dst in _ALIAS_TO_CHECKED:
        _dt = [a for a, k in syms.get(_dst, []) if k == "T"]
        _se = [a for a, k in syms.get(_src, []) if k in "Tt"]
        if len(_dt) != 1 or not _se:
            print(f"win_patch_body_sync_jmp: skip {_src} (checked twin missing)")
            continue
        for _a in _se:
            patched += _patch_jmp(data, secs, _src + "->" + _dst, _a, _dt[0])
    for name in names:
        entries = syms.get(name, [])
        strong = [a for a, k in entries if k == "T"]
        weak = [a for a, k in entries if k == "W"]
        patched += _patch_w_to_t(data, secs, name, strong, weak)
        if name == "pipe_modlet_bake_array_lit_elems_to_data":
            # Only redirect leftovers when tip first-wins left W entries.
            # Without tip, egg has two strong T — do NOT jmp them into each
            # other (w1013 regression). PLATFORM: WINDOWS.
            if not weak:
                print(
                    "win_patch_body_sync_jmp: skip bake_array extra/cold (no W tip)"
                )
                continue
            patched += _patch_extra_t_to_primary(data, secs, name, strong)
            # Local cold entry (lowercase t) — same-TU e8 targets.
            cold_name = "pipe_modlet_bake_array_lit_elems_to_data_cold"
            cold = [a for a, k in syms.get(cold_name, []) if k in "Tt"]
            if strong and cold:
                t_addr = min(strong)
                for c_addr in cold:
                    off = _va_to_off(secs, c_addr)
                    disp = t_addr - (c_addr + 5)
                    want = bytes([0xE9]) + struct.pack("<i", disp)
                    if data[off : off + 5] == want:
                        continue
                    data[off : off + 5] = want
                    patched += 1
                    print(
                        f"win_patch_body_sync_jmp: {cold_name} t={c_addr:#x} -> T={t_addr:#x}"
                    )
        elif len(strong) > 1 and (
            weak
            or name == "glue_emit_fixed_array_type_let_init_elf_c"
            # DIG s237: tipU rt_rec_* hang (break→while); host-cc twin is
            # earliest T; same-TU PE still enters tipU body — fold extra T
            # → earliest without requiring W. PLATFORM: WINDOWS.
            or name == "rt_rec_next_tok"
            or name == "rt_rec_skip_ws_comment"
            # DIG s247: tipU generic_bound_scan EOF break→while; fold
            # leftover tipU T → host-cc earliest. PLATFORM: WINDOWS.
            or name == "parser_asm_generic_bound_scan_into_c"
            or name == "parser_asm_lex_peek_kind_c"
            # DIG s238: tipU alloc/parse_argv/init shallow-lea smash;
            # host-cc earliest T; fold leftover tipU T. PLATFORM: WINDOWS.
            or name == "driver_compile_state_alloc_c"
            or name == "driver_compile_parse_argv_impl_c"
            or name == "driver_compile_parse_argv_init_c"
            or name == "cfg_sync_compile_target_from_state_c"
            or name == "driver_compile_resolve_target_cpu_c"
            or name == "driver_check_only_get"
            # DIG s252/s253: Soft Cap uasb_zero / coff_machine_ok earliest;
            # same-TU coff_write still e8 tipU — fold tipU T → Soft Cap.
            # PLATFORM: WINDOWS.
            or name == "user_asm_seed_bridge_uasb_zero"
            or name == "user_asm_seed_bridge_uasb_coff_machine_ok"
            or name == "uasb_rd32"
            or name == "user_asm_seed_bridge_uasb_wr32"
            or name == "user_asm_seed_bridge_uasb_sym_at"
            or name == "user_asm_seed_bridge_uasb_sym_name_ptr"
            or name == "driver_asm_mkstemp_fdopen"
            or name == "xlang_invoke_ld_for_exe_impl"
            or name == "glue_emit_block_final_expr_elf"
            # DIG s261: Soft Cap call_arg_const_off host-cc earliest; tip
            # local t + late T still entered by FAST same-TU — fold extras
            # (and t below) → earliest without requiring W.
            # PLATFORM: WINDOWS.
            or name == "glue_call_arg_resolve_var_stack_off_elf_c"
            # DIG s262: Soft Cap load_var_dual_gp host-cc earliest; tip
            # local t + late T still entered by FAST same-TU — fold extras
            # → earliest without requiring W. PLATFORM: WINDOWS.
            or name == "glue_load_var_as_value_to_rax_rdx_elf_c"
            # DIG s263: Soft Cap needs_ptr_load host-cc earliest; tip/typool
            # 0x1168 still entered — fold extras → earliest without W.
            # PLATFORM: WINDOWS.
            or name == "glue_local_var_slot_needs_ptr_load_elf_c"
            # DIG s264: Soft Cap holds_indirect_ptr host-cc earliest; tip
            # 0x8a8 still entered — fold extras → earliest without W.
            # PLATFORM: WINDOWS.
            or name == "asm_local_var_slot_holds_indirect_ptr"
            # DIG s265: Soft Cap parse_body_lets_into host-cc earliest; tip
            # 0x11d8 still entered — fold extras → earliest without W.
            # PLATFORM: WINDOWS.
            or name == "parser_parse_body_lets_into"
        ):
            # Tip + leftover T duplicates: fold extras to earliest T.
            # w1024: let_init tip may leave dual egg T with no W when
            # weaken misses one COMDAT — still jmp extras to tip.
            # PLATFORM: WINDOWS. bake_array keeps the no-W skip above.
            patched += _patch_extra_t_to_primary(data, secs, name, strong)
    # w2060: module INDEX cold lea. The egg defines only a local
    # pipe_modlet_lea_named_binding_addr_to_rax_cold, so the W gate above
    # never sees this name. The tip thin is one strong T that calls
    # pipe_modlet_lea_named_binding_addr_to_rax (the live table). Fold
    # every local t onto that T. Skip when that T is missing or not unique.
    # PLATFORM: WINDOWS.
    _lea_cold = "pipe_modlet_lea_named_binding_addr_to_rax_cold"
    _lea_ents = syms.get(_lea_cold, [])
    _lea_t = [a for a, k in _lea_ents if k == "T"]
    _lea_loc = [a for a, k in _lea_ents if k == "t"]
    if len(_lea_t) == 1 and _lea_loc:
        for _a in _lea_loc:
            patched += _patch_jmp(data, secs, _lea_cold + "(t)", _a, _lea_t[0])
    else:
        print(
            f"win_patch_body_sync_jmp: skip {_lea_cold}(t) (overlay not linked)"
        )
    # DIG s238: tipU lexer_try_keyword does not write TOKEN_EXPORT through
    # out → bare `export function` parse skip / P001. Soft Cap localizes
    # tipU copies to t and keeps host-cc win_64 as sole T; fold every t
    # onto that T (same-TU REL32). PLATFORM: WINDOWS.
    _trykw = "lexer_try_keyword"
    _tk_ents = syms.get(_trykw, [])
    _tk_t = [a for a, k in _tk_ents if k == "T"]
    _tk_loc = [a for a, k in _tk_ents if k == "t"]
    if len(_tk_t) == 1 and _tk_loc:
        for _a in _tk_loc:
            patched += _patch_jmp(data, secs, _trykw + "(t)", _a, _tk_t[0])
    else:
        print(
            f"win_patch_body_sync_jmp: skip {_trykw}(t) "
            f"(need 1 T + t; T={len(_tk_t)} t={len(_tk_loc)})"
        )
    # DIG s242: tipU lexer_next_punct_into (0x47b8 stack probe) first-wins
    # over Soft Cap leaf → brace path hang. Soft Cap localizes tipU to t;
    # fold every t onto sole host-cc T. If dual T remains, prefer the Soft
    # Cap body (starts with mov rax,[rdx] = 48 8b 02) as primary. PLATFORM:
    # WINDOWS.
    _punct = "lexer_next_punct_into"
    _pn_ents = syms.get(_punct, [])
    _pn_t = sorted({a for a, k in _pn_ents if k == "T"})
    _pn_loc = [a for a, k in _pn_ents if k == "t"]
    _pn_primary = None
    if len(_pn_t) == 1:
        _pn_primary = _pn_t[0]
    elif len(_pn_t) >= 2:
        for _a in _pn_t:
            try:
                _off = _va_to_off(secs, _a)
            except SystemExit:
                continue
            if data[_off : _off + 3] == bytes((0x48, 0x8B, 0x02)):
                _pn_primary = _a
                break
        if _pn_primary is None:
            _pn_primary = max(_pn_t)  # Soft Cap leaf linked later → higher VA
        for _a in _pn_t:
            if _a != _pn_primary:
                patched += _patch_jmp(
                    data, secs, _punct + "(extraT)", _a, _pn_primary
                )
    if _pn_primary is not None and _pn_loc:
        for _a in _pn_loc:
            patched += _patch_jmp(data, secs, _punct + "(t)", _a, _pn_primary)
    else:
        print(
            f"win_patch_body_sync_jmp: skip {_punct}(t) "
            f"(need Soft Cap T + t; T={len(_pn_t)} t={len(_pn_loc)})"
        )
    # DIG s244/s245: tipU lexer_next_into first-wins over Soft Cap dual-ABI
    # shim. Soft Cap localizes tipU to t; prefer body starting with
    # cmp rdx,$0x10000 (48 81 fa 00 00 01 00). s245 rewrote the shim to
    # feed tipU next_impl POINTER ABI (jae pass-through / by-value spill).
    # PLATFORM: WINDOWS.
    _next = "lexer_next_into"
    _ni_ents = syms.get(_next, [])
    _ni_t = sorted({a for a, k in _ni_ents if k == "T"})
    _ni_loc = [a for a, k in _ni_ents if k == "t"]
    _ni_primary = None
    _ni_sig = bytes((0x48, 0x81, 0xFA, 0x00, 0x00, 0x01, 0x00))
    if len(_ni_t) == 1:
        _ni_primary = _ni_t[0]
    elif len(_ni_t) >= 2:
        for _a in _ni_t:
            try:
                _off = _va_to_off(secs, _a)
            except SystemExit:
                continue
            if data[_off : _off + len(_ni_sig)] == _ni_sig:
                _ni_primary = _a
                break
        if _ni_primary is None:
            _ni_primary = max(_ni_t)
        for _a in _ni_t:
            if _a != _ni_primary:
                patched += _patch_jmp(
                    data, secs, _next + "(extraT)", _a, _ni_primary
                )
    if _ni_primary is not None and _ni_loc:
        for _a in _ni_loc:
            patched += _patch_jmp(data, secs, _next + "(t)", _a, _ni_primary)
    else:
        print(
            f"win_patch_body_sync_jmp: skip {_next}(t) "
            f"(need Soft Cap T + t; T={len(_ni_t)} t={len(_ni_loc)})"
        )
    # DIG s238: tipU driver_compile_parse_argv_step_c shallow-lea through
    # &state at [rbp-0x20] (`lea rax,[rbp-0x20]` = 48 8d 45 e0) then
    # `add rax,OFF` for field stores — smashes full_x -0x28 during
    # rt_parse_argv_scan_at. Soft Cap: rewrite lea→mov (48 8b 45 e0) in
    # every tipU body (same length). Host-cc twin of full step is large;
    # this is the minimal body fix. PLATFORM: WINDOWS.
    _step = "driver_compile_parse_argv_step_c"
    _step_ents = sorted(
        (a for a, k in syms.get(_step, []) if k in "Tt"), reverse=True
    )
    _lea_pat = bytes((0x48, 0x8D, 0x45, 0xE0))  # lea rax,[rbp-0x20]
    _mov_pat = bytes((0x48, 0x8B, 0x45, 0xE0))  # mov rax,[rbp-0x20]
    _all_vas = sorted(
        {a for ents in syms.values() for a, k in ents if k in "TtWw"}
    )
    for _sa in _step_ents:
        # Body ends at next global VA or +0x2000 cap.
        _end = _sa + 0x2000
        for _va in _all_vas:
            if _va > _sa:
                _end = min(_end, _va)
                break
        try:
            _off0 = _va_to_off(secs, _sa)
            _off1 = _va_to_off(secs, _end - 1) + 1
        except SystemExit:
            continue
        if _off1 <= _off0:
            continue
        _n = 0
        _i = _off0
        while _i + 4 <= _off1:
            if data[_i : _i + 4] == _lea_pat:
                data[_i : _i + 4] = _mov_pat
                _n += 1
                patched += 1
                _i += 4
            else:
                _i += 1
        if _n:
            print(
                f"win_patch_body_sync_jmp: {_step} "
                f"lea→mov &state x{_n} @0x{_sa:x}"
            )
    patched += _patch_win_lex_coff_product(data, secs, syms)
    if patched:
        # Write via temp then replace — direct write_bytes fails with
        # PermissionError when a hung PE still maps the file (Win Services
        # dig leftovers). PLATFORM: WINDOWS.
        _tmp = exe.with_suffix(exe.suffix + ".tmp_win_patch")
        _tmp.write_bytes(data)
        _tmp.replace(exe)
    print(f"win_patch_body_sync_jmp: patched={patched}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
