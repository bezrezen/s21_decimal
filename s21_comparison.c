#include <stdio.h>

#include "s21_decimal.h"

int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  if (s21_is_zero(value_1) && s21_is_zero(value_2)) return 0;

  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);

  if (sign1 != sign2) return sign1 > sign2;

  s21_decimal abs1 = value_1, abs2 = value_2;
  s21_set_sign(&abs1, 0);
  s21_set_sign(&abs2, 0);
  if (s21_normalize(&abs1, &abs2) != S21_DECIMAL_OK)
    return S21_DECIMAL_CONVERSION_ERROR;

  int result = s21_compare_mantissa(abs1, abs2);
  return sign1 ? result > 0 : result < 0;
}

int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
  if (s21_is_zero(value_1) && s21_is_zero(value_2)) return 1;

  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);

  if (sign1 != sign2) return sign1 > sign2;

  s21_decimal abs1 = value_1, abs2 = value_2;
  s21_set_sign(&abs1, 0);
  s21_set_sign(&abs2, 0);
  if (s21_normalize(&abs1, &abs2) != S21_DECIMAL_OK)
    return S21_DECIMAL_CONVERSION_ERROR;

  int result = s21_compare_mantissa(abs1, abs2);
  return sign1 ? result >= 0 : result <= 0;
}

int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
  if (s21_is_zero(value_1) && s21_is_zero(value_2)) return 0;

  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);

  if (sign1 != sign2) return sign1 < sign2;

  s21_decimal abs1 = value_1, abs2 = value_2;
  s21_set_sign(&abs1, 0);
  s21_set_sign(&abs2, 0);
  if (s21_normalize(&abs1, &abs2) != S21_DECIMAL_OK)
    return S21_DECIMAL_CONVERSION_ERROR;

  int result = s21_compare_mantissa(abs1, abs2);
  return sign1 ? result < 0 : result > 0;
}

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  if (s21_is_zero(value_1) && s21_is_zero(value_2)) return 1;

  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);

  if (sign1 != sign2) return sign1 < sign2;

  s21_decimal abs1 = value_1, abs2 = value_2;
  s21_set_sign(&abs1, 0);
  s21_set_sign(&abs2, 0);
  if (s21_normalize(&abs1, &abs2) != S21_DECIMAL_OK)
    return S21_DECIMAL_CONVERSION_ERROR;

  int result = s21_compare_mantissa(abs1, abs2);
  return sign1 ? result <= 0 : result >= 0;
}

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  if (s21_is_zero(value_1) && s21_is_zero(value_2)) return 1;

  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);

  if (sign1 != sign2) return 0;

  s21_decimal abs1 = value_1, abs2 = value_2;
  s21_set_sign(&abs1, 0);
  s21_set_sign(&abs2, 0);
  if (s21_normalize(&abs1, &abs2) != S21_DECIMAL_OK)
    return S21_DECIMAL_CONVERSION_ERROR;

  return s21_compare_mantissa(abs1, abs2) == 0;
}

int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_equal(value_1, value_2);
}