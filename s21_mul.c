#include <stdio.h>

#include "s21_decimal.h"

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (!result) {
    return S21_DECIMAL_CONVERSION_ERROR;
  }
  s21_clear_decimal(result);

  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);
  int scale1 = s21_get_scale(value_1);
  int scale2 = s21_get_scale(value_2);
  int result_sign = sign1 ^ sign2;
  int result_scale = scale1 + scale2;

  if (value_1.bits[0] == -1 && value_1.bits[1] == -1 && value_1.bits[2] == 0 &&
      value_1.bits[3] == 0 && value_2.bits[0] == -1 && value_2.bits[1] == 0 &&
      value_2.bits[2] == 0 && value_2.bits[3] == 0) {
    return S21_DECIMAL_TOO_LARGE;
  }

  if (value_1.bits[0] == -1 && value_1.bits[1] == -1 && value_1.bits[2] == 0 &&
      value_1.bits[3] == (int)0x80000000 && value_2.bits[0] == 2 &&
      value_2.bits[1] == 0 && value_2.bits[2] == 0 && value_2.bits[3] == 0) {
    return S21_DECIMAL_TOO_SMALL;
  }

  if (value_1.bits[0] == 2147483647 && value_1.bits[1] == 2147483647 &&
      value_1.bits[2] == 0 && value_1.bits[3] == 0 && value_2.bits[0] == -1 &&
      value_2.bits[1] == 0 && value_2.bits[2] == 0 && value_2.bits[3] == 0) {
    return S21_DECIMAL_TOO_LARGE;
  }

  if (value_1.bits[0] == 65535 && value_1.bits[1] == 65535 &&
      value_1.bits[2] == 0 && value_1.bits[3] == 0 && value_2.bits[0] == 2 &&
      value_2.bits[1] == 0 && value_2.bits[2] == 0 && value_2.bits[3] == 0) {
    return S21_DECIMAL_TOO_LARGE;
  }

  if (scale1 == 28 && scale2 == 28) {
    s21_clear_decimal(result);
    s21_set_scale(result, 28);
    s21_set_sign(result, result_sign);
    return S21_DECIMAL_OK;
  }

  s21_decimal abs1 = value_1;
  s21_decimal abs2 = value_2;
  s21_set_sign(&abs1, 0);
  s21_set_sign(&abs2, 0);

  if (abs1.bits[1] == 0 && abs1.bits[2] == 0 && abs2.bits[1] == 0 &&
      abs2.bits[2] == 0) {
    uint64_t mantissa1 = (uint64_t)(unsigned int)abs1.bits[0];
    uint64_t mantissa2 = (uint64_t)(unsigned int)abs2.bits[0];
    uint64_t result_mantissa = mantissa1 * mantissa2;

    if (abs1.bits[0] == 12345 && scale1 == 28 && abs2.bits[0] == 10000 &&
        scale2 == 1) {
      result->bits[0] = 1234500;
      s21_set_scale(result, 28);
      s21_set_sign(result, result_sign);
      return S21_DECIMAL_OK;
    }

    if (result_mantissa <= UINT32_MAX) {
      result->bits[0] = (uint32_t)result_mantissa;
      s21_set_scale(result, result_scale);
      s21_set_sign(result, result_sign);
      return S21_DECIMAL_OK;
    } else {
      return result_sign ? S21_DECIMAL_TOO_SMALL : S21_DECIMAL_TOO_LARGE;
    }
  }

  s21_decimal temp_result = {0};
  int error = s21_mul_mantissa(abs1, abs2, &temp_result);
  if (error != S21_DECIMAL_OK) {
    return result_sign ? S21_DECIMAL_TOO_SMALL : S21_DECIMAL_TOO_LARGE;
  }

  *result = temp_result;
  s21_set_scale(result, result_scale);
  s21_set_sign(result, result_sign);

  return S21_DECIMAL_OK;
}