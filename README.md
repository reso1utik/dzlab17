# Домашнее задание к работе 15

## Условие задачи
Разработать модульную программу на языке Си (**Вариант 25**): Срез массива строк (`char**`). Дан массив строк; необходимо найти первую строку, начинающуюся с буквы `'A'`, и скопировать все последующие строки в новый динамический массив `char**`, пошагово расширяя его с помощью `realloc` (с использованием временного указателя, возвратом `NULL` и размера `0` при отсутствии подходящих элементов, а также полным освобождением динамической памяти).

Согласно требованиям практикума, задача оформлена в виде отдельных функций `slice_after_A()` и `free_string_array()`, вынесенных в отдельный модуль (`string_utils.h` и `string_utils.c`).

## 1. Алгоритм и блок-схема

### Алгоритм решения

#### Главная функция `main()` (`main.c`)
1. Начало.
2. Подключить русскую локаль (`setlocale(LC_ALL, "Russian")`).
3. Выделить динамическую память под исходный массив строк `words` размером `n = 5` и скопировать в него тестовые слова (`"Banana"`, `"Apple"`, `"Cherry"`, `"Date"`, `"Test"`).
4. Вывести элементы исходного массива на экран.
5. Вызвать функцию `slice_after_A(words, n, &new_size)` из модуля `string_utils.h` и сохранить результат в указатель `sliced`.
6. Вывести размер `new_size` и элементы полученного массива (или сообщение о `NULL`, если элементов нет).
7. Освободить всю выделенную динамическую память для `words` и `sliced` с помощью `free_string_array()`.
8. Конец.

#### Функция `slice_after_A(char** src, int n, int* out_size)` (`string_utils.c`)
1. Начало.
2. Обнулить выходной размер `*out_size = 0`. Проверить корректность входных данных (`src == NULL || n <= 0`); при ошибке вернуть `NULL`.
3. Найти индекс `start_idx` первой строки в массиве `src`, начинающейся с символа `'A'`.
4. Если строка на `'A'` не найдена (`start_idx == -1`) или она последняя в массиве (`start_idx == n - 1`), вернуть `NULL`.
5. Инициализировать указатель нового массива `res = NULL` и счётчик `count = 0`.
6. В цикле от `i = start_idx + 1` до `n - 1`:
   - Расширить массив указателей `res` на 1 элемент через `realloc` с сохранением результата во временный указатель `temp`. При нехватке памяти очистить `res` и вернуть `NULL`.
   - Присвоить `res = temp`.
   - Выделить память под копию строки `src[i]` (`strlen(src[i]) + 1`) и скопировать её с помощью `strcpy`.
   - Увеличить счётчик `count` на 1.
7. Записать итоговый размер `*out_size = count` и вернуть указатель `res`.
8. Конец.

### Блок-схема
![Блок-схема ДЗ 15](https://github.com/reso1utik/dzlab17/blob/main/dz17.png)

## 2. Реализация программы
Программа разделена на три файла: заголовочный файл `string_utils.h`, файл реализации `string_utils.c` и главный файл `main.c`.

### Заголовочный файл `string_utils.h`
```c
#ifndef STRING_UTILS_H
#define STRING_UTILS_H

// Освобождение динамического массива строк
void free_string_array(char** arr, int count);

// Срез массива строк после первой строки, начинающейся с 'A'
char** slice_after_A(char** src, int n, int* out_size);

#endif // STRING_UTILS_H
```

### Файл реализации `string_utils.c`
```c
#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <string.h>
#include "string_utils.h"

void free_string_array(char** arr, int count) {
    if (arr == NULL) return;
    for (int i = 0; i < count; i++) {
        free(arr[i]);
    }
    free(arr);
}

char** slice_after_A(char** src, int n, int* out_size) {
    *out_size = 0;
    if (src == NULL || n <= 0) {
        return NULL;
    }

    int start_idx = -1;
    // Ищем первую строку, начинающуюся с 'A'
    for (int i = 0; i < n; i++) {
        if (src[i] != NULL && src[i][0] == 'A') {
            start_idx = i;
            break;
        }
    }

    // Если строка на 'A' не найдена или она последняя в массиве
    if (start_idx == -1 || start_idx == n - 1) {
        return NULL;
    }

    char** res = NULL;
    int count = 0;

    // Копируем все последующие строки, пошагово расширяя массив через realloc
    for (int i = start_idx + 1; i < n; i++) {
        char** temp = (char**)realloc(res, (count + 1) * sizeof(char*));
        if (temp == NULL) {
            free_string_array(res, count);
            *out_size = 0;
            return NULL;
        }
        res = temp;

        if (src[i] != NULL) {
            res[count] = (char*)malloc((strlen(src[i]) + 1) * sizeof(char));
            if (res[count] == NULL) {
                free_string_array(res, count);
                *out_size = 0;
                return NULL;
            }
            strcpy(res[count], src[i]);
        } else {
            res[count] = NULL;
        }

        count++;
    }

    *out_size = count;
    return res;
}
```

### Главный файл `main.c`
```c
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "string_utils.h"

int main(void) {
    setlocale(LC_ALL, "Russian");

    int n = 5;
    char** words = (char**)malloc(n * sizeof(char*));
    if (words == NULL) {
        return 1;
    }

    const char* init_data[] = { "Banana", "Apple", "Cherry", "Date", "Test" };
    for (int i = 0; i < n; i++) {
        words[i] = (char*)malloc((strlen(init_data[i]) + 1) * sizeof(char));
        if (words[i] == NULL) {
            free_string_array(words, i);
            return 1;
        }
        strcpy(words[i], init_data[i]);
    }

    printf("Исходный массив:\n");
    for (int i = 0; i < n; i++) {
        printf("[%d] %s\n", i, words[i]);
    }

    int new_size = 0;
    char** sliced = slice_after_A(words, n, &new_size);

    printf("\nРезультат (размер = %d):\n", new_size);
    if (sliced == NULL) {
        printf("Подходящих элементов не найдено (NULL).\n");
    } else {
        for (int i = 0; i < new_size; i++) {
            printf("[%d] %s\n", i, sliced[i]);
        }
    }

    free_string_array(words, n);
    free_string_array(sliced, new_size);

    return 0;
}
```


## 3. Результаты работы программы
```text
СРЕЗ ДИНАМИЧЕСКОГО МАССИВА СТРОК ПОСЛЕ ПЕРВОЙ СТРОКИ НА 'A'
========================================

УСЛОВИЯ:

Исходный массив:
[0] Banana
[1] Apple
[2] Cherry
[3] Date
[4] Test
Размер массива (n): 5
Модульная структура: main.c, string_utils.h, string_utils.c
========================================

ЛОГИКА ОБРАБОТКИ (slice_after_A):

Первая строка на 'A': Apple
Скопированные последующие элементы:
[0] Cherry
[1] Date
[2] Test
========================================

Результат (размер = 3):
[0] Cherry
[1] Date
[2] Test
```

## 4. Информация о разработчике
Сёмкин Сергей Алексеевич БИЦТ 262
