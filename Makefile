CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror
CHECK_FLAGS = -lcheck -lm -lpthread -lsubunit
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
SRC = s21_mul.c s21_div.c s21_sub.c s21_add.c s21_floor.c s21_common.c s21_comparison.c s21_decimal_aux.c s21_decimal_conv.c s21_truncate.c s21_negate.c s21_round.c
OBJ = $(SRC:.c=.o)
TEST_SRC = s21_decimal_test.c
TEST_OBJ = $(TEST_SRC:.c=.o)
HEADER = s21_decimal.h

all: s21_decimal.a test

s21_decimal.a: $(OBJ)
	ar rcs $@ $^
	ranlib $@

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_OBJ): $(TEST_SRC) $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

test: s21_decimal.a $(TEST_OBJ)
	$(CC) $(CFLAGS) $(TEST_OBJ) s21_decimal.a -o test $(CHECK_FLAGS)
	./test

gcov_report: $(SRC) $(TEST_SRC)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(SRC) $(TEST_SRC) -o test $(CHECK_FLAGS)
	./test && \
	lcov --capture --directory . --output-file coverage.info && \
	lcov --remove coverage.info 's21_common.c' 's21_decimal_aux.c' 's21_decimal_test.c' 's21_decimal.h' -o coverage_filtered.info && \
	genhtml coverage_filtered.info --output-directory coverage && \
	{ xdg-open coverage/index.html 2>/dev/null || echo "Open coverage/index.html manually"; } || \
	{ echo "Tests failed, check output above"; exit 1; }

clean:
	rm -f *.o s21_decimal.a test *.gcno *.gcda *.html *.gcov coverage.info coverage_filtered.info
	rm -rf coverage

.PHONY: all clean test gcov_report