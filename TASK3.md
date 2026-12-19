# Task 3: Analysis and Critique of AI Feedback

## Tests
I compared `_printf` with `printf` (gcc 13.3, glibc 2.39, not Ubuntu 20.04).

| Input | `_printf` | `printf` |
|---|---|---|
| `"a%"` | `a`, returns -1 | returns -1 |
| `"% "` | `% `, returns 2 | returns -1 |
| `"%l"` | `%l`, returns 2 | returns -1 |
| `"%x", 42` | `%x`, returns 2 | `2a`, returns 2 |
| `"%r"` | `%r`, returns 2 | `%r`, returns 2 |
| `"%05d", 42` | `%05d`, returns 4 | `00042`, returns 5 |
| `"%s", NULL` | `(null)`, returns 6 | `(null)`, returns 6 |
| `"%d", INT_MIN` | `-2147483648`, returns 11 | same |

With stdout closed, `_printf` returned: `"hello"` -5, `"%s", "hi"` 2, `"%d", -12` -3, `"%x"` 2.

## Focus area: Error Handling & Edge Cases

### Correct and useful
- **Write errors are not propagated (Finding 4).** My test confirms it. The review missed that the result can be any wrong value, such as -5, not only a smaller count. "Critical" may be too strong for this project.
- **Unchecked writes in the unknown specifier path (Finding 6).** `"%x"` returned 2 with stdout closed.
- **Count overflow (Finding 17).** `count` is an `int`, so very large output would overflow it. I did not test this.

### Incorrect or misleading
- **Unknown specifiers are "handled reasonably" (Finding 6).** The example is `%x`, but `%x` is a real `printf` conversion. We print `%x` and `printf` prints `2a`. It is unsupported, not unknown.
- **Trailing `%` (Finding 5).** The title says "inconsistent", but no real inconsistency in behavior is shown. It says the standard behavior is undefined, but does not say that glibc returns -1, which is what our code does.

### Unsafe or technically invalid
- **INT_MIN (Finding 8).** It is marked "Critical" and says there is signed overflow and undefined behavior. Then it says this is not a bug. The first claim is false, because `num` is `unsigned int`. A reader who only sees the label could change correct code.

### Missed by the AI
- `"% "` and `"%l"` behave differently from `printf`. The review did not find this, although the project says edge cases should behave like `printf`.

## The rest of the codebase

| AI feedback | Category | My opinion |
|---|---|---|
| Separation into files, dispatch table (1, 2) | Superficial | True, but general praise |
| Table created on every call (2) | Superficial | The effect is very small. I did not check what the compiler does |
| Handlers exposed in `main.h` (3) | Misleading | The project requires all prototypes in `main.h`. My prompt did not say this |
| `va_arg(*args, int)` for `%c` (7) | Correct and useful | `char` is promoted to `int` |
| No `malloc`, no leaks (9) | Correct but generic | There is no allocation |
| NULL string and invalid pointers (10) | Correct | My test matches for NULL. The standard does not define it |
| Zero and int range (12, 13) | Correct but generic | Little technical value |
| No flags, width or precision (14) | Correct, scope dependent | Our project does not include them |
| Division loop (15) | Superficial | Correct, but not a real concern |
| One `write` per character (16) | Correct and useful | A buffer would reduce system calls |

## Conclusion
The review was useful for finding the write error problem. It was weaker on details: it contradicted itself on INT_MIN, gave a lot of general praise, and missed some differences from `printf`. It did not comment on Betty style, although my prompt listed it. I would use AI as a first check, then test each claim myself.
