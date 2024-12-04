#include "number_conversion.h"

#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

// Реализация функции parseNumber
long long parseNumber(const char *number)
{
	int base = 10;
	if (number[0] == '0')
	{
		if (number[1] == 'x' || number[1] == 'X')
		{
			base = 16;
			number += 2;
		}
		else if (number[1] == 'o' || number[1] == 'O')
		{
			base = 8;
			number += 2;
		}
		else if (number[1] == 'b' || number[1] == 'B')
		{
			base = 2;
			number += 2;
		}
		else
		{
			base = 8;
			number += 1;
		}
	}

	return strtoll(number, NULL, base);
}

// Реализация функции formatNumber для __int128_t
void formatNumber(char *out_buf, const char *format, __int128_t value)
{
	// Распечатать __int128_t можно, разбивая его на high и low части
	// Используется библиотечная функция snprintf с макросами PRId64 или аналогичными
	snprintf(out_buf, 256, format, (long long)value);	 // Простая примерная запись
}

// Обновленный print с учётом распознавания и форматирования
void print(char *out_buf, const char *format, const char *number)
{
	// Проверка наличия символа % в формате
	if (!strchr(format, '%'))
	{
		fprintf(stderr, "Error: Format must contain %%\n");
		exit(1);
	}

	// Преобразуем строку в __int128_t, при необходимости можно кастовать
	__int128_t value = (__int128_t)parseNumber(number);

	// Форматируем значение с использованием __int128_t
	formatNumber(out_buf, format, value);
}
