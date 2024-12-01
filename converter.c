#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Функция для преобразования строки в число
int parseNumber(const char *str, __int128_t *value, int *base)
{
	*value = 0;
	*base = 10;	   // Десятичная система по умолчанию
	int negative = 0;

	// Проверяем, отрицательное ли число
	if (*str == '-')
	{
		negative = 1;
		str++;
	}

	// Определяем систему счисления
	if (str[0] == '0')
	{
		if (tolower(str[1]) == 'x')
		{
			*base = 16;
			str += 2;
		}
		else if (tolower(str[1]) == 'b')
		{
			*base = 2;
			str += 2;
		}
		else if (isdigit(str[1]))
		{
			*base = 8;
			str++;
		}
	}

	// Преобразуем число
	while (*str)
	{
		char c = tolower(*str);
		if (isdigit(c))
		{
			*value = *value * (*base) + (c - '0');
		}
		else if (c >= 'a' && c <= 'f')
		{
			*value = *value * (*base) + (c - 'a' + 10);
		}
		else
		{
			return 1;	 // Ошибка в символе
		}
		str++;
	}

	if (negative)
	{
		*value = ~(*value) + 1;	   // Инверсия для отрицательного
	}

	return 0;
}

// Функция для преобразования числа в строку
void numberToString(__int128_t num, int base, char *buf, int uppercase)
{
	char digits[] = "0123456789abcdef";
	char digitsUpper[] = "0123456789ABCDEF";
	char temp[128];	   // Временный буфер для перевёрнутой строки
	int i = 0;
	int negative = 0;

	if (num < 0)
	{
		num = -num;
		negative = 1;
	}

	// Заполняем строку числа
	do
	{
		int digit = num % base;
		temp[i++] = uppercase ? digitsUpper[digit] : digits[digit];
		num /= base;
	} while (num > 0);

	if (negative)
	{
		temp[i++] = '-';
	}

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
	char temp[128];

	// Парсим число
	if (parseNumber(number, &value, &base) != 0)
	{
		return 1;
	}

	// Определяем базу из формата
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

	// Копируем результат в буфер
	snprintf(out_buf, 255, "%s", temp);
	return 0;
}
