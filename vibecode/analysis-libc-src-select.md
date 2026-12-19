# Analysis: select.c

## Overview
This file implements the `select()` and `poll()` system call wrappers for the espos library. The `select()` function provides a thin wrapper around the syscall, while `poll()` converts between poll() and select() interfaces.

## Critical Bugs

### [Bug Title] Incorrect event bit handling in poll() return processing
**Severity:** HIGH
**Type:** Logic/Runtime
**Location:** Lines 69-87
**Description:** The code sets `fds[i].revents = 0` at line 36 for every iteration before the select call, then relies on FD_ISSET checks to set POLLIN/POLLOUT/POLLERR. However, line 45 unconditionally sets the fd in exceptfds without checking if POLLERR is actually ready, and lines 79-86 try to distinguish between POLLPRI and POLLERR but may not correctly handle all edge cases. The poll() ABI requires that revents only contains event bits that were requested in events AND actually occurred - this implementation doesn't respect that contract properly.
**Impact:** Applications relying on precise error detection (like distinguishing POLLHUP from other errors) may receive incorrect revents values, potentially leading to bugs in network code that assumes specific error conditions.
**Fix Suggestion:** Clear `revents` only if the fd was monitored for that event type before setting based on FD_ISSET results. Consider adding explicit checks for special events like POLLHUP, POLLNVAL, etc.

---

### [Bug Title] Incorrect ready fd counting in poll()
**Severity:** HIGH
**Type:** Logic/Runtime
**Location:** Lines 88-91
**Description:** At line 88-91, the code counts any fd with `fds[i].revents` as "ready", incrementing `rv`. However, line 36 initializes `revents = 0` for all fds before select(). After the return processing at lines 69-87, only POLLIN/POLLOUT/POLLERR bits are potentially set. But per poll() semantics, if a file descriptor has *any* event ready (not just those specified in events), it should be counted as one of the "ready" fds. The current logic is confused - it's counting based on revents content which may not match the poll return specification.
**Impact:** The return value from poll() may not match the expected count, breaking compatibility with code that counts how many fds became ready. Also incorrect for handling events like POLLPRI (priority read) vs POLLIN properly.
**Fix Suggestion:** Only count a fd as "ready" if one of its events matches the originally requested `events` bitmask. Track which event categories were requested and only report readiness in those categories.

---

## Warnings & Issues

### [Issue Title] Uninitialized select_nfds in poll() setup
**Severity:** MEDIUM
**Type: Warning/Logic
**Location:** Line 25-30, 46-48
**Description:** Variable `select_nfds` is initialized to 0 at line 25. At line 46-48, it's updated to `max(fd)` without accounting for that the select() nfds parameter is max_fd + 1. The initialization is fine here but it could be clearer if we used a different name or comment explaining this is the maximum fd tracked.
**Recommendation:** Use more descriptive naming (e.g., `max_fd_tracked`) and add comments explaining the `+ 1` adjustment needed for select() nfds parameter (which includes 0 as a valid fd).

---

### [Issue Title] Missing error handling in poll() syscall return
**Severity:** MEDIUM
**Type:** Warning/Error Handling
**Location:** Lines 61-65
**Description:** After `do_syscall()` at line 61, only negative return values are handled at lines 62-65. However, `do_syscall()` might return -1 with errno set to EINTR (interrupted by signal). The current code doesn't check errno or retry on EINTR as standard poll() implementations do.
**Recommendation:** Add a check for errno == EINTR and either retry the syscall or return -1 with EINTR preserved. Follow POSIX poll() semantics which require handling EINTR specifically.

---

### [Issue Title] Unused variable `rv` declaration at start of poll()
**Severity:** LOW
**Type: Style/Warning
**Location:** Line 23-24
**Description:** Variables `rv` and `i` are declared at lines 23-24 but `rv` is only assigned at line 66. This is a minor style issue - declaring them locally is fine, but could be cleaner to declare them right before use.
**Recommendation:** Move local variable declarations closer to their first use for better code clarity (though in C this is not strictly necessary).

---

### [Issue Title] Magic number in timeout conversion
**Severity:** LOW
**Type: Style/Clarity
**Location:** Lines 54-55
**Description:** The timeout conversion uses hardcoded magic numbers `1000` for milliseconds to seconds. This is actually correct (ms → sec divides by 1000, remainder * 1000 for microseconds), but could be clearer with comments or constants.
**Recommendation:** Add a comment explaining the millisecond to timeval conversion formula: `tv_sec = ms / 1000`, `tv_usec = (ms % 1000) * 1000`.

---

## Summary
- **Critical bugs identified:** 2 critical bugs (incorrect event handling and fd counting in poll())
- **Issues flagged for review:** 4 warnings/low-severity issues
