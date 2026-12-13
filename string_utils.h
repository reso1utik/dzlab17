#ifndef STRING_UTILS_H
#define STRING_UTILS_H

// Освобождение динамического массива строк
void free_string_array(char** arr, int count);

// Срез массива строк после первой строки, начинающейся с 'A'
char** slice_after_A(char** src, int n, int* out_size);

#endif // STRING_UTILS_H
