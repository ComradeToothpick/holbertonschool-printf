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
	char c, *str, c_write;
	int len, temp;

	c = *(format + *i);
	if (*primed)
	{
		*primed = false;
		switch (c)
		{
		case 'c':
			c_write = va_arg(*list, int);
			temp = write(1, &c_write, 1);
			*i += 1;
			return temp;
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
			return (write(1, str, _strlen(str)));
		case 'd':
			temp = va_arg(*list, int);
			str = (_int_to_str((long int) temp));
			*i += 1;
			return (write(1, str, _strlen(str)));
		case '%':
			*i += 1;
			return (write(1, &"%", 1));
		case '\0':
			*i += 1;
			return (-1);
		default:
			len = chars_to_write(*i, format);
			if (write(1, &"%", 1) == -1)
			{
				return (-1);
			}
			temp = (write(1, format + *i, len));
			*i += len + 1;
			return (temp + 1);
		}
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
 * chars_to_write - Gets the number of chars to write, terminates on a % or \0
 * @i: The position in the format string
 * @format: The string to collect the length from
 * Return: The number of characters to write to stdout
 */
int chars_to_write(int i, const char *format)
{
	char c;
	int len;

	len = 0;
	c = '0';
	while (c != 0 && c != '%')
	{
		c = *(format + i + len);
		if (c != 0 && c != '%')
		{
			len++;
		}
	}
	return (len);
}

/**
 * _strlen - collects the length of a string, excluding the \0 at the end
 * @str: The string to get the length of
 * Return: The number of non \0 characters in the char array str, or -1 on fail
 */
int _strlen(char *str)
{
	int i;
	char c;

	if (str == NULL)
	{
		return (-1);
	}

	i = 0;
	c = '0';
	while (c != 0)
	{
		c = *(str + i);
		if (c != 0)
		{
			i++;
		}
	}
	return (i);
}

/**
 * int_to_str - converts integer to string
 * @num: the input
 * @str: the string int turns into
 *
 * Return: the string int turns into
 */
char * _int_to_str(long int num)
{
	char *str;
	long int pow_ten, temp, sign;
	char newchar;
	int i = 0;
	int length = 1;

	sign = 1;
	if (num < 0)
	{
		sign = -1;
		length++;
		i++;
	}
	for (pow_ten = 10; pow_ten <= sign * num; pow_ten *= 10)
		length++;
	str = malloc(length);
		if (str == NULL)
		return (NULL);
	while (pow_ten > 1)
	{
		pow_ten /= 10;
		temp = sign * (num - num % pow_ten)/pow_ten;
		num -= sign * temp * pow_ten;
		newchar = temp + '0';
		str[i] = newchar;
		i++;
	}
	if (sign == -1)
		str[0] = '-';
	return (str);
}
