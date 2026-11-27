#include "main.h"

/**
 * print_base - affiche un nombre positif dans une base donnee
 * @n: le nombre a afficher
 * @base: la base (10, 8 ou 16)
 * @digits: les symboles de la base (ex : "0123456789abcdef")
 *
 * Return: nombre de caracteres affiches
 */
int print_base(unsigned int n, unsigned int base, char *digits)
{
	int count = 0;

	if (n / base)
		count += print_base(n / base, base, digits);
	_putchar(digits[n % base]);
	return (count + 1);
}

/**
 * print_unsigned - gere le specificateur %u
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_unsigned(va_list *args)
{
	return (print_base(va_arg(*args, unsigned int), 10, "0123456789"));
}

/**
 * print_octal - gere le specificateur %o
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_octal(va_list *args)
{
	return (print_base(va_arg(*args, unsigned int), 8, "01234567"));
}

/**
 * print_hex - gere le specificateur %x (minuscules)
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_hex(va_list *args)
{
	return (print_base(va_arg(*args, unsigned int), 16, "0123456789abcdef"));
}

/**
 * print_hex_upper - gere le specificateur %X (majuscules)
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_hex_upper(va_list *args)
{
	return (print_base(va_arg(*args, unsigned int), 16, "0123456789ABCDEF"));
}
