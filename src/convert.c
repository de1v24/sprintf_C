#include "convert.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// Преобразование строки числа в 128-битное значение
int128_t parseNumber(const char *numberStr, bool *isNegative)
{
	*isNegative = false;

	// Проверка на отрицательное значение
	if (*numberStr == '-')
	{
		*isNegative = true;
		numberStr++;
	}

	// Определение системы счисления по префиксу
	int base = 10;
	if (strncmp(numberStr, "0x", 2) == 0 || strncmp(numberStr, "0X", 2) == 0)
	{
		base = 16;
		numberStr += 2;
	}
	else if (*numberStr == '0' && *(numberStr + 1) != '\0')
	{
		base = 8;
		numberStr++;
	}
	else if (*numberStr == 'b' || *numberStr == 'B')
	{
		base = 2;
		numberStr++;
	}

	// Парсинг числа
	int128_t result = 0;
	while (*numberStr)
	{
		char c = toupper(*numberStr++);
		int digit = (isdigit(c) ? c - '0' : c - 'A' + 10);

		if (digit >= base)
		{
			fprintf(stderr, "Invalid digit '%c' for base %d\n", c, base);
			exit(1);
		}

		result = result * base + digit;
	}

	return *isNegative ? -result : result;
}

// Преобразование числа в строку в заданной системе счисления
void toBase(int128_t value, int base, char *output, bool uppercase)
{
	const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
	char buffer[128];
	int index = 0;

	bool isNegative = value < 0;
	if (isNegative)
		value = -value;

	do
	{
		buffer[index++] = digits[value % base];
		value /= base;
	} while (value > 0);

	if (isNegative)
		buffer[index++] = '-';

	// Перевернуть строку
	for (int i = 0; i < index; i++)
	{
		output[i] = buffer[index - i - 1];
	}
	output[index] = '\0';
}
