#include "utils.h"

#include <ctype.h>
#include <string.h>

// Determines the base of the input number based on its prefix
int parse_base(const char *number)
{
	if (number[0] == '0')
	{
		if (number[1] == 'x' || number[1] == 'X')
			return 16;	  // Hexadecimal
		if (number[1] == 'b' || number[1] == 'B')
			return 2;	 // Binary
		if (number[1] == 'o' || number[1] == 'O')
			return 8;	 // Octal
	}
	return 10;	  // Default to decimal
}

// Determines the target base based on the format specifier
int get_target_base(const char *format)
{
	char c = format[strlen(format) - 1];	// Last character is the specifier
	switch (c)
	{
	case 'b':
		return 2;	 // Binary
	case 'o':
		return 8;	 // Octal
	case 'd':
		return 10;	  // Decimal
	case 'x':		  // Hexadecimal (lowercase)
	case 'X':
		return 16;	  // Hexadecimal (uppercase)
	default:
		return 0;	 // Unsupported format
	}
}

// Validates if the format string is valid
int is_valid_format(const char *format)
{
	if (format[0] != '%' || strlen(format) < 2)
		return 0;	 // Must start with '%' and have at least one specifier

	const char *valid_specifiers = "bodxX";	   // Supported conversion specifiers
	const char *valid_flags = "0-+ #";		   // Supported flags for formatting
	int has_specifier = 0;

	// Iterate through the format string
	for (size_t i = 1; i < strlen(format); i++)
	{
		char c = format[i];

		// Check if it's a valid specifier
		if (strchr(valid_specifiers, c))
		{
			has_specifier = 1;
			break;
		}
		// Check if it's a valid flag or a digit for width
		else if (!strchr(valid_flags, c) && !(isdigit(c)))
		{
			return 0;	 // Invalid character in format
		}
	}
	return has_specifier;	 // Ensure at least one valid specifier exists
}
