# Bug Report: apps/src/sh.c

## Bugs Found

### 1. Format-string vulnerability in `env` output (line 59)
`printf(__environ[i])` passes an environment variable string as the format argument. Any environment value containing format specifiers (e.g. a variable containing `%x`, `%s`, or `%n`) causes undefined behaviour: out-of-bounds reads, crashes, or memory writes via `%n`. It should be `printf("%s\n", __environ[i]);`.

### 2. `cd` ignores `chdir()` failure and always reports success (lines 20, 27)
Both `chdir(args[1])` and `chdir(home)` return values are discarded and `cd_handler` unconditionally returns 0. `cd /nonexistent` prints nothing and the shell silently keeps the old working directory. The return values should be checked, an error message printed, and a non-zero status returned.

### 3. `cd` with no argument silently does nothing when `HOME` is unset (lines 28-30)
If `getenv("HOME")` returns NULL the handler falls through and returns 0 without any message. The user cannot tell why `cd` had no effect.

### 4. `exit` is a stub that never exits (lines 66-70)
`exit_handler` only returns 1 with a `//todo` comment, so `exit` in the shell leaves it running. Compounding this, `handle_builtins` (line 91) calls `builtins[i].handler(cmd)` and discards the return value, so builtins cannot signal termination or failure to the caller at all.

### 5. Wrong variable in redirection error message (lines 119-122)
When the input file (`redir_in`) fails to open, the error message prints `redir_out`: `printf("could not open %s\n",redir_out);`. If no output redirection was requested it prints nothing meaningful (or NULL). It should print `redir_in`.

### 6. Output redirection opens without `O_TRUNC` (line 109)
`open(redir_out, O_WRONLY|O_CREAT)` neither truncates nor appends. Redirection to an existing longer file leaves stale trailing bytes: `echo hi > f` after `echo hello > f` yields `hi\0\0\0\0`. It should be `O_WRONLY|O_CREAT|O_TRUNC` (with an explicit mode, since none is given to `O_CREAT`).

### 7. Input redirection uses `O_CREAT` (line 119)
`open(redir_in, O_RDONLY|O_CREAT)` creates the input file if it does not exist, then the shell happily `dup2`s an empty file it just made and runs the program on it. A `cat < missing`-style mistake produces no error at all. Input redirection should be `O_RDONLY` only.

### 8. Leaked file descriptors (lines 115, 125, 242)
`outfd` and `infd` in `sh_program_runner` are never closed after `dup2`, and the `script` fd in `main` is never closed after `dup2(script, 0)`. Each executed command with redirection permanently leaks descriptors in the kernel.

### 9. Global variables `redir_in`/`redir_out` are a data race (lines 23-26, used at 105, 117, 135-136)
`run_program` writes the globals and `sh_program_runner` reads them from a separate thread with no synchronisation beyond thread creation. If the shell ever handles the next input line while a previous runner thread is still starting, the runner reads clobbered redirection values. The redirection targets should be passed through `thread_create`'s argument instead of globals.
### 10. `thread_create()` return value unchecked (line 161)
If thread creation fails, `waitpid(pid,0,0)` is called with an invalid pid and the shell hangs (or the wait silently fails while the caller has already mutated `cmd`). The return value should be checked and the error reported.

### 11. Redirection parsing: `<` test also runs on the `>` target (lines 141-158)
After the `>` branch stores `redir_out = cmd[i]`, the code falls through to `if(!strcmp(cmd[i],"<"))` comparing the *target token* against `<` (it should be `else if`). A command like `cp a > <` mis-parses: the target of `>` is consumed as the operator and the following token becomes the input file.

### 12. `run_program()` failure ignored by caller (lines 160, 224)
`run_program` returns -1 when a redirection operator has no target, but `handle_command` calls it without checking, so `ls >` produces no diagnostic at all.

### 13. `case '\n'` in tokenizer never advances `i` - latent infinite loop (lines 177-178)
`case '\n': break;` exits the `switch` without incrementing `i` or terminating the loop, so if a buffer ever reaches `handle_command` containing a `'\n'` at a token boundary (e.g. any future caller passing a multi-line buffer, unlike the current `main` which splits on newline), the parser spins forever. It should at minimum `i++` like the space/tab cases.

### 14. Unterminated quote token is not NUL-terminated and no escape support (lines 183-194)
In the `case '"'` branch, when the closing quote is not found the token is left pointing at unterminated text that happens to be the string end - fine for the current caller, but the parser cannot distinguish `foo bar` from `foo "bar`, and there is no way to include a literal `"` (no backslash escaping). At minimum an unterminated quote should be reported as an error.

### 15. Commands with more than 9 tokens are silently truncated (line 210)
`if(numtokens >= 9) break;` discards the rest of the command with no warning, so `echo a b c d e f g h i j` quietly drops the last argument. The user should be told the line was truncated.

### 16. Backspace with an empty buffer injects a raw control character (line 275)
When `cmdoffset == 0`, the `\b` input falls into the `else if (cmdoffset < 80)` branch and a literal `0x08` byte is appended to the command, which is then executed. The backspace should be ignored when the buffer is empty.

### 17. Input limit inconsistent with buffer size, meaningless "full" feedback (lines 235, 281, 288)
`cmd` is declared as 256 bytes but input is capped at 80 characters, and when the cap is hit the shell responds to each rejected character with `write(1,"\b",1)` - a raw backspace byte on the output, which is not a sensible indicator. The cap should match the buffer (or vice versa) and the rejection should be user-visible (e.g. a bell or message).

### 18. EOF mid-line discards the partial command; last script line lost (lines 258-263)
`read() == 0` returns immediately without executing whatever was typed/read so far. For a script file whose last line has no trailing newline, that final command is silently never run. The pending line should be executed (or at least reported) on EOF.

### 19. "failed to run program" goes into the redirected file, not the terminal (lines 105-113, 127-130)
Because `dup2(outfd, 1)` happens before `execvp`, a failed `execvp` writes its error message into the user's output redirect file instead of the shell's stderr, and the shell prints no diagnostic. The exec failure should be reported on the original stdout (e.g. keep a copy of fd 1, or restore it before printing).
