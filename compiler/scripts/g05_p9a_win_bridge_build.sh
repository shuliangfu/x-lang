#!/usr/bin/env bash
# g05_p9a_win_bridge_build.sh OUT.o
# tip_l4 Win DIG: build parser_asm_lex_step_bridge.
# 1) windows-cfg-only view of parser_asm_lex_step_bridge.x
# 2) drop wrap_buf and its 4096-byte ring (CG002 on that face / global)
# 3) compile nowrap + wrap stub (paths end in .o — -c keys off the suffix)
# 4) ld -r merge → OUT
# Compiler order: xlang_bi, then one tip (./xlang.exe after step2b,
# else xlang.pre_l4_aside). seeds/bootstrap_xlangc.windows.x86_64 emits
# ELF and is not a COFF producer; it stays last so a miss still prints.
# The Nov 5 aside typechecks the nowrap TU once wrap_buf, the 4096-byte
# ring, and the collapsed lexer_next_buf_into call are gone. A by-value
# ParserAsmLexLexer local stack-overflows that aside, so the four inplace
# skips copy 16 bytes with memcpy instead. The windows call uses
# parser_asm_lex_peel_win64 (pointer + length). This script
# assembles lex_next_buf_into_peel_win64.s (jmp lexer_next_buf_into) and ld -r
# merges it. The nowrap basename stays parser_asm_lex_step_bridge.x
# so no_mangle faces are not prefixed.
# cwd: compiler/. PLATFORM: WINDOWS.
set -euo pipefail
out="${1:-}"
if [ -z "$out" ]; then
  echo "g05_p9a_win_bridge_build: need <out.o>" >&2
  exit 2
fi
if [ ! -f src/asm/parser_asm_lex_step_bridge.x ]; then
  echo "g05_p9a_win_bridge_build: missing src/asm/parser_asm_lex_step_bridge.x" >&2
  exit 1
fi
if [ ! -f src/asm/parser_asm_lex_wrap_buf_win_stub.x ]; then
  echo "g05_p9a_win_bridge_build: missing wrap stub" >&2
  exit 1
fi
if [ ! -f src/asm/lex_next_buf_into_peel_win64.s ]; then
  echo "g05_p9a_win_bridge_build: missing win peel" >&2
  exit 1
fi
_cands=()
for c in ./xlang_bi.exe ./xlang_bi; do
  if [ -x "$c" ]; then _cands+=("$c"); fi
done
for c in ./xlang.exe ./xlang ./xlang.pre_l4_aside; do
  if [ -x "$c" ]; then _cands+=("$c"); break; fi
done
if [ -f seeds/bootstrap_xlangc.windows.x86_64 ]; then
  _cands+=("seeds/bootstrap_xlangc.windows.x86_64")
fi
if [ "${#_cands[@]}" -eq 0 ]; then
  echo "g05_p9a_win_bridge_build: no xlang_bi, tip aside, or windows seed" >&2
  exit 1
fi
# Try each compiler. The first non-empty object wins. PLATFORM: WINDOWS.
p9a_cc() {
  local src="$1" obj="$2" tag="$3" c
  rm -f "$obj"
  local rc=0
  for c in "${_cands[@]}"; do
    rc=0
    "$c" -backend asm -c "$src" -o "$obj" >"${_dir}/${tag}.err" 2>&1 || rc=$?
    if [ "$rc" -eq 0 ] && [ -s "$obj" ]; then
      echo "g05_p9a_win_bridge_build: $tag via $c" >&2
      return 0
    fi
    rm -f "$obj"
    echo "g05_p9a_win_bridge_build: $tag miss via $c rc=$rc" >&2
    if [ -s "${_dir}/${tag}.err" ]; then
      head -n 12 "${_dir}/${tag}.err" >&2 || true
    else
      echo "g05_p9a_win_bridge_build: $tag miss via $c (no stderr)" >&2
    fi
  done
  return 1
}
# MSYS mktemp rejects XXXXXX.ext. Basename of the compiled view must
# stay the raw bridge name. PLATFORM: WINDOWS.
_dir="$(mktemp -d "${TMPDIR:-/tmp}/p9a_win.XXXXXX")"
_winonly="${_dir}/winonly.x"
_nowrap="${_dir}/parser_asm_lex_step_bridge.x"
_oa="${_dir}/parser_asm_lex_step_bridge.o"
_ob="${_dir}/parser_asm_lex_wrap_buf_win_stub.o"
_op="${_dir}/lex_next_buf_into_peel_win64.o"
cleanup() { rm -rf "$_dir"; }
trap cleanup EXIT

