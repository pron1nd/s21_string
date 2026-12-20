#include "s21_string.h"

char *s21_strchr(const char *str, int c) {
  char *result = S21_NULL;

  if (str != S21_NULL) {
    int stop = 0;

    while (!stop) {
      if ((unsigned char)*str == (unsigned char)c) {
        result = (char *)str;
        stop = 1;
      } else if (*str == '\0') {
        stop = 1;
      } else {
        str++;
      }
    }
  }
  return result;
}