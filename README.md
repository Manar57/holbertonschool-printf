# _printf

A custom implementation of the C `printf` function, with an individual AI-assisted code review.

## Compile
```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
```

## Supported specifiers
`%c`, `%s`, `%%`, `%d`, `%i`

## Files
| File | Description |
| --- | --- |
| `main.h` | Prototypes and struct |
| `_printf.c` | Format parsing and `_printf` |
| `handlers.c` | Output functions |
| `numbers.c` | Integer output (`%d`, `%i`) |
| `TASK0.md` | Task 0: codebase confirmation |
| `ai_review.md` | Task 2: prompt and AI review |
| `TASK3.md` | Task 3: critique of the AI review |
| `POST.md` | Task 4: blog post text |
