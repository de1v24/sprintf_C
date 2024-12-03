#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

// Определение структуры для 128-битных чисел
typedef struct
{
	uint64_t high;
	uint64_t low;
} int128_t;

// Макросы для флагов форматирования
#define FLAG_PLUS 0x01
#define FLAG_SPACE 0x02
#define FLAG_MINUS 0x04
#define FLAG_ZERO 0x08
#define FLAG_HASH 0x10

// Структура для хранения спецификатора формата
typedef struct
{
	char specifier;
	int flags;
	int width;
} FormatSpec;

// Прототипы функций
int128_t int128_zero(void);
int128_t int128_error(void);
int128_t parse_number(const char *number);
int128_t strtoint128(const char *str, int base);
int128_t add_int128(int128_t a, int128_t b);
int128_t multiply_int128(int128_t a, uint64_t b);
int128_t negate_int128(int128_t num);
int128_t divide_int128(int128_t value, uint64_t divisor);
int128_t int128_from_uint64(uint64_t value);
void int128_to_string(char *out_buf, int128_t value, int base);
int detect_base(const char *number);
FormatSpec parse_format(const char *format);
void format_number(char *out_buf, int128_t value, FormatSpec spec);
void print(char *out_buf, const char *format, const char *number);

#endif	  // UTILS_H
