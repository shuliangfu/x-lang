/* s368: Darwin tip typeck_check_call_arg_types.
 * typeck.x:13744 takes pipeline_dep_ctx_module_at when it is non-null.
 * The linked body (typeck_gen.c and the linux seed) then overwrites that
 * pointer with typeck_driver_dep_module_buf(dep) whenever the driver slot
 * is non-null. hello -E stamps fi in the real import (ctx slot 0, path
 * std.io.sync, func0 xlang_sys_read) and then scores driver slot 0
 * (std.io.core, func0 xlang_io_register) at the same fi. T001.
 * This twin is the .x body. It does not call the driver module buffer.
 * Do not re-fold s358-s366. Does not claim check green / L4 / STEP7.
 * PLATFORM: MACOS|DARWIN — official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

struct ast_Module;
struct ast_ASTArena;
struct ast_PipelineDepCtx;

int32_t pipeline_expr_call_resolved_func_index_at(struct ast_ASTArena *arena, int32_t expr_ref);
int32_t pipeline_expr_kind_ord_at(struct ast_ASTArena *arena, int32_t expr_ref);
int32_t pipeline_expr_method_call_num_args_at(struct ast_ASTArena *arena, int32_t expr_ref);
int32_t pipeline_expr_call_num_args_at(struct ast_ASTArena *arena, int32_t expr_ref);
int32_t pipeline_expr_call_resolved_dep_index_at(struct ast_ASTArena *arena, int32_t expr_ref);
struct ast_Module *pipeline_dep_ctx_module_at(struct ast_PipelineDepCtx *ctx, int32_t idx);
int32_t pipeline_module_func_num_generic_params_at(struct ast_Module *mod, int32_t fi);
int32_t pipeline_module_func_param_type_ref_at(struct ast_Module *mod, int32_t fi, int32_t ai);
int32_t pipeline_expr_method_call_arg_ref(struct ast_ASTArena *arena, int32_t expr_ref, int32_t ai);
int32_t pipeline_expr_call_arg_ref(struct ast_ASTArena *arena, int32_t expr_ref, int32_t ai);
int32_t typeck_expr_is_null_keyword(struct ast_ASTArena *arena, int32_t arg_ref);
int32_t pipeline_type_kind_ord_at(struct ast_ASTArena *arena, int32_t type_ref);
int32_t pipeline_expr_line_at(struct ast_ASTArena *arena, int32_t expr_ref);
int32_t pipeline_expr_col_at(struct ast_ASTArena *arena, int32_t expr_ref);
void driver_diagnostic_typeck_call_arg_type_mismatch(int32_t line, int32_t col);
int32_t typeck_type_is_free_type_param(struct ast_Module *mod, struct ast_ASTArena *arena, int32_t param_raw);
int32_t pipeline_expr_resolved_type_ref(struct ast_ASTArena *arena, int32_t arg_ref);
int32_t typeck_type_tree_has_free_type_param(struct ast_Module *mod, struct ast_ASTArena *arena,
                                            int32_t param_raw, int32_t depth);
int32_t typeck_generic_formal_matches_arg_type(struct ast_Module *mod, struct ast_ASTArena *arena,
                                              int32_t param_raw, int32_t arg_ty, int32_t depth);
int32_t typeck_get_dep_return_type_in_caller_arena_i32_i32_ASTArena_ptr_PipelineDepCtx_ptr_reti32(
    int32_t dep, int32_t param_raw, struct ast_ASTArena *arena, struct ast_PipelineDepCtx *ctx);
void typeck_coerce_init_array_vector_lit_to_decl(struct ast_Module *module, struct ast_ASTArena *arena,
                                                 int32_t arg_ref, int32_t pty, int32_t pty_kind, int32_t arg_kind);
void typeck_coerce_init_struct_lit_to_decl(struct ast_Module *module, struct ast_ASTArena *arena,
                                           int32_t arg_ref, int32_t pty);
void typeck_coerce_array_lit_struct_elems_to_decl(struct ast_Module *module, struct ast_ASTArena *arena,
                                                  int32_t arg_ref, int32_t pty);
int32_t typeck_overload_arg_param_score(struct ast_ASTArena *arena, int32_t expr_ref, int32_t ai,
                                       int32_t param_raw, int32_t dep, struct ast_PipelineDepCtx *ctx);
int32_t typeck_call_arg_repr_compatible_ok(struct ast_Module *mod, struct ast_ASTArena *arena,
                                          int32_t param_raw, int32_t arg_ref);
int32_t typeck_call_is_fmt_debug_print_any(struct ast_Module *mod, int32_t fi, int32_t dep,
                                          struct ast_PipelineDepCtx *ctx, int32_t num_args);

int32_t typeck_check_call_arg_types(struct ast_Module *module, struct ast_ASTArena *arena,
                                    int32_t expr_ref, struct ast_PipelineDepCtx *ctx) {
  int32_t num_args = 0;
  int32_t fi = 0;
  int32_t dep = 0;
  struct ast_Module *mod = 0;
  struct ast_Module *dm = 0;
  int32_t ai = 0;
  int32_t param_raw = 0;
  int32_t sc = 0;
  int32_t arg_ref = 0;
  int32_t line_a = 0;
  int32_t col_a = 0;
  int32_t n_gp = 0;
  int32_t arg_ty = 0;
  int32_t pty_c = 0;
  int32_t mapped_c = 0;
  if (module == 0 || arena == 0 || expr_ref <= 0) {
    return 0;
  }
  fi = pipeline_expr_call_resolved_func_index_at(arena, expr_ref);
  if (fi < 0) {
    return 0;
  }
  if (pipeline_expr_kind_ord_at(arena, expr_ref) == 49) {
    num_args = pipeline_expr_method_call_num_args_at(arena, expr_ref);
  } else {
    num_args = pipeline_expr_call_num_args_at(arena, expr_ref);
  }
  dep = pipeline_expr_call_resolved_dep_index_at(arena, expr_ref);
  mod = module;
  if (dep >= 0 && ctx != 0) {
    dm = pipeline_dep_ctx_module_at(ctx, dep);
    if (dm != 0) {
      mod = dm;
    }
  }
  n_gp = pipeline_module_func_num_generic_params_at(mod, fi);
  ai = 0;
  while (ai < num_args) {
    param_raw = pipeline_module_func_param_type_ref_at(mod, fi, ai);
    if (param_raw > 0) {
      if (pipeline_expr_kind_ord_at(arena, expr_ref) == 49) {
        arg_ref = pipeline_expr_method_call_arg_ref(arena, expr_ref, ai);
      } else {
        arg_ref = pipeline_expr_call_arg_ref(arena, expr_ref, ai);
      }
      if (arg_ref > 0 && typeck_expr_is_null_keyword(arena, arg_ref) != 0
          && pipeline_type_kind_ord_at(arena, param_raw) != 9) {
        line_a = pipeline_expr_line_at(arena, expr_ref);
        col_a = pipeline_expr_col_at(arena, expr_ref);
        driver_diagnostic_typeck_call_arg_type_mismatch(line_a, col_a);
        return -1;
      }
      if (n_gp > 0 && typeck_type_is_free_type_param(mod, arena, param_raw) != 0) {
        if (arg_ref <= 0) {
          line_a = pipeline_expr_line_at(arena, expr_ref);
          col_a = pipeline_expr_col_at(arena, expr_ref);
          driver_diagnostic_typeck_call_arg_type_mismatch(line_a, col_a);
          return -1;
        }
        ai = ai + 1;
        continue;
      }
      if (n_gp > 0 && arg_ref > 0) {
        arg_ty = pipeline_expr_resolved_type_ref(arena, arg_ref);
        if (arg_ty > 0
            && typeck_type_tree_has_free_type_param(mod, arena, param_raw, 0) != 0
            && typeck_generic_formal_matches_arg_type(mod, arena, param_raw, arg_ty, 0) != 0) {
          ai = ai + 1;
          continue;
        }
      }
      if (arg_ref > 0) {
        pty_c = param_raw;
        if (dep >= 0) {
          mapped_c = typeck_get_dep_return_type_in_caller_arena_i32_i32_ASTArena_ptr_PipelineDepCtx_ptr_reti32(
              dep, param_raw, arena, ctx);
          if (mapped_c > 0) {
            pty_c = mapped_c;
          }
        }
        typeck_coerce_init_array_vector_lit_to_decl(module, arena, arg_ref, pty_c,
                                                    pipeline_type_kind_ord_at(arena, pty_c),
                                                    pipeline_expr_kind_ord_at(arena, arg_ref));
        typeck_coerce_init_struct_lit_to_decl(module, arena, arg_ref, pty_c);
        typeck_coerce_array_lit_struct_elems_to_decl(module, arena, arg_ref, pty_c);
      }
      sc = typeck_overload_arg_param_score(arena, expr_ref, ai, param_raw, dep, ctx);
      if (sc < 0) {
        if (arg_ref > 0 && typeck_call_arg_repr_compatible_ok(mod, arena, param_raw, arg_ref) != 0) {
          ai = ai + 1;
          continue;
        }
        if (typeck_call_is_fmt_debug_print_any(mod, fi, dep, ctx, num_args) != 0) {
          ai = ai + 1;
          continue;
        }
        line_a = pipeline_expr_line_at(arena, expr_ref);
        col_a = pipeline_expr_col_at(arena, expr_ref);
        driver_diagnostic_typeck_call_arg_type_mismatch(line_a, col_a);
        return -1;
      }
    }
    ai = ai + 1;
  }
  return 0;
}

#endif
