# s21_string+

Командный проект: собственная реализация функций `string.h` на C, а также `sprintf` и `sscanf`.

![Language](https://img.shields.io/badge/C-C11-00599C) ![Tests](https://img.shields.io/badge/unit--tests-46-green) ![Coverage](https://img.shields.io/badge/coverage-XX%25-brightgreen)

## Что реализовано

**Функции `string.h`** (с префиксом `s21_`):
`memchr`, `memcmp`, `memcpy`, `memset`, `strncat`, `strchr`, `strncmp`, `strncpy`, `strcspn`, `strerror`, `strlen`, `strpbrk`, `strrchr`, `strstr`, `strtok`

**`s21_sprintf`** — форматированный вывод в строку:
- спецификаторы: `c d f s u % g G e E x X o p`
- флаги: `-` `+` пробел `#` `0`
- ширина и точность, в том числе через `*`
- модификаторы длины: `h`, `l`, `L`

**`s21_sscanf`** — форматированный ввод из строки:
- спецификаторы: `c d f s u %`
- ширина поля, модификаторы `h`, `l`

## Как это сделано

- **Парсер форматной строки**: флаги, ширина, точность и модификаторы разбираются в отдельную структуру. Затем вызывается обработчик нужного спецификатора.
- **Вывод чисел без стандартного `printf`**: целые в 8/10/16-ричной системе, `f`/`e`/`g` с округлением до нужной точности, указатели `%p`.
- **`strerror`** с разными таблицами сообщений для Linux и macOS (условная компиляция через `__linux__` / `__APPLE__`).
- **Тесты** сравнивают результат каждой функции с оригиналом из стандартной библиотеки. На Linux тесты собираются с AddressSanitizer (`-fsanitize=address`).

## Сборка и запуск

Требуется: `gcc`, `make`, [Check](https://libcheck.github.io/check/), `lcov`, `pkg-config`.

```bash
cd src
make              # статическая библиотека s21_string.a
make test         # 46 unit-тестов (сравнение с оригинальными функциями)
make gcov_report  # HTML-отчёт о покрытии: src/report/index.html
make clean
```

Флаги: `-Wall -Wextra -Werror -std=c11`.

## Пример

```c
#include "s21_string.h"

char buf[100];
s21_sprintf(buf, "%-10s|%+.2f|%5d|%#x", "price", 3.14159, 42, 255);
// "price     |+3.14|   42|0xff"

int day, year;
char month[10];
s21_sscanf("20 Dec 2026", "%d %s %d", &day, month, &year);
```

## Моя роль в команде
[Опишите, что делали вы: например, «s21_sprintf целиком» или «sscanf и тесты».]

---
Проект выполнен в рамках обучения в «Школе 21».
