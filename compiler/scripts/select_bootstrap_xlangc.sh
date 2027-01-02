#!/usr/bin/env sh
# select_bootstrap_xlangc.sh — 按宿主 OS/CPU 选择可执行的 bootstrap_xlangc（G-06 多架构种子）
#
# 用法（compiler 目录）：
#   ./scripts/select_bootstrap_xlangc.sh          # 确保 ./bootstrap_xlangc 可执行
#   ./scripts/select_bootstrap_xlangc.sh --print    # 仅打印选用的种子路径
#
# 查找顺序：
#   1) 当前 ./bootstrap_xlangc 若可执行
#   2) ./seeds/bootstrap_xlangc.<os>.<arch>（如 linux.x86_64 / darwin.arm64）
#   3) 可执行的 ./xlang 或 ./xlang_asm（并复制为 bootstrap_xlangc）
#
# wave838: Makefile bootstrap_xlangc is FORCE + this script only (G.7 有则补全).
# Make always re-enters; body cheap-skips via can_run. create.sh is NOT a make
# prereq — select invokes bootstrap_xlangc_create.sh only when needed.
# PLATFORM: SHARED — host seed pick; NOT physical delete of compiler/Makefile.

set -e
cd "$(dirname "$0")/.."

PRINT_ONLY=0
if [ "${1:-}" = "--print" ]; then
  PRINT_ONLY=1
fi

maybe_codesign() {
  if [ "$(uname -s 2>/dev/null)" = "Darwin" ] && command -v codesign >/dev/null 2>&1; then
    codesign -s - --force "$1" >/dev/null 2>&1 || true
  fi
}

can_run() {
  [ -x "$1" ] || return 1
  if command -v file >/dev/null 2>&1; then
    ft="$(file -b "$1" 2>/dev/null || true)"
    case "$(uname -s)-$(uname -m 2>/dev/null)" in
      Darwin-arm64) echo "$ft" | grep -qi "arm64" || return 1 ;;
      Darwin-x86_64) echo "$ft" | grep -qi "x86_64" || return 1 ;;
      Linux-x86_64|Linux-amd64) echo "$ft" | grep -qi "x86-64" || return 1 ;;
      Linux-aarch64|Linux-arm64) echo "$ft" | grep -qi "aarch64\|ARM" || return 1 ;;
      FreeBSD-*) echo "$ft" | grep -qi "ELF.*x86-64\|ELF.*aarch64" || return 1 ;;
    esac
  fi
  # PLATFORM: WINDOWS — MinGW gcc / Win32 CreateFileA cannot open MSYS /tmp.
  # Honor TMPDIR (Windows min-gate pins C:/xlang_tmp); POSIX keeps /tmp.
  _can_run_dir="${TMPDIR:-/tmp}"
  tmp="${_can_run_dir}/xlang_can_run_$$.x"
  field="${_can_run_dir}/xlang_can_run_field_$$.x"
  store="${_can_run_dir}/xlang_can_run_store_$$.x"
  obj="${_can_run_dir}/xlang_can_run_$$.o"
  out="${_can_run_dir}/xlang_can_run_out_$$.c"
  # A cold seed must emit a real object. `-c` with no `-o` can exit 0
  # while codegen writes nothing, and that false green used to select a
  # seed that cannot rebuild the compiler. PLATFORM: SHARED.
  printf '%s\n' 'function main(): i32 { return 1; }' >"$tmp"
  # Struct field types must resolve. A seed that leaves the field as `?`
  # cannot compile lexer.x or any other module with a field read.
  printf '%s\n' \
    'struct CanRunField { line: i32 }' \
    'function main(): i32 {' \
    '  let s: CanRunField = 0;' \
    '  return s.line;' \
    '}' >"$field"
  # Assigning an enum field and a sibling integer field crashes a seed
  # whose assign path truncates the module pointer. A field read alone
  # does not hit that path. PLATFORM: SHARED.
  printf '%s\n' \
    'enum CanRunK { A, B }' \
    'struct CanRunS { kind: CanRunK; n: i32 }' \
    'function main(): i32 {' \
    '  let s: CanRunS = { kind: CanRunK.A, n: 1 };' \
    '  s.kind = CanRunK.B;' \
    '  s.n = 2;' \
    '  return s.n;' \
    '}' >"$store"
  _can_run_emit() {
    _src="$1"
    rm -f "$obj"
    if "$2" -c -o "$obj" "$_src" >/dev/null 2>&1 && [ -s "$obj" ]; then
      return 0
    fi
    rm -f "$obj"
    if "$2" -L .. -L . -L src -L src/lexer -L src/ast -c -o "$obj" "$_src" >/dev/null 2>&1 && [ -s "$obj" ]; then
      return 0
    fi
    return 1
  }
  if _can_run_emit "$tmp" "$1" && _can_run_emit "$field" "$1" && _can_run_emit "$store" "$1"; then
    rm -f "$tmp" "$field" "$store" "$obj" "$out" 2>/dev/null || true
    return 0
  fi
  rm -f "$tmp" "$field" "$store" "$obj" "$out" 2>/dev/null || true
  return 1
}

