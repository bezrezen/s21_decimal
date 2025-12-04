#include "s21_decimal.h"

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (!result) return S21_DECIMAL_CONVERSION_ERROR;

  s21_decimal neg_value_2 = value_2;
  s21_set_sign(&neg_value_2, !s21_get_sign(value_2));

  return s21_add(value_1, neg_value_2, result);
}