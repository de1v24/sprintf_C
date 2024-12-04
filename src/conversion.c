#include "conversion.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int128_t parse_number(const char *str, int base, int *is_negative)
{
	int128_t result = 0;
	*is_negative = 0;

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
			break;

		result = result * base + digit;
	}

	if (*is_negative)
	{
		result = ~result + 1;	 // Дополнение до 2
	}

	return result;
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
