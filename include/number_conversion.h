#ifndef NUMBER_CONVERSION_H
#define NUMBER_CONVERSION_H

#include <stdio.h>

long long parseNumber(const char *number);
void formatNumber(char *out_buf, const char *format, __int128_t value);
void print(char *out_buf, const char *format, const char *number);

#endif	  // NUMBER_CONVERSION_H
