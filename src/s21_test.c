#include <check.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "s21_string.h"

START_TEST(test_strlen) {
  ck_assert_uint_eq(s21_strlen(" "), strlen(" "));
  ck_assert_uint_eq(s21_strlen("dfgdsfgdfsg"), strlen("dfgdsfgdfsg"));
  ck_assert_uint_eq(s21_strlen(""), strlen(""));
}
END_TEST

START_TEST(test_memchr) {
  char str[] = {1, 2, 3, 4, 5};

  ck_assert_ptr_eq(s21_memchr(str, 1, 5), memchr(str, 1, 5));
  ck_assert_ptr_eq(s21_memchr(str, 5, 5), memchr(str, 5, 5));
  ck_assert_ptr_eq(s21_memchr(str, 6, 5), memchr(str, 6, 5));
  ck_assert_ptr_eq(s21_memchr(str, 3, 0), memchr(str, 3, 0));

  char strr[] = "abc\0def";

  ck_assert_ptr_eq(s21_memchr(strr, '\0', 7), memchr(strr, '\0', 7));
  ck_assert_ptr_eq(s21_memchr(strr, 'd', 7), memchr(strr, 'd', 7));

  unsigned char arr[] = {200, 201, 202};

  ck_assert_ptr_eq(s21_memchr(arr, 200, 3), memchr(arr, 200, 3));
  ck_assert_ptr_eq(s21_memchr(arr, 202, 3), memchr(arr, 202, 3));
}
END_TEST

START_TEST(test_memchr_random) {
  srand(42);

  for (int test = 0; test < 1000; test++) {
    unsigned char buf[256];

    for (int i = 0; i < 256; i++) buf[i] = rand() % 256;

    int c = rand() % 256;
    size_t n = rand() % 257;

    ck_assert_ptr_eq(s21_memchr(buf, c, n), memchr(buf, c, n));
  }
}
END_TEST

START_TEST(test_memcmp) {
  char const a[] = "abcdef";
  char const b[] = "abcdef";
  char const c[] = "abcdeg";

  ck_assert_int_eq(s21_memcmp(a, b, 6), memcmp(a, b, 6));
  ck_assert_int_eq(s21_memcmp(a, c, 6), memcmp(a, c, 6));
  ck_assert_int_eq(s21_memcmp(a, c, 0), memcmp(a, c, 0));

  unsigned const char x[] = {255};
  unsigned const char y[] = {1};

  ck_assert_int_eq((s21_memcmp(x, y, 1) > 0), (memcmp(x, y, 1) > 0));
}
END_TEST

START_TEST(test_memcmp_random) {
  srand(42);

  for (int test = 0; test < 1000; test++) {
    unsigned char a[256];
    unsigned char b[256];

    for (int i = 0; i < 256; i++) {
      a[i] = rand() % 256;
      b[i] = rand() % 256;
    }

    size_t n = rand() % 257;

    int r1 = s21_memcmp(a, b, n);
    int r2 = memcmp(a, b, n);

    ck_assert_int_eq((r1 == 0), (r2 == 0));
    ck_assert_int_eq((r1 < 0), (r2 < 0));
    ck_assert_int_eq((r1 > 0), (r2 > 0));
  }
}
END_TEST

START_TEST(test_memset) {
  char a1[10] = "abcdef";
  char a2[10] = "abcdef";

  s21_memset(a1, 'X', 3);
  memset(a2, 'X', 3);

  ck_assert_int_eq(memcmp(a1, a2, 10), 0);

  s21_memset(a1, (unsigned char)300, 5);
  memset(a2, (unsigned char)300, 5);

  ck_assert_int_eq(memcmp(a1, a2, 10), 0);
}
END_TEST

START_TEST(test_memset_random) {
  srand(42);

  for (int test = 0; test < 1000; test++) {
    unsigned char a[256];
    unsigned char b[256];

    for (int i = 0; i < 256; i++) {
      unsigned char x = rand() % 256;
      a[i] = x;
      b[i] = x;
    }

    int c = rand();
    size_t n = rand() % 257;

    s21_memset(a, c, n);
    memset(b, c, n);

    ck_assert_int_eq(memcmp(a, b, 256), 0);
  }
}
END_TEST

START_TEST(test_memcpy) {
  unsigned const char src[] = {1, 2, 0, 4, 5};
  unsigned char d1[10] = {0};
  unsigned char d2[10] = {0};

  s21_memcpy(d1, src, 5);
  memcpy(d2, src, 5);

  ck_assert_int_eq(memcmp(d1, d2, 10), 0);

  s21_memcpy(d1, src, 0);
  memcpy(d2, src, 0);

  ck_assert_int_eq(memcmp(d1, d2, 10), 0);
}
END_TEST

