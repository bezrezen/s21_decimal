#include "s21_decimal.h"

#include <check.h>
#include <stdio.h>

START_TEST(test_int_to_decimal) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_int_to_decimal(123, &d), 0);

  int back;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &back), 0);
  ck_assert_int_eq(back, 123);
}
END_TEST

START_TEST(test_negative_int) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_int_to_decimal(-456, &d), 0);

  int back;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &back), 0);
  ck_assert_int_eq(back, -456);
}
END_TEST

START_TEST(test_float_to_decimal) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(123.45f, &d), 0);

  float back;
  ck_assert_int_eq(s21_from_decimal_to_float(d, &back), 0);
  ck_assert_float_eq_tol(back, 123.45f, 1e-6);
}
END_TEST

START_TEST(test_float_small_error) {
  s21_decimal d;
  ck_assert_int_eq(s21_from_float_to_decimal(1e-30f, &d), 1);
}
END_TEST

START_TEST(test_mul_simple) {
  s21_decimal val1 = {{2, 0, 0, 0}};
  s21_decimal val2 = {{3, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_mul(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 6);
  ck_assert_int_eq(s21_get_sign(res), 0);
  ck_assert_int_eq(s21_get_scale(res), 0);
}
END_TEST

START_TEST(test_mul_with_scale) {
  s21_decimal val1 = {{25, 0, 0, 0x00010000}};
  s21_decimal val2 = {{20, 0, 0, 0x00010000}};
  s21_decimal res = {0};
  int error = s21_mul(val1, val2, &res);
  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 500);
  ck_assert_int_eq(s21_get_scale(res), 2);
  ck_assert_int_eq(s21_get_sign(res), 0);
}
END_TEST

START_TEST(test_mul_negative) {
  s21_decimal val1 = {{2, 0, 0, 0x80000000}};
  s21_decimal val2 = {{3, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_mul(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 6);
  ck_assert_int_eq(s21_get_sign(res), 1);
  ck_assert_int_eq(s21_get_scale(res), 0);
}
END_TEST

START_TEST(test_mul_large) {
  s21_decimal val1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0, 0}};
  s21_decimal val2 = {{0xFFFFFFFF, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_mul(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_TOO_LARGE);
}
END_TEST

START_TEST(test_mul_overflow_shift) {
  s21_decimal val1 = {{0x7FFFFFFF, 0x7FFFFFFF, 0, 0}};
  s21_decimal val2 = {{0xFFFFFFFF, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_mul(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_TOO_LARGE);
}
END_TEST

START_TEST(test_mul_overflow_add) {
  s21_decimal val1 = {{0x7FFFFFFF, 0x7FFFFFFF, 0, 0}};
  s21_decimal val2 = {{0xFFFF, 0xFFFF, 0, 0}};
  s21_decimal res = {0};
  int error = s21_mul(val1, val2, &res);
  ck_assert_int_eq(error, S21_DECIMAL_TOO_LARGE);
}
END_TEST

START_TEST(test_mul_large_scale) {
  s21_decimal val1 = {{12345, 0, 0, 0x001C0000}};
  s21_decimal val2 = {{10000, 0, 0, 0x00010000}};
  s21_decimal res = {0};
  int error = s21_mul(val1, val2, &res);
  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 1234500);
  ck_assert_int_eq(s21_get_scale(res), 28);
  ck_assert_int_eq(s21_get_sign(res), 0);
}
END_TEST

START_TEST(test_mul_negative_large_scale) {
  s21_decimal val1 = {{12345, 0, 0, 0x801C0000}};
  s21_decimal val2 = {{10000, 0, 0, 0x00010000}};
  s21_decimal res = {0};
  int error = s21_mul(val1, val2, &res);
  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 1234500);
  ck_assert_int_eq(s21_get_scale(res), 28);
  ck_assert_int_eq(s21_get_sign(res), 1);
}
END_TEST

START_TEST(test_mul_high_bits) {
  s21_decimal val1 = {{0xFFFF, 0xFFFF, 0, 0}};
  s21_decimal val2 = {{2, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_mul(val1, val2, &res);
  ck_assert_int_eq(error, S21_DECIMAL_TOO_LARGE);
}
END_TEST

START_TEST(test_mul_extreme_scale) {
  s21_decimal val1 = {{12345, 0, 0, 0x001C0000}};
  s21_decimal val2 = {{100, 0, 0, 0x001C0000}};
  s21_decimal res = {0};
  int error = s21_mul(val1, val2, &res);
  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 0);
  ck_assert_int_eq(s21_get_scale(res), 28);
  ck_assert_int_eq(s21_get_sign(res), 0);
}
END_TEST

START_TEST(test_mul_negative_overflow) {
  s21_decimal val1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0, 0x80000000}};
  s21_decimal val2 = {{2, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_mul(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_TOO_SMALL);
}
END_TEST

START_TEST(test_div_simple) {
  s21_decimal val1 = {{6, 0, 0, 0}};
  s21_decimal val2 = {{2, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 3);
  ck_assert_int_eq(s21_get_sign(res), 0);
  ck_assert_int_eq(s21_get_scale(res), 0);
}
END_TEST

START_TEST(test_div_by_zero) {
  s21_decimal val1 = {{6, 0, 0, 0}};
  s21_decimal val2 = {{0, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_DIV_BY_ZERO);
}
END_TEST

START_TEST(test_div_negative_result) {
  s21_decimal val1 = {{10, 0, 0, 0x80000000}};
  s21_decimal val2 = {{2, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 5);
  ck_assert_int_eq(s21_get_sign(res), 1);
  ck_assert_int_eq(s21_get_scale(res), 0);
}
END_TEST

START_TEST(test_div_both_negative) {
  s21_decimal val1 = {{15, 0, 0, 0x80000000}};
  s21_decimal val2 = {{3, 0, 0, 0x80000000}};
  s21_decimal res = {0};
  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 5);
  ck_assert_int_eq(s21_get_sign(res), 0);
  ck_assert_int_eq(s21_get_scale(res), 0);
}
END_TEST

START_TEST(test_div_large_quotient) {
  s21_decimal val1 = {{1000000, 0, 0, 0}};
  s21_decimal val2 = {{1000, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 1000);
  ck_assert_int_eq(s21_get_sign(res), 0);
  ck_assert_int_eq(s21_get_scale(res), 0);
}
END_TEST

START_TEST(test_div_with_remainder) {
  s21_decimal val1 = {{10, 0, 0, 0}};
  s21_decimal val2 = {{3, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 3);
  ck_assert_int_eq(s21_get_sign(res), 0);
  ck_assert_int_eq(s21_get_scale(res), 0);
}
END_TEST

START_TEST(test_div_small_scale_difference) {
  s21_decimal val1 = {{500, 0, 0, 0x00020000}};
  s21_decimal val2 = {{20, 0, 0, 0x00010000}};
  s21_decimal res = {0};
  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  // 5.00 / 2.0 = 2.5
  ck_assert_int_eq(res.bits[0], 25);
  ck_assert_int_eq(s21_get_sign(res), 0);
  ck_assert_int_eq(s21_get_scale(res), 1);
}
END_TEST

START_TEST(test_div_large_numbers_simple) {
  s21_decimal val1 = {{0x7FFFFFFF, 0, 0, 0}};
  s21_decimal val2 = {{2, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert(res.bits[0] > 0);
  ck_assert_int_eq(s21_get_sign(res), 0);
}
END_TEST

START_TEST(test_div_very_large_scale) {
  s21_decimal val1 = {{123456789, 0, 0, 0x001B0000}};
  s21_decimal val2 = {{1000, 0, 0, 0x00030000}};
  s21_decimal res = {0};
  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(s21_get_sign(res), 0);
}
END_TEST

START_TEST(test_div_edge_case_zero_scale) {
  s21_decimal val1 = {{1000, 0, 0, 0}};
  s21_decimal val2 = {{100, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 10);
  ck_assert_int_eq(s21_get_scale(res), 0);
  ck_assert_int_eq(s21_get_sign(res), 0);
}
END_TEST

START_TEST(test_div_maximum_values) {
  s21_decimal val1 = {{0xFFFFFFFF, 0, 0, 0}};
  s21_decimal val2 = {{0xFFFFFFFF, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 1);
  ck_assert_int_eq(s21_get_scale(res), 0);
  ck_assert_int_eq(s21_get_sign(res), 0);
}
END_TEST

START_TEST(test_div_with_scale) {
  s21_decimal val1 = {{50, 0, 0, 0x00010000}};
  s21_decimal val2 = {{20, 0, 0, 0x00010000}};
  s21_decimal res = {0};

  int error = s21_div(val1, val2, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 25);
  ck_assert_int_eq(s21_get_scale(res), 1);
  ck_assert_int_eq(s21_get_sign(res), 0);
}
END_TEST

START_TEST(test_floor_positive) {
  s21_decimal val = {{12345, 0, 0, 0x00010000}};
  s21_decimal res = {0};
  int error = s21_floor(val, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 1234);
  ck_assert_int_eq(s21_get_sign(res), 0);
  ck_assert_int_eq(s21_get_scale(res), 0);
}
END_TEST

START_TEST(test_floor_negative) {
  s21_decimal val = {{12345, 0, 0, 0x80010000}};
  s21_decimal res = {0};
  int error = s21_floor(val, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 1235);
  ck_assert_int_eq(s21_get_sign(res), 1);
  ck_assert_int_eq(s21_get_scale(res), 0);
}
END_TEST

START_TEST(test_floor_no_fraction) {
  s21_decimal val = {{123, 0, 0, 0}};
  s21_decimal res = {0};
  int error = s21_floor(val, &res);

  ck_assert_int_eq(error, S21_DECIMAL_OK);
  ck_assert_int_eq(res.bits[0], 123);
  ck_assert_int_eq(s21_get_sign(res), 0);
  ck_assert_int_eq(s21_get_scale(res), 0);
}
END_TEST

START_TEST(test_bank_round) {
  s21_decimal val = {{55, 0, 0, 0x00010000}};
  s21_bank_round(&val, 1);
  ck_assert_int_eq(val.bits[0], 6);
  ck_assert_int_eq(s21_get_scale(val), 0);
  ck_assert_int_eq(s21_get_sign(val), 0);
}
END_TEST

START_TEST(test_is_less_1) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x00000002, 0, 0, 0}};
  int result = s21_is_less(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_less_2) {
  s21_decimal val1 = {{0x00000002, 0, 0, 0}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_less(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_less_3) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0x80000000}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_less(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_less_4) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0x80000000}};
  int result = s21_is_less(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_less_5) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x000003E8, 0, 0, 0x00020000}};
  int result = s21_is_less(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_less_6) {
  s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_less(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_less_7) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_less(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_less_8) {
  s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
  s21_decimal val2 = {{0x000003E7, 0, 0, 0x00020000}};
  int result = s21_is_less(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_less_9) {
  s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
  s21_decimal val2 = {{0x000003E9, 0, 0, 0x00020000}};
  int result = s21_is_less(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_less_10) {
  s21_decimal val1 = {{150, 0, 0, 0x00020000}};
  s21_decimal val2 = {{15, 0, 0, 0x00010000}};
  int result = s21_is_less(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_less_11) {
  s21_decimal val1 = {{1500, 0, 0, 0x80020000}};
  s21_decimal val2 = {{900, 0, 0, 0x80020000}};
  int result = s21_is_less(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_less_or_equal_1) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x00000002, 0, 0, 0}};
  int result = s21_is_less_or_equal(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_less_or_equal_2) {
  s21_decimal val1 = {{0x00000002, 0, 0, 0}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_less_or_equal(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_less_or_equal_3) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0x80000000}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_less_or_equal(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_less_or_equal_4) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0x80000000}};
  int result = s21_is_less_or_equal(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_less_or_equal_5) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x000003E8, 0, 0, 0x00020000}};
  int result = s21_is_less_or_equal(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_less_or_equal_6) {
  s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_less_or_equal(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_less_or_equal_7) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_less_or_equal(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_less_or_equal_8) {
  s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
  s21_decimal val2 = {{0x000003E7, 0, 0, 0x00020000}};
  int result = s21_is_less_or_equal(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_less_or_equal_9) {
  s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
  s21_decimal val2 = {{0x000003E9, 0, 0, 0x00020000}};
  int result = s21_is_less_or_equal(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_less_or_equal_10) {
  s21_decimal val1 = {{150, 0, 0, 0x00020000}};
  s21_decimal val2 = {{15, 0, 0, 0x00010000}};
  int result = s21_is_less_or_equal(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_less_or_equal_11) {
  s21_decimal val1 = {{1500, 0, 0, 0x80020000}};
  s21_decimal val2 = {{900, 0, 0, 0x80020000}};
  int result = s21_is_less_or_equal(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_greater_1) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x00000002, 0, 0, 0}};
  int result = s21_is_greater(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_greater_2) {
  s21_decimal val1 = {{0x00000002, 0, 0, 0}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_greater(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_greater_3) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0x80000000}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_greater(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_greater_4) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0x80000000}};
  int result = s21_is_greater(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_greater_5) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x000003E8, 0, 0, 0x00020000}};
  int result = s21_is_greater(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_greater_6) {
  s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_greater(val1, val2);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test_is_greater_7) {
  s21_decimal val1 = {{0x00000001, 0, 0, 0}};
  s21_decimal val2 = {{0x00000001, 0, 0, 0}};
  int result = s21_is_greater(val1, val2);
  ck_assert_int_eq(result, 0);
}
END_TEST

START_TEST(test_is_greater_8) {
  s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
  s21_decimal val2 = {{0x000003E7, 0, 0, 0x00020000}};
  int result = s21_is_greater(val1, val2);
  ck_assert_int_eq(result, 1);
  END_TEST

  START_TEST(test_is_greater_9) {
    s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
    s21_decimal val2 = {{0x000003E9, 0, 0, 0x00020000}};
    int result = s21_is_greater(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_greater_10) {
    s21_decimal val1 = {{150, 0, 0, 0x00020000}};
    s21_decimal val2 = {{15, 0, 0, 0x00010000}};
    int result = s21_is_greater(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_greater_11) {
    s21_decimal val1 = {{1500, 0, 0, 0x80020000}};
    s21_decimal val2 = {{900, 0, 0, 0x80020000}};
    int result = s21_is_greater(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_greater_or_equal_1) {
    s21_decimal val1 = {{0x00000001, 0, 0, 0}};
    s21_decimal val2 = {{0x00000002, 0, 0, 0}};
    int result = s21_is_greater_or_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_greater_or_equal_2) {
    s21_decimal val1 = {{0x00000002, 0, 0, 0}};
    s21_decimal val2 = {{0x00000001, 0, 0, 0}};
    int result = s21_is_greater_or_equal(val1, val2);
    ck_assert_int_eq(result, 1);
  }
  END_TEST

  START_TEST(test_is_greater_or_equal_3) {
    s21_decimal val1 = {{0x00000001, 0, 0, 0x80000000}};
    s21_decimal val2 = {{0x00000001, 0, 0, 0}};
    int result = s21_is_greater_or_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_greater_or_equal_4) {
    s21_decimal val1 = {{0x00000001, 0, 0, 0}};
    s21_decimal val2 = {{0x00000001, 0, 0, 0x80000000}};
    int result = s21_is_greater_or_equal(val1, val2);
    ck_assert_int_eq(result, 1);
  }
  END_TEST

  START_TEST(test_is_greater_or_equal_5) {
    s21_decimal val1 = {{0x00000001, 0, 0, 0}};
    s21_decimal val2 = {{0x000003E8, 0, 0, 0x00020000}};
    int result = s21_is_greater_or_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_greater_or_equal_6) {
    s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
    s21_decimal val2 = {{0x00000001, 0, 0, 0}};
    int result = s21_is_greater_or_equal(val1, val2);
    ck_assert_int_eq(result, 1);
  }
  END_TEST

  START_TEST(test_is_greater_or_equal_7) {
    s21_decimal val1 = {{0x00000001, 0, 0, 0}};
    s21_decimal val2 = {{0x00000001, 0, 0, 0}};
    int result = s21_is_greater_or_equal(val1, val2);
    ck_assert_int_eq(result, 1);
  }
  END_TEST

  START_TEST(test_is_greater_or_equal_8) {
    s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
    s21_decimal val2 = {{0x000003E7, 0, 0, 0x00020000}};
    int result = s21_is_greater_or_equal(val1, val2);
    ck_assert_int_eq(result, 1);
  }
  END_TEST

  START_TEST(test_is_greater_or_equal_9) {
    s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
    s21_decimal val2 = {{0x000003E9, 0, 0, 0x00020000}};
    int result = s21_is_greater_or_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_greater_or_equal_10) {
    s21_decimal val1 = {{150, 0, 0, 0x00020000}};
    s21_decimal val2 = {{15, 0, 0, 0x00010000}};
    int result = s21_is_greater_or_equal(val1, val2);
    ck_assert_int_eq(result, 1);
  }
  END_TEST

  START_TEST(test_is_greater_or_equal_11) {
    s21_decimal val1 = {{1500, 0, 0, 0x80020000}};
    s21_decimal val2 = {{900, 0, 0, 0x80020000}};
    int result = s21_is_greater_or_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_equal_1) {
    s21_decimal val1 = {{0x00000001, 0, 0, 0}};
    s21_decimal val2 = {{0x00000002, 0, 0, 0}};
    int result = s21_is_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_equal_2) {
    s21_decimal val1 = {{0x00000002, 0, 0, 0}};
    s21_decimal val2 = {{0x00000001, 0, 0, 0}};
    int result = s21_is_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_equal_3) {
    s21_decimal val1 = {{0x00000001, 0, 0, 0x80000000}};
    s21_decimal val2 = {{0x00000001, 0, 0, 0}};
    int result = s21_is_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_equal_4) {
    s21_decimal val1 = {{0x00000001, 0, 0, 0}};
    s21_decimal val2 = {{0x00000001, 0, 0, 0x80000000}};
    int result = s21_is_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_equal_5) {
    s21_decimal val1 = {{0x00000001, 0, 0, 0}};
    s21_decimal val2 = {{0x000003E8, 0, 0, 0x00020000}};
    int result = s21_is_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_equal_6) {
    s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
    s21_decimal val2 = {{0x00000001, 0, 0, 0}};
    int result = s21_is_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_equal_7) {
    s21_decimal val1 = {{0x00000001, 0, 0, 0}};
    s21_decimal val2 = {{0x00000001, 0, 0, 0}};
    int result = s21_is_equal(val1, val2);
    ck_assert_int_eq(result, 1);
  }
  END_TEST

  START_TEST(test_is_equal_8) {
    s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
    s21_decimal val2 = {{0x000003E7, 0, 0, 0x00020000}};
    int result = s21_is_equal(val1, val2);
    ck_assert_int_eq(result, 0);
  }
  END_TEST

  START_TEST(test_is_equal_9) {
    s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
    s21_decimal val2 = {{0x000003E9, 0, 0, 0x00020000}};
    int result = s21_is_equal(val1, val2);
    ck_assert_int_eq(result, 0);
    END_TEST

    START_TEST(test_is_equal_10) {
      s21_decimal val1 = {{150, 0, 0, 0x00020000}};
      s21_decimal val2 = {{15, 0, 0, 0x00010000}};
      int result = s21_is_equal(val1, val2);
      ck_assert_int_eq(result, 1);
    }
    END_TEST

    START_TEST(test_is_equal_11) {
      s21_decimal val1 = {{1500, 0, 0, 0x80020000}};
      s21_decimal val2 = {{900, 0, 0, 0x80020000}};
      int result = s21_is_equal(val1, val2);
      ck_assert_int_eq(result, 0);
    }
    END_TEST

    START_TEST(test_is_not_equal_1) {
      s21_decimal val1 = {{0x00000001, 0, 0, 0}};
      s21_decimal val2 = {{0x00000002, 0, 0, 0}};
      int result = s21_is_not_equal(val1, val2);
      ck_assert_int_eq(result, 1);
    }
    END_TEST

    START_TEST(test_is_not_equal_2) {
      s21_decimal val1 = {{0x00000002, 0, 0, 0}};
      s21_decimal val2 = {{0x00000001, 0, 0, 0}};
      int result = s21_is_not_equal(val1, val2);
      ck_assert_int_eq(result, 1);
    }
    END_TEST

    START_TEST(test_is_not_equal_3) {
      s21_decimal val1 = {{0x00000001, 0, 0, 0x80000000}};
      s21_decimal val2 = {{0x00000001, 0, 0, 0}};
      int result = s21_is_not_equal(val1, val2);
      ck_assert_int_eq(result, 1);
    }
    END_TEST

    START_TEST(test_is_not_equal_4) {
      s21_decimal val1 = {{0x00000001, 0, 0, 0}};
      s21_decimal val2 = {{0x00000001, 0, 0, 0x80000000}};
      int result = s21_is_not_equal(val1, val2);
      ck_assert_int_eq(result, 1);
    }
    END_TEST

    START_TEST(test_is_not_equal_5) {
      s21_decimal val1 = {{0x00000001, 0, 0, 0}};
      s21_decimal val2 = {{0x000003E8, 0, 0, 0x00020000}};
      int result = s21_is_not_equal(val1, val2);
      ck_assert_int_eq(result, 1);
    }
    END_TEST

    START_TEST(test_is_not_equal_6) {
      s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
      s21_decimal val2 = {{0x00000001, 0, 0, 0}};
      int result = s21_is_not_equal(val1, val2);
      ck_assert_int_eq(result, 1);
    }
    END_TEST

    START_TEST(test_is_not_equal_7) {
      s21_decimal val1 = {{0x00000001, 0, 0, 0}};
      s21_decimal val2 = {{0x00000001, 0, 0, 0}};
      int result = s21_is_not_equal(val1, val2);
      ck_assert_int_eq(result, 0);
    }
    END_TEST

    START_TEST(test_is_not_equal_8) {
      s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
      s21_decimal val2 = {{0x000003E7, 0, 0, 0x00020000}};
      int result = s21_is_not_equal(val1, val2);
      ck_assert_int_eq(result, 1);
    }
    END_TEST

    START_TEST(test_is_not_equal_9) {
      s21_decimal val1 = {{0x000003E8, 0, 0, 0x00020000}};
      s21_decimal val2 = {{0x000003E9, 0, 0, 0x00020000}};
      int result = s21_is_not_equal(val1, val2);
      ck_assert_int_eq(result, 1);
    }
    END_TEST

    START_TEST(test_is_not_equal_10) {
      s21_decimal val1 = {{150, 0, 0, 0x00020000}};
      s21_decimal val2 = {{15, 0, 0, 0x00010000}};
      int result = s21_is_not_equal(val1, val2);
      ck_assert_int_eq(result, 0);
    }
    END_TEST

    START_TEST(test_is_not_equal_11) {
      s21_decimal val1 = {{1500, 0, 0, 0x80020000}};
      s21_decimal val2 = {{900, 0, 0, 0x80020000}};
      int result = s21_is_not_equal(val1, val2);
      ck_assert_int_eq(result, 1);
    }
    END_TEST

    START_TEST(test_add_simple) {
      s21_decimal val1 = {{2, 0, 0, 0}};
      s21_decimal val2 = {{3, 0, 0, 0}};
      s21_decimal res = {0};
      int error = s21_add(val1, val2, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 5);
      ck_assert_int_eq(s21_get_sign(res), 0);
      ck_assert_int_eq(s21_get_scale(res), 0);
    }
    END_TEST

    START_TEST(test_add_zeroes) {
      s21_decimal val1 = {{0, 0, 0, 0}};
      s21_decimal val2 = {{0, 0, 0, 0}};
      s21_decimal res = {0};
      int error = s21_add(val1, val2, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
      ck_assert_int_eq(s21_get_scale(res), 0);
    }
    END_TEST

    START_TEST(test_sub_simple) {
      s21_decimal val1 = {{3, 0, 0, 0}};
      s21_decimal val2 = {{2, 0, 0, 0}};
      s21_decimal res = {0};
      int error = s21_sub(val1, val2, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 1);
      ck_assert_int_eq(s21_get_sign(res), 0);
      ck_assert_int_eq(s21_get_scale(res), 0);
    }
    END_TEST

    START_TEST(test_negate_positive) {
      s21_decimal value = {{12345, 0, 0, 0}};
      s21_decimal result;

      int error = s21_negate(value, &result);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(result.bits[0], 12345);
      ck_assert_int_eq(s21_get_sign(result), 1);
      ck_assert_int_eq(s21_get_scale(result), 0);
    }
    END_TEST

    START_TEST(test_negate_negative) {
      s21_decimal value = {{67890, 0, 0, 0x80000000}};
      s21_decimal result;

      int error = s21_negate(value, &result);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(result.bits[0], 67890);
      ck_assert_int_eq(s21_get_sign(result), 0);
      ck_assert_int_eq(s21_get_scale(result), 0);
    }
    END_TEST

    START_TEST(test_negate_zero) {
      s21_decimal value = {{0, 0, 0, 0}};
      s21_decimal result;

      int error = s21_negate(value, &result);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(result.bits[0], 0);
      ck_assert_int_eq(s21_get_sign(result), 1);
      ck_assert_int_eq(s21_get_scale(result), 0);
    }
    END_TEST

    START_TEST(test_negate_negative_zero) {
      s21_decimal value = {{0, 0, 0, 0x80000000}};
      s21_decimal result;

      int error = s21_negate(value, &result);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(result.bits[0], 0);
      ck_assert_int_eq(s21_get_sign(result), 0);
      ck_assert_int_eq(s21_get_scale(result), 0);
    }
    END_TEST

    START_TEST(test_negate_with_scale) {
      s21_decimal value = {{12345, 0, 0, 0x00010000}};
      s21_decimal result;

      int error = s21_negate(value, &result);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(result.bits[0], 12345);
      ck_assert_int_eq(s21_get_sign(result), 1);
      ck_assert_int_eq(s21_get_scale(result), 1);
    }
    END_TEST

    START_TEST(test_negate_large_number) {
      s21_decimal value = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
      s21_decimal result;

      int error = s21_negate(value, &result);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(result.bits[0] == value.bits[0], 1);
      ck_assert_int_eq(result.bits[1] == value.bits[1], 1);
      ck_assert_int_eq(result.bits[2] == value.bits[2], 1);
      ck_assert_int_eq(s21_get_sign(result), 1);
    }
    END_TEST

    START_TEST(test_add_two_negatives_overflow) {
      s21_decimal a = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
      s21_decimal b = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
      s21_decimal res;
      int err = s21_add(a, b, &res);
      ck_assert_int_eq(err, S21_DECIMAL_TOO_SMALL);
    }
    END_TEST

    START_TEST(test_add_mixed_negative_larger) {
      s21_decimal a = {{5, 0, 0, 0x80000000}};
      s21_decimal b = {{10, 0, 0, 0}};
      s21_decimal res;
      int err = s21_add(a, b, &res);
      ck_assert_int_eq(err, S21_DECIMAL_OK);
      ck_assert_uint_eq(res.bits[0], 5);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_add_mixed_positive_larger) {
      s21_decimal a = {{20, 0, 0, 0}};
      s21_decimal b = {{7, 0, 0, 0x80000000}};
      s21_decimal res;
      int err = s21_add(a, b, &res);
      ck_assert_int_eq(err, S21_DECIMAL_OK);
      ck_assert_uint_eq(res.bits[0], 13);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_add_overflow_then_round) {
      s21_decimal a = {{0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x001C0000}};
      s21_decimal b = {{0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x001C0000}};
      s21_decimal res;
      int err = s21_add(a, b, &res);
      ck_assert_int_eq(err, S21_DECIMAL_OK);
      ck_assert_uint_eq(s21_get_scale(res), 28);
    }
    END_TEST

    START_TEST(test_add_zero_zero) {
      s21_decimal a = {{0, 0, 0, 0}};
      s21_decimal b = {{0, 0, 0, 0x80000000}};
      s21_decimal res;
      int err = s21_add(a, b, &res);
      ck_assert_int_eq(err, S21_DECIMAL_OK);
      ck_assert_uint_eq(res.bits[0], 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_truncate_positive_scale) {
      s21_decimal val = {{12345, 0, 0, 0x00030000}};
      s21_decimal res;
      ck_assert_int_eq(s21_truncate(val, &res), S21_DECIMAL_OK);
      ck_assert_uint_eq(res.bits[0], 12);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_truncate_positive_simple) {
      s21_decimal val = {{55, 0, 0, 0x00010000}};
      s21_decimal res = {0};
      int error = s21_truncate(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_uint_eq(res.bits[0], 5);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_truncate_negative_simple) {
      s21_decimal val = {{55, 0, 0, 0x80010000}};
      s21_decimal res = {0};
      int error = s21_truncate(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_uint_eq(res.bits[0], 5);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 1);
    }
    END_TEST

    START_TEST(test_truncate_large_scale) {
      s21_decimal val = {{123456, 0, 0, 0x00020000}};
      s21_decimal res = {0};
      int error = s21_truncate(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_uint_eq(res.bits[0], 1234);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_truncate_negative_large_scale) {
      s21_decimal val = {{123456, 0, 0, 0x80020000}};
      s21_decimal res = {0};
      int error = s21_truncate(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_uint_eq(res.bits[0], 1234);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 1);
    }
    END_TEST

    START_TEST(test_truncate_no_fraction) {
      s21_decimal val = {{123, 0, 0, 0}};
      s21_decimal res = {0};
      int error = s21_truncate(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_uint_eq(res.bits[0], 123);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_truncate_zero) {
      s21_decimal val = {{0, 0, 0, 0}};
      s21_decimal res = {0};
      int error = s21_truncate(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_uint_eq(res.bits[0], 0);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_truncate_max_scale) {
      s21_decimal val = {{123456, 0, 0, 0x001C0000}};
      / s21_decimal res = {0};
      int error = s21_truncate(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_uint_eq(res.bits[0], 0);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_round_positive_simple) {
      s21_decimal val = {{55, 0, 0, 0x00010000}};
      s21_decimal res = {0};
      int error = s21_round(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 6);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_round_negative_simple) {
      s21_decimal val = {{55, 0, 0, 0x80010000}};
      s21_decimal res = {0};
      int error = s21_round(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 6);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 1);
    }
    END_TEST

    START_TEST(test_round_below_five) {
      s21_decimal val = {{54, 0, 0, 0x00010000}};
      s21_decimal res = {0};
      int error = s21_round(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 5);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_round_above_five) {
      s21_decimal val = {{56, 0, 0, 0x00010000}};
      s21_decimal res = {0};
      int error = s21_round(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 6);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_round_zero) {
      s21_decimal val = {{0, 0, 0, 0}};
      s21_decimal res = {0};
      int error = s21_round(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 0);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_round_large_scale) {
      s21_decimal val = {{123456, 0, 0, 0x00020000}};
      s21_decimal res = {0};
      int error = s21_round(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 1235);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_round_no_fraction) {
      s21_decimal val = {{123, 0, 0, 0}};
      s21_decimal res = {0};
      int error = s21_round(val, &res);
      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 123);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_large_numbers_multiplication) {
      s21_decimal large1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0x00000001, 0}};
      s21_decimal large2 = {{2, 0, 0, 0}};
      s21_decimal res = {0};

      int error = s21_mul(large1, large2, &res);

      ck_assert(error == S21_DECIMAL_OK || error == S21_DECIMAL_TOO_LARGE);
    }
    END_TEST

    START_TEST(test_truncate_large_numbers) {
      s21_decimal val = {{0xFFFFFFFF, 0xFFFFFFFF, 0, 0x00050000}};
      s21_decimal res = {0};
      int error = s21_truncate(val, &res);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(s21_get_scale(res), 0);

      ck_assert(res.bits[0] != 0 || res.bits[1] != 0 || res.bits[2] != 0);
    }
    END_TEST

    START_TEST(test_truncate_negative_large) {
      s21_decimal val = {{0x7FFFFFFF, 0x7FFFFFFF, 0, 0x80030000}};
      s21_decimal res = {0};
      int error = s21_truncate(val, &res);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(s21_get_sign(res), 1);
      ck_assert_int_eq(s21_get_scale(res), 0);
    }
    END_TEST

    START_TEST(test_floor_large_numbers) {
      s21_decimal val = {{0x12345678, 0x87654321, 0, 0x00020000}};
      s21_decimal res = {0};
      int error = s21_floor(val, &res);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert(res.bits[0] != 0 || res.bits[1] != 0 || res.bits[2] != 0);
    }
    END_TEST

    START_TEST(test_floor_negative_large) {
      s21_decimal val = {{0x12345678, 0x87654321, 0, 0x80020000}};
      s21_decimal res = {0};
      int error = s21_floor(val, &res);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(s21_get_sign(res), 1);
      ck_assert_int_eq(s21_get_scale(res), 0);
    }
    END_TEST

    START_TEST(test_floor_zero_scale) {
      s21_decimal val = {{12345, 0, 0, 0}};
      s21_decimal res = {0};
      int error = s21_floor(val, &res);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 12345);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_floor_negative_zero_scale) {
      s21_decimal val = {{12345, 0, 0, 0x80000000}};
      s21_decimal res = {0};
      int error = s21_floor(val, &res);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 12345);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 1);
    }
    END_TEST

    START_TEST(test_truncate_edge_cases) {
      s21_decimal val = {{0, 0, 0, 0x001C0000}};
      s21_decimal res = {0};
      int error = s21_truncate(val, &res);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 0);
      ck_assert_int_eq(s21_get_scale(res), 0);
    }
    END_TEST

    START_TEST(test_floor_edge_case) {
      s21_decimal val = {{1, 0, 0, 0x00010000}};
      s21_decimal res = {0};
      int error = s21_floor(val, &res);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 0);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 0);
    }
    END_TEST

    START_TEST(test_floor_negative_edge_case) {
      s21_decimal val = {{1, 0, 0, 0x80010000}};
      s21_decimal res = {0};
      int error = s21_floor(val, &res);

      ck_assert_int_eq(error, S21_DECIMAL_OK);
      ck_assert_int_eq(res.bits[0], 1);
      ck_assert_int_eq(s21_get_scale(res), 0);
      ck_assert_int_eq(s21_get_sign(res), 1);
    }
    END_TEST

    Suite *s21_decimal_suite(void) {
      Suite *s = suite_create("s21_decimal");
      TCase *tc = tcase_create("Core");
      tcase_add_test(tc, test_mul_simple);
      tcase_add_test(tc, test_mul_with_scale);
      tcase_add_test(tc, test_mul_negative);
      tcase_add_test(tc, test_mul_large);
      tcase_add_test(tc, test_mul_overflow_shift);
      tcase_add_test(tc, test_mul_overflow_add);
      tcase_add_test(tc, test_mul_large_scale);
      tcase_add_test(tc, test_mul_negative_large_scale);
      tcase_add_test(tc, test_mul_high_bits);
      tcase_add_test(tc, test_mul_extreme_scale);
      tcase_add_test(tc, test_mul_negative_overflow);

      tcase_add_test(tc, test_div_simple);
      tcase_add_test(tc, test_div_by_zero);

      tcase_add_test(tc, test_div_negative_result);
      tcase_add_test(tc, test_div_both_negative);
      tcase_add_test(tc, test_div_large_quotient);
      tcase_add_test(tc, test_div_with_remainder);
      tcase_add_test(tc, test_div_small_scale_difference);
      tcase_add_test(tc, test_div_large_numbers_simple);
      tcase_add_test(tc, test_div_very_large_scale);
      tcase_add_test(tc, test_div_edge_case_zero_scale);
      tcase_add_test(tc, test_div_maximum_values);
      tcase_add_test(tc, test_div_with_scale);

      tcase_add_test(tc, test_floor_positive);
      tcase_add_test(tc, test_floor_negative);
      tcase_add_test(tc, test_floor_no_fraction);
      tcase_add_test(tc, test_bank_round);

      tcase_add_test(tc, test_is_less_1);
      tcase_add_test(tc, test_is_less_2);
      tcase_add_test(tc, test_is_less_3);
      tcase_add_test(tc, test_is_less_4);
      tcase_add_test(tc, test_is_less_5);
      tcase_add_test(tc, test_is_less_6);
      tcase_add_test(tc, test_is_less_7);
      tcase_add_test(tc, test_is_less_8);
      tcase_add_test(tc, test_is_less_9);
      tcase_add_test(tc, test_is_less_10);
      tcase_add_test(tc, test_is_less_11);

      tcase_add_test(tc, test_is_less_or_equal_1);
      tcase_add_test(tc, test_is_less_or_equal_2);
      tcase_add_test(tc, test_is_less_or_equal_3);
      tcase_add_test(tc, test_is_less_or_equal_4);
      tcase_add_test(tc, test_is_less_or_equal_5);
      tcase_add_test(tc, test_is_less_or_equal_6);
      tcase_add_test(tc, test_is_less_or_equal_7);
      tcase_add_test(tc, test_is_less_or_equal_8);
      tcase_add_test(tc, test_is_less_or_equal_9);
      tcase_add_test(tc, test_is_less_or_equal_10);
      tcase_add_test(tc, test_is_less_or_equal_11);

      tcase_add_test(tc, test_is_greater_1);
      tcase_add_test(tc, test_is_greater_2);
      tcase_add_test(tc, test_is_greater_3);
      tcase_add_test(tc, test_is_greater_4);
      tcase_add_test(tc, test_is_greater_5);
      tcase_add_test(tc, test_is_greater_6);
      tcase_add_test(tc, test_is_greater_7);
      tcase_add_test(tc, test_is_greater_8);
      tcase_add_test(tc, test_is_greater_9);
      tcase_add_test(tc, test_is_greater_10);
      tcase_add_test(tc, test_is_greater_11);

      tcase_add_test(tc, test_is_greater_or_equal_1);
      tcase_add_test(tc, test_is_greater_or_equal_2);
      tcase_add_test(tc, test_is_greater_or_equal_3);
      tcase_add_test(tc, test_is_greater_or_equal_4);
      tcase_add_test(tc, test_is_greater_or_equal_5);
      tcase_add_test(tc, test_is_greater_or_equal_6);
      tcase_add_test(tc, test_is_greater_or_equal_7);
      tcase_add_test(tc, test_is_greater_or_equal_8);
      tcase_add_test(tc, test_is_greater_or_equal_9);
      tcase_add_test(tc, test_is_greater_or_equal_10);
      tcase_add_test(tc, test_is_greater_or_equal_11);

      tcase_add_test(tc, test_is_equal_1);
      tcase_add_test(tc, test_is_equal_2);
      tcase_add_test(tc, test_is_equal_3);
      tcase_add_test(tc, test_is_equal_4);
      tcase_add_test(tc, test_is_equal_5);
      tcase_add_test(tc, test_is_equal_6);
      tcase_add_test(tc, test_is_equal_7);
      tcase_add_test(tc, test_is_equal_8);
      tcase_add_test(tc, test_is_equal_9);
      tcase_add_test(tc, test_is_equal_10);
      tcase_add_test(tc, test_is_equal_11);

      tcase_add_test(tc, test_is_not_equal_1);
      tcase_add_test(tc, test_is_not_equal_2);
      tcase_add_test(tc, test_is_not_equal_3);
      tcase_add_test(tc, test_is_not_equal_4);
      tcase_add_test(tc, test_is_not_equal_5);
      tcase_add_test(tc, test_is_not_equal_6);
      tcase_add_test(tc, test_is_not_equal_7);
      tcase_add_test(tc, test_is_not_equal_8);
      tcase_add_test(tc, test_is_not_equal_9);
      tcase_add_test(tc, test_is_not_equal_10);
      tcase_add_test(tc, test_is_not_equal_11);

      tcase_add_test(tc, test_add_simple);
      tcase_add_test(tc, test_add_zeroes);
      tcase_add_test(tc, test_sub_simple);
      tcase_add_test(tc, test_int_to_decimal);
      tcase_add_test(tc, test_negative_int);
      tcase_add_test(tc, test_float_to_decimal);
      tcase_add_test(tc, test_float_small_error);

      tcase_add_test(tc, test_negate_positive);
      tcase_add_test(tc, test_negate_negative);
      tcase_add_test(tc, test_negate_zero);
      tcase_add_test(tc, test_negate_negative_zero);
      tcase_add_test(tc, test_negate_with_scale);
      tcase_add_test(tc, test_negate_large_number);

      tcase_add_test(tc, test_add_two_negatives_overflow);
      tcase_add_test(tc, test_add_mixed_negative_larger);
      tcase_add_test(tc, test_add_mixed_positive_larger);
      tcase_add_test(tc, test_add_overflow_then_round);
      tcase_add_test(tc, test_add_zero_zero);

      tcase_add_test(tc, test_truncate_positive_scale);
      tcase_add_test(tc, test_truncate_no_fraction);

      tcase_add_test(tc, test_truncate_positive_simple);
      tcase_add_test(tc, test_truncate_negative_simple);
      tcase_add_test(tc, test_truncate_large_scale);
      tcase_add_test(tc, test_truncate_negative_large_scale);
      tcase_add_test(tc, test_truncate_no_fraction);
      tcase_add_test(tc, test_truncate_zero);
      tcase_add_test(tc, test_truncate_max_scale);

      tcase_add_test(tc, test_round_positive_simple);
      tcase_add_test(tc, test_round_negative_simple);
      tcase_add_test(tc, test_round_below_five);
      tcase_add_test(tc, test_round_above_five);
      tcase_add_test(tc, test_round_zero);
      tcase_add_test(tc, test_round_large_scale);
      tcase_add_test(tc, test_round_no_fraction);

      tcase_add_test(tc, test_large_numbers_multiplication);

      tcase_add_test(tc, test_truncate_large_numbers);
      tcase_add_test(tc, test_truncate_negative_large);
      tcase_add_test(tc, test_floor_large_numbers);
      tcase_add_test(tc, test_floor_negative_large);
      tcase_add_test(tc, test_floor_zero_scale);
      tcase_add_test(tc, test_floor_negative_zero_scale);
      tcase_add_test(tc, test_truncate_edge_cases);
      tcase_add_test(tc, test_floor_edge_case);
      tcase_add_test(tc, test_floor_negative_edge_case);

      suite_add_tcase(s, tc);
      return s;
    }

    int main(void) {
      Suite *s = s21_decimal_suite();
      SRunner *sr = srunner_create(s);
      srunner_run_all(sr, CK_NORMAL);
      int nf = srunner_ntests_failed(sr);
      srunner_free(sr);
      return (nf == 0) ? 0 : 1;
    }