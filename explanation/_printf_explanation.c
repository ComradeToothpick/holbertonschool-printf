/**
 * The purpose of this "code" is solely for undestanding and learning.
 * Therefore it is most likely non betty compliant and may not compile.
 * It is not used in the process of making the program.
 * This is just me using the comments to go through the code and write what is happening line by line.
 */
#include <stdlib.h> 
#include <stdarg.h>
#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include <unistd.h>
#include "main.h"

/**
 * _printf - Prints any number of arguments of any type
 * prints characters according to the format string. and returns the number of characters printed.
 * @format: The character types listed in string form
 * Return: The number of characters printed, or -1 on fail
 */
int _printf(const char *format, ...)
{
	va_list list; /* list of arguments to be added */
	bool primed; 
    /**
     * primed is true or false variable that is used to check different cases.
     * it remains true for characters that are flags but it is false for non flag characters.
     */
	int i, len, write_len, total_write_len;
    /**
     * i is for the position in the format string
     * len is the length of format string.
     * write_len is the length characters that handle_cases return
     * total_write_len is to total length of everything printed.
     */
	char c; /* c is the character we're checking */

	if (format == NULL) /* checks if format actually has stuff in it */
	{
		return (-1); /* -1 if fail */
	}
	primed = false; /* primed is set to falsed. it will only be true for flagged characters */
	i = 0; /* position in format set to 0 */
	write_len = 0;
	total_write_len = 0;
	c = '0'; /* c set to 48 just so it starts the loop */
	len = 0; /* len of format is not counted yet */
	while (c != 0) /* while c is not 0 (its not) */
	{
		c = *(format + len); /* c = format[len], len is 0 so c = format[0]*/
		if (c != 0) /* c is in the 0 postion of format and if its not a null byte, */
		{
			len++; /* len incerements, therefore moves to next postion, and it will keep going until it reaches the null byte. therefore getting the length of the format string. */
		}
	}
	va_start(list, format); /* here it initialises the list to add arguments coming after the format */
	while (i < len) /* i is the postion in the format string, so while i is less than the length, meaning goes until null byte */
	{
		/* until it reaches the null byte, */
		write_len = handle_cases(&list, &i, format, &primed); /* gives write_len output of the handle_cases function which is ultimately the number of bytes taken out of the relative argument */
		if (write_len == -1) /* this would mean it failed */
		{
			va_end(list); /* clears the list */
			return (-1); /* return -1, meaning fail */
		}
		total_write_len += write_len; /* this would give the total length or bytes of each argument put together */
	}
	va_end(list); /* ending list */
	return (total_write_len); /* return number of characters printed, which are number the total chars of all arguments passed */
}

/**
 * handle_cases - Handles the different cases of the format characters
 * and writes them
 * @list: The memory address of the started list of arguments
 * @i: The index of the char in format to check
 * @format: The string containing the format of the arguments to print them as
 * @primed: The memory address of the boolean that keeps track of if we've
 * just read a flag character
 * Return: The number of characters (bytes) written to stdout, or -1 on fail
 */
