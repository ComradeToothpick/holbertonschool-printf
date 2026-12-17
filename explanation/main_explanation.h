#ifndef MAIN_H
#define MAIN_H

#include <stdbool.h>

int _printf(const char *format, ...); 
/*writes the input characters (excluding the null byte), according to the format string, into the terminal and returns the number of characters excluding the null byte. */
int _strlen(char *str);
/* gets the length of a string excluding the null byte*/
int handle_cases(va_list *list, int *i, const char *format, bool *primed);
/* handles characters according to their format. handles conversion specifiers */
int chars_to_write(int i, const char *format);
/* gets the number of characters, until terminsated by % or \0 */
char *_int_to_str(long int num);
/* turns an int into string and returns it */
char *_int_to_octal(unsigned long int num);
/* turns an int into its base 8 and returns it as a string */
char *_unsigned_to_str(unsigned long int num);
/* turns an unsigned int into string and returns it */
char *_int_to_binary(unsigned long int num);
/* turns an int into its base 2 and returns it as string */
char *_int_to_hex(unsigned long int num, bool caps);
/* turns an int into its base 16 and returns it as a string */
ssize_t free_write(int filedes, void *buf, size_t nbytes);
/* gets nbytes from buf and puts it into filesdes then frees buf*/
int handle_primed(char c, va_list *list, int *i, const char *format);
/* handles primed chracters cases */
int handle_uli(char c, va_list *list, int *i, const char *format);
/* handles unsigned long ints */
#endif
