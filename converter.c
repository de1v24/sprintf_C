#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef __int128_t int128_t;	// Сокращение для удобства

// Преобразование строки в число с заданной системой счисления
int parseNumber(const char *str, int128_t *value, int *base)
{
	*value = 0;
	*base = 10;	   // По умолчанию десятичная система
	int negative = 0;

	if (*str == '-')	// Проверка на отрицательное число
	{
		negative = 1;
		str++;
	}

	// Определение системы счисления
	if (str[0] == '0' && str[1] != '\0')
	{
		if (tolower(str[1]) == 'x')	   // Шестнадцатеричная
		{
			*base = 16;
			str += 2;
		}
		else if (tolower(str[1]) == 'b')	// Двоичная
		{
			*base = 2;
			str += 2;
		}
		else if (isdigit(str[1]))	 // Восьмеричная
		{
			*base = 8;
			str++;
		}
	}

	// Преобразование строки в число
	while (*str)
	{
		char c = tolower(*str);
		int digit;

		if (isdigit(c))
			digit = c - '0';
		else if (c >= 'a' && c <= 'f')
			digit = c - 'a' + 10;
		else
			return 1;	 // Некорректный символ

		if (digit >= *base)	   // Проверка на выход за пределы системы счисления
			return 1;

		*value = *value * (*base) + digit;
		str++;
	}

	if (negative)
		*value = -(*value);

	return 0;
}

// Преобразование числа в строку
void numberToString(int128_t num, int base, char *buf, int uppercase)
{
	const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
	char temp[128];	   // Временный буфер
	int i = 0;
	int negative = 0;

	if (num < 0)
	{
		num = -num;
		negative = 1;
	}

	// Формируем строку числа
	do
	{
		temp[i++] = digits[num % base];
		num /= base;
	} while (num > 0);

	if (negative)
		temp[i++] = '-';

	// Переворачиваем строку
	int j = 0;
	while (i > 0)
	{
		buf[j++] = temp[--i];
	}
	buf[j] = '\0';
}

// Основная функция преобразования
int convertNumber(char *out_buf, const char *format, const char *number)
{
	int128_t value;
	int base;
	char temp[128];

	// Парсим число
	if (parseNumber(number, &value, &base) != 0)
	{
		return 1;
	}

	// Определяем базу и регистр из формата
	int finalBase = 10;
	int uppercase = 0;
	char specifier = format[strlen(format) - 1];

	if (specifier == 'b')
	{
		finalBase = 2;
	}
	else if (specifier == 'o')
	{
		finalBase = 8;
	}
	else if (specifier == 'x')
	{
		finalBase = 16;
	}
	else if (specifier == 'X')
	{
		finalBase = 16;
		uppercase = 1;
	}
	else if (specifier != 'd')
	{
		return 1;	 // Неподдерживаемый спецификатор
	}

	// Преобразуем число в строку
	numberToString(value, finalBase, temp, uppercase);

	// Копируем результат в выходной буфер
	snprintf(out_buf, 255, "%s", temp);
	return 0;
}
