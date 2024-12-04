#include "number_conversion.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

__int128_t parseNumber(const char *number)
{
	int base = 10;
	if (number[0] == '0')
	{
		if (number[1] == 'x' || number[1] == 'X')
		{
			base = 16;
			number += 2;
		}
		else if (number[1] == 'o' || number[1] == 'O')
		{
			base = 8;
			number += 2;
		}
		else if (number[1] == 'b' || number[1] == 'B')
		{
			base = 2;
			number += 2;
		}
		else
		{
			base = 8;
			number += 1;
		}
	}

	__int128_t value = 0;
	int negative = 0;
	if (*number == '-')
	{
		negative = 1;
		number++;
	}

	while (*number)
	{
		char digit = tolower(*(number++));
		if (isdigit(digit))
		{
			value = value * base + (digit - '0');
		}
		else if (isalpha(digit))
		{
			value = value * base + (digit - 'a' + 10);
		}
	}

	if (negative)
	{
		value = -((~value) + 1);
	}

	return value;
}
