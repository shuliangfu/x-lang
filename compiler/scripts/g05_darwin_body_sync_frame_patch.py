#!/usr/bin/env python3
"""Move w1009_body_sync_level's arm64 x19 save above its highest slot.

The cold bootstrap still emits sub sp,#0x1020 with x19 at the 0x1010
request while the body stores through [x29,#0x1418]. The frame-size thin
is the authority and is linked later; this -c cannot run that thin.
Adjust this one prologue and its matching epilogue. Do not add a second
sizer. PLATFORM: MACOS|DARWIN.
"""
import struct
import subprocess
import sys
from pathlib import Path


def sub_sp(imm):
    return 0xD10003FF | (imm << 10)


def add_sp(imm):
    return 0x910003FF | (imm << 10)


def str_x19(off):
    return 0xF9000000 | ((off // 8) << 10) | (31 << 5) | 19


def ldr_x19(off):
    return 0xF9400000 | ((off // 8) << 10) | (31 << 5) | 19


def text_base(data):
    if data[:4] != b"\xcf\xfa\xed\xfe":
        return None
    ncmds = struct.unpack_from("<I", data, 16)[0]
    off = 32
    for _ in range(ncmds):
        cmd, cmdsize = struct.unpack_from("<II", data, off)
        if cmd == 0x19:
            nsects = struct.unpack_from("<I", data, off + 64)[0]
            so = off + 72
            for _s in range(nsects):
                sect = data[so : so + 16].split(b"\0", 1)[0]
                seg = data[so + 16 : so + 32].split(b"\0", 1)[0]
                addr, _size, fileoff = struct.unpack_from("<QQI", data, so + 32)
                if sect == b"__text" and seg == b"__TEXT":
                    return addr, fileoff
                so += 80
        off += cmdsize
    return None


def imm_of(mnem):
    return int(mnem.split("#")[-1].split()[0].rstrip(",]"), 0)


def main(argv):
    path = Path(argv[1])
    od = argv[2]
    sym = "_w1009_body_sync_level"
    raw = subprocess.check_output(
        [od, "-d", "--disassemble-symbols=" + sym, str(path)],
        text=True,
        errors="replace",
    )
    insns = []
    for line in raw.splitlines():
        if ":" not in line:
            continue
        left, _, rest = line.partition(":")
        try:
            addr = int(left.strip(), 16)
        except ValueError:
            continue
        bits = rest.split()
        if not bits:
            continue
        try:
            word = int(bits[0], 16)
        except ValueError:
            continue
        hunks = rest.split(None, 1)
        if len(hunks) < 2:
            continue
        mnem = hunks[1].strip()
        insns.append((addr, word, mnem))
    if not insns:
        sys.stderr.write("body_sync frame patch: no insns for %s\n" % sym)
        return 1

    alloc = 0
    x19 = -1
    maxs = -1
    seen_fp = False
    subs = []
    strs = []
    ldrs = []
    adds = []
    for addr, word, mnem in insns:
        if not seen_fp and mnem.startswith("sub\tsp, sp, #"):
            imm = imm_of(mnem)
            alloc += imm
            subs.append((addr, imm, word))
        if not seen_fp and mnem.startswith("mov\tx29, sp"):
            seen_fp = True
        if mnem.startswith("str\tx19, [sp, #"):
            off = imm_of(mnem)
            if x19 < 0:
                x19 = off
            strs.append((addr, off, word))
        if mnem.startswith("ldr\tx19, [sp, #"):
            ldrs.append((addr, imm_of(mnem), word))
        if mnem.startswith("add\tsp, sp, #"):
            adds.append((addr, imm_of(mnem), word))
        if "[x29, #" in mnem or "[x29,#" in mnem:
            try:
                v = imm_of(mnem)
            except ValueError:
                continue
            if v > maxs:
                maxs = v
    if x19 < 0 or maxs < 0 or not seen_fp:
        sys.stderr.write("body_sync frame patch: could not read frame\n")
        return 1
    if maxs < x19 and alloc >= x19 + 16:
        sys.stderr.write(
            "body_sync frame patch: already safe alloc=0x%x x19=0x%x max=0x%x\n"
            % (alloc, x19, maxs)
        )
        return 0
    if len(subs) != 2 or subs[0][1] != 0xFFF or subs[1][1] > 0xFFF:
        sys.stderr.write("body_sync frame patch: prologue is not sub #0xfff + small\n")
        return 1
    small = subs[1][1]
    if subs[0][2] != sub_sp(0xFFF) or subs[1][2] != sub_sp(small):
        sys.stderr.write("body_sync frame patch: sub encoding mismatch\n")
        return 1
    if len(strs) != 1 or strs[0][1] != x19 or strs[0][2] != str_x19(x19):
        sys.stderr.write("body_sync frame patch: x19 store is not a single sp slot\n")
        return 1
    if len(ldrs) != 1 or ldrs[0][1] != x19 or ldrs[0][2] != ldr_x19(x19):
        sys.stderr.write("body_sync frame patch: x19 reload is not the prologue slot\n")
        return 1
    big_adds = [a for a in adds if a[1] == 0xFFF]
    small_adds = [a for a in adds if a[1] == small]
    if len(big_adds) != 1 or big_adds[0][2] != add_sp(0xFFF):
        sys.stderr.write("body_sync frame patch: epilogue add #0xfff missing\n")
        return 1
    if len(small_adds) != 1 or small_adds[0][2] != add_sp(small):
        sys.stderr.write("body_sync frame patch: epilogue add of the small imm missing\n")
        return 1
    # Sit x19 at least 16 bytes above the highest [x29] slot, 8-byte aligned.
    new_x19 = (maxs + 16 + 7) & ~7
    new_alloc = (new_x19 + 16 + 15) & ~15
    if new_alloc < alloc or new_x19 <= maxs or new_alloc < new_x19 + 16:
        sys.stderr.write("body_sync frame patch: computed frame is not larger\n")
        return 1
    new_small = small + (new_alloc - alloc)
    if new_small > 0xFFF or new_small <= small or (new_x19 % 8) != 0:
        sys.stderr.write(
            "body_sync frame patch: new small imm 0x%x does not fit\n" % new_small
        )
        return 1
    data = bytearray(path.read_bytes())
    base = text_base(data)
    if base is None:
        sys.stderr.write("body_sync frame patch: no __text\n")
        return 1
    text_addr, text_fileoff = base

    def poke(addr, word):
        fileoff = text_fileoff + (addr - text_addr)
        if fileoff < 0 or fileoff + 4 > len(data):
            return False
        struct.pack_into("<I", data, fileoff, word & 0xFFFFFFFF)
        return True

    writes = [
        (subs[1][0], sub_sp(new_small)),
        (strs[0][0], str_x19(new_x19)),
        (ldrs[0][0], ldr_x19(new_x19)),
        (small_adds[0][0], add_sp(new_small)),
    ]
    for addr, word in writes:
        if not poke(addr, word):
            sys.stderr.write("body_sync frame patch: address 0x%x out of range\n" % addr)
            return 1
    path.write_bytes(data)
    sys.stderr.write(
        "body_sync frame patch: alloc 0x%x->0x%x x19 0x%x->0x%x max=0x%x\n"
        % (alloc, new_alloc, x19, new_x19, maxs)
    )
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
