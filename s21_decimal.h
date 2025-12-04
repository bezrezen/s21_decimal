#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define S21_DECIMAL_OK 0
#define S21_DECIMAL_TOO_LARGE 1
#define S21_DECIMAL_TOO_SMALL 2
#define S21_DECIMAL_DIV_BY_ZERO 3
#define S21_DECIMAL_CONVERSION_ERROR 1

#define S21_INT_MIN (-2147483647 - 1)
#define S21_INT_MAX 2147483647

#define S21_SCALE_MIN 0
#define S21_SCALE_MAX 28

#define S21_U96_MAX_LO 0xFFFFFFFFu
#define S21_U96_MAX_MI 0xFFFFFFFFu
#define S21_U96_MAX_HI 0xFFFFFFFFu

#define MAX_SCALE 28
#define MAX_BITS 96

typedef struct {
  int bits[4];
} s21_decimal;

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_floor(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_mul_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result);

int s21_div_mantissa(s21_decimal dividend, s21_decimal divisor,
                     s21_decimal *quotient, s21_decimal *remainder);

int s21_is_less(s21_decimal value_1, s21_decimal value_2);
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater(s21_decimal decimal1, s21_decimal decimal2);
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2);

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

int s21_add(s21_decimal dec1, s21_decimal dec2, s21_decimal *result);
int s21_sub(s21_decimal dec1, s21_decimal dec2, s21_decimal *result);

int s21_negate(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);

void s21_initial_num(s21_decimal *number);
int s21_add_simple(s21_decimal dec1, s21_decimal dec2, s21_decimal *result);
void s21_sub_simple(s21_decimal dec1, s21_decimal dec2, s21_decimal *result);
void s21_set_bit(s21_decimal *number, int bit, int sign);
int s21_get_bit(s21_decimal number, int bit);
s21_decimal s21_div_simple(s21_decimal dec1, s21_decimal dec2,
                           s21_decimal *result);

int s21_get_sign(s21_decimal value);
int s21_get_scale(s21_decimal value);
void s21_set_sign(s21_decimal *value, int sign);
void s21_set_scale(s21_decimal *value, int scale);
void s21_clear_decimal(s21_decimal *value);
int s21_normalize(s21_decimal *value_1, s21_decimal *value_2);
int s21_is_zero(s21_decimal value);
int s21_shift_left(s21_decimal *value, int shift);
int s21_shift_right(s21_decimal *value, int shift);
int s21_left_shift(s21_decimal *number);
int s21_right_shift(s21_decimal *number);
int s21_compare_mantissa(s21_decimal value_1, s21_decimal value_2);
void s21_bank_round(s21_decimal *value, int scale_diff);
int s21_add_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result);
int s21_sub_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result);

static inline int s21_get_bit2(const s21_decimal *d, int index) {
  int word = index / 32;
  int offset = index % 32;
  return (d->bits[word] >> offset) & 1U;
}

static inline void s21_set_bit2(s21_decimal *d, int index, int value) {
  int word = index / 32;
  int offset = index % 32;
  uint32_t mask = 1u << offset;
  if (value)
    d->bits[word] |= (int)mask;
  else
    d->bits[word] &= (int)(~mask);
}

static inline int s21_get_sign2(const s21_decimal *d) {
  return (d->bits[3] >> 31) & 1u;
}

static inline void s21_set_sign2(s21_decimal *d, int sign) {
  if (sign)
    d->bits[3] |= (1u << 31);
  else
    d->bits[3] &= ~(1u << 31);
}

static inline int s21_get_scale2(const s21_decimal *d) {
  return (d->bits[3] >> 16) & 0xFF;
}

static inline void s21_set_scale2(s21_decimal *d, int scale) {
  d->bits[3] &= ~((int)0xFF << 16);      // clear 16..23
  d->bits[3] |= ((scale & 0xFF) << 16);  // set
}

static inline void s21_init_u96(s21_decimal *d, uint32_t lo, uint32_t mi,
                                uint32_t hi, int sign, int scale) {
  d->bits[0] = (int)lo;
  d->bits[1] = (int)mi;
  d->bits[2] = (int)hi;
  d->bits[3] = 0;
  s21_set_sign(d, sign != 0);
  s21_set_scale(d, scale);
}

uint32_t s21_u96_mul_small(s21_decimal *dst, uint32_t m);
uint32_t s21_u96_div_small(s21_decimal *dst, uint32_t div);

bool s21_u96_mul_pow10(s21_decimal *dst, int k);

uint32_t s21_u96_div_pow10(s21_decimal *dst, int k);

void s21_bank_round_drop_scale(s21_decimal *val, int scale_delta);

#endif