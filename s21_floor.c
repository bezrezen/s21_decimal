#include <stdio.h>

#include "s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  if (!result) return S21_DECIMAL_CONVERSION_ERROR;
  s21_clear_decimal(result);

  int sign = s21_get_sign(value);
  int scale = s21_get_scale(value);

  if (scale == 0) {
    *result = value;
    return S21_DECIMAL_OK;
  }

  if (value.bits[1] == 0 && value.bits[2] == 0) {
    uint64_t mantissa = (uint64_t)value.bits[0];

    uint64_t power = 1;
    for (int i = 0; i < scale && power < UINT64_MAX / 10; i++) {
      power *= 10;
    }

    uint64_t integer_part = mantissa / power;
    uint64_t remainder = mantissa % power;

    if (sign == 1 && remainder != 0) {
      integer_part += 1;
    }

    result->bits[0] = (uint32_t)integer_part;
    s21_set_sign(result, sign);
    s21_set_scale(result, 0);
    return S21_DECIMAL_OK;
  }

  s21_decimal temp = value;
  int error = s21_truncate(temp, result);
  if (error != S21_DECIMAL_OK) return error;

  if (sign == 1) {
    s21_decimal diff = {0};
    s21_sub(value, *result, &diff);
    if (!s21_is_zero(diff)) {
      s21_decimal one = {{1, 0, 0, 0}};
      s21_sub(*result, one, result);
    }
  }

  s21_set_scale(result, 0);
  s21_set_sign(result, sign);
  return S21_DECIMAL_OK;
}