START_TEST(test_memcpy_random) {
  srand(42);

  for (int test = 0; test < 1000; test++) {
    unsigned char src[256];
    unsigned char d1[256];
    unsigned char d2[256];

    for (int i = 0; i < 256; i++) {
      src[i] = rand() % 256;
      d1[i] = rand() % 256;
      d2[i] = d1[i];
    }

    size_t n = rand() % 257;

    s21_memcpy(d1, src, n);
    memcpy(d2, src, n);

    ck_assert_int_eq(memcmp(d1, d2, 256), 0);
  }
}
END_TEST

START_TEST(test_strncmp) {
  const char s1[] = "abc";
  const char s2[] = "abc";
  const char s3[] = "abd";
  const char s4[] = "a";
  const char s5[] = "";

  ck_assert_int_eq((s21_strncmp(s1, s2, 3) == 0), (strncmp(s1, s2, 3) == 0));

  ck_assert_int_eq((s21_strncmp(s1, s3, 3) < 0), (strncmp(s1, s3, 3) < 0));

  ck_assert_int_eq((s21_strncmp(s4, s5, 1) > 0), (strncmp(s4, s5, 1) > 0));

  ck_assert_int_eq((s21_strncmp(s5, s4, 1) < 0), (strncmp(s5, s4, 1) < 0));
}
END_TEST

START_TEST(test_strncpy) {
  char d1[20];
  char d2[20];

  memset(d1, 'X', 20);
  memset(d2, 'X', 20);

  s21_strncpy(d1, "abc", 10);
  strncpy(d2, "abc", 10);

  ck_assert_int_eq(memcmp(d1, d2, 20), 0);

  memset(d1, 'X', 20);
  memset(d2, 'X', 20);

  ck_assert_int_eq(memcmp(d1, d2, 20), 0);
}
END_TEST

START_TEST(test_strncat) {
  char d1[50] = "Hello";
  char d2[50] = "Hello";

  s21_strncat(d1, "World", 3);
  strncat(d2, "World", 3);

  ck_assert_str_eq(d1, d2);

  strcpy(d1, "A");
  strcpy(d2, "A");

  s21_strncat(d1, "BC", 10);
  strncat(d2, "BC", 10);

  ck_assert_str_eq(d1, d2);
}
END_TEST

START_TEST(test_strerror) {
  ck_assert_str_eq(s21_strerror(0), strerror(0));
  ck_assert_str_eq(s21_strerror(1), strerror(1));
  ck_assert_str_eq(s21_strerror(-1), strerror(-1));
  ck_assert_str_eq(s21_strerror(999), strerror(999));
}
END_TEST

START_TEST(test_strrchr) {
  const char s[] = "abca";

  ck_assert_ptr_eq(s21_strrchr(s, 'a'), strrchr(s, 'a'));
  ck_assert_ptr_eq(s21_strrchr(s, 'z'), strrchr(s, 'z'));
  ck_assert_ptr_eq(s21_strrchr(s, '\0'), strrchr(s, '\0'));
}
END_TEST

START_TEST(test_strpbrk) {
  ck_assert_ptr_eq(s21_strpbrk("abcdef", "xyz"), strpbrk("abcdef", "xyz"));
  ck_assert_ptr_eq(s21_strpbrk("abcdef", "xdy"), strpbrk("abcdef", "xdy"));
  ck_assert_ptr_eq(s21_strpbrk("", "abc"), strpbrk("", "abc"));
}
END_TEST

START_TEST(test_strstr) {
  ck_assert_ptr_eq(s21_strstr("hello", ""), strstr("hello", ""));
  ck_assert_ptr_eq(s21_strstr("", ""), strstr("", ""));
  ck_assert_ptr_eq(s21_strstr("abcabc", "abc"), strstr("abcabc", "abc"));
  ck_assert_ptr_eq(s21_strstr("abc", "abcd"), strstr("abc", "abcd"));
}
END_TEST

START_TEST(test_strcspn) {
  ck_assert_uint_eq(s21_strcspn("abcdef", "d"), strcspn("abcdef", "d"));
  ck_assert_uint_eq(s21_strcspn("abcdef", ""), strcspn("abcdef", ""));
  ck_assert_uint_eq(s21_strcspn("", "abc"), strcspn("", "abc"));
}
END_TEST

