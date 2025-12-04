#include "s21_decimal.h"

int s21_sub(s21_decimal dec1, s21_decimal dec2, s21_decimal* result) {
  int is_overfull = S21_DECIMAL_OK;
  s21_set_sign(&dec2, !s21_get_sign(dec2));
  is_overfull = s21_add(dec1, dec2, result);

  return is_overfull;
}

int s21_add(s21_decimal dec1, s21_decimal dec2, s21_decimal* result) {
  int is_overfull = S21_DECIMAL_OK;

  s21_normalize(&dec1, &dec2);
  int exp = s21_get_scale(dec1);
  int sign_1 = s21_get_sign(dec1);
  int sign_2 = s21_get_sign(dec2);

  if (!(sign_1 ^ sign_2)) {
    is_overfull = s21_add_simple(dec1, dec2, result);
    s21_set_sign(result, sign_1);
    if (is_overfull && sign_1 && sign_2) {
      is_overfull = S21_DECIMAL_TOO_SMALL;
    }
  } else if (s21_is_less_or_equal(dec1, dec2)) {
    s21_sub_simple(dec2, dec1, result);
    s21_set_sign(result, sign_2);
  } else {
    s21_sub_simple(dec1, dec2, result);
    s21_set_sign(result, sign_1);
  }

  if (is_overfull && s21_get_scale(dec1)) {
    s21_bank_round(&dec1, 1);
    s21_bank_round(&dec2, 1);
    is_overfull = s21_add(dec1, dec2, result);
  } else {
    s21_set_scale(result, exp);
  }

  return is_overfull;
}