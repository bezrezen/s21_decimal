#include <float.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "s21_decimal.h"

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  if (!dst) return S21_DECIMAL_CONVERSION_ERROR;
  s21_initial_num(dst);
  int sign = (src < 0);
  uint32_t mag = (src == S21_INT_MIN) ? (uint32_t)2147483648u
                                      : (uint32_t)(sign ? -src : src);
  dst->bits[0] = (int)mag;
  s21_set_sign2(dst, sign);
  s21_set_scale2(dst, 0);
  return S21_DECIMAL_OK;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  if (!dst) return S21_DECIMAL_CONVERSION_ERROR;
  int scale = s21_get_scale2(&src);
  if (scale > 0) {
    (void)s21_u96_div_pow10(&src, scale);
    s21_set_scale2(&src, 0);
  }
  if (src.bits[1] != 0 || src.bits[2] != 0) return S21_DECIMAL_CONVERSION_ERROR;
  uint32_t mag = (uint32_t)src.bits[0];
  int sign = s21_get_sign2(&src);
  if (!sign) {
    if (mag > (uint32_t)S21_INT_MAX) return S21_DECIMAL_CONVERSION_ERROR;
    *dst = (int)mag;
  } else {
    if (mag > 2147483648u) return S21_DECIMAL_CONVERSION_ERROR;
    if (mag == 2147483648u)
      *dst = S21_INT_MIN;
    else
      *dst = -(int)mag;
  }
  return S21_DECIMAL_OK;
}

static int parse_sig_to_u96(const char *buf, s21_decimal *out, int *scale_out) {
  s21_initial_num(out);
  int scale = 0;
  const char *p = buf;
  int saw_dot = 0;
  while (*p && *p != 'e' && *p != 'E') {
    if (*p == '.') {
      saw_dot = 1;
      ++p;
      continue;
    }
    if (*p >= '0' && *p <= '9') {
      if (!s21_u96_mul_small(out, 10)) {
      }
      uint64_t v0 = (uint32_t)out->bits[0] + (uint32_t)(*p - '0');
      uint64_t carry = v0 >> 32;
      out->bits[0] = (int)(uint32_t)v0;
      uint64_t v1 = (uint32_t)out->bits[1] + carry;
      carry = v1 >> 32;
      out->bits[1] = (int)(uint32_t)v1;
      uint64_t v2 = (uint32_t)out->bits[2] + carry;
      out->bits[2] = (int)(uint32_t)v2;
      if (saw_dot) ++scale;
    }
    ++p;
  }
  int exp10 = 0;
  if (*p == 'e' || *p == 'E') {
    ++p;
    int neg = 0;
    if (*p == '+')
      ++p;
    else if (*p == '-') {
      neg = 1;
      ++p;
    }
    while (*p >= '0' && *p <= '9') {
      exp10 = exp10 * 10 + (*p - '0');
      ++p;
    }
    if (neg) exp10 = -exp10;
  }
  long final_scale = (long)scale - (long)exp10;
  if (final_scale < 0) {
    if (!s21_u96_mul_pow10(out, (int)(-final_scale)))
      return S21_DECIMAL_CONVERSION_ERROR;
    final_scale = 0;
  }
  if (final_scale > S21_SCALE_MAX) {
    int drop = (int)(final_scale - S21_SCALE_MAX);
    s21_bank_round_drop_scale(out, drop);
    final_scale = S21_SCALE_MAX;
  }
  *scale_out = (int)final_scale;
  return S21_DECIMAL_OK;
}

static void float_to_sig7(char *buf, size_t n, float x) {
  (void)snprintf(buf, n, "%.7g", (double)x);
}

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  if (!dst) return S21_DECIMAL_CONVERSION_ERROR;
  s21_initial_num(dst);
  if (isnan(src) || isinf(src)) return S21_DECIMAL_CONVERSION_ERROR;
  if (src == 0.0f) {
    s21_initial_num(dst);
    return S21_DECIMAL_OK;
  }

  int sign = signbit((double)src) ? 1 : 0;
  double absx = fabs((double)src);

  if (absx > 0.0 && absx < 1e-28) {
    s21_initial_num(dst);
    return S21_DECIMAL_CONVERSION_ERROR;
  }

  if (absx > 7.9228162514264338e28) return S21_DECIMAL_CONVERSION_ERROR;

  char buf[64];
  float_to_sig7(buf, sizeof(buf), (float)absx);

  s21_decimal m;
  int scale = 0;
  if (parse_sig_to_u96(buf, &m, &scale) != S21_DECIMAL_OK) {
    s21_initial_num(dst);
    return S21_DECIMAL_CONVERSION_ERROR;
  }

  // Final pack
  *dst = m;
  s21_set_scale2(dst, scale);
  s21_set_sign2(dst, sign);
  return S21_DECIMAL_OK;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  if (!dst) return S21_DECIMAL_CONVERSION_ERROR;
  double v = (double)(uint32_t)src.bits[2];
  v = v * 4294967296.0 * 4294967296.0;                // * 2^64
  v += (double)(uint32_t)src.bits[1] * 4294967296.0;  // * 2^32
  v += (double)(uint32_t)src.bits[0];

  int scale = s21_get_scale2(&src);
  if (scale > 0) {
    static const double p10[] = {1.0,
                                 10.0,
                                 100.0,
                                 1000.0,
                                 10000.0,
                                 100000.0,
                                 1000000.0,
                                 10000000.0,
                                 100000000.0,
                                 1000000000.0,
                                 10000000000.0,
                                 100000000000.0,
                                 1000000000000.0,
                                 10000000000000.0,
                                 100000000000000.0,
                                 1000000000000000.0,
                                 10000000000000000.0,
                                 100000000000000000.0,
                                 1000000000000000000.0,
                                 1e19,
                                 1e20,
                                 1e21,
                                 1e22,
                                 1e23,
                                 1e24,
                                 1e25,
                                 1e26,
                                 1e27,
                                 1e28};
    if (scale <= 28) v /= p10[scale];
  }
  if (s21_get_sign2(&src)) v = -v;
  *dst = (float)v;
  return S21_DECIMAL_OK;
}