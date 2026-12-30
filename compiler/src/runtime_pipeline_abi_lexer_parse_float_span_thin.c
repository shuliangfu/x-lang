/*
 * Host-cc twin of lexer_parse_float_span (lexer.x).
 *
 * The linked .x body multiplies by `(10 as f64)`, and that cast is not a
 * real cvtsi2sd, so the integer digits of a literal are dropped:
 * `1.5` becomes 0.5, `1.0` and `2.0` become 0.0, a bare `0.5` still works.
 * lexer_emit_float_token calls this symbol once. Win64 at that site:
 *   rcx = slice { data: *u8, length: u64 }
 *   rdx = end index
 *   r8  = start index
 *   xmm3 = incoming fval
 *   xmm0 = returned f64
 * PLATFORM: WINDOWS.
 */
#include <stdint.h>

typedef struct XFloatSlice {
  const uint8_t *data;
  uint64_t length;
} XFloatSlice;

static int fs_digit(uint8_t c) {
  return (c >= 48 && c <= 57) ? 1 : 0;
}

double lexer_parse_float_span(XFloatSlice *slice, uint64_t end, uint64_t i, double fval) {
  const uint8_t *data;
  uint64_t n;
  int32_t places;
  int32_t exp_sign;
  int32_t exp;
  int32_t k;
  double scale;

  if (slice == 0 || slice->data == 0) {
    return fval;
  }
  data = slice->data;
  n = slice->length;
  if (end > n) {
    end = n;
  }
  while (i < end && (fs_digit(data[i]) != 0 || data[i] == 95)) {
    if (fs_digit(data[i]) != 0) {
      fval = fval * 10.0 + (double)(data[i] - 48);
    }
    i = i + 1;
  }
  if (i < end && data[i] == 46) {
    i = i + 1;
    places = 0;
    while (i < end && (fs_digit(data[i]) != 0 || data[i] == 95)) {
      if (fs_digit(data[i]) != 0) {
        fval = fval * 10.0 + (double)(data[i] - 48);
        places = places + 1;
      }
      i = i + 1;
    }
    k = 0;
    while (k < places) {
      fval = fval / 10.0;
      k = k + 1;
    }
  }
  if (i < end && (data[i] == 101 || data[i] == 69)) {
    i = i + 1;
    exp_sign = 1;
    if (i < end && data[i] == 45) {
      exp_sign = -1;
      i = i + 1;
    } else if (i < end && data[i] == 43) {
      i = i + 1;
    }
    exp = 0;
    while (i < end && (fs_digit(data[i]) != 0 || data[i] == 95)) {
      if (fs_digit(data[i]) != 0) {
        exp = exp * 10 + (int32_t)(data[i] - 48);
      }
      i = i + 1;
    }
    exp = exp * exp_sign;
    scale = 1.0;
    if (exp > 0) {
      k = 0;
      while (k < exp) {
        scale = scale * 10.0;
        k = k + 1;
      }
    } else {
      k = 0;
      while (k > exp) {
        scale = scale / 10.0;
        k = k - 1;
      }
    }
    fval = fval * scale;
  }
  return fval;
}
