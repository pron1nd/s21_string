#include <stdarg.h>

#include "s21_string.h"

typedef struct {
  int plus, minus, space, width, dot, acc, h, l;
  char res;
} flags;

int parse(const char *format, int i, flags *fl);

int s21_sscanf(const char *str, const char *format, ...);
void process_format_specifier(const char *format, int *format_pos,
                              const char *str, int *str_pos, va_list *args,
                              int *count, int *match_failed);
void process_regular_character(const char *format, int *format_pos,
                               const char *str, int *str_pos,
                               int *match_failed);
int skip_spaces(const char *str, int pos);
int is_digit(char c);
int is_space(char c);
void dispatch_specifier(flags *fl, const char *str, int *str_pos, va_list *args,
                        int *count);
int parse_integer(const char *str, int pos, long long *value, int width);
int parse_unsigned(const char *str, int pos, unsigned long long *value,
                   int width);
int parse_float_parts(const char *str, int pos, long long *whole,
                      long double *frac, int *frac_digits, int width);
int parse_float(const char *str, int pos, long double *value, int width);
int parse_string(const char *str, int pos, char *buffer, int width, int dot,
                 int acc);
int parse_char(const char *str, int pos, char *ch);
int was_integer_read(int old_pos, int new_pos, long long value, const char *str,
                     int start_pos);
int was_unsigned_read(int old_pos, int new_pos, unsigned long long value,
                      const char *str, int start_pos);
void handle_digit_specifier(flags *fl, const char *str, int *str_pos,
                            va_list *args, int *count);
void handle_float_specifier(flags *fl, const char *str, int *str_pos,
                            va_list *args, int *count);
void handle_string_specifier(flags *fl, const char *str, int *str_pos,
                             va_list *args, int *count);
void handle_char_specifier(const char *str, int *str_pos, va_list *args,
                           int *count);
void handle_percent_specifier(const char *str, int *str_pos);
int check_format_char_match(char format_char, char str_char);

int s21_sscanf(const char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);

  int format_pos = 0;
  int str_pos = 0;
  int count = 0;
  int match_failed = 0;
  int end_of_string = 0;

  if (str != S21_NULL && str[0] != '\0') {
    while (format[format_pos] != '\0' && !match_failed && !end_of_string) {
      if (str[str_pos] == '\0') {
        end_of_string = 1;
      } else if (format[format_pos] == '%') {
        process_format_specifier(format, &format_pos, str, &str_pos, &args,
                                 &count, &match_failed);
      } else if (is_space(format[format_pos])) {
        format_pos++;
        str_pos = skip_spaces(str, str_pos);
      } else {
        process_regular_character(format, &format_pos, str, &str_pos,
                                  &match_failed);
      }
    }

    if (match_failed && count == 0) {
      count = -1;
    }
  } else {
    count = -1;
  }

  va_end(args);

  return count;
}

void process_format_specifier(const char *format, int *format_pos,
                              const char *str, int *str_pos, va_list *args,
                              int *count, int *match_failed) {
  flags fl = {0};
  *format_pos = parse(format, *format_pos, &fl);

  if (fl.res != 'c') {
    *str_pos = skip_spaces(str, *str_pos);
  }

  if (fl.res != '\0') {
    dispatch_specifier(&fl, str, str_pos, args, count);
  } else {
    *match_failed = 1;
  }
}

int parse(const char *format, int i, flags *fl) {
  int j = i + 1;

  fl->plus = 0;
  fl->minus = 0;
  fl->space = 0;
  fl->width = 0;
  fl->dot = 0;
  fl->acc = 0;
  fl->h = 0;
  fl->l = 0;
  fl->res = '\0';

  while (format[j] >= '0' && format[j] <= '9') {
    fl->width = fl->width * 10 + (format[j] - '0');
    j++;
  }

  if (format[j] == '.') {
    fl->dot = 1;
    j++;

    while (format[j] >= '0' && format[j] <= '9') {
      fl->acc = fl->acc * 10 + (format[j] - '0');
      j++;
    }
  }

  if (format[j] == 'h') {
    fl->h = 1;
    j++;
  } else if (format[j] == 'l') {
    fl->l = 1;
    j++;
  }

  switch (format[j]) {
    case 'd':
    case 'u':
    case 'f':
    case 's':
    case 'c':
    case '%':
      fl->res = format[j];
      j++;
      break;

    default:
      fl->res = '\0';
      break;
  }

  return j;
}

