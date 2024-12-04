#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print(char *out_buf, const char *format, const char *number_str)
{
	int number = 0;
	if (strncmp(number_str, "0x", 2) == 0)
	{
		number = (int)strtol(number_str, NULL, 16);
	}
	else
	{
		number = (int)strtol(number_str, NULL, 10);
	}

	char formatted_number[100];
	if (strchr(format, '+'))
	{	 // Check for '+' flag
		snprintf(formatted_number, sizeof(formatted_number), format, number);
	}
	else if (strchr(format, ' '))
	{	 // Check for ' ' flag
		if (number >= 0)
			snprintf(formatted_number, sizeof(formatted_number), format, number);
		else
			snprintf(formatted_number, sizeof(formatted_number), format, number);
	}
	else
	{
		snprintf(formatted_number, sizeof(formatted_number), format, number);
	}

	strcpy(out_buf, formatted_number);
}
