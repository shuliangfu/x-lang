#!/usr/bin/env bash
# 文件职责：按需构建 std 下由 C 实现的 .o，供 asm/-o 链接解析 mod.x 中的 extern（如 std.csv.next_field）。
# bootstrap-driver-seed 仅链 io/fs/heap，不构建全量 STD_AND_PANIC_O；依赖本脚本的 run-*.sh 须先 ensure。
# 用法：. "$(dirname "$0")/lib/build-std-c-o.sh" && ensure_std_c_o ../std/csv/csv.o
#
# wave727 · 11.2.3: make -C compiler goes through tests/lib/compiler-make.sh
# (single call path; future xbuild swap without touching every gate).

# shellcheck source=compiler-make.sh
. "$(CDPATH= cd -- "$(dirname "${BASH_SOURCE[0]:-$0}")" && pwd)/compiler-make.sh"

# 探测本机是否可链 libsqlite3（与 tests/lib/std-sqlite-gate.sh 一致）。
_std_c_o_probe_sqlite3() {
  local out="/tmp/xlang_sqlite_probe_$$"
  if ! cc -std=c11 -x c - -lsqlite3 -o "$out" 2>/dev/null <<'EOF'
#include <sqlite3.h>
int main(void) { return sqlite3_libversion() ? 0 : 1; }
EOF
  then
    rm -f "$out"
    return 1
  fi
  rm -f "$out"
  return 0
}

# F-07 v1：已迁移为纯 .x 的 std 模块禁止经 cc -c 构建 .o（须 xlang -backend asm）。
_std_c_o_forbidden_migrated() {
  local repo_rel="$1"
  case "$repo_rel" in
    std/io/io.o|std/fs/fs.o|std/heap/heap.o|std/compress/compress.o|\
    std/compress/zlib/zlib.o|std/compress/gzip/gzip.o|\
    std/compress/brotli/brotli.o|std/compress/zstd/zstd.o|\
    std/net/net.c|std/path/path.c|std/uuid/uuid.c|std/sort/sort.c|\
    std/process/process.c|std/random/random.c|std/time/time.c|std/math/math.c|\
    std/base64/base64.c|std/string/string.c|std/encoding/encoding.c|\
    std/runtime/runtime.c|std/cli/cli.c|std/ffi/ffi.c|std/env/env.c|\
    std/log/log.c|std/simd/simd.c|\
    std/security/security.c|std/context/context.c|std/trace/trace.c|std/sync/sync.c|\
    std/task/task.c|std/csv/csv.c|std/json/json.c|std/regex/regex.c|std/unicode/unicode.c|std/hash/hash.c|std/dynlib/dynlib.c|std/backtrace/backtrace.c|std/http/http.c|std/tar/tar.c|std/channel/channel.c|std/atomic/atomic.c|std/thread/thread.c|std/queue/queue.c|std/crypto/crypto.c|std/async/scheduler.c|std/async/future.c|std/cache/cache.c|std/config/config.c|std/datetime/datetime.c|std/elf/elf.c|std/test/test.c|std/url/url.c|std/schema/schema.c|std/socketio/socketio.c)
      echo "ensure_std_c_o FORBIDDEN (F-07 v1/v2): $repo_rel is pure .x / deleted — use xlang -backend asm, not cc -c" >&2
      return 0
      ;;
  esac
  return 1
}

