#include "s21_string.h"

void *s21_memchr(const void *str, int c, s21_size_t n) {
  const unsigned char *p = str;

  for (s21_size_t i = 0; n > i; i++) {
    unsigned char l = *(p + i);

    if (l == (unsigned char)c) return (void *)(p + i);
  }
  return S21_NULL;
}
