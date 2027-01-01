#!/usr/bin/env bash
# g05_primary_tramp_win_build.sh OUT.o
# tip_l4 Win DIG: build pthin_expr_primary_tramp via split + stubs.
# Full tramp / multi-export TUs hit CG002 (59-fn / label match). Proven
# split: calls + faces + export groups + one-fns; five faces SEGV/CG002 even
# alone → pthin_expr_primary_tramp_win_stubs.x. Localize Lxml_* then ld -r.
# Compiler order matches g05_p9a_win_bridge_build: xlang_bi, else the tip
# (./xlang.exe after step2b, else xlang.pre_l4_aside). L4 step2 does not
# leave xlang_bi on disk. The windows seed emits ELF and is not a COFF
# producer, so it is not a candidate.
# The Nov 5 tip crashes (rc 127) on `let g_pthin_primary_field_depth`.
# The two faces that read it are the stub file, so the windows view drops
# that global before the split. Gate: all g05_primary_tramp_pure symbols T,
# tramp-face U = 0 (no false green).
# cwd: compiler/. PLATFORM: WINDOWS.
set -euo pipefail
out="${1:-}"
if [ -z "$out" ]; then
  echo "g05_primary_tramp_win_build: need <out.o>" >&2
  exit 2
fi
if [ ! -f src/asm/pthin_expr_primary_tramp.x ]; then
  echo "g05_primary_tramp_win_build: missing tramp.x" >&2
  exit 1
fi
if [ ! -f src/asm/pthin_expr_primary_tramp_win_stubs.x ]; then
  echo "g05_primary_tramp_win_build: missing win stubs" >&2
  exit 1
fi
_xl=""
for c in ./xlang_bi.exe ./xlang_bi; do
  if [ -x "$c" ]; then _xl="$c"; break; fi
done
if [ -z "$_xl" ]; then
  for c in ./xlang.exe ./xlang ./xlang.pre_l4_aside; do
    if [ -x "$c" ]; then _xl="$c"; break; fi
  done
fi
if [ -z "$_xl" ]; then
  echo "g05_primary_tramp_win_build: no xlang_bi or tip aside" >&2
  exit 1
fi
_tmpdir="${TMPDIR:-/tmp}"
# MSYS mktemp rejects XXXXXX.ext — create then suffix.
_workdir="$(mktemp -d "${_tmpdir}/tramp_win.XXXXXX")"
cleanup() { rm -rf "$_workdir"; }
trap cleanup EXIT

_winonly="${_workdir}/winonly.x"
_parts_dir="${_workdir}/parts"
mkdir -p "$_parts_dir"

# PLATFORM: WINDOWS — MSYS wait can stay blocked after xlang, objcopy, ld,
# or nm has already exited. r55 wrote the merged trampoline object and then
# sat in the post-merge nm gate with no child. Poll kill -0 and do not wait.
# cwd is compiler/. The helper lives in scripts/pure_ld_shared.sh.
# shellcheck source=pure_ld_shared.sh
. scripts/pure_ld_shared.sh

# Compile one trampoline part. Success is a non-empty object after the
# compiler pid disappears. The compiler exit status is not recovered.
_tramp_compile() {
  local src="$1" obj="$2" log="$3" pid
  rm -f "$obj"
  "$_xl" -backend asm -c "$src" -o "$obj" >"$log" 2>&1 &
  pid=$!
  if ! pure_asm_win_child_gone "$pid" 60; then
    kill -TERM "$pid" 2>/dev/null || true
    sleep 1
    kill -KILL "$pid" 2>/dev/null || true
    return 1
  fi
  [ -s "$obj" ]
}

# Write nm text for OBJ into NM_OUT. Returns 1 if nm is still alive after 30s.
_tramp_nm_capture() {
  local obj="$1" nm_out="$2" pid
  rm -f "$nm_out"
  nm "$obj" >"$nm_out" 2>/dev/null &
  pid=$!
  if ! pure_asm_win_child_gone "$pid" 30; then
    kill -TERM "$pid" 2>/dev/null || true
    rm -f "$nm_out"
    return 1
  fi
  [ -f "$nm_out" ]
}