void process_regular_character(const char *format, int *format_pos,
                               const char *str, int *str_pos,
                               int *match_failed) {
  if (check_format_char_match(format[*format_pos], str[*str_pos])) {
    *format_pos = *format_pos + 1;
    *str_pos = *str_pos + 1;
  } else {
    *match_failed = 1;
  }
}

int skip_spaces(const char *str, int pos) {
  int result = pos;
  while (str[result] != '\0' && is_space(str[result])) {
    result++;
  }
  return result;
}

int is_digit(char c) { return (c >= '0' && c <= '9'); }

int is_space(char c) { return (c == ' ' || c == '\t' || c == '\n'); }

void dispatch_specifier(flags *fl, const char *str, int *str_pos, va_list *args,
                        int *count) {
  if (fl->res == 'd' || fl->res == 'u') {
    handle_digit_specifier(fl, str, str_pos, args, count);
  } else if (fl->res == 'f') {
    handle_float_specifier(fl, str, str_pos, args, count);
  } else if (fl->res == 's') {
    handle_string_specifier(fl, str, str_pos, args, count);
  } else if (fl->res == 'c') {
    handle_char_specifier(str, str_pos, args, count);
  } else if (fl->res == '%') {
    handle_percent_specifier(str, str_pos);
  }
}

int parse_integer(const char *str, int pos, long long *value, int width) {
  int result = pos;
  int sign = 1;
  long long num = 0;
  int chars_read = 0;
  int has_digits = 0;

  if (str[result] == '-') {
    sign = -1;
    result++;
    chars_read++;
  } else if (str[result] == '+') {
    result++;
    chars_read++;
  }

  while (str[result] != '\0' && is_digit(str[result]) &&
         (width == 0 || chars_read < width)) {
    num = num * 10 + (str[result] - '0');
    result++;
    chars_read++;
    has_digits = 1;
  }

  if (has_digits) {
    *value = sign * num;
  } else {
    *value = 0;
    result = pos;
  }

  return result;
}

int parse_unsigned(const char *str, int pos, unsigned long long *value,
                   int width) {
  int result = pos;
  unsigned long long num = 0;
  int chars_read = 0;
  int has_digits = 0;

  while (str[result] != '\0' && is_digit(str[result]) &&
         (width == 0 || chars_read < width)) {
    num = num * 10 + (str[result] - '0');
    result++;
    chars_read++;
    has_digits = 1;
  }

  if (has_digits) {
    *value = num;
  } else {
    *value = 0;
    result = pos;
  }

  return result;
}

int parse_float_parts(const char *str, int pos, long long *whole,
                      long double *frac, int *frac_digits, int width) {
  int result = pos;
  long long whole_part = 0;
  long double frac_part = 0.0;
  int digits = 0;
  int chars_read = 0;

  while (str[result] != '\0' && is_digit(str[result]) &&
         (width == 0 || chars_read < width)) {
    whole_part = whole_part * 10 + (str[result] - '0');
    result++;
    chars_read++;
  }

  if (str[result] == '.' && (width == 0 || chars_read < width)) {
    result++;
    chars_read++;
    long double divider = 1.0;

    while (str[result] != '\0' && is_digit(str[result]) &&
           (width == 0 || chars_read < width)) {
      frac_part = frac_part * 10.0 + (str[result] - '0');
      divider *= 10.0;
      digits++;
      result++;
      chars_read++;
    }
    frac_part = frac_part / divider;
  }

  *whole = whole_part;
  *frac = frac_part;
  *frac_digits = digits;
  return result;
}

int parse_float(const char *str, int pos, long double *value, int width) {
  int result = pos;
  int sign = 1;
  long long whole_part = 0;
  long double frac_part = 0.0;
  int frac_digits = 0;

  if (str[result] == '-') {
    sign = -1;
    result++;
  } else if (str[result] == '+') {
    result++;
  }

  result = parse_float_parts(str, result, &whole_part, &frac_part, &frac_digits,
                             width);
  *value = sign * ((long double)whole_part + frac_part);

  return result;
}

