# _printf #

## Project overview
In this project, we were tasked with creating our very own printf function _printf. 

## How it works
_printf is a function that prints an output according to a format and writes it into the standard output (stdout). Format is a character string, composed of zero or more directives.

### Prototype
is int _printf(const char *format, ...); Stored in "main.h"

### What it can handle
The program can handle the following conversion specifiers:
* %c
Prints a single character.
* %s
Prints a string.
* %%
Prints a literal percent sign.
* %i
Prints an integer.
* %d
Prints a decimal.
* %u
Prints an unsigned integer.
* %b
Prints binary (base-2) integers.
* %o
Prints octal (base-8) integers.
* %x 
Prints lower case hexadecimals.
* %X
Prints upper case hexadecimals.

### Return
Returns the number of characters printed (excluding the terminating null byte in strings), or -1 on error.

## Usage
#### Example code:
```sh
_printf("Hello %s%c\en", "world", '!');
```
#### Output:
Hello world!

## Known bugs
The program incorectly handles overflow for Unsigned long int inputs, which include the %u, %x, %X, %b, and %o cases.
* It fails in:\
_printf("%u/b/o/x/X", l); where l is a long int equals to UINT_MAX + 1024

Please reach out to 15695@holbertonstudents.com or hwspencer@hotmail.com to report other discovered bugs.

#### To run the man page:
```sh
man ./man_3_printf
```
## Authors
Henry Spencer - (hwspencer@hotmail.com)
Vina Ashrafi - (15695@holbertonstudents.com)
