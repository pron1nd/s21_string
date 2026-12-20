#include "s21_string.h"

char *s21_strrchr(const char *s, int c) {
  if (!s) return S21_NULL;
  char *res = S21_NULL;
  int i = 0, end = 0;
  while (!end) {
    if (s[i] == (char)c) res = (char *)&s[i];
    if (s[i] == '\0') end = 1;
    i++;
  }
  return res;
}
