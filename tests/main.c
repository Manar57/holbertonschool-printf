#include <stdio.h>
#include "../main.h"

/**
 * main - compares _printf with printf
 *
 * Return: Always 0
 */
int main(void)
{
	int a, b;

	a = _printf("Char:[%c] String:[%s] Percent:[%%]\n", 'H', "Holberton");
	b = printf("Char:[%c] String:[%s] Percent:[%%]\n", 'H', "Holberton");
	printf("Length:[%d, %d]\n", a, b);
	return (0);
}
