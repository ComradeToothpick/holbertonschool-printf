#include <limits.h>
#include <stdio.h>
#include "main.h"

/**
 * main - Entry point
 *
 * Return: Always 0
 */
int main(void)
{
    int len;
    int len2;
    long int l;
    unsigned int ui;
    void *addr;

    len = _printf("Let's try to printf a simple sentence.\n");
    len2 = printf("Let's try to printf a simple sentence.\n");
    ui = (unsigned int)INT_MAX + 1024;
    addr = (void *)0x7ffe637541f0;
    _printf("Length:[%d, %i]\n", len, len);
    printf("Length:[%d, %i]\n", len2, len2);
    _printf("Negative:[%d]\n", -762534);
    printf("Negative:[%d]\n", -762534);
    _printf("Unsigned:[%u]\n", ui);
    printf("Unsigned:[%u]\n", ui);
    _printf("Unsigned octal:[%o]\n", ui);
    printf("Unsigned octal:[%o]\n", ui);
    _printf("Unsigned hexadecimal:[%x, %X]\n", ui, ui);
    printf("Unsigned hexadecimal:[%x, %X]\n", ui, ui);
    _printf("Character:[%c]\n", 'H');
    printf("Character:[%c]\n", 'H');
    _printf("String:[%s]\n", "I am a string !");
    printf("String:[%s]\n", "I am a string !");
    _printf("Address:[%p]\n", addr);
    printf("Address:[%p]\n", addr);
    len = _printf("Percent:[%%]\n");
    len2 = printf("Percent:[%%]\n");
    _printf("Len:[%d]\n", len);
    printf("Len:[%d]\n", len2);
    _printf("Unknown:[%r]\n");
    printf("Unknown:[%r]\n");

    len = _printf("%");
    len2 = printf("%");
    _printf("Len:[%d]\n", len);
    printf("Len:[%d]\n", len2);
    _printf("%d", 0);
    printf("%d", 0);
    _printf("%d", INT_MAX);
    printf("%d", INT_MAX);
    _printf("%d", INT_MIN);
    printf("%d", INT_MIN);
    l = INT_MAX + 1024;
    _printf("%d", l);
    printf("%d", l);
    l = INT_MIN - 1024;
    _printf("%d", l);
    printf("%d", l);
    _printf("There is %d bytes in %d KB\n", 1024, 1);
    printf("There is %d bytes in %d KB\n", 1024, 1);
    _printf("%d + %d = %d\n", INT_MIN, INT_MAX, (INT_MIN + INT_MAX));
    printf("%d + %d = %d\n", INT_MIN, INT_MAX, (INT_MIN + INT_MAX));
    _printf("%i", 0);
    printf("%i", 0);
    _printf("%i", INT_MAX);
    printf("%i", INT_MAX);
    _printf("%i", INT_MIN);
    printf("%i", INT_MIN);
    l = INT_MAX + 1024;
    _printf("%i", l);
    printf("%i", l);
    l = INT_MIN - 1024;
    _printf("%i", l);
    printf("%i", l);
    _printf("There is %i bytes in %i KB\n", 1024, 1);
    printf("There is %i bytes in %i KB\n", 1024, 1);
    _printf("%i + %i = %i\n", INT_MIN, INT_MAX, (INT_MIN + INT_MAX));
    printf("%i + %i = %i\n", INT_MIN, INT_MAX, (INT_MIN + INT_MAX));
    _printf("%d\n", 10000);
    printf("%d\n", 10000);
    _printf("%i\n", 10000);
    printf("%i\n", 10000);
    l = UINT_MAX + 1024;
    _printf("%u\n", l);
    printf("%u\n", l);
    _printf("%o\n", l);
    printf("%o\n", l);
    _printf("%x\n", l);
    printf("%x\n", l);
    _printf("%X\n", l);
    printf("%X\n", l);
    _printf("%b\n", l);
    printf("%b\n", l);

    return (0);
}
