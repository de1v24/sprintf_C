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

	const char *format = argv[1];
	const char *number = argv[2];

	char output[256];
	if (!strchr(format, '%'))
	{
		fprintf(stderr, "Invalid format: Missing '%%'.\n");
		return 1;
	}

	print(output, format, number);
	puts(output);

	return 0;
}
