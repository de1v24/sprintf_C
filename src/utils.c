#include "utils.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Определение системы счисления по префиксу
int detect_base(const char *number)
{
	if (number[0] == '0')
	{
		if (number[1] == 'x' || number[1] == 'X')
			return 16;
		if (number[1] == 'b' || number[1] == 'B')
			return 2;
		if (isdigit(number[1]))
			return 8;
	}
	return 10;
}

// Удаление префикса и конвертация строки в __int128
__int128 parse_number(const char *number, int base)
{
	char *endptr;
	__int128 result = strtoimax(number, &endptr, base);
	if (*endptr != '\0')
		return -1;	  // Некорректный ввод
	return result;
}
