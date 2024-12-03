#include "utils.h"

#include <stdlib.h>
#include <string.h>

// Возвращает 128-битное значение {0, 0}
int128_t int128_zero(void)
{
	int128_t result = { 0, 0 };
	return result;
}

// Возвращает 128-битное значение {UINT64_MAX, UINT64_MAX}, обозначающее ошибку
int128_t int128_error(void)
{
	int128_t result = { UINT64_MAX, UINT64_MAX };
	return result;
}

// Создает 128-битное число из 64-битного
int128_t int128_from_uint64(uint64_t value)
{
	int128_t result = { 0, value };
	return result;
}

// Сложение двух 128-битных чисел
int128_t add_int128(int128_t a, int128_t b)
{
	int128_t result;
	result.low = a.low + b.low;
	result.high = a.high + b.high + (result.low < a.low);
	return result;
}

// Умножение 128-битного числа на 64-битное
int128_t multiply_int128(int128_t a, uint64_t b)
{
	int128_t result = int128_zero();
	result.low = a.low * b;
	result.high = a.high * b + ((a.low >> 32) * (b >> 32));
	return result;
}

// Инверсия знака 128-битного числа
int128_t negate_int128(int128_t num)
{
	num.low = ~num.low + 1;
	num.high = ~num.high + (num.low == 0);
	return num;
}

// Деление 128-битного числа на 64-битное
int128_t divide_int128(int128_t value, uint64_t divisor)
{
	int128_t result = int128_zero();
	result.high = value.high / divisor;
	uint64_t rem_high = value.high % divisor;
	uint64_t combined = (rem_high << 32) | (value.low >> 32);
	result.low = combined / divisor;
	return result;
}

// Преобразование строки в 128-битное число
int128_t strtoint128(const char *str, int base)
{
	int128_t result = int128_zero();
	int is_negative = (*str == '-');
	if (is_negative)
		str++;

	while (*str)
	{
		char c = *str++;
		uint64_t digit = 0;

		if ('0' <= c && c <= '9')
			digit = c - '0';
		else if ('a' <= c && c <= 'f')
			digit = c - 'a' + 10;
		else if ('A' <= c && c <= 'F')
			digit = c - 'A' + 10;
		else
			return int128_error();

		if (digit >= base)
			return int128_error();

		result = add_int128(multiply_int128(result, base), int128_from_uint64(digit));
	}

	return is_negative ? negate_int128(result) : result;
}

// Преобразование 128-битного числа в строку
void int128_to_string(char *out_buf, int128_t value, int base)
{
	if (base < 2 || base > 16)
	{
		strcpy(out_buf, "Error: Unsupported base");
		return;
	}

	int is_negative = (value.high & (1ULL << 63)) != 0;
	if (is_negative)
	{
		value = negate_int128(value);
	}

	char buffer[130];
	int index = 0;

	do
	{
		uint64_t remainder = value.low % base;
		value = divide_int128(value, base);
		buffer[index++] = (remainder < 10) ? '0' + remainder : 'a' + (remainder - 10);
	} while (value.high != 0 || value.low != 0);

	if (is_negative)
	{
		buffer[index++] = '-';
	}

	for (int i = 0; i < index; i++)
	{
		out_buf[i] = buffer[index - i - 1];
	}
	out_buf[index] = '\0';
}