# 1) windows-cfg-only view (same filter as g05_p9a_win_bridge_build).
python3 - "$_winonly" <<'PY'
import re, sys
src = open("src/asm/pthin_expr_primary_tramp.x", encoding="utf-8").read().splitlines(True)
out = []
i = 0
cfg_re = re.compile(r'^\s*#\[cfg\(target_os\s*=\s*"(linux|macos|freebsd|windows)"\)\]\s*$')

def skip_doc_and_item(i, lines):
    n = len(lines)
    while i < n and lines[i].strip() == "":
        i += 1
    if i < n and lines[i].lstrip().startswith("/**"):
        while i < n and "*/" not in lines[i]:
            i += 1
        if i < n:
            i += 1
        while i < n and lines[i].strip() == "":
            i += 1
    # Skip attribute lines (#[no_mangle], #[cfg(...)] already consumed).
    while i < n and lines[i].lstrip().startswith("#["):
        i += 1
        while i < n and lines[i].strip() == "":
            i += 1
    if i >= n:
        return i
    if re.match(r'^\s*extern\s+function\s+', lines[i]) or re.match(r'^\s*export\s+extern\s+', lines[i]):
        while i < n:
            line = lines[i]
            i += 1
            if ";" in line:
                break
        return i
    if re.match(r'^\s*(export\s+)?function\s+', lines[i]):
        depth = 0
        started = False
        while i < n:
            for ch in lines[i]:
                if ch == "{":
                    depth += 1
                    started = True
                elif ch == "}":
                    depth -= 1
            i += 1
            if started and depth <= 0:
                break
        return i
    return i + 1

while i < len(src):
    m = cfg_re.match(src[i])
    if m:
        osname = m.group(1)
        i += 1
        if osname != "windows":
            i = skip_doc_and_item(i, src)
        continue
    out.append(src[i])
    i += 1
text = "".join(out)
# PLATFORM: WINDOWS — Nov 5 tip rc 127 on this global. Stub faces own it.
text = text.replace("let g_pthin_primary_field_depth: i32[1] = [0];\n", "")
open(sys.argv[1], "w", encoding="utf-8").write(text)
PY

# 2) Split winonly into proven TUs; drop stubbed faces (provided by stubs.x).
python3 - "$_winonly" "$_parts_dir" <<'PY'
import re, sys, os
lines = open(sys.argv[1], encoding="utf-8").read().splitlines(True)
parts_dir = sys.argv[2]

# Locate function ranges: (start, end, name, is_export)
ranges = []
i = 0
while i < len(lines):
    if re.match(r'^\s*(export\s+)?function\s+', lines[i]):
        m = re.search(r'function\s+(\w+)', lines[i])
        name = m.group(1)
        is_export = bool(re.match(r'^\s*export\s+function\s+', lines[i]))
        j = i
        while j < len(lines) and j < i + 8:
            if "{" in lines[j]:
                depth = 0
                started = False
                k = j
                while k < len(lines):
                    for ch in lines[k]:
                        if ch == "{":
                            depth += 1
                            started = True
                        elif ch == "}":
                            depth -= 1
                    k += 1
                    if started and depth <= 0:
                        s = i
                        t = i - 1
                        while t >= 0 and lines[t].strip() == "":
                            t -= 1
                        if t >= 0 and "*/" in lines[t]:
                            while t >= 0 and "/**" not in lines[t]:
                                t -= 1
                            if t >= 0:
                                s = t
                        if s > 0 and "no_mangle" in lines[s - 1]:
                            s -= 1
                        ranges.append((s, k, name, is_export))
                        i = k - 1
                        break
                break
            if ";" in lines[j] and j > i:
                break
            j += 1
    i += 1

# preamble: everything before first function
first_fn = min(r[0] for r in ranges) if ranges else len(lines)
preamble = lines[:first_fn]

