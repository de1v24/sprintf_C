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
	__int128_t value;
	int base;
	char temp[512];	   // Увеличиваем размер для работы с огромными числами

	if (parseNumber(number, &value, &base) != 0)
	{
		return 1;
	}

	// Параметры форматирования
	int finalBase = 10;
	int uppercase = 0;
	int width = 0;
	int left_align = 0;
	int zero_pad = 0;
	int show_sign = 0;
	int show_prefix = 0;

	const char *p = format + 1;
	while (*p)
	{
		if (*p == '-')
			left_align = 1;
		else if (*p == '+')
			show_sign = 1;
		else if (*p == '0' && width == 0)
			zero_pad = 1;
		else if (*p == '#')
			show_prefix = 1;
		else if (isdigit(*p))
			width = width * 10 + (*p - '0');
		else
			break;
		p++;
	}

	// Определяем базу
	char specifier = *p;
	if (specifier == 'b')
		finalBase = 2;
	else if (specifier == 'o')
		finalBase = 8;
	else if (specifier == 'x')
		finalBase = 16;
	else if (specifier == 'X')
	{
		finalBase = 16;
		uppercase = 1;
	}
	else if (specifier != 'd')
	{
		fprintf(stderr, "Error: unsupported format specifier '%c'.\n", specifier);
		return 1;
	}

	numberToString(value, finalBase, temp, uppercase);

	// Форматируем строку
	int len = strlen(temp);
	int sign = (value < 0) ? '-' : (show_sign ? '+' : 0);
	char formatted[1024] = { 0 };
	int pos = 0;

	// Добавляем знак
	if (sign)
		formatted[pos++] = sign;

	// Добавляем префикс
	if (show_prefix)
	{
		if (finalBase == 16)
		{
			strcpy(formatted + pos, uppercase ? "0X" : "0x");
			pos += 2;
		}
		else if (finalBase == 8)
		{
			formatted[pos++] = '0';
		}
		else if (finalBase == 2)
		{
			strcpy(formatted + pos, "0b");
			pos += 2;
		}
	}

	// Копируем число
	strcpy(formatted + pos, temp);
	pos += len;

	// Вывод в буфер
	snprintf(out_buf, 511, "%s", formatted);
	return 0;
}
