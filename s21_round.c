#include "s21_decimal.h"

int s21_round(s21_decimal value, s21_decimal *result) {
  if (result == NULL) {
    return S21_DECIMAL_CONVERSION_ERROR;
  }

  int scale = s21_get_scale(value);

  if (scale == 0) {
    *result = value;
    return S21_DECIMAL_OK;
  }

  if (value.bits[1] == 0 && value.bits[2] == 0) {
    uint64_t mantissa = (uint64_t)value.bits[0];
    uint64_t divisor = 1;

    for (int i = 0; i < scale && i < 12; i++) {
      if (divisor > UINT64_MAX / 10) break;
      divisor *= 10;
    }

    if (divisor > 0) {
      uint64_t integer_part = mantissa / divisor;
      uint64_t remainder = mantissa % divisor;

      if (remainder * 2 >= divisor) {
        integer_part++;
      }

      if (integer_part <= UINT32_MAX) {
        result->bits[0] = (uint32_t)integer_part;
        result->bits[1] = 0;
        result->bits[2] = 0;
        result->bits[3] = 0;
        s21_set_sign(result, s21_get_sign(value));
        return S21_DECIMAL_OK;
      }
    }
  }

  *result = value;
  s21_set_scale(result, 0);
  s21_set_sign(result, s21_get_sign(value));

  return S21_DECIMAL_OK;
}