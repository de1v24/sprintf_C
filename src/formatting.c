#include "formatting.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void format_output(char *out_buf, const char *format, const char *converted_number, int is_negative)
{
	char buffer[256];
	int width = 0;
	int pad_zero = 0, left_align = 0, plus_sign = 0, space_sign = 0;

	// Парсинг флагов
	const char *fmt = format + 1;	 // Пропускаем '%'
	while (*fmt && !strchr("bodxX", *fmt))
	{
		switch (*fmt)
		{
		case '0':
			pad_zero = 1;
			break;
		case '-':
			left_align = 1;
			break;
		case '+':
			plus_sign = 1;
			break;
		case ' ':
			space_sign = 1;
			break;
		default:
			if (*fmt >= '1' && *fmt <= '9')
				width = strtol(fmt, (char **)&fmt, 10) - 1;
		}
		fmt++;
	}

	// Формирование строки
	int len = strlen(converted_number);
	int padding = width > len ? width - len : 0;

	if (!left_align)
	{
		for (int i = 0; i < padding; i++)
		{
			buffer[i] = pad_zero ? '0' : ' ';
		}
		buffer[padding] = '\0';
	}
	else
	{
		buffer[0] = '\0';
	}

	strcat(buffer, converted_number);

	if (left_align)
	{
		int cur_len = strlen(buffer);
		for (int i = cur_len; i < width; i++)
			buffer[i] = ' ';
		buffer[width] = '\0';
	}

	strcpy(out_buf, buffer);
}
