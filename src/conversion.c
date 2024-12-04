#include "conversion.h"

#include <ctype.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

int128_t parse_number(const char *str, int base, int *is_negative)
{
	*is_negative = 0;
	unsigned __int128 result = 0;

	if (*str == '-')
	{
		*is_negative = 1;
		str++;
	}

	while (*str)
	{
		char c = toupper(*str++);
		int digit = (c >= '0' && c <= '9') ? c - '0' : c - 'A' + 10;

		if (digit >= base)
		{
			fprintf(stderr, "Invalid digit '%c' for base %d\n", c, base);
			exit(1);
		}

		if (result > ((unsigned __int128)LLONG_MAX / base))
		{
			fprintf(stderr, "Error: Integer overflow during conversion.\n");
			exit(1);
		}

		result = result * base;

		if (result > ((unsigned __int128)LLONG_MAX - digit))
		{
			fprintf(stderr, "Error: Integer overflow during addition.\n");
			exit(1);
		}

		result += digit;
	}

	if (*is_negative)
	{
		if (result > (unsigned __int128)LLONG_MAX + 1)
		{
			fprintf(stderr, "Error: Integer overflow for negative number.\n");
			exit(1);
		}
		return -(int128_t)result;
	}
	else
	{
		if (result > (unsigned __int128)LLONG_MAX)
		{
			fprintf(stderr, "Error: Integer overflow for positive number.\n");
			exit(1);
		}
		return (int128_t)result;
	}
}

void int_to_base(int128_t num, int base, char *result, int uppercase)
{
	const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
	char buffer[256];
	int is_negative = num < 0;

	if (is_negative)
		num = -num;

	int i = 0;
	do
	{
		buffer[i++] = digits[num % base];
		num /= base;
	} while (num > 0);

	if (is_negative)
		buffer[i++] = '-';

	for (int j = 0; j < i; j++)
	{
		result[j] = buffer[i - j - 1];
	}
	result[i] = '\0';
}
