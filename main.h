#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <stddef.h>
#include <unistd.h>

/**
 * struct specifier - maps a conversion specifier to its function
 * @c: the specifier character
 * @f: the function that prints the argument
 */
typedef struct specifier
{
	char c;
	int (*f)(va_list *args);
} specifier_t;

int _printf(const char *format, ...);
int _putchar(char c);
int print_char(va_list *args);
int print_string(va_list *args);
int print_percent(va_list *args);
int print_int(va_list *args);

#endif /* MAIN_H */
