/* Host-gcc twin of pipeline_asm_wpo_reach_clear
 * (runtime_pipeline_abi_asm_wpo_thin.x). Official source increments i
 * in both clear loops and resets i = 0 before the edge loop. The
 * landed asm_wpo_thin.o body drops both increments and the reset, so
 * official run / -backend asm -c hangs in reach_clear (sample 100%
 * at the nfunc-clear compare/index). Nov 7 and pin-egg emit keep the
 * increments. A twin with its own BSS would not share the live
 * tables: product asm_wpo_thin.o stores COMMON start labels
 * (adrp+add #0). Cookie edf5c0f6 is the fingerprint of the
 * current let set, including g_aw_root_id. The older cookie
 * 6bd41d3b omitted that let, so every later index shifted and
 * the host-cc twin no longer named the live cells.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

static void aw_zero(void *p, uint32_t n) {
  uint8_t *b;
  uint32_t i;

  b = (uint8_t *)p;
  i = 0;
  while (i < n) {
    b[i] = 0;
    i = i + 1;
  }
}

#if defined(__APPLE__)
/* Names from the product asm_wpo_thin.o emit (cookie edf5c0f6).
 * Each symbol is the START of the common. root_id is a real cell
 * (Lxml_eeba97b0); lets after it use the shifted name hashes.
 * PLATFORM: MACOS. */
extern uint8_t Lxml_01bbc700edf5c0f6[]; /* g_aw_entry, 8 */
extern uint8_t Lxml_9981cee6edf5c0f6[]; /* g_aw_dep_ctx, 8 */
extern uint8_t Lxml_8fbc5321edf5c0f6[]; /* g_aw_mods, 512 */
extern uint8_t Lxml_acae6cd9edf5c0f6[]; /* g_aw_arenas, 512 */
extern uint8_t Lxml_2f7c17bbedf5c0f6[]; /* g_aw_func_mod, 32768 */
extern uint8_t Lxml_97c78f2fedf5c0f6[]; /* g_aw_reachable, 4096 */
extern uint8_t Lxml_58f27d68edf5c0f6[]; /* g_aw_pgo_hot, 4096 */
extern uint8_t Lxml_a69c690dedf5c0f6[]; /* g_aw_pgo_emit_mod, 8 */
extern int64_t Lxml_47de0326edf5c0f6;  /* g_aw_nmods */
extern int64_t Lxml_5f00fba9edf5c0f6;  /* g_aw_nfuncs */
extern int64_t Lxml_29d00d3dedf5c0f6;  /* g_aw_nedges */
extern int64_t Lxml_eeba97b0edf5c0f6;  /* g_aw_root_id */
extern int64_t Lxml_c32abd59edf5c0f6;  /* g_aw_valid */
extern int64_t Lxml_8ae073bdedf5c0f6;  /* g_aw_pgo_emit_n */
extern uint8_t Lxml_6c949239edf5c0f6[]; /* g_aw_func_fi, 16384 */
extern uint8_t Lxml_165a928dedf5c0f6[]; /* g_aw_pgo_depth, 16384 */
extern uint8_t Lxml_4c9e2426edf5c0f6[]; /* g_aw_pgo_emit_order, 16384 */
extern uint8_t Lxml_a6c36f8bedf5c0f6[]; /* g_aw_edge_from, 65536 */
extern uint8_t Lxml_a2feaac5edf5c0f6[]; /* g_aw_edge_to, 65536 */

#define g_aw_entry (Lxml_01bbc700edf5c0f6)
#define g_aw_dep_ctx (Lxml_9981cee6edf5c0f6)
#define g_aw_mods (Lxml_8fbc5321edf5c0f6)
#define g_aw_arenas (Lxml_acae6cd9edf5c0f6)
#define g_aw_func_mod (Lxml_2f7c17bbedf5c0f6)
#define g_aw_reachable (Lxml_97c78f2fedf5c0f6)
#define g_aw_pgo_hot (Lxml_58f27d68edf5c0f6)
#define g_aw_pgo_emit_mod (Lxml_a69c690dedf5c0f6)
#define g_aw_nmods (Lxml_47de0326edf5c0f6)
#define g_aw_nfuncs (Lxml_5f00fba9edf5c0f6)
#define g_aw_nedges (Lxml_29d00d3dedf5c0f6)
#define g_aw_root_id (Lxml_eeba97b0edf5c0f6)
#define g_aw_valid (Lxml_c32abd59edf5c0f6)
#define g_aw_pgo_emit_n (Lxml_8ae073bdedf5c0f6)
#define g_aw_func_fi ((int32_t *)Lxml_6c949239edf5c0f6)
#define g_aw_pgo_depth ((int32_t *)Lxml_165a928dedf5c0f6)
#define g_aw_pgo_emit_order ((int32_t *)Lxml_4c9e2426edf5c0f6)
#define g_aw_edge_from ((int32_t *)Lxml_a6c36f8bedf5c0f6)
#define g_aw_edge_to ((int32_t *)Lxml_a2feaac5edf5c0f6)

int32_t pipeline_asm_wpo_max_funcs(void);
int32_t pipeline_asm_wpo_max_edges(void);

void pipeline_asm_wpo_reach_clear(void) {
  int32_t nfunc_clear;
  int32_t nedge_clear;
  int32_t i;

  aw_zero(g_aw_entry, 8);
  aw_zero(g_aw_dep_ctx, 8);
  aw_zero(g_aw_mods, 512);
  aw_zero(g_aw_arenas, 512);
  aw_zero(g_aw_func_mod, 32768);
  aw_zero(g_aw_reachable, 4096);
  aw_zero(g_aw_pgo_hot, 4096);
  aw_zero(g_aw_pgo_emit_mod, 8);
  g_aw_nmods = 0;
  g_aw_nfuncs = 0;
  g_aw_nedges = 0;
  g_aw_root_id = -1;
  g_aw_valid = 0;
  g_aw_pgo_emit_n = 0;
  nfunc_clear = pipeline_asm_wpo_max_funcs();
  nedge_clear = pipeline_asm_wpo_max_edges();
  i = 0;
  while (i < nfunc_clear) {
    g_aw_func_fi[i] = 0;
    g_aw_pgo_depth[i] = -1;
    g_aw_pgo_emit_order[i] = 0;
    i = i + 1;
  }
  i = 0;
  while (i < nedge_clear) {
    g_aw_edge_from[i] = 0;
    g_aw_edge_to[i] = 0;
    i = i + 1;
  }
}
#endif
