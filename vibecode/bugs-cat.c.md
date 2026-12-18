# Bug Report: apps/src/cat.c

## Bugs Found

### 1. `&buffer` passed where `buffer` is expected
Both `read(fd, &buffer, 128)` and `write(1, &buffer, readlen)` pass `&buffer`, the address of the array (`char (*)[128]`), rather than `buffer`, the pointer to its first element. Because the numeric address of an array and of its first element coincide, the program happens to work, but this is a type-level error and non-idiomatic. It should be `buffer`.

### 2. Return value of `write()` is ignored (partial writes / data loss)
The result of `write(1, &buffer, readlen)` is never checked. `write()` may write fewer bytes than requested (a partial write) or fail entirely. Any bytes not written are silently dropped, so the output can be truncated without any error being reported. A correct implementation must loop until all `readlen` bytes have been written, or report the error.

### 3. `read()` errors are indistinguishable from EOF; no `EINTR` handling
`while((readlen = read(fd, &buffer, 128)) > 0)` treats any return value ≤ 0 as "stop". A genuine read error (`-1`, e.g. an I/O error) is therefore handled exactly like a clean end-of-file: the program stops, prints nothing, and returns 0 (success), masking the failure and truncating the output. A spurious `EINTR` also aborts the copy prematurely instead of retrying. The code should check `errno`, retry on `EINTR`, and exit non-zero on a real error.

### 4. Only the first operand is read; extra files are silently ignored
Standard `cat` concatenates every file operand. This implementation opens only `argv[1]` and silently ignores `argv[2..argc-1]`, so `cat a b c` silently drops `b` and `c`.

### 5. Standard input descriptor is closed
On the stdin path (`fd = 0`), the program calls `close(0)` on the way out. Closing file descriptor 0 is unnecessary here and is bad practice; releasing the input stream does not require it, and on some platforms it can have unexpected side effects.

### 6. Return value of `close()` is ignored
The result of `close(fd)` is never checked, so a failure to close the descriptor goes unreported.
