#include "conversion.h"
#include "formatting.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print(char *out_buf, const char *format, const char *number);

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <format> <number>\n", argv[0]);
		return 1;
	}

	char out_buf[256];
	print(out_buf, argv[1], argv[2]);
	puts(out_buf);

	return 0;
}

void print(char *out_buf, const char *format, const char *number)
{
	// Проверка корректности формата
	if (!is_valid_format(format))
	{
		snprintf(out_buf, 256, "Invalid format specifier");
		return;
	}

	int base = parse_base(number);
	if (base == 0)
	{
		snprintf(out_buf, 256, "Invalid number format");
		return;
	}

	int is_negative = 0;
	int128_t value = parse_number(number, base, &is_negative);

	char converted[256];
	int target_base = get_target_base(format);	  // Получаем базу из формата
	int uppercase = (strchr(format, 'X') != NULL);

	int_to_base(value, target_base, converted, uppercase);

	format_output(out_buf, format, converted, is_negative);
}
