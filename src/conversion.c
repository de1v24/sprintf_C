#include "conversion.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Функция для преобразования числа из строки в беззнаковое целое значение
unsigned long long parse_number(const char *num_str, int base)
{
	unsigned long long result = 0;
	for (; *num_str; num_str++)
	{
		if (*num_str == '-')
		{
			// Если встречается минус, инвертируем все биты и добавляем 1
			result = ~result + 1;
		}
		else
		{
			char ch = tolower(*num_str);
			if ('0' <= ch && ch <= '9')
				result = result * base + (ch - '0');
			else if ('a' <= ch && ch <= 'z')
				result = result * base + (ch - 'a' + 10);
			else if ('A' <= ch && ch <= 'Z')
				result = result * base + (ch - 'A' + 10);
		}
	}
	return result;
}

// Функция для форматированного вывода числа
void format_output(char *output, const char *format, unsigned long long value, int sign, int base)
{
	char buffer[MAX_OUTPUT_LENGTH];
	memset(buffer, 0, sizeof(buffer));
	char *ptr = buffer;

	// Флаг отрицательного значения
	if (sign < 0)
		*ptr++ = '-';

	// Преобразование числа в соответствующую систему счисления
	do
	{
		int digit = value % base;
		if (digit >= 10)
			*ptr++ = 'a' + digit - 10;
		else
			*ptr++ = '0' + digit;
		value /= base;
	} while (value > 0);

	// Разворот строки
	size_t len = strlen(buffer);
	for (size_t i = 0; i < len / 2; ++i)
	{
		char temp = buffer[i];
		buffer[i] = buffer[len - i - 1];
		buffer[len - i - 1] = temp;
	}

	// Применение форматирования
	bool leading_zeroes = false;
	bool left_align = false;
	int width = 0;
	bool show_sign = false;
	bool alternate_form = false;

	const char *fmt_ptr = format;
	while (*fmt_ptr && *fmt_ptr != '%')
		fmt_ptr++;

	if (*fmt_ptr == '%')
	{
		fmt_ptr++;	  // Пропускаем '%'

		// Обработка флагов
		while (*fmt_ptr && strchr(" #-+0", *fmt_ptr))
		{
			switch (*fmt_ptr)
			{
			case ' ':
				show_sign = true;
				break;
			case '-':
				left_align = true;
				break;
			case '+':
				show_sign = true;
				break;
			case '0':
				leading_zeroes = true;
				break;
			case '#':
				alternate_form = true;
				break;
			}
			fmt_ptr++;
		}

		// Ширина поля
		if (*fmt_ptr >= '0' && *fmt_ptr <= '9')
		{
			width = atoi(fmt_ptr);
			while (*fmt_ptr >= '0' && *fmt_ptr <= '9')
				fmt_ptr++;
		}

		// Спецификатор преобразования
		char specifier = *fmt_ptr;
		if (!strchr("boxXd", specifier))
		{
			fprintf(stderr, "Unsupported format specifier: %%%c\n", specifier);
			exit(1);
		}

		// Заполнение пробелами или нулями
		int padding = width - strlen(buffer);
		if (padding > 0)
		{
			char pad_char = leading_zeroes ? '0' : ' ';
			if (left_align)
			{
				strcat(output, buffer);
				while (padding-- > 0)
					strcat(output, &pad_char);
			}
			else
			{
				while (padding-- > 0)
					strcat(output, &pad_char);
				strcat(output, buffer);
			}
		}
		else
		{
			strcat(output, buffer);
		}

		// Добавление знака плюс/плюс/минус
		if (show_sign && sign >= 0)
		{
			if (specifier == 'd')
				output[0] = '+';
			else
				memmove(&output[1], output, strlen(output) + 1), output[0] = '+';
		}

		// Альтернативная форма представления
		if (alternate_form && specifier != 'd')
		{
			if (specifier == 'x' || specifier == 'X')
				strcat(output, "0x");
			else if (specifier == 'o')
				strcat(output, "0");
		}
	}
	else
	{
		fprintf(stderr, "Invalid format string: %s\n", format);
		exit(1);
	}
}

// Основная функция преобразования и форматирования
void print(char *out_buf, const char *format, const char *number)
{
	memset(out_buf, 0, MAX_OUTPUT_LENGTH);

	// Определение базы системы счисления
	int base = 10;
	if (strlen(number) > 2 && number[0] == '0')
	{
		if (tolower(number[1]) == 'x')
			base = 16;
		else if (tolower(number[1]) == 'b')
			base = 2;
		else if (number[1] >= '0' && number[1] <= '7')
			base = 8;
	}

	// Парсинг числа
	unsigned long long value = parse_number(number, base);

	// Форматированный вывод
	format_output(out_buf, format, value, 1, base);
}
