#include "conversion.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OUTPUT_LENGTH 256

int main(int argc, char **argv)
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <format> <number>\n", argv[0]);
		return 1;
	}

	char out_buf[MAX_OUTPUT_LENGTH];
	printf(out_buf, argv[1], argv[2]);
	puts(out_buf);

	return 0;
}