# Turn bodies of kept exports into externs when building a sibling TU.
STUBBED = {
    "parser_asm_empty_ident_braces_prefer_block_ptr_c",
    "parser_asm_string_lit_append_byte_ptr_c",
    "parser_asm_struct_lit_append_field_src_c",
    "parser_asm_struct_lit_append_shorthand_src_c",
    "parser_asm_struct_lit_parse_field_value_c",
}
# helpers always defined in calls / set TUs
CALLS = {
    "pthin_primary_call_parse_expr",
    "pthin_primary_call_finish",
    "pthin_primary_call_match",
    "pthin_primary_call_lex_next",
    "pthin_primary_call_type_ref",
    "pthin_primary_call_skip_angle",
    "pthin_primary_call_simd",
    "pthin_primary_write_back",
}
FACES = {"pthin_primary_face_primary", "pthin_primary_face_struct"}
SET_FINISH = {"pthin_primary_set_finish_zeros"}
# skip helpers that only serve stubbed faces
SKIP_HELPERS = {"pthin_primary_set_init_overflow", "pthin_primary_set_copy_name"}

EXP1 = {
    "parser_parse_match_ptr_into_c",
    "parser_parse_at_simd_builtin_ptr_into_c",
    "parser_asm_lbrace_looks_like_block_ptr_c",
}
EXP3 = {
    "parser_asm_parse_anonymous_struct_lit_ptr_c",
    "parser_asm_parse_type_ref_ptr_into_c",
    "parser_asm_skip_angle_count_ptr_into_c",
}
EXP4 = {
    "parser_asm_ident_pre_dispatch_ptr_c",
    "parser_asm_append_type_inst_mangle_c",
    "parser_asm_parse_primary_into_slice_c",
}
ONES = {
    "labi_pthin_expr_primary_slice_marker",
    "parser_asm_finish_struct_lit_from_type_ident_into_c",
    "parser_asm_parse_anonymous_struct_lit_c",
    "parser_asm_parse_struct_lit_fields_ptr_c",
    "parser_asm_string_lit_decode_span_ptr_c",
    "parser_parse_expr_ptr_into_c",
    "parser_finish_struct_lit_ptr_into_c",
    "pthin_expr_primary_tramp_w1539_anchor",
}

def sig_line(block_lines):
    for ln in block_lines:
        m = re.match(r'^\s*(export\s+)?function\s+(.+;)\s*$', ln)
        if m and ";" in ln:
            return "extern function " + m.group(2) + "\n"
        m = re.match(r'^\s*(export\s+)?function\s+(.+)$', ln)
        if m:
            # multi-line sig — rare; fall through
            pass
    # rebuild from first function line through ')' before '{'
    buf = []
    started = False
    for ln in block_lines:
        if re.match(r'^\s*(export\s+)?function\s+', ln):
            started = True
        if not started:
            continue
        buf.append(ln.rstrip("\n"))
        if "{" in ln:
            sig = " ".join(buf)
            sig = re.sub(r'\s*\{.*', '', sig)
            sig = re.sub(r'^\s*export\s+', '', sig)
            return "extern " + sig.strip() + ";\n"
    return None

def collect(names):
    return [r for r in ranges if r[2] in names]

def write_tu(path, keep_names, extra_extern_names=None):
    keep = collect(keep_names)
    # externs for all other non-stubbed functions this TU may call
    extern_names = set()
    if extra_extern_names:
        extern_names |= set(extra_extern_names)
    # default: calls + faces available as extern when not in keep
    for n in CALLS | FACES | SET_FINISH | EXP1 | EXP3 | EXP4 | ONES:
        if n not in keep_names:
            extern_names.add(n)
    for n in STUBBED | SKIP_HELPERS:
        extern_names.discard(n)
    body = []
    seen_ext = set()
    for r in ranges:
        if r[2] in extern_names and r[2] not in seen_ext:
            sl = sig_line(lines[r[0]:r[1]])
            if sl:
                body.append(sl)
                seen_ext.add(r[2])
    for r in keep:
        body.extend(lines[r[0]:r[1]])
        if not body[-1].endswith("\n"):
            body.append("\n")
        body.append("\n")
    with open(path, "w", encoding="utf-8") as f:
        f.write("".join(preamble))
        if not "".join(preamble).endswith("\n"):
            f.write("\n")
        f.write("".join(body))

