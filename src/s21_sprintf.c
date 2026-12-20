#include <stdarg.h>
#include <stdint.h>

#include "s21_string.h"

typedef struct {
  int plus, minus, space, width, dot, acc, h, l;
  int sharp, zero, L;
  char res;
} flags;

int Parse_p(const char *format, int i, flags *fl, va_list *arg) {
  int j = i + 1, end = 0;
  while (!end) {
    switch (format[j]) {
      case '+':
        fl->plus = 1;
        j++;
        break;
      case '-':
        fl->minus = 1;
        j++;
        break;
      case ' ':
        fl->space = 1;
        j++;
        break;
      case '#':
        fl->sharp = 1;
        j++;
        break;
      case '0':
        fl->zero = 1;
        j++;
        break;
      default:
        end = 1;
    }
  }

  if (format[j] == '*') {
    fl->width = va_arg(*arg, int);
    j++;
    if (fl->width < 0) {
      fl->minus = 1;
      fl->width = -fl->width;
    }
  } else {
    while (format[j] >= '0' && format[j] <= '9') {
      fl->width = fl->width * 10 + (format[j] - '0');
      j++;
    }
  }

  if (format[j] == '.') {
    fl->dot = 1;
    j++;
    if (format[j] == '*') {
      fl->acc = va_arg(*arg, int);
      j++;
      if (fl->acc < 0) {
        fl->dot = 0;
        fl->acc = 0;
      }
    } else {
      while (format[j] >= '0' && format[j] <= '9') {
        fl->acc = fl->acc * 10 + (format[j] - '0');
        j++;
      }
    }
  }

  if (format[j] == 'h') {
    fl->h = 1;
    j++;
  } else if (format[j] == 'l') {
    fl->l = 1;
    j++;
  } else if (format[j] == 'L') {
    fl->L = 1;
    j++;
  }

  switch (format[j]) {
    case 'c':
    case 'd':
    case 'f':
    case 's':
    case 'u':
    case '%':
    case 'g':
    case 'G':
    case 'e':
    case 'E':
    case 'x':
    case 'X':
    case 'o':
    case 'p':
      fl->res = format[j];
      j++;
      break;
    default:
      fl->res = '\0';
  }
  return j;
}

void whole_to_string(long long val, char *num_str) {
  char tmp[128] = {0};
  int i = 0;
  int neg = 0;
  unsigned long long uval;

  if (val < 0) {
    neg = 1;
    uval = (unsigned long long)(-(val + 1)) + 1;
  } else {
    uval = (unsigned long long)val;
  }

  if (uval == 0) {
    tmp[i++] = '0';
  } else {
    while (uval > 0) {
      tmp[i++] = (uval % 10) + '0';
      uval /= 10;
    }
  }
  if (neg) tmp[i++] = '-';

  for (int j = 0; j < i; j++) {
    num_str[j] = tmp[i - 1 - j];
  }
  num_str[i] = '\0';
}

int is_negative_value(long double val) {
  int res = 0;
  if (val < 0.0) {
    res = 1;
  } else if (val == 0.0) {
    long double inv = 1.0 / val;
    if (inv < 0.0) {
      res = 1;
    }
  }
  return res;
}

long double powerten(int n) {
  long double res = 1.0;
  int i = 0;
  while (i < n) {
    res *= 10.0;
    i++;
  }
  return res;
}

void frac_to_string(long double val, char *num_str, const flags *fl) {
  long double eps = 0.0;
  int is_neg = 0;

  if (is_negative_value(val)) {
    is_neg = 1;
    val = -val;
  }
  if (fl->acc >= 0) eps = 0.5 / powerten(fl->acc);
  val += eps;

  long long whole = (long long)val;
  long double frac = val - whole;

  whole_to_string(whole, num_str);

  if (is_neg && whole == 0) {
    int len = s21_strlen(num_str);
    for (int j = len; j >= 0; j--) num_str[j + 1] = num_str[j];
    num_str[0] = '-';
  } else if (is_neg) {
    int len = s21_strlen(num_str);
    for (int j = len; j >= 0; j--) num_str[j + 1] = num_str[j];
    num_str[0] = '-';
  }

  int i = (int)s21_strlen(num_str);
  if (fl->acc != 0 || fl->sharp) {
    num_str[i++] = '.';
    for (int j = 0; j < fl->acc; j++) {
      frac *= 10.0L;
      int n = (int)frac;
      frac -= n;
      num_str[i++] = '0' + n;
    }
  }
  num_str[i] = '\0';
}

