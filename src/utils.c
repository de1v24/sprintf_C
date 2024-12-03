#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int detect_base(const char *number)
{
	if (strncmp(number, "0x", 2) == 0 || strncmp(number, "0X", 2) == 0)
		return 16;
	if (*number == '0')
		return 8;
	return 10;
}

FormatSpec parse_format(const char *format)
{
	FormatSpec spec = { 0, 0, 0 };

	if (*format != '%' || strlen(format) < 2)
		return spec;

	format++;	 // Пропустить '%'
	while (*format)
	{
		if (*format == '+')
			spec.flags |= FLAG_PLUS;
		else if (*format == ' ')
			spec.flags |= FLAG_SPACE;
		else if (*format == '-')
			spec.flags |= FLAG_MINUS;
		else if (*format == '0')
			spec.flags |= FLAG_ZERO;
		else if (*format == '#')
			spec.flags |= FLAG_HASH;
		else if ('1' <= *format && *format <= '9')
			spec.width = atoi(format);
		else
		{
			spec.specifier = *format;
			break;
		}
		format++;
	}
	return spec;
}

void format_number(char *out_buf, int128_t value, FormatSpec spec)
{
	char buffer[256] = { 0 };
	int base =
		(spec.specifier == 'x' || spec.specifier == 'X') ? 16
		: (spec.specifier == 'o')						 ? 8
		: (spec.specifier == 'b')
			? 2
			: 10;

	int128_to_string(buffer, value, base);

	snprintf(out_buf, 256, "%s", buffer);
}
