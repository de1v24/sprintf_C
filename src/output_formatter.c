#include "output_formatter.h"

#include <stdio.h>
#include <string.h>

void format_and_print(char *out_buf, FormatSpec *spec, int128_t number)
{
	char num_str[128] = { 0 };

	switch (spec->conversion_specifier)
	{
	case 'd':
		snprintf(num_str, sizeof(num_str), "%lld", (long long)number);
		break;
	case 'x':
		snprintf(num_str, sizeof(num_str), "%llx", (long long)number);
		break;
	case 'X':
		snprintf(num_str, sizeof(num_str), "%llX", (long long)number);
		break;
	case 'o':
		snprintf(num_str, sizeof(num_str), "%llo", (long long)number);
		break;
	case 'b':
	{
		char buffer[128];
		int i = 0;
		int128_t n = number;
		while (n > 0)
		{
			buffer[i++] = (n % 2) ? '1' : '0';
			n /= 2;
		}
		if (i == 0)
		{
			buffer[i++] = '0';
		}
		buffer[i] = '\0';
		for (int j = 0; j < i; j++)
		{
			num_str[j] = buffer[i - 1 - j];
		}
		num_str[i] = '\0';
		break;
	}
	}

	snprintf(out_buf, 256, "%*s", spec->width, num_str);
}
