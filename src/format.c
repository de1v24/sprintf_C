#include "format.h"

#include "convert.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Форматирование числа
void formatNumber(char *out_buf, const char *format, int128_t value)
{
	char baseBuffer[128];
	char formatted[256];

	// Определить спецификатор формата
	bool showSign = false, padZero = false, leftAlign = false, showPrefix = false;
	int width = 0;
	char specifier = 'd';

	// Разбор флага
	const char *fmt = format;
	if (*fmt++ != '%')
	{
		fprintf(stderr, "Invalid format: missing '%%'\n");
		exit(1);
	}

	while (*fmt)
	{
		switch (*fmt)
		{
		case '+':
			showSign = true;
			break;
		case '-':
			leftAlign = true;
			break;
		case '0':
			padZero = true;
			break;
		case '#':
			showPrefix = true;
			break;
		case ' ':
			if (!showSign)
				showSign = true;
			break;
		default:
			if (*fmt >= '1' && *fmt <= '9')
			{
				width = strtol(fmt, (char **)&fmt, 10);
				fmt--;	  // Вернуться к последнему символу
			}
			else
			{
				specifier = *fmt;
			}
		}
		fmt++;
	}

	// Преобразование числа
	switch (specifier)
	{
	case 'd':
		toBase(value, 10, baseBuffer, false);
		break;
	case 'o':
		toBase(value, 8, baseBuffer, false);
		break;
	case 'b':
		toBase(value, 2, baseBuffer, false);
		break;
	case 'x':
		toBase(value, 16, baseBuffer, false);
		break;
	case 'X':
		toBase(value, 16, baseBuffer, true);
		break;
	default:
		fprintf(stderr, "Unsupported format specifier: '%c'\n", specifier);
		exit(1);
	}

	// Форматировать строку
	sprintf(formatted, "%s", baseBuffer);
	strcpy(out_buf, formatted);
}
