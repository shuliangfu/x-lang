#!/usr/bin/env python3
"""Move TOKEN_STRING ident_len into the 48-byte token image.

lexer_emit_string_token (lexer.x) sets ident_len to the content span.
The Windows product compiler stores that i32 at token+0x30, then
lexer_store_token memcpy's only 48 (0x30) bytes. The parser reads
ident_len at token+0x28, so import("...") sees length 0 and drops the
import. The ident emitter already stores its length at +0x28.

This rewrites only `movl %eax, 0x30(%rbx)` to `0x28(%rbx)` when the
16 bytes in front are the string emitter's slen reload. Idempotent.
Missing pattern is success: a later compiler may already use +0x28.
More than two hits is a refusal. PLATFORM: WINDOWS PE. No-op on ELF/Mach-O.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

SIG = bytes.fromhex("5348898328000000488b45a848985b53")
OLD = bytes([0x89, 0x83, 0x30, 0x00, 0x00, 0x00])
NEW = bytes([0x89, 0x83, 0x28, 0x00, 0x00, 0x00])


def text_span(data: bytes) -> tuple[int, int, int, int] | None:
    if len(data) < 0x40 or data[0:2] != b"MZ":
        return None
    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    if data[e_lfanew:e_lfanew + 4] != b"PE\0\0":
        return None
    num_sections = struct.unpack_from("<H", data, e_lfanew + 6)[0]
    size_opt = struct.unpack_from("<H", data, e_lfanew + 20)[0]
    opt = e_lfanew + 24
    if struct.unpack_from("<H", data, opt)[0] != 0x20B:
        return None
    image_base = struct.unpack_from("<Q", data, opt + 24)[0]
    sec_off = opt + size_opt
    for i in range(num_sections):
        off = sec_off + i * 40
        name = data[off:off + 8].split(b"\0", 1)[0]
        vsize, va, rsize, raw = struct.unpack_from("<IIII", data, off + 8)
        if name == b".text":
            return raw, max(vsize, rsize), va, image_base
    return None


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: win_patch_lexer_emit_string_ident_len.py <exe>", file=sys.stderr)
        return 2
    path = Path(sys.argv[1])
    data = bytearray(path.read_bytes())
    span = text_span(data)
    if span is None:
        print("win_patch_lexer_emit_string_ident_len: not PE32+, skip")
        return 0
    raw, size, sva, image_base = span
    blob = data[raw:raw + size]
    patched = 0
    already = 0
    idx = 0
    while True:
        j = blob.find(SIG, idx)
        if j < 0:
            break
        op = bytes(blob[j + len(SIG):j + len(SIG) + 6])
        va = image_base + sva + j + len(SIG)
        if op == OLD:
            at = raw + j + len(SIG)
            data[at:at + 6] = NEW
            blob = data[raw:raw + size]
            patched += 1
            print("win_patch_lexer_emit_string_ident_len: patched va %#x" % va)
        elif op == NEW:
            already += 1
            print("win_patch_lexer_emit_string_ident_len: already va %#x" % va)
        idx = j + 1
    if patched > 2 or already > 2 or patched + already > 2:
        print("win_patch_lexer_emit_string_ident_len: refusing %d sites" % (patched + already), file=sys.stderr)
        return 1
    if patched == 0 and already == 0:
        print("win_patch_lexer_emit_string_ident_len: pattern absent, leave image")
        return 0
    if patched:
        path.write_bytes(data)
    print("win_patch_lexer_emit_string_ident_len: patched=%d already=%d" % (patched, already))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
