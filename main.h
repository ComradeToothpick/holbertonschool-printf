#ifndef MAIN_H
#define MAIN_H

#include <stdbool.h>

int _printf(const char *format, ...);
int _strlen(char *str);
int handle_cases(va_list *list, int *i, const char *format, bool *primed);
int chars_to_write(int i, const char *format);
char * _int_to_str(long int num);

#endif
