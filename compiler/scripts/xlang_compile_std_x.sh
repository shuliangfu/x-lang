#!/bin/sh
# xlang_compile_std_x.sh — compile std/*.x → .o (Makefile std-objs + shell-primary)
#
# PLATFORM: SHARED — host product path for pure .x std leaves (asm prefer, C fallback).
# Authority for host pick + -E/cc / -backend asm + per-leaf mode table.
# Makefile must only thin-call this script (wave811 body; wave825 catalog ensure;
# wave827 FORCE dep-thin; wave895 list→mk multi-target).
#
# Usage (cwd = compiler/):
#   xlang_compile_std_x.sh ensure <out.o>                             # wave825 catalog
#   xlang_compile_std_x.sh auto <out.o>                               # alias of ensure
#   xlang_compile_std_x.sh list                                       # catalog keys
#   xlang_compile_std_x.sh --check                                    # catalog + thin greps
#   xlang_compile_std_x.sh <xlang-bin|auto|auto-soft|auto-merge|auto-soft-merge> <x-path> <out.o>
#
# Modes (catalog or explicit):
#   auto              hard-fail if no host; pick xlang_asm → xlang → xlang-c
#   auto-soft         same pick; exit 0 if no host (F-ZC soft leaves)
#   auto-merge        compile to ${out%.o}_main.o then mv → out.o (hard)
#   auto-soft-merge   same single-TU rename; exit 0 if no host (socketio)
#   <path-to-bin>     use explicit driver
#
# wave811 (G.7 有则补全): host pick + soft/hard + socketio merge body here;
#   Makefile lost multi-line if-ladder (thin-call auto|auto-soft|auto-soft-merge).
# wave825 (G.7 有则补全): product mode|x_path table lives here; Makefile thin-call
#   `ensure $@` only. NOT physical delete —
#   thin edges + formal_mod + B2 ensure + mk lists still form std_core_product_make_graph.
# wave827 (G.7 有则补全): FORCE dep-thin — Makefile prereqs are FORCE + script only;
#   shell owns catalog source mtime (skip up-to-date). NOT physical delete; thin edges
#   + formal_mod FORCE + B2 try-heat + mk lists still form std_core_product_make_graph residual.
# wave895 (G.7 有则补全): make-graph inventory → mk/std_x_product_objs.mk;
#   Makefile multi-target $(STD_X_PRODUCT_OBJS) FORCE thin ensure only.
#   NOT physical delete; residual thin edges + B2 try-heat + other mk lists hybrid.
#
# auto: prefer xlang_asm → xlang → xlang-c (lib modules need asm .o; do not prefer xlang-c
# unless XLANG_COMPILE_STD_USE_C=1).
set -e
_SOC_INC="$(CDPATH= cd "$(dirname "$0")" && pwd)/std_o_compiler_freshness.inc.sh"
. "$_SOC_INC"

# ---------------------------------------------------------------------------
# wave825: std_x shell-primary catalog (G.7 有则补全; not physical delete)
# Spec: mode|x_path
#   mode = auto | auto-soft | auto-soft-merge | auto-merge
#   x_path = ../std/.../*.x from compiler/ cwd
# Keys accept: ../std/.../x.o | std/.../x.o | *std/.../x.o
# Honesty COUNT = 7 (trace.o moved onto the formal asm leaf; was 8 after schema).
# ---------------------------------------------------------------------------

std_x_key_for_out() {
  _o="$1"
  case "$_o" in
    ../std/async/scheduler.o|std/async/scheduler.o|*std/async/scheduler.o) printf '%s' "std/async/scheduler.o" ;;
    ../std/security/security.o|std/security/security.o|*std/security/security.o) printf '%s' "std/security/security.o" ;;
    ../std/config/config.o|std/config/config.o|*std/config/config.o) printf '%s' "std/config/config.o" ;;
    ../std/regex/regex.o|std/regex/regex.o|*std/regex/regex.o) printf '%s' "std/regex/regex.o" ;;
    ../std/unicode/unicode.o|std/unicode/unicode.o|*std/unicode/unicode.o) printf '%s' "std/unicode/unicode.o" ;;
    ../std/socketio/socketio.o|std/socketio/socketio.o|*std/socketio/socketio.o) printf '%s' "std/socketio/socketio.o" ;;
    ../std/simd/simd.o|std/simd/simd.o|*std/simd/simd.o) printf '%s' "std/simd/simd.o" ;;
    *) printf '%s' "" ;;
  esac
}

# Authority: mode|x_path (match historic Makefile wave811 recipe args).
std_x_spec_for_key() {
  case "$1" in
    std/async/scheduler.o) printf '%s' "auto-soft|../std/async/scheduler.x" ;;
    std/security/security.o) printf '%s' "auto-soft|../std/security/security.x" ;;
    std/config/config.o) printf '%s' "auto-soft|../std/config/config.x" ;;
    std/regex/regex.o) printf '%s' "auto-soft|../std/regex/regex.x" ;;
    std/unicode/unicode.o) printf '%s' "auto-soft|../std/unicode/unicode.x" ;;
    std/socketio/socketio.o) printf '%s' "auto-soft-merge|../std/socketio/socketio.x" ;;
    std/simd/simd.o) printf '%s' "auto-soft|../std/simd/simd.x" ;;
    *) printf '%s' "" ;;
  esac
}

std_x_all_keys() {
  printf '%s\n' \
    std/async/scheduler.o \
    std/security/security.o \
    std/config/config.o \
    std/regex/regex.o \
    std/unicode/unicode.o \
    std/socketio/socketio.o \
    std/simd/simd.o
}

std_x_out_for_key() {
  printf '../%s' "$1"
}

std_x_list() {
  std_x_all_keys | while IFS= read -r _k; do
    _sp="$(std_x_spec_for_key "$_k")"
    printf '%s  %s\n' "$_k" "$_sp"
  done
}

