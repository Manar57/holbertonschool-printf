# Task 2: AI-Assisted Code Review

**Tool and model:** ChatGPT, GPT-6
**Date:** 2026-12-14

## Prompt used

```text
You are acting as a code reviewer for a C implementation of printf called _printf. Below is the entire codebase.

Project constraints:
- Compiled with gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format on Ubuntu 20.04
- Betty coding style
- No global variables, at most 5 functions per file
- Allowed functions: write, malloc, free, va_start, va_end, va_copy, va_arg
- Edge cases not specified by the project should behave like printf

Please review the code and give feedback on:
1. Code structure and readability
2. Logical correctness
3. Memory safety and low-level concerns
4. Edge cases and undefined behavior
5. Efficiency and architectural decisions

Pay particular attention to error handling and edge cases. For each finding, name the file and function and explain your reasoning.

Do not rewrite, optimize or fix the code. Only review it.

Codebase:
===== main.h =====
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
===== _printf.c =====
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
===== handlers.c =====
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
===== numbers.c =====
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
```

## AI response

# **Code Review:&#x20;**`_printf`**&#x20;Implementation**



Needs improvements

No obvious memory leaks



## **Overall assessment**

The code has a clean and relatively simple structure. Using a function-pointer table to dispatch conversion specifiers is a good architectural decision, and separating integer handling from the other handlers improves organization.

However, there are several important correctness issues, particularly around error handling, return values, integer overflow, and incomplete handling of `printf` edge cases.

The most significant issue is that **the implementation does not consistently detect or propagate output errors**. This can cause `_printf` to report successful output even when writing to stdout fails.

# **1. Code structure and readability**

## **Finding 1: Good separation of responsibilities**

Positive

**Files:** `_printf.c`, `handlers.c`, `numbers.c`

The code separates responsibilities into three files:

- `_printf.c`: Parses the format string and dispatches conversion specifiers.
- `handlers.c`: Implements character, string, and percent handlers.
- `numbers.c`: Implements integer formatting.

This makes the code easier to understand, test, and maintain.

The `specifier_t` structure is also a good design choice because it avoids a long sequence of `if/else` statements.

## **Finding 2: Function-pointer dispatch table**

**File:** `_printf.c`

**Function:** `handle_specifier`

```
specifier_t specs[] = {
        {'c', print_char},
        {'s', print_string},
        {'%', print_percent},
        {'d', print_int},
        {'i', print_int},
        {'\0', NULL}
};
```

The dispatch table is readable and easy to extend.

However, the table is recreated every time `handle_specifier` is called.

Since its contents never change, this introduces unnecessary initialization overhead.

This is a minor efficiency concern rather than a correctness issue.

## **Finding 3: Header declarations are appropriate**

**File:** `main.h`

The header correctly:

- Uses include guards.
- Includes the necessary standard headers.
- Defines the conversion structure.
- Declares the public and handler functions.

One architectural observation: the handler functions are exposed through the header even though they are implementation details.

This is not incorrect, but it increases the public interface unnecessarily.

# **2. Logical correctness**

## **Finding 4: Output errors are not propagated**

Critical

**Files:** `_printf.c`, `handlers.c`, `numbers.c`

**Functions:** `_printf`, `print_string`, `print_int`, `handle_specifier`

This is one of the biggest problems.

Consider:

```
count += _putchar(format[i]);
```

And:

```
return (_putchar(c));
```

`write()` returns:

- `1` when one byte is successfully written.
- `-1` when an error occurs.

The code adds these return values directly to the character count.

For example, if `_putchar()` fails, the count decreases by one instead of causing `_printf()` to return `-1`.

There is an additional problem in `print_string`:

```
for (i = 0; str[i] != '\0'; i++)
        _putchar(str[i]);

return (i);
```

The return value of `_putchar()` is completely ignored.

Therefore, even if every character fails to print, the function still reports the full string length.

**Why this matters:**

The project requires `_printf` to return `-1` when an output error occurs, consistent with standard `printf` behavior.

The current implementation cannot reliably detect such errors.

## **Finding 5: Inconsistent handling of trailing&#x20;**`%`

**File:** `_printf.c`

**Function:** `_printf`

Consider:

```
if (format[i] == '\0')
{
        count = -1;
        break;
}
```

For an input such as:

```
_printf("Hello%");
```

The function returns `-1`.

However, standard `printf` behavior for a format string ending with an incomplete conversion specification is undefined.

Therefore, returning `-1` is a reasonable project-specific decision, but it should not be considered a requirement imposed by standard `printf`.

There is also an inconsistency: the function stops processing immediately but does not distinguish this formatting error from an actual output error.

