/* s364: Darwin tip typeck_merge_dep_struct_layouts_into_entry substitutes
 * the alt module when the ctx slot has no layouts, then keeps a non-null
 * ctx arena. On arm64.x, di=1 has nsl=0 and a foreign arena; altm is the
 * module s363 just filled (CodegenOutBuf length tr=1, data tr=3 off=4).
 * glue_sync with the foreign arena rewrites data's offset to 8, and
 * typeck_dep_return_type_to_caller_arena maps raw 3 to caller ref 4
 * (scalar u8). Metrics then reports T001 gap 7. Pairing altm with its
 * own arena makes that check exit 0 (field tr 3 and 420). Authority:
 * src/typeck/typeck.x typeck_merge_dep_struct_layouts_into_entry.
 * The only delta from that body is the altar store below.
 * Does not retarget demoted callees. Does not claim check green / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

void *typeck_scratch64_slot(int32_t slot);
int32_t pipeline_dep_ctx_ndep(void *ctx);
void *pipeline_dep_ctx_module_at(void *ctx, int32_t di);
void *pipeline_dep_ctx_arena_at(void *ctx, int32_t di);
void *typeck_driver_dep_module_buf(int32_t di);
void *driver_dep_arena_buf(int32_t di);
int32_t pipeline_module_num_struct_layouts_at(void *mod);
void glue_sync_struct_layout_field_offsets_c(void *mod, void *arena);
int32_t pipeline_module_struct_layout_name_len(void *mod, int32_t k);
int32_t pipeline_module_struct_layout_num_fields(void *mod, int32_t k);
void pipeline_module_struct_layout_name_into(void *mod, int32_t k, void *buf);
int32_t typeck_entry_module_find_struct_layout_index(void *mod, void *name,
                                                    int32_t nlen);
int32_t pipeline_module_struct_layout_field_type_ref(void *mod, int32_t layout,
                                                    int32_t field);
int32_t pipeline_module_struct_layout_name_byte_at(void *mod, int32_t k,
                                                  int32_t i);
int32_t pipeline_module_struct_layout_soa_at(void *mod, int32_t k);
int32_t pipeline_module_struct_layout_alloc(void *mod);
void pipeline_module_struct_layout_reset_slot(void *mod, int32_t ni);
void pipeline_module_struct_layout_set_name(void *mod, int32_t ni, void *name,
                                           int32_t nlen);
int32_t typeck_dep_return_type_to_caller_arena(void *dep_arena, int32_t raw,
                                              void *caller_arena);
int32_t pipeline_module_struct_layout_field_name_len(void *mod, int32_t k,
                                                    int32_t j);
void pipeline_module_struct_layout_field_name_into(void *mod, int32_t k,
                                                  int32_t j, void *buf);
int32_t pipeline_module_struct_layout_field_offset_at(void *mod, int32_t k,
                                                     int32_t j);
void pipeline_module_struct_layout_set_field(void *mod, int32_t ni, int32_t j,
                                            void *name, int32_t nlen,
                                            int32_t tr, int32_t off);
void pipeline_module_struct_layout_set_field_align(void *mod, int32_t ni,
                                                  int32_t j, int32_t align);
int32_t pipeline_module_struct_layout_field_align_at(void *mod, int32_t k,
                                                    int32_t j);
void pipeline_module_struct_layout_set_num_fields(void *mod, int32_t ni,
                                                 int32_t nf);
void pipeline_module_struct_layout_set_allow_padding(void *mod, int32_t ni,
                                                    int32_t v);
int32_t pipeline_module_struct_layout_allow_padding_at(void *mod, int32_t k);
void pipeline_module_struct_layout_set_soa(void *mod, int32_t ni, int32_t v);
void pipeline_module_struct_layout_set_packed(void *mod, int32_t ni, int32_t v);
int32_t pipeline_module_struct_layout_packed_at(void *mod, int32_t k);

void typeck_merge_dep_struct_layouts_into_entry(void *mod, void *arena,
                                               void *ctx) {
  int32_t nd_merge = 0;
  int32_t di = 0;
  void *dm = 0;
  void *darena = 0;
  int32_t k = 0;
  int32_t nl = 0;
  int32_t nf_dep = 0;
  int32_t ex = 0;
  int32_t need = 0;
  int32_t weak_entry = 0;
  int32_t is_expr_nm = 0;
  int32_t ni = 0;
  int32_t j = 0;
  int32_t raw_fr = 0;
  int32_t mapped = 0;
  int32_t fnlen = 0;
  int32_t foff = 0;
  int32_t ndm_sl = 0;
  int32_t nfields_ex = 0;
  void *dep_nm_buf = typeck_scratch64_slot(9);
  void *fn_buf = typeck_scratch64_slot(10);
  if (ctx == 0) {
    return;
  }
  nd_merge = pipeline_dep_ctx_ndep(ctx);
  di = 0;
  while (di < nd_merge) {
    void *altm = 0;
    void *altar = 0;
    int32_t dm_nsl = 0;
    int32_t alt_nsl = 0;
    dm = pipeline_dep_ctx_module_at(ctx, di);
    darena = pipeline_dep_ctx_arena_at(ctx, di);
    altm = typeck_driver_dep_module_buf(di);
    altar = driver_dep_arena_buf(di);
    if (dm != 0) {
      dm_nsl = pipeline_module_num_struct_layouts_at(dm);
    }
    if (altm != 0) {
      alt_nsl = pipeline_module_num_struct_layouts_at(altm);
    }
    if (dm == 0 || (dm_nsl == 0 && alt_nsl > 0)) {
      dm = altm;
      /* Alt module's type refs live in the alt arena, not the empty
       * ctx slot's arena. */
      if (altar != 0) {
        darena = altar;
      }
    }
    if (darena == 0) {
      darena = altar;
    }
    if (dm == 0 || darena == 0) {
      di = di + 1;
      continue;
    }
    /* Skip the self copy. Still sync the dep's own offsets. */
    if (dm == mod) {
      glue_sync_struct_layout_field_offsets_c(dm, darena);
      di = di + 1;
      continue;
    }
    glue_sync_struct_layout_field_offsets_c(dm, darena);
    ndm_sl = pipeline_module_num_struct_layouts_at(dm);
    k = 0;
    while (k < ndm_sl) {
      nl = pipeline_module_struct_layout_name_len(dm, k);
      if (nl > 0 && nl <= 255) {
        nf_dep = pipeline_module_struct_layout_num_fields(dm, k);
        if (nf_dep > 64) {
          nf_dep = 64;
        }
        pipeline_module_struct_layout_name_into(dm, k, dep_nm_buf);
        ex = typeck_entry_module_find_struct_layout_index(mod, dep_nm_buf, nl);
        need = 0;
        if (ex < 0) {
          need = 1;
        } else {
          weak_entry = 0;
          nfields_ex = pipeline_module_struct_layout_num_fields(mod, ex);
          if (nfields_ex >= 2 &&
              pipeline_module_struct_layout_field_type_ref(mod, ex, 1) == 0) {
            weak_entry = 1;
          }
          is_expr_nm = 0;
          if (nl == 4) {
            if (pipeline_module_struct_layout_name_byte_at(dm, k, 0) == 69 &&
                pipeline_module_struct_layout_name_byte_at(dm, k, 1) == 120 &&
                pipeline_module_struct_layout_name_byte_at(dm, k, 2) == 112 &&
                pipeline_module_struct_layout_name_byte_at(dm, k, 3) == 114) {
              is_expr_nm = 1;
            }
          }
          if (nf_dep > nfields_ex || weak_entry != 0 || is_expr_nm != 0) {
            need = 1;
          }
          if (nf_dep > 0 && nf_dep >= nfields_ex && nfields_ex > 0) {
            need = 1;
          }
          if (pipeline_module_struct_layout_soa_at(dm, k) != 0 &&
              pipeline_module_struct_layout_soa_at(mod, ex) == 0) {
            need = 1;
          }
        }
        if (need != 0) {
          ni = ex;
          if (ex < 0) {
            ni = pipeline_module_struct_layout_alloc(mod);
            if (ni < 0) {
              k = k + 1;
              continue;
            }
          }
          pipeline_module_struct_layout_reset_slot(mod, ni);
          pipeline_module_struct_layout_set_name(mod, ni, dep_nm_buf, nl);
          j = 0;
          while (j < nf_dep) {
            raw_fr = pipeline_module_struct_layout_field_type_ref(dm, k, j);
            mapped = 0;
            if (raw_fr != 0) {
              mapped = typeck_dep_return_type_to_caller_arena(darena, raw_fr,
                                                             arena);
            }
            fnlen = pipeline_module_struct_layout_field_name_len(dm, k, j);
            pipeline_module_struct_layout_field_name_into(dm, k, j, fn_buf);
            foff = pipeline_module_struct_layout_field_offset_at(dm, k, j);
            pipeline_module_struct_layout_set_field(mod, ni, j, fn_buf, fnlen,
                                                   mapped, foff);
            pipeline_module_struct_layout_set_field_align(
                mod, ni, j,
                pipeline_module_struct_layout_field_align_at(dm, k, j));
            j = j + 1;
          }
          pipeline_module_struct_layout_set_num_fields(mod, ni, nf_dep);
          pipeline_module_struct_layout_set_allow_padding(
              mod, ni, pipeline_module_struct_layout_allow_padding_at(dm, k));
          pipeline_module_struct_layout_set_soa(
              mod, ni, pipeline_module_struct_layout_soa_at(dm, k));
          pipeline_module_struct_layout_set_packed(
              mod, ni, pipeline_module_struct_layout_packed_at(dm, k));
        }
      }
      k = k + 1;
    }
    di = di + 1;
  }
}

#endif
