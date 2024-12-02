#include "convert.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OUTPUT_BUF_SIZE 256

int main(int argc, char *argv[])
{
	// Проверка количества аргументов
	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <format> <number>\n", argv[0]);
		return 1;
	}

	const char *format = argv[1];
	const char *number = argv[2];
	char output[OUTPUT_BUF_SIZE];

	// Проверка правильности формата
	if (strchr(format, '%') == NULL)
	{
		fprintf(stderr, "Error: Format string must contain '%%'.\n");
		return 1;
	}

	// Вызов функции преобразования
	if (print(output, format, number))
	{	 // Изменено для соответствия логике возврата true/false
		fprintf(stderr, "Error: Failed to process input.\n");
		return 1;
	}

	puts(output);
	return 0;
}