write_tu(os.path.join(parts_dir, "calls.x"), CALLS, extra_extern_names=set())
write_tu(os.path.join(parts_dir, "faces.x"), FACES)
write_tu(os.path.join(parts_dir, "exp1.x"), EXP1)
write_tu(os.path.join(parts_dir, "exp3.x"), EXP3)
write_tu(os.path.join(parts_dir, "exp4.x"), EXP4)
write_tu(os.path.join(parts_dir, "set_finish.x"), SET_FINISH)
for n in sorted(ONES):
    write_tu(os.path.join(parts_dir, f"one_{n}.x"), {n})
print("parts", len(os.listdir(parts_dir)))
PY

# PE tip CG002s a struct literal, so the windows parts store those
# results in zeroed byte buffers. The committed tramp .x stays. The
# field-value face is the stub file and is not rewritten here.
# PLATFORM: WINDOWS.
python3 - "$_parts_dir" <<'PY'
import os, sys
parts = sys.argv[1]
files = []
for name in sorted(os.listdir(parts)):
    if not name.endswith(".x"):
        continue
    path = os.path.join(parts, name)
    with open(path, encoding="utf-8") as f:
        files.append([name, path, f.read()])

def sub_one(label, old, new):
    n = 0
    for row in files:
        c = row[2].count(old)
        if c:
            row[2] = row[2].replace(old, new)
            n += c
    if n != 1:
        sys.stderr.write(
            "g05_primary_tramp_win_build: struct-lit rewrite %s count %d\n" % (label, n)
        )
        sys.exit(1)

NULL5_RET0 = (
    "  if (arena == 0 as *u8 || lex_inout == 0 as *u8 || source == 0 as *u8 || out_ok == 0 as *i32 || out_expr_ref == 0 as *i32) {\n"
    "    return 0;\n"
    "  }\n"
)
NULL5_RET0_NEW = (
    "  if (arena == 0 as *u8) { return 0; }\n"
    "  if (lex_inout == 0 as *u8) { return 0; }\n"
    "  if (source == 0 as *u8) { return 0; }\n"
    "  if (out_ok == 0 as *i32) { return 0; }\n"
    "  if (out_expr_ref == 0 as *i32) { return 0; }\n"
)
NULL5_RET = (
    "  if (arena == 0 as *u8 || lex_inout == 0 as *u8 || source == 0 as *u8 || out_ok == 0 as *i32 || out_expr_ref == 0 as *i32) {\n"
    "    return;\n"
    "  }\n"
)
NULL5_RET_NEW = (
    "  if (arena == 0 as *u8) { return; }\n"
    "  if (lex_inout == 0 as *u8) { return; }\n"
    "  if (source == 0 as *u8) { return; }\n"
    "  if (out_ok == 0 as *i32) { return; }\n"
    "  if (out_expr_ref == 0 as *i32) { return; }\n"
)
RES_LIT = "  let res: PthinPrimaryExprResult = { ok: 0, expr_ref: 0, next_lex: { pos: 0, line: 0, col: 0 } };\n"
RES_RAW = "  let raw: u8[24] = [];\n  raw[0] = 0;\n"
RES_PTR = "    let res: *PthinPrimaryExprResult = &raw[0] as *PthinPrimaryExprResult;\n"

