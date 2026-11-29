#!/usr/bin/env python3
"""s308: after Darwin G.7 redefine-sym on a sidecar, retarget same-TU
relocs that now name a G.7 loser back to the short name, as a new
undefined external, when that short name has a LINK_WINNERS keeper.

Leave the loser T in place under its unique loser name so Darwin
official pure-ld still sees exactly one strong T for the short name
and no second strong T for the loser name. Do not unwind s295 G.7
or s285. Same 10.22 spirit already used for typeck_x (do not leave
same-TU call sites bound to the dead name).

Sidecars may be MH_OBJECT or a Darwin ar archive of MH_OBJECT
members (e.g. parser_asm_thin_glue.o). Archive typool typool-indexes
are rebuilt with ranlib after a member grows.

PLATFORM: MACOS MH_OBJECT or Darwin ar. Args: <sidecar.o> <old>=<new> [...]
"""
from __future__ import print_function

import struct
import subprocess
import sys
from pathlib import Path


LC_SEGMENT_64 = 0x19
LC_SYMTAB = 0x2
LC_DYSYMTAB = 0xB
LC_DATA_IN_CODE = 0x29

N_EXT = 0x01
N_UNDF = 0x00

MH_MAGIC_64 = b"\xcf\xfa\xed\xfe"
AR_MAGIC = b"!<arch>\n"


