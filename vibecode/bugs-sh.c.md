# Bug Hunt Report for apps/src/sh.c

## Bugs Found: 4

| Line | Issue | Severity | Description |
|------|-------|----------|-------------|
| 128 | Missing semicolon | **Critical** | `execvp(args[0],args);` is missing a semicolon, causing syntax error |
| 119 | Wrong variable name | Bug | Error message prints `redir_out` instead of `redir_in` when input redirection fails |
| 48/57 | Potential NULL dereference | Medium | If args[1] is NULL, `setenv(args[0],args[1],1)` will crash; same in line 57 with env parsing logic |
| 69-70 | Incomplete implementation | Low | `exit_handler` has TODO comment but doesn't call exit(); just returns 1 which breaks shell functionality |

## Notes
- The code uses integer 0 instead of NULL for pointer nullification (lines 136, 137) - unconventional but not incorrect
- Integer comparisons like `cmd[i] == 0` are used where NULL checks would be more appropriate