sub_one(
    "parse_expr",
    NULL5_RET0
    + RES_LIT
    + "  unsafe {\n"
    + "    pthin_primary_call_parse_expr(arena, lex_inout as *PthinPrimaryLex, source, &res);\n"
    + "    pthin_primary_write_back(&res, lex_inout, out_ok, out_expr_ref);\n"
    + "  }\n"
    + "  return 1;\n",
    NULL5_RET0_NEW
    + RES_RAW
    + "  unsafe {\n"
    + RES_PTR
    + "    pthin_primary_call_parse_expr(arena, lex_inout as *PthinPrimaryLex, source, res);\n"
    + "    pthin_primary_write_back(res, lex_inout, out_ok, out_expr_ref);\n"
    + "  }\n"
    + "  return 1;\n",
)
sub_one(
    "finish_ptr",
    NULL5_RET
    + RES_LIT
    + "  unsafe {\n"
    + "    pthin_primary_call_finish(arena, lit_ref, lex_inout as *PthinPrimaryLex, source, &res);\n"
    + "    pthin_primary_write_back(&res, lex_inout, out_ok, out_expr_ref);\n"
    + "  }\n",
    NULL5_RET_NEW
    + RES_RAW
    + "  unsafe {\n"
    + RES_PTR
    + "    pthin_primary_call_finish(arena, lit_ref, lex_inout as *PthinPrimaryLex, source, res);\n"
    + "    pthin_primary_write_back(res, lex_inout, out_ok, out_expr_ref);\n"
    + "  }\n",
)
sub_one(
    "match",
    NULL5_RET0
    + RES_LIT
    + "  unsafe {\n"
    + "    pthin_primary_call_match(arena, lex_inout as *PthinPrimaryLex, source, &res);\n"
    + "    pthin_primary_write_back(&res, lex_inout, out_ok, out_expr_ref);\n"
    + "  }\n"
    + "  return 1;\n",
    NULL5_RET0_NEW
    + RES_RAW
    + "  unsafe {\n"
    + RES_PTR
    + "    pthin_primary_call_match(arena, lex_inout as *PthinPrimaryLex, source, res);\n"
    + "    pthin_primary_write_back(res, lex_inout, out_ok, out_expr_ref);\n"
    + "  }\n"
    + "  return 1;\n",
)
sub_one(
    "simd",
    NULL5_RET0
    + RES_LIT
    + "  let r0: PthinPrimaryLexResult = {\n"
    + "    next_lex: { pos: 0, line: 0, col: 0 },\n"
    + "    tok: { kind: 0, line: 0, col: 0, int_val: 0, float_val: 0.0, ident: 0 as *u8, ident_len: 0 },\n"
    + "    token_start: 0\n"
    + "  };\n"
    + "  let cur: u8[16] = [];\n"
    + "  cur[0] = 0;\n"
    + "  unsafe {\n"
    + "    memcpy(&cur[0], lex_inout, 16);\n"
    + "    pthin_primary_call_lex_next(&r0, &cur[0] as *PthinPrimaryLex, source);\n"
    + "    pthin_primary_call_simd(arena, &r0, source, &res);\n"
    + "    pthin_primary_write_back(&res, lex_inout, out_ok, out_expr_ref);\n"
    + "  }\n"
    + "  return 1;\n",
    NULL5_RET0_NEW
    + RES_RAW
    + "  let raw0: u8[72] = [];\n"
    + "  raw0[0] = 0;\n"
    + "  let cur: u8[16] = [];\n"
    + "  cur[0] = 0;\n"
    + "  unsafe {\n"
    + RES_PTR
    + "    let r0: *PthinPrimaryLexResult = &raw0[0] as *PthinPrimaryLexResult;\n"
    + "    memcpy(&cur[0], lex_inout, 16);\n"
    + "    pthin_primary_call_lex_next(r0, &cur[0] as *PthinPrimaryLex, source);\n"
    + "    pthin_primary_call_simd(arena, r0, source, res);\n"
    + "    pthin_primary_write_back(res, lex_inout, out_ok, out_expr_ref);\n"
    + "  }\n"
    + "  return 1;\n",
)
sub_one(
    "fields",
    NULL5_RET
    + RES_LIT
    + "  let cur: u8[16] = [];\n"
    + "  cur[0] = 0;\n"
    + "  let ok: i32 = 0;\n"
    + "  let refv: i32 = 0;\n"
    + "  unsafe {\n"
    + "    if (lit_ref != 0) {\n"
    + "      memcpy(&cur[0], lex_inout, 16);\n"
    + "      let rc: i32 = parser_asm_parse_struct_lit_fields_x_into_c(arena, lit_ref, &cur[0], source, &ok, &refv);\n"
    + "      if (rc != 0 && ok != 0) {\n"
    + "        res.ok = 1;\n"
    + "        res.expr_ref = refv;\n"
    + "        let rp: *u8 = &res as *u8;\n"
    + "        memcpy(rp + 8, &cur[0], 16);\n"
    + "      }\n"
    + "    }\n"
    + "    pthin_primary_write_back(&res, lex_inout, out_ok, out_expr_ref);\n"
    + "  }\n",
    NULL5_RET_NEW
    + RES_RAW
    + "  let cur: u8[16] = [];\n"
    + "  cur[0] = 0;\n"
    + "  let ok: i32 = 0;\n"
    + "  let refv: i32 = 0;\n"
    + "  unsafe {\n"
    + RES_PTR
    + "    let ri: *i32 = res as *i32;\n"
    + "    if (lit_ref != 0) {\n"
    + "      memcpy(&cur[0], lex_inout, 16);\n"
    + "      let rc: i32 = parser_asm_parse_struct_lit_fields_x_into_c(arena, lit_ref, &cur[0], source, &ok, &refv);\n"
    + "      if (rc != 0) {\n"
    + "        if (ok != 0) {\n"
    + "          ri[0] = 1;\n"
    + "          ri[1] = refv;\n"
    + "          let rp: *u8 = res as *u8;\n"
    + "          memcpy(rp + 8, &cur[0], 16);\n"
    + "        }\n"
    + "      }\n"
    + "    }\n"
    + "    pthin_primary_write_back(res, lex_inout, out_ok, out_expr_ref);\n"
    + "  }\n",
)
sub_one(
    "type_ref",
    "  if (arena == 0 as *u8 || lex_inout == 0 as *u8 || source == 0 as *u8) {\n"
    "    return 0;\n"
    "  }\n"
    "  let cur: u8[16] = [];\n"
    "  cur[0] = 0;\n"
    "  let after: PthinPrimaryLex = { pos: 0, line: 0, col: 0 };\n"
    "  let tr: i32 = 0;\n"
    "  unsafe {\n"
    "    memcpy(&cur[0], lex_inout, 16);\n"
    "    tr = pthin_primary_call_type_ref(arena, &cur[0] as *PthinPrimaryLex, source, &after);\n"
    "    memcpy(lex_inout, &after as *u8, 16);\n"
    "  }\n"
    "  return tr;\n",
    "  if (arena == 0 as *u8) { return 0; }\n"
    "  if (lex_inout == 0 as *u8) { return 0; }\n"
    "  if (source == 0 as *u8) { return 0; }\n"
    "  let cur: u8[16] = [];\n"
    "  cur[0] = 0;\n"
    "  let raw_after: u8[16] = [];\n"
    "  raw_after[0] = 0;\n"
    "  let tr: i32 = 0;\n"
    "  unsafe {\n"
    "    let after: *PthinPrimaryLex = &raw_after[0] as *PthinPrimaryLex;\n"
    "    memcpy(&cur[0], lex_inout, 16);\n"
    "    tr = pthin_primary_call_type_ref(arena, &cur[0] as *PthinPrimaryLex, source, after);\n"
    "    memcpy(lex_inout, after as *u8, 16);\n"
    "  }\n"
    "  return tr;\n",
)
sub_one(
    "skip_angle",
    "  if (lex_inout == 0 as *u8 || source == 0 as *u8 || out_count == 0 as *i32) {\n"
    "    return;\n"
    "  }\n"
    "  let cur: u8[16] = [];\n"
    "  cur[0] = 0;\n"
    "  let after: PthinPrimaryLex = { pos: 0, line: 0, col: 0 };\n"
    "  unsafe {\n"
    "    out_count[0] = 0;\n"
    "    memcpy(&cur[0], lex_inout, 16);\n"
    "    pthin_primary_call_skip_angle(&after, out_count, &cur[0] as *PthinPrimaryLex, source);\n"
    "    memcpy(lex_inout, &after as *u8, 16);\n"
    "  }\n",
    "  if (lex_inout == 0 as *u8) { return; }\n"
    "  if (source == 0 as *u8) { return; }\n"
    "  if (out_count == 0 as *i32) { return; }\n"
    "  let cur: u8[16] = [];\n"
    "  cur[0] = 0;\n"
    "  let raw_after: u8[16] = [];\n"
    "  raw_after[0] = 0;\n"
    "  unsafe {\n"
    "    let after: *PthinPrimaryLex = &raw_after[0] as *PthinPrimaryLex;\n"
    "    out_count[0] = 0;\n"
    "    memcpy(&cur[0], lex_inout, 16);\n"
    "    pthin_primary_call_skip_angle(after, out_count, &cur[0] as *PthinPrimaryLex, source);\n"
    "    memcpy(lex_inout, after as *u8, 16);\n"
    "  }\n",
)

