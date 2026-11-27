#include <unistd.h>
#include "main.h"

/**
 * _putchar - ecrit un caractere sur la sortie standard
 * @c: le caractere a ecrire
 *
 * Return: 1 si succes, -1 si erreur
 */
int _putchar(char c)
{
	return (write(1, &c, 1));
}

/**
 * print_char - gere le specificateur %c
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_char(va_list *args)
{
	return (_putchar(va_arg(*args, int)));
}

/**
 * print_string - gere le specificateur %s
 * @args: la liste des arguments
 *
 * Return: nombre de caracteres affiches
 */
int print_string(va_list *args)
{
	int i;
	char *str;

	str = va_arg(*args, char *);
	if (str == NULL)
		str = "(null)";
	for (i = 0; str[i]; i++)
		_putchar(str[i]);
	return (i);
}

/**
 * handle_mod - gere le specificateur %%
 * @args: la liste des arguments (non utilisee)
 *
 * Return: nombre de caracteres affiches
 */
int handle_mod(va_list *args)
{
	(void)args;
	return (_putchar('%'));
}
