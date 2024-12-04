#ifndef OUTPUT_FORMATTER_H
#define OUTPUT_FORMATTER_H

#include "format_parser.h"
#include "num_converter.h"

void format_and_print(char *out_buf, FormatSpec *spec, int128_t number);

#endif	  // OUTPUT_FORMATTER_H
