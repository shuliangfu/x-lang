#!/usr/bin/env python3
"""Redirect Windows lexer_parse_float_span entries to the host-cc body.

lexer_emit_float_token calls lexer_parse_float_span with a direct
relocation inside lexer_x.o. Weakening that symbol and linking
src/runtime_pipeline_abi_lexer_parse_float_span_thin.c does not
retarget the call. The .x body drops integer digits (`1.0` becomes
`0.0`) because `(10 as f64)` is not cvtsi2sd. The host-cc twin is
already the Win64 callee the call sets up: rcx = slice {data, length},
rdx = end, r8 = start, xmm3 = fval, result in xmm0.

This writes a 5-byte jmp at every .x entry (prologue sub $0x458) to
the host-cc entry (test rcx, rcx). Idempotent. PLATFORM: WINDOWS.
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

XLANG_PROLOGUE = bytes.fromhex("554889e5534881ec58040000")
HOST_PROLOGUE = bytes.fromhex("4885c9")


def pe_sections(data: bytes):
    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    if data[e_lfanew : e_lfanew + 4] != b"PE\0\0":
        raise SystemExit("not a PE")
    num_sec = struct.unpack_from("<H", data, e_lfanew + 6)[0]
    opt_size = struct.unpack_from("<H", data, e_lfanew + 20)[0]
    magic = struct.unpack_from("<H", data, e_lfanew + 24)[0]
    if magic != 0x20B:
        raise SystemExit("need PE32+")
    img_base = struct.unpack_from("<Q", data, e_lfanew + 24 + 24)[0]
    sec_off = e_lfanew + 24 + opt_size
    secs = []
    for i in range(num_sec):
        o = sec_off + i * 40
        vsz, va, rsz, ro = struct.unpack_from("<IIII", data, o + 8)
        secs.append({"va": va, "vsz": vsz, "ro": ro, "rsz": rsz})
    return img_base, secs


def va_to_off(img_base: int, secs, va: int) -> int:
    rva = va - img_base
    for s in secs:
        span = max(s["vsz"], s["rsz"])
        if s["va"] <= rva < s["va"] + span:
            return s["ro"] + (rva - s["va"])
    raise SystemExit("VA not in a section: %#x" % va)


def symbol_vas(path: Path) -> list[int]:
    nm = subprocess.run(
        ["nm", "-g", str(path)],
        check=False,
        capture_output=True,
        text=True,
    )
    if nm.returncode != 0:
        raise SystemExit(nm.stderr.strip() or "nm failed")
    vas = []
    for line in nm.stdout.splitlines():
        parts = line.split()
        # Weaken makes the .x entries W. The host-cc body stays T.
        # Both still have this name; the prologue decides which is which.
        if len(parts) >= 3 and parts[1] in ("T", "W") and parts[2] in (
            "lexer_parse_float_span",
            "_lexer_parse_float_span",
        ):
            vas.append(int(parts[0], 16))
    return vas


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: win_patch_lexer_parse_float_span_jmp.py XLANG", file=sys.stderr)
        return 2
    path = Path(sys.argv[1])
    data = bytearray(path.read_bytes())
    img_base, secs = pe_sections(data)
    vas = symbol_vas(path)
    if not vas:
        print("lexer_parse_float_span missing", file=sys.stderr)
        return 1
    host = []
    xlang = []
    for va in vas:
        off = va_to_off(img_base, secs, va)
        head = bytes(data[off : off + 12])
        if head.startswith(XLANG_PROLOGUE):
            xlang.append(va)
        elif head.startswith(HOST_PROLOGUE):
            host.append(va)
        elif head[:1] == b"\xe9":
            rel = struct.unpack_from("<i", data, off + 1)[0]
            dest = va + 5 + rel
            print("already jmp %#x -> %#x" % (va, dest))
        else:
            print("skip unrecognized entry %#x %s" % (va, head.hex()))
    if len(host) != 1:
        print("need one host-cc body, found %d" % len(host), file=sys.stderr)
        return 1
    dest = host[0]
    patched = 0
    for va in xlang:
        rel = dest - (va + 5)
        if rel < -0x80000000 or rel > 0x7FFFFFFF:
            print("rel32 overflow %#x -> %#x" % (va, dest), file=sys.stderr)
            return 1
        off = va_to_off(img_base, secs, va)
        data[off : off + 5] = b"\xe9" + struct.pack("<i", rel)
        patched += 1
        print("jmp %#x -> %#x" % (va, dest))
    if patched == 0:
        print("no .x entry to redirect")
        return 0
    path.write_bytes(data)
    print("patched %d lexer_parse_float_span entr%s" % (patched, "y" if patched == 1 else "ies"))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