This makes error reporting less clear.

## **Finding 6: Unknown specifiers are handled reasonably**

Positive

**File:** `_printf.c`

**Function:** `handle_specifier`

```
_putchar('%');
_putchar(c);
return (2);
```

For example:

```
_printf("%x");
```

Produces:

```
%x
```

This is a reasonable fallback for unsupported conversion specifiers in this project.

However, the two `_putchar()` calls are not checked for errors.

This is another example of the error-propagation problem.

## **Finding 7: Character conversion uses the correct argument type**

Positive

**File:** `handlers.c`

**Function:** `print_char`

```
return (_putchar(va_arg(*args, int)));
```

Using `int` is correct because arguments of type `char` undergo integer promotion when passed through variadic arguments.

This is an important detail in implementing variadic functions correctly.

# **3. Memory safety and low-level concerns**

## **Finding 8: Potential integer overflow when printing INT_MIN**

Critical

**File:** `numbers.c`

**Function:** `print_int`

Consider:

```
unsigned int num = n;

if (n < 0)
{
        count += _putchar('-');
        num = -num;
}
```

The intention is to convert a negative integer into its positive magnitude.

However, this expression is problematic:

```
num = -num;
```

When `n` is `INT_MIN` (typically -2147483648 on the target platform), its positive equivalent cannot be represented by a signed `int`.

The unary negation therefore causes signed integer overflow, which is undefined behavior.

Although `num` is unsigned, the unary negation is evaluated using the unsigned type after conversion, so this particular expression is actually safe under the stated initialization and conversion rules.

**Important distinction:** Since `num` is already `unsigned int`, `-num` is unsigned negation. It wraps modulo the unsigned range and correctly produces the magnitude of `INT_MIN`.

Consequently, this is not a bug in the current implementation.

However, this behavior depends on understanding the unsigned conversion rules, and the code is not particularly intuitive.

## **Finding 9: No dynamic memory allocation**

Positive

**Files:** All

The implementation does not use `malloc()` or `free()`.

This is beneficial because:

- There are no dynamically allocated buffers to manage.
- There are no obvious memory leaks.
- There are no double-free risks.
- Integer formatting uses local variables rather than allocated strings.

The implementation also does not retain pointers beyond the lifetime of a function call.

Overall, memory management is straightforward.

## **Finding 10: String pointer handling**

**File:** `handlers.c`

**Function:** `print_string`

```
char *str = va_arg(*args, char *);

if (str == NULL)
        str = "(null)";
```

Handling a NULL string pointer by printing `(null)` is consistent with common `printf` implementations.

However, there is an important limitation: the function assumes that every non-NULL pointer references a valid, null-terminated string.

An invalid pointer or a string without an accessible terminating null character can cause invalid memory access.

This is not necessarily a defect because standard `printf` also requires a valid string pointer.

# **4. Edge cases and undefined behavior**

Here are some important test cases worth considering when evaluating the implementation.

| Test case                | Expected behavior                        | Current implementation            |
| ------------------------ | ---------------------------------------- | --------------------------------- |
| `_printf("Hello")`       | Prints Hello                             | Correct                           |
| `_printf("%c", 'A')`     | Prints A                                 | Correct                           |
| `_printf("%s", "Hello")` | Prints Hello                             | Correct                           |
| `_printf("%s", NULL)`    | Prints `(null)`                          | Correct                           |
| `_printf("%%")`          | Prints %                                 | Correct                           |
| `_printf("%d", 42)`      | Prints 42                                | Correct                           |
| `_printf("%i", -42)`     | Prints -42                               | Correct                           |
| `_printf("%d", 0)`       | Prints 0                                 | Correct                           |
| `_printf("%d", INT_MIN)` | Prints minimum integer                   | Correct under unsigned arithmetic |
| `_printf("%x", 42)`      | Project-dependent unsupported conversion | Prints `%x`                       |
| `_printf("Hello%")`      | Undefined by standard printf             | Returns -1                        |
| `_printf(NULL)`          | Returns -1                               | Correct                           |

## **Finding 11: NULL format string**

**File:** `_printf.c`

**Function:** `_printf`

```
if (format == NULL)
        return (-1);
```

This is correct defensive handling.

It also occurs before `va_start()`, so there is no need to call `va_end()` in this case.

## **Finding 12: Integer zero handling**

**File:** `numbers.c`

**Function:** `print_int`

The implementation correctly handles zero.

For `n = 0`:

```
unsigned int divisor = 1;
```

The first loop is skipped, and the second loop prints `0`.

This is correct.

## **Finding 13: Integer conversion range**

