#!/usr/bin/env python3
"""s460: retarget one size reloc inside the Darwin field materializer.

pabi_weak.o's glue_field_access_call_base_rvalue_elf_c calls
glue_type_size_simple__demoted. That miss keeps a named return at or
under 16 bytes, so the existing x8 arm does not run. This rewrites only
that reloc to glue_type_size_simple__s460_over16. Every other demoted
size call stays. Idempotent. Does not mutate a file whose field
function is not the 2848-byte egg.

Exit 0 patched or already patched. Exit 2 when this object is not that
egg. Exit 1 on a layout this script will not rewrite.

PLATFORM: MACOS MH_OBJECT.
"""
from __future__ import print_function

import os
import struct
import sys

MH_MAGIC_64 = b"\xcf\xfa\xed\xfe"
LC_SEGMENT_64 = 0x19
LC_SYMTAB = 0x2
LC_DYSYMTAB = 0xB
LC_DATA_IN_CODE = 0x29
LC_LINKER_OPTIMIZATION_HINT = 0x2E

N_EXT = 0x01
N_UNDF = 0x00

FUNC = b"_glue_field_access_call_base_rvalue_elf_c"
OLD = b"_glue_type_size_simple__demoted"
NEW = b"_glue_type_size_simple__s460_over16"
# The linked egg is 2848 bytes. The peel wrapper in the other object is 572.
EGG_SPAN_MIN = 2500
EGG_SPAN_MAX = 3200


def _fail(msg):
    print("g05_s460: ERROR " + msg, file=sys.stderr)
    return 1


def _skip(msg):
    print("g05_s460: skip " + msg, file=sys.stderr)
    return 2


def _names(data, symtab_off, nsyms, stroff):
    names = []
    syms = []
    for i in range(nsyms):
        so = symtab_off + i * 16
        strx, typ, sect, desc, value = struct.unpack_from("<IBBHQ", data, so)
        if stroff + strx >= len(data):
            nm = b""
        else:
            nm = bytes(data[stroff + strx :]).split(b"\0", 1)[0]
        names.append(nm)
        syms.append((nm, typ, sect, value))
    return names, syms


