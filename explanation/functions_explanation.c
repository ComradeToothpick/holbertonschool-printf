/**
 * The purpose of this "code" is solely for undestanding and learning.
 * Therefore it is most likely non betty compliant and may not compile.
 * It is not used in the process of making the program.
 * This is just me using the comments to go through the code and write what is happening line by line.
 */

#include <stdlib.h> /* standard library */
#include <stdarg.h> /* for args and other things */
#include <stdio.h> /* standard io libarary */
#include <stddef.h> /* standard definitions for example type definition size_t or macro NULL */
#include <stdbool.h> /* for bool, true or false */
#include <unistd.h> /* unix standard - allows code to directly communicate with the OS Kernel */
#include "main.h" /* used to call function prototypes we made */


/**
 * chars_to_write - Gets the number of chars to write, terminates on a % or \0.
 * (terminating on % because % means format specifier.)
 * (if it is a literal % it is handled in the % case of primed_handle_cases which does not use this function, it would only count one just for the precent sign.)
 * @i: The position in the format string
 * @format: The string to collect the length from
 * Return: The number of characters to write to stdout
 */
int chars_to_write(int i, const char *format)
{
	char c; /* character in the format string */
	int len; /* number of character in the format string */

	len = 0; /* set to zero */
	c = '0'; /* set to a character literal 0, under the hood the code stores this as an ascii value of 48 */
    /* this is just to start the loop after this */
	while (c != 0 && c != '%') /* while c (the character) is not 0, which is not its 48, and character is not % */
	{
		c = *(format + i + len); /* in other word c = format[i + len], meaning c is the character in position i + len. */
		/* since len is zero at first c is first at postions format[i + 0] then as len increments c moves formard character by character */
        if (c != 0 && c != '%') 
        /** this would check if format[i + len] is not zero because that would mean null byte so len would be 0
         * and check is its format specifier.
         */
		{
			len++; /* if its not len moves forward one by one and increments */
		}
	}
	return (len); /* len stores length */
}

/**
 * _strlen - collects the length of a string, excluding the \0 at the end
 * @str: The string to get the length of
 * Return: The number of non \0 characters in the char array str, or -1 on fail
 */
int _strlen(char *str)
{
	int i; /* length of string */
	char c; /* position in the string */

	if (str == NULL) /* checks if string is not null */
	{
		return (-1);
	}

	i = 0; /* set to zero */
	c = '0'; /* set to 48 just to start the loop */
	while (c != 0) /* while c is not zero (its not) */
	{
		c = *(str + i); /* c = str[i] meaning c is now at the index */
		if (c != 0) /* until c is not '\0', */
		{
			i++; /* i increments and move one by one */
		}
	}
	return (i); /* i is length */
}

/**
 * _int_to_str - converts integer to string
 * @num: the input
 *
 * Return: the string int turns into
 */
char *_int_to_str(long int num)
{
	char *output; /* output string */
	long int pow_ten, temp, sign; /* long int so that it could hold more range */
    /**
     * pow_ten is going to be used to get digits buy * or / with this value. This is used because we're not allowed to use math.h.
     * temp is going to be used to value as backup.
     * sign is going to let us use this function for negative numbers as well.
     */
	char newchar; /* is the digit that turned into new a character */
	unsigned int len, i; /* len is going to be len that is unsigned (impossible to be negative) and i is the position in the string */

	i = 0; /* index of the string set to zero */
	len = 1; /* set to 1 since any number have at least one character otherwise its NULL */
	sign = 1; /* set to 1 but will change depending on number */
	if (num < 0) /* if number is negative */
	{
		sign = -1; /* sign sets to -1. this is because later on, if number is negative when it is multiplied by sign, it turns positive, so that we can use the same math expressions to retrieve each digit. */
		len++; /* if number is negative, there is at least 2 characters with the added '-'*/
		i++; /* index would also become 1 because at index 0 is the '-' character */
	}
	for (pow_ten = 10; pow_ten <= sign * num; pow_ten *= 10) 
    /* powe_ten starts at 10, while it is <= to sign * num (would just be the num but always positive), multiplies by 10 */
		len++; /* and len would get added */
    /**
     * so this would mean with num = -123, pow_ten = 10 less than (-1*-123) so pow_ten becomes 100 and len becomes 3.
     * then 100 < 123 so len++ again and it becomes 4, and pow_ten becomes 1000.
     * now pow_ten is 1000 so its not <= to 123, so loop stops.
     */
	output = malloc((len + 1) * sizeof(char)); /* the output string is allocated memory for 4 + 1 (for null byte) chars */
	if (output == NULL) /* checks if malloc worked */
		return (NULL);
    /* now that we know the length of the num and output string has memory allocated for its length, we need to retrieve each digit to put it in the string. */
	while (pow_ten > 1) /* while pow_ten more than 1, pow_ten at the beginning of this loop is 1000 */
	{
		pow_ten /= 10; /* pow_ten = 100 */
		temp = sign * (num - num % pow_ten) / pow_ten; /* temp would hold the value 1, the first digit of the number. */
		num -= sign * temp * pow_ten; /* num is subtracted by 100 so it be -23 */
		newchar = temp + '0'; /* newchar is 1 + '0', so 1 + 48 ascii code which is what come after 0 which is 1 */
		output[i] = newchar; /* then we put 49 ascii code or 1 in the i position of the output string, i = 1 first time around meaning character '1' would go in the second positiion of output string. first being the '-'. */
		i++; /* i increments, moving to the next position. */
	}
	if (sign == -1) 
		output[0] = '-'; /* this basically says if sign is set to -1, meaning the number is negative, at the 0 index put the char literal '-' .*/
	output[len] = 0; /* this adds the null byte at the end */
	return (output); /* returns the number in a string format */
}