int handle_cases(va_list *list, int *i, const char *format, bool *primed)
{
	char c; /* this is the character of where the index is pospositioned in format */
	int len, temp; /* len is the format len and temp is going to store a backup value */

	c = *(format + *i); /* in other words c = format[i], so c is whatever character that is in the i postition in the format string */
	if (*primed) /* if prime is true */
	/**
	 * Since prime is set to false, first time around, it would skip this loop.
	 * however, it goes to switch and if c is any of the primed character prime would be true.
	 * so basicaly what this does, is that it checks if the character before was a primed characters.
	 * and if it was, it would set prime to false (reset prime)
	 * then calls handle_primed which does a switch based on what c is.
     */
	{
		*primed = false; /* to reset prime */
		return (handle_primed(c, list, i, format)); /* returns what handle_primed returns which would ultipmately be number of bytes taken out of an arg put into stout */
	}
	switch (c) /* if prime is not true, meaning the c before wasn't a flag, we check if c is: */
	{
		case '%': /* if c is a flag, */
			*primed = true; /* prime is true,*/
			*i += 1; /* position in the format string moves to the next, */
			return (handle_cases(list, i, format, primed)); /* then it would return what handle_cases would return for that case */
		case '\0': /* if c is a null byte, */
			*i += 1; /* i moves one position */
			return (0); /* end of string so it returns */
		default: /* otherwise if its everything else, */
			len = chars_to_write(*i, format); /* len is the number of chars in the format string from i position to '\0' or % */
			temp = (write(1, format + *i, len)); /* we give temp value for number of bytes (len), taken out of format, starting from i position, put into stdout */
			*i += temp; /* and we add the number of bytes to i so that the i postion moves by that amount */
			return (temp); /* and we return temp which is the number of bytes*/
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
	ssize_t out; /* is going to store number of bytes written */ 
	/* ssize_t is signed size type, meaning it can also return -1 if write fails */

	out = write(filedes, buf, nbytes); /* out is nbytes from buf going into filedes, if it fails it be a negative number */
	free(buf); /* to make it memory safe */
	return (out); /* it would return number of bytes, so very memory efficient */
}

/**
 * handle_primed - Handles the primed case of @c
 * in handle_cases it says if character is primed do this function.
 * @c: The case to check
 * @list: The list of arguments to pull from
 * @i: The position in the format string
 * @format: The pointer to the beginning of the format string
 * Return: The number of characters successfully written to stdout
 */
int handle_primed(char c, va_list *list, int *i, const char *format)
{
	char *str, c_write; 
	/* str is where the string argument is going to be stored and c_write is where our character (int) argument is going to be stored */
	int temp; /* going to be used to hold back up value */

	switch (c) /* based on what c is, */
	{
	case 'c': /* if its a character */
		c_write = va_arg(*list, int); /* we put the int argument to c_write as we can't put values in write, we need to put address */
		*i += 1; /* increment the position */
		return (write(1, &c_write, 1)); /* write will take 1 byte out of c_write and put it into stdout. The number of bytes write put in stdout, is also what is returned */
	case 's': /* if its a string */
		str = va_arg(*list, char *); /* we store the string argument in str so it has an address */
		if (str == NULL) /* null check for str, meaning if str is (char *)0 */
			str = "(null)"; /* store the string literal (null) into str */
		*i += 1; /* moves the position by one */
		return (write(1, str, _strlen(str))); /* write take the string lenth of str (number of bytes) from str and put it into stdout, and the number of bytes is returned */
	case 'i': /* if its an integer */
		temp = va_arg(*list, int); /* temp will hold the vlaue for int argument in the list */
		str = (_int_to_str((long int) temp)); /* we use _int_to_str function to turn the long int value in temp into text */
		/* this is because write only writes as characters */
		*i += 1; /* position in format string moves forward by one */
		return (free_write(1, str, _strlen(str))); /* get string length of str and uses that same number of bytes taken from str and puts it in stdout, then frees str */
	case 'd': /* if its a decimal */
		temp = va_arg(*list, int); /* we store the int argument in the temp */
		str = (_int_to_str((long int) temp)); /* then we convert it to string and store it in str (it says long int because thats what _int_to_str takes)*/
		*i += 1; /* move the position forward by 1 */
		return (free_write(1, str, _strlen(str))); /* gets length of str which is the number of bytes, takes that number of bytes out of str into stout. then frees str. */
		/* the reason free_write is used in i and d case is because we used malloc in _int_to_str to create the str. */
	case '%': /* if its a literal %,*/
		*i += 1; /* moves by one position*/
		return (write(1, &"%", 1)); /* writes one byte from adress of string % so %, into stdout then returns one*/
	case '\0': /* is null byte*/
		*i += 1; /* increments 1*/
		return (-1); /* doesnt return because its excluding null byte */
	default: /* for other cases */
		return (handle_uli(c, list, i, format)); /* returns the handle_uli functions */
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
int handle_uli(char c, va_list *list, int *i, const char *format) /* the unhandled cases are unsigned long ints */
{
	unsigned long int u_temp; /* similar to other handles it has a temp to store variables so we can use in write */
	char *str; /* str is also used to hold the strong version of the argument */
	int len, temp; 
	/* length of the string argument excluding null byte and temp to write the argument and used to return number of characters excluding null byte */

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
		case 'o': /* if its an octal flag,*/
			u_temp = va_arg(*list, unsigned long int); /* u_temp store the argument*/
			str = _int_to_octal(u_temp); /* the str stores: the int argument that is in u_temp has been turned into octal then changed into a string format and returns that string into str */
			/* so in other temrs str stores the octal version of the int as a string */
			*i += 1; /* position in format moves by one */
			return (free_write(1, str, _strlen(str))); /* it returns: free_write gets length of str and takes that amount out of str, and writes it in the terminal, then frees str. the number of bytes that is written is returned.*/
		case 'u': /* this follows the same steps except is for unsigned int */
			u_temp = va_arg(*list, unsigned long int);
			str = _unsigned_to_str(u_temp);
			*i += 1;
			return (free_write(1, str, _strlen(str)));
		case 'b': /* this also follows same steps as octal or decimal just for binary*/
			u_temp = va_arg(*list, unsigned long int);
			str = _int_to_binary(u_temp);
			*i += 1;
			return (free_write(1, str, _strlen(str)));
		default: /* if not any of the cases in handle_primed and handle_uli, then it is none of the flag characters,*/
			len = chars_to_write(*i, format); /* so we just get the number of characters in the format string and put it into len */
			if (write(1, &"%", 1) == -1)* /* this checks if printing a literal % would fail or not */
				return (-1); /* return -1 if it fails */
			temp = (write(1, format + *i, len)); /* other wise, get len number of bytes from the format[i], write into into terminal then return the number of bytes or characters and store it into temp.*/
			*i += len + 1; /* the i position will go len times forward.*/
			return (temp + 1);
			/* and it would return the number of characters to write_len in_printf */
			/* I'm not sure about the + 1 in the last two lines */
		   
	}
}
