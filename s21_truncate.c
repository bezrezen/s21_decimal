#include <stdio.h>

#include "s21_decimal.h"

int s21_truncate(s21_decimal value, s21_decimal *result) {
  if (!result) return S21_DECIMAL_CONVERSION_ERROR;

  *result = value;
  int scale = s21_get_scale(*result);
  int sign = s21_get_sign(*result);

  if (scale == 0) {
    return S21_DECIMAL_OK;
  }

  if (result->bits[1] == 0 && result->bits[2] == 0) {
    uint64_t mantissa = (uint64_t)result->bits[0];

    for (int i = 0; i < scale && mantissa > 0; i++) {
      mantissa /= 10;
    }

    result->bits[0] = (uint32_t)mantissa;
    s21_set_scale(result, 0);
    s21_set_sign(result, sign);
    return S21_DECIMAL_OK;
  }

  if (scale > 0) {
    for (int s = 0; s < scale; s++) {
      uint64_t remainder = 0;
      for (int i = 2; i >= 0; i--) {
        uint64_t part = (remainder << 32) | ((uint32_t)result->bits[i]);
        uint64_t div = part / 10;
        remainder = part % 10;
        result->bits[i] = (int)div;
      }
    }
    s21_set_scale(result, 0);
  }

  s21_set_sign(result, sign);
  return S21_DECIMAL_OK;
}