def _retarget_mh_object_bytes(data, pairs):
    # pairs: list of (old_bytes, new_bytes) short-name -> loser-name
    # returns (new_bytes, npatched) or (None, None) on hard error
    data = bytearray(data)
    if data[:4] != MH_MAGIC_64:
        return None, None
    if len(data) < 32:
        return None, None
    _magic, _cputype, _cpusub, filetype, ncmds, _sizeofcmds, _flags, _reserved = struct.unpack_from(
        "<IIIIIIII", data, 0
    )
    if filetype != 1:
        return None, None

    off = 32
    symtab_cmd_off = dysym_cmd_off = None
    symtab_off = nsyms = stroff = strsize = None
    sect_hdrs = []
    data_in_code_cmd_off = []
    for _ in range(ncmds):
        if off + 8 > len(data):
            return None, None
        cmd, cmdsize = struct.unpack_from("<II", data, off)
        if cmdsize < 8 or off + cmdsize > len(data):
            return None, None
        if cmd == LC_SEGMENT_64:
            if off + 72 > len(data):
                return None, None
            nsects = struct.unpack_from("<I", data, off + 64)[0]
            so = off + 72
            for _s in range(nsects):
                if so + 80 > len(data):
                    return None, None
                sect_hdrs.append({"hdr": so})
                so += 80
        elif cmd == LC_SYMTAB:
            symtab_cmd_off = off
            symtab_off, nsyms, stroff, strsize = struct.unpack_from("<IIII", data, off + 8)
        elif cmd == LC_DYSYMTAB:
            dysym_cmd_off = off
        elif cmd == LC_DATA_IN_CODE:
            data_in_code_cmd_off.append(off)
        off += cmdsize

    if symtab_cmd_off is None or symtab_off is None:
        return None, None
    nlist_end = symtab_off + nsyms * 16
    if stroff != nlist_end:
        return None, None
    if stroff + strsize > len(data) or nlist_end > len(data):
        return None, None

    names = []
    for i in range(nsyms):
        so = symtab_off + i * 16
        sx = struct.unpack_from("<I", data, so)[0]
        if stroff + sx >= len(data):
            names.append(b"")
            continue
        nm = bytes(data[stroff + sx :].split(b"\0")[0])
        names.append(nm)

    new_to_old = {}
    for old, new in pairs:
        if new not in names:
            continue
        new_to_old[new] = old

    if not new_to_old:
        return bytes(data), 0

    dem_relocs = []
    for s in sect_hdrs:
        so = s["hdr"]
        _offset, _align, reloff, nreloc, _flags = struct.unpack_from("<IIIII", data, so + 48)
        if nreloc == 0:
            continue
        if reloff < 0 or reloff + nreloc * 8 > len(data):
            return None, None
        for ri in range(nreloc):
            ro = reloff + ri * 8
            _addr, rest = struct.unpack_from("<iI", data, ro)
            r_symbolnum = rest & 0xFFFFFF
            r_extern = (rest >> 27) & 1
            if not r_extern:
                continue
            if r_symbolnum >= len(names):
                continue
            nm = names[r_symbolnum]
            if nm in new_to_old:
                dem_relocs.append((ro, rest, nm))

    used_news = sorted(set(nm for _ro, _rest, nm in dem_relocs))
    if not used_news:
        return bytes(data), 0
    targets = []
    seen_old = set()
    for new in used_news:
        old = new_to_old[new]
        if old in seen_old:
            continue
        seen_old.add(old)
        targets.append(old)

    strtab = bytearray(bytes(data[stroff : stroff + strsize]))
    u_indices = {}
    nlists = b""
    for t in targets:
        u_strx = len(strtab)
        strtab.extend(t + b"\0")
        u_indices[t] = nsyms + len(u_indices)
        nlists += struct.pack("<IBBHQ", u_strx, N_UNDF | N_EXT, 0, 0, 0)

    insert_at = stroff
    nlist_growth = len(nlists)
    new_data = bytearray(data[:insert_at]) + bytearray(nlists) + bytearray(strtab)
    if stroff + strsize < len(data):
        new_data += data[stroff + strsize :]

    struct.pack_into(
        "<IIII",
        new_data,
        symtab_cmd_off + 8,
        symtab_off,
        nsyms + len(targets),
        insert_at + nlist_growth,
        len(strtab),
    )
    if dysym_cmd_off is not None:
        _il, _nl, _ie, _ne, iundefsym, nundefsym = struct.unpack_from(
            "<IIIIII", new_data, dysym_cmd_off + 8
        )
        if iundefsym + nundefsym == nsyms:
            struct.pack_into("<I", new_data, dysym_cmd_off + 8 + 20, nundefsym + len(targets))
        else:
            struct.pack_into("<II", new_data, dysym_cmd_off + 8 + 16, nsyms, len(targets))

    for s in sect_hdrs:
        so = s["hdr"]
        offset, _align, reloff, nreloc, _flags = struct.unpack_from("<IIIII", new_data, so + 48)
        if offset >= insert_at:
            struct.pack_into("<I", new_data, so + 48, offset + nlist_growth)
        if reloff >= insert_at:
            struct.pack_into("<I", new_data, so + 56, reloff + nlist_growth)

    for dic_off in data_in_code_cmd_off:
        dataoff, datasize = struct.unpack_from("<II", new_data, dic_off + 8)
        if dataoff >= insert_at and datasize > 0:
            struct.pack_into("<I", new_data, dic_off + 8, dataoff + nlist_growth)

    for ro, rest, nm in dem_relocs:
        old = new_to_old[nm]
        u_idx = u_indices[old]
        struct.pack_into("<I", new_data, ro + 4, (rest & ~0xFFFFFF) | (u_idx & 0xFFFFFF))

    return bytes(new_data), len(dem_relocs)


def _parse_ar_members(data):
    if data[:8] != AR_MAGIC:
        return None
    off = 8
    members = []
    while off + 60 <= len(data):
        hdr = data[off : off + 60]
        if hdr[58:60] != b"`\n":
            return None
        name16 = bytes(hdr[0:16])
        try:
            size = int(hdr[48:58].decode().strip())
        except ValueError:
            return None
        payload = data[off + 60 : off + 60 + size]
        if len(payload) != size:
            return None
        if name16.startswith(b"#1/"):
            try:
                nlen = int(name16[3:].decode().strip())
            except ValueError:
                return None
            if nlen < 0 or nlen > size:
                return None
            longname = payload[:nlen]
            content = payload[nlen:]
        else:
            longname = None
            content = payload
        next_off = off + 60 + size
        if next_off % 2:
            next_off += 1
        members.append({"hdr": hdr, "name16": name16, "longname": longname, "content": content})
        off = next_off
    return members


def _is_symdef(member):
    ln = member["longname"] if member["longname"] is not None else member["name16"]
    return ln.startswith(b"__.SYMDEF")