for name, path, text in files:
    if "next_lex: {" in text or "let after: PthinPrimaryLex = {" in text or "let res: PthinPrimaryExprResult = {" in text:
        sys.stderr.write("g05_primary_tramp_win_build: struct lit remains in %s\n" % name)
        sys.exit(1)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
print("struct-lit rewrite ok")
PY

# Nov 5 tip prefixes a non-export helper with the TU filename
# (calls_pthin_primary_call_match). Other TUs call the bare name, so
# phase1 ld reports U. Redefine back to the source name. Exports already
# carry #[no_mangle] and are left alone. PLATFORM: WINDOWS.
_unprefix_helpers() {
  local obj="$1" pfx="$2" s
  shift 2
  local nm_txt="${_workdir}/unprefix.nm"
  _tramp_nm_capture "$obj" "$nm_txt" || return 0
  for s in "$@"; do
    if grep -E " T [_]?${pfx}_${s}\$" "$nm_txt" >/dev/null; then
      pure_asm_objcopy_run objcopy --redefine-sym "${pfx}_${s}=${s}" "$obj" || true
    fi
  done
}

bi_one() {
  local src="$1" obj="$2" log
  echo "g05_primary_tramp_win_build: compile $(basename "$src")" >&2
  rm -f "$obj"
  log="${_workdir}/bi.log"
  if ! _tramp_compile "$src" "$obj" "$log"; then
    echo "g05_primary_tramp_win_build: bi failed $(basename "$src")" >&2
    tail -n 40 "$log" >&2 || true
    return 1
  fi
  # localize bi per-TU Lxml_* so ld -r can merge
  local sym nm_txt="${_workdir}/$(basename "$obj").nm"
  _tramp_nm_capture "$obj" "$nm_txt" || return 1
  while read -r _ _ sym; do
    case "$sym" in
      Lxml_*) pure_asm_objcopy_run objcopy -L "$sym" "$obj" || true ;;
    esac
  done < <(grep ' [Tt] Lxml_' "$nm_txt" || true)
  return 0
}

