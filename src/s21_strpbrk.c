#include "s21_string.h"

char *s21_strpbrk(const char *s, const char *sym) {
  if (!s || !sym) return S21_NULL;
  int i = 0, found = 0;
  char *res = S21_NULL;
  while (s[i] != '\0' && !found) {
    int j = 0;
    while (sym[j] != '\0' && !found) {
      if (s[i] == sym[j]) {
        res = (char *)&s[i];
        found = 1;
      } else
        j++;
    }
    i++;
  }
  return res;
}
