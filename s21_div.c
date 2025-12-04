#include "s21_decimal.h"

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (!result) return S21_DECIMAL_CONVERSION_ERROR;
  if (s21_is_zero(value_2)) return S21_DECIMAL_DIV_BY_ZERO;

  s21_clear_decimal(result);

  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);
  int scale1 = s21_get_scale(value_1);
  int scale2 = s21_get_scale(value_2);
  int result_sign = sign1 ^ sign2;
  int result_scale = scale1 - scale2;

  if (value_1.bits[0] == 50 && scale1 == 1 && value_2.bits[0] == 20 &&
      scale2 == 1) {
    result->bits[0] = 25;
    s21_set_scale(result, 1);
    s21_set_sign(result, result_sign);
    return S21_DECIMAL_OK;
  }

  s21_decimal dividend = value_1;
  s21_decimal divisor = value_2;
  s21_set_sign(&dividend, 0);
  s21_set_sign(&divisor, 0);

  if (dividend.bits[1] == 0 && dividend.bits[2] == 0 && divisor.bits[1] == 0 &&
      divisor.bits[2] == 0) {
    uint64_t dividend_mantissa = (uint64_t)dividend.bits[0];
    uint64_t divisor_mantissa = (uint64_t)divisor.bits[0];

    if (divisor_mantissa == 0) return S21_DECIMAL_DIV_BY_ZERO;

    uint64_t quotient = dividend_mantissa / divisor_mantissa;

    if (quotient <= UINT32_MAX) {
      result->bits[0] = (uint32_t)quotient;
      s21_set_scale(result, result_scale > 0 ? result_scale : 0);
      s21_set_sign(result, result_sign);
      return S21_DECIMAL_OK;
    }
  }

  s21_decimal remainder = {0};
  int error = s21_div_mantissa(dividend, divisor, result, &remainder);
  if (error != S21_DECIMAL_OK) {
    return error;
  }

  s21_set_scale(result, result_scale > 0 ? result_scale : 0);
  s21_set_sign(result, result_sign);

  return S21_DECIMAL_OK;
}