#include "utils.h"

#include <stdio.h>
#include <string.h>

// Преобразование 128-битного числа в строку
void int128_to_string(char *out_buf, int128_t value, int base)
{
	if (base < 2 || base > 16)
	{
		strcpy(out_buf, "Error: Unsupported base");
		return;
	}

	// Определяем знак числа
	int is_negative = (value.high & (1ULL << 63)) != 0;
	if (is_negative)
	{
		value = negate_int128(value);	 // Преобразуем в положительное число
	}

	char buffer[130];	 // Временный буфер для записи цифр числа
	int index = 0;

	do
	{
		uint64_t remainder = value.low % base;
		value = divide_int128(value, base);
		buffer[index++] = (remainder < 10) ? '0' + remainder : 'a' + (remainder - 10);
	} while (value.high != 0 || value.low != 0);

	// Добавляем знак, если число отрицательное
	if (is_negative)
	{
		buffer[index++] = '-';
	}

	// Инвертируем буфер, чтобы получить правильный порядок цифр
	for (int i = 0; i < index; i++)
	{
		out_buf[i] = buffer[index - i - 1];
	}
	out_buf[index] = '\0';
}

int128_t divide_int128(int128_t value, uint64_t divisor)
{
	int128_t result = int128_zero();
	uint64_t remainder = 0;

	for (int i = 127; i >= 0; i--)
	{
		remainder = (remainder << 1) | ((value.high >> 63) & 1);
		value.high = (value.high << 1) | (value.low >> 63);
		value.low <<= 1;

		if (remainder >= divisor)
		{
			remainder -= divisor;
			if (i >= 64)
			{
				result.high |= (1ULL << (i - 64));
			}
			else
			{
				result.low |= (1ULL << i);
			}
		}
	}
	return result;
}

int128_t int128_zero()
{
	int128_t result = { 0, 0 };
	return result;
}

int128_t int128_from_uint64(uint64_t value)
{
	int128_t result = { 0, value };
	return result;
}

int128_t int128_error()
{
	int128_t result = { UINT64_MAX, UINT64_MAX };
	return result;
}

int128_t add_int128(int128_t a, int128_t b)
{
	int128_t result;
	result.low = a.low + b.low;
	result.high = a.high + b.high + (result.low < a.low);
	return result;
}

int128_t multiply_int128(int128_t a, uint64_t b)
{
	uint64_t high_product = (a.low >> 32) * b;
	uint64_t low_product = (a.low & 0xFFFFFFFF) * b;

	int128_t result;
	result.low = (low_product & 0xFFFFFFFF) + ((high_product & 0xFFFFFFFF) << 32);
	result.high = a.high * b + (high_product >> 32) + (low_product >> 32);
	return result;
}