**File:** `numbers.c`

**Function:** `print_int`

The function accepts an `int`, so it correctly handles the range of signed integers supported by the platform.

It does not support `long`, `long long`, or unsigned integer conversions.

That is acceptable if the project only requires `%d` and `%i`.

However, these unsupported conversions should not be confused with bugs in the required functionality.

## **Finding 14: Missing format flags and width support**

**File:** `_printf.c`

**Function:** `_printf`

The parser only recognizes individual conversion characters.

It does not recognize:

- Field width: `%10d`
- Precision: `%.5d`
- Left alignment: `%-10s`
- Zero padding: `%05d`
- Explicit signs: `%+d`
- Space flag: `% d`

For example:

```
_printf("%05d", 42);
```

The parser sees `%0` as an unsupported conversion, then processes `5d` as ordinary text.

Output:

```
%05d
```

This is a limitation if the implementation is intended to reproduce the full standard `printf` functionality.

If the Holberton project only requires `c`, `s`, `%`, `d`, and `i`, this is not necessarily a project violation.

# **5. Efficiency and architectural decisions**

## **Finding 15: Integer conversion uses division repeatedly**

**File:** `numbers.c`

**Function:** `print_int`

```
while (num / divisor > 9)
        divisor *= 10;
```

The function calculates the largest decimal divisor and then extracts digits.

This approach is valid and easy to understand.

Its time complexity is O(d), where d is the number of decimal digits.

For a 32-bit integer, this is at most 10 digits.

Therefore, performance is not a meaningful concern here.

## **Finding 16: The output is written one character at a time**

**Files:** `handlers.c`, `numbers.c`, `_printf.c`

**Function:** `_putchar`

Every character generates a separate `write()` system call.

For example, printing a string of 1,000 characters generates approximately 1,000 write calls.

This is inefficient compared with buffered output.

However, the project restricts the available functions, and implementing buffering would introduce additional complexity.

For a basic Holberton `_printf` project, this design is understandable.

## **Finding 17: No output count overflow protection**

**File:** `_printf.c`

**Function:** `_printf`

```
count += handle_specifier(format[i], &args);
```

The output count is stored in an `int`.

If the total number of printed characters exceeds `INT_MAX`, signed integer overflow can occur.

Signed integer overflow is undefined behavior in C.

This is an edge case for extremely large output, but it is relevant when comparing the implementation to standard `printf`, which returns an `int` and reports an error when the result cannot be represented.

# **6. Summary of findings**

| #  | File         | Function           | Finding                                               | Severity            |
| -- | ------------ | ------------------ | ----------------------------------------------------- | ------------------- |
| 1  | `_printf.c`  | `handle_specifier` | Dispatch table recreated per call                     | Low                 |
| 2  | `_printf.c`  | `_printf`          | Output errors not propagated                          | Critical            |
| 3  | `handlers.c` | `print_string`     | Write errors ignored                                  | High                |
| 4  | `_printf.c`  | `handle_specifier` | Fallback writes unchecked                             | High                |
| 5  | `_printf.c`  | `_printf`          | Trailing `%` returns -1                               | Low                 |
| 6  | `numbers.c`  | `print_int`        | INT_MIN arithmetic is safe due to unsigned conversion | Not a bug           |
| 7  | `handlers.c` | `print_string`     | Assumes valid null-terminated pointer                 | Expected limitation |
| 8  | `_printf.c`  | `_printf`          | No support for flags, width, precision                | Scope-dependent     |
| 9  | `numbers.c`  | `print_int`        | Only supports signed int conversions                  | Scope-dependent     |
| 10 | `_printf.c`  | `_printf`          | Possible output count overflow                        | Medium              |
| 11 | All          | All                | One system call per character                         | Low                 |

# **7. Final verdict**

**Code quality assessment**

Code organization

Good

Readability

Good

Basic conversion correctness

Good

Error handling

Needs work

Memory safety

Good

Edge-case coverage

Incomplete

**My overall conclusion:**

This is a good starting implementation of `_printf`. The architecture is simple, the responsibilities are separated, and the required basic conversions are implemented correctly for ordinary inputs.

The most important concern is error handling. The implementation does not consistently check the return values of `write()` through `_putchar()`, meaning `_printf` can return a positive character count even when output fails.

The other important concern is the possibility of integer overflow in the accumulated return count.

I would classify this implementation as functionally correct for basic normal inputs, but not yet robust enough to behave reliably like `printf` under error conditions and extreme edge cases.

**One final distinction:** I have not identified a definite memory leak or an actual `INT_MIN` overflow bug in the supplied code. Those should not be reported as defects.
