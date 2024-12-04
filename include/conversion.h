#ifndef CONVERSION_H
#define CONVERSION_H

#include <stdint.h>

typedef __int128 int128_t;

int128_t parse_number(const char *str, int base, int *is_negative);
void int_to_base(int128_t num, int base, char *result, int uppercase);

#endif
