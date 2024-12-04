#include "num_converter.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int128_t convert_to_int128(const char *number_str)
{
	int base = 10;
	if (strncmp(number_str, "0x", 2) == 0 || strncmp(number_str, "0X", 2) == 0)
	{
		base = 16;
		number_str += 2;
	}
	else if (strncmp(number_str, "0b", 2) == 0 || strncmp(number_str, "0B", 2) == 0)
	{
		base = 2;
		number_str += 2;
	}
	else if (strncmp(number_str, "0", 1) == 0 && isdigit(number_str[1]))
	{
		base = 8;
		number_str += 1;
	}

	int128_t result = 0;
	while (*number_str)
	{
		char c = *number_str++;
		int value = 0;

		if (isdigit(c))
		{
			value = c - '0';
		}
		else if (isalpha(c))
		{
			value = tolower(c) - 'a' + 10;
		}

		result = result * base + value;
	}

	return result;
}