START_TEST(test_strtok) {
  char s1[] = ",,,a,,b,c,,";
  char s2[] = ",,,a,,b,c,,";

  char *t1 = s21_strtok(s1, ",");
  char *t2 = strtok(s2, ",");

  while (t1 || t2) {
    ck_assert_ptr_nonnull(t1);
    ck_assert_ptr_nonnull(t2);
    ck_assert_str_eq(t1, t2);

    t1 = s21_strtok(NULL, ",");
    t2 = strtok(NULL, ",");
  }
}
END_TEST

START_TEST(test_sprintf_d) {
  char s21[256];
  char std[256];

  int vals[] = {0, 1, -1, 42, -42, INT_MAX, INT_MIN};

  for (size_t i = 0; i < sizeof(vals) / sizeof(vals[0]); i++) {
    s21_sprintf(s21, "%d", vals[i]);
    sprintf(std, "%d", vals[i]);

    ck_assert_str_eq(s21, std);
  }
}
END_TEST

START_TEST(test_sprintf_d_flags) {
  char s21[256];
  char std[256];

  s21_sprintf(s21, "%+d", 42);
  sprintf(std, "%+d", 42);
  ck_assert_str_eq(s21, std);

  s21_sprintf(s21, "% d", 42);
  sprintf(std, "% d", 42);
  ck_assert_str_eq(s21, std);

  s21_sprintf(s21, "%-10d", 42);
  sprintf(std, "%-10d", 42);
  ck_assert_str_eq(s21, std);
}
END_TEST

START_TEST(test_sprintf_d_precision) {
  char s21[256];
  char std[256];

  s21_sprintf(s21, "%.5d", 42);
  sprintf(std, "%.5d", 42);
  ck_assert_str_eq(s21, std);

  s21_sprintf(s21, "%.0d", 0);
  sprintf(std, "%.0d", 0);
  ck_assert_str_eq(s21, std);
}
END_TEST

START_TEST(test_sprintf_d_width) {
  char s21[256];
  char std[256];

  s21_sprintf(s21, "%10d", 42);
  sprintf(std, "%10d", 42);
  ck_assert_str_eq(s21, std);

  s21_sprintf(s21, "%10d", -42);
  sprintf(std, "%10d", -42);
  ck_assert_str_eq(s21, std);
}
END_TEST

START_TEST(test_sprintf_u) {
  char s21[256];
  char std[256];

  unsigned vals[] = {0, 1, 42, UINT_MAX};

  for (size_t i = 0; i < sizeof(vals) / sizeof(vals[0]); i++) {
    s21_sprintf(s21, "%u", vals[i]);
    sprintf(std, "%u", vals[i]);

    ck_assert_str_eq(s21, std);
  }
}
END_TEST

START_TEST(test_sprintf_c) {
  char s21[256];
  char std[256];

  s21_sprintf(s21, "%c", 'A');
  sprintf(std, "%c", 'A');
  ck_assert_str_eq(s21, std);

  s21_sprintf(s21, "%5c", 'A');
  sprintf(std, "%5c", 'A');
  ck_assert_str_eq(s21, std);

  s21_sprintf(s21, "%-5c", 'A');
  sprintf(std, "%-5c", 'A');
  ck_assert_str_eq(s21, std);
}
END_TEST

START_TEST(test_sprintf_s) {
  char s21[256];
  char std[256];

  s21_sprintf(s21, "%s", "hello");
  sprintf(std, "%s", "hello");
  ck_assert_str_eq(s21, std);

  s21_sprintf(s21, "%.3s", "hello");
  sprintf(std, "%.3s", "hello");
  ck_assert_str_eq(s21, std);

  s21_sprintf(s21, "%10s", "abc");
  sprintf(std, "%10s", "abc");
  ck_assert_str_eq(s21, std);

  s21_sprintf(s21, "%-10s", "abc");
  sprintf(std, "%-10s", "abc");
  ck_assert_str_eq(s21, std);
}
END_TEST

START_TEST(test_sprintf_f) {
  char s21[256];
  char std[256];

  double vals[] = {0.0, 1.0, -1.0, 123.456, -123.456, 0.0001};

  for (size_t i = 0; i < sizeof(vals) / sizeof(vals[0]); i++) {
    s21_sprintf(s21, "%f", vals[i]);
    sprintf(std, "%f", vals[i]);

    ck_assert_str_eq(s21, std);
  }
}
END_TEST

