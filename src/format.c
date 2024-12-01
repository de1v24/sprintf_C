#include "format.h"

#include "utils.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int convert_and_format(char *out_buf, const char *format, const char *number)
{
	// Определяем базу входного числа по префиксу
	int base = detect_base(number);
	if (base == 0)
		return 0;

	// Убираем префикс и конвертируем строку в 128-битное число
	__int128 num = parse_number(number, base);
	if (num == -1)
		return 0;

	// Проверяем отрицательное число с '-' на входе
	if (number[0] == '-')
	{
		num = -num;
	}

	// Обрабатываем формат строки
	char specifier = format[strlen(format) - 1];
	if (!strchr("bodxX", specifier))
		return 0;

	int field_width = 0;
	char flags[5] = { 0 };	  // Флаги форматирования ('+', '-', '0', '#', ' ')
	parse_format(format, &field_width, flags);

	// Форматируем число
	if (!format_number(out_buf, num, specifier, flags, field_width))
	{
		return 0;
	}

	return 1;
}
