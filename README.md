# _printf #
Known issues
 - _printf does not always return the correct number of characters written to stdout, as the cases where a va_arg is used sometimes print more than 1 character (%s) but handle_cases only returns 1.
