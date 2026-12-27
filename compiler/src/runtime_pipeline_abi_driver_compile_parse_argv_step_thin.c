/* Host-gcc twin of driver_compile_argv_copy_path_c and
 * driver_compile_parse_argv_step_c (rt_compile.x).
 *
 * Windows typool sizes u8[512] as 8 when it computes the next field
 * offset, then indexes the array inline at the field base. The live
 * copy_path T (e304768be, 0x14021ce00) does:
 *   add $0x8,%rax; mov %eax,(%rbx)
 * so path_len lands at +8 and smashes the path. The step writes the
 * -o value at state+0x10 and out_path_len at +0x18. The s233 host-cc
 * impl reads path_len at 0x200, sees 0, and returns 1. driver_run_compiler_full
 * then exits 1 with no diagnostic, so every L2 probe is rc=1 and an
 * empty log.
 *
 * This twin writes the real RtCompileState layout (1728 bytes, no
 * padding). copy_path copies at most 511 bytes and does not store a
 * trailing NUL. The step matches rt_compile.x: target-cpu cap is 64,
 * and parse_saw_target_cpu is set before get_argv. Docs-only .x.
 * PLATFORM: WINDOWS — Darwin and Linux keep their typool bodies.
 * Do not edit the .x, the L2 matrix, or the argv7 patch for this miss.
 */
#include <stdint.h>

enum { OFF_PATH_BUF = 0x0 };
enum { OFF_PATH_LEN = 0x200 };
enum { OFF_OUT_PATH_BUF = 0x204 };
enum { OFF_OUT_PATH_LEN = 0x404 };
enum { OFF_USE_ASM_BACKEND = 0x408 };
enum { OFF_TARGET_ARCH = 0x40c };
enum { OFF_TARGET_BUF = 0x410 };
enum { OFF_TARGET_LEN = 0x610 };
enum { OFF_OPT_LEVEL_BUF = 0x614 };
enum { OFF_OPT_LEVEL_LEN = 0x61c };
enum { OFF_USE_LTO = 0x620 };
enum { OFF_BACKEND_ASM_EXPLICIT = 0x624 };
enum { OFF_PARSE_SAW_TARGET = 0x62c };
enum { OFF_TARGET_CPU_BUF = 0x630 };
enum { OFF_TARGET_CPU_LEN = 0x6b0 };
enum { OFF_PRINT_TARGET_CPU = 0x6b8 };
enum { OFF_PARSE_SAW_TARGET_CPU = 0x6bc };

extern int32_t driver_get_argv_i(int32_t argc, uint8_t **argv, int32_t i,
                                 uint8_t *buf, int32_t max);
extern int32_t driver_compile_argv_next_is_value_c(int32_t argc, uint8_t **argv,
                                                   int32_t i, uint8_t *arg_buf,
                                                   int32_t arg_cap);
extern int32_t drv_eq_minus_o(uint8_t *buf, int32_t len);
extern int32_t drv_eq_minus_L(uint8_t *buf, int32_t len);
extern int32_t drv_eq_minus_O(uint8_t *buf, int32_t len);
extern int32_t drv_eq_flto(uint8_t *buf, int32_t len);
extern int32_t drv_eq_minus_freestanding(uint8_t *buf, int32_t len);
extern int32_t drv_eq_legacy_f32_abi(uint8_t *buf, int32_t len);
extern int32_t drv_eq_fsanitize_address(uint8_t *buf, int32_t len);
extern int32_t drv_eq_minus_backend(uint8_t *buf, int32_t len);
extern int32_t drv_eq_minus_target(uint8_t *buf, int32_t len);
extern int32_t drv_eq_minus_target_cpu(uint8_t *buf, int32_t len);
extern int32_t drv_eq_print_target_cpu(uint8_t *buf, int32_t len);
extern int32_t drv_eq_asm_word(uint8_t *buf, int32_t len);
extern int32_t drv_eq_c_word(uint8_t *buf, int32_t len);
extern int32_t drv_path_ends_x(uint8_t *buf, int32_t len);
extern int32_t drv_target_has_arm(uint8_t *buf, int32_t len);
extern void driver_compile_append_lib_root_c(void *state, uint8_t *path, int32_t len);
extern void driver_compile_argv_set_use_freestanding_c(void *state);
extern void driver_compile_argv_set_legacy_f32_abi_c(void);
extern void driver_sanitize_address_set(int32_t on);

static int32_t *field_i32(uint8_t *p, int32_t off) {
  return (int32_t *)(p + off);
}

/* Copy at most 511 bytes into path_buf and store the count at path_len.
 * No trailing NUL. Early returns leave path_len untouched.
 * PLATFORM: WINDOWS. */
void driver_compile_argv_copy_path_c(void *state, uint8_t *arg_buf, int32_t plen) {
  uint8_t *p;
  int32_t n;
  int32_t k;

  if (state == 0)
    return;
  if (arg_buf == 0)
    return;
  if (plen <= 0)
    return;
  n = plen;
  if (n > 511)
    n = 511;
  p = (uint8_t *)state;
  k = 0;
  while (k < n) {
    p[OFF_PATH_BUF + k] = arg_buf[k];
    k = k + 1;
  }
  *field_i32(p, OFF_PATH_LEN) = n;
}

/* One argv slot. Returns the next index. Flag arms that lack a value
 * fall through, matching rt_compile.x. PLATFORM: WINDOWS. */
