#include "formatted_output.h"

#include <stdio.h>
#include <string.h>

void formatNumber(char *out_buf, const char *format, __int128_t value)
{
	// Создаем временный буфер для форматирования
	char tempBuffer[256];
	snprintf(tempBuffer, 256, format, (long long)value);	// Используем long long для упрощения

	strcpy(out_buf, tempBuffer);
}
