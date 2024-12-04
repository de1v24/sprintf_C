#include "../include/format.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OUTPUT_LENGTH 255

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <format> <number>\n", argv[0]);
		return 1;
	}

	const char *format = argv[1];
	const char *number = argv[2];
	char output[MAX_OUTPUT_LENGTH + 1] = { 0 };

	print(output, format, number);

	puts(output);
	return 0;
}
