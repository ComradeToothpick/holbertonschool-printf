#include "variadic_functions.h"
#include <stdio.h>
#include <stdarg.h>

/**
 * print_all - prints anything
 * @format: list of types of args
 *
 * Return void
 */
void print_all(const char * const format, ...)
{
va_list args;
unsigned int i = 0;
char *str, *sep = "";

va_start(args, format);

while (format != NULL && format[i] != '\0')
{

switch (format[i])
{
case 'c':
printf("%s%c", sep, va_arg(args, int));
sep = ", ";
break;

case 'i':
printf("%s%d", sep, va_arg(args, int));
sep = ", ";
break;

case 'f':
printf("%s%f", sep, va_arg(args, double));
sep = ", ";
break;

case 's':
str = va_arg(args, char *);
if (str == NULL)
str = "(nil)";

printf("%s%s", sep, str);
sep = ", ";
break;
}
i++;
}
va_end(args);
printf("\n");
}