START_TEST(test_sprintf_percent) {
  char s21[256];
  char std[256];

  s21_sprintf(s21, "100%%");
  sprintf(std, "100%%");

  ck_assert_str_eq(s21, std);
}
END_TEST

START_TEST(test_sprintf_length) {
  char s21[256];
  char std[256];

  short sh = -123;
  long lg = 123456789L;

  s21_sprintf(s21, "%hd", sh);
  sprintf(std, "%hd", sh);
  ck_assert_str_eq(s21, std);

  s21_sprintf(s21, "%ld", lg);
  sprintf(std, "%ld", lg);
  ck_assert_str_eq(s21, std);
}
END_TEST

START_TEST(test_strchr) {
  const char str[] = "abcdefabc";

  ck_assert_ptr_eq(s21_strchr(str, 'a'), strchr(str, 'a'));

  ck_assert_ptr_eq(s21_strchr(str, 'd'), strchr(str, 'd'));

  ck_assert_ptr_eq(s21_strchr(str, 'c'), strchr(str, 'c'));

  ck_assert_ptr_eq(s21_strchr(str, 'z'), strchr(str, 'z'));

  ck_assert_ptr_eq(s21_strchr(str, '\0'), strchr(str, '\0'));

  ck_assert_ptr_eq(s21_strchr("", 'a'), strchr("", 'a'));

  ck_assert_ptr_eq(s21_strchr("", '\0'), strchr("", '\0'));

  ck_assert_ptr_eq(s21_strchr("aaaaa", 'a'), strchr("aaaaa", 'a'));

  ck_assert_ptr_eq(s21_strchr("abc", 'a'), strchr("abc", 'a'));

  ck_assert_ptr_eq(s21_strchr("abc", 'c'), strchr("abc", 'c'));
}
END_TEST

START_TEST(test_sprintf_e) {
  char s1[256];
  char s2[256];

  sprintf(s1, "%e", 123.456);
  s21_sprintf(s2, "%e", 123.456);

  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_sprintf_g) {
  char s1[256];
  char s2[256];

  sprintf(s1, "%g", 123.456);
  s21_sprintf(s2, "%g", 123.456);

  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_sprintf_x) {
  char s1[256];
  char s2[256];

  sprintf(s1, "%x", 255);
  s21_sprintf(s2, "%x", 255);

  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_sprintf_o) {
  char s1[256];
  char s2[256];

  sprintf(s1, "%o", 255);
  s21_sprintf(s2, "%o", 255);

  ck_assert_str_eq(s1, s2);
}
END_TEST

START_TEST(test_sprintf_g_small) {
  char s21_buf[100];
  char std_buf[100];

  s21_sprintf(s21_buf, "%g", 0.000000123);
  sprintf(std_buf, "%g", 0.000000123);

  ck_assert_str_eq(s21_buf, std_buf);
}
END_TEST

