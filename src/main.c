#include "convert.h"
#include "format.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <format> <number>\n", argv[0]);
		return 1;
	}

	char *format = argv[1];
	char *numberStr = argv[2];
	char output[256];

	// Обработка числа
	bool isNegative = false;
	int128_t value = parseNumber(numberStr, &isNegative);

	// Форматирование
	formatNumber(output, format, value);

	// Вывод результата
	puts(output);
	return 0;
}