def patch(path):
    with open(path, "rb") as f:
        data = bytearray(f.read())
    if data[:4] != MH_MAGIC_64:
        return _fail("not MH_OBJECT " + path)
    _magic, _cpu, _sub, filetype, ncmds, _sizeofcmds, _flags, _reserved = struct.unpack_from(
        "<IIIIIIII", data, 0
    )
    if filetype != 1:
        return _skip("filetype " + str(filetype))

    off = 32
    symtab_cmd_off = dysym_cmd_off = None
    symtab_off = nsyms = stroff = strsize = None
    sects = []
    data_in_code = []
    loh = []
    for _ in range(ncmds):
        if off + 8 > len(data):
            return _fail("truncated load command")
        cmd, cmdsize = struct.unpack_from("<II", data, off)
        if cmdsize < 8 or off + cmdsize > len(data):
            return _fail("bad load command")
        if cmd == LC_SEGMENT_64:
            nsects = struct.unpack_from("<I", data, off + 64)[0]
            so = off + 72
            for _s in range(nsects):
                if so + 80 > len(data):
                    return _fail("truncated section")
                addr = struct.unpack_from("<Q", data, so + 32)[0]
                fileoff, _align, reloff, nreloc, _sflags = struct.unpack_from("<IIIII", data, so + 48)
                sects.append({"hdr": so, "addr": addr, "fileoff": fileoff, "reloff": reloff, "nreloc": nreloc})
                so += 80
        elif cmd == LC_SYMTAB:
            symtab_cmd_off = off
            symtab_off, nsyms, stroff, strsize = struct.unpack_from("<IIII", data, off + 8)
        elif cmd == LC_DYSYMTAB:
            dysym_cmd_off = off
        elif cmd == LC_DATA_IN_CODE:
            data_in_code.append(off)
        elif cmd == LC_LINKER_OPTIMIZATION_HINT:
            loh.append(off)
        off += cmdsize

    if symtab_cmd_off is None or symtab_off is None:
        return _fail("no symtab")
    nlist_end = symtab_off + nsyms * 16
    if stroff != nlist_end:
        return _fail("strtab does not follow nlist")
    if stroff + strsize > len(data):
        return _fail("strtab past end")

    names, syms = _names(data, symtab_off, nsyms, stroff)
    pubs = [s for s in syms if s[0] == FUNC]
    if len(pubs) != 1:
        return _skip("field symbol count " + str(len(pubs)))
    start = pubs[0][3]
    sect = pubs[0][2]
    later = sorted(s[3] for s in syms if s[2] == sect and s[3] > start)
    if not later:
        return _fail("no symbol after the field function")
    end = later[0]
    span = end - start
    if span < EGG_SPAN_MIN or span > EGG_SPAN_MAX:
        return _skip("field span %d is not the egg" % span)

    def reloc_name(abs_loc):
        return start <= abs_loc < end

    old_in = []
    new_in = []
    old_out = 0
    for s in sects:
        if s["nreloc"] == 0:
            continue
        for ri in range(s["nreloc"]):
            ro = s["reloff"] + ri * 8
            r_addr, rest = struct.unpack_from("<iI", data, ro)
            r_symbolnum = rest & 0xFFFFFF
            r_extern = (rest >> 27) & 1
            if not r_extern or r_symbolnum >= len(names):
                continue
            nm = names[r_symbolnum]
            abs_loc = s["addr"] + r_addr
            inside = reloc_name(abs_loc)
            if nm == OLD:
                if inside:
                    old_in.append((ro, rest))
                else:
                    old_out += 1
            elif nm == NEW and inside:
                new_in.append((ro, rest))

    if len(new_in) == 1 and len(old_in) == 0:
        print("g05_s460: already retargeted field size reloc", file=sys.stderr)
        return 0
    if len(old_in) != 1 or len(new_in) != 0:
        return _fail("field size relocs old=%d new=%d" % (len(old_in), len(new_in)))

    new_idx = None
    for i, nm in enumerate(names):
        if nm == NEW:
            new_idx = i
            typ = syms[i][1]
            if (typ & N_EXT) == 0 or (typ & 0x0E) != N_UNDF:
                return _fail("s460 symbol is not an undefined external")
            break

    ro, rest = old_in[0]
    if new_idx is None:
        if dysym_cmd_off is not None:
            _il, _nl, _ie, _ne, iundefsym, nundefsym = struct.unpack_from(
                "<IIIIII", data, dysym_cmd_off + 8
            )
            if iundefsym + nundefsym != nsyms:
                return _fail("undefs are not a suffix")
        strtab = bytearray(data[stroff : stroff + strsize])
        u_strx = len(strtab)
        strtab.extend(NEW + b"\0")
        nlist = struct.pack("<IBBHQ", u_strx, N_UNDF | N_EXT, 0, 0, 0)
        insert_at = stroff
        nlist_growth = len(nlist)
        new_data = bytearray(data[:insert_at]) + bytearray(nlist) + bytearray(strtab)
        if stroff + strsize < len(data):
            new_data += data[stroff + strsize :]
        struct.pack_into(
            "<IIII",
            new_data,
            symtab_cmd_off + 8,
            symtab_off,
            nsyms + 1,
            insert_at + nlist_growth,
            len(strtab),
        )
        if dysym_cmd_off is not None:
            struct.pack_into("<I", new_data, dysym_cmd_off + 8 + 20, nundefsym + 1)
        for s in sects:
            so = s["hdr"]
            fileoff, _align, reloff, nreloc, sflags = struct.unpack_from("<IIIII", new_data, so + 48)
            if fileoff >= insert_at:
                struct.pack_into("<I", new_data, so + 48, fileoff + nlist_growth)
            if reloff >= insert_at:
                struct.pack_into("<I", new_data, so + 56, reloff + nlist_growth)
        if ro >= insert_at:
            ro += nlist_growth
        for dic_off in data_in_code:
            dataoff, datasize = struct.unpack_from("<II", new_data, dic_off + 8)
            if dataoff >= insert_at and datasize > 0:
                struct.pack_into("<I", new_data, dic_off + 8, dataoff + nlist_growth)
        for loh_off in loh:
            dataoff, datasize = struct.unpack_from("<II", new_data, loh_off + 8)
            if dataoff >= insert_at and datasize > 0:
                struct.pack_into("<I", new_data, loh_off + 8, dataoff + nlist_growth)
        new_idx = nsyms
        data = new_data

    struct.pack_into("<I", data, ro + 4, (rest & ~0xFFFFFF) | (new_idx & 0xFFFFFF))

    # Re-read and require exactly one in-function NEW reloc and the same
    # number of OLD relocs outside the function.
    symtab_off2, nsyms2, stroff2, strsize2 = struct.unpack_from("<IIII", data, symtab_cmd_off + 8)
    names2, syms2 = _names(data, symtab_off2, nsyms2, stroff2)
    pubs2 = [s for s in syms2 if s[0] == FUNC]
    if len(pubs2) != 1:
        return _fail("field symbol lost")
    start2 = pubs2[0][3]
    sect2 = pubs2[0][2]
    later2 = sorted(s[3] for s in syms2 if s[2] == sect2 and s[3] > start2)
    end2 = later2[0]
    # Section headers may have moved their file offsets. Re-walk relocs
    # from the updated headers.
    off = 32
    old_out2 = 0
    new_in2 = 0
    for _ in range(ncmds):
        cmd, cmdsize = struct.unpack_from("<II", data, off)
        if cmd == LC_SEGMENT_64:
            nsects = struct.unpack_from("<I", data, off + 64)[0]
            so = off + 72
            for _s in range(nsects):
                addr = struct.unpack_from("<Q", data, so + 32)[0]
                _fileoff, _align, reloff, nreloc, _sflags = struct.unpack_from("<IIIII", data, so + 48)
                for ri in range(nreloc):
                    ro2 = reloff + ri * 8
                    r_addr, rest2 = struct.unpack_from("<iI", data, ro2)
                    r_symbolnum = rest2 & 0xFFFFFF
                    r_extern = (rest2 >> 27) & 1
                    if not r_extern or r_symbolnum >= len(names2):
                        continue
                    nm = names2[r_symbolnum]
                    inside = start2 <= (addr + r_addr) < end2
                    if nm == OLD and not inside:
                        old_out2 += 1
                    elif nm == OLD and inside:
                        return _fail("old reloc still inside the field function")
                    elif nm == NEW and inside:
                        new_in2 += 1
                    elif nm == NEW and not inside:
                        return _fail("s460 symbol used outside the field function")
                so += 80
        off += cmdsize
    if new_in2 != 1 or old_out2 != old_out:
        return _fail("verify new=%d old_out %d -> %d" % (new_in2, old_out, old_out2))

    tmp = path + ".s460tmp"
    with open(tmp, "wb") as f:
        f.write(data)
    os.replace(tmp, path)
    print(
        "g05_s460: retargeted 1 field size reloc, %d other demoted size relocs kept" % old_out,
        file=sys.stderr,
    )
    return 0


def main(argv):
    if len(argv) != 2:
        print("usage: g05_s460_field_over16_reloc.py <pabi_weak.o>", file=sys.stderr)
        return 1
    return patch(argv[1])


if __name__ == "__main__":
    sys.exit(main(sys.argv))
