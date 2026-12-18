# Bug Report: apps/src/b64.c

## Bugs Found

### 1. `b64_decode` is not implemented
The `b64_decode()` function has an empty body. The usage string advertises a `-d` flag, but no decoding logic exists.

### 2. `-d` / `-e` flag is never checked
`main` only verifies `argv[1][0] == '-'` and never distinguishes between `-d` and `-e`. Both paths fall through to the encoding loop; the decode path is never taken.

### 3. No NULL check on `malloc` results
The return values of `malloc()` for `encoded` and `decoded` are never checked. If allocation fails the program will dereference NULL in `read()` / `b64_encode`.

### 4. File descriptors are never closed
Neither `infd` nor `outfd` (when it points to a real file) is ever `close()`d, leaking file descriptors.

### 5. Error path does not terminate
When `infd < 0 || outfd < 0`, the program prints an error but continues into the `while(1)` read loop with an invalid file descriptor, causing undefined behaviour.

### 6. `b64_encode` returns no output length
The function writes into the caller's buffer but provides no way for the caller to know how many bytes were written. The caller must independently compute `ceil(length/3)*4`, making the API fragile and prone to buffer-overflow misuse.