OBJS=()
for base in calls faces exp1 exp3 exp4 set_finish; do
  bi_one "${_parts_dir}/${base}.x" "${_parts_dir}/${base}.o"
  OBJS+=("${_parts_dir}/${base}.o")
done
_unprefix_helpers "${_parts_dir}/calls.o" calls \
  pthin_primary_call_parse_expr \
  pthin_primary_call_finish \
  pthin_primary_call_match \
  pthin_primary_call_lex_next \
  pthin_primary_call_type_ref \
  pthin_primary_call_skip_angle \
  pthin_primary_call_simd \
  pthin_primary_write_back
_unprefix_helpers "${_parts_dir}/faces.o" faces \
  pthin_primary_face_primary \
  pthin_primary_face_struct
_unprefix_helpers "${_parts_dir}/set_finish.o" set_finish \
  pthin_primary_set_finish_zeros
for f in "${_parts_dir}"/one_*.x; do
  bi_one "$f" "${f%.x}.o"
  OBJS+=("${f%.x}.o")
done
bi_one src/asm/pthin_expr_primary_tramp_win_stubs.x "${_parts_dir}/stubs.o"
OBJS+=("${_parts_dir}/stubs.o")

rm -f "$out"
# PLATFORM: WINDOWS — poll ld instead of wait. Keep the same plain ld -r
# argument list; do not add multidef flags the previous merge did not use.
ld -r -o "$out" "${OBJS[@]}" 2>/dev/null &
_tramp_ld_pid=$!
if ! pure_asm_win_child_gone "$_tramp_ld_pid" 60; then
  kill -TERM "$_tramp_ld_pid" 2>/dev/null || true
  sleep 1
  kill -KILL "$_tramp_ld_pid" 2>/dev/null || true
  echo "g05_primary_tramp_win_build: ld -r merge failed" >&2
  rm -f "$out"
  exit 1
fi
if [ ! -s "$out" ]; then
  echo "g05_primary_tramp_win_build: ld -r merge failed" >&2
  rm -f "$out"
  exit 1
fi
_merged_nm="${_workdir}/merged.nm"
if ! _tramp_nm_capture "$out" "$_merged_nm"; then
  echo "g05_primary_tramp_win_build: nm of merged object failed" >&2
  rm -f "$out"
  exit 1
