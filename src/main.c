#include "formatted_output.h"
#include "number_conversion.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print(char *out_buf, const char *format, const char *number);

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Usage: program <format> <number>\n");
		return 1;
	}

	char outputBuffer[256];
	print(outputBuffer, argv[1], argv[2]);
	puts(outputBuffer);

	return 0;
}

void print(char *out_buf, const char *format, const char *number)
{
	// Проверка для % в формате
	if (!strchr(format, '%'))
	{
		fprintf(stderr, "Error: Format must contain %%\n");
		exit(1);
	}

	// Конвертация введённого числа во внутреннее 128-битное представление
	__int128_t value = parseNumber(number);

	// Форматирование числа в строку
	formatNumber(out_buf, format, value);
}
