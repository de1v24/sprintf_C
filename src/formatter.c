#include "parser.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void format_number(char *buffer, size_t size, int128_t value, const char *format)
{
	// Пример для обработки только десятичного/шестнадцатеричного вывода
	char temp[256];
	bool add_sign = false;
	bool add_space = false;
	char sign = '\0';
	char specifier = 'd';

	// Пример подхода к разбору строки формата (урезанный для простоты)
	for (const char *p = format; *p; ++p)
	{
		if (*p == ' ' || *p == '+' || *p == '-')
		{
			if (*p == '+')
				add_sign = true;
			if (*p == ' ')
				add_space = true;
		}
		else if (*p == 'd' || *p == 'x' || *p == 'X' || *p == 'o' || *p == 'b')
		{
			specifier = *p;
			break;
		}
	}

	// Конвертация числа в строку
	switch (specifier)
	{
	case 'd':
		snprintf(temp, sizeof(temp), "%lld", (long long int)value);
		break;
	case 'x':
		snprintf(temp, sizeof(temp), "%llx", (long long int)value);
		break;
	case 'X':
		snprintf(temp, sizeof(temp), "%llX", (long long int)value);
		break;
		// Добавьте обработку для других спецификаторов
	}

	// Применение флагов к строке (например, добавление знака)
	if (add_sign && value >= 0)
	{
		sign = '+';
	}

	// Вывод в итоговый буфер с учетом знака и пространств
	snprintf(buffer, size, "%c%s%s", sign ? sign : (add_space ? ' ' : '\0'), temp);
}