std_x_check() {
  _bad=0
  _n=0
  _here="$(CDPATH= cd -- "$(dirname "$0")" && pwd)"
  # Catalog x_path tokens are relative to compiler/ (e.g. ../std/cli/cli.x).
  # Resolve against compiler/ so --check works from repo root or compiler/.
  _comp="$(CDPATH= cd -- "$_here/.." && pwd)"
  _mk="$_comp/Makefile"
  [ -f "$_mk" ] || _mk="$_here/Makefile"
  while IFS= read -r _k; do
    _n=$((_n + 1))
    _sp="$(std_x_spec_for_key "$_k")"
    if [ -z "$_sp" ]; then
      echo "std_x --check: empty spec for $_k" >&2
      _bad=1
      continue
    fi
    _mode="${_sp%%|*}"
    _xsrc="${_sp#*|}"
    case "$_mode" in
      auto|auto-soft|auto-soft-merge|auto-merge) ;;
      *)
        echo "std_x --check: bad mode '$_mode' for $_k" >&2
        _bad=1
        ;;
    esac
    # PLATFORM: SHARED — sources live at repo std/; compiler/ cwd uses ../std/...
    if [ ! -f "$_comp/$_xsrc" ] && [ ! -f "$_xsrc" ]; then
      echo "std_x --check: missing source $_xsrc for $_k" >&2
      _bad=1
    fi
    _tgt="$(std_x_out_for_key "$_k")"
    # Makefile thin-call: ensure|auto only (wave825); FORCE dep-thin (wave827).
    # wave895: multi-target $(STD_X_PRODUCT_OBJS) + mk list (no per-leaf target line).
    # Accept A) legacy per-leaf `^OUT:` FORCE+ensure, or B) OUT in mk list + multi-target rule.
    if [ -f "$_mk" ]; then
      _sx_mk="$_comp/mk/std_x_product_objs.mk"
      [ -f "$_sx_mk" ] || _sx_mk="$_here/mk/std_x_product_objs.mk"
      _ok_leaf=0
      if awk -v tgt="$_tgt" '
        $0 ~ ("^" tgt ":") {
          line=$0
          # wave827: FORCE required (dep-thin); ban dual catalog .x on prereq line.
          if (line !~ /FORCE/) { exit 1 }
          if (line ~ /\.x([[:space:]]|$)/) { exit 1 }
          hit=1; next
        }
        hit && /^[^#[:space:]]/ { exit 1 }
        hit && /xlang_compile_std_x\.sh/ {
          if ($0 ~ /ensure|[[:space:]]auto[[:space:]]+\$@/) { found=1; exit 0 }
        }
        END { exit found ? 0 : 1 }
      ' "$_mk" 2>/dev/null; then
        _ok_leaf=1
      elif [ -f "$_sx_mk" ] \
        && grep -qF "$_tgt" "$_sx_mk" \
        && grep -qE '\$\(STD_X_PRODUCT_OBJS\):[[:space:]]*FORCE' "$_mk" \
        && awk '
          /\$\(STD_X_PRODUCT_OBJS\):/ { hit=1; next }
          hit && /^[^#[:space:]\t]/ { exit 1 }
          hit && /xlang_compile_std_x\.sh/ && /ensure|auto/ { found=1; exit 0 }
          END { exit found ? 0 : 1 }
        ' "$_mk"; then
        _ok_leaf=1
      fi
      if [ "$_ok_leaf" -ne 1 ]; then
        echo "std_x --check: Makefile/mk $_tgt must FORCE + ensure|auto (wave827/wave895)" >&2
        _bad=1
      fi
    fi
  done <<'KEYS'
std/async/scheduler.o
std/security/security.o
std/config/config.o
std/regex/regex.o
std/unicode/unicode.o
std/socketio/socketio.o
std/simd/simd.o
KEYS
  if [ "$_n" -ne 7 ]; then
    echo "std_x --check: expected 7 keys, counted $_n" >&2
    _bad=1
  fi
  if [ "$_bad" -ne 0 ]; then
    echo "std_x --check: FAIL" >&2
    return 1
  fi
  echo "std_x --check: OK (7 leaves; catalog + mk list + multi-target FORCE+ensure wave895; not physical delete)"
  return 0
}

# Compile body (wave811). Args: mode_or_bin x_path out_o
# PLATFORM: SHARED — soft vs hard is product leaf policy (F-ZC), not OS branch.
std_x_compile_one() {
  xlang_bin="$1"
  x_path="$2"
  out_o="$3"
  if [ -z "$xlang_bin" ] || [ -z "$x_path" ] || [ -z "$out_o" ]; then
    echo "usage: xlang_compile_std_x.sh <xlang|auto|auto-soft|auto-merge|auto-soft-merge> <file.x> <out.o>" >&2
    return 1
  fi

  _soft=0
  _merge=0
  case "$xlang_bin" in
    auto-soft-merge)
      _soft=1
      _merge=1
      xlang_bin=auto
      ;;
    auto-merge)
      _merge=1
      xlang_bin=auto
      ;;
    auto-soft)
      _soft=1
      xlang_bin=auto
      ;;
  esac

  # Final OUT for merge mode; compile may target *_main.o first.
  _final_out="$out_o"
  if [ "$_merge" = "1" ]; then
    case "$out_o" in
      *.o) _main_o="${out_o%.o}_main.o" ;;
      *)
        echo "xlang_compile_std_x.sh: merge mode needs .o out, got $out_o" >&2
        return 1
        ;;
    esac
    out_o="$_main_o"
  fi

  # Makefile runs under compiler/; entry paths must be ../std/... for -L ..
  case "$x_path" in
    std/*) x_path="../$x_path" ;;
  esac
  # PLATFORM: SHARED — pure-asm leaves use the auto host ladder.
  # On this tree ./xlang matches xlang-c and is not the asm product.
  # Scalar lets and std/net/alpn.x fail there (P001 / CG002). xlang_asm
  # is the product asm compiler. XLANG_COMPILE_STD_USE_C still forces xlang-c.
  if [ -n "${XLANG_COMPILE_STD_USE_C:-}" ] && [ -x ./xlang-c ]; then
    _pure=./xlang-c
  elif [ -x ./xlang_asm ]; then
    _pure=./xlang_asm
  elif [ -x ./xlang ]; then
    _pure=./xlang
  else
    _pure=
  fi
  # PLATFORM: MACOS|DARWIN|LINUX — std.net.alpn is one asm leaf.
  # -lib-name "" keeps net_tls_alpn_h2_http1_wire_c. mod.x and the
  # http glue call that bare name. A miss stops here so this file
  # never execs cc. Windows keeps the C path below.
  case "$x_path" in
    ../std/net/alpn.x|std/net/alpn.x)
      _alpn_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_alpn_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _alpn_log="$(mktemp "${TMPDIR:-/tmp}/std_alpn_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_alpn_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_alpn_h2_http1_wire_c$'; then
            rm -f "$_alpn_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_alpn_log" >&2
          rm -f "$_alpn_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/tls_stub.x|std/net/tls_stub.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.tls_stub is one asm leaf.
      # -lib-name "" keeps net_tls_*_c. The import alias calls those
      # bare names. This object has no undefined symbols. A miss stops
      # here so this file never execs cc. Windows keeps the C path below.
      _tls_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_tls_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _tls_log="$(mktemp "${TMPDIR:-/tmp}/std_tls_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_tls_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_is_available_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_connect_client_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_last_error_c$'; then
            rm -f "$_tls_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_tls_log" >&2
          rm -f "$_tls_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/workers.x|std/net/workers.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.workers is one asm leaf.
      # -lib-name "" keeps net_run_accept_workers_c, net_worker_arg_fill_c,
      # and net_worker_arg_slot_ptr_c. Undefined symbols are thread_create_c,
      # thread_join_c, and xlang_net_worker_accept_entry_ptr_c.
      # A miss stops here so this file never execs cc.
      # Windows keeps the C path below.
      _nw_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_nw_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _nw_log="$(mktemp "${TMPDIR:-/tmp}/std_nw_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_nw_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_run_accept_workers_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_worker_arg_fill_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_worker_arg_slot_ptr_c$'; then
            rm -f "$_nw_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_nw_log" >&2
          rm -f "$_nw_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/tcp_pool.x|std/net/tcp_pool.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.tcp_pool is one asm leaf.
      # -lib-name "" keeps net_tcp_pool_create_c, net_tcp_pool_smoke_c,
      # and net_tcp_pool_destroy_c. Undefined symbols are calloc, free,
      # net_close_socket_c, and net_tcp_connect_blocking_c.
      # A miss stops here so this file never execs cc.
      # Windows keeps the C path below.
      _pool_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_pool_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _pool_log="$(mktemp "${TMPDIR:-/tmp}/std_pool_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_pool_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tcp_pool_create_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tcp_pool_smoke_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tcp_pool_destroy_c$'; then
            rm -f "$_pool_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_pool_log" >&2
          rm -f "$_pool_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/udp_batch.x|std/net/udp_batch.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.udp_batch is one asm leaf.
      # -lib-name "" keeps net_udp_recv_many_c and net_udp_send_many_c.
      # Undefined symbols are net_udp_recv_from_c and net_udp_send_to_c.
      # A miss stops here so this file never execs cc.
      # Windows keeps the C path below.
      _ub_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_ub_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _ub_log="$(mktemp "${TMPDIR:-/tmp}/std_ub_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_ub_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_udp_recv_many_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_udp_send_many_c$'; then
            rm -f "$_ub_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_ub_log" >&2
          rm -f "$_ub_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/addr.x|std/net/addr.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.addr is one asm leaf.
      # -lib-name "" keeps net_sockaddr_in_pack_addr_port_c,
      # net_tcp_local_addr_c, and net_tcp_peer_addr_c.
      # Undefined symbols are getsockname, getpeername, ntohl, and ntohs.
      # A miss stops here so this file never execs cc.
      # Windows keeps the C path below.
      _addr_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_addr_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _addr_log="$(mktemp "${TMPDIR:-/tmp}/std_addr_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_addr_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_sockaddr_in_buf_ptr_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_sockaddr_in_pack_addr_port_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tcp_local_addr_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tcp_peer_addr_c$'; then
            rm -f "$_addr_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_addr_log" >&2
          rm -f "$_addr_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/io_batch.x|std/net/io_batch.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.io_batch is one asm leaf.
      # -lib-name "" keeps net_stream_write_batch_c, net_stream_read_batch_c,
      # and net_stream_read_batch_provided_c.
      # Undefined symbols are io_write_batch, io_read_batch, and
      # io_read_batch_provided. A miss stops here so this file never execs cc.
      # Windows keeps the C path below.
      _iob_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_iob_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _iob_log="$(mktemp "${TMPDIR:-/tmp}/std_iob_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_iob_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_stream_write_batch_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_stream_read_batch_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_stream_read_batch_provided_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?io_write_batch_w$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?io_read_batch_w$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?io_read_batch_provided_w$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?io_batch_module_anchor$'; then
            rm -f "$_iob_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_iob_log" >&2
          rm -f "$_iob_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/dns.x|std/net/dns.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.dns is one asm leaf.
      # -lib-name "" keeps net_resolve_ipv4_c, net_map_gai_error_c,
      # and net_dns_zero_hints_buf_c. Undefined symbols are the existing
      # DNS cap entry points. A miss stops here so this file never
      # execs cc. Windows keeps the C path below.
      _dns_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_dns_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _dns_log="$(mktemp "${TMPDIR:-/tmp}/std_dns_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_dns_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_dns_ai_addconfig_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_dns_fill_hints_inet_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_dns_maybe_wsa_fail_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_dns_zero_hints_buf_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_map_gai_error_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_resolve_ipv4_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_resolve_ipv4_ex_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_resolve_ipv6_ex_c$'; then
            rm -f "$_dns_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_dns_log" >&2
          rm -f "$_dns_log"
          return 1
          ;;
      esac
      ;;

    ../std/net/sock.x|std/net/sock.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.sock (记231).
      # Tip Apple variadic spill makes Darwin ioctl(FIONBIO)/fcntl 3rd-on-stack
      # match C. -lib-name "" keeps set_blocking / close.
      # net_fionbio_c is an undef. The one definition is std/net/tcp.x.
      # A miss stops here so this file never execs cc. Windows keeps C path.
      _sock_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_sock_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _sock_log="$(mktemp "${TMPDIR:-/tmp}/std_sock_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_sock_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' U _?net_fionbio_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_sock_set_blocking_fd_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_set_blocking_c$'; then
            rm -f "$_sock_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_sock_log" >&2
          rm -f "$_sock_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/udp.x|std/net/udp.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.udp (记231 Apple va + ioctl).
      # -lib-name "" keeps set_nonblock / errno_ptr.
      # fionbio is an undef; std/net/tcp.x defines it. Miss → no cc.
      _udp_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_udp_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _udp_log="$(mktemp "${TMPDIR:-/tmp}/std_udp_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_udp_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' U _?net_fionbio_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_udp_set_nonblock_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_udp_errno_ptr_c$'; then
            rm -f "$_udp_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_udp_log" >&2
          rm -f "$_udp_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/tcp.x|std/net/tcp.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.tcp (记231 Apple va + ioctl).
      # -lib-name "" keeps set_nonblock / connect / errno_ptr / fionbio.
      # This file is the single T for net_fionbio_c. Miss → no cc.
      _tcp_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_tcp_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _tcp_log="$(mktemp "${TMPDIR:-/tmp}/std_tcp_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_tcp_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_fionbio_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tcp_set_nonblock_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tcp_errno_ptr_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tcp_connect_c$'; then
            rm -f "$_tcp_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_tcp_log" >&2
          rm -f "$_tcp_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/ipv6.x|std/net/ipv6.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.ipv6 (记231 Apple va + ioctl).
      # macos-first cfg consts (记230 tip inactive-cfg P012).
      # fionbio is an undef; std/net/tcp.x defines it. Miss → no cc.
      _ipv6_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_ipv6_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _ipv6_log="$(mktemp "${TMPDIR:-/tmp}/std_ipv6_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_ipv6_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' U _?net_fionbio_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_ipv6_set_nonblock_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_ipv6_errno_ptr_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tcp_connect_ipv6_c$'; then
            rm -f "$_ipv6_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_ipv6_log" >&2
          rm -f "$_ipv6_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/ws_codec.x|std/net/ws_codec.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.ws_codec (记233).
      # No -lib-name "": import face is std_net_ws_codec_net_ws_* (ws_io U).
      # Tip asm green; soft default could still fall to -E+cc. Fail-closed.
      # Windows keeps the C path below.
      _wsc_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_wsc_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _wsc_log="$(mktemp "${TMPDIR:-/tmp}/std_wsc_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -o "$out_o" "$x_path" \
              >"$_wsc_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_ws_codec_net_ws_generate_key_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_ws_codec_net_ws_parse_url_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_ws_codec_net_ws_encode_text_frame_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_ws_codec_net_ws_parse_url_smoke_c$'; then
            rm -f "$_wsc_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_wsc_log" >&2
          rm -f "$_wsc_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/ws_io.x|std/net/ws_io.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.ws_io (记233).
      # No -lib-name "": import face std_net_ws_io_net_ws_*; U → ws_codec prefix.
      # Fail-closed so this file never execs cc. Windows keeps C path.
      _wsi_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_wsi_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _wsi_log="$(mktemp "${TMPDIR:-/tmp}/std_wsi_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -o "$out_o" "$x_path" \
              >"$_wsi_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_ws_io_net_ws_connect_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_ws_io_net_ws_write_text_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_ws_io_net_ws_read_frame_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_ws_io_net_ws_client_handshake_smoke_c$'; then
            rm -f "$_wsi_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_wsi_log" >&2
          rm -f "$_wsi_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/tls_openssl.x|std/net/tls_openssl.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.tls_openssl (记236).
      # Overlay face: -lib-name "" → bare net_tls_*_c (same as tls_stub).
      # Tip asm green; soft default could still fall to -E+cc. Fail-closed.
      # Windows keeps the C path below.
      _tlo_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_tlo_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _tlo_log="$(mktemp "${TMPDIR:-/tmp}/std_tlo_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_tlo_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_is_available_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_backend_name_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_openssl_smoke_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_close_c$'; then
            rm -f "$_tlo_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_tlo_log" >&2
          rm -f "$_tlo_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/tls_mbedtls.x|std/net/tls_mbedtls.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.tls_mbedtls (记236).
      # Overlay face: -lib-name "" → bare net_tls_*_c (same as tls_stub/openssl).
      # Tip asm green; soft default could still fall to -E+cc. Fail-closed.
      # Windows keeps the C path below. BIO merge stays in archaeology/ensure.
      _tlm_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_tlm_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _tlm_log="$(mktemp "${TMPDIR:-/tmp}/std_tlm_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_tlm_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_is_available_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_backend_name_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_mbedtls_smoke_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?net_tls_close_c$'; then
            rm -f "$_tlm_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_tlm_log" >&2
          rm -f "$_tlm_log"
          return 1
          ;;
      esac
      ;;
    ../std/net/freestanding_linux.x|std/net/freestanding_linux.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.net.freestanding_linux (记237).
      # No -lib-name "": import face std_net_freestanding_linux_freestanding_*.
      # Tip asm green; soft default could still fall to -E+cc. Fail-closed.
      # Windows keeps the C path below.
      _nfl_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_nfl_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _nfl_log="$(mktemp "${TMPDIR:-/tmp}/std_nfl_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -o "$out_o" "$x_path" \
              >"$_nfl_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_freestanding_linux_freestanding_net_available$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_freestanding_linux_freestanding_socket_tcp$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_freestanding_linux_freestanding_connect$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_net_freestanding_linux_freestanding_net_module_anchor$'; then
            rm -f "$_nfl_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_nfl_log" >&2
          rm -f "$_nfl_log"
          return 1
          ;;
      esac
      ;;
    ../std/fs/posix.x|std/fs/posix.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.fs.posix (记238).
      # No -lib-name "": import face std_fs_posix_fs_* (fs formal same).
      # Tip asm green; soft default could still fall to -E+cc. Fail-closed.
      # Product fs.o via xlang_compile_std_fs_formal already fail-closed;
      # this arm covers direct std_x auto compiles. Windows keeps C.
      _fsp_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_fsp_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _fsp_log="$(mktemp "${TMPDIR:-/tmp}/std_fsp_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -o "$out_o" "$x_path" \
              >"$_fsp_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_fs_posix_fs_open_read_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_fs_posix_fs_posix_read_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_fs_posix_fs_posix_write_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_fs_posix_fs_last_error_c$' \
            && ! nm "$out_o" 2>/dev/null | grep -qE ' U _?xlang_fs_unlink$' \
            && ! nm "$out_o" 2>/dev/null | grep -qE ' U _?xlang_sys_pread$'; then
            rm -f "$_fsp_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_fsp_log" >&2
          rm -f "$_fsp_log"
          return 1
          ;;
      esac
      ;;
    ../std/fs/freestanding_linux.x|std/fs/freestanding_linux.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.fs.freestanding_linux (记238).
      # No -lib-name "": import face std_fs_freestanding_linux_freestanding_*.
      # Tip asm green; soft default could still fall to -E+cc. Fail-closed.
      # Windows keeps C path.
      _fff_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_fff_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _fff_log="$(mktemp "${TMPDIR:-/tmp}/std_fff_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -o "$out_o" "$x_path" \
              >"$_fff_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_fs_freestanding_linux_freestanding_fs_available$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_fs_freestanding_linux_freestanding_fs_module_anchor$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?std_fs_freestanding_linux_freestanding_open_read$'; then
            rm -f "$_fff_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_fff_log" >&2
          rm -f "$_fff_log"
          return 1
          ;;
      esac
      ;;
    ../std/string/string.x|std/string/string.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.string string.x (记239).
      # -lib-name "" → bare xlang_string_*_c (product face; runtime_string_fast
      # twin). Tip asm green; soft default could still fall to -E+cc.
      # Product string.o via xlang_compile_std_string_o already pure-asm.
      # Fail-closed; Windows keeps C.
      _ssx_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_ssx_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _ssx_log="$(mktemp "${TMPDIR:-/tmp}/std_ssx_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_ssx_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?xlang_string_copy_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?xlang_string_memcmp_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?xlang_string_memchr_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?xlang_string_memmem_c$'; then
            rm -f "$_ssx_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_ssx_log" >&2
          rm -f "$_ssx_log"
          return 1
          ;;
      esac
      ;;
    ../std/regex/regex.x|std/regex/regex.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.regex regex.x (记229).
      # Tip enc_sub_rax_rbx is now 64-bit (arm64 SUB X / x86 REX.W); prior W
      # residual truncated Darwin ptr-int so [0-9] on x5y smoke returned 6.
      # -lib-name "" keeps regex_min_smoke_c / regex_match_c / regex_compile_c.
      # A miss stops here so this file never execs cc. Windows keeps C path.
      _rx_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_rx_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _rx_log="$(mktemp "${TMPDIR:-/tmp}/std_rx_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_rx_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?regex_min_smoke_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?regex_match_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?regex_compile_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?regex_min_class_hit$'; then
            rm -f "$_rx_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_rx_log" >&2
          rm -f "$_rx_log"
          return 1
          ;;
      esac
      ;;
    ../std/simd/simd.x|std/simd/simd.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.simd simd.x is one asm leaf.
      # -lib-name "" keeps simd_recommend_path_c, simd_hw_available_c,
      # and simd_str_eq. Undefined symbol is getenv.
      # The formal C face stays on cc. A miss stops here so this file
      # never execs cc. Windows keeps the C path below.
      _simd_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_simd_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _simd_log="$(mktemp "${TMPDIR:-/tmp}/std_simd_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_simd_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?simd_str_eq$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?simd_recommend_path_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?simd_hw_available_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?simd_env_force_scalar$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?simd_env_force_hw$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?simd_f_zero_c_marker_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?simd_autovec_smoke_c$'; then
            rm -f "$_simd_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_simd_log" >&2
          rm -f "$_simd_log"
          return 1
          ;;
      esac
      ;;
    ../std/socketio/socketio.x|std/socketio/socketio.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.socketio is one asm leaf.
      # -lib-name "" keeps sio_append_bytes, sio_append_u32_dec, and
      # sio_eio_version_c. Undefined symbols are memcpy, memcmp, memset,
      # strlen, and the http/ws callees. Catalog ensure compiles to
      # *_main.o first; this return renames that object. A miss stops
      # here so this file never execs cc. Windows keeps the C path below.
      _sio_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_sio_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _sio_log="$(mktemp "${TMPDIR:-/tmp}/std_sio_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_sio_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?sio_eio_version_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?sio_transport_polling_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?sio_transport_websocket_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?sio_append_bytes$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?sio_append_u32_dec$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?sio_reconnect_delay_ms_c$'; then
            rm -f "$_sio_log"
            if [ "${_merge:-0}" = "1" ] && [ "$out_o" != "$_final_out" ]; then
              mv -f "$out_o" "$_final_out" || return 1
              out_o="$_final_out"
            fi
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_sio_log" >&2
          rm -f "$_sio_log"
          return 1
          ;;
      esac
      ;;
    ../std/async/scheduler.x|std/async/scheduler.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.async.scheduler is one marker.
      # The C emit below is what execs cc. -lib-name "" keeps
      # scheduler_f_async_scheduler_v1_marker_c. Without it the path
      # prefix doubles the export. A miss stops here so this file never
      # execs cc. Windows keeps the C path below.
      _sch_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_sch_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _sch_log="$(mktemp "${TMPDIR:-/tmp}/std_sch_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_sch_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?scheduler_f_async_scheduler_v1_marker_c$'; then
            rm -f "$_sch_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_sch_log" >&2
          rm -f "$_sch_log"
          return 1
          ;;
      esac
      ;;
    ../std/security/security.x|std/security/security.x)
      # PLATFORM: MACOS|DARWIN|LINUX — std.security.security.x is the bare impl.
      # The C emit below is what execs cc. -lib-name "" keeps security_*_c
      # and sec_hkdf_*. Without it the path prefix doubles the export.
      # A miss stops here so this file never execs cc. The formal script
      # also early-outs mod.x. Windows keeps the C path.
      _sec_os="$(uname -s 2>/dev/null || echo Unknown)"
      case "$_sec_os" in
        Darwin|Linux)
          if [ ! -x "$_pure" ]; then
            echo "xlang_compile_std_x.sh: pure-asm needs xlang_asm or xlang for $x_path" >&2
            return 1
          fi
          _sec_log="$(mktemp "${TMPDIR:-/tmp}/std_sec_asm.XXXXXX")"
          if "$_pure" -backend asm -c -L .. -lib-name "" -o "$out_o" "$x_path" \
              >"$_sec_log" 2>&1 \
            && [ -s "$out_o" ] \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?security_f_zero_c_marker_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?security_mlock_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?security_secure_zero_c$' \
            && nm "$out_o" 2>/dev/null | grep -qE ' T _?sec_hkdf_expand$'; then
            rm -f "$_sec_log"
            echo "xlang_compile_std_x: $out_o <- $x_path (pure-asm)"
            return 0
          fi
          echo "xlang_compile_std_x.sh: pure-asm failed for $x_path" >&2
          cat "$_sec_log" >&2
          rm -f "$_sec_log"
          return 1
          ;;
      esac
      ;;
  esac
  if [ "$xlang_bin" = "auto" ]; then
    # 【Why 根源】run-all 批量回归时 XLANG_COMPILE_STD_USE_C=1 强制走 xlang-c：
    # xlang_asm/xlang（seed）在 macOS -backend asm 对部分 .x 产出 code_len=0 或语义错误 .o，
    # 且 exit=0 不回退，污染 std/*.o 导致单独通过批量失败。
    # 设此变量后优先 xlang-c，确保 .o 与测试程序同源（都用 C 前端）。
    if [ -n "${XLANG_COMPILE_STD_USE_C:-}" ] && [ -x ./xlang-c ]; then
      xlang_bin=./xlang-c
    elif [ -x ./xlang_asm ]; then
      xlang_bin=./xlang_asm
    elif [ -x ./xlang ]; then
      xlang_bin=./xlang
    elif [ -x ./xlang-c ]; then
      xlang_bin=./xlang-c
    else
      if [ "$_soft" = "1" ]; then
        echo "xlang_compile_std_x.sh: no xlang host; soft-skip ${_final_out} (auto-soft)" >&2
        return 0
      fi
      echo "xlang_compile_std_x.sh: need xlang_asm, xlang, or xlang-c in compiler/" >&2
      return 1
    fi
  fi
  # PLATFORM: SHARED (host -E+cc path; required on MACOS when -backend asm code_len=0)
  # rt_preamble injects weak args_iter_* for programs that do not link std.env.
  # env.x provides strong #[no_mangle] args_iter_* in the same TU. Clang rejects
  # weak+strong redefinition (Linux cold usually stays on asm .o and never hits this).
  # Authority: strip only the preamble weak defs when a non-weak def exists in gen.c.
  xlang_strip_conflicting_weak_args_iter() {
    _gen="$1"
    [ -f "$_gen" ] || return 0
    if grep -qE '__attribute__\(\(weak\)\).*args_iter_count_c' "$_gen" 2>/dev/null \
      && grep -qE '^int32_t args_iter_count_c\(' "$_gen" 2>/dev/null; then
      sed -e '/__attribute__((weak)) int32_t args_iter_count_c(void)/d' \
          -e '/__attribute__((weak)) uint8_t \*args_iter_at_c(int32_t/d' \
          "$_gen" >"$_gen.strip" && mv "$_gen.strip" "$_gen"
    fi
  }

  # PLATFORM: MACOS/LINUX — std/net cfg errno bodies call __error / __errno_location.
  # Codegen may omit the extern prototype; host-cc then fails (Darwin cold net.o).
  # Inject after last #include when the gen C actually references the symbol.
  xlang_inject_errno_externs() {
    _gen="$1"
    [ -f "$_gen" ] || return 0
    _need=0
    if grep -qE '__error\s*\(' "$_gen" 2>/dev/null \
      && ! grep -qE 'extern\s+.*\*?\s*__error\s*\(' "$_gen" 2>/dev/null; then
      _need=1
    fi
    if grep -qE '__errno_location\s*\(' "$_gen" 2>/dev/null \
      && ! grep -qE 'extern\s+.*\*?\s*__errno_location\s*\(' "$_gen" 2>/dev/null; then
      _need=1
    fi
    [ "$_need" = "1" ] || return 0
    if grep -q '^#include' "$_gen" 2>/dev/null; then
      last_inc_line=$(grep -n '^#include' "$_gen" | tail -1 | cut -d: -f1)
    else
      last_inc_line=1
    fi
    [ -n "$last_inc_line" ] || last_inc_line=1
    # Portable insert: write block then splice (sed -i a\\ differs BSD/GNU).
    {
      head -n "$last_inc_line" "$_gen"
      echo '/* PLATFORM: injected by xlang_compile_std_x — errno TLS accessors */'
      echo '#if defined(__APPLE__)'
      echo 'extern int *__error(void);'
      echo '#elif defined(__linux__)'
      echo 'extern int *__errno_location(void);'
      echo '#endif'
      tail -n +"$((last_inc_line + 1))" "$_gen"
    } >"$_gen.errno" && mv "$_gen.errno" "$_gen"
  }

  # PLATFORM: POSIX — std/net/udp.x (and peers) call fcntl via extern "C" but
  # -E host-C may omit fcntl.h / prototype. Clang (Darwin) then fails
  # "call to undeclared function 'fcntl'" → udp.o never built → net_merge fails
  # soft-empty → L4 run-std-net-context-gate UNDEF std_net_*. G.7: inject header
  # when body uses fcntl and include is missing (same splice authority as errno).
  xlang_inject_fcntl_header() {
    _gen="$1"
    [ -f "$_gen" ] || return 0
    if ! grep -qE '\bfcntl\s*\(' "$_gen" 2>/dev/null; then
      return 0
    fi
    if grep -qE '#include\s*[<"]fcntl\.h[>"]' "$_gen" 2>/dev/null; then
      return 0
    fi
    if grep -q '^#include' "$_gen" 2>/dev/null; then
      last_inc_line=$(grep -n '^#include' "$_gen" | tail -1 | cut -d: -f1)
    else
      last_inc_line=0
    fi
    {
      if [ "$last_inc_line" -gt 0 ]; then
        head -n "$last_inc_line" "$_gen"
      fi
      echo '/* PLATFORM: POSIX injected by xlang_compile_std_x — fcntl for net nonblock */'
      echo '#include <fcntl.h>'
      if [ "$last_inc_line" -gt 0 ]; then
        tail -n +"$((last_inc_line + 1))" "$_gen"
      else
        cat "$_gen"
      fi
    } >"$_gen.fcntl" && mv "$_gen.fcntl" "$_gen"
  }

  # PLATFORM: SHARED — std/net/tcp_pool.x (and peers) call calloc/free/malloc via
  # extern "C", but -E host-C may omit <stdlib.h>. Apple clang then fails
  # "call to undeclared library function 'calloc'" → tcp_pool.o never built →
  # net_merge keeps weak create stubs that return 0 (cookbook net_tcp_pool run=1).
  # G.7: inject header when body uses heap libc and include is missing.
  xlang_inject_stdlib_header() {
    _gen="$1"
    [ -f "$_gen" ] || return 0
    if ! grep -qE '\b(calloc|malloc|realloc|free)\s*\(' "$_gen" 2>/dev/null; then
      return 0
    fi
    if grep -qE '#include\s*[<"]stdlib\.h[>"]' "$_gen" 2>/dev/null; then
      return 0
    fi
    if grep -q '^#include' "$_gen" 2>/dev/null; then
      last_inc_line=$(grep -n '^#include' "$_gen" | tail -1 | cut -d: -f1)
    else
      last_inc_line=0
    fi
    {
      if [ "$last_inc_line" -gt 0 ]; then
        head -n "$last_inc_line" "$_gen"
      fi
      echo '/* PLATFORM: SHARED injected by xlang_compile_std_x — libc heap for tcp_pool */'
      echo '#include <stdlib.h>'
      if [ "$last_inc_line" -gt 0 ]; then
        tail -n +"$((last_inc_line + 1))" "$_gen"
      else
        cat "$_gen"
      fi
    } >"$_gen.stdlib" && mv "$_gen.stdlib" "$_gen"
  }

  # PLATFORM: SHARED — std/socketio/socketio.x (and peers) call memcpy/memcmp/
  # memset/strlen via extern "C", but xlang-c -E host-C may omit <string.h>
  # (prologue is stdint/stddef/sys/types only). codegen skip-decl
  # (codegen_is_libc_conflicting_extern_name) already drops the XLANG
  # memcpy prototype so a later string.h does not clash; without the
  # header Apple clang fails "call to undeclared library function
  # 'memcpy'" (also memcmp/strlen/memset) → socketio.o never built on
  # XLANG_COMPILE_STD_USE_C=1. G.7: inject header when body uses string
  # libc and include is missing (same splice authority as fcntl/stdlib).
  # Do not fork a third inject vehicle. codegen_x_ast_emit_header string.h
  # for bare -E stays the emit authority; this is the std_x host-cc
  # defense layer, same class as stdlib.h inject.
  xlang_inject_string_header() {
    _gen="$1"
    [ -f "$_gen" ] || return 0
    if ! grep -qE '\b(memcpy|memcmp|memset|memmove|memchr|strlen|strcmp|strncmp|strstr|strchr|strcpy|strncpy)\s*\(' "$_gen" 2>/dev/null; then
      return 0
    fi
    if grep -qE '#include\s*[<"]string\.h[>"]' "$_gen" 2>/dev/null; then
      return 0
    fi
    if grep -q '^#include' "$_gen" 2>/dev/null; then
      last_inc_line=$(grep -n '^#include' "$_gen" | tail -1 | cut -d: -f1)
    else
      last_inc_line=0
    fi
    {
      if [ "$last_inc_line" -gt 0 ]; then
        head -n "$last_inc_line" "$_gen"
      fi
      echo '/* PLATFORM: SHARED injected by xlang_compile_std_x — libc string for socketio */'
      echo '#include <string.h>'
      if [ "$last_inc_line" -gt 0 ]; then
        tail -n +"$((last_inc_line + 1))" "$_gen"
      else
        cat "$_gen"
      fi
    } >"$_gen.string" && mv "$_gen.string" "$_gen"
  }

  case "$(basename "$xlang_bin")" in
    xlang-c)
      # -o may use ASM backend which fails on some .x files (pointer arith, arrays).
      # Use -E + cc -c instead for reliable C backend compilation.
      gen_c="$out_o.gen.c"
      "$xlang_bin" -E -L .. "$x_path" > "$gen_c" 2>/dev/null || { rm -f "$gen_c"; return 1; }
      if grep -q '^#include' "$gen_c" 2>/dev/null; then
        last_inc_line=$(grep -n '^#include' "$gen_c" | tail -1 | cut -d: -f1)
        if [ -n "$last_inc_line" ]; then
          sed -i.bak "${last_inc_line}a\\