long double calc_exp(long double *v) {
  long double exp = 0.0;
  if (*v != 0.0) {
    while (*v >= 10.0) {
      *v /= 10.0;
      exp++;
    }
    while (*v < 1.0) {
      *v *= 10;
      exp--;
    }
  }
  return exp;
}

void exp_to_string(long double val, char *num_str, flags *fl) {
  if (!fl->dot) fl->acc = 6;
  long double eps = 0.0;
  int is_neg = 0;
  if (is_negative_value(val)) {
    is_neg = 1;
    val = -val;
  }
  long long exp = calc_exp(&val);
  if (fl->acc >= 0) eps = 0.5 / powerten(fl->acc);
  val += eps;
  if (val >= 10.0L) {
    val /= 10.0L;
    exp++;
  }
  long long whole = (long long)val;
  long double frac = val - whole;
  whole_to_string(whole, num_str);
  if (is_neg) {
    int len = s21_strlen(num_str);
    for (int j = len; j >= 0; j--) num_str[j + 1] = num_str[j];
    num_str[0] = '-';
  }

  int i = (int)s21_strlen(num_str);
  if (fl->acc != 0 || fl->sharp) {
    num_str[i++] = '.';
    for (int j = 0; j < fl->acc; j++) {
      frac *= 10.0L;
      int n = (int)frac;
      frac -= n;
      num_str[i++] = '0' + n;
    }
  }

  if (fl->res == 'E' || fl->res == 'G')
    num_str[i++] = 'E';
  else
    num_str[i++] = 'e';
  if (exp >= 0)
    num_str[i++] = '+';
  else
    num_str[i++] = '-';
  if (exp < 0) exp = -exp;
  if (exp >= 100) {
    char exp_str[16] = {0};
    whole_to_string(exp, exp_str);
    int j = 0;
    while (exp_str[j] != '\0') num_str[i++] = exp_str[j++];
  } else {
    num_str[i++] = (char)('0' + (exp / 10));
    num_str[i++] = (char)('0' + (exp % 10));
  }
  num_str[i] = '\0';
}

void g_exp_to_string(long double val, char *num_str, const flags *fl) {
  long long exp = 0;
  int i = 0;
  if (is_negative_value(val)) {
    val = -val;
  }
  exp = (long long)calc_exp(&val);
  frac_to_string(val, num_str, fl);
  i = (int)s21_strlen(num_str);
  if (fl->res == 'G')
    num_str[i++] = 'E';
  else
    num_str[i++] = 'e';

  if (exp >= 0) {
    num_str[i++] = '+';
  } else {
    num_str[i++] = '-';
    exp = -exp;
  }
  if (exp >= 100) {
    char exp_str[16] = {0};
    int j = 0;
    whole_to_string(exp, exp_str);
    while (exp_str[j] != '\0') num_str[i++] = exp_str[j++];
  } else {
    num_str[i++] = (char)('0' + (exp / 10));
    num_str[i++] = (char)('0' + (exp % 10));
  }
  num_str[i] = '\0';
}
void unsigned_to_string(unsigned long long val, char *num_str) {
  char tmp[128] = {0};
  int i = 0;
  if (val == 0) {
    tmp[i++] = '0';
  } else {
    while (val > 0) {
      tmp[i++] = (val % 10) + '0';
      val /= 10;
    }
  }
  for (int j = 0; j < i; j++) {
    num_str[j] = tmp[i - 1 - j];
  }
  num_str[i] = '\0';
}