ensure_std_c_o() {
  local rel="$1"
  if [ -z "$rel" ]; then
    echo "ensure_std_c_o: missing path (e.g. ../std/csv/csv.o)" >&2
    return 1
  fi
  # xlang_compiler_make 使用 compiler/ 为 cwd 的相对路径；gate 从仓库根 source 时传入 ../std/...。
  local make_rel="$rel"
  local repo_rel="$rel"
  case "$rel" in
    ../std/*) repo_rel="${rel#../}" ;;
  esac
  if _std_c_o_forbidden_migrated "$repo_rel"; then
    return 1
  fi
  # STD-139 stub 会覆盖 std/db/sqlite/sqlite.o；后续 gate 须恢复 SQLite3 后端。
  case "$repo_rel" in
    std/db/sqlite/sqlite.o)
      make_rel="../std/db/sqlite/sqlite.o"
      if [ -f "$repo_rel" ] && strings "$repo_rel" 2>/dev/null | grep -qF 'stub backend'; then
        rm -f "$repo_rel"
      fi
      if ! _std_c_o_probe_sqlite3; then
        xlang_compiler_make sqlite-o-stub >/dev/null 2>&1 || {
          echo "ensure_std_c_o FAIL: sqlite-o-stub (no libsqlite3)" >&2
          return 1
        }
        return 0
      fi
      ;;
  esac
  xlang_compiler_make -q "$make_rel" 2>/dev/null || xlang_compiler_make "$make_rel"
  # PLATFORM: SHARED — multi-file bare-impl std .o can be mtime-fresh yet lack
  # mod.x wrappers (only preamble / bare *_c). L4 cold mac then UNDEF on -o.
  # Reject partial objects and force one rebuild.
  case "$repo_rel" in
    std/test/test.o)
      if ! nm "$repo_rel" 2>/dev/null | grep -q 'std_test_expect'; then
        echo "ensure_std_c_o: $repo_rel missing std_test_expect — force rebuild" >&2
        rm -f "$repo_rel"
        xlang_compiler_make "$make_rel" || return 1
      fi
      ;;
    std/crypto/crypto.o)
      if ! nm "$repo_rel" 2>/dev/null | grep -q 'std_crypto_sha256'; then
        echo "ensure_std_c_o: $repo_rel missing std_crypto_sha256 — force rebuild" >&2
        rm -f "$repo_rel"
        xlang_compiler_make "$make_rel" || return 1
      fi
      ;;
    std/error/error.o)
      if ! nm "$repo_rel" 2>/dev/null | grep -q 'std_error_ok'; then
        echo "ensure_std_c_o: $repo_rel missing std_error_ok — force rebuild" >&2
        rm -f "$repo_rel"
        xlang_compiler_make "$make_rel" || return 1
      fi
      ;;
    std/context/context.o)
      # PLATFORM: WINDOWS — product ensure asm -c's context.x only when the
      # .o is missing (mod.x wrappers never land). mtime is then fresh, so
      # make -q keeps the partial object and http.o stays U std_context_*.
      if ! nm "$repo_rel" 2>/dev/null | grep -q 'std_context_is_cancelled'; then
        echo "ensure_std_c_o: $repo_rel missing std_context_is_cancelled — force rebuild" >&2
        rm -f "$repo_rel"
        xlang_compiler_make "$make_rel" || return 1
      fi
      ;;
    std/net/net.o)
      # PLATFORM: WINDOWS — product asm of std/net/*.x is CG002, and a failed
      # net_merge used to return without net.o. make's fast path then looks
      # successful to the caller (this function has no set -e). tests/net
      # links net_tcp_listen_c only from this object.
      if ! nm "$repo_rel" 2>/dev/null | grep -q 'net_tcp_listen_c'; then
        echo "ensure_std_c_o: $repo_rel missing net_tcp_listen_c — force rebuild" >&2
        rm -f "$repo_rel"
        xlang_compiler_make "$make_rel" || return 1
        if ! nm "$repo_rel" 2>/dev/null | grep -q 'net_tcp_listen_c'; then
          echo "ensure_std_c_o: $repo_rel still missing net_tcp_listen_c" >&2
          return 1
        fi
      fi
      ;;
    std/io/driver.o)
      # PLATFORM: WINDOWS — product ensure asm -c's driver.x when the .o is
      # missing. That object calls std_io_core_xlang_io_* and does not define
      # the c_face std_io_driver_* names. need_net always links this file.
      if ! nm "$repo_rel" 2>/dev/null | awk '$2=="T" && $3=="std_io_driver_register" { found=1 } END { exit found ? 0 : 1 }'; then
        echo "ensure_std_c_o: $repo_rel missing std_io_driver_register — force rebuild" >&2
        rm -f "$repo_rel"
        xlang_compiler_make "$make_rel" || return 1
        if ! nm "$repo_rel" 2>/dev/null | awk '$2=="T" && $3=="std_io_driver_register" { found=1 } END { exit found ? 0 : 1 }'; then
          echo "ensure_std_c_o: $repo_rel still missing std_io_driver_register" >&2
          return 1
        fi
      fi
      ;;
    std/thread/thread.o)
      # PLATFORM: WINDOWS — mod.x only references thread_*_c. The product
      # COFF symbol check does not push runtime_thread_glue.o, so those
      # undefs fail the link. Fold the glue into this object. Linux and
      # Darwin already emit the bodies in the asm leaf.
      case "$(uname -s 2>/dev/null || echo Unknown)" in
        MINGW*|MSYS*|CYGWIN*|Windows_NT*)
          if ! nm "$repo_rel" 2>/dev/null | awk '$2=="T" && $3=="thread_create_c" { found=1 } END { exit found ? 0 : 1 }'; then
            echo "ensure_std_c_o: $repo_rel missing thread_create_c — fold glue" >&2
            if [ ! -s "$repo_rel" ]; then
              xlang_compiler_make "$make_rel" || return 1
            fi
            (
              cd compiler || exit 1
              XLANG_G05_PREFER_X_O=1 XLANG_HOST_CC_SEED_FORCE=1 \
                bash scripts/ensure_host_cc_seed_o.sh try-runtime-os-prefer runtime_thread_glue.o
            ) || return 1
            ld -r --allow-multiple-definition -o "${repo_rel}.merge" \
              "$repo_rel" compiler/runtime_thread_glue.o || return 1
            mv "${repo_rel}.merge" "$repo_rel"
            if ! nm "$repo_rel" 2>/dev/null | awk '$2=="T" && $3=="thread_create_c" { found=1 } END { exit found ? 0 : 1 }'; then
              echo "ensure_std_c_o: $repo_rel still missing thread_create_c" >&2
              return 1
            fi
          fi
          ;;
      esac
      ;;
    std/queue/queue.o)
      # PLATFORM: WINDOWS — queue.o always references
      # sync_queue_contention_smoke_c from sync_smoke, and the product
      # link pushes compiler/runtime_queue_contention.o only when that
      # file is already on disk. The in-compiler ensure does not spawn
      # try-runtime-os-prefer during -o, so a wiped tree fails ld in a
      # few seconds with the object still absent. Build it here, before
      # run-queue.sh. Do not ld -r it into queue.o: the product linker
      # pushes this object itself once it exists. Linux and Darwin
      # already satisfy the undef on their own link line.
      case "$(uname -s 2>/dev/null || echo Unknown)" in
        MINGW*|MSYS*|CYGWIN*|Windows_NT*)
          if ! nm compiler/runtime_queue_contention.o 2>/dev/null | awk '$2=="T" && $3=="sync_queue_contention_smoke_c" { found=1 } END { exit found ? 0 : 1 }'; then
            echo "ensure_std_c_o: runtime_queue_contention.o missing sync_queue_contention_smoke_c — build" >&2
            (
              cd compiler || exit 1
              XLANG_G05_PREFER_X_O=1 XLANG_HOST_CC_SEED_FORCE=1 \
                bash scripts/ensure_host_cc_seed_o.sh try-runtime-os-prefer runtime_queue_contention.o
            ) || return 1
            if ! nm compiler/runtime_queue_contention.o 2>/dev/null | awk '$2=="T" && $3=="sync_queue_contention_smoke_c" { found=1 } END { exit found ? 0 : 1 }'; then
              echo "ensure_std_c_o: runtime_queue_contention.o still missing sync_queue_contention_smoke_c" >&2
              return 1
            fi
          fi
          ;;
      esac
      ;;
    std/base64/base64.o)
      if ! nm "$repo_rel" 2>/dev/null | grep -q 'std_base64_encode_standard'; then
        echo "ensure_std_c_o: $repo_rel missing std_base64_encode_standard — force rebuild" >&2
        rm -f "$repo_rel"
        xlang_compiler_make "$make_rel" || return 1
      fi
      ;;
  esac
}

# F-ZC：确保 runtime_time_os.o 存在；C 烟测链 time.o 时须一并链接。
ensure_runtime_time_os_o() {
  xlang_compiler_make -q runtime_time_os.o 2>/dev/null || xlang_compiler_make runtime_time_os.o
}

# F-ZC：确保 runtime_random_fill.o 存在；C 烟测链 random.o 时须一并链接。
ensure_runtime_random_fill_o() {
  xlang_compiler_make -q runtime_random_fill.o 2>/dev/null || xlang_compiler_make runtime_random_fill.o
}

# F-ZC：确保 runtime_dynlib_os.o 存在；C 烟测链 dynlib.o 时须一并链接。
ensure_runtime_dynlib_os_o() {
  xlang_compiler_make -q runtime_dynlib_os.o 2>/dev/null || xlang_compiler_make runtime_dynlib_os.o
}

# F-ZC：确保 runtime_env_os.o 存在；C 烟测链 env.o 时须一并链接。
ensure_runtime_env_os_o() {
  xlang_compiler_make -q runtime_env_os.o 2>/dev/null || xlang_compiler_make runtime_env_os.o
}

# F-ZC：确保 runtime_queue_contention.o 存在；C 烟测链 queue.o 时须一并链接。
ensure_runtime_queue_contention_o() {
  xlang_compiler_make -q runtime_queue_contention.o 2>/dev/null || xlang_compiler_make runtime_queue_contention.o
}

# F-ZC：确保 runtime_backtrace_platform.o 存在；C 烟测链 backtrace.o 时须一并链接。
ensure_runtime_backtrace_platform_o() {
  xlang_compiler_make -q runtime_backtrace_platform.o 2>/dev/null || xlang_compiler_make runtime_backtrace_platform.o
}

# F-ZC：确保 runtime_log_os.o 存在；C 烟测链 log.o 时须一并链接。
ensure_runtime_log_os_o() {
  xlang_compiler_make -q runtime_log_os.o 2>/dev/null || xlang_compiler_make runtime_log_os.o
}

# F-ZC：确保 runtime_math_libm.o 存在；C 烟测链 math.o 时须一并链接。
ensure_runtime_math_libm_o() {
  xlang_compiler_make -q runtime_math_libm.o 2>/dev/null || xlang_compiler_make runtime_math_libm.o
}

# F-ZC：确保 runtime_atomic_glue.o 存在；C 烟测链 atomic.o 时须一并链接。
ensure_runtime_atomic_glue_o() {
  xlang_compiler_make -q runtime_atomic_glue.o 2>/dev/null || xlang_compiler_make runtime_atomic_glue.o
}

# F-ZC：确保 runtime_channel_glue.o 存在；C 烟测链 channel.o 时须一并链接。
ensure_runtime_channel_glue_o() {
  xlang_compiler_make -q runtime_channel_glue.o 2>/dev/null || xlang_compiler_make runtime_channel_glue.o
}

# F-ZC：确保 runtime_net_udp_batch.o / runtime_net_workers.o 存在；链 net.o 时须一并链接。
ensure_runtime_net_udp_batch_o() {
  xlang_compiler_make -q runtime_net_udp_batch.o 2>/dev/null || xlang_compiler_make runtime_net_udp_batch.o
}

ensure_runtime_net_workers_o() {
  xlang_compiler_make -q runtime_net_workers.o 2>/dev/null || xlang_compiler_make runtime_net_workers.o
}

# F-ZC：asm -o 最小链 / net gcc 回退须 runtime_asm_io_stubs.o、runtime_panic.o、runtime_process_argv.o。
ensure_runtime_asm_io_stubs_o() {
  # 10.65: compiler-make rebuilds when src/asm/runtime_asm_io_stubs.x is not
  # older than runtime_asm_io_stubs.o (existence-only fast path is not enough).
  xlang_compiler_make runtime_asm_io_stubs.o
}

# Fast-path when leaf already on disk (L4 seed/g05 or prior ensure).
# Without this, every run-*.sh re-enters try-heat → catalog parse (~8s) in a
# fresh bash (no in-process cache) and looks hung under bstrict.
# PLATFORM: SHARED — force rebuild: rm the .o or XLANG_CM_FORCE=1.
_ensure_compiler_leaf_o() {
  local leaf="$1"
  if [ -z "${XLANG_CM_FORCE:-}" ]; then
    if [ -s "compiler/${leaf}" ] || [ -s "${leaf}" ]; then
      return 0
    fi
  fi
  xlang_compiler_make -q "${leaf}" 2>/dev/null || xlang_compiler_make "${leaf}"
}

ensure_runtime_panic_o() {
  _ensure_compiler_leaf_o runtime_panic.o
}

ensure_runtime_process_argv_o() {
  _ensure_compiler_leaf_o runtime_process_argv.o
}

# F-ZC：确保 runtime_sync_os.o / runtime_sync_lock_diag_tls.o；链 sync.o 时须一并链接。
ensure_runtime_sync_os_o() {
  xlang_compiler_make -q runtime_sync_os.o 2>/dev/null || xlang_compiler_make runtime_sync_os.o
}

ensure_runtime_sync_lock_diag_tls_o() {
  xlang_compiler_make -q runtime_sync_lock_diag_tls.o 2>/dev/null || xlang_compiler_make runtime_sync_lock_diag_tls.o
}

ensure_runtime_thread_glue_o() {
  xlang_compiler_make -q runtime_thread_glue.o 2>/dev/null || xlang_compiler_make runtime_thread_glue.o
}

# F-ZC：确保 runtime_process_os_glue.o；链 process.o 时须一并链接。
ensure_runtime_process_os_glue_o() {
  xlang_compiler_make -q runtime_process_os_glue.o 2>/dev/null || xlang_compiler_make runtime_process_os_glue.o
}

ensure_runtime_scheduler_glue_o() {
  xlang_compiler_make -q runtime_scheduler_glue.o 2>/dev/null || xlang_compiler_make runtime_scheduler_glue.o
}

ensure_runtime_http_glue_o() {
  xlang_compiler_make -q runtime_http_glue.o 2>/dev/null || xlang_compiler_make runtime_http_glue.o
}

ensure_runtime_kv_mmap_glue_o() {
  xlang_compiler_make -q runtime_kv_mmap_glue.o 2>/dev/null || xlang_compiler_make runtime_kv_mmap_glue.o
}

ensure_runtime_arrow_simd_glue_o() {
  xlang_compiler_make -q runtime_arrow_simd_glue.o 2>/dev/null || xlang_compiler_make runtime_arrow_simd_glue.o
}

ensure_runtime_sqlite_glue_o() {
  xlang_compiler_make -q runtime_sqlite_glue.o 2>/dev/null || xlang_compiler_make runtime_sqlite_glue.o
}

ensure_runtime_crypto_inc_glue_o() {
  xlang_compiler_make -q runtime_crypto_inc_glue.o 2>/dev/null || xlang_compiler_make runtime_crypto_inc_glue.o
}

ensure_runtime_ed25519_ref10_glue_o() {
  xlang_compiler_make -q runtime_ed25519_ref10_glue.o 2>/dev/null || xlang_compiler_make runtime_ed25519_ref10_glue.o
}

ensure_runtime_tls_mbedtls_bio_o() {
  xlang_compiler_make -q runtime_tls_mbedtls_bio.o 2>/dev/null || xlang_compiler_make runtime_tls_mbedtls_bio.o
}
