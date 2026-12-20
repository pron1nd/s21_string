#include "s21_string.h"

s21_size_t s21_strlen(const char *s) {
  if (!s) return 0;
  s21_size_t count = 0;
  int i = 0;
  while (s[i] != '\0') {
    count++;
    i++;
  }
  return count;
}
