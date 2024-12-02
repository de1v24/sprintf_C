#include "formatter.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Определение 128-битного числа
typedef __int128 int128_t;

// Функция для преобразования строки числа в 128-битное число
int128_t parse_number(const char *number)
{
	int128_t result = 0;
	bool is_negative = false;
	const char *ptr = number;

	// Обработка знака
	if (*ptr == '-')
	{
		is_negative = true;
		ptr++;
	}

	// Определение системы счисления
	int base = 10;
	if (strncmp(ptr, "0x", 2) == 0 || strncmp(ptr, "0X", 2) == 0)
	{
		base = 16;
		ptr += 2;
	}
	else if (*ptr == '0')
	{
		base = 8;
		ptr++;
	}
	else if (strncmp(ptr, "0b", 2) == 0 || strncmp(ptr, "0B", 2) == 0)
	{
		base = 2;
		ptr += 2;
	}

	// Преобразование строки в число
	while (*ptr)
	{
		char c = tolower(*ptr++);
		int digit = (c >= '0' && c <= '9') ? (c - '0') : (c >= 'a' && c <= 'f') ? (c - 'a' + 10) : -1;
		if (digit < 0 || digit >= base)
		{
			fprintf(stderr, "Invalid digit in number.\n");
			exit(1);
		}
		result = result * base + digit;
	}

	// Если число отрицательное, применять инверсию
	if (is_negative)
	{
		result = ~result + 1;
	}

	return result;
}

// Форматирование и вывод числа
void print(char *out_buf, const char *format, const char *number)
{
	int128_t value = parse_number(number);
	char specifier = '\0';
	int field_width = 0;
	bool flag_plus = false, flag_space = false, flag_zero = false, flag_hash = false, flag_minus = false;

	// Разбор строки формата
	const char *fmt = format;
	if (*fmt++ != '%' || !*fmt)
	{
		fprintf(stderr, "Invalid format string.\n");
		exit(1);
	}

	// Обработка флагов
	while (*fmt)
	{
		if (*fmt == '+')
			flag_plus = true;
		else if (*fmt == ' ')
			flag_space = true;
		else if (*fmt == '0')
			flag_zero = true;
		else if (*fmt == '#')
			flag_hash = true;
		else if (*fmt == '-')
			flag_minus = true;
		else
			break;
		fmt++;
	}

	// Обработка ширины поля
	if (isdigit(*fmt))
	{
		field_width = strtol(fmt, (char **)&fmt, 10);
	}

	// Определение спецификатора
	specifier = *fmt;
	if (specifier != 'b' && specifier != 'o' && specifier != 'd' && specifier != 'x' && specifier != 'X')
	{
		fprintf(stderr, "Unsupported format specifier.\n");
		exit(1);
	}

	// Преобразование числа в строку
	char buffer[256] = { 0 };
	char *number_str = buffer;

	switch (specifier)
	{
	case 'd':
		snprintf(number_str, sizeof(buffer), "%lld", (long long)value);
		break;
	case 'b':
		for (int i = 127; i >= 0; --i)
		{
			*number_str++ = (value & ((int128_t)1 << i)) ? '1' : '0';
		}
		*number_str = '\0';
		break;
	case 'o':
		snprintf(number_str, sizeof(buffer), flag_hash ? "0%llo" : "%llo", (long long)value);
		break;
	case 'x':
		snprintf(number_str, sizeof(buffer), flag_hash ? "0x%llx" : "%llx", (long long)value);
		break;
	case 'X':
		snprintf(number_str, sizeof(buffer), flag_hash ? "0X%llX" : "%llX", (long long)value);
		break;
	}

	// Применение ширины поля и флагов
	snprintf(out_buf, 256, "%*s", field_width, buffer);
}
