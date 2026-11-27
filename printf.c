#include <stddef.h>
#include "main.h"

/**
 * print_int - gere les specificateurs %d et %i
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_int(va_list *args)
{
	int n = va_arg(*args, int);
	unsigned int num;
	int count = 0;

	if (n < 0)
	{
		count += _putchar('-');
		num = -(unsigned int)n;
	}
	else
		num = n;
	return (count + print_base(num, 10, "0123456789"));
}

/**
 * _printf - produit une sortie selon un format
 * @format: la chaine de format
 *
 * Return: nombre de caracteres affiches, -1 en cas d'erreur
 */
int _printf(const char *format, ...)
{
	int i, j, length = 0;
	va_list args;
	spec_t specs[] = {
		{"c", print_char}, {"s", print_string}, {"%", handle_mod},
		{"d", print_int}, {"i", print_int}, {"u", print_unsigned},
		{"o", print_octal}, {"x", print_hex}, {"X", print_hex_upper},
		{NULL, NULL}
	};

	if (format == NULL)
		return (-1);
	va_start(args, format);
	for (i = 0; format[i]; i++)
	{
		if (format[i] != '%')
		{
			length += _putchar(format[i]);
			continue;
		}
		if (format[i + 1] == '\0')
		{
			va_end(args);
			return (-1);
		}
		i++;
		for (j = 0; specs[j].specifier != NULL; j++)
			if (format[i] == specs[j].specifier[0])
				break;
		if (specs[j].specifier != NULL)
			length += specs[j].func(&args);
		else
			length += _putchar('%') + _putchar(format[i]);
	}
	va_end(args);
	return (length);
}
