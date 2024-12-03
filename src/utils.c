#include "utils.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int128_t parse_number(const char *number)
{
	int is_negative = 0;
	if (number[0] == '-')
	{
		is_negative = 1;
		number++;
	}

	int base = detect_base(number);
	if (base == 0)
	{
		return int128_error();
	}

	int128_t result = strtoint128(number, base);
	return is_negative ? negate_int128(result) : result;
}

int detect_base(const char *number)
{
	if (strncmp(number, "0x", 2) == 0 || strncmp(number, "0X", 2) == 0)
	{
		return 16;
	}
	else if (strncmp(number, "0", 1) == 0 && strlen(number) > 1)
	{
		return 8;
	}
	else if (strncmp(number, "0b", 2) == 0 || strncmp(number, "0B", 2) == 0)
	{
		return 2;
	}
	else
	{
		return 10;
	}
}

int128_t strtoint128(const char *str, int base)
{
	int128_t result = int128_zero();
	while (*str)
	{
		char c = tolower(*str++);
		int digit = (c >= '0' && c <= '9') ? c - '0' : (c >= 'a' && c <= 'f') ? c - 'a' + 10 : -1;
		if (digit < 0 || digit >= base)
		{
			return int128_error();
		}
		result = multiply_int128(result, base);
		result = add_int128(result, int128_from_uint64(digit));
	}
	return result;
}

int128_t negate_int128(int128_t num)
{
	num.high = ~num.high;
	num.low = ~num.low;
	return add_int128(num, int128_from_uint64(1));
}