#undef htonl\\
#undef htons\\
#undef ntohl\\
#undef ntohs" "$gen_c"
          rm -f "$gen_c.bak"
        fi
      fi
      xlang_strip_conflicting_weak_args_iter "$gen_c"
      xlang_inject_errno_externs "$gen_c"
      xlang_inject_fcntl_header "$gen_c"
      xlang_inject_stdlib_header "$gen_c"
      xlang_inject_string_header "$gen_c"
      # PLATFORM: SHARED — function/data sections so product -dead_strip/--gc-sections
      # can drop unused net/tls/pool residual U (net.o is one ld -r unit).
      cc -Wall -Wextra -ffunction-sections -fdata-sections -I. -Iinclude -Isrc -c -o "$out_o" "$gen_c" || { rm -f "$gen_c"; return 1; }
      rm -f "$gen_c"
      ;;
    *)
      # 【Why 根源】Darwin 的 bootstrap-driver-seed 使用 asm_backend_partial.o 中的
      # seed_mega 桩（仅 14 个弱符号返回 0），真实 ARM64 指令发射器未被 -E 编入。
      # 因此 -backend asm 在 macOS 上产出 code_len=0，所有 std/*.o 编译失败。
      # 【修复】-backend asm 失败时回退到 xlang-c（-E + cc -c），保证 std .o 可用。
      if env XLANG_ASM_WPO_DCE=0 "$xlang_bin" -backend asm -L .. "$x_path" -o "$out_o" 2>/dev/null; then
        :
      else
        if [ -x ./xlang-c ]; then
          gen_c="$out_o.gen.c"
          ./xlang-c -E -L .. "$x_path" > "$gen_c" || { rm -f "$gen_c"; return 1; }
          if grep -q '^#include' "$gen_c"; then
            last_inc_line=$(grep -n '^#include' "$gen_c" | tail -1 | cut -d: -f1)
            if [ -n "$last_inc_line" ]; then
              sed -i.bak "${last_inc_line}a\\
