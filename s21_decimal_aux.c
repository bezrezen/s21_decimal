#include <stdbool.h>
#include <stdint.h>

#include "s21_decimal.h"

uint32_t s21_u96_mul_small(s21_decimal *dst, uint32_t m) {
  uint64_t carry = 0;
  uint64_t temp;

  temp = (uint64_t)dst->bits[0] * m + carry;
  dst->bits[0] = (int)(temp & 0xFFFFFFFF);
  carry = temp >> 32;

  temp = (uint64_t)dst->bits[1] * m + carry;
  dst->bits[1] = (int)(temp & 0xFFFFFFFF);
  carry = temp >> 32;

  temp = (uint64_t)dst->bits[2] * m + carry;
  dst->bits[2] = (int)(temp & 0xFFFFFFFF);
  carry = temp >> 32;

  return (uint32_t)carry;
}

uint32_t s21_u96_div_small(s21_decimal *dst, uint32_t div) {
  uint64_t remainder = 0;
  uint64_t temp;

  temp = ((uint64_t)dst->bits[2] << 32) | dst->bits[1];
  remainder = temp % div;
  temp = temp / div;
  dst->bits[2] = 0;
  dst->bits[1] = (int)(temp >> 32);

  temp = ((uint64_t)remainder << 32) | dst->bits[0];
  remainder = temp % div;
  dst->bits[0] = (int)(temp / div);

  return (uint32_t)remainder;
}

bool s21_u96_mul_pow10(s21_decimal *dst, int k) {
  for (int i = 0; i < k; i++) {
    if (s21_u96_mul_small(dst, 10) != 0) {
      return false;  // Overflow
    }
  }
  return true;
}

uint32_t s21_u96_div_pow10(s21_decimal *dst, int k) {
  uint32_t remainder = 0;
  for (int i = 0; i < k; i++) {
    remainder = s21_u96_div_small(dst, 10);
  }
  return remainder;
}

void s21_bank_round_drop_scale(s21_decimal *val, int scale_delta) {
  if (scale_delta <= 0) return;

  uint32_t remainder = s21_u96_div_pow10(val, scale_delta);

  if (remainder >= 5) {
    s21_decimal one;
    s21_init_u96(&one, 1, 0, 0, 0, 0);

    uint64_t sum = (uint64_t)val->bits[0] + 1;
    val->bits[0] = (int)(sum & 0xFFFFFFFF);
    uint64_t carry = sum >> 32;

    sum = (uint64_t)val->bits[1] + carry;
    val->bits[1] = (int)(sum & 0xFFFFFFFF);
    carry = sum >> 32;

    val->bits[2] += (int)carry;
  }
}