python3 - "$_winonly" <<'PY'
import re, sys
src = open("src/asm/parser_asm_lex_step_bridge.x", encoding="utf-8").read().splitlines(True)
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
open(sys.argv[1], "w", encoding="utf-8").write("".join(out))
PY

python3 - "$_winonly" "$_nowrap" <<'PY'
import re, sys
lines = open(sys.argv[1], encoding="utf-8").read().splitlines(True)
# drop wrap_buf function (+ doc / no_mangle)
ranges = []
i = 0
while i < len(lines):
    if re.match(r'^(export\s+)?function\s+', lines[i]):
        j = i
        while j < len(lines) and j < i + 5:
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
                        name = re.search(r"function\s+(\w+)", lines[i]).group(1)
                        ranges.append((s, k, name))
                        i = k - 1
                        break
                break
            if ";" in lines[j]:
                break
            j += 1
    i += 1
wrap = [r for r in ranges if r[2] == "parser_asm_lex_wrap_buf_c"]
# The 4096-byte wrap ring is only used by wrap_buf. The Nov 5 aside
# aborts when a function indexes that global. The stub does not use it.
# PLATFORM: WINDOWS.
drop_lets = (
    "let g_lex_wrap_bytes: u8[4096] = [];\n",
    "let g_lex_wrap_i: i32[1] = [0];\n",
)
out = []
i = 0
while i < len(lines):
    if wrap and i == wrap[0][0]:
        i = wrap[0][1]
        continue
    if lines[i] in drop_lets:
        i += 1
        continue
    out.append(lines[i])
    i += 1
open(sys.argv[2], "w", encoding="utf-8").write("".join(out))
PY

# The shared inplace skips copy a Lexer by value. The Nov 5 aside
# stack-overflows on that local (0xC00000FD). memcpy of 16 bytes keeps
# the input distinct from the out pointer. Darwin/Linux still compile
# the by-value source. PLATFORM: WINDOWS.
python3 - "$_nowrap" <<'PY'
import sys
path = sys.argv[1]
text = open(path, encoding="utf-8").read()
old = "    let cur: ParserAsmLexLexer = *p;\n"
new = (
    "    let raw: u8[16] = [];\n"
    "    memcpy(&raw[0], lex_inout, 16);\n"
    "    let cur: *ParserAsmLexLexer = &raw[0] as *ParserAsmLexLexer;\n"
)
found = text.count(old)
if found != 4:
    sys.stderr.write(
        "g05_p9a_win_bridge_build: expected 4 by-value lexer copies, found %d\n"
        % found
    )
    sys.exit(1)
text = text.replace(old, new).replace("(p, &cur, source)", "(p, cur, source)")
if text.count("(p, cur, source)") != 4:
    sys.stderr.write("g05_p9a_win_bridge_build: pointer call rewrite missed\n")
    sys.exit(1)
open(path, "w", encoding="utf-8").write(text)
PY

rm -f "$_oa" "$_ob" "$out"
if ! p9a_cc "$_nowrap" "$_oa" nowrap; then
  echo "g05_p9a_win_bridge_build: nowrap failed" >&2
  exit 1
fi
if ! p9a_cc src/asm/parser_asm_lex_wrap_buf_win_stub.x "$_ob" stub; then
  echo "g05_p9a_win_bridge_build: wrap stub failed" >&2
  exit 1
fi
# Peel is assembly so the aside never rewrites the jmp target.
# PLATFORM: WINDOWS x86_64.
if ! as -o "$_op" src/asm/lex_next_buf_into_peel_win64.s >"${_dir}/peel.err" 2>&1; then
  echo "g05_p9a_win_bridge_build: peel assemble failed" >&2
  head -n 20 "${_dir}/peel.err" >&2 || true
  exit 1
fi
if ! ld -r -o "$out" "$_oa" "$_ob" "$_op" >"${_dir}/ld.err" 2>&1 || [ ! -s "$out" ]; then
  echo "g05_p9a_win_bridge_build: ld -r merge failed" >&2
  head -n 20 "${_dir}/ld.err" >&2 || true
  rm -f "$out"
  exit 1
fi
echo "g05_ensure: P9a bridge nowrap+wrap_stub+peel ld -r (Win; tip P9a DIG)" >&2
exit 0
