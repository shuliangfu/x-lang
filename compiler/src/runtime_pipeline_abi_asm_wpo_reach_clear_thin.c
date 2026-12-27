/* Host-gcc twin of pipeline_asm_wpo_reach_clear
 * (runtime_pipeline_abi_asm_wpo_thin.x). Official source increments i
 * in both clear loops and resets i = 0 before the edge loop. The
 * landed asm_wpo_thin.o body drops both increments and the reset, so
 * official run / -backend asm -c hangs in reach_clear (sample 100%
 * at the nfunc-clear compare/index). Nov 7 and pin-egg emit keep the
 * increments. A twin with its own BSS would not share the live
 * tables: typool first-wins WPO state in the Dec 25
 * asm_wpo_thin.o is COMMON start labels (adrp+add #0, store at
 * the symbol). Cookie 6bd41d3b, not the old end-label cookie
 * edf5c0f6. g_aw_root_id has no Lxml in that object (the store of
 * -1 landed on a stack slot). Twins share aw_hostcc_root_id.
 * Do not rebuild the whole thin via pin-egg. Do not unwind s285.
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
/* Names from reach_clear relocs in src/runtime_pipeline_abi_asm_wpo_thin.o
 * (Dec 25, cookie 6bd41d3b). Each symbol is the START of the common.
 * Order matches the memset / scalar stores in pipeline_asm_wpo_reach_clear.
 * pgo_is_hot's only scalar reloc is c22abbc6 (g_aw_valid).
 * emit_order_count's only reloc is 87e06f04 (g_aw_pgo_emit_n).
 * PLATFORM: MACOS. */
extern uint8_t Lxml_01bbc7006bd41d3b[]; /* g_aw_entry, 8 */
extern uint8_t Lxml_9981cee66bd41d3b[]; /* g_aw_dep_ctx, 8 */
extern uint8_t Lxml_8fbc53216bd41d3b[]; /* g_aw_mods, 512 */
extern uint8_t Lxml_acae6cd96bd41d3b[]; /* g_aw_arenas, 512 */
extern uint8_t Lxml_2f7c17bb6bd41d3b[]; /* g_aw_func_mod, 32768 */
extern uint8_t Lxml_97c78f2f6bd41d3b[]; /* g_aw_reachable, 4096 */
extern uint8_t Lxml_5bf282216bd41d3b[]; /* g_aw_pgo_hot, 4096 */
extern uint8_t Lxml_879c38406bd41d3b[]; /* g_aw_pgo_emit_mod, 8 */
extern int64_t Lxml_47de03266bd41d3b;  /* g_aw_nmods */
extern int64_t Lxml_5f00fba96bd41d3b;  /* g_aw_nfuncs */
extern int64_t Lxml_29d00d3d6bd41d3b;  /* g_aw_nedges */
extern int64_t Lxml_c22abbc66bd41d3b;  /* g_aw_valid */
extern int64_t Lxml_87e06f046bd41d3b;  /* g_aw_pgo_emit_n */
extern uint8_t Lxml_6c9492396bd41d3b[]; /* g_aw_func_fi, 16384 */
extern uint8_t Lxml_155a90fa6bd41d3b[]; /* g_aw_pgo_depth, 16384 */
extern uint8_t Lxml_4d9e25b96bd41d3b[]; /* g_aw_pgo_emit_order, 16384 */
extern uint8_t Lxml_a6c36f8b6bd41d3b[]; /* g_aw_edge_from, 65536 */
extern uint8_t Lxml_a2feaac56bd41d3b[]; /* g_aw_edge_to, 65536 */
int64_t aw_hostcc_root_id;

#define g_aw_entry (Lxml_01bbc7006bd41d3b)
#define g_aw_dep_ctx (Lxml_9981cee66bd41d3b)
#define g_aw_mods (Lxml_8fbc53216bd41d3b)
#define g_aw_arenas (Lxml_acae6cd96bd41d3b)
#define g_aw_func_mod (Lxml_2f7c17bb6bd41d3b)
#define g_aw_reachable (Lxml_97c78f2f6bd41d3b)
#define g_aw_pgo_hot (Lxml_5bf282216bd41d3b)
#define g_aw_pgo_emit_mod (Lxml_879c38406bd41d3b)
#define g_aw_nmods (Lxml_47de03266bd41d3b)
#define g_aw_nfuncs (Lxml_5f00fba96bd41d3b)
#define g_aw_nedges (Lxml_29d00d3d6bd41d3b)
#define g_aw_root_id (aw_hostcc_root_id)
#define g_aw_valid (Lxml_c22abbc66bd41d3b)
#define g_aw_pgo_emit_n (Lxml_87e06f046bd41d3b)
#define g_aw_func_fi ((int32_t *)Lxml_6c9492396bd41d3b)
#define g_aw_pgo_depth ((int32_t *)Lxml_155a90fa6bd41d3b)
#define g_aw_pgo_emit_order ((int32_t *)Lxml_4d9e25b96bd41d3b)
#define g_aw_edge_from ((int32_t *)Lxml_a6c36f8b6bd41d3b)
#define g_aw_edge_to ((int32_t *)Lxml_a2feaac56bd41d3b)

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
