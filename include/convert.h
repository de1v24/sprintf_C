#ifndef CONVERT_H
#define CONVERT_H

#include <stdbool.h>
#include <stdint.h>

// Функции для работы с преобразованием чисел
int128_t parseNumber(const char *numberStr, bool *isNegative);
void toBase(int128_t value, int base, char *output, bool uppercase);

#endif	  // CONVERT_H
