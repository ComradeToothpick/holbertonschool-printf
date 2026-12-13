#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include <unistd.h>
#include "main.h"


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
	char *output;
	long int pow_ten, temp, sign;
	char newchar;
	unsigned int len, i;

	i = 0;
	len = 1;
	sign = 1;
	if (num < 0)
	{
		sign = -1;
		len++;
		i++;
	}
	for (pow_ten = 10; pow_ten <= sign * num; pow_ten *= 10)
		len++;
	output = malloc((len + 1) * sizeof(char));
	if (output == NULL)
		return (NULL);
	while (pow_ten > 1)
	{
		pow_ten /= 10;
		temp = sign * (num - num % pow_ten)/pow_ten;
		num -= sign * temp * pow_ten;
		newchar = temp + '0';
		output[i] = newchar;
		i++;
	}
	if (sign == -1)
		output[0] = '-';
	output[len] = 0;
	return (output);
}

/**
 * _int_to_octal - Converts the given integer to a character array of the octal
 * representation of that number
 * @num: The integer to convert
 * Return: pointer to a character array of the representation of the number
 * in base 8 (octal)
 */
char *_int_to_octal(unsigned long int num)
{
	unsigned long int pow_eight, temp;
	unsigned int len, i;
	char *output;

	len = 1;
	i = 0;
	pow_eight = 8;
	temp = 0;
	while (pow_eight <= num)
	{
		pow_eight *= 8;
		len++;
	}
	output = malloc((len + 1) * sizeof(char));
	if (output == NULL)
		return (NULL);
	while (pow_eight > 1)
	{
		pow_eight /= 8;
		temp = (num - (num % pow_eight)) / pow_eight;
		num -= temp * pow_eight;
		output[i] = temp + '0';
		i++;
	}
	output[len] = 0;
	return (output);
}

/**
 * _int_to_hex - Converts the given integer to a character array of the
 * hexadecimal representation of that number
 * @num: The integer to convert
 * @caps: Bool to check if printing with capital or lowercase values
 * Return: pointer to a character array of the representation of the number
 * in base 16 (hexadecimal)
 */
char *_int_to_hex(unsigned long int num, bool caps)
{
	char newchar;
	unsigned long int pow_sixteen, temp;
	unsigned int len, i;
	char *output;

	len = 1;
	i = 0;
	pow_sixteen = 16;
	temp = 0;
	while (pow_sixteen <= num)
	{
		pow_sixteen *= 16;
		len++;
	}
	output = malloc((len + 1) * sizeof(char));
	if (output == NULL)
		return (NULL);
	while (pow_sixteen > 1)
	{
		pow_sixteen /= 16;
		temp = (num - (num % pow_sixteen)) / pow_sixteen;
		num -= temp * pow_sixteen;
		if (temp < 10)
			newchar = temp + '0';
		else if (caps)
			newchar = (temp - 10) + 'A';
		else
			newchar = (temp - 10) + 'a';
		output[i] = newchar;
		i++;
	}
	output[len] = 0;
	return (output);
}
