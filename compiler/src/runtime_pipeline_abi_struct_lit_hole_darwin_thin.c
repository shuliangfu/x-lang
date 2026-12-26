/* PLATFORM: MACOS|DARWIN — struct-lit scalar field store.
 * A field read of a struct lit calls pipeline_asm_emit_struct_let_init_elf_c
 * with a home the caller already reserved. That body pushes the home,
 * emits the initializer, then pops and stores w0. A sub of two index-divs
 * leaves one unmatched 32-byte slot, so the pop reads that slot and the
 * store faults. A call of that sub leaves the same one hole: the counter
 * already sums the call arguments. Drop only that probed net before the pop.
 * A nested one-hole lit is stored by the same-TU walker, which never
 * enters this entry. Emit that lit through this rvalue entry so the
 * drop happens inside it. A literal nested lit stays on the old body.
 * The rvalue entry is the same store when it has to reserve its own home.
 * Every other lit, including a literal field, still calls
 * pipeline_asm_emit_struct_lit_fields_elf_c. Do not edit the .x.
 */
#include <stdint.h>

extern int32_t pipeline_expr_kind_ord_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_left_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_binop_right_ref_at(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_resolved_type_ref(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_struct_lit_num_fields(void *arena, int32_t expr_ref);
extern int32_t pipeline_expr_struct_lit_init_ref(void *arena, int32_t expr_ref, int32_t fi);
extern int32_t pipeline_expr_struct_lit_field_offset_at(void *arena, void *mod, int32_t expr_ref,
                                                       int32_t fi);
extern int32_t pipeline_expr_struct_lit_field_type_ref_at(void *arena, void *mod, int32_t expr_ref,
                                                         int32_t fi);
extern int32_t pipeline_expr_struct_lit_value_bytes(void *arena, void *mod, int32_t expr_ref);
extern int32_t pipeline_expr_struct_lit_type_name_len(void *arena, int32_t expr_ref);
extern void pipeline_expr_struct_lit_type_name_set(void *arena, int32_t expr_ref, uint8_t *name,
                                                  int32_t name_len);
extern int32_t pipeline_type_kind_ord_at(void *arena, int32_t type_ref);
extern int32_t pipeline_type_named_name_into(void *arena, int32_t type_ref, uint8_t *out);
extern int32_t asm_type_is_simd_vector_spelling(void *arena, int32_t type_ref);
extern int32_t glue_struct_lit_field_store_sz(void *arena, int32_t expr_ref, int32_t fi);
extern void *glue_emit_module_from_ctx(void *ctx);
extern void *pipeline_asm_emit_module_ref_c(void);
extern int32_t pipe_asm_ctx_off_next_offset(void);
extern int32_t pipe_load_i32_le(void *p, int32_t off);
extern void pipe_store_i32_le(void *p, int32_t off, int32_t v);
extern int32_t pipeline_asm_emit_struct_lit_fields_elf_c(void *arena, void *elf_ctx, int32_t expr_ref,
                                                        void *ctx, int32_t ta, int32_t stack_slot_off);
extern int32_t pipeline_asm_emit_expr_elf_rec(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                             int32_t ta);
extern int32_t s476_index_expr_hole_units_c(void *arena, int32_t expr_ref);
extern int32_t backend_enc_call_stack_cleanup_arch(void *elf_ctx, int32_t nbytes, int32_t ta);
extern int32_t backend_enc_lea_rbp_to_rax_arch(void *elf_ctx, int32_t offset, int32_t ta);
extern int32_t backend_enc_mov_rax_to_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_push_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_pop_rbx_arch(void *elf_ctx, int32_t ta);
extern int32_t backend_enc_store_rax_to_rbx_offset_arch(void *elf_ctx, int32_t offset, int32_t store_size,
                                                       int32_t ta);
extern int32_t backend_enc_load_rbp_to_rax_arch(void *elf_ctx, int32_t offset, int32_t ta);
extern int32_t backend_enc_load_rbp_to_rbx_arch(void *elf_ctx, int32_t offset, int32_t ta);

static void s493_stamp_named(void *arena, int32_t lit_ref) {
    uint8_t buf[256];
    int32_t ty;
    int32_t nlen;
    int32_t k;

    if (arena == 0 || lit_ref <= 0) {
        return;
    }
    if (pipeline_expr_struct_lit_type_name_len(arena, lit_ref) > 0) {
        return;
    }
    ty = pipeline_expr_resolved_type_ref(arena, lit_ref);
    if (ty <= 0) {
        return;
    }
    k = pipeline_type_kind_ord_at(arena, ty);
    if (k != 8) {
        return;
    }
    nlen = pipeline_type_named_name_into(arena, ty, buf);
    if (nlen <= 0 || nlen > 255) {
        return;
    }
    pipeline_expr_struct_lit_type_name_set(arena, lit_ref, buf, nlen);
}

/* 1 when every field is a scalar store and one init leaves exactly one hole. */
static int32_t s493_scalar_hole1(void *arena, void *mod, int32_t expr_ref, int32_t nf, int32_t *irefs,
                                int32_t *offs, int32_t *szs, int32_t *holes) {
    int32_t fi;
    int32_t saw;
    int32_t iref;
    int32_t iko;
    int32_t fsz;
    int32_t foff;
    int32_t fty;
    int32_t tk;
    int32_t hole;
    int32_t saw_field;
    int32_t saw_var;
    int32_t saw_add;

    saw = 0;
    saw_field = 0;
    saw_var = 0;
    saw_add = 0;
    fi = 0;
    while (fi < nf) {
        iref = pipeline_expr_struct_lit_init_ref(arena, expr_ref, fi);
        if (iref <= 0) {
            return 0;
        }
        iko = pipeline_expr_kind_ord_at(arena, iref);
        /* Binds, indexes, and methods stay on the existing body.
         * A call is a scalar store when the hole counter below is 0 or 1.
         * A nested lit is taken only when that lit itself is the narrow
         * one-hole scalar. Its own emit drops the hole, so this field's
         * hole stays 0. PLATFORM: MACOS|DARWIN. */
        if (iko == 45) {
            int32_t nn;
            int32_t nrefs[64];
            int32_t noffs[64];
            int32_t nszs[64];
            int32_t nholes[64];

            nn = pipeline_expr_struct_lit_num_fields(arena, iref);
            if (nn < 1 || nn > 64) {
                return 0;
            }
            if (s493_scalar_hole1(arena, mod, iref, nn, nrefs, noffs, nszs, nholes) != 1) {
                return 0;
            }
            saw = 1;
        } else if (iko == 44) {
            /* FIELD init. The egg calls pipeline_asm_emit_expr_elf_rec
             * in the same TU, which s295 rewrote to the loser, and that
             * loser returns -1. This twin calls the winner rec. A VAR
             * next to the field stays here too. Index, array-lit, and
             * method inits still fall through. PLATFORM: MACOS|DARWIN. */
            saw_field = 1;
        } else if (iko == 3) {
            saw_var = 1;
        } else if (iko == 4) {
            /* ADD init. The egg stores the struct address into the
             * first field, so `pos: end_pos + 1` becomes `&lit`, and
             * a later add copies the previous field. emit_expr of the
             * add is the sum. FIELD + CALL stays on the egg: emit_expr
             * CG002s on that shape. PLATFORM: MACOS|DARWIN. */
            int32_t add_l;
            int32_t add_lk;
            int32_t add_r;
            int32_t add_rk;

            add_l = pipeline_expr_binop_left_ref_at(arena, iref);
            add_lk = 0;
            if (add_l > 0) {
                add_lk = pipeline_expr_kind_ord_at(arena, add_l);
            }
            add_r = 0;
            add_rk = 0;
            if (add_lk == 44) {
                add_r = pipeline_expr_binop_right_ref_at(arena, iref);
                if (add_r > 0) {
                    add_rk = pipeline_expr_kind_ord_at(arena, add_r);
                }
            }
            if (add_lk == 44 && add_rk == 48) {
                return 0;
            }
            saw_add = 1;
        } else if (iko == 46 || iko == 47 || iko == 49) {
            return 0;
        }
        fsz = glue_struct_lit_field_store_sz(arena, expr_ref, fi);
        if (fsz <= 0 || fsz > 8) {
            return 0;
        }
        fty = 0;
        if (mod != 0) {
            fty = pipeline_expr_struct_lit_field_type_ref_at(arena, mod, expr_ref, fi);
        }
        if (fty > 0) {
            tk = pipeline_type_kind_ord_at(arena, fty);
            if (tk == 10 || tk == 13) {
                return 0;
            }
            if (tk == 8) {
                if (asm_type_is_simd_vector_spelling(arena, fty) != 0) {
                    return 0;
                }
            }
        }
        hole = s476_index_expr_hole_units_c(arena, iref);
        if (hole < 0 || hole > 1) {
            return 0;
        }
        foff = 0;
        if (mod != 0) {
            foff = pipeline_expr_struct_lit_field_offset_at(arena, mod, expr_ref, fi);
        }
        if (foff < 0) {
            foff = 0;
        }
        if (foff > 4096) {
            return 0;
        }
        irefs[fi] = iref;
        offs[fi] = foff;
        szs[fi] = fsz;
        holes[fi] = hole;
        if (hole == 1) {
            saw = 1;
        }
        fi = fi + 1;
    }
    /* A FIELD init takes this twin even when no index left a hole.
     * An ADD init does too: the egg writes the struct address into
     * that field. A VAR with no FIELD and no ADD stays on the egg,
     * including a VAR next to a one-hole index.
     * PLATFORM: MACOS|DARWIN. */
    if (saw_field != 0 || saw_add != 0) {
        return 1;
    }
    if (saw_var != 0) {
        return 0;
    }
    return saw;
}

/* home_in >= 0 is the caller's slot. Negative reserves a new arm64 home. */
static int32_t s493_emit_scalar(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx, int32_t ta,
                               void *mod, int32_t nf, int32_t *irefs, int32_t *offs, int32_t *szs,
                               int32_t *holes, int32_t home_in) {
    int32_t nbytes;
    int32_t reserve;
    int32_t noff;
    int32_t home;
    int32_t fi;
    int32_t r;
    int32_t end;
    int32_t pushed;

    r = 0;
    nbytes = 0;
    if (mod != 0) {
        nbytes = pipeline_expr_struct_lit_value_bytes(arena, mod, expr_ref);
    }
    if (nbytes <= 0) {
        nbytes = 8;
    }
    if (nbytes > 4096) {
        return -1;
    }
    if (home_in >= 0) {
        home = home_in;
    } else {
        reserve = (nbytes + 7) & ~7;
        if (reserve < 8) {
            reserve = 8;
        }
        noff = pipe_asm_ctx_off_next_offset();
        home = pipe_load_i32_le(ctx, noff);
        if ((home & 7) != 0) {
            home = (home + 7) & ~7;
        }
        /* Arm64 homes the slot at the aligned cursor. x86 moves home to the end. */
        if (ta == 1) {
            pipe_store_i32_le(ctx, noff, home + reserve);
        } else {
            home = home + reserve;
            pipe_store_i32_le(ctx, noff, home);
        }
    }
    if (home < 0) {
        return -1;
    }
    pushed = 0;
    if (backend_enc_lea_rbp_to_rax_arch(elf_ctx, home, ta) != 0) {
        return -1;
    }
    if (backend_enc_mov_rax_to_rbx_arch(elf_ctx, ta) != 0) {
        return -1;
    }
    if (backend_enc_push_rbx_arch(elf_ctx, ta) != 0) {
        return -1;
    }
    pushed = 1;
    fi = 0;
    while (fi < nf) {
        r = pipeline_asm_emit_expr_elf_rec(arena, elf_ctx, irefs[fi], ctx, ta);
        if (r != 0) {
            break;
        }
        /* One hole is the probed net: the sub, or a call of that sub. */
        if (holes[fi] == 1) {
            if (backend_enc_call_stack_cleanup_arch(elf_ctx, 32, ta) != 0) {
                r = -1;
                break;
            }
        }
        if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
            r = -1;
            break;
        }
        if (backend_enc_push_rbx_arch(elf_ctx, ta) != 0) {
            r = -1;
            break;
        }
        if (backend_enc_store_rax_to_rbx_offset_arch(elf_ctx, offs[fi], szs[fi], ta) != 0) {
            r = -1;
            break;
        }
        end = offs[fi] + szs[fi];
        if (end > nbytes) {
            nbytes = end;
        }
        fi = fi + 1;
        r = 0;
    }
    if (pushed != 0) {
        if (backend_enc_pop_rbx_arch(elf_ctx, ta) != 0) {
            return -1;
        }
    }
    if (r != 0) {
        return -1;
    }
    if (nbytes <= 8) {
        if (backend_enc_load_rbp_to_rax_arch(elf_ctx, home, ta) != 0) {
            return -1;
        }
        return 0;
    }
    if (nbytes <= 16) {
        if (backend_enc_load_rbp_to_rax_arch(elf_ctx, home, ta) != 0) {
            return -1;
        }
        if (ta == 1) {
            if (backend_enc_load_rbp_to_rbx_arch(elf_ctx, home + 8, ta) != 0) {
                return -1;
            }
        }
        return 0;
    }
    if (backend_enc_lea_rbp_to_rax_arch(elf_ctx, home, ta) != 0) {
        return -1;
    }
    return 0;
}

static int32_t s493_try(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx, int32_t ta,
                       int32_t home_in) {
    int32_t nf;
    int32_t irefs[64];
    int32_t offs[64];
    int32_t szs[64];
    int32_t holes[64];
    void *mod;

    if (ta != 1 || ctx == 0) {
        return 0;
    }
    s493_stamp_named(arena, expr_ref);
    mod = glue_emit_module_from_ctx(ctx);
    if (mod == 0) {
        mod = pipeline_asm_emit_module_ref_c();
    }
    nf = pipeline_expr_struct_lit_num_fields(arena, expr_ref);
    if (nf < 1 || nf > 64) {
        return 0;
    }
    if (s493_scalar_hole1(arena, mod, expr_ref, nf, irefs, offs, szs, holes) != 1) {
        return 0;
    }
    if (s493_emit_scalar(arena, elf_ctx, expr_ref, ctx, ta, mod, nf, irefs, offs, szs, holes,
                        home_in) != 0) {
        return -1;
    }
    return 1;
}

int32_t pipeline_asm_emit_struct_lit_elf_c(void *arena, void *elf_ctx, int32_t expr_ref, void *ctx,
                                          int32_t ta) {
    int32_t ko;
    int32_t took;

    if (arena == 0 || elf_ctx == 0 || expr_ref <= 0) {
        return -1;
    }
    ko = pipeline_expr_kind_ord_at(arena, expr_ref);
    if (ko != 45) {
        return -1;
    }
    /* Negative home: reserve inside the scalar path. */
    took = s493_try(arena, elf_ctx, expr_ref, ctx, ta, -1);
    if (took == 1) {
        return 0;
    }
    if (took < 0) {
        return -1;
    }
    return pipeline_asm_emit_struct_lit_fields_elf_c(arena, elf_ctx, expr_ref, ctx, ta, -1);
}

int32_t pipeline_asm_emit_struct_let_init_elf_c(void *arena, void *elf_ctx, int32_t init_ref,
                                               void *ctx, int32_t ta, int32_t stack_slot_off) {
    int32_t ko;
    int32_t took;

    if (arena == 0 || elf_ctx == 0 || init_ref <= 0) {
        return -1;
    }
    ko = pipeline_expr_kind_ord_at(arena, init_ref);
    if (ko != 45) {
        return -1;
    }
    /* The field materializer passes the home it already reserved.
     * A negative slot, including dest-in-rbx, stays on the old body. */
    if (stack_slot_off >= 0) {
        took = s493_try(arena, elf_ctx, init_ref, ctx, ta, stack_slot_off);
        if (took == 1) {
            return 0;
        }
        if (took < 0) {
            return -1;
        }
    }
    return pipeline_asm_emit_struct_lit_fields_elf_c(arena, elf_ctx, init_ref, ctx, ta,
                                                    stack_slot_off);
}