void base_to_string(unsigned long long val, char *num_str, int base,
                    int uppercase) {
  char tmp[128] = {0};
  int i = 0;
  if (val == 0) {
    tmp[i++] = '0';
  } else {
    while (val > 0) {
      int digit = val % base;
      if (digit < 10)
        tmp[i++] = (val % base) + '0';
      else {
        if (uppercase)
          tmp[i++] = 'A' + (digit - 10);
        else
          tmp[i++] = 'a' + (digit - 10);
      }
      val /= base;
    }
  }
  for (int j = 0; j < i; j++) num_str[j] = tmp[i - 1 - j];

  num_str[i] = '\0';
}

void accuracy(long long val, char *num_str, const flags *fl) {
  char tmp[128] = {0};
  int len = (int)s21_strlen(num_str);
  int n = len, neg = 0, z = 0, i = 0, j = 0;
  if (num_str[0] == '-') {
    neg = 1;
    n--;
  }
  if (fl->dot && fl->acc == 0 && val == 0)
    num_str[0] = '\0';
  else {
    if (fl->dot && fl->acc > n) z = fl->acc - n;
    if (neg) tmp[i++] = '-';
    while (j < z) {
      tmp[i++] = '0';
      j++;
    }
    j = neg;
    while (num_str[j] != '\0') {
      tmp[i++] = num_str[j];
      j++;
    }
    tmp[i] = '\0';
    s21_strncpy(num_str, tmp, (s21_size_t)(i + 1));
  }
}

void unsigned_accuracy(unsigned long long val, char *num_str, const flags *fl) {
  char tmp[128] = {0};
  int len = (int)s21_strlen(num_str);
  int z = 0, i = 0, j = 0;
  if (fl->dot && fl->acc == 0 && val == 0)
    num_str[0] = '\0';
  else {
    if (fl->dot && fl->acc > len) z = fl->acc - len;
    while (j < z) {
      tmp[i++] = '0';
      j++;
    }
    j = 0;
    while (num_str[j] != '\0') {
      tmp[i++] = num_str[j];
      j++;
    }
    tmp[i] = '\0';
    s21_strncpy(num_str, tmp, (s21_size_t)(i + 1));
  }
}

void apply_width(char *buff, int *len, flags *fl) {
  if (fl->width > *len) {
    int pad = fl->width - *len;
    char tmp[4096] = {0};
    int i = 0;

    if (fl->minus ||
        (fl->dot && (fl->res == 'd' || fl->res == 'u' || fl->res == 'x' ||
                     fl->res == 'X' || fl->res == 'o'))) {
      fl->zero = 0;
    }

    if (!fl->minus) {
      char choice_char = fl->zero ? '0' : ' ';
      int j = 0;

      if (choice_char == '0') {
        if (buff[0] == '-' || buff[0] == '+' || buff[0] == ' ') {
          tmp[i++] = buff[0];
          j = 1;
        } else if (buff[0] == '0' && (buff[1] == 'x' || buff[1] == 'X')) {
          tmp[i++] = buff[0];
          tmp[i++] = buff[1];
          j = 2;
        }
      }

      while (pad--) {
        tmp[i++] = choice_char;
      }

      while (j < *len) {
        tmp[i++] = buff[j++];
      }
    } else {
      for (int j = 0; j < *len; j++) {
        tmp[i++] = buff[j];
      }

      while (pad--) {
        tmp[i++] = ' ';
      }
    }

    tmp[i] = '\0';

    for (int j = 0; j <= i; j++) buff[j] = tmp[j];
    *len = i;
  }
}

void format_char(va_list *arg, char *buff, int *len) {
  char c = (char)va_arg(*arg, int);
  buff[(*len)++] = c;
}