#undef htonl\\
#undef htons\\
#undef ntohl\\
#undef ntohs" "$gen_c"
              rm -f "$gen_c.bak"
            fi
          fi
          xlang_strip_conflicting_weak_args_iter "$gen_c"
          xlang_inject_errno_externs "$gen_c"
          xlang_inject_fcntl_header "$gen_c"
          xlang_inject_stdlib_header "$gen_c"
          xlang_inject_string_header "$gen_c"
          cc -Wall -Wextra -ffunction-sections -fdata-sections -I. -Iinclude -Isrc -c -o "$out_o" "$gen_c" || { rm -f "$gen_c"; return 1; }
          rm -f "$gen_c"
        else
          return 1
        fi
      fi
      ;;
  esac

  # wave811: socketio-style single-TU merge — compile landed on *_main.o,
  # then rename to final OUT. Historic `ld -r` of one relocatable was a
  # rename (one input). Darwin `ld -r` of an xlang_asm Mach-O with two
  # LC_SEGMENT_64 fails ("more than one LC_SEGMENT found"). G.7: complete
  # existing merge body — single-object rename is mv, not ld -r. Real
  # two-object ld -r (tls_mbedtls_main + bio, sqlite_main + glue) stays in
  # archaeology_host_pick_phony.sh. Do not fork a third merger.
  # PLATFORM: SHARED — mv rename; Darwin was the fail surface; Ubuntu ELF
  # ld -r of one file worked but was never a multi-object combine.
  if [ "$_merge" = "1" ]; then
    if [ ! -f "$out_o" ]; then
      echo "xlang_compile_std_x.sh: merge missing intermediate $out_o" >&2
      return 1
    fi
    if [ "$out_o" != "$_final_out" ]; then
      mv -f "$out_o" "$_final_out" || return 1
    fi
  fi
  return 0
}

