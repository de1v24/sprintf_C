#include "format_parser.h"
#include "num_converter.h"
#include "output_formatter.h"
#include "print.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <format> <number>\n", argv[0]);
		return 1;
	}

	char *format = argv[1];
	char *number = argv[2];

	if (strstr(format, "%") == NULL)
	{
		fprintf(stderr, "Error: Format string must contain '%%'.\n");
		return 1;
	}

	char out_buf[256];
	memset(out_buf, 0, sizeof(out_buf));

	// Главная функция печати
	print(out_buf, format, number);

	puts(out_buf);

	return 0;
}