void format_string(va_list *arg, char *buff, int *len, const flags *fl) {
  const char *str = va_arg(*arg, char *);
  if (str == S21_NULL) {
    if (fl->dot && fl->acc < 6) {
      str = "";
    } else {
      str = "(null)";
    }
  }
  int i = 0;
  if (fl->dot)
    while (i < fl->acc && str[i] != '\0') buff[(*len)++] = str[i++];
  else {
    while (str[i] != '\0') buff[(*len)++] = str[i++];
  }
}

void g_format(char *num_str, const flags *fl) {
  int len = (int)s21_strlen(num_str);
  int exp_pos = -1;
  int dot_pos = -1;
  int end = -1;
  int i = 0;
  if (!fl->sharp) {
    while (i < len) {
      if (exp_pos == -1 && (num_str[i] == 'e' || num_str[i] == 'E')) {
        exp_pos = i;
      }
      i++;
    }
    if (exp_pos == -1)
      end = len - 1;
    else
      end = exp_pos - 1;
    i = 0;
    while (i <= end) {
      if (dot_pos == -1 && num_str[i] == '.') {
        dot_pos = i;
      }
      i++;
    }
    if (dot_pos != -1) {
      while (end > dot_pos && num_str[end] == '0') end--;
      if (end == dot_pos) end--;
      if (exp_pos == -1)
        num_str[end + 1] = '\0';
      else {
        i = end + 1;
        while (num_str[exp_pos] != '\0') {
          num_str[i] = num_str[exp_pos];
          i++;
          exp_pos++;
        }
        num_str[i] = '\0';
      }
    }
  }
}

