#include "convert.h"

#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef __int128 int128_t;	  // 128-битное число со знаком

// Функция для парсинга числа из строки
static int128_t parse_number(const char *number)
{
	if (number == NULL)
	{
		fprintf(stderr, "Error: NULL input number\n");
		exit(EXIT_FAILURE);
	}

	int base = 10;
	const char *num_ptr = number;

	// Определяем систему счисления
	if (strncmp(num_ptr, "0b", 2) == 0 || strncmp(num_ptr, "-0b", 3) == 0)
	{
		base = 2;
		num_ptr += (number[0] == '-') ? 3 : 2;
	}
	else if (strncmp(num_ptr, "0o", 2) == 0 || strncmp(num_ptr, "-0o", 3) == 0)
	{
		base = 8;
		num_ptr += (number[0] == '-') ? 3 : 2;
	}
	else if (strncmp(num_ptr, "0x", 2) == 0 || strncmp(num_ptr, "-0x", 3) == 0)
	{
		base = 16;
		num_ptr += (number[0] == '-') ? 3 : 2;
	}

	int is_negative = (number[0] == '-');
	int128_t result = 0;

	// Парсинг числа
	for (; *num_ptr != '\0'; num_ptr++)
	{
		char c = tolower(*num_ptr);
		int digit = (c >= '0' && c <= '9') ? c - '0' : (c >= 'a' && c <= 'f') ? c - 'a' + 10 : -1;

		if (digit < 0 || digit >= base)
		{
			fprintf(stderr, "Error: Invalid digit '%c' in number '%s'\n", c, number);
			exit(EXIT_FAILURE);
		}

		result = result * base + digit;
	}

	// Если число отрицательное, просто применяем знак минус
	if (is_negative)
	{
		result = -result;
	}

	return result;
}

// Конвертация числа в строку
static void format_number(int128_t value, char *out_buf, int base, char spec, int width, char padding, int flags)
{
	char temp[128] = { 0 };
	char *ptr = temp + sizeof(temp) - 1;
	int is_negative = (value < 0);

	if (is_negative)
	{
		value = -value;
	}

	// Форматируем число
	do
	{
		int digit = value % base;
		*--ptr = (digit < 10) ? '0' + digit : (spec == 'X' ? 'A' + digit - 10 : 'a' + digit - 10);
		value /= base;
	} while (value);

	if (is_negative)
	{
		*--ptr = '-';
	}

	// Добавляем префикс, если задан флаг #
	if (flags && base != 10)
	{
		if (base == 2)
		{
			*--ptr = 'b';
			*--ptr = '0';
		}
		else if (base == 8)
		{
			*--ptr = '0';	 // Для восьмеричной системы только "0", без "o".
		}
		else if (base == 16)
		{
			*--ptr = spec;
			*--ptr = '0';
		}
	}

	// Форматируем с учётом ширины поля
	int len = temp + sizeof(temp) - ptr;
	int padding_size = (width > len) ? width - len : 0;

	if (flags & 1)
	{	 // Выравнивание по левому краю
		strncpy(out_buf, ptr, len);
		memset(out_buf + len, padding, padding_size);
		out_buf[len + padding_size] = '\0';
	}
	else
	{	 // Выравнивание по правому краю
		memset(out_buf, padding, padding_size);
		strncpy(out_buf + padding_size, ptr, len);
		out_buf[len + padding_size] = '\0';
	}
}

// Основная функция
bool print(char *out_buf, const char *format, const char *number)
{
	if (out_buf == NULL || format == NULL || number == NULL)
	{
		fprintf(stderr, "Error: Invalid input to print function\n");
		return false;
	}

	int width = 0;
	char padding = ' ';
	char spec = '\0';
	int flags = 0;

	// Парсим строку формата
	const char *ptr = format;
	if (*ptr++ != '%')
	{
		fprintf(stderr, "Error: Invalid format string\n");
		return false;
	}

	// Обработка флагов
	while (*ptr == '-' || *ptr == '+' || *ptr == '#' || *ptr == '0' || *ptr == ' ')
	{
		if (*ptr == '-')
		{
			flags |= 1;
		}
		else if (*ptr == '0')
		{
			padding = '0';
		}
		else if (*ptr == '#')
		{
			flags |= 2;
		}
		ptr++;
	}

	// Обработка ширины поля
	while (*ptr >= '0' && *ptr <= '9')
	{
		width = width * 10 + (*ptr++ - '0');
	}

	// Обработка спецификатора
	if (*ptr == 'd' || *ptr == 'b' || *ptr == 'o' || *ptr == 'x' || *ptr == 'X')
	{
		spec = *ptr++;
	}
	else
	{
		fprintf(stderr, "Error: Unsupported format specifier '%c'\n", *ptr);
		return false;
	}

	if (*ptr != '\0')
	{
		fprintf(stderr, "Error: Unexpected characters in format string\n");
		return false;
	}

	int128_t value = parse_number(number);
	int base = (spec == 'd') ? 10 : (spec == 'b') ? 2 : (spec == 'o') ? 8 : 16;
	format_number(value, out_buf, base, spec, width, padding, flags);
	return true;
}
