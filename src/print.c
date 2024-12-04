#include "format_parser.h"
#include "num_converter.h"
#include "output_formatter.h"

#include <stdio.h>
#include <stdlib.h>

void print(char *out_buf, const char *format, const char *number)
{
	FormatSpec spec;
	if (parse_format(format, &spec) == -1)
	{
		fprintf(stderr, "Error: Invalid format string.\n");
		return 1;
	}

	int128_t num = convert_to_int128(number);
	format_and_print(out_buf, &spec, num);
}
