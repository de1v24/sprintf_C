#include "format_parser.h"

#include <string.h>

int parse_format(const char *format, FormatSpec *spec)
{
	const char *p = format;
	memset(spec->flags, 0, sizeof(spec->flags));
	spec->width = 0;
	spec->conversion_specifier = 0;

	if (*p++ != '%')
	{
		return -1;	  // Ошибка: не найдено '%'
	}

	// Флаги
	while (*p == '0' || *p == '-' || *p == '+' || *p == '#' || *p == ' ')
	{
		strncat(spec->flags, p, 1);
		++p;
	}

	// Ширина поля
	while (*p >= '0' && *p <= '9')
	{
		spec->width = spec->width * 10 + (*p - '0');
		++p;
	}

	// Указатель преобразования
	if (*p == 'd' || *p == 'o' || *p == 'x' || *p == 'X' || *p == 'b')
	{
		spec->conversion_specifier = *p;
	}
	else
	{
		return -1;	  // Unsupported format
	}

	return 0;	 // Успешный разбор
}
