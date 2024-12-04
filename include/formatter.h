#ifndef FORMATTER_H
#define FORMATTER_H

#include "parser.h"

#include <stddef.h>

void format_number(char *buffer, size_t size, int128_t value, const char *format);

#endif	  // FORMATTER_H