int parse_string(const char *str, int pos, char *buffer, int width, int dot,
                 int acc) {
  int result = pos;
  int copied = 0;

  int limit = width;

  if (dot && acc > 0) {
    if (limit == 0 || acc < limit) {
      limit = acc;
    }
  }

  while (str[result] != '\0' && !is_space(str[result]) &&
         (limit == 0 || copied < limit)) {
    buffer[copied] = str[result];

    copied++;
    result++;
  }

  buffer[copied] = '\0';

  if (copied == 0) {
    result = pos;
  }

  return result;
}

void handle_string_specifier(flags *fl, const char *str, int *str_pos,
                             va_list *args, int *count) {
  int old_pos = *str_pos;

  char *buffer = va_arg(*args, char *);

  *str_pos = parse_string(str, *str_pos, buffer, fl->width, fl->dot, fl->acc);

  if (*str_pos > old_pos) {
    (*count)++;
  }
}

int parse_char(const char *str, int pos, char *ch) {
  *ch = str[pos];
  return pos + 1;
}

int was_integer_read(int old_pos, int new_pos, long long value, const char *str,
                     int start_pos) {
  int result = 0;
  if (new_pos > old_pos) {
    result = 1;
  } else if (new_pos == old_pos && value == 0 &&
             (str[start_pos] == '0' || str[start_pos] == '-' ||
              str[start_pos] == '+')) {
    result = 1;
  }
  return result;
}

int was_unsigned_read(int old_pos, int new_pos, unsigned long long value,
                      const char *str, int start_pos) {
  int result = 0;
  if (new_pos > old_pos) {
    result = 1;
  } else if (new_pos == old_pos && value == 0 && str[start_pos] == '0') {
    result = 1;
  }
  return result;
}

void handle_digit_specifier(flags *fl, const char *str, int *str_pos,
                            va_list *args, int *count) {
  int old_pos = *str_pos;

  if (fl->res == 'd') {
    long long value = 0;
    *str_pos = parse_integer(str, *str_pos, &value, fl->width);

    if (*str_pos != old_pos) {
      if (fl->l) {
        long *p = va_arg(*args, long *);
        *p = (long)value;
      } else if (fl->h) {
        short *p = va_arg(*args, short *);
        *p = (short)value;
      } else {
        int *p = va_arg(*args, int *);
        *p = (int)value;
      }
      (*count)++;
    }
  } else if (fl->res == 'u') {
    unsigned long long value = 0;
    *str_pos = parse_unsigned(str, *str_pos, &value, fl->width);

    if (*str_pos != old_pos) {
      if (fl->l) {
        unsigned long *p = va_arg(*args, unsigned long *);
        *p = (unsigned long)value;
      } else if (fl->h) {
        unsigned short *p = va_arg(*args, unsigned short *);
        *p = (unsigned short)value;
      } else {
        unsigned int *p = va_arg(*args, unsigned int *);
        *p = (unsigned int)value;
      }
      (*count)++;
    }
  }
}

void handle_float_specifier(flags *fl, const char *str, int *str_pos,
                            va_list *args, int *count) {
  int old_pos = *str_pos;
  long double value = 0.0;
  *str_pos = parse_float(str, *str_pos, &value, fl->width);

  if (*str_pos != old_pos) {
    if (fl->l) {
      double *p = va_arg(*args, double *);
      *p = (double)value;
    } else {
      float *p = va_arg(*args, float *);
      *p = (float)value;
    }
    (*count)++;
  }
}

void handle_char_specifier(const char *str, int *str_pos, va_list *args,
                           int *count) {
  char ch = 0;
  int old_pos = *str_pos;
  if (str[*str_pos] != '\0') {
    *str_pos = parse_char(str, *str_pos, &ch);
    if (*str_pos != old_pos) {
      char *p = va_arg(*args, char *);
      *p = ch;
      (*count)++;
    }
  }
}

void handle_percent_specifier(const char *str, int *str_pos) {
  if (str[*str_pos] == '%') {
    *str_pos = *str_pos + 1;
  }
}

int check_format_char_match(char format_char, char str_char) {
  return (format_char == str_char);
}