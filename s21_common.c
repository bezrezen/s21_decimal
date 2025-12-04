#include "s21_decimal.h"

int s21_get_sign(s21_decimal value) { return (value.bits[3] >> 31) & 1; }

int s21_get_scale(s21_decimal value) { return (value.bits[3] >> 16) & 0xFF; }

void s21_set_sign(s21_decimal *value, int sign) {
  if (sign)
    value->bits[3] |= (1U << 31);
  else
    value->bits[3] &= ~(1U << 31);
}

void s21_set_scale(s21_decimal *value, int scale) {
  value->bits[3] &= ~(0xFF << 16);
  value->bits[3] |= (scale & 0xFF) << 16;
}

void s21_clear_decimal(s21_decimal *value) {
  memset(value->bits, 0, sizeof(value->bits));
}

int s21_normalize(s21_decimal *value_1, s21_decimal *value_2) {
  int scale1 = s21_get_scale(*value_1);
  int scale2 = s21_get_scale(*value_2);
  if (scale1 == scale2) return S21_DECIMAL_OK;

  if (scale1 < scale2) {
    int diff = scale2 - scale1;
    for (int i = 0; i < diff; i++) {
      s21_decimal temp = *value_1;
      s21_clear_decimal(value_1);
      for (int j = 0; j < 10; j++) {
        s21_decimal sum = {0};
        if (s21_add_mantissa(*value_1, temp, &sum))
          return S21_DECIMAL_TOO_LARGE;
        *value_1 = sum;
      }
    }
    s21_set_scale(value_1, scale2);
  } else {
    int diff = scale1 - scale2;
    for (int i = 0; i < diff; i++) {
      s21_decimal temp = *value_2;
      s21_clear_decimal(value_2);
      for (int j = 0; j < 10; j++) {
        s21_decimal sum = {0};
        if (s21_add_mantissa(*value_2, temp, &sum))
          return S21_DECIMAL_TOO_LARGE;
        *value_2 = sum;
      }
    }
    s21_set_scale(value_2, scale1);
  }
  return S21_DECIMAL_OK;
}

int s21_is_zero(s21_decimal value) {
  return value.bits[0] == 0 && value.bits[1] == 0 && value.bits[2] == 0;
}

int s21_shift_left(s21_decimal *value, int shift) {
  for (int i = 0; i < shift; i++) {
    int carry = 0;
    for (int j = 0; j < 3; j++) {
      int new_carry = (value->bits[j] & 0x80000000) >> 31;
      value->bits[j] = (value->bits[j] << 1) | carry;
      carry = new_carry;
    }
    if (carry) return 1;
  }
  return 0;
}

int s21_shift_right(s21_decimal *value, int shift) {
  for (int i = 0; i < shift; i++) {
    int borrow = 0;
    for (int j = 2; j >= 0; j--) {
      int new_borrow = value->bits[j] & 1;
      value->bits[j] = (value->bits[j] >> 1) | (borrow << 31);
      borrow = new_borrow;
    }
  }
  return 0;
}

int s21_compare_mantissa(s21_decimal value_1, s21_decimal value_2) {
  for (int i = 2; i >= 0; i--) {
    if ((unsigned int)value_1.bits[i] > (unsigned int)value_2.bits[i]) return 1;
    if ((unsigned int)value_1.bits[i] < (unsigned int)value_2.bits[i])
      return -1;
  }
  return 0;
}

void s21_bank_round(s21_decimal *value, int scale_diff) {
  if (scale_diff <= 0) return;

  int original_scale = s21_get_scale(*value);
  int sign = s21_get_sign(*value);

  s21_set_sign(value, 0);

  if (value->bits[1] == 0 && value->bits[2] == 0 && original_scale <= 10) {
    uint64_t mantissa = (uint64_t)value->bits[0];
    uint64_t divisor = 1;

    for (int i = 0; i < scale_diff && i < 12; i++) {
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
        value->bits[0] = (uint32_t)integer_part;
      }
    }
  }
  s21_set_scale(value, 0);
  s21_set_sign(value, sign);
}

int s21_get_bit(s21_decimal number, int bit) {
  int sign;
  if ((number.bits[bit / 32] & (1 << bit % 32)) == 0) {
    sign = 0;
  } else {
    sign = 1;
  }
  return sign;
}

void s21_set_bit(s21_decimal *number, int bit, int sign) {
  if (sign == 0) {
    number->bits[bit / 32] = number->bits[bit / 32] & ~(1 << bit % 32);
  } else {
    number->bits[bit / 32] = number->bits[bit / 32] | (1 << bit % 32);
  }
}

void s21_initial_num(s21_decimal *number) {
  for (int i = 0; i < 128; i++) {
    s21_set_bit(number, i, 0);
  }
}

int s21_add_simple(s21_decimal dec1, s21_decimal dec2, s21_decimal *result) {
  s21_initial_num(result);
  int rank = 0;
  for (int i = 0; i < 96; i++) {
    int bit_dec1 = s21_get_bit(dec1, i);
    int bit_dec2 = s21_get_bit(dec2, i);

    s21_set_bit(result, i, bit_dec1 ^ bit_dec2 ^ rank);

    rank = (bit_dec1 && bit_dec2) || (bit_dec1 && rank) || (bit_dec2 && rank);
  }

  return rank;
}

