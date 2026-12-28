/* Source-faithful pipeline_asm_wpo_reach_compute_for_elf twin
 * (runtime_pipeline_abi_asm_wpo_thin.x).
 *
 * DIG s139 / s249 Soft Cap (PLATFORM: SHARED host-cc; PE fold WINDOWS):
 * typool first-wins compiles `found_root=1; break` as
 *   movl $1, found_root; jmp loop_test
 * without leaving the loop or incrementing fi0. A module whose first
 * function is "main" (hello / bare_colon) re-compares fi0=0 forever via
 * pipeline_module_func_name_equal_at → module_func_at / sidecar (looks
 * like a sidecar hang; root is the break-as-jmp). Same family as s137
 * rt_ab_dep_waits_unvisited / s247 generic_bound_scan EOF break.
 *
 * typool first-wins WPO state in runtime_pipeline_abi_asm_wpo_thin.o is
 * Lxml end-labeled COMMON/.data (not leftover pabi_weak g_aw_* locals).
 * This twin must lea the same Lxml slots so Soft Cap first-wins still
 * shares state with tipU build_reach / register_* helpers.
 * docs-only .x, do not idx8. g05 LINK_WINNERS + DRIVER_SEED first (s249).
 */
#include <stdint.h>

/* typool Lxml labels from first-wins asm_wpo_thin.o (reach_clear relocs).
 * Darwin Dec 25 object: COMMON start labels, cookie 6bd41d3b.
 * c22abbc6 is g_aw_valid (pgo_is_hot and the valid=1 store).
 * 87e06f04 is g_aw_pgo_emit_n, not valid. root_id has no Lxml;
 * aw_hostcc_root_id is defined by the reach_clear twin.
 * Linux keeps its own #else map.
 * Windows tip cookie 6532c5be emits the array commons only. The scalar
 * lets are not symbols, so this twin defines them. Nov 5 edf5c0f6
 * names are absent and fail the product link. PLATFORM: SHARED host-cc;
 * label shape is per-OS typool.
 */
#if defined(__APPLE__)
extern int64_t Lxml_47de03266bd41d3b; /* g_aw_nmods */
extern int64_t Lxml_5f00fba96bd41d3b; /* g_aw_nfuncs */
extern int64_t Lxml_c22abbc66bd41d3b; /* g_aw_valid */
extern uint8_t Lxml_97c78f2f6bd41d3b[]; /* g_aw_reachable, 4096 start */
extern int64_t aw_hostcc_root_id;

#define g_aw_nmods (Lxml_47de03266bd41d3b)
#define g_aw_nfuncs (Lxml_5f00fba96bd41d3b)
#define g_aw_valid_slot (Lxml_c22abbc66bd41d3b)
#define g_aw_reachable (Lxml_97c78f2f6bd41d3b)
#define g_aw_root_id (aw_hostcc_root_id)
#elif defined(_WIN32)
/* The live asm_wpo_thin.o (cookie 6532c5be) has array commons and no
 * scalar Lxml for nmods, nfuncs, valid, or root_id. Externs to the
 * Nov 5 edf5c0f6 names are undefined at the product link. These slots
 * stay in this twin. nfuncs remains 0, so reach is not published and
 * g_aw_valid stays 0; should_emit keeps functions. Do not change the
 * Linux #else map. PLATFORM: WINDOWS. */
static int64_t g_aw_nmods_win;
static int64_t g_aw_nfuncs_win;
static int64_t g_aw_valid_win;
static uint8_t g_aw_reachable_win[4096];
static int64_t g_aw_root_id_win = -1;

#define g_aw_nmods (g_aw_nmods_win)
#define g_aw_nfuncs (g_aw_nfuncs_win)
#define g_aw_valid_slot (g_aw_valid_win)
#define g_aw_reachable (g_aw_reachable_win)
#define g_aw_root_id (g_aw_root_id_win)
#else
extern int32_t Lxml_47de03266bd41d3b; /* g_aw_nmods */
extern int32_t Lxml_5f00fba96bd41d3b; /* g_aw_nfuncs */
extern int32_t Lxml_87e06f046bd41d3b; /* g_aw_valid */
extern uint8_t Lxml_97c78f2f6bd41d3b[]; /* g_aw_reachable, 4096 start */
extern int32_t Lxml_c22abbc66bd41d3b; /* g_aw_root_id */

