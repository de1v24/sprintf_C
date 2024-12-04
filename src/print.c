#include "formatter.h"
#include "parser.h"

#include <stdio.h>

void print(char *out_buf, const char *format, const char *number)
{
	int128_t value = parse_number(number);
	format_number(out_buf, 256, value, format);
}
