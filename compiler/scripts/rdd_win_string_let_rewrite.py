#!/usr/bin/env python3
"""Rewrite Windows-tip-dropped `let name: *u8 = "lit"` into byte stores.

The Nov 5 tip parse-skips a function that contains that let. Call-argument
string literals stay. Assignments back to the same name (`pref = "lit"`)
are stored into the same buffer. The committed thin is not edited; the
Windows ensure path compiles this temp. PLATFORM: WINDOWS.
"""
import re
import sys

let_re = re.compile(r'^(\s*)let (\w+): \*u8 = "((?:\\.|[^"\\])*)";\s*$')
asg_re = re.compile(r'^(\s*)(\w+) = "((?:\\.|[^"\\])*)";\s*$')
fn_re = re.compile(r'^\s*(?:export\s+)?function\s+')


def unescape(s):
    out = []
    i = 0
    while i < len(s):
        if s[i] == "\\" and i + 1 < len(s):
            n = s[i + 1]
            out.append({"n": "\n", "t": "\t", "r": "\r", "\\": "\\", '"': '"', "0": "\0"}.get(n, n))
            i += 2
        else:
            out.append(s[i])
            i += 1
    return "".join(out)


def emit_stores(indent, raw, text):
    lines = []
    data = unescape(text).encode("utf-8")
    for i, b in enumerate(data):
        lines.append("%s%s[%d] = %d;\n" % (indent, raw, i, b))
    lines.append("%s%s[%d] = 0;\n" % (indent, raw, len(data)))
    return lines


def rewrite(src_text):
    lines = src_text.splitlines(True)
    depth = 0
    func_id = 0
    groups = {}
    hits = []
    for idx, line in enumerate(lines):
        body = line.split("//", 1)[0]
        if depth == 0 and fn_re.match(line):
            func_id += 1
        m = let_re.match(line.rstrip("\n"))
        if m:
            key = (func_id, m.group(2))
            groups.setdefault(key, []).append((idx, "let", m.group(1), m.group(3)))
            hits.append(idx)
        else:
            m2 = asg_re.match(line.rstrip("\n"))
            if m2:
                key = (func_id, m2.group(2))
                if key in groups:
                    groups[key].append((idx, "asg", m2.group(1), m2.group(3)))
                    hits.append(idx)
        depth += body.count("{") - body.count("}")
        if depth < 0:
            depth = 0
    if len(hits) < 7:
        raise SystemExit("rdd win rewrite: expected >= 7 string lets, got %d" % len(hits))
    replace = {}
    for (func_id, name), items in groups.items():
        raw = name + "_cstr"
        longest = max(len(unescape(text).encode("utf-8")) for _, _, _, text in items)
        cap = longest + 1
        for idx, kind, indent, text in items:
            chunk = []
            if kind == "let":
                chunk.append("%slet %s: u8[%d] = [];\n" % (indent, raw, cap))
            chunk.extend(emit_stores(indent, raw, text))
            if kind == "let":
                chunk.append("%slet %s: *u8 = &%s[0];\n" % (indent, name, raw))
            else:
                chunk.append("%s%s = &%s[0];\n" % (indent, name, raw))
            replace[idx] = chunk
    out = []
    for idx, line in enumerate(lines):
        if idx in replace:
            out.extend(replace[idx])
        else:
            out.append(line)
    text = "".join(out)
    if re.search(r'let \w+: \*u8 = "', text):
        raise SystemExit("rdd win rewrite: string let remains")
    return text


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: rdd_win_rewrite.py IN.x OUT.x")
    src = open(sys.argv[1], encoding="utf-8").read()
    out = rewrite(src)
    open(sys.argv[2], "w", encoding="utf-8", newline="\n").write(out)
    print("rdd win rewrite ok (%d bytes)" % len(out))


if __name__ == "__main__":
    main()
