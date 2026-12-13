# _printf

A custom implementation of the C `printf` function.

## Compile
```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
```

## Supported specifiers
`%c`, `%s`, `%%`

## Files
| File | Description |
| --- | --- |
| `main.h` | Prototypes and struct |
| `_printf.c` | Format parsing and `_printf` |
| `handlers.c` | Output functions |