int32_t driver_compile_parse_argv_step_c(int32_t argc, uint8_t **argv, void *state,
                                         int32_t i, uint8_t *arg_buf, int32_t arg_cap) {
  int32_t len;
  int32_t olen;
  int32_t llen;
  int32_t vlen;
  int32_t tlen;
  uint8_t *p;

  if (state == 0)
    return i + 1;
  if (arg_buf == 0)
    return i + 1;
  if (arg_cap <= 0)
    return i + 1;
  p = (uint8_t *)state;
  len = driver_get_argv_i(argc, argv, i, arg_buf, arg_cap);
  if (len < 0)
    return i + 1;
  if (drv_eq_minus_o(arg_buf, len) != 0) {
    if (i + 1 < argc) {
      if (driver_compile_argv_next_is_value_c(argc, argv, i, arg_buf, arg_cap) == 0)
        return i + 1;
      olen = driver_get_argv_i(argc, argv, i + 1, p + OFF_OUT_PATH_BUF, 512);
      if (olen >= 0)
        *field_i32(p, OFF_OUT_PATH_LEN) = olen;
      return i + 2;
    }
  }
  if (drv_eq_minus_L(arg_buf, len) != 0) {
    if (i + 1 < argc) {
      if (driver_compile_argv_next_is_value_c(argc, argv, i, arg_buf, arg_cap) == 0)
        return i + 1;
      llen = driver_get_argv_i(argc, argv, i + 1, arg_buf, arg_cap);
      if (llen >= 0)
        driver_compile_append_lib_root_c(state, arg_buf, llen);
      return i + 2;
    }
  }
  if (drv_eq_minus_O(arg_buf, len) != 0) {
    if (i + 1 < argc) {
      if (driver_compile_argv_next_is_value_c(argc, argv, i, arg_buf, arg_cap) == 0)
        return i + 1;
      olen = driver_get_argv_i(argc, argv, i + 1, p + OFF_OPT_LEVEL_BUF, 8);
      if (olen >= 0)
        *field_i32(p, OFF_OPT_LEVEL_LEN) = olen;
      return i + 2;
    }
  }
  if (drv_eq_flto(arg_buf, len) != 0) {
    *field_i32(p, OFF_USE_LTO) = 1;
    return i + 1;
  }
  if (drv_eq_minus_freestanding(arg_buf, len) != 0) {
    driver_compile_argv_set_use_freestanding_c(state);
    return i + 1;
  }
  if (drv_eq_legacy_f32_abi(arg_buf, len) != 0) {
    driver_compile_argv_set_legacy_f32_abi_c();
    return i + 1;
  }
  if (drv_eq_fsanitize_address(arg_buf, len) != 0) {
    driver_sanitize_address_set(1);
    return i + 1;
  }
  if (drv_eq_minus_backend(arg_buf, len) != 0) {
    if (i + 1 < argc) {
      if (driver_compile_argv_next_is_value_c(argc, argv, i, arg_buf, arg_cap) == 0)
        return i + 1;
      vlen = driver_get_argv_i(argc, argv, i + 1, arg_buf, arg_cap);
      if (vlen >= 0) {
        if (drv_eq_asm_word(arg_buf, vlen) != 0) {
          *field_i32(p, OFF_USE_ASM_BACKEND) = 1;
          *field_i32(p, OFF_BACKEND_ASM_EXPLICIT) = 1;
        }
        if (drv_eq_c_word(arg_buf, vlen) != 0) {
          *field_i32(p, OFF_USE_ASM_BACKEND) = 0;
          *field_i32(p, OFF_BACKEND_ASM_EXPLICIT) = 0;
        }
      }
      return i + 2;
    }
  }
  if (drv_eq_minus_target(arg_buf, len) != 0) {
    if (i + 1 < argc) {
      if (driver_compile_argv_next_is_value_c(argc, argv, i, arg_buf, arg_cap) == 0)
        return i + 1;
      *field_i32(p, OFF_PARSE_SAW_TARGET) = 1;
      tlen = driver_get_argv_i(argc, argv, i + 1, p + OFF_TARGET_BUF, 512);
      if (tlen >= 0) {
        *field_i32(p, OFF_TARGET_LEN) = tlen;
        if (drv_target_has_arm(p + OFF_TARGET_BUF, tlen) != 0)
          *field_i32(p, OFF_TARGET_ARCH) = 1;
      }
      return i + 2;
    }
  }
  if (drv_eq_minus_target_cpu(arg_buf, len) != 0) {
    if (i + 1 < argc) {
      if (driver_compile_argv_next_is_value_c(argc, argv, i, arg_buf, arg_cap) == 0)
        return i + 1;
      *field_i32(p, OFF_PARSE_SAW_TARGET_CPU) = 1;
      tlen = driver_get_argv_i(argc, argv, i + 1, p + OFF_TARGET_CPU_BUF, 64);
      if (tlen >= 0)
        *field_i32(p, OFF_TARGET_CPU_LEN) = tlen;
      return i + 2;
    }
  }
  if (drv_eq_print_target_cpu(arg_buf, len) != 0) {
    *field_i32(p, OFF_PRINT_TARGET_CPU) = 1;
    return i + 1;
  }
  if (arg_buf[0] != 45) {
    if (drv_path_ends_x(arg_buf, len) != 0)
      driver_compile_argv_copy_path_c(state, arg_buf, len);
  }
  return i + 1;
}
