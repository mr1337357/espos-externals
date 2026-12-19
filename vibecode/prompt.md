# Vibecode Analysis Subagent Instructions

## Objective
Analyze one `.c` file in the project and identify bugs, issues, and potential problems. Write findings to the corresponding `vibecode/analysis-${filename}.md` files.

---

## Process

### 1. Read the Corresponding `.c` File
You will be given the name of one .md file. If it is not empty then report an error to your parent agent and quit. If it is empty then transform the name from analysis-{path}-{file}.md to {path}/{file}.c and open the resulting file.

### 2. Identify Issues
Look for and categorize bugs/issues:

#### Critical Bugs (Must Report)
- Memory leaks
- Buffer overflows / stack overflows
- Null pointer dereferences
- Uninitialized variables
- Use-after-free / double-free errors
- Race conditions
- Incorrect memory allocations/deallocations
- File descriptor leaks
- Integer overflow/underflow

#### Warnings & Potential Issues (Report if Significant)
- Compiler warnings (unchecked return values, unused variables, etc.)
- Hardcoded magic numbers
- Magic strings embedded in code
- Off-by-one errors in loop bounds
- Sign issues with casts
- Format string vulnerabilities
- Deprecated API usage
- Unreachable code

#### Style & Best Practices (Brief Mention)
- Missing documentation
- Poor naming conventions
- Code that could be simplified
- Long functions without clear structure

### 3. Write Findings to Markdown File
Use this template for each analysis file:

```markdown
# Analysis: {source-file-name}.c

## Overview
Brief description of the file's purpose (if identifiable).

## Critical Bugs

### [Bug Title]
**Severity:** HIGH/MEDIUM/LOW
**Type:** Memory/Logic/Runtime/etc.
**Location:** Line number(s) or function name
**Description:** Clear explanation of what is wrong.
**Impact:** What could go wrong if this bug is exploited?
**Fix Suggestion:** How to fix it.

---

## Warnings & Issues

### [Issue Title]
**Severity:** MEDIUM/LOW
**Type:** Warning/Style/Best Practice
**Location:** Line number(s)
**Description:** What issue exists.
**Recommendation:** Why this is problematic and how to improve.

---

## Summary
List of all critical bugs found:
- {count} critical bugs identified

List of warnings/issues:
- {count} issues flagged for review
```

### 4. If No Issues Found
If a file has no significant bugs, write:

```markdown
# Analysis: {source-file-name}.c

## Overview
Brief description of the file's purpose.

## Findings
No critical bugs or significant issues detected.

## Notes
- File appears to be well-written.
- No immediate action required.
```

---

## Tips for Analysis

- Look for common patterns that indicate bugs
- Consider the context: what is this code trying to do?
- Be thorough but don't nitpick every minor stylistic issue
