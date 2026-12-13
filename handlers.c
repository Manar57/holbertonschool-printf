#include "main.h"

/**
 * _putchar - writes a character to stdout
 * @c: the character to write
 *
 * Return: 1 on success, -1 on error
 */
int _putchar(char c)
{
	return (write(1, &c, 1));
}

/**
 * print_char - prints a character
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_char(va_list *args)
{
	return (_putchar(va_arg(*args, int)));
}

/**
 * print_string - prints a string
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_string(va_list *args)
{
	char *str = va_arg(*args, char *);
	int i;

	if (str == NULL)
		str = "(null)";

	for (i = 0; str[i] != '\0'; i++)
		_putchar(str[i]);

	return (i);
}

/**
 * print_percent - prints a percent sign
 * @args: the list of arguments (unused)
 *
 * Return: number of characters printed
 */
int print_percent(va_list *args)
{
	(void)args;
	return (_putchar('%'));
}
