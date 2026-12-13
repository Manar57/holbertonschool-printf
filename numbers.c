#include "main.h"

/**
 * print_int - prints a signed integer
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_int(va_list *args)
{
	int n = va_arg(*args, int);
	unsigned int num = n;
	unsigned int divisor = 1;
	int count = 0;

	if (n < 0)
	{
		count += _putchar('-');
		num = -num;
	}

	while (num / divisor > 9)
		divisor *= 10;

	while (divisor != 0)
	{
		count += _putchar((num / divisor) % 10 + '0');
		divisor /= 10;
	}

	return (count);
}
