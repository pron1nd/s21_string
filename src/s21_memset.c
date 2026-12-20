#include "s21_string.h"

void *s21_memset(void *str, int c, s21_size_t n) {
  unsigned char *tmp = (unsigned char *)str;
  unsigned char value = (unsigned char)c;
  s21_size_t i = 0;

  while (i < n) {
    tmp[i] = value;
    i++;
  }
  return str;
}