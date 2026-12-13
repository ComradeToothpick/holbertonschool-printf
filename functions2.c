#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include <unistd.h>
#include "main.h"

/**
 * _unsigned_to_str - converts unsigned int to string
 * @num: the input
 *
 * Return: the string int turns into
 */
char *_unsigned_to_str(unsigned long int num)
{
	char *output;
	unsigned long int pow_ten, temp, len, i;
	char newchar;

	i = 0;
	len = 1;
	for (pow_ten = 10; pow_ten <= num; pow_ten *= 10)
		len++;
	output = malloc((len + 1) * sizeof(char));
	if (output == NULL)
		return (NULL);
	while (pow_ten > 1)
	{
		pow_ten /= 10;
		temp = (num - num % pow_ten) / pow_ten;
		num -= temp * pow_ten;
		newchar = temp + '0';
		output[i] = newchar;
		i++;
	}
	output[len] = 0;
	return (output);
}

/**
 * _int_to_binary - Converts the given integer to a character array of the
 * binary representation of that number
 * @num: The integer to convert
 * Return: pointer to a character array of the representation of the number
 * in base 2 (binary)
 */
char *_int_to_binary(unsigned long int num)
{
	unsigned long int pow_two, temp;
	unsigned int len, i;
	char *output;

	len = 1;
	i = 0;
	pow_two = 2;
	temp = 0;
	while (pow_two <= num)
	{
		pow_two *= 2;
		len++;
	}
	output = malloc((len + 1) * sizeof(char));
	if (output == NULL)
		return (NULL);
	while (pow_two > 1)
	{
		pow_two /= 2;
		temp = (num - (num % pow_two)) / pow_two;
		num -= temp * pow_two;
		output[i] = temp + '0';
		i++;
	}
	output[len] = 0;
	return (output);
}
