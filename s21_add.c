#include "s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (!result) return S21_DECIMAL_CONVERSION_ERROR;
  s21_clear_decimal(result);

  s21_decimal norm1 = value_1;
  s21_decimal norm2 = value_2;
  int error = s21_normalize(&norm1, &norm2);
  if (error != S21_DECIMAL_OK) return error;

  int sign1 = s21_get_sign(norm1);
  int sign2 = s21_get_sign(norm2);
  int result_scale = s21_get_scale(norm1);
  int result_sign = 0;

  if (sign1 == sign2) {
    error = s21_add_mantissa(norm1, norm2, result);
    result_sign = sign1;
    if (error != S21_DECIMAL_OK) {
      return result_sign ? S21_DECIMAL_TOO_SMALL : S21_DECIMAL_TOO_LARGE;
    }
  } else {
    int cmp = s21_compare_mantissa(norm1, norm2);
    if (cmp > 0) {
      s21_sub_mantissa(norm1, norm2, result);
      result_sign = sign1;
    } else if (cmp < 0) {
      s21_sub_mantissa(norm2, norm1, result);
      result_sign = sign2;
    } else {
      s21_clear_decimal(result);
      result_sign = 0;
    }
  }

  s21_set_scale(result, result_scale);
  s21_set_sign(result, result_sign);

  if (s21_is_zero(*result)) {
    s21_set_sign(result, 0);
  }

  return S21_DECIMAL_OK;
}