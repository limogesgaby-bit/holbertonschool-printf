#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>

/**
 * struct spec - associe un specificateur a sa fonction
 * @specifier: le caractere apres le '%' (ex : "c", "s", "d")
 * @func: la fonction qui gere ce specificateur
 */
typedef struct spec
{
	char *specifier;
	int (*func)(va_list *args);
} spec_t;

int _printf(const char *format, ...);
int _putchar(char c);
int print_char(va_list *args);
int print_string(va_list *args);
int handle_mod(va_list *args);
int print_int(va_list *args);
int print_base(unsigned int n, unsigned int base, char *digits);
int print_unsigned(va_list *args);
int print_octal(va_list *args);
int print_hex(va_list *args);
int print_hex_upper(va_list *args);

#endif /* MAIN_H */