/**
 * _int_to_octal - Converts the given integer to a character array of the octal
 * representation of that number
 * @num: The integer to convert
 * Return: pointer to a character array of the representation of the number
 * in base 8 (octal)
 * base 8 or octal is a positional number system where each digit is worth a power of 8. just like in decimal each digit worth a power of 10.
 */
char *_int_to_octal(unsigned long int num) /* this function takes a number and turns it into a string contatining its octal (base 8) number */

/**
 * how to get octal or base 8 of a number is:
 * for example 140 decimal number,
 * in decimal its (1 * 10^2) + (4 * 10^1) = 140
 * in octal its (2 * 8^2) + (1 * 8^1) + (4 * 8^0) = 214 this is writen as 0o214 because octal is formatted like that.
 */
{
	unsigned long int pow_eight, temp;
	/* so just like _int_to_str function for decimal and integers we have a variable to use as power.but instead of power 10 we have power 8 */
	/* temp for storing backup values */
	unsigned int len, i; /* len is going to be the length of the string and i is the position in the string */
	char *output; /* output is going to be storing the octal number as a string */

	len = 1; /* set to one becasue any number ever at least has one digit */
	i = 0; /* styarts in the zero position of string */
	pow_eight = 8; /* because its octal */
	temp = 0;
	while (pow_eight <= num) /* while 8 is less or equal than the input number*/
	{
		pow_eight *= 8; /* multiplies by eight meaning 8 * 8 then 8 * 8 * 8 and so on, until it surpasses the number. */
		len++; /* as to the length with each multiplication */
	}
	output = malloc((len + 1) * sizeof(char)); /* its mallocs the number of chars or digits + 1 for null byte */
	if (output == NULL) /* checks if it worked */
		return (NULL);
	while (pow_eight > 1) /* then similarly to the _int_to_str function it gets every digit */
	/* while the sum of the multiplication we did above that is stored in pow_eight is more than one,  */
	{
		pow_eight /= 8; /* divide by 8 */
		temp = (num - (num % pow_eight)) / pow_eight; /* similarly to decimal this does the same thing for octal to get every single digit to power of 8 */
		num -= temp * pow_eight; /* then this would calculate the remaining digits */
		output[i] = temp + '0'; /* in the first postion, it puts in the first octal digit as a character */
		i++; /* then goes to next position, and it keeps repeating that to get the octal number */
	}
	output[len] = 0; /* adds the NULL terminator at the end position */
	return (output); /* returns the string */
}

/**
 * so a few things to note:
 * octals are writen with the prefix 0o but output supposed to look like this: Unsigned octal:[20000001777], so prefix is left out here.
 * it also only takes unsigned numbers so only positive numbers.
 * but the task wants unsigned int, octal, hex. so handles are grouped in signed and unsigned and this handle is in the unsigned group
 * it just doen't have the sign value like _int_to_str but other than that its pretty similar
 */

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