os="$(uname -s | tr '[:upper:]' '[:lower:]')"
arch="$(uname -m 2>/dev/null | tr '[:upper:]' '[:lower:]')"
case "$arch" in
  x86_64|amd64) arch="x86_64" ;;
  aarch64|arm64) arch="arm64" ;;
esac
case "$os" in
  darwin) os="darwin" ;;
  linux) os="linux" ;;
  freebsd) os="freebsd" ;;
  # PLATFORM: WINDOWS — Git Bash uname is MINGW64_NT-10.0-*; MSYS2 is MSYS_NT-*.
  windows_nt*|mingw*|msys*|cygwin*) os="windows" ;;
esac

seed_var="seeds/bootstrap_xlangc.${os}.${arch}"

pick=""
if [ -f "$seed_var" ]; then
  chmod +x "$seed_var" 2>/dev/null || true
  if can_run "$seed_var"; then
    cp -f "$seed_var" ./bootstrap_xlangc
    chmod +x ./bootstrap_xlangc
    maybe_codesign ./bootstrap_xlangc
    pick="./bootstrap_xlangc"
  fi
fi
if [ -z "$pick" ] && can_run ./bootstrap_xlangc; then
  pick="./bootstrap_xlangc"
fi
if [ -z "$pick" ] && can_run ./bootstrap_xlangc.exe; then
  pick="./bootstrap_xlangc.exe"
fi

if [ -z "$pick" ]; then
  if can_run ./xlang-c; then
    cp -f ./xlang-c ./bootstrap_xlangc
    chmod +x ./bootstrap_xlangc
    pick="./bootstrap_xlangc"
  elif can_run ./xlang-c.exe; then
    cp -f ./xlang-c.exe ./bootstrap_xlangc.exe
    chmod +x ./bootstrap_xlangc.exe
    pick="./bootstrap_xlangc.exe"
  elif can_run ./xlang-seed-phase1; then
    ./scripts/bootstrap_xlangc_create.sh ./xlang-seed-phase1
    pick="./bootstrap_xlangc"
  elif can_run ./xlang; then
    ./scripts/bootstrap_xlangc_create.sh ./xlang
    pick="./bootstrap_xlangc"
  elif can_run ./xlang.exe; then
    ./scripts/bootstrap_xlangc_create.sh ./xlang.exe
    pick="./bootstrap_xlangc"
  elif can_run ./xlang_asm; then
    ./scripts/bootstrap_xlangc_create.sh ./xlang_asm
    pick="./bootstrap_xlangc"
  elif can_run ./xlang_asm.exe; then
    ./scripts/bootstrap_xlangc_create.sh ./xlang_asm.exe
    pick="./bootstrap_xlangc"
  fi
fi

if [ -z "$pick" ] || ! can_run "$pick"; then
  echo "select_bootstrap_xlangc: no runnable seed (tried bootstrap_xlangc, $seed_var, xlang, xlang_asm)" >&2
  exit 1
fi

if [ "$PRINT_ONLY" -eq 1 ]; then
  echo "$pick"
  exit 0
fi

echo "select_bootstrap_xlangc: OK $pick (${os}.${arch})"
# G-06：xlang-c 须与宿主同架构（Docker Linux 勿沿用 macOS Mach-O xlang-c）。
# 【Why 根源治理 xlang-c 被覆盖】XLANG_SKIP_SUBSCRIPT_MAKE=1 时调用方（如 run-all.sh）
# 已用 XLANG_LEGACY_C_FRONTEND=1 构建真正 C 前端 xlang-c，此处 cp 会覆盖之，
# 导致 62+ 测试因用 bootstrap_xlangc 副本（.x pipeline）而非真正 C 前端而失败。
# 修复：XLANG_SKIP_SUBSCRIPT_MAKE=1 时跳过 cp，保留调用方构建的真正 C 前端。
if [ "$PRINT_ONLY" -eq 0 ] && [ -f ./bootstrap_xlangc ] && [ -z "${XLANG_SKIP_SUBSCRIPT_MAKE:-}" ]; then
  cp -f ./bootstrap_xlangc ./xlang-c
  chmod +x ./xlang-c 2>/dev/null || true
  maybe_codesign ./xlang-c
fi
