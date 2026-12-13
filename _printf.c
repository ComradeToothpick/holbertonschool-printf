#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include <unistd.h>
#include "main.h"

/**
 * _printf - Prints any number of arguments of any type
 * @format: The character types listed in string form
 * Return: The number of characters printed, or -1 on fail
 */
int _printf(const char *format, ...)
{
	va_list list;
	bool primed;
	int i, len, write_len, total_write_len;
	char c;

	if (format == NULL)
	{
		return (-1);
	}
	primed = false;
	i = 0;
	write_len = 0;
	total_write_len = 0;
	c = '0';
	len = 0;
	while (c != 0)
	{
		c = *(format + len);
		if (c != 0)
		{
			len++;
		}
	}
	va_start(list, format);
	while (i < len)
	{
		write_len = handle_cases(&list, &i, format, &primed);
		if (write_len == -1)
		{
			va_end(list);
			return (-1);
		}
		total_write_len += write_len;
	}
	va_end(list);
	return (total_write_len);
}

/**
 * handle_cases - Handles the different cases of the format characters
 * and prints them
 * @list: The memory address of the started list of arguments
 * @i: The index of the char in format to check
 * @format: The string containing the format of the arguments to print them as
 * @primed: The memory address of the boolean that keeps track of if we've
 * just read a flag character
 * Return: The number of characters (bytes) written to stdout, or -1 on fail
 */
int handle_cases(va_list *list, int *i, const char *format, bool *primed)
{
	char c;
	int len, temp;

	c = *(format + *i);
	if (*primed)
	{
		*primed = false;
		return (handle_primed(c, list, i, format));
	}
	switch (c)
	{
		case '%':
			*primed = true;
			*i += 1;
			return (handle_cases(list, i, format, primed));
		case '\0':
			*i += 1;
			return (0);
		default:
			len = chars_to_write(*i, format);
			temp = (write(1, format + *i, len));
			*i += temp;
			return (temp);
	}
}

/**
 * free_write - Writes to @filedes @nbytes from @buf, then frees @buf
 * @filedes: The destination to write to
 * @buf: The address to write from
 * @nbytes: The number of bytes to write from @buf
 * Return: The number of bytes successfully written
 */
ssize_t free_write(int filedes, void *buf, size_t nbytes)
{
	ssize_t out;

	out = write(filedes, buf, nbytes);
	free(buf);
	return (out);
}

/**
 * handle_primed - Handles the primed case of @c
 * @c: The case to check
 * @list: The list of arguments to pull from
 * @i: The position in the format string
 * @format: The pointer to the beginning of the format string
 * Return: The number of characters successfully written to stdout
 */
int handle_primed(char c, va_list *list, int *i, const char *format)
{
	char *str, c_write;
	int temp;

	switch (c)
	{
	case 'c':
		c_write = va_arg(*list, int);
		*i += 1;
		return (write(1, &c_write, 1));
	case 's':
		str = va_arg(*list, char *);
		if (str == NULL)
			str = "(null)";
		*i += 1;
		return (write(1, str, _strlen(str)));
	case 'i':
		temp = va_arg(*list, int);
		str = (_int_to_str((long int) temp));
		*i += 1;
		return (free_write(1, str, _strlen(str)));
	case 'd':
		temp = va_arg(*list, int);
		str = (_int_to_str((long int) temp));
		*i += 1;
		return (free_write(1, str, _strlen(str)));
	case '%':
		*i += 1;
		return (write(1, &"%", 1));
	case '\0':
		*i += 1;
		return (-1);
	default:
		return (handle_uli(c, list, i, format));
	}
}

/**
 * handle_uli - Handles previously unhandled cases of @c
 * @c: The case to check
 * @list: The list of arguments to pull from
 * @i: The position in the format string
 * @format: The pointer to the beginning of the format string
 * Return: The number of characters successfully written to stdout
 */
int handle_uli(char c, va_list *list, int *i, const char *format)
{
	unsigned long int u_temp;
	char *str;
	int len, temp;

	switch (c)
	{
		case 'x':
			u_temp = va_arg(*list, unsigned long int);
			str = _int_to_hex(u_temp, false);
			*i += 1;
			return (free_write(1, str, _strlen(str)));
		case 'X':
			u_temp = va_arg(*list, unsigned long int);
			str = _int_to_hex(u_temp, true);
			*i += 1;
			return (free_write(1, str, _strlen(str)));
		case 'o':
			u_temp = va_arg(*list, unsigned long int);
			str = _int_to_octal(u_temp);
			*i += 1;
			return (free_write(1, str, _strlen(str)));
		case 'u':
			u_temp = va_arg(*list, unsigned long int);
			str = _unsigned_to_str(u_temp);
			*i += 1;
			return (free_write(1, str, _strlen(str)));
		case 'b':
			u_temp = va_arg(*list, unsigned long int);
			str = _int_to_binary(u_temp);
			*i += 1;
			return (free_write(1, str, _strlen(str)));
		default:
			len = chars_to_write(*i, format);
			if (write(1, &"%", 1) == -1)
				return (-1);
			temp = (write(1, format + *i, len));
			*i += len + 1;
			return (temp + 1);
	}
}