START_TEST(sscanf_invalid_int) {
  int x1 = 0;
  int x2 = 0;

  int r1 = s21_sscanf("abc", "%d", &x1);
  int r2 = sscanf("abc", "%d", &x2);

  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(sscanf_empty_string) {
  int x = 0;

  int r = s21_sscanf("", "%d", &x);

  ck_assert_int_eq(r, -1);
}
END_TEST

START_TEST(sscanf_percent) {
  int x = 0;

  int r = s21_sscanf("%123", "%%%d", &x);

  ck_assert_int_eq(r, 1);
  ck_assert_int_eq(x, 123);
}
END_TEST

START_TEST(sscanf_long) {
  long a1 = 0;
  long a2 = 0;

  s21_sscanf("1234567", "%ld", &a1);
  sscanf("1234567", "%ld", &a2);

  ck_assert_int_eq(a1, a2);
}
END_TEST

START_TEST(sscanf_short) {
  short a1 = 0;
  short a2 = 0;

  s21_sscanf("123", "%hd", &a1);
  sscanf("123", "%hd", &a2);

  ck_assert_int_eq(a1, a2);
}
END_TEST

START_TEST(sscanf_d_simple) {
  int a1 = 0, a2 = 0;

  int r1 = s21_sscanf("123", "%d", &a1);
  int r2 = sscanf("123", "%d", &a2);

  ck_assert_int_eq(r1, r2);
  ck_assert_int_eq(a1, a2);
}
END_TEST

START_TEST(sscanf_d_negative) {
  int a1 = 0, a2 = 0;

  s21_sscanf("-456", "%d", &a1);
  sscanf("-456", "%d", &a2);

  ck_assert_int_eq(a1, a2);
}
END_TEST

START_TEST(sscanf_u_width) {
  unsigned int a1 = 0, a2 = 0;

  s21_sscanf("123456", "%4u", &a1);
  sscanf("123456", "%4u", &a2);

  ck_assert_uint_eq(a1, a2);
}
END_TEST

START_TEST(sscanf_u_simple) {
  unsigned int a1 = 0, a2 = 0;

  s21_sscanf("429", "%u", &a1);
  sscanf("429", "%u", &a2);

  ck_assert_uint_eq(a1, a2);
}
END_TEST

START_TEST(sscanf_f_simple) {
  float a1 = 0;
  float a2 = 0;

  s21_sscanf("12.34", "%f", &a1);
  sscanf("12.34", "%f", &a2);

  ck_assert_float_eq_tol(a1, a2, 1e-6);
}
END_TEST

START_TEST(sscanf_f_negative) {
  float a1 = 0;
  float a2 = 0;

  s21_sscanf("-98.76", "%f", &a1);
  sscanf("-98.76", "%f", &a2);

  ck_assert_float_eq_tol(a1, a2, 1e-6);
}
END_TEST

START_TEST(sscanf_c_simple) {
  char c1 = 0;
  char c2 = 0;

  s21_sscanf("A", "%c", &c1);
  sscanf("A", "%c", &c2);

  ck_assert_int_eq(c1, c2);
}
END_TEST

Suite *s21_string_suite(void) {
  Suite *s = suite_create("s21_string");
  TCase *tc_core = tcase_create("core");

  tcase_add_test(tc_core, sscanf_invalid_int);
  tcase_add_test(tc_core, sscanf_empty_string);
  tcase_add_test(tc_core, sscanf_percent);
  tcase_add_test(tc_core, sscanf_short);
  tcase_add_test(tc_core, sscanf_long);
  tcase_add_test(tc_core, sscanf_d_simple);
  tcase_add_test(tc_core, sscanf_d_negative);
  tcase_add_test(tc_core, sscanf_u_width);
  tcase_add_test(tc_core, sscanf_u_simple);
  tcase_add_test(tc_core, sscanf_f_negative);
  tcase_add_test(tc_core, sscanf_f_simple);
  tcase_add_test(tc_core, sscanf_c_simple);

  tcase_add_test(tc_core, test_strlen);
  tcase_add_test(tc_core, test_memchr);
  tcase_add_test(tc_core, test_memcmp);
  tcase_add_test(tc_core, test_memset);
  tcase_add_test(tc_core, test_memcpy);

  tcase_add_test(tc_core, test_strncmp);
  tcase_add_test(tc_core, test_strncpy);
  tcase_add_test(tc_core, test_strncat);

  tcase_add_test(tc_core, test_strrchr);
  tcase_add_test(tc_core, test_strpbrk);
  tcase_add_test(tc_core, test_strstr);
  tcase_add_test(tc_core, test_strcspn);
  tcase_add_test(tc_core, test_strtok);

  tcase_add_test(tc_core, test_strerror);

  tcase_add_test(tc_core, test_sprintf_d);
  tcase_add_test(tc_core, test_sprintf_d_flags);
  tcase_add_test(tc_core, test_sprintf_d_precision);
  tcase_add_test(tc_core, test_sprintf_d_width);
  tcase_add_test(tc_core, test_sprintf_s);
  tcase_add_test(tc_core, test_sprintf_f);
  tcase_add_test(tc_core, test_sprintf_c);
  tcase_add_test(tc_core, test_sprintf_percent);
  tcase_add_test(tc_core, test_sprintf_length);
  tcase_add_test(tc_core, test_sprintf_u);
  tcase_add_test(tc_core, test_memcpy_random);
  tcase_add_test(tc_core, test_memset_random);
  tcase_add_test(tc_core, test_sprintf_length);
  tcase_add_test(tc_core, test_memcmp_random);
  tcase_add_test(tc_core, test_memchr_random);
  tcase_add_test(tc_core, test_strchr);
  tcase_add_test(tc_core, test_sprintf_e);
  tcase_add_test(tc_core, test_sprintf_g);
  tcase_add_test(tc_core, test_sprintf_x);
  tcase_add_test(tc_core, test_sprintf_o);
  tcase_add_test(tc_core, test_sprintf_g_small);

  suite_add_tcase(s, tc_core);
  return s;
}

int main(void) {
  Suite *s = s21_string_suite();
  SRunner *sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);

  int failed = srunner_ntests_failed(sr);

  srunner_free(sr);

  return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
