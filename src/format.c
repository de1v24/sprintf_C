#include "format.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// Прототипы вспомогательных функций
static int parse_number(const char *number_str, __int128 *value);
static void format_output(__int128 value, const char *format, char *output);

void print(char *out_buf, const char *format, const char *number)
{
	if (!format || !strchr(format, '%'))
	{
		snprintf(out_buf, 256, "Invalid format: no '%%' found");
		exit(1);
	}

	__int128 value;
	if (parse_number(number, &value) != 0)
	{
		snprintf(out_buf, 256, "Invalid number format");
		exit(1);
	}

	format_output(value, format, out_buf);
}

// Вспомогательная функция для преобразования числа
static int parse_number(const char *number_str, __int128 *value)
{
	if (!number_str || !value)
		return -1;

	char *end_ptr;
	int base = 10;

	// Определение системы счисления
	if (number_str[0] == '0')
	{
		if (tolower(number_str[1]) == 'x')
			base = 16;
		else if (tolower(number_str[1]) == 'b')
			base = 2;
		else
			base = 8;
	}

	*value = strtoimax(number_str, &end_ptr, base);
	if (*end_ptr != '\0')
		return -1;

	return 0;
}

// Вспомогательная функция для форматирования
static void format_output(__int128 value, const char *format, char *output)
{
	// Анализируем спецификатор и форматируем
	char specifier = 'd';	 // по умолчанию
	bool plus_sign = false, left_align = false, zero_padding = false;
	int width = 0;

	const char *ptr = format;
	while (*ptr)
	{
		if (*ptr == '%')
		{
			ptr++;
			while (strchr(" +-#0", *ptr))
			{
				if (*ptr == '+')
					plus_sign = true;
				else if (*ptr == '-')
					left_align = true;
				else if (*ptr == '0')
					zero_padding = true;
				ptr++;
			}
			if (isdigit(*ptr))
			{
				width = strtol(ptr, (char **)&ptr, 10);
			}
			specifier = *ptr++;
		}
		else
		{
			ptr++;
		}
	}

	char buffer[256] = { 0 };
	switch (specifier)
	{
	case 'd':
		snprintf(buffer, sizeof(buffer), "%+*jd", width, (intmax_t)value);
		break;
	case 'x':
		snprintf(buffer, sizeof(buffer), "%+*jx", width, (uintmax_t)value);
		break;
	case 'X':
		snprintf(buffer, sizeof(buffer), "%+*jX", width, (uintmax_t)value);
		break;
	case 'o':
		snprintf(buffer, sizeof(buffer), "%+*jo", width, (uintmax_t)value);
		break;
	case 'b':
	{
		// Собственное форматирование для бинарного представления
		char bin[129] = { 0 };
		__int128 temp = value;
		for (int i = 127; i >= 0; i--)
		{
			bin[i] = (temp & 1) ? '1' : '0';
			temp >>= 1;
		}
		snprintf(buffer, sizeof(buffer), "%s", bin);
		break;
	}
	default:
		snprintf(output, 256, "Unsupported format specifier: %c", specifier);
		exit(1);
	}

	snprintf(output, 256, "%s", buffer);
}