# Mode dispatch (wave825 catalog + wave811 legacy explicit).
case "${1:-}" in
  list)
    std_x_list
    exit 0
    ;;
  --check)
    std_x_check
    exit $?
    ;;
  ensure|auto)
    # wave825: catalog-primary. Note: bare "auto" as argv1 with one more arg is ensure.
    # Legacy three-arg "auto <x> <out>" still hits the * branch below when $3 is set —
    # but callers using "auto <out.o>" alone get catalog. Distinguish by argc.
    if [ -n "${3:-}" ]; then
      # Legacy: auto|auto-soft|… <x-path> <out.o>
      std_x_compile_one "$1" "$2" "$3"
      exit $?
    fi
    if [ -z "${2:-}" ]; then
      echo "usage: xlang_compile_std_x.sh ensure <out.o>" >&2
      exit 1
    fi
    out_o="$2"
    # Canonical OUT under ../std/... when key is known.
    _key="$(std_x_key_for_out "$out_o")"
    if [ -z "$_key" ]; then
      echo "xlang_compile_std_x.sh ensure: unknown std_x leaf: $out_o" >&2
      exit 3
    fi
    case "$_key" in
      std/*) out_o="../$_key" ;;
    esac
    _spec="$(std_x_spec_for_key "$_key")"
    _mode="${_spec%%|*}"
    _xsrc="${_spec#*|}"
    # wave827: FORCE-thin mtime — shell owns catalog source freshness (G.7).
    # Makefile always invokes via FORCE; skip recompile when OUT is newer than the
    # catalog .x source. FORCE=1 forces rebuild (tests / explicit). PLATFORM: SHARED.
    if [ "${FORCE:-0}" != "1" ] && [ -f "$out_o" ]; then
      _sx_stale=0
      if [ -f "$_xsrc" ] && [ "$_xsrc" -nt "$out_o" ]; then
        _sx_stale=1
      fi
      # 10.75: also rebuild when compiler product/ABI stamp changed.
      if [ "$_sx_stale" = "0" ] && std_o_stale_vs_compiler "$out_o"; then
        _sx_stale=1
        echo "xlang_compile_std_x: stale vs compiler $out_o (std_x/$_key)" >&2
      fi
      if [ "$_sx_stale" = "0" ]; then
        echo "xlang_compile_std_x: skip up-to-date $out_o (std_x/$_key)" >&2
        exit 0
      fi
    fi
    std_x_compile_one "$_mode" "$_xsrc" "$out_o"
    _sx_rc=$?
    if [ "$_sx_rc" = "0" ] && [ -s "$out_o" ]; then
      std_o_write_compiler_stamp "$out_o" || true
    fi
    exit $_sx_rc
    ;;
  auto-soft|auto-soft-merge|auto-merge)
    if [ -z "${2:-}" ] || [ -z "${3:-}" ]; then
      echo "usage: xlang_compile_std_x.sh <auto|auto-soft|auto-soft-merge|auto-merge> <file.x> <out.o>" >&2
      exit 1
    fi
    std_x_compile_one "$1" "$2" "$3"
    exit $?
    ;;
  "")
    echo "usage: xlang_compile_std_x.sh ensure <out.o> | list | --check | <mode> <file.x> <out.o>" >&2
    exit 1
    ;;
  *)
    # Explicit driver path or auto three-arg already handled; remaining = bin path.
    if [ -z "${2:-}" ] || [ -z "${3:-}" ]; then
      echo "usage: xlang_compile_std_x.sh <xlang|auto|auto-soft|auto-merge|auto-soft-merge> <file.x> <out.o>" >&2
      exit 1
    fi
    std_x_compile_one "$1" "$2" "$3"
    exit $?
    ;;
esac
