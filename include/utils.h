#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

typedef struct
{
	uint64_t high;
	uint64_t low;
} int128_t;

#define FLAG_PLUS 0x01
#define FLAG_SPACE 0x02
#define FLAG_MINUS 0x04
#define FLAG_ZERO 0x08
#define FLAG_HASH 0x10

typedef struct
{
	char specifier;
	int flags;
	int width;
} FormatSpec;

int128_t int128_zero(void);
int128_t int128_error(void);
int128_t parse_number(const char *number);
int128_t strtoint128(const char *str, int base);
void int128_to_string(char *out_buf, int128_t value, int base);
void print(char *out_buf, const char *format, const char *number);
FormatSpec parse_format(const char *format);
void format_number(char *out_buf, int128_t value, FormatSpec spec);
int detect_base(const char *number);

#endif	  // UTILS_H
