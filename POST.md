# Reviewing my C printf with AI: what it got right and wrong

## Introduction

At Holberton, my team built `_printf`, our own version of the C `printf` function. It supports `%c`, `%s`, `%%`, `%d` and `%i`. It has no output buffer and no dynamic memory.

For this project, I asked an AI tool to review the whole codebase, then checked its claims. I compared behavior with the standard `printf` using gcc 13.3 and glibc 2.39, not the project's Ubuntu 20.04. I also used an AI assistant to help run comparisons and draft this post.

## Focus area: error handling and edge cases

A `printf` function can receive wrong or unusual input, and C does not check it for us. In our code this includes a `NULL` format, a single `%` at the end, an unknown specifier, a `NULL` string and `INT_MIN`. Output can also fail, because `write` can return an error. These cases change what is printed and what is returned.

## The AI prompt

Tool and model: ChatGPT, GPT-6

This is the exact instruction text. The four source files (`main.h`, `_printf.c`, `handlers.c`, `numbers.c`) were pasted after it.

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
```

## Summary of the AI feedback

The review rated the structure and memory safety as good, and error handling as needing work.

- **Structure:** the dispatch table and the split into files are clear. The table is rebuilt on every call, and handler functions are exposed in `main.h`.
- **Correctness:** write errors are not passed up to `_printf`.
- **Memory:** there is no allocation, so there are no obvious leaks.
- **Edge cases:** `NULL` and zero are handled. Very large output could overflow the count. Flags, width and precision are not supported.
- **Efficiency:** each character uses its own `write` call.

## Critical evaluation

### What the AI got right

The most useful finding was about write errors. On my machine, with standard output closed, `_printf("hello")` returned `-5` and `_printf("%s", "hi")` returned `2`. Each failed write added `-1` to the count, so the five characters of `hello` gave `-5` instead of a single `-1`. The second call reports success although nothing was printed.

### What was wrong or misleading

**INT_MIN.** The review marked it Critical and said there was signed overflow and undefined behavior. It then said this was not a bug. The first claim is false: `num` is `unsigned int`, so `-num` wraps as C defines. `_printf` and `printf` both printed `-2147483648`.

**Unsupported conversion specifiers.** The review called the fallback reasonable and used `%x` as its example. But `%x` is a real conversion: for 42, `printf` prints `2a` and our code prints `%x`. It is unsupported, not unknown.

**Trailing percent.** The finding's title says the handling is inconsistent, but it does not show inconsistent behavior. In my test environment, both `_printf` and glibc's `printf` returned `-1` for a trailing `%`. However, this is an incomplete format specification, so its behavior is undefined by the C standard.

### What the AI missed

For `"% "` and `"%l"`, our function prints the characters and returns `2`, while glibc returns `-1` in my test environment. These are incomplete format specifications, so their behavior is undefined by the C standard. The difference is still worth documenting, because our implementation does not match the `printf` I tested.

### The rest of the codebase

- **Correct and useful:** the `int` promotion for `%c`, and the cost of one `write` per character.
- **Generic:** praise for the file split, having no `malloc`, and handling zero.
- **Minor:** rebuilding a small dispatch table on each call. I did not check what the compiler does.
- **Misleading:** exposing handlers in `main.h`. The project requires all prototypes there, which my prompt did not mention.
- **Not verified:** overflow of the `int` count. The reasoning is sound, but I did not test it.

## AI as a reviewer

**Strengths.** It was fast, covered every file and found the biggest problem, which was error handling.

**Limitations.** It gave a lot of general praise. It missed differences from `printf` that a few small tests show. It did not comment on Betty style, although the prompt listed it. It can only work with the rules I give it.

**Risks in low-level C.** A confident label can be wrong. Someone who reads only "Critical" on the `INT_MIN` finding might change code that already works, and add a real bug.

## Conclusion

I would trust AI as a first reviewer of systems code, not as the final one. It is good at pointing to places worth checking. Each claim about undefined behavior, return values or standard behavior still needs proof from a test or the documentation. It should not approve code on its own.

