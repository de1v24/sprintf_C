#include "print.h"

#include "utils.h"

#include <stdio.h>

void format_number(char *out_buf, int128_t value, FormatSpec spec)
{
	// Проверка и настройка знака
	char sign = (value.high & (1ULL << 63)) ? '-' : '+';
	if (spec.flags & FLAG_PLUS)
	{
		sign = '+';
	}
	else if (spec.flags & FLAG_SPACE)
	{
		sign = ' ';
	}

	// Преобразование в строку
	char buffer[130] = { 0 };	 // Хранение числа в строковом виде
	int base =
		spec.specifier == 'x' || spec.specifier == 'X' ? 16
		: spec.specifier == 'o'						   ? 8
		: spec.specifier == 'b'
			? 2
			: 10;
	int128_to_string(buffer, value, base);

	// Добавление знака и отступов
	snprintf(out_buf, 256, "%c%s", sign, buffer);
}
