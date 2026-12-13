#ifndef MAIN_H
#define MAIN_H

#include <stdbool.h>

int _printf(const char *format, ...);
int _strlen(char *str);
int handle_cases(va_list *list, int *i, const char *format, bool *primed);
int chars_to_write(int i, const char *format);
char *_int_to_str(long int num);
char *_int_to_octal(unsigned long int num);
char *_unsigned_to_str(unsigned long int num);
char *_int_to_binary(unsigned long int num);
char *_int_to_hex(unsigned long int num, bool caps);
ssize_t free_write(int filedes, void *buf, size_t nbytes);
int handle_primed(char c, va_list *list, int *i, const char *format);
int handle_uli(char c, va_list *list, int *i, const char *format);

#endif
