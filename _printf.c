#include "main.h"
#include <stdarg.h>
#include <unistd.h>

/**
 * _printf - produces output according to a format
 * @format: character string
 *
 * Return: n of chars printed
 */
int _printf(const char *format, ...)
{
unsigned int i = 0;
va_list args;
int ch;
char *str;
int len;

va_start(args, format);

while (format != NULL && format[i] != '\0')
{
switch (format[i])
{
case 'c':
ch = va_arg(args, int);
return(write(1, &ch, 1));

case 's':
str = va_arg(args, char *);
for (len = 0; str[len] != '\0'; len++)
;
return(write(1, &str, len));

case '%':
return(write(1, "%", 1));

default:
break;
}
i++;
}
va_end(args);
return(2);
}
