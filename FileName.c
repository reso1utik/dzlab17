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
    }
    else {
        for (int i = 0; i < new_size; i++) {
            printf("[%d] %s\n", i, sliced[i]);
        }
    }

    free_string_array(words, n);
    free_string_array(sliced, new_size);

    return 0;
}
