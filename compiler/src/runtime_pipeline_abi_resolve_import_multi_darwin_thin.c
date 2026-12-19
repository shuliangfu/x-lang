/* s365: Darwin tip xlang_resolve_import_file_path_multi.
 * entry_dir stays the main file directory (compiler/src). An undotted
 * import("codegen_outbuf") from compiler/src/codegen/codegen.x is sought
 * as compiler/src/codegen_outbuf.x and as a sibling of src/. The file is
 * compiler/src/codegen/codegen_outbuf.x. After the existing sibling scan,
 * try entry_dir/<subdir>/<name>.x. Do not add a -L root. Do not move
 * entry_dir. Authority: runtime_pipeline_abi.x multi + this one fallback.
 * Does not claim check green / STEP7.
 * PLATFORM: Darwin official first-wins / LINK_WINNERS. */
#include <stdint.h>

#if defined(__APPLE__)

int32_t xlang_import_path_is_file_path(uint8_t *import_path);
void xlang_resolve_file_import_path(uint8_t *entry_dir, uint8_t *import_path,
                                   uint8_t *path, int64_t path_size);
int32_t pipe_path_readable(uint8_t *path);
void pipe_cstr_copy(uint8_t *dst, int32_t cap, uint8_t *src);
uint8_t *pipe_load_ptr_slot(uint8_t *base, int32_t index);
void xlang_import_path_to_file_path(uint8_t *root, uint8_t *import_path,
                                   uint8_t *path, int64_t path_size);
int32_t pipe_cstr_has_char(uint8_t *s, int32_t ch);
int32_t pipe_cstr_len(uint8_t *s);
void pipe_write_nested_name_x(uint8_t *path, int32_t cap, uint8_t *root,
                             uint8_t *import_path);
int32_t pipe_write_root_dotted_imp(uint8_t *path, int32_t cap, uint8_t *root,
                                  uint8_t *import_path);
void pipe_append_suffix(uint8_t *path, int32_t cap, int32_t off, uint8_t *suffix);
uint8_t *pipe_dir_tail(uint8_t *entry_dir);
uint8_t *pipe_strip_prefix_seg(uint8_t *import_path, uint8_t *tail);
void xlang_resolve_import_sibling_scan(uint8_t *entry_dir, uint8_t *import_path,
                                      uint8_t *path, int32_t cap);
uint8_t *xlang_fmt_opendir(uint8_t *dir);
uint8_t *xlang_fmt_readdir_name(uint8_t *dir);
void xlang_fmt_closedir(uint8_t *dir);

static int32_t s365_join2(uint8_t *dst, int32_t cap, uint8_t *a, uint8_t *b) {
  int32_t n = 0;
  int32_t i = 0;
  if (dst == 0 || a == 0 || b == 0 || cap < 4) {
    return 0;
  }
  while (n < cap - 1) {
    uint8_t c = a[i];
    if (c == 0) {
      break;
    }
    dst[n] = c;
    n = n + 1;
    i = i + 1;
  }
  if (n >= cap - 1) {
    dst[0] = 0;
    return 0;
  }
  dst[n] = 47;
  n = n + 1;
  i = 0;
  while (n < cap - 1) {
    uint8_t c = b[i];
    if (c == 0) {
      break;
    }
    dst[n] = c;
    n = n + 1;
    i = i + 1;
  }
  if (b[i] != 0) {
    dst[0] = 0;
    return 0;
  }
  dst[n] = 0;
  return 1;
}

/* entry/<subdir>/<name>.x when the name has no dot. Leave path alone
 * until a readable candidate exists, so a miss keeps the prior diag path. */
static void s365_entry_subdir_name_x(uint8_t *entry_dir, uint8_t *import_path,
                                    uint8_t *path, int32_t cap) {
  uint8_t *dir = 0;
  int32_t guard = 0;
  if (entry_dir == 0 || import_path == 0 || path == 0 || cap < 16) {
    return;
  }
  if (entry_dir[0] == 0 || import_path[0] == 0) {
    return;
  }
  if (pipe_cstr_has_char(import_path, 46) != 0) {
    return;
  }
  if (pipe_path_readable(path) != 0) {
    return;
  }
  dir = xlang_fmt_opendir(entry_dir);
  if (dir == 0) {
    return;
  }
  while (guard < 100000) {
    uint8_t *dn = 0;
    uint8_t probe[512];
    uint8_t trial[512];
    uint8_t *child = 0;
    guard = guard + 1;
    dn = xlang_fmt_readdir_name(dir);
    if (dn == 0) {
      break;
    }
    if (dn[0] == 46) {
      continue;
    }
    if (s365_join2(probe, 512, entry_dir, dn) == 0) {
      continue;
    }
    child = xlang_fmt_opendir(probe);
    if (child == 0) {
      continue;
    }
    xlang_fmt_closedir(child);
    if (s365_join2(trial, 512, probe, import_path) == 0) {
      continue;
    }
    if (pipe_cstr_len(trial) + 2 >= 512) {
      continue;
    }
    {
      int32_t n = pipe_cstr_len(trial);
      trial[n] = 46;
      trial[n + 1] = 120;
      trial[n + 2] = 0;
    }
    if (pipe_path_readable(trial) != 0) {
      pipe_cstr_copy(path, cap, trial);
      break;
    }
  }
  xlang_fmt_closedir(dir);
}