def _write_ar(members):
    out = bytearray(AR_MAGIC)
    for m in members:
        content = m["content"]
        longname = m["longname"]
        hdr = bytearray(m["hdr"])
        if longname is not None:
            nlen = len(longname)
            name16 = ("#1/%d" % nlen).encode().ljust(16, b" ")
            payload = longname + content
        else:
            name16 = m["name16"]
            payload = content
        size = len(payload)
        hdr[0:16] = name16
        hdr[48:58] = ("%-10d" % size).encode()
        hdr[58:60] = b"`\n"
        out += hdr
        out += payload
        if len(out) % 2:
            out += b"\n"
    return bytes(out)


def _retarget(path, pairs):
    raw = Path(path).read_bytes()
    if raw[:4] == MH_MAGIC_64:
        new_data, n = _retarget_mh_object_bytes(raw, pairs)
        if n is None:
            print("g05_darwin_g7_retarget_winners: typool typool-failed typool typool-to typool typool-parse typool typool-MH_OBJECT typool typool-%s" % path, file=sys.stderr)
            return None
        if n:
            Path(path).write_bytes(new_data)
        return n
    if raw[:8] == AR_MAGIC:
        members = _parse_ar_members(raw)
        if members is None:
            print("g05_darwin_g7_retarget_winners: typool typool-failed typool typool-to typool typool-parse typool typool-ar typool typool-archive typool typool-%s" % path, file=sys.stderr)
            return None
        total = 0
        changed = False
        new_members = []
        for m in members:
            if _is_symdef(m):
                new_members.append(m)
                continue
            content = m["content"]
            if content[:4] == MH_MAGIC_64:
                new_content, n = _retarget_mh_object_bytes(content, pairs)
                if n is None:
                    name = (m["longname"] or m["name16"]).decode("latin1", "replace")
                    print("g05_darwin_g7_retarget_winners: typool typool-failed typool typool-to typool typool-parse typool typool-MH_OBJECT typool typool-member typool typool-%s typool typool-in typool typool-%s" % (name, path), file=sys.stderr)
                    return None
                if n:
                    m = dict(m)
                    m["content"] = new_content
                    total += n
                    changed = True
            new_members.append(m)
        if not changed:
            return 0
        # Drop typool typool-stale SYMDEF; ranlib rebuilds the typool typool-index
        # after member sizes typool typool-change typool typool-.
        kept = [m for m in new_members if not _is_symdef(m)]
        Path(path).write_bytes(_write_ar(kept))
        r = subprocess.run(["ranlib", path], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, errors="replace")
        if r.returncode != 0:
            print("g05_darwin_g7_retarget_winners: ranlib typool typool-failed typool typool-on typool typool-%s typool typool-(rc typool typool-%d): typool typool-%s" % (path, r.returncode, (r.stderr or "").strip()), file=sys.stderr)
            return None
        return total
    print("g05_darwin_g7_retarget_winners: not mach-o 64 or Darwin ar: %s" % path, file=sys.stderr)
    return None


def main(argv):
    if len(argv) < 3:
        print("usage: g05_darwin_g7_retarget_winners.py <sidecar.o> <old>=<new> [...]", file=sys.stderr)
        return 2
    path = argv[1]
    pairs = []
    for item in argv[2:]:
        if "=" not in item:
            print("g05_darwin_g7_retarget_winners: bad pair %r" % item, file=sys.stderr)
            return 2
        old, _, new = item.partition("=")
        if not old or not new:
            print("g05_darwin_g7_retarget_winners: bad pair %r" % item, file=sys.stderr)
            return 2
        if not old.startswith("_"):
            old = "_" + old
        if not new.startswith("_"):
            new = "_" + new
        pairs.append((old.encode(), new.encode()))
    n = _retarget(path, pairs)
    if n is None:
        return 1
    print("g05_relink_xlang: s308 Darwin G.7 typool typool-retarget typool typool-%d typool typool-same-TU typool typool-reloc(s) typool typool-to typool typool-LINK_WINNERS typool typool-short typool typool-names typool typool-on typool typool-%s" % (n, path), file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
