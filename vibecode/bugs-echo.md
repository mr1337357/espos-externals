# Bug Report: apps/src/echo.c

| # | Line | Severity | Description |
|---|------|----------|-------------|
| 1 | 8 | High (security) | **Format string vulnerability**: `printf(argv[i])` passes user-controlled input directly as the format string. An argument like `%s%s%s%s` reads past the stack, and `%n` writes to memory (buffer overflow / arbitrary write). Fix: `printf("%s", argv[i]);` |
| 2 | 9 | Low (cosmetic) | **Trailing space**: a space is printed after *every* argument, including the last one, so output has a trailing space before the newline (`echo a b` → `a b `). POSIX `echo` separates arguments with spaces only *between* them. Fix: print the space before each argument except the first, or only when `i > 1`. |
| 3 | 11 | Low (portability) | **No `-n` support**: the standard `echo` recognizes `-n` to suppress the trailing newline. Here it would be echoed as a literal argument. Consider handling `argc == 2 && strcmp(argv[1], "-n") == 0` and skipping the final `printf("\n")`. |

## Suggested rewrite

```c
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
   int i;
   for (i = 1; i < argc; i++)
   {
      if (i > 1)
         putchar(' ');
      fputs(argv[i], stdout);   /* safe: no format interpretation */
   }
   if (!(argc == 2 && strcmp(argv[1], "-n") == 0))
      putchar('\n');
   return 0;
}
```
