#ifndef FORMAT_PARSER_H
#define FORMAT_PARSER_H

typedef struct
{
	char conversion_specifier;
	int width;
	char flags[5];	  // Объём для хранения до 4 флагов
} FormatSpec;

int parse_format(const char *format, FormatSpec *spec);

#endif	  // FORMAT_PARSER_H
