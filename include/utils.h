#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>

int detect_base(const char *number);
__int128 parse_number(const char *number, int base);

#endif	  // UTILS_H
