#include "utils.h"

#include <string.h>

int parse_base(const char *number)
{
	if (number[0] == '0')
	{
		if (number[1] == 'x' || number[1] == 'X')
			return 16;
		if (number[1] == 'b' || number[1] == 'B')
			return 2;
		if (number[1] == 'o' || number[1] == 'O')
			return 8;
	}
	return 10;
}

int get_target_base(const char *format)
{
	char c = format[strlen(format) - 1];
	switch (c)
	{
	case 'b':
		return 2;
	case 'o':
		return 8;
	case 'd':
		return 10;
	case 'x':
	case 'X':
		return 16;
	}
	return 0;
}

int is_valid_format(const char *format)
{
	return strchr(format, '%') != NULL && strpbrk(format, "bodxX") != NULL;
}
