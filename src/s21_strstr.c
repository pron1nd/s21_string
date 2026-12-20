#include "s21_string.h"

char *s21_strstr(const char *s, const char *sub) {
  if (!s) return S21_NULL;
  int i = 0, found = 0;
  char *res = S21_NULL;
  s21_size_t lenS = s21_strlen(s);
  s21_size_t lenSub = s21_strlen(sub);
  if (lenSub == 0) {
    res = (char *)&s[i];
    found = 1;
  } else if (lenS < lenSub)
    found = 1;
  while (s[i] != '\0' && !found) {
    int j = 0;
    while (j < (int)lenSub && (i + j) < (int)lenS && s[i + j] == sub[j]) j++;
    if (j == (int)lenSub) {
      res = (char *)&s[i];
      found = 1;
    } else
      i++;
  }
  return res;
}
