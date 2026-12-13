#include <limits.h>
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

	a = _printf("[%d, %i, %d, %d, %d]\n", 0, -762534, 1024, INT_MAX, INT_MIN);
	b = printf("[%d, %i, %d, %d, %d]\n", 0, -762534, 1024, INT_MAX, INT_MIN);
	printf("Length:[%d, %d]\n", a, b);
	return (0);
}
