#include "s21_string.h"

int s21_memcmp(const void *str1, const void *str2, s21_size_t n) {
  const unsigned char *l1 = str1;
  const unsigned char *l2 = str2;

  for (s21_size_t i = 0; n > i; i++) {
    if (l1[i] != l2[i]) return l1[i] - l2[i];
  }

  return 0;
}
