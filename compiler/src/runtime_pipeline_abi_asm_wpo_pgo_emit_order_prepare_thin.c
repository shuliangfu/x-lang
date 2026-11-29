/* Host-gcc twin of pipeline_asm_wpo_pgo_emit_order_prepare
 * (runtime_pipeline_abi_asm_wpo_thin.x). Official source increments
 * fi in both emit-order loops and a/b in the optional sort. The
 * landed asm_wpo_thin.o body drops fi = fi + 1 in the first loop
 * (back-edge to the compare with no increment), so official run /
 * -backend asm -c hangs in pgo_emit_order_prepare after the s302
 * reach_clear keeper. Official source and Nov 7 keep the increments.
 * This twin leas the same live Darwin Lxml slots as the s249
 * compute_for_elf / s302 reach_clear twins (cookie edf5c0f6) so it
 * shares the tables the rest of WPO uses. Do not rebuild the whole
 * thin via pin-egg: pin-egg uses a different Lxml cookie and short
 * names, which would unbind the s249 / s302 twins. Do not unwind
 * s285. PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)
extern uint8_t Lxml_c32abd59edf5c0f6[]; /* g_aw_valid, 8 */
extern uint8_t Lxml_8ae073bdedf5c0f6[]; /* g_aw_pgo_emit_n, 8 */
extern uint8_t Lxml_4c9e2426edf5c0f6[]; /* g_aw_pgo_emit_order, 16384 */

#define g_aw_valid (*(int32_t *)(Lxml_c32abd59edf5c0f6 - 8))
#define g_aw_pgo_emit_n (*(int32_t *)(Lxml_8ae073bdedf5c0f6 - 8))
#define g_aw_pgo_emit_order ((int32_t *)(Lxml_4c9e2426edf5c0f6 - 16384))

void pipeline_asm_wpo_set_emit_mod(uint8_t *m);
int32_t pipeline_module_num_funcs(uint8_t *m);
int32_t pipeline_asm_module_func_is_extern_at(uint8_t *m, int32_t fi);
int32_t pipeline_asm_wpo_should_emit_func(uint8_t *m, int32_t fi);
int32_t pipeline_asm_wpo_max_funcs(void);
int32_t pipeline_elf_pgo_hot_enabled(void);
int32_t pipeline_asm_wpo_pgo_depth_of(uint8_t *m, int32_t fi);

void pipeline_asm_wpo_pgo_emit_order_prepare(uint8_t *m) {
  int32_t n;
  int32_t nf;
  int32_t fi;
  int32_t a;
  int32_t b;
  int32_t da;
  int32_t db;
  int32_t tmp;
  int32_t cap;

  if (m == 0) {
    pipeline_asm_wpo_set_emit_mod(0);
    g_aw_pgo_emit_n = 0;
    return;
  }
  pipeline_asm_wpo_set_emit_mod(m);
  n = 0;
  nf = pipeline_module_num_funcs(m);
  fi = 0;
  cap = pipeline_asm_wpo_max_funcs();
  while (fi < nf) {
    if (pipeline_asm_module_func_is_extern_at(m, fi) == 0
        && pipeline_asm_wpo_should_emit_func(m, fi) != 0) {
      if (n < cap) {
        g_aw_pgo_emit_order[n] = fi;
        n = n + 1;
      }
    }
    fi = fi + 1;
  }
  if (n == 0 && nf > 0) {
    fi = 0;
    while (fi < nf) {
      if (pipeline_asm_module_func_is_extern_at(m, fi) == 0) {
        if (n < cap) {
          g_aw_pgo_emit_order[n] = fi;
          n = n + 1;
        }
      }
      fi = fi + 1;
    }
  }
  if (pipeline_elf_pgo_hot_enabled() != 0 && g_aw_valid != 0) {
    a = 0;
    while (a < n) {
      b = a + 1;
      while (b < n) {
        da = pipeline_asm_wpo_pgo_depth_of(m, g_aw_pgo_emit_order[a]);
        db = pipeline_asm_wpo_pgo_depth_of(m, g_aw_pgo_emit_order[b]);
        if (da > db || (da == db && g_aw_pgo_emit_order[a] > g_aw_pgo_emit_order[b])) {
          tmp = g_aw_pgo_emit_order[a];
          g_aw_pgo_emit_order[a] = g_aw_pgo_emit_order[b];
          g_aw_pgo_emit_order[b] = tmp;
        }
        b = b + 1;
      }
      a = a + 1;
    }
  }
  g_aw_pgo_emit_n = n;
}
#endif
