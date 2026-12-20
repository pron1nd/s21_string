#include "s21_string.h"

static int is_delim(char c, const char *delim) {
  int res = 0;
  while (*delim) {
    if (c == *delim) {
      res = 1;
      break;
    }
    delim++;
  }
  return res;
}

char *s21_strtok(char *str, const char *delim) {
  static char *last = S21_NULL;
  if (str) {
    last = str;
  }

  if (!last) {
    return S21_NULL;
  }

  while (*last && is_delim(*last, delim)) {
    last++;
  }

  if (*last == '\0') {
    last = S21_NULL;
    return S21_NULL;
  }

  char *token_start = last;

  while (*last) {
    if (is_delim(*last, delim)) {
      *last = '\0';
      last++;
      return token_start;
    }
    last++;
  }

  last = S21_NULL;
  return token_start;
}