CC=gcc
CFLAGS=-Wall -Wextra -Werror -std=c11
GCOV_FLAGS=--coverage
LIB=s21_string.a

SRC = s21_memchr.c \
      s21_memcmp.c \
      s21_memcpy.c \
      s21_memset.c \
      s21_sprintf.c \
      s21_strchr.c \
      s21_strcspn.c \
      s21_strerror.c \
      s21_strlen.c \
      s21_strncat.c \
      s21_strncmp.c \
      s21_strncpy.c \
      s21_strpbrk.c \
      s21_strrchr.c \
      s21_strstr.c \
      s21_strtok.c \
      s21_sscanf.c

OBJ=$(SRC:.c=.o)

UNAME := $(shell uname)

ifeq ($(UNAME), Linux)
CHECK_FLAGS=$(shell pkg-config --cflags --libs check) -lm -lpthread -lrt -lsubunit -fsanitize=address -g
else
CHECK_FLAGS=$(shell pkg-config --cflags --libs check) -lm
endif

all: $(LIB)

$(LIB): $(OBJ)
	ar rcs $(LIB) $(OBJ)
	ranlib $(LIB)

%.o: %.c s21_string.h
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB)
	$(CC) $(CFLAGS) s21_test.c $(LIB) -o test $(CHECK_FLAGS)
	./test

gcov_report:
	$(MAKE) clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(SRC) s21_test.c -o test_gcov $(CHECK_FLAGS)
	./test_gcov
	lcov -t "s21_string" -o coverage.info -c -d .
	genhtml coverage.info -o report

clean:
	rm -rf *.o *.a test test_gcov
	rm -rf *.gcda *.gcno *.info report

rebuild: clean all

.PHONY: all clean test rebuild gcov_report