void xlang_resolve_import_file_path_multi(uint8_t *lib_roots, int32_t n_lib_roots,
                                         uint8_t *entry_dir, uint8_t *import_path,
                                         uint8_t *path, int64_t path_size) {
  int32_t cap = 0;
  int32_t r = 0;
  if (path == 0) {
    return;
  }
  if (path_size == 0) {
    return;
  }
  if (import_path == 0) {
    path[0] = 0;
    return;
  }
  cap = (int32_t)path_size;
  if (cap <= 0) {
    return;
  }
  if (xlang_import_path_is_file_path(import_path) != 0) {
    xlang_resolve_file_import_path(entry_dir, import_path, path, path_size);
    if (pipe_path_readable(path) != 0) {
      return;
    }
    if (import_path[0] != 47) {
      pipe_cstr_copy(path, cap, import_path);
      if (pipe_path_readable(path) != 0) {
        return;
      }
    }
  }
  while (r < n_lib_roots) {
    uint8_t *lib_root = 0;
    uint8_t *use_root = 0;
    uint8_t dot[2];
    dot[0] = 46;
    dot[1] = 0;
    if (lib_roots != 0) {
      lib_root = pipe_load_ptr_slot(lib_roots, r);
    }
    use_root = lib_root;
    if (use_root == 0) {
      use_root = dot;
    } else if (use_root[0] == 0) {
      use_root = dot;
    }
    xlang_import_path_to_file_path(use_root, import_path, path, path_size);
    if (pipe_path_readable(path) != 0) {
      return;
    }
    if (pipe_cstr_has_char(import_path, 46) == 0) {
      if (path_size >= 16) {
        int32_t n = pipe_cstr_len(import_path);
        if (n > 0 && n < 64) {
          pipe_write_nested_name_x(path, cap, use_root, import_path);
          if (pipe_path_readable(path) != 0) {
            return;
          }
        }
      }
    } else if (path_size >= 16) {
      int32_t off = pipe_write_root_dotted_imp(path, cap, use_root, import_path);
      uint8_t modx[8];
      modx[0] = 47;
      modx[1] = 109;
      modx[2] = 111;
      modx[3] = 100;
      modx[4] = 46;
      modx[5] = 120;
      modx[6] = 0;
      if (off + 8 <= cap) {
        pipe_append_suffix(path, cap, off, modx);
        if (pipe_path_readable(path) != 0) {
          return;
        }
      }
      xlang_import_path_to_file_path(use_root, import_path, path, path_size);
      if (pipe_path_readable(path) != 0) {
        return;
      }
    }
    r = r + 1;
  }
  if (entry_dir != 0 && entry_dir[0] != 0) {
    if (pipe_cstr_has_char(import_path, 46) == 0) {
      int32_t off2 = pipe_write_root_dotted_imp(path, cap, entry_dir, import_path);
      uint8_t dx[4];
      dx[0] = 46;
      dx[1] = 120;
      dx[2] = 0;
      pipe_append_suffix(path, cap, off2, dx);
      if (pipe_path_readable(path) != 0) {
        return;
      }
    } else if (path_size >= 16) {
      uint8_t *tail = pipe_dir_tail(entry_dir);
      uint8_t *eff = pipe_strip_prefix_seg(import_path, tail);
      int32_t off3 = pipe_write_root_dotted_imp(path, cap, entry_dir, eff);
      uint8_t dx2[4];
      uint8_t modx2[8];
      dx2[0] = 46;
      dx2[1] = 120;
      dx2[2] = 0;
      if (off3 + 3 <= cap) {
        pipe_append_suffix(path, cap, off3, dx2);
        if (pipe_path_readable(path) != 0) {
          return;
        }
      }
      modx2[0] = 47;
      modx2[1] = 109;
      modx2[2] = 111;
      modx2[3] = 100;
      modx2[4] = 46;
      modx2[5] = 120;
      modx2[6] = 0;
      if (off3 + 8 <= cap) {
        pipe_append_suffix(path, cap, off3, modx2);
        if (pipe_path_readable(path) != 0) {
          return;
        }
      }
    }
  }
  xlang_resolve_import_sibling_scan(entry_dir, import_path, path, cap);
  s365_entry_subdir_name_x(entry_dir, import_path, path, cap);
}

#endif
