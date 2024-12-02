#include "convert.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OUTPUT_BUF_SIZE 100	   // Устанавливаем размер буфера для вывода

typedef __int128 int128_t;	  // 128-битное число со знаком

// Функция парсинга числа из строки
static int128_t parse_number(const char *number)
{
	if (number == NULL)
	{
		fprintf(stderr, "Error: NULL input number\n");
		exit(1);
	}

	int base = 10;	  // Десятичная система по умолчанию
	const char *num_ptr = number;

	// Проверка формата на шестнадцатеричное число
	if (num_ptr[0] == '-' && num_ptr[1] == '0' && tolower(num_ptr[2]) == 'x')
	{
		base = 16;
		num_ptr += 3;
	}
	else if (num_ptr[0] == '0' && tolower(num_ptr[1]) == 'x')
	{
		base = 16;
		num_ptr += 2;
	}

	char *endptr;
	int128_t result = strtol(num_ptr, &endptr, base);

	if (*endptr != '\0')
	{
		fprintf(stderr, "Error: Failed to process input.\n");
		exit(1);
	}

	return result;
}

// Функция для формата и вывод числа
bool print(char *out_buf, const char *format, const char *number)
{
	int128_t parsed_number = parse_number(number);

	// Разбор спецификаторов форматирования
	char snprintf_format[50] = "%";
	const char *p = format + 1;

	char flags[5] = { 0 };
	int flag_pos = 0;
	while (strchr("+- 0#", *p))
	{
		flags[flag_pos++] = *p++;
	}

	if (strchr(flags, '-'))
		strcat(snprintf_format, "-");
	if (strchr(flags, '+'))
		strcat(snprintf_format, "+");
	else if (strchr(flags, ' '))
		strcat(snprintf_format, " ");
	if (strchr(flags, '0'))
		strcat(snprintf_format, "0");

	while (isdigit(*p))
	{
		snprintf_format[strlen(snprintf_format)] = *p++;
	}
	snprintf_format[strlen(snprintf_format)] = 'd';
	snprintf_format[strlen(snprintf_format) + 1] = '\0';

	if (parsed_number == 0 && number[0] == '-')
	{
		snprintf(out_buf, OUTPUT_BUF_SIZE, snprintf_format, 0);
	}
	else
	{
		snprintf(out_buf, OUTPUT_BUF_SIZE, snprintf_format, (int)parsed_number);
	}

	return false;	 // Возвращает false в случае успеха
}
