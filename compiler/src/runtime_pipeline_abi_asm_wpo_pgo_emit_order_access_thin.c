/* Host-gcc twin of pipeline_asm_wpo_pgo_emit_order_count and
 * pipeline_asm_wpo_pgo_emit_order_at (runtime_pipeline_abi_asm_wpo_thin.x).
 * After the s303 prepare keeper writes n into the live Lxml slot
 * Product asm_wpo_thin.o count / at load cookie edf5c0f6 at the
 * common start: 8ae073bd is g_aw_pgo_emit_n (count's only reloc)
 * and 4c9e2426 is g_aw_pgo_emit_order. Official source returns
 * g_aw_pgo_emit_n and indexes g_aw_pgo_emit_order, which must share
 * those slots with the s249 / s302 / s303 twins. Do not rebuild the
 * whole thin via pin-egg. Do not unwind s285 or s303. Official
 * lazy-prepare must call the short name
 * pipeline_asm_wpo_pgo_emit_order_prepare, not a G.7 loser of that
 * name. PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
extern int64_t Lxml_8ae073bdedf5c0f6;  /* g_aw_pgo_emit_n */
extern uint8_t Lxml_4c9e2426edf5c0f6[]; /* g_aw_pgo_emit_order, 16384 start */

#define g_aw_pgo_emit_n (Lxml_8ae073bdedf5c0f6)
#define g_aw_pgo_emit_order ((int32_t *)Lxml_4c9e2426edf5c0f6)

uint8_t *pipeline_asm_wpo_get_emit_mod(void);
void pipeline_asm_wpo_pgo_emit_order_prepare(uint8_t *m);
int32_t pipeline_asm_wpo_max_funcs(void);

int32_t pipeline_asm_wpo_pgo_emit_order_count(uint8_t *m) {
  if (m != pipeline_asm_wpo_get_emit_mod()) {
    pipeline_asm_wpo_pgo_emit_order_prepare(m);
  }
  return g_aw_pgo_emit_n;
}

int32_t pipeline_asm_wpo_pgo_emit_order_at(uint8_t *m, int32_t order_index) {
  int32_t emit_n;

  if (m != pipeline_asm_wpo_get_emit_mod()) {
    pipeline_asm_wpo_pgo_emit_order_prepare(m);
  }
  /* Official source loads emit_n to a local first (note743y.5). */
  if (order_index < 0) {
    return -1;
  }
  emit_n = g_aw_pgo_emit_n;
  if (order_index >= emit_n) {
    return -1;
  }
  if (order_index >= pipeline_asm_wpo_max_funcs()) {
    return -1;
  }
  return g_aw_pgo_emit_order[order_index];
}
#endif
