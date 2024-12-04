#include "print.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Error: Incorrect number of arguments\n");
		return 1;
	}

	char output[256];
	print(output, argv[1], argv[2]);
	puts(output);

	return 0;
}