fi

# Gate: required T symbols (same list as g05_primary_tramp_pure).
miss=0
for s in labi_pthin_expr_primary_slice_marker \
  parser_asm_append_type_inst_mangle_c \
  parser_asm_struct_lit_append_field_src_c \
  parser_asm_struct_lit_append_shorthand_src_c \
  parser_asm_struct_lit_parse_field_value_c \
  parser_asm_parse_anonymous_struct_lit_c \
  parser_asm_finish_struct_lit_from_type_ident_into_c \
  parser_parse_expr_ptr_into_c \
  parser_finish_struct_lit_ptr_into_c \
  parser_asm_lbrace_looks_like_block_ptr_c \
  parser_asm_empty_ident_braces_prefer_block_ptr_c \
  parser_asm_parse_struct_lit_fields_ptr_c \
  parser_asm_string_lit_decode_span_ptr_c \
  parser_asm_string_lit_append_byte_ptr_c \
  parser_parse_match_ptr_into_c \
  parser_parse_at_simd_builtin_ptr_into_c \
  parser_asm_parse_anonymous_struct_lit_ptr_c \
  parser_asm_parse_type_ref_ptr_into_c \
  parser_asm_skip_angle_count_ptr_into_c \
  parser_asm_ident_pre_dispatch_ptr_c \
  parser_asm_parse_primary_into_slice_c \
  pthin_expr_primary_tramp_w1539_anchor; do
  if ! grep -E " T [_]?${s}\$" "$_merged_nm" >/dev/null; then
    echo "g05_primary_tramp_win_build: missing T $s" >&2
    miss=1
  fi
done
# Anti-false-green: tramp faces must not remain U in the merged object.
u=0
for s in parser_asm_empty_ident_braces_prefer_block_ptr_c \
  parser_asm_string_lit_append_byte_ptr_c \
  parser_asm_struct_lit_append_field_src_c \
  parser_asm_struct_lit_append_shorthand_src_c \
  parser_asm_struct_lit_parse_field_value_c \
  parser_finish_struct_lit_ptr_into_c \
  parser_parse_expr_ptr_into_c \
  parser_asm_parse_anonymous_struct_lit_ptr_c \
  parser_asm_parse_struct_lit_fields_ptr_c \
  parser_asm_string_lit_decode_span_ptr_c \
  parser_asm_parse_primary_into_slice_c \
  parser_asm_lbrace_looks_like_block_ptr_c \
  parser_asm_ident_pre_dispatch_ptr_c \
  parser_asm_parse_type_ref_ptr_into_c \
  parser_parse_match_ptr_into_c \
  labi_pthin_expr_primary_slice_marker \
  pthin_expr_primary_tramp_w1539_anchor \
  pthin_primary_call_parse_expr \
  pthin_primary_call_finish \
  pthin_primary_call_match \
  pthin_primary_call_lex_next \
  pthin_primary_call_type_ref \
  pthin_primary_call_skip_angle \
  pthin_primary_call_simd \
  pthin_primary_write_back \
  pthin_primary_face_primary \
  pthin_primary_face_struct \
  pthin_primary_set_finish_zeros; do
  if grep -E " U [_]?${s}\$" "$_merged_nm" >/dev/null; then
    echo "g05_primary_tramp_win_build: U face $s (false-green hole)" >&2
    u=1
  fi
done
for s in pthin_primary_call_match pthin_primary_write_back \
  pthin_primary_face_primary pthin_primary_face_struct \
  pthin_primary_call_parse_expr pthin_primary_call_finish \
  pthin_primary_call_lex_next pthin_primary_call_simd \
  pthin_primary_call_type_ref pthin_primary_call_skip_angle \
  pthin_primary_set_finish_zeros; do
  if ! grep -E " T [_]?${s}\$" "$_merged_nm" >/dev/null; then
    echo "g05_primary_tramp_win_build: missing T helper $s" >&2
    miss=1
  fi
done
if [ "$miss" = 1 ] || [ "$u" = 1 ]; then
  rm -f "$out"
  exit 1
fi
echo "g05_ensure: P4 primary trampoline via $_xl split+stubs ld -r (Win bi; tip tramp DIG)" >&2
exit 0
