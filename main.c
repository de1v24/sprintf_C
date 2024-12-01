#include "converter.h"

#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{
	// Проверяем, правильно ли переданы аргументы
	if (argc != 3)
	{
		printf("Usage: %s <format> <number>\n", argv[0]);
		return 1;
	}

	const char *format = argv[1];
	const char *number = argv[2];
	char output[256] = { 0 };

	// Проверяем корректность формата
	if (format[0] != '%' || strlen(format) < 2)
	{
		printf("Error: Incorrect format\n");
		return 1;
	}

	// Преобразуем число и форматируем
	if (convertNumber(output, format, number) != 0)
	{
		printf("Error: Conversion failed\n");
		return 1;
	}

	// Выводим результат
	puts(output);
	return 0;
}
