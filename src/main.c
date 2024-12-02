#include "formatter.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <format> <number>\n", argv[0]);
		return 1;
	}

	char output[256] = { 0 };
	print(output, argv[1], argv[2]);
	puts(output);

	return 0;
}
