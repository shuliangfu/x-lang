/* Host-gcc twin of xlang_runtime_compiler_o_path_copy and
 * xlang_runtime_asm_io_stubs_o_path (labi_path_pure.x). Official
 * source calls xlang_resolve_compiler_dir and increments dn / ln /
 * i / k in all four loops. The landed official Darwin body drops
 * the resolve call (rc stays 0; BSS dir empty so the dn loop exits
 * immediately) and drops all four increments (leaf-strlen back-edge
 * 0x1002176c4 -> 0x100217688 with no ln update, infinite when
 * leaf[0] != 0). Official run hangs here from
 * xlang_asm_ld_append_std_objs_for_user after the s306 keepers made
 * codegen, smoke, and user-.o scan succeed. First T on that path is
 * this face (short name). Same-TU caller
 * xlang_runtime_asm_io_stubs_o_path is in the same leaf
 * (runtime_link_abi.o); a short-name twin alone would not bind rewritten same-TU sites after G.7 demotes the thin helper.
 * s300 form: also twin that official caller so other-TU entries
 * bind a body that calls the correct short name.
 * Do not emit a second strong T for the G.7 loser name: Darwin
 * official pure-ld has no multiply-defined escape and would
 * reject it against the sidecar loser body. Do not unwind s285, s295 G.7, s301, or s306.
 * Do not invent this as a leftover-2 append_cstr twin.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
int32_t xlang_resolve_compiler_dir(uint8_t *argv0, uint8_t *out_dir, int64_t out_dir_sz);

int32_t xlang_runtime_compiler_o_path_copy(uint8_t *argv0, uint8_t *leaf, uint8_t *out, int64_t out_sz) {
  static uint8_t comp_dir[4096];
  int32_t rc;
  int32_t dn;
  int32_t ln;
  int32_t i;
  int32_t k;
  int64_t need;

  if (out == 0) {
    return -1;
  }
  if (out_sz == 0) {
    return -1;
  }
  if (leaf == 0) {
    return -1;
  }
  if (leaf[0] == 0) {
    return -1;
  }
  out[0] = 0;
  rc = xlang_resolve_compiler_dir(argv0, &comp_dir[0], 4096);
  if (rc != 0) {
    return -1;
  }
  dn = 0;
  while (comp_dir[dn] != 0) {
    dn = dn + 1;
  }
  ln = 0;
  while (leaf[ln] != 0) {
    ln = ln + 1;
  }
  need = ((int64_t)dn) + 1 + ((int64_t)ln);
  if (need >= out_sz) {
    out[0] = 0;
    return -1;
  }
  i = 0;
  while (i < dn) {
    out[i] = comp_dir[i];
    i = i + 1;
  }
  out[dn] = 47;
  k = 0;
  while (k <= ln) {
    out[dn + 1 + k] = leaf[k];
    k = k + 1;
  }
  return 0;
}

uint8_t *xlang_runtime_asm_io_stubs_o_path(uint8_t *argv0) {
  static uint8_t buf[4096];
  int32_t rc;

  buf[0] = 0;
  rc = xlang_runtime_compiler_o_path_copy(argv0, (uint8_t *)"runtime_asm_io_stubs.o", &buf[0], 4096);
  if (rc != 0) {
    buf[0] = 0;
  }
  return &buf[0];
}

#endif
