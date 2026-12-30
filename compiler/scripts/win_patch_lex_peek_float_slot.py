#!/usr/bin/env python3
"""Read Windows peek-float from the live token slot.

lexer_emit_float_token stores an 8-byte-slot Token: kind@0, line@8,
col@16, int_val@24, float_val@32. The .x read of r.tok.float_val is
result+0x28, which is that int_val. Two encodings sum to the same
slot: add $0x10; add $0x18, or add $0x8; add $0x20. Both become
add $0x10; add $0x20 (result+0x30, live float_val). Let-inits already
memcpy +32 in the body-lets host-cc thin. Idempotent. PLATFORM: WINDOWS.
"""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

OLD = bytes.fromhex("480510000000480518000000")
# Same +0x28 sum, split the other way by the r17 self-host body.
OLD_ALT = bytes.fromhex("480508000000480520000000")
NEW = bytes.fromhex("480510000000480520000000")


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


def symbol_span(path: Path):
    nm = subprocess.run(["nm", "-g", str(path)], check=False, capture_output=True, text=True)
    if nm.returncode != 0:
        raise SystemExit(nm.stderr.strip() or "nm failed")
    rows = []
    for line in nm.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[1] == "T":
            rows.append((int(parts[0], 16), parts[2]))
    rows.sort()
    hits = [i for i, row in enumerate(rows) if row[1] == "parser_asm_lex_peek_float_val_into_c"]
    if len(hits) != 1:
        raise SystemExit("need one peek_float T, found %d" % len(hits))
    i = hits[0]
    start = rows[i][0]
    end = rows[i + 1][0] if i + 1 < len(rows) else start + 0x400
    return start, end


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: win_patch_lex_peek_float_slot.py XLANG", file=sys.stderr)
        return 2
    path = Path(sys.argv[1])
    data = bytearray(path.read_bytes())
    img_base, secs = pe_sections(data)
    start, end = symbol_span(path)
    off = va_to_off(img_base, secs, start)
    nend = va_to_off(img_base, secs, end)
    blob = bytes(data[off:nend])
    old_n = blob.count(OLD)
    alt_n = blob.count(OLD_ALT)
    new_n = blob.count(NEW)
    if old_n == 1 and alt_n == 0 and new_n == 0:
        at = blob.find(OLD)
        data[off + at : off + at + len(OLD)] = NEW
        path.write_bytes(data)
        print("peek_float slot %#x +0x18 -> +0x20" % (start + at))
        return 0
    if old_n == 0 and alt_n == 1 and new_n == 0:
        at = blob.find(OLD_ALT)
        data[off + at : off + at + len(OLD_ALT)] = NEW
        path.write_bytes(data)
        print("peek_float slot %#x +0x8/+0x20 -> +0x10/+0x20" % (start + at))
        return 0
    if old_n == 0 and alt_n == 0 and new_n == 1:
        print("peek_float slot already +0x20")
        return 0
    print(
        "peek_float slot pattern old=%d alt=%d new=%d" % (old_n, alt_n, new_n),
        file=sys.stderr,
    )
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
