#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Функция форматирования числа и записи результата в `out_buf`
void print(char *out_buf, const char *format, const char *number)
{
	FormatSpec spec = parse_format(format);

	if (spec.specifier == 0)
	{
		fprintf(stderr, "Error: Unsupported or missing format specifier\n");
		exit(1);
	}

	int128_t value = parse_number(number);

	if (value.high == UINT64_MAX && value.low == UINT64_MAX)
	{
		fprintf(stderr, "Error: Invalid number format\n");
		exit(1);
	}

	format_number(out_buf, value, spec);
}
