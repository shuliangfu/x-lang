/* Host-gcc twins of the official file-read entry wrappers
 * runtime_read_file_view / runtime_release_file_view /
 * runtime_read_file_malloc / runtime_read_file_malloc_impl
 * (runtime_io_abi.x). Darwin official G.7 --redefine-sym on the
 * runtime_io_abi.o sidecar rewrites same-TU wrapper call sites
 * onto the demoted loser impl body, so the official malloc->view
 * chain never enters the s234 host-cc impl winners. Official 10.22
 * already forbids redefine-sym for that reason. Do not add these
 * wrappers to the s234 impl thin (that thin says do not fold
 * wrappers). PLATFORM: Darwin official first-wins / LINK_WINNERS.
 * Do not unwind s295 G.7. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern int32_t runtime_read_file_view_impl(uint8_t *path, uint8_t *out);
extern void runtime_release_file_view_impl(uint8_t *view);

struct XlangRuntimeFileView {
  uint8_t *data;
  uint64_t length;
  int32_t needs_free;
  int32_t needs_munmap;
};

void runtime_release_file_view(uint8_t *view) {
  if (view == 0) {
    return;
  }
  runtime_release_file_view_impl(view);
}

int32_t runtime_read_file_view(uint8_t *path, uint8_t *out) {
  if (path == 0) {
    return -1;
  }
  if (out == 0) {
    return -1;
  }
  return runtime_read_file_view_impl(path, out);
}

uint8_t *runtime_read_file_malloc_impl(uint8_t *path, uint8_t *out_len) {
  struct XlangRuntimeFileView view;
  int32_t view_rc;
  uint8_t *buf;

  view.data = 0;
  view.length = 0;
  view.needs_free = 0;
  view.needs_munmap = 0;
  view_rc = runtime_read_file_view(path, (uint8_t *)&view);
  if (view_rc != 0) {
    return 0;
  }
  buf = (uint8_t *)malloc((size_t)view.length + 1);
  if (buf == 0) {
    runtime_release_file_view((uint8_t *)&view);
    return 0;
  }
  if (view.length > 0 && view.data != 0) {
    memcpy(buf, view.data, (size_t)view.length);
  }
  buf[view.length] = 0;
  if (out_len != 0) {
    *(uint64_t *)out_len = view.length;
  }
  runtime_release_file_view((uint8_t *)&view);
  return buf;
}

uint8_t *runtime_read_file_malloc(uint8_t *path, uint8_t *out_len) {
  if (path == 0) {
    return 0;
  }
  return runtime_read_file_malloc_impl(path, out_len);
}