#define g_aw_nmods (Lxml_47de03266bd41d3b)
#define g_aw_nfuncs (Lxml_5f00fba96bd41d3b)
#define g_aw_valid_slot (Lxml_87e06f046bd41d3b)
#define g_aw_reachable (Lxml_97c78f2f6bd41d3b)
#define g_aw_root_id (Lxml_c22abbc66bd41d3b)
#endif

void pipeline_asm_wpo_reach_clear(void);
int32_t pipeline_asm_wpo_dce_env_enabled(void);
int32_t pipeline_module_num_funcs(uint8_t *module);
int32_t pipeline_module_func_name_equal_at(uint8_t *m, int32_t fi, const char *name, int32_t name_len);
int32_t pipeline_module_main_func_index(uint8_t *module);
void pipeline_asm_wpo_set_entry(uint8_t *m);
void pipeline_asm_wpo_set_dep_ctx(uint8_t *c);
int32_t pipeline_asm_wpo_register_mod(uint8_t *m, uint8_t *a);
int32_t pipeline_dep_ctx_ndep(uint8_t *ctx);
uint8_t *pipeline_dep_ctx_module_at(uint8_t *ctx, int32_t j);
uint8_t *pipeline_dep_ctx_arena_at(uint8_t *ctx, int32_t j);
uint8_t *pipeline_asm_wpo_mod_slot(int32_t i);
int32_t pipeline_asm_wpo_register_func(uint8_t *m, int32_t fi);
int32_t pipeline_asm_wpo_func_id_of(uint8_t *m, int32_t fi);
int32_t asm_module_is_pipeline_selfhost(uint8_t *m);
int32_t asm_module_is_typeck_selfhost(uint8_t *m);
int32_t asm_module_is_backend_selfhost(uint8_t *m);
int32_t asm_module_is_driver_compile_selfhost(uint8_t *m);
int32_t pipeline_asm_wpo_is_user_program_entry(void);
int32_t pipeline_asm_wpo_is_user_single_file_pgo_entry(void);
int32_t pipeline_asm_wpo_user_main_func_id(void);
void pipeline_asm_wpo_build_reach(void);
void pipeline_asm_wpo_close_std_heap_helpers(void);
void pipeline_asm_wpo_reach_fixpoint_expand(void);
void pipeline_asm_wpo_mark_pgo_hot(void);
void pipeline_asm_wpo_mark_pgo_depth(void);

