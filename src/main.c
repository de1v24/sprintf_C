#include "format.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_usage_and_exit(const char *message)
{
	fprintf(stderr, "%s\n", message);
	exit(1);
}

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		print_usage_and_exit("Usage: <format> <number>");
	}

	const char *format = argv[1];
	const char *number = argv[2];
	char output[256] = { 0 };

	if (format[0] != '%')
	{
		print_usage_and_exit("Error: Format must start with '%'.");
	}

	// Выполняем преобразование и форматирование
	if (!convert_and_format(output, format, number))
	{
		print_usage_and_exit("Error: Invalid format or number.");
	}

	puts(output);
	return 0;
}