void format_num(va_list *arg, char *buff, int *len, flags *fl) {
  char num_str[128] = {0};
  int is_neg = 0;
  if (fl->res == 'd') {
    long long ival = 0;
    if (fl->h) {
      int tmp = va_arg(*arg, int);
      ival = (short)tmp;
    } else if (fl->l) {
      long tmp = va_arg(*arg, long);
      ival = (long long)tmp;
    } else {
      int tmp = va_arg(*arg, int);
      ival = (long long)tmp;
    }
    if (ival < 0) is_neg = 1;
    whole_to_string(ival, num_str);
    accuracy(ival, num_str, fl);
  } else if (fl->res == 'f') {
    long double val = 0.0;
    if (fl->L) {
      val = va_arg(*arg, long double);
    } else {
      val = (long double)va_arg(*arg, double);
    }
    if (is_negative_value(val)) is_neg = 1;
    if (!fl->dot) fl->acc = 6;
    frac_to_string((long double)val, num_str, fl);
  } else if (fl->res == 'u' || fl->res == 'x' || fl->res == 'X' ||
             fl->res == 'o') {
    unsigned long long uval = 0;
    if (fl->h) {
      unsigned int tmp = va_arg(*arg, unsigned int);
      uval = (unsigned short)tmp;
    } else if (fl->l) {
      unsigned long tmp = va_arg(*arg, unsigned long);
      uval = (unsigned long long)tmp;
    } else {
      unsigned int tmp = va_arg(*arg, unsigned int);
      uval = (unsigned long long)tmp;
    }
    if (fl->res == 'u')
      unsigned_to_string(uval, num_str);
    else if (fl->res == 'X')
      base_to_string(uval, num_str, 16, 1);
    else if (fl->res == 'x')
      base_to_string(uval, num_str, 16, 0);
    else if (fl->res == 'o')
      base_to_string(uval, num_str, 8, 0);
    unsigned_accuracy(uval, num_str, fl);
  } else if (fl->res == 'e' || fl->res == 'E') {
    long double val = 0.0;
    if (fl->L) {
      val = va_arg(*arg, long double);
    } else {
      val = (long double)va_arg(*arg, double);
    }
    if (is_negative_value(val)) is_neg = 1;
    if (!fl->dot) fl->acc = 6;
    exp_to_string((long double)val, num_str, fl);
  } else if (fl->res == 'p') {
    void *pval = va_arg(*arg, void *);
    if (!pval)
      s21_strncpy(num_str, "(nil)", 6);
    else {
      uintptr_t addr = (uintptr_t)pval;
      base_to_string((unsigned long long)addr, num_str, 16, 0);
    }
  } else if (fl->res == 'g' || fl->res == 'G') {
    long double v = 0.0;
    if (fl->L) {
      v = va_arg(*arg, long double);
    } else {
      v = (long double)va_arg(*arg, double);
    }
    long double t = 0.0;
    long double exp = 0.0;
    int p = 0;
    flags tmp = *fl;
    if (is_negative_value(v)) {
      is_neg = 1;
      v = -v;
    }
    if (!fl->dot)
      p = 6;
    else
      p = fl->acc;
    if (p == 0) p = 1;
    t = v;
    exp = calc_exp(&t);
    if (exp >= -4.0 && exp < (long double)p) {
      tmp.acc = p - ((int)exp + 1);
      if (tmp.acc < 0) tmp.acc = 0;
      frac_to_string(v, num_str, &tmp);
    } else {
      tmp.acc = p - 1;
      if (tmp.acc < 0) tmp.acc = 0;
      g_exp_to_string(v, num_str, &tmp);
    }
    g_format(num_str, &tmp);
    if (is_neg) {
      int l = (int)s21_strlen(num_str);
      for (int j = l; j >= 0; j--) num_str[j + 1] = num_str[j];
      num_str[0] = '-';
    }
  }
  if (!is_neg && (fl->res == 'd' || fl->res == 'f' || fl->res == 'e' ||
                  fl->res == 'E' || fl->res == 'g' || fl->res == 'G')) {
    if (fl->plus)
      buff[(*len)++] = '+';
    else if (fl->space)
      buff[(*len)++] = ' ';
  }

  if (fl->res == 'p' && s21_strncmp(num_str, "(nil)", 6) != 0) {
    buff[(*len)++] = '0';
    buff[(*len)++] = 'x';
  } else if (fl->sharp) {
    if (fl->res == 'x' && !(num_str[0] == '0' && num_str[1] == '\0')) {
      buff[(*len)++] = '0';
      buff[(*len)++] = 'x';
    } else if (fl->res == 'X' && !(num_str[0] == '0' && num_str[1] == '\0')) {
      buff[(*len)++] = '0';
      buff[(*len)++] = 'X';
    } else if (fl->res == 'o') {
      if (num_str[0] != '0' && num_str[0] != '\0') buff[(*len)++] = '0';
    }
  }
  int i = 0;
  while (num_str[i] != '\0') buff[(*len)++] = num_str[i++];
}

void specifire(flags *fl, va_list *arg, char *buff, int *len) {
  if (fl->res == '%') {
    buff[0] = '%';
    *len = 1;
    fl->width = 0;
    fl->minus = 0;
    fl->zero = 0;
  } else if (fl->res == 'c')
    format_char(arg, buff, len);
  else if (fl->res == 's')
    format_string(arg, buff, len, fl);
  else if (fl->res == 'd' || fl->res == 'f' || fl->res == 'u' ||
           fl->res == 'e' || fl->res == 'E' || fl->res == 'x' ||
           fl->res == 'X' || fl->res == 'o' || fl->res == 'p' ||
           fl->res == 'g' || fl->res == 'G')
    format_num(arg, buff, len, fl);
}

int s21_sprintf(char *s, const char *format, ...) {
  va_list arg;
  va_start(arg, format);
  int i = 0, counter = 0;
  while (format[i] != '\0') {
    if (format[i] == '%') {
      flags fl = {0};
      i = Parse_p(format, i, &fl, &arg);
      char buff[4096] = {0};
      int len = 0;
      specifire(&fl, &arg, buff, &len);
      apply_width(buff, &len, &fl);
      for (int k = 0; k < len; k++) s[counter++] = buff[k];
    } else {
      s[counter] = format[i];
      counter++;
      i++;
    }
  }
  s[counter] = '\0';
  va_end(arg);
  return counter;
}
