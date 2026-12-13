#include "main.h"

/**
 * handle_specifier - prints the output of one conversion specifier
 * @c: the character that follows '%'
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
static int handle_specifier(char c, va_list *args)
{
	specifier_t specs[] = {
		{'c', print_char},
		{'s', print_string},
		{'%', print_percent},
		{'d', print_int},
		{'i', print_int},
		{'\0', NULL}
	};
	int i;

	for (i = 0; specs[i].c != '\0'; i++)
	{
		if (specs[i].c == c)
			return (specs[i].f(args));
	}

	_putchar('%');
	_putchar(c);
	return (2);
}

/**
 * _printf - produces output according to a format
 * @format: the format string
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count = 0;

	if (format == NULL)
		return (-1);

	va_start(args, format);
	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] != '%')
		{
			count += _putchar(format[i]);
			continue;
		}
		i++;
		if (format[i] == '\0')
		{
			count = -1;
			break;
		}
		count += handle_specifier(format[i], &args);
	}
	va_end(args);

	return (count);
}