void s21_sub_simple(s21_decimal dec1, s21_decimal dec2, s21_decimal *result) {
  s21_initial_num(result);
  for (int i = 0; i < 96; i++) {
    int bit_dec1 = s21_get_bit(dec1, i);
    int bit_dec2 = s21_get_bit(dec2, i);

    s21_set_bit(result, i, bit_dec1 ^ bit_dec2);

    if (!bit_dec1 && bit_dec2) {
      int k = i + 1;
      while ((bit_dec1 = s21_get_bit(dec1, k)) != 1) {
        s21_set_bit(&dec1, k, 1);
        k++;
      }
      s21_set_bit(&dec1, k, 0);
    }
  }
}

int s21_left_shift(s21_decimal *number) {
  int is_overflow = s21_get_bit(*number, 95);
  for (int i = 95; i >= 0; i--) {
    if (i != 0) {
      s21_set_bit(number, i, s21_get_bit(*number, i - 1));
    } else {
      s21_set_bit(number, i, 0);
    }
  }
  return is_overflow;
}

int s21_right_shift(s21_decimal *number) {
  int is_overflow = s21_get_bit(*number, 1);
  for (int i = 0; i < 96; i++) {
    if (i != 95) {
      s21_set_bit(number, i, s21_get_bit(*number, i + 1));
    } else {
      s21_set_bit(number, i, 0);
    }
  }
  return is_overflow;
}

int s21_mul_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result) {
  s21_clear_decimal(result);

  uint64_t temp[6] = {0};

  for (int i = 0; i < 3; i++) {
    uint64_t carry = 0;
    for (int j = 0; j < 3; j++) {
      if (i + j < 6) {
        uint64_t mul = (uint64_t)(unsigned int)value_1.bits[i] *
                           (unsigned int)value_2.bits[j] +
                       temp[i + j] + carry;
        temp[i + j] = mul & 0xFFFFFFFFU;
        carry = mul >> 32;
      }
    }
    if (i + 3 < 6 && carry) {
      int k = i + 3;
      while (k < 6 && carry) {
        uint64_t sum = temp[k] + carry;
        temp[k] = sum & 0xFFFFFFFFU;
        carry = sum >> 32;
        k++;
      }
    }
  }

  if (temp[3] != 0 || temp[4] != 0 || temp[5] != 0) {
    return S21_DECIMAL_TOO_LARGE;
  }

  for (int i = 0; i < 3; i++) {
    result->bits[i] = (int)temp[i];
  }

  return S21_DECIMAL_OK;
}

int s21_div_mantissa(s21_decimal dividend, s21_decimal divisor,
                     s21_decimal *quotient, s21_decimal *remainder) {
  s21_clear_decimal(quotient);
  s21_clear_decimal(remainder);

  if (s21_is_zero(divisor)) {
    return S21_DECIMAL_DIV_BY_ZERO;
  }

  if (dividend.bits[1] == 0 && dividend.bits[2] == 0 && divisor.bits[1] == 0 &&
      divisor.bits[2] == 0) {
    uint64_t div_mantissa = (uint64_t)dividend.bits[0];
    uint64_t divsor_mantissa = (uint64_t)divisor.bits[0];

    if (divsor_mantissa == 0) return S21_DECIMAL_DIV_BY_ZERO;

    uint64_t q = div_mantissa / divsor_mantissa;
    uint64_t r = div_mantissa % divsor_mantissa;

    if (q <= UINT32_MAX) {
      quotient->bits[0] = (uint32_t)q;
      remainder->bits[0] = (uint32_t)r;
      return S21_DECIMAL_OK;
    }
  }

  if (divisor.bits[0] != 0) {
    quotient->bits[0] = dividend.bits[0] / divisor.bits[0];
    remainder->bits[0] = dividend.bits[0] % divisor.bits[0];
    return S21_DECIMAL_OK;
  }

  return S21_DECIMAL_DIV_BY_ZERO;
}

int s21_add_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result) {
  s21_clear_decimal(result);

  uint64_t carry = 0;
  for (int i = 0; i < 3; i++) {
    uint64_t sum = (uint64_t)(unsigned int)value_1.bits[i] +
                   (unsigned int)value_2.bits[i] + carry;
    result->bits[i] = (int)(sum & 0xFFFFFFFFU);
    carry = sum >> 32;
  }

  if (carry) return S21_DECIMAL_TOO_LARGE;

  return S21_DECIMAL_OK;
}

int s21_sub_mantissa(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result) {
  s21_clear_decimal(result);

  int64_t borrow = 0;
  for (int i = 0; i < 3; i++) {
    int64_t diff = (int64_t)(unsigned int)value_1.bits[i] -
                   (unsigned int)value_2.bits[i] - borrow;
    if (diff < 0) {
      diff += 0x100000000LL;
      borrow = 1;
    } else {
      borrow = 0;
    }
    result->bits[i] = (int)(diff & 0xFFFFFFFFU);
  }

  return S21_DECIMAL_OK;
}