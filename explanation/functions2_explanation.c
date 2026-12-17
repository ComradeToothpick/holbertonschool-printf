/**
 * The purpose of this "code" is solely for undestanding and learning.
 * Therefore it is most likely non betty compliant and may not compile.
 * It is not used in the process of making the program.
 * This is just me using the comments to go through the code and write what is happening line by line.
 */

#include <stdlib.h> /* standard library */
#include <stdarg.h> /* for args and other things */
#include <stdio.h> /* standard io library */
#include <stddef.h> /* standard definitions such as size_t and NULL */
#include <stdbool.h> /* standard bool for true or false */
#include <unistd.h> /* unix standard */
#include "main.h" /* used to call function prototypes */

/**
 * _unsigned_to_str - converts unsigned int to string
 * this functions is similar to _int_to_string function, however, it is for unsigned int.
 * @num: the input
 *
 * Return: the string int turns into
 */
char *_unsigned_to_str(unsigned long int num)
{
	char *output; /* the string unsigned int turns into */
	unsigned long int pow_ten, temp, len, i; /* unsigned long int to handle a larger range */
	/**
	 * everything is the same as _int_to_string except it doesnt have the sign variable. because it's unsigned int so it does not need that.
	 */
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
char *_int_to_binary(unsigned long int num) /* just like decimal and octal, binary is the same except it's with the power of two */
/**
 * for example 40 decimal is (4 * 10^1)
 * 40 in binary it would be:
 * (1 * 2^5) + (0 * 2^4) + (1 * 2^3) + (0 * 2^2) + (0 * 2^1) + (0 * 2^0)
 * 1			0			1			0			0			0
 * binary looks different becasue its base 2 and only has digits until 2, meaning 0 and 1, because 2 just becomes the next position up. similar to how 10 becomes the next position up in decimal. zeros are important as they show the position the 1s are at.
 */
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
