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
        }
        else {
            res[count] = NULL;
        }

        count++;
    }

    *out_size = count;
    return res;
}
