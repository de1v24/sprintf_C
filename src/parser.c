#include <ctype.h>
#include <stdint.h>

typedef __int128 int128_t;

int128_t parse_number(const char *number)
{
	int base = 10;
	if (number[0] == '0')
	{
		if (number[1] == 'x' || number[1] == 'X')
		{
			base = 16;
			number += 2;
		}
		else if (isdigit(number[1]))
		{
			base = 8;
			number += 1;
		}
	}
	else if (number[0] == 'b' || number[0] == 'B')
	{
		base = 2;
		number += 2;
	}

	int128_t result = 0;
	while (*number)
	{
		int digit = 0;
		if (*number >= '0' && *number <= '9')
		{
			digit = *number - '0';
		}
		else if (*number >= 'a' && *number <= 'f')
		{
			digit = *number - 'a' + 10;
		}
		else if (*number >= 'A' && *number <= 'F')
		{
			digit = *number - 'A' + 10;
		}
		result = result * base + digit;
		++number;
	}
	return result;
}