void pipeline_asm_wpo_reach_compute_for_elf(uint8_t *entry, uint8_t *entry_arena, uint8_t *ctx) {
  int32_t nf0;
  int32_t fi0;
  int32_t found_root;
  int32_t ndep;
  int32_t j;
  uint8_t *dm;
  uint8_t *da;
  int32_t mi;
  int32_t nm;
  int32_t fi;
  int32_t nf;
  int32_t fi2;
  int32_t main_ix;
  int32_t user_main;
  int32_t user_main2;
  int32_t user_main3;
  int32_t _r;
  int32_t _rf;

  pipeline_asm_wpo_reach_clear();
  if (entry == 0 || entry_arena == 0) {
    return;
  }
  if (pipeline_asm_wpo_dce_env_enabled() == 0) {
    return;
  }
  nf0 = pipeline_module_num_funcs(entry);
  fi0 = 0;
  found_root = 0;
  while (fi0 < nf0) {
    if (pipeline_module_func_name_equal_at(entry, fi0, "main", 4) != 0 ||
        pipeline_module_func_name_equal_at(entry, fi0, "entry", 5) != 0) {
      found_root = 1;
      break;
    }
    fi0 = fi0 + 1;
  }
  if (found_root == 0) {
    return;
  }
  pipeline_asm_wpo_set_entry(entry);
  pipeline_asm_wpo_set_dep_ctx(ctx);
  if (pipeline_asm_wpo_register_mod(entry, entry_arena) < 0) {
    return;
  }
  if (ctx != 0) {
    ndep = pipeline_dep_ctx_ndep(ctx);
    j = 0;
    while (j < ndep) {
      dm = pipeline_dep_ctx_module_at(ctx, j);
      da = pipeline_dep_ctx_arena_at(ctx, j);
      if (dm != 0 && da != 0 && dm != entry) {
        _r = pipeline_asm_wpo_register_mod(dm, da);
        (void)_r;
      }
      j = j + 1;
    }
  }
  mi = 0;
  while (mi < g_aw_nmods) {
    nm = pipeline_module_num_funcs(pipeline_asm_wpo_mod_slot(mi));
    fi = 0;
    while (fi < nm) {
      _rf = pipeline_asm_wpo_register_func(pipeline_asm_wpo_mod_slot(mi), fi);
      (void)_rf;
      fi = fi + 1;
    }
    mi = mi + 1;
  }
  nf = pipeline_module_num_funcs(entry);
  fi2 = 0;
  while (fi2 < nf) {
    if (pipeline_module_func_name_equal_at(entry, fi2, "entry", 5) != 0) {
      g_aw_root_id = pipeline_asm_wpo_func_id_of(entry, fi2);
      break;
    }
    fi2 = fi2 + 1;
  }
  if (g_aw_root_id < 0) {
    fi2 = 0;
    while (fi2 < nf) {
      if (pipeline_module_func_name_equal_at(entry, fi2, "main", 4) != 0) {
        g_aw_root_id = pipeline_asm_wpo_func_id_of(entry, fi2);
        break;
      }
      fi2 = fi2 + 1;
    }
  }
  if (g_aw_root_id < 0 && asm_module_is_pipeline_selfhost(entry) != 0) {
    fi2 = 0;
    while (fi2 < nf) {
      if (pipeline_module_func_name_equal_at(entry, fi2, "run_x_pipeline_impl", 19) != 0) {
        g_aw_root_id = pipeline_asm_wpo_func_id_of(entry, fi2);
        break;
      }
      fi2 = fi2 + 1;
    }
  }
  if (g_aw_root_id < 0 && asm_module_is_typeck_selfhost(entry) != 0) {
    fi2 = 0;
    while (fi2 < nf) {
      if (pipeline_module_func_name_equal_at(entry, fi2, "typeck_x_ast", 12) != 0) {
        g_aw_root_id = pipeline_asm_wpo_func_id_of(entry, fi2);
        break;
      }
      fi2 = fi2 + 1;
    }
  }
  if (g_aw_root_id < 0 && asm_module_is_backend_selfhost(entry) != 0) {
    fi2 = 0;
    while (fi2 < nf) {
      if (pipeline_module_func_name_equal_at(entry, fi2, "asm_codegen_ast", 15) != 0) {
        g_aw_root_id = pipeline_asm_wpo_func_id_of(entry, fi2);
        break;
      }
      fi2 = fi2 + 1;
    }
  }
  if (g_aw_root_id < 0 && asm_module_is_driver_compile_selfhost(entry) != 0) {
    fi2 = 0;
    while (fi2 < nf) {
      if (pipeline_module_func_name_equal_at(entry, fi2, "compile_dispatch_asm_backend", 28) != 0) {
        g_aw_root_id = pipeline_asm_wpo_func_id_of(entry, fi2);
        break;
      }
      fi2 = fi2 + 1;
    }
    if (g_aw_root_id < 0) {
      fi2 = 0;
      while (fi2 < nf) {
        if (pipeline_module_func_name_equal_at(entry, fi2, "run_compiler_full_x", 19) != 0) {
          g_aw_root_id = pipeline_asm_wpo_func_id_of(entry, fi2);
          break;
        }
        fi2 = fi2 + 1;
      }
    }
  }
  main_ix = pipeline_module_main_func_index(entry);
  if (g_aw_root_id < 0 && main_ix >= 0) {
    if (pipeline_module_func_name_equal_at(entry, main_ix, "main", 4) != 0) {
      g_aw_root_id = pipeline_asm_wpo_func_id_of(entry, main_ix);
    }
  }
  if (g_aw_root_id < 0 || g_aw_nfuncs <= 0) {
    return;
  }
  if (pipeline_asm_wpo_is_user_program_entry() != 0) {
    user_main = pipeline_asm_wpo_user_main_func_id();
    if (user_main >= 0) {
      g_aw_root_id = user_main;
    }
  } else if (pipeline_asm_wpo_is_user_single_file_pgo_entry() != 0) {
    user_main2 = pipeline_asm_wpo_user_main_func_id();
    if (user_main2 >= 0) {
      g_aw_root_id = user_main2;
    }
  }
  pipeline_asm_wpo_build_reach();
  pipeline_asm_wpo_close_std_heap_helpers();
  if (pipeline_asm_wpo_is_user_program_entry() != 0) {
    user_main3 = pipeline_asm_wpo_user_main_func_id();
    if (user_main3 >= 0) {
      g_aw_reachable[user_main3] = 1;
    }
  }
  pipeline_asm_wpo_reach_fixpoint_expand();
  g_aw_valid_slot = 1;
  pipeline_asm_wpo_mark_pgo_hot();
  pipeline_asm_wpo_mark_pgo_depth();
}
