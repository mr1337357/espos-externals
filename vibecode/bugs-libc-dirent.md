# Bug Report: libc/dirent.c

## Critical Issues

### 1. Thread Safety Violation (readdir)
**Location:** Line 39 - `static struct dirent dmem;`

**Problem:** The use of a static buffer in `readdir()` creates severe thread safety issues. Each call to `readdir()` returns the same pointer `&dmem`, meaning:
- Multiple threads cannot read from the same directory stream concurrently
- Calling `readdir()` multiple times (even in a single-threaded context) will return the same buffer address, leading to undefined behavior if used after another call
- This fundamentally breaks the POSIX contract where `readdir()` returns pointers into its own internal buffer that can be safely dereferenced

**Impact:** High - Causes race conditions and potential data corruption in multi-threaded applications.

### 2. Missing errno Preservation (opendir)
**Location:** Lines 20-21, Line 54-62 in error handling

**Problem:** When `open()` fails or `malloc()` fails, the function returns NULL but doesn't preserve errno properly before returning. The current code might clobber errno between the failed operation and the return statement depending on compiler optimizations.

**Impact:** Medium - Applications relying on errno for specific error codes (ENOENT vs ENOMEM) will get incorrect error information.

### 3. No Handle to File Offset State
**Location:** `opendir()` implementation

**Problem:** The current implementation opens the directory file but doesn't seek to position 0. This means:
- Reading a directory after previous reads would fail or return incorrect results
- No way to resume directory reading where it left off
- Doesn't support proper multi-pass directory iteration

**Impact:** High - Breaks expected directory iteration behavior, violates POSIX semantics.

### 4. Potential Memory Leak in Error Path (opendir)
**Location:** Lines 20-30

**Problem:** While `close(fd)` is called on malloc failure, there's no proper error code handling. The function should set appropriate error codes and ensure all resources are properly cleaned up.

### 5. No Validation of Input Parameters
**Location:** Line 19: `opendir(const char *name)`

**Problem:** No NULL check for the input parameter before using it. If a NULL pointer is passed to `open()`, undefined behavior occurs.

**Impact:** High - Crash (segfault) if NULL pointer is passed.

### 6. Incorrect Return Type Semantics
**Location:** All functions

**Problem:** 
- Returns plain integers instead of proper error codes where appropriate
- The closedir function should return the number of errors or a more descriptive success/failure indicator per POSIX standards

**Impact:** Medium - Affects applications that rely on specific return values for error handling.

## Security Issues

### Potential Buffer Overflow Vulnerability
If `struct dirent` in the syscall handler isn't properly sized, it could lead to buffer overflows when directory entries exceed expected sizes.

## Recommended Fixes

1. **Fix Thread Safety**: Each thread needs its own buffer, or use a mutex-protected implementation:
   ```c
   struct dir_internal {
       int fd;
       size_t offset;
       // Add buffer pointer or manage state properly
   };
   
   struct dirent *readdir(DIR *dirp) {
       // Properly manage buffer per-thread or with locking
   }
   ```

2. **Add NULL Check**:
   ```c
   if (!name) return 0;
   ```

3. **Seek to start of directory**:
   ```c
   fd = open(name, O_RDONLY);
   seek(fd, 0, SEEK_SET); // Ensure we start from beginning
   ```

4. **Proper error handling with errno**:
   ```c
   int ret = close(fd);
   if (ret < 0) errno = -ret;
